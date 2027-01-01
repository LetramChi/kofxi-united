/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* gs.c - what SNK's drawing packets ask for, drawn in main memory: 4 MB in the layout the game counts on (it sends pictures
 * in one format and reads them in another), sprites and triangles, textures with palettes, blending, depth. pixel() knows it all,
 * one at a time; row() does the few kinds the game uses nearly always, a row at a time, shared out among several threads. */
#include <emmintrin.h>
#ifdef _WIN32
#include <windows.h>
#undef near
#undef far
#else
#include <pthread.h>
#include <sched.h>
#include <unistd.h>
#endif
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "point.h"
#include "options.h"
#include "signs.h"
#include "hd.h"
#include "portraits.h"
#include "logo.h"
#include "window.h"
#include "curtain.h"

/* The console's 4 MB and, after them, the pictures the game draws on, that are not where it says. It thinks in 480 lines, as the arcade, and gives
 * a place to 448: it leaves out 16 above and 16 below. Here nothing is left out: its two pictures and their depth are of 640 x 480, and all it
 * draws goes 16 lines down. */
u8 gs_memory[8 << 20] __attribute__((aligned(64)));
#define ABOVE 16
static u32 placed(u32 page)                 /* of 150 pages each, from the 512th on */
{
    return page == 0 ? 512 : page == 0x8C ? 662 : page == 0x118 ? 812 : page;
}
#define W32 ((u32 *)gs_memory)
#define W16 ((u16 *)gs_memory)

/* ---- where a pixel is ---- */
static const u8 block32[4][8] = { { 0, 1, 4, 5, 16, 17, 20, 21 }, { 2, 3, 6, 7, 18, 19, 22, 23 }, { 8, 9, 12, 13, 24, 25, 28, 29 }, { 10, 11, 14, 15, 26, 27, 30, 31 } };
static const u8 block16[8][4] = { { 0, 2, 8, 10 }, { 1, 3, 9, 11 }, { 4, 6, 12, 14 }, { 5, 7, 13, 15 }, { 16, 18, 24, 26 }, { 17, 19, 25, 27 }, { 20, 22, 28, 30 }, { 21, 23, 29, 31 } };
static const u8 block16s[8][4] = { { 0, 2, 16, 18 }, { 1, 3, 17, 19 }, { 8, 10, 24, 26 }, { 9, 11, 25, 27 }, { 4, 6, 20, 22 }, { 5, 7, 21, 23 }, { 12, 14, 28, 30 }, { 13, 15, 29, 31 } };
static u8 column32[8][8];
static u8 column16[8][16];
static u8 column8[16][16];
static u16 column4[16][32];

static void columns(void)
{
    static const u8 r32[2][8] = { { 0, 1, 4, 5, 8, 9, 12, 13 }, { 2, 3, 6, 7, 10, 11, 14, 15 } };
    static const u8 r16[2][16] = { { 0, 2, 8, 10, 16, 18, 24, 26, 1, 3, 9, 11, 17, 19, 25, 27 }, { 4, 6, 12, 14, 20, 22, 28, 30, 5, 7, 13, 15, 21, 23, 29, 31 } };
    static const u8 r8[8][8] = { { 0, 4, 16, 20, 32, 36, 48, 52 }, { 8, 12, 24, 28, 40, 44, 56, 60 }, { 33, 37, 49, 53, 1, 5, 17, 21 }, { 41, 45, 57, 61, 9, 13, 25, 29 },
                                 { 96, 100, 112, 116, 64, 68, 80, 84 }, { 104, 108, 120, 124, 72, 76, 88, 92 }, { 65, 69, 81, 85, 97, 101, 113, 117 }, { 73, 77, 89, 93, 105, 109, 121, 125 } };
    static const u8 r4[8][8] = { { 0, 8, 32, 40, 64, 72, 96, 104 }, { 16, 24, 48, 56, 80, 88, 112, 120 }, { 65, 73, 97, 105, 1, 9, 33, 41 }, { 81, 89, 113, 121, 17, 25, 49, 57 },
                                 { 192, 200, 224, 232, 128, 136, 160, 168 }, { 208, 216, 240, 248, 144, 152, 176, 184 }, { 129, 137, 161, 169, 193, 201, 225, 233 }, { 145, 153, 177, 185, 209, 217, 241, 249 } };
    int x, y;

    for (y = 0; y < 8; y++) for (x = 0; x < 8; x++) column32[y][x] = r32[y & 1][x] + (y >> 1) * 16;
    for (y = 0; y < 8; y++) for (x = 0; x < 16; x++) column16[y][x] = r16[y & 1][x] + (y >> 1) * 32;
    for (y = 0; y < 16; y++) for (x = 0; x < 16; x++) column8[y][x] = r8[y & 7][x & 7] + (x >> 3) * 2 + (y >> 3) * 128;
    for (y = 0; y < 16; y++) for (x = 0; x < 32; x++) column4[y][x] = r4[y & 7][x & 7] + (x >> 3) * 2 + (y >> 3) * 256;
}

/* in words, halfwords, bytes and half bytes */
static inline u32 at32(u32 bp, u32 bw, u32 x, u32 y) { return (((bp + ((y >> 5) * bw + (x >> 6)) * 32 + block32[y >> 3 & 3][x >> 3 & 7]) & 0x7FFF) << 6) + column32[y & 7][x & 7]; }
static inline u32 at32z(u32 bp, u32 bw, u32 x, u32 y) { return (((bp + ((y >> 5) * bw + (x >> 6)) * 32 + (block32[y >> 3 & 3][x >> 3 & 7] ^ 24)) & 0x7FFF) << 6) + column32[y & 7][x & 7]; }
static inline u32 at16(u32 bp, u32 bw, u32 x, u32 y) { return (((bp + ((y >> 6) * bw + (x >> 6)) * 32 + block16[y >> 3 & 7][x >> 4 & 3]) & 0x7FFF) << 7) + column16[y & 7][x & 15]; }
static inline u32 at16s(u32 bp, u32 bw, u32 x, u32 y) { return (((bp + ((y >> 6) * bw + (x >> 6)) * 32 + block16s[y >> 3 & 7][x >> 4 & 3]) & 0x7FFF) << 7) + column16[y & 7][x & 15]; }
static inline u32 at16z(u32 bp, u32 bw, u32 x, u32 y) { return (((bp + ((y >> 6) * bw + (x >> 6)) * 32 + (block16[y >> 3 & 7][x >> 4 & 3] ^ 24)) & 0x7FFF) << 7) + column16[y & 7][x & 15]; }
static inline u32 at16sz(u32 bp, u32 bw, u32 x, u32 y) { return (((bp + ((y >> 6) * bw + (x >> 6)) * 32 + (block16s[y >> 3 & 7][x >> 4 & 3] ^ 24)) & 0x7FFF) << 7) + column16[y & 7][x & 15]; }
static inline u32 at8(u32 bp, u32 bw, u32 x, u32 y) { return (((bp + ((y >> 6) * (bw >> 1) + (x >> 7)) * 32 + block32[y >> 4 & 3][x >> 4 & 7]) & 0x3FFF) << 8) + column8[y & 15][x & 15]; }
static inline u32 at4(u32 bp, u32 bw, u32 x, u32 y) { return (((bp + ((y >> 7) * (bw >> 1) + (x >> 7)) * 32 + block16[y >> 4 & 7][x >> 5 & 3]) & 0x3FFF) << 9) + column4[y & 15][x & 31]; }

enum { CT32 = 0, CT24 = 1, CT16 = 2, CT16S = 10, T8 = 19, T4 = 20, T8H = 27, T4HL = 36, T4HH = 44, Z32 = 48, Z24 = 49, Z16 = 50, Z16S = 58 };

static inline u32 load(u32 psm, u32 bp, u32 bw, u32 x, u32 y)
{
    u32 a;

    switch (psm) {
    case CT32: return W32[at32(bp, bw, x, y)];
    case CT24: return W32[at32(bp, bw, x, y)] & 0xFFFFFF;
    case CT16: return W16[at16(bp, bw, x, y)];
    case CT16S: return W16[at16s(bp, bw, x, y)];
    case T8: return gs_memory[at8(bp, bw, x, y)];
    case T4: a = at4(bp, bw, x, y); return gs_memory[a >> 1] >> (a & 1) * 4 & 15;
    case T8H: return W32[at32(bp, bw, x, y)] >> 24;
    case T4HL: return W32[at32(bp, bw, x, y)] >> 24 & 15;
    case T4HH: return W32[at32(bp, bw, x, y)] >> 28;
    case Z32: return W32[at32z(bp, bw, x, y)];
    case Z24: return W32[at32z(bp, bw, x, y)] & 0xFFFFFF;
    case Z16: return W16[at16z(bp, bw, x, y)];
    case Z16S: return W16[at16sz(bp, bw, x, y)];
    }
    return 0;
}

static inline void store(u32 psm, u32 bp, u32 bw, u32 x, u32 y, u32 v)
{
    u32 a, *w;
    u8 *b;

    switch (psm) {
    case CT32: W32[at32(bp, bw, x, y)] = v; break;
    case CT24: w = &W32[at32(bp, bw, x, y)], *w = (*w & 0xFF000000) | (v & 0xFFFFFF); break;
    case CT16: W16[at16(bp, bw, x, y)] = v; break;
    case CT16S: W16[at16s(bp, bw, x, y)] = v; break;
    case T8: gs_memory[at8(bp, bw, x, y)] = v; break;
    case T4: a = at4(bp, bw, x, y), b = &gs_memory[a >> 1], *b = a & 1 ? (*b & 15) | v << 4 : (*b & 240) | (v & 15); break;
    case T8H: w = &W32[at32(bp, bw, x, y)], *w = (*w & 0xFFFFFF) | v << 24; break;
    case T4HL: w = &W32[at32(bp, bw, x, y)], *w = (*w & 0xF0FFFFFF) | (v & 15) << 24; break;
    case T4HH: w = &W32[at32(bp, bw, x, y)], *w = (*w & 0x0FFFFFFF) | v << 28; break;
    case Z32: W32[at32z(bp, bw, x, y)] = v; break;
    case Z24: w = &W32[at32z(bp, bw, x, y)], *w = (*w & 0xFF000000) | (v & 0xFFFFFF); break;
    case Z16: W16[at16z(bp, bw, x, y)] = v; break;
    case Z16S: W16[at16sz(bp, bw, x, y)] = v; break;
    }
}

/* ---- the registers ---- */
typedef struct {
    u32 fbp, fbw, fpsm, fmask, zbp, zpsm, zmask, ofx, ofy, x0, x1, y0, y1;
    u32 ate, atst, aref, afail, date, datm, zte, ztst;
    u32 a, b, c, d, fix, fba;
    u32 tbp, tbw, tpsm, tw, th, tcc, tfx, cbp, cpsm, csm, csa, mmag;
    u32 wms, wmt, minu, maxu, minv, maxv;
} CTX;
static CTX ctx[2];
static u32 clut[512];                       /* palettes, as they are in the video memory */
static u32 clut_width, clut_u, clut_v, clut_time = 1;      /* the last one changes with the palettes */
static u32 prim, prmode, prmodecont = 1, colclamp = 1, pabe;
static u32 ta0, ta1, aem, fogcol;
static struct { u32 r, g, b, a; float q; } now = { 0, 0, 0, 0, 1 };
static float now_s, now_t;
static u32 now_u, now_v, now_f;
static u64 bitblt, trxpos, trxreg;
static u32 trx_x, trx_y;
static int trx_on;

typedef struct { s32 x, y; u32 z; u32 r, g, b, a, f; float s, t, q; s32 u, v; } VERTEX;
static VERTEX queue[3];
static int queued;

/* Five bits as eight, for each colour. The console leaves the low three at 0, so its white is 248; the arcade repeats the high
 * ones, and its white is 255. The files have the same colours, so this is all it takes to have the arcade's. */
static inline u32 wide15(u32 c)
{
    c = (c & 31) << 3 | (c >> 5 & 31) << 11 | (c >> 10 & 31) << 19;
    return c | (c >> 5 & 0x070707);
}

static inline u32 wide16(u32 c)             /* a 16-bit colour as 32 */
{
    u32 a = c & 0x8000 ? ta1 : (c & 0x7FFF) || !aem ? ta0 : 0;
    return wide15(c) | a << 24;
}

static void clut_ready(u32 page);
static void blocks_need(u32 from, u32 n);
static void clut_load(CTX *c, u32 cld)
{
    int n = c->tpsm == T4 || c->tpsm == T4HL || c->tpsm == T4HH ? 16 : 256, i;
    u32 base = c->csa * 16;

    if (!cld) return;
    if (c->tpsm != T4 && c->tpsm != T8 && c->tpsm != T8H && c->tpsm != T4HL && c->tpsm != T4HH) return;
    clut_ready(c->cbp >> 5);
    if (c->csm) blocks_need(0, 512 * 32); else blocks_need(c->cbp, 4);
    for (i = 0; i < n; i++) {
        u32 x, y, v;
        if (c->csm) x = clut_u * 16 + i, y = clut_v, v = load(CT16, c->cbp, clut_width, x, y);
        else if (n == 16) x = i & 7, y = i >> 3, v = load(c->cpsm, c->cbp, 1, x, y);
        else x = (i & 7) | (i & 16) >> 1, y = (i >> 5) << 1 | (i >> 3 & 1), v = load(c->cpsm, c->cbp, 1, x, y);
        clut[(base + i) & 511] = v;
    }
    clut_time++;
}

static inline u32 texel(const CTX *c, s32 u, s32 v)
{
    s32 w = 1 << c->tw, h = 1 << c->th;
    u32 t;

    switch (c->wms) {
    case 0: u &= w - 1; break;
    case 1: u = u < 0 ? 0 : u >= w ? w - 1 : u; break;
    case 2: u = u < (s32)c->minu ? (s32)c->minu : u > (s32)c->maxu ? (s32)c->maxu : u; break;
    case 3: u = (u & c->minu) | c->maxu; break;
    }
    switch (c->wmt) {
    case 0: v &= h - 1; break;
    case 1: v = v < 0 ? 0 : v >= h ? h - 1 : v; break;
    case 2: v = v < (s32)c->minv ? (s32)c->minv : v > (s32)c->maxv ? (s32)c->maxv : v; break;
    case 3: v = (v & c->minv) | c->maxv; break;
    }
    t = load(c->tpsm, c->tbp, c->tbw, u, v);
    switch (c->tpsm) {
    case CT32: case Z32: return t;
    case CT24: case Z24: return t | (t || !aem ? ta0 : 0) << 24;
    case CT16: case CT16S: case Z16: case Z16S: return wide16(t);
    }
    t = clut[(c->csa * 16 + t) & 511];
    return c->cpsm == CT32 ? t : c->cpsm == CT24 ? t | (t || !aem ? ta0 : 0) << 24 : wide16(t);
}

static inline u32 sat(s32 v) { return v < 0 ? 0 : v > 255 ? 255 : v; }

static void pixel(const CTX *c, u32 pr, s32 x, s32 y, u32 z, u32 r, u32 g, u32 b, u32 a, u32 f, s32 u, s32 v)
{
    u32 bp = c->fbp * 32, zb = c->zbp * 32, mask = c->fmask, zwrite = !c->zmask, d, out;
    int narrow = c->fpsm == CT16 || c->fpsm == CT16S;

    if (pr & 16) {
        u32 t, tr, tg, tb, ta;
        if (c->mmag) {
            s32 uu = u - 8, vv = v - 8, iu = uu >> 4, iv = vv >> 4, fu = uu & 15, fv = vv & 15, k;
            u32 q[4] = { texel(c, iu, iv), texel(c, iu + 1, iv), texel(c, iu, iv + 1), texel(c, iu + 1, iv + 1) };
            for (t = 0, k = 0; k < 32; k += 8)
                t |= (((q[0] >> k & 255) * (16 - fu) + (q[1] >> k & 255) * fu) * (16 - fv) + ((q[2] >> k & 255) * (16 - fu) + (q[3] >> k & 255) * fu) * fv) >> 8 << k;
        } else t = texel(c, u >> 4, v >> 4);
        tr = t & 255, tg = t >> 8 & 255, tb = t >> 16 & 255, ta = t >> 24;
        switch (c->tfx) {
        case 0: r = sat(tr * r >> 7), g = sat(tg * g >> 7), b = sat(tb * b >> 7), a = c->tcc ? sat(ta * a >> 7) : a; break;
        case 1: r = tr, g = tg, b = tb, a = c->tcc ? ta : a; break;
        case 2: r = sat((tr * r >> 7) + a), g = sat((tg * g >> 7) + a), b = sat((tb * b >> 7) + a), a = c->tcc ? sat(ta + a) : a; break;
        case 3: r = sat((tr * r >> 7) + a), g = sat((tg * g >> 7) + a), b = sat((tb * b >> 7) + a), a = c->tcc ? ta : a; break;
        }
    }
    if (pr & 32) {
        r = (f * r + (256 - f) * (fogcol & 255)) >> 8, g = (f * g + (256 - f) * (fogcol >> 8 & 255)) >> 8, b = (f * b + (256 - f) * (fogcol >> 16 & 255)) >> 8;
    }
    if (c->ate) {
        int ok = 1;
        switch (c->atst) {
        case 0: ok = 0; break;
        case 2: ok = a < c->aref; break;
        case 3: ok = a <= c->aref; break;
        case 4: ok = a == c->aref; break;
        case 5: ok = a >= c->aref; break;
        case 6: ok = a > c->aref; break;
        case 7: ok = a != c->aref; break;
        }
        if (!ok) {
            if (c->afail == 0) return;
            if (c->afail == 1) zwrite = 0;
            else if (c->afail == 2) mask = 0xFFFFFFFF;
            else zwrite = 0, mask |= 0xFF000000;
        }
    }
    if (c->zte && c->ztst != 1) {
        u32 o;
        if (c->ztst == 0) return;
        o = load(c->zpsm, zb, c->fbw, x, y);
        if (c->zpsm == Z24 && z > 0xFFFFFF) z = 0xFFFFFF;
        if (c->zpsm >= Z16 && z > 0xFFFF) z = 0xFFFF;
        if (c->ztst == 2 ? z < o : z <= o) return;
    } else if (!c->zte) zwrite = 0;
    d = load(c->fpsm, bp, c->fbw, x, y);
    if (narrow) d = (d & 31) << 3 | (d >> 5 & 31) << 11 | (d >> 10 & 31) << 19 | (d & 0x8000) << 16;
    else if (c->fpsm == CT24) d |= 0x80000000;
    if (c->date && c->fpsm != CT24 && (d >> 31) != c->datm) return;
    if (pr & 64 && !(pabe && !(a & 128))) {
        s32 da = d >> 24, m = c->c == 0 ? (s32)a : c->c == 1 ? da : (s32)c->fix, k, cs[3] = { r, g, b }, o[3];
        for (k = 0; k < 3; k++) {
            s32 cd = d >> k * 8 & 255, A = c->a == 0 ? cs[k] : c->a == 1 ? cd : 0, B = c->b == 0 ? cs[k] : c->b == 1 ? cd : 0, D = c->d == 0 ? cs[k] : c->d == 1 ? cd : 0;
            s32 s = ((A - B) * m >> 7) + D;
            o[k] = colclamp ? (s32)sat(s) : s & 255;
        }
        r = o[0], g = o[1], b = o[2];
    }
    if (c->fba) a |= 128;
    out = r | g << 8 | b << 16 | a << 24;
    if (mask != 0xFFFFFFFF) {
        if (mask) out = (out & ~mask) | (d & mask);
        if (narrow) out = (out >> 3 & 31) | (out >> 11 & 31) << 5 | (out >> 19 & 31) << 10 | (out >> 31) << 15;
        store(c->fpsm, bp, c->fbw, x, y, out);
    }
    if (zwrite) store(c->zpsm, zb, c->fbw, x, y, z);
}

/* ---- a row at a time ----
 * The place of a pixel is the start of its page plus a number from a table: no need to work it out for each. */
static u16 page32[32][64], page32z[32][64], page16[64][64], page8[64][128], page4[128][128];

static void pages(void)
{
    u32 x, y;

    for (y = 0; y < 32; y++) for (x = 0; x < 64; x++) page32[y][x] = at32(0, 0, x, y), page32z[y][x] = at32z(0, 0, x, y);
    for (y = 0; y < 64; y++) for (x = 0; x < 64; x++) page16[y][x] = at16(0, 0, x, y);
    for (y = 0; y < 64; y++) for (x = 0; x < 128; x++) page8[y][x] = at8(0, 0, x, y);
    for (y = 0; y < 128; y++) for (x = 0; x < 128; x++) page4[y][x] = at4(0, 0, x, y);
}

enum { NONE, COLOURS, HALVES, BYTES, NIBBLES };
typedef struct {                            /* something to draw, with all it needs */
    CTX c;
    u32 pr, t0, t1, te;                     /* the alphas of 16-bit colours */
    int tex, modulate, own_alpha, blend, zwrite, ztest, triangle;
    const u8 *pass;                         /* the alphas that go on; 0: all */
    const u32 *pal;
    VERTEX v[3];
} ORDER;
typedef struct {                            /* one thread's: which rows it draws, and what it knows of each dot of one */
    u32 me, all;
    s32 u[2048], v[2048], u1[2048], v1[2048];       /* where in the texture (and its neighbour, for the smooth ones) */
    u8 fu[2048], fv[2048];
    u32 colour[2048], z[2048];
} HAND;
#define BAND 4                              /* 16 rows for each thread in turn */
#define NOT_MINE(y) ((u32)(y) >> BAND) % h->all != h->me

static inline s32 wrapped(s32 u, u32 mode, s32 size, s32 lo, s32 hi)
{
    switch (mode) {
    case 0: return u & (size - 1);
    case 1: return u < 0 ? 0 : u >= size ? size - 1 : u;
    case 2: return u < lo ? lo : u > hi ? hi : u;
    }
    return (u & lo) | hi;
}

#define PALS 256
#define PASSES 32
static u32 pals[PALS][256];
static u8 passes[PASSES][256];
static u32 pal_used, pass_used;             /* since the threads were last waited for */
static void gs_wait(void);

static int order_of(ORDER *o, const CTX *c, u32 pr)     /* 0: not for row() */
{
    static u32 pal_time, pal_csa, pal_cpsm, pal_ta0, pal_ta1, pal_aem, pal_n, pal_at, pass_test, pass_ref, pass_at;
    int i, n;

    if (pr & 32 || c->fpsm != CT32 || c->fmask || c->date || c->fba || c->fbw > 32 || !c->fbw || c->x1 > 2047) return 0;
    o->blend = pr >> 6 & 1;
    if (o->blend && (pabe || !colclamp || c->a != 0 || c->b != 1 || c->c != 0 || c->d != 1)) return 0;
    o->ztest = c->zte && c->ztst != 1, o->zwrite = c->zte && !c->zmask;
    if ((o->ztest && c->ztst == 0) || ((o->ztest || o->zwrite) && c->zpsm != Z32)) return 0;
    o->tex = NONE;
    if (pr & 16) {
        if (c->tfx > 1) return 0;
        o->tex = c->tpsm == CT32 ? COLOURS : c->tpsm == CT16 ? HALVES : c->tpsm == T8 ? BYTES : c->tpsm == T4 ? NIBBLES : NONE;
        if (!o->tex) return 0;
    }
    if (c->ate && c->atst != 1 && c->afail) return 0;
    o->pass = 0;
    if (c->ate && c->atst != 1) {
        if (pass_test != c->atst + 1 || pass_ref != c->aref) {
            if (++pass_used >= PASSES) gs_wait(), pass_used = 1;
            pass_at = (pass_at + 1) % PASSES;
            for (i = 0; i < 256; i++) {
                s32 a = i, r = c->aref;
                passes[pass_at][i] = c->atst == 2 ? a < r : c->atst == 3 ? a <= r : c->atst == 4 ? a == r : c->atst == 5 ? a >= r : c->atst == 6 ? a > r : c->atst == 7 ? a != r : 0;
            }
            pass_test = c->atst + 1, pass_ref = c->aref;
        }
        o->pass = passes[pass_at];
    }
    o->c = *c, o->pr = pr, o->t0 = ta0, o->t1 = ta1, o->te = aem;
    o->modulate = c->tfx == 0, o->own_alpha = c->tcc;
    if (o->tex < BYTES) return 1;
    n = o->tex == BYTES ? 256 : 16;
    if (pal_time != clut_time || pal_csa != c->csa || pal_cpsm != c->cpsm || pal_ta0 != ta0 || pal_ta1 != ta1 || pal_aem != aem || pal_n < n) {
        if (++pal_used >= PALS) gs_wait(), pal_used = 1;
        pal_at = (pal_at + 1) % PALS;
        for (i = 0; i < n; i++) {
            u32 t = clut[(c->csa * 16 + i) & 511];
            pals[pal_at][i] = c->cpsm == CT32 ? t : c->cpsm == CT24 ? t | (t || !aem ? ta0 : 0) << 24 : wide16(t);
        }
        pal_time = clut_time, pal_csa = c->csa, pal_cpsm = c->cpsm, pal_ta0 = ta0, pal_ta1 = ta1, pal_aem = aem, pal_n = n;
    }
    o->pal = pals[pal_at];
    return 1;
}

static inline __attribute__((always_inline)) u32 dot(const ORDER *o, const int tex, u32 u, u32 v)
{
    u32 tbp = o->c.tbp, tbw = o->c.tbw, n;

    if (tex == COLOURS) return W32[(tbp * 64 + ((v >> 5) * tbw + (u >> 6)) * 2048 + page32[v & 31][u & 63]) & 0xFFFFF];
    if (tex == HALVES) {
        n = W16[(tbp * 128 + ((v >> 6) * tbw + (u >> 6)) * 4096 + page16[v & 63][u & 63]) & 0x1FFFFF];
        return wide15(n) | (n & 0x8000 ? o->t1 : (n & 0x7FFF) || !o->te ? o->t0 : 0) << 24;
    }
    if (tex == BYTES) return o->pal[gs_memory[(tbp * 256 + ((v >> 6) * (tbw >> 1) + (u >> 7)) * 8192 + page8[v & 63][u & 127]) & 0x3FFFFF]];
    n = (tbp * 512 + ((v >> 7) * (tbw >> 1) + (u >> 7)) * 16384 + page4[v & 127][u & 127]) & 0x7FFFFF;
    return o->pal[gs_memory[n >> 1] >> (n & 1) * 4 & 15];
}

/* h has the places in the texture, wrapped already, and the colours: one for each dot, or all with the first one's */
static inline __attribute__((always_inline)) void row_of(const ORDER *k, HAND *h, s32 y, s32 xa, s32 xb, u32 z, const u32 *zs, int many, const int tex, const int modulate, const int blend, const int smooth)
{
    const CTX *c = &k->c;
    const u16 *ft = page32[y & 31], *zt = page32z[y & 31];
    u32 fb = c->fbp * 2048 + (y >> 5) * c->fbw * 2048, zb = c->zbp * 2048 + (y >> 5) * c->fbw * 2048;
    const __m128i zero = _mm_setzero_si128(), most = _mm_set1_epi16(255);
    __m128i colour = _mm_unpacklo_epi8(_mm_cvtsi32_si128(h->colour[xa]), zero);
    u32 alpha = h->colour[xa] >> 24;
    s32 x;

    for (x = xa; x < xb; x++) {
        u32 *d = &W32[(fb + (x >> 6) * 2048 + ft[x & 63]) & 0x1FFFFF], a, t = 0;
        __m128i s;

        if (many) colour = _mm_unpacklo_epi8(_mm_cvtsi32_si128(h->colour[x]), zero), alpha = h->colour[x] >> 24;
        if (tex) {
            if (smooth) {
                __m128i fu = _mm_set1_epi16(h->fu[x]), fv = _mm_set1_epi16(h->fv[x]), gu = _mm_set1_epi16(16 - h->fu[x]), gv = _mm_set1_epi16(16 - h->fv[x]);
#define WIDE(u, v) _mm_unpacklo_epi8(_mm_cvtsi32_si128(dot(k, tex, u, v)), zero)
                __m128i n = _mm_add_epi16(_mm_mullo_epi16(WIDE(h->u[x], h->v[x]), gu), _mm_mullo_epi16(WIDE(h->u1[x], h->v[x]), fu));
                __m128i m = _mm_add_epi16(_mm_mullo_epi16(WIDE(h->u[x], h->v1[x]), gu), _mm_mullo_epi16(WIDE(h->u1[x], h->v1[x]), fu));
                s = _mm_srli_epi16(_mm_add_epi16(_mm_mullo_epi16(n, gv), _mm_mullo_epi16(m, fv)), 8);
                t = _mm_cvtsi128_si32(_mm_packus_epi16(s, s));
            } else t = dot(k, tex, h->u[x], h->v[x]), s = _mm_unpacklo_epi8(_mm_cvtsi32_si128(t), zero);
            if (modulate) s = _mm_min_epi16(_mm_srli_epi16(_mm_mullo_epi16(s, colour), 7), most);
            a = !k->own_alpha ? alpha : modulate ? (u32)_mm_extract_epi16(s, 3) : t >> 24;
        } else s = colour, a = alpha;
        if (k->pass && !k->pass[a]) continue;
        if (k->ztest) {
            u32 o = W32[(zb + (x >> 6) * 2048 + zt[x & 63]) & 0x1FFFFF], zz = zs ? zs[x] : z;
            if (c->ztst == 2 ? zz < o : zz <= o) continue;
        }
        if (blend) {
            __m128i o = _mm_unpacklo_epi8(_mm_cvtsi32_si128(*d), zero);
            if (!a) s = o;
            else s = _mm_add_epi16(_mm_mulhi_epi16(_mm_slli_epi16(_mm_sub_epi16(s, o), 7), _mm_set1_epi16(a << 2)), o);
        }
        *d = (_mm_cvtsi128_si32(_mm_packus_epi16(s, s)) & 0xFFFFFF) | a << 24;
        if (k->zwrite) W32[(zb + (x >> 6) * 2048 + zt[x & 63]) & 0x1FFFFF] = zs ? zs[x] : z;
    }
}

static void row(const ORDER *k, HAND *h, s32 y, s32 xa, s32 xb, u32 z, const u32 *zs, int many)
{
#define ROW(t, m, b, s) case (t) * 8 + (m) * 4 + (b) * 2 + (s): row_of(k, h, y, xa, xb, z, zs, many, t, m, b, s); break
#define ROWS(t) ROW(t, 0, 0, 0); ROW(t, 0, 1, 0); ROW(t, 1, 0, 0); ROW(t, 1, 1, 0); ROW(t, 0, 0, 1); ROW(t, 0, 1, 1); ROW(t, 1, 0, 1); ROW(t, 1, 1, 1)
    if (xa >= xb) return;
    switch (k->tex ? k->tex * 8 + k->modulate * 4 + k->blend * 2 + k->c.mmag : k->blend * 2) {
    ROW(NONE, 0, 0, 0); ROW(NONE, 0, 1, 0);
    ROWS(COLOURS); ROWS(HALVES); ROWS(BYTES); ROWS(NIBBLES);
    }
}

/* where the dot x of the row looks, from sixteenths of a dot of the texture */
#define WRAP_U(n) wrapped(n, c->wms, 1 << c->tw, c->minu, c->maxu)
#define WRAP_V(n) wrapped(n, c->wmt, 1 << c->th, c->minv, c->maxv)
static inline void look_u(HAND *h, const CTX *c, s32 x, s32 u)
{
    if (c->mmag) u -= 8, h->fu[x] = u & 15, h->u1[x] = WRAP_U((u >> 4) + 1);
    h->u[x] = WRAP_U(u >> 4);
}
static inline void look_v(HAND *h, const CTX *c, s32 x, s32 v)
{
    if (c->mmag) v -= 8, h->fv[x] = v & 15, h->v1[x] = WRAP_V((v >> 4) + 1);
    h->v[x] = WRAP_V(v >> 4);
}

static inline s32 up(s32 v) { return (v + 15) >> 4; }

/* the same for a whole row: at has the sixteenths, and gets the dots */
static void look(s32 *at, s32 *next, u8 *part, s32 xa, s32 xb, u32 smooth, u32 mode, s32 size, s32 lo, s32 hi)
{
    s32 x;

    if (smooth) for (x = xa; x < xb; x++) at[x] -= 8, part[x] = at[x] & 15, next[x] = wrapped((at[x] >> 4) + 1, mode, size, lo, hi);
    if (mode == 0) for (x = xa; x < xb; x++) at[x] = at[x] >> 4 & (size - 1);
    else if (mode == 3) for (x = xa; x < xb; x++) at[x] = (at[x] >> 4 & lo) | hi;
    else {
        s32 l = mode == 1 ? 0 : lo, m = mode == 1 ? size - 1 : hi;
        for (x = xa; x < xb; x++) { s32 u = at[x] >> 4; u = u > m ? m : u; at[x] = u < l ? l : u; }
    }
}

/* k and h: the rows of one thread; without them, the whole, a dot at a time */
static void sprite(const CTX *c, u32 pr, const VERTEX *p, const VERTEX *q, const ORDER *k, HAND *h)
{
    float s0, t0, s1, t1, w = q->x - p->x, hh = q->y - p->y;
    s32 xa, xb, ya, yb, x, y;
    const VERTEX *l = q;

    if (pr & 256) s0 = p->u, t0 = p->v, s1 = q->u, t1 = q->v;
    else {
        float qq = q->q ? q->q : 1, sw = 16 << c->tw, sh = 16 << c->th;
        s0 = p->s / qq * sw, t0 = p->t / qq * sh, s1 = q->s / qq * sw, t1 = q->t / qq * sh;
    }
    xa = up(p->x < q->x ? p->x : q->x), xb = up(p->x < q->x ? q->x : p->x), ya = up(p->y < q->y ? p->y : q->y), yb = up(p->y < q->y ? q->y : p->y);
    if (xa < (s32)c->x0) xa = c->x0;
    if (ya < (s32)c->y0) ya = c->y0;
    if (xb > (s32)c->x1 + 1) xb = c->x1 + 1;
    if (yb > (s32)c->y1 + 1) yb = c->y1 + 1;
    if (k) {
        int ready = 0;
        if (xa >= xb) return;
        for (y = ya; y < yb; y++) {
            if (NOT_MINE(y)) { y |= (1 << BAND) - 1; continue; }
            if (!ready) {
                for (x = xa; k->tex && x < xb; x++) look_u(h, c, x, w ? (s32)(s0 + (s1 - s0) * ((x << 4) - p->x) / w) : 0);
                h->colour[xa] = l->r | l->g << 8 | l->b << 16 | l->a << 24;
                ready = 1;
            }
            if (k->tex) {
                look_v(h, c, xa, hh ? (s32)(t0 + (t1 - t0) * ((y << 4) - p->y) / hh) : 0);
                for (x = xa + 1; x < xb; x++) h->v[x] = h->v[xa];
                if (c->mmag) memset(h->fv + xa, h->fv[xa], xb - xa);
                for (x = xa + 1; c->mmag && x < xb; x++) h->v1[x] = h->v1[xa];
            }
            row(k, h, y, xa, xb, l->z, 0, 0);
        }
        return;
    }
    for (y = ya; y < yb; y++) {
        s32 v = hh ? (s32)(t0 + (t1 - t0) * ((y << 4) - p->y) / hh) : 0;
        for (x = xa; x < xb; x++) {
            s32 u = w ? (s32)(s0 + (s1 - s0) * ((x << 4) - p->x) / w) : 0;
            pixel(c, pr, x, y, l->z, l->r, l->g, l->b, l->a, l->f, u, v);
        }
    }
}

static void triangle(const CTX *c, u32 pr, const VERTEX *a, const VERTEX *b, const VERTEX *d, const ORDER *o, HAND *h)
{
    s64 area = (s64)(b->x - a->x) * (d->y - a->y) - (s64)(d->x - a->x) * (b->y - a->y);
    s32 xa, xb, ya, yb, x, y;
    const VERTEX *l = d;
    double inv;

    if (!area) return;
    if (area < 0) { const VERTEX *t = b; b = d, d = t, area = -area; }
    inv = 1.0 / area;
#define LO(m) (a->m < b->m ? (a->m < d->m ? a->m : d->m) : b->m < d->m ? b->m : d->m)
#define HI(m) (a->m > b->m ? (a->m > d->m ? a->m : d->m) : b->m > d->m ? b->m : d->m)
    xa = up(LO(x)), xb = up(HI(x)), ya = up(LO(y)), yb = up(HI(y));
    if (xa < (s32)c->x0) xa = c->x0;
    if (ya < (s32)c->y0) ya = c->y0;
    if (xb > (s32)c->x1 + 1) xb = c->x1 + 1;
    if (yb > (s32)c->y1 + 1) yb = c->y1 + 1;
#define EDGE(p, q) ((s64)((q)->x - (p)->x) * (py - (p)->y) - (s64)((q)->y - (p)->y) * (px - (p)->x))
#define TOP(p, q) ((q)->y < (p)->y || ((q)->y == (p)->y && (q)->x > (p)->x))
    if (o) {
        for (y = ya; y < yb && NOT_MINE(y); y++) y |= (1 << BAND) - 1;
        if (y >= yb || xa >= xb) return;
        /* each value is a plane: its start and what it grows with each dot */
        const VERTEX *e[4] = { a, b, d, a };
        int many = pr & 8 && (a->r != b->r || a->g != b->g || a->b != b->b || a->a != b->a || b->r != d->r || b->g != d->g || b->b != d->b || b->a != d->a), deep = (o->ztest || o->zwrite) && (a->z != b->z || b->z != d->z);
        int flat = a->q == b->q && b->q == d->q, k;
        u32 *zs = h->z;
        double xr = (double)(b->x - a->x), xs = (double)(d->x - a->x), yr = (double)(b->y - a->y), ys = (double)(d->y - a->y);
        u32 one = l->r | l->g << 8 | l->b << 16 | l->a << 24;
#define PLANE(n, va, vb, vd) double n##0 = va, n##x = (((vb) - n##0) * ys - ((vd) - n##0) * yr) * inv * 16, n##y = (((vd) - n##0) * xr - ((vb) - n##0) * xs) * inv * 16
        PLANE(R, (double)a->r, (double)b->r, (double)d->r); PLANE(G, (double)a->g, (double)b->g, (double)d->g);
        PLANE(B, (double)a->b, (double)b->b, (double)d->b); PLANE(A, (double)a->a, (double)b->a, (double)d->a);
        PLANE(Z, (double)a->z, (double)b->z, (double)d->z); PLANE(Q, (double)a->q, (double)b->q, (double)d->q);
        PLANE(S, pr & 256 ? a->u : (double)a->s * (16 << c->tw), pr & 256 ? b->u : (double)b->s * (16 << c->tw), pr & 256 ? d->u : (double)d->s * (16 << c->tw));
        PLANE(T, pr & 256 ? a->v : (double)a->t * (16 << c->th), pr & 256 ? b->v : (double)b->t * (16 << c->th), pr & 256 ? d->v : (double)d->t * (16 << c->th));
        double fx, fy, ex[3], ey[3], e0[3];

        for (k = 0; k < 3; k++) ex[k] = e[k + 1]->x - e[k]->x, ey[k] = (e[k + 1]->y - e[k]->y) * 16.0, e0[k] = (double)(e[k + 1]->y - e[k]->y) * e[k]->x - !TOP(e[k], e[k + 1]);

        for (y = ya; y < yb; y++) {
            if (NOT_MINE(y)) { y |= (1 << BAND) - 1; continue; }
            s32 l0 = xa, l1 = xb, py = y << 4;
            for (k = 0; k < 3; k++) {       /* the dots on the inner side of each edge: w0 - x * w1 >= 0; these numbers divide right as doubles */
                double w0 = (double)ex[k] * (py - e[k]->y) + e0[k], q;
                if (!ey[k]) { if (w0 < 0) l1 = l0; continue; }
                q = w0 / ey[k];
                if (q > 4096) q = 4096;
                if (q < -4096) q = -4096;
                x = (s32)q;
                if (ey[k] > 0) { x -= x > q; if (x + 1 < l1) l1 = x + 1; }
                else { x += x < q; if (x > l0) l0 = x; }
            }
            if (l0 >= l1) continue;
            fy = y - a->y / 16.0, fx = -a->x / 16.0;
            h->colour[l0] = one;
#define AT(n) (n##0 + n##x * fx + n##y * fy)        /* what it would be at the left of the screen */
            if (many) {
                __m128 v = _mm_setr_ps(AT(R) + 0.004, AT(G) + 0.004, AT(B) + 0.004, AT(A) + 0.004), more = _mm_setr_ps(Rx, Gx, Bx, Ax);
                for (x = l0; x < l1; x++) {
                    __m128i n = _mm_cvttps_epi32(_mm_add_ps(v, _mm_mul_ps(more, _mm_set1_ps(x))));
                    n = _mm_packs_epi32(n, n), h->colour[x] = _mm_cvtsi128_si32(_mm_packus_epi16(n, n));
                }
            }
            if (deep) { double z0 = AT(Z); for (x = l0; x < l1; x++) { double v = z0 + Zx * x; zs[x] = v <= 0 ? 0 : v >= 4294967295.0 ? 0xFFFFFFFF : (u32)(s64)v; } }
            if (o->tex) {
                double s0 = AT(S), t0 = AT(T), q0 = AT(Q);
                s32 *u = h->u, *v = h->v;
                if (pr & 256 || flat) {
                    double m = pr & 256 ? 1 : a->q ? 1 / a->q : 1, sx = Sx * m, tx = Tx * m;
                    s0 = s0 * m + 0.02, t0 = t0 * m + 0.02;
                    for (x = l0; x < l1; x++) u[x] = (s32)(s0 + sx * x), v[x] = (s32)(t0 + tx * x);
                } else for (x = l0; x < l1; x++) {
                    double m = q0 + Qx * x;
                    m = m ? 1 / m : 1;
                    u[x] = (s32)((s0 + Sx * x) * m + 0.02), v[x] = (s32)((t0 + Tx * x) * m + 0.02);
                }
                look(u, h->u1, h->fu, l0, l1, c->mmag, c->wms, 1 << c->tw, c->minu, c->maxu);
                look(v, h->v1, h->fv, l0, l1, c->mmag, c->wmt, 1 << c->th, c->minv, c->maxv);
            }
            row(o, h, y, l0, l1, a->z, deep ? zs : 0, many);
        }
        return;
    }
    for (y = ya; y < yb; y++) for (x = xa; x < xb; x++) {
        s32 px = x << 4, py = y << 4, u = 0, v = 0;
        s64 w0 = EDGE(b, d), w1 = EDGE(d, a), w2 = EDGE(a, b);
        double k0, k1, k2;
        u32 r, g, bl, al, f;
        if (w0 < 0 || w1 < 0 || w2 < 0) continue;
        if ((!w0 && !TOP(b, d)) || (!w1 && !TOP(d, a)) || (!w2 && !TOP(a, b))) continue;
        k0 = w0 * inv, k1 = w1 * inv, k2 = w2 * inv;
#define MIX(m) (k0 * a->m + k1 * b->m + k2 * d->m)
        if (pr & 8) r = MIX(r), g = MIX(g), bl = MIX(b), al = MIX(a); else r = l->r, g = l->g, bl = l->b, al = l->a;
        f = pr & 32 ? MIX(f) : 0;
        if (pr & 16) {
            if (pr & 256) u = MIX(u), v = MIX(v);
            else { double q = MIX(q); if (!q) q = 1; u = MIX(s) / q * (16 << c->tw), v = MIX(t) / q * (16 << c->th); }
        }
        pixel(c, pr, x, y, (u32)MIX(z), r, g, bl, al, f, u, v);
    }
}

/* ---- the threads ----
 * The orders go in a ring; every thread goes through all of them, in order, and draws only its own bands of rows. So nobody
 * steps on anybody as long as no order looks at what another of those in the ring draws: then we wait first. */
#define RING 1024
#define HANDS 6
int gs_threads;                             /* tests: how many; 0: as many as it is good to have */
static ORDER ring[RING];
static u32 ring_end;                        /* orders given since the start */
static u32 ring_at[HANDS];                  /* those each thread has done */
static int hands, sleeping;
static HAND *hand[HANDS];
#define SETS 16
static u64 read_pages[SETS], drawn_pages[SETS];   /* the 8 KB pages the orders in the ring look at, and draw on */
static u32 aim[3];                          /* where they draw: one place, or places apart */
#ifdef _WIN32
static CRITICAL_SECTION lock;
static CONDITION_VARIABLE more;
#define LOCK() EnterCriticalSection(&lock)
#define UNLOCK() LeaveCriticalSection(&lock)
#define SLEEP() SleepConditionVariableCS(&more, &lock, INFINITE)
#define WAKE() WakeAllConditionVariable(&more)
#define REST() SwitchToThread()
#else
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t more = PTHREAD_COND_INITIALIZER;
#define LOCK() pthread_mutex_lock(&lock)
#define UNLOCK() pthread_mutex_unlock(&lock)
#define SLEEP() pthread_cond_wait(&more, &lock)
#define WAKE() pthread_cond_broadcast(&more)
#define REST() sched_yield()
#endif

static void draw_until(HAND *h, u32 end)
{
    u32 at = ring_at[h->me];

    while (at != end) {
        const ORDER *o = &ring[at % RING];
        if (o->triangle) triangle(&o->c, o->pr, &o->v[0], &o->v[1], &o->v[2], o, h);
        else sprite(&o->c, o->pr, &o->v[0], &o->v[1], o, h);
        __atomic_store_n(&ring_at[h->me], ++at, __ATOMIC_RELEASE);
    }
}

#ifdef _WIN32
static DWORD WINAPI worker(void *p)
#else
static void *worker(void *p)
#endif
{
    HAND *h = p;
    int idle = 0;

    for (;;) {
        u32 end = __atomic_load_n(&ring_end, __ATOMIC_SEQ_CST);
        if (end != ring_at[h->me]) { draw_until(h, end); idle = 0; continue; }
        if (++idle < 2000) { _mm_pause(); continue; }
        LOCK();
        __atomic_add_fetch(&sleeping, 1, __ATOMIC_SEQ_CST);
        while (__atomic_load_n(&ring_end, __ATOMIC_SEQ_CST) == ring_at[h->me]) SLEEP();
        __atomic_sub_fetch(&sleeping, 1, __ATOMIC_SEQ_CST);
        UNLOCK();
        idle = 0;
    }
    return 0;
}

static void wake(void) { if (__atomic_load_n(&sleeping, __ATOMIC_SEQ_CST)) { LOCK(); WAKE(); UNLOCK(); } }

static void hands_start(void)
{
    int i, n;
#ifdef _WIN32
    SYSTEM_INFO info;
    GetSystemInfo(&info), n = info.dwNumberOfProcessors;
    InitializeCriticalSection(&lock), InitializeConditionVariable(&more);
#else
    n = sysconf(_SC_NPROCESSORS_ONLN);
#endif
    if (n > 2) n = (n + 1) / 2;             /* two of them are often one core */
    if (gs_threads) n = gs_threads;
    hands = n < 1 ? 1 : n > HANDS ? HANDS : n;
    for (i = 0; i < hands; i++) hand[i] = calloc(1, sizeof(HAND)), hand[i]->me = i, hand[i]->all = hands;
    for (i = 1; i < hands; i++) {
#ifdef _WIN32
        CloseHandle(CreateThread(0, 262144, worker, hand[i], STACK_SIZE_PARAM_IS_A_RESERVATION, 0));
#else
        pthread_t t;
        pthread_create(&t, 0, worker, hand[i]);
#endif
    }
    port_log("drawing with %d threads\n", hands);
}

static void gs_wait(void)                   /* until all is drawn */
{
    int i, n;

    if (!hands || ring_end == ring_at[0]) return;
    wake();
    draw_until(hand[0], ring_end);
    for (i = 1; i < hands; i++) for (n = 0; __atomic_load_n(&ring_at[i], __ATOMIC_ACQUIRE) != ring_end; n++) if (n < 4000) _mm_pause(); else REST();
    memset(read_pages, 0, sizeof read_pages), memset(drawn_pages, 0, sizeof drawn_pages);
    pal_used = pass_used = 0;
}

static void clut_ready(u32 page)            /* a palette nobody is still drawing */
{
    int i;
    for (i = 0; i < 2; i++, page++) if (drawn_pages[page >> 6 & (SETS - 1)] >> (page & 63) & 1) { gs_wait(); return; }
}

static void pages_add(u64 *set, u32 from, u32 to)
{
    if (to - from >= 512) { memset(set, 0xFF, 8 * SETS); return; }
    for (; from < to; from++) set[from >> 6 & (SETS - 1)] |= 1ull << (from & 63);
}
static int pages_meet(const u64 *a, const u64 *b)
{
    int i;
    for (i = 0; i < SETS; i++) if (a[i] & b[i]) return 1;
    return 0;
}
static u32 pages_end(u32 psm, u32 bp, u32 bw, u32 w, u32 h)     /* a picture's last page, and one more; never less than it takes */
{
    int narrow = psm == T8 || psm == T4;
    u32 ph = psm == T4 ? 7 : psm == CT16 || psm == CT16S || psm == Z16 || psm == Z16S || psm == T8 ? 6 : 5;
    u32 rows = (h + (1 << ph) - 1) >> ph, wide = (w + 63) >> (narrow ? 7 : 6);
    return (bp + 31) / 32 + (rows ? rows - 1 : 0) * (narrow ? bw >> 1 : bw) + wide + 1;
}
static u32 page_time[512], now_time = 1;    /* when each page was last written, for the textures the card keeps */
static void look_first(u32 from, u32 to);
static void look_all(void);
static void look_first(u32 from, u32 to)    /* the processor is about to write there */
{
    now_time++;
    if (to > from + 512) to = from + 512;
    { u32 i; for (i = from; i < to; i++) page_time[i & 511] = now_time; }
    if (gs_card) return;
    u64 p[SETS] = { 0 };
    pages_add(p, from, to);
    if (pages_meet(p, read_pages) || pages_meet(p, drawn_pages)) gs_wait();
}

/* ---- the graphics card ---- */
int gs_card;
typedef struct { u32 tbp, tbw, tpsm, tw, th, a0, a1, ae, x, y, w, h, made, used, most, text, at, looks; u64 pal, what; } KEPT;     /* x, y, w, h: the part it has; text: 1 and the picture of hd.h; at: signs_tile */
static KEPT kept[CARD_SLOTS];
static u16 kept_at[4096], kept_what[4096];  /* by a sum of where it was, and of what it has: a place in kept, and 1 */
static u32 kept_dots;                       /* in all of them */
#define KEPT_MOST (32u << 20)               /* 128 MB in the card */
static u32 card_frame;

/* ---- what the game sends to this memory ----
 * It sends the same textures again in every frame, several of them to the same place in turn: more than a million dots in the main menu. The card has them already, so with it
 * they are only written here if somebody is to read them. Each one is a SENT, known by its place and by a number for what it has; of each block of the memory (256 bytes) there
 * is whose it is (owner) and whose is what is really written in it (there): 0, nobody's that is known, and the memory is right. What is not written is kept in `data`, from the second time on. */
typedef struct { u64 to, size, what; u8 *data; u16 *blocks; int n, whole; } SENT;
#define BLOCKS (512 * 32)
#define SENT_MOST 2048
#define SENT_LEAST 4096                     /* bytes: what is smaller is written, unless it is there. They are palettes, that are read */
#define SENT_KEPT (32 << 20)
static SENT sent_all[SENT_MOST];
static u16 owner[BLOCKS], there[BLOCKS], part_of[BLOCKS];      /* 1 + which of them; and which of its blocks */
static u32 sent_kept;
static int waiting;                         /* there may be some that are not written */
static u64 sum_of(const u8 *p, u32 n);

static void block_put(const SENT *s, int i)            /* one of its blocks, from data to the memory. They are whole ones */
{
    u32 bp = s->to >> 32 & 0x3FFF, bw = s->to >> 48 & 63, psm = s->to >> 56 & 63, x0 = s->to & 0x7FF, y0 = s->to >> 16 & 0x7FF, w = s->size & 0xFFF;
    u32 wide = psm == CT32 ? 8 : psm == T4 ? 32 : 16, high = psm == CT32 || psm == CT16 ? 8 : 16, sx = i % (w / wide) * wide, sy = i / (w / wide) * high, x, y;

    for (y = sy; y < sy + high; y++) switch (psm) {
    case CT32: for (x = sx; x < sx + 8; x++) W32[at32(bp, bw, x0 + x, y0 + y) & 0xFFFFF] = ((const u32 *)s->data)[y * w + x]; break;
    case CT16: for (x = sx; x < sx + 16; x++) W16[at16(bp, bw, x0 + x, y0 + y) & 0x1FFFFF] = ((const u16 *)s->data)[y * w + x]; break;
    case T8: for (x = sx; x < sx + 16; x++) gs_memory[at8(bp, bw, x0 + x, y0 + y) & 0x3FFFFF] = s->data[y * w + x]; break;
    default:
        for (x = sx; x < sx + 32; x += 2) {            /* the two of a byte are not together */
            u32 a = at4(bp, bw, x0 + x, y0 + y) & 0x7FFFFF, b = at4(bp, bw, x0 + x + 1, y0 + y) & 0x7FFFFF, v = s->data[(y * w + x) / 2];
            gs_memory[a >> 1] = (gs_memory[a >> 1] & ~(15 << (a & 1) * 4)) | (v & 15) << (a & 1) * 4;
            gs_memory[b >> 1] = (gs_memory[b >> 1] & ~(15 << (b & 1) * 4)) | v >> 4 << (b & 1) * 4;
        }
    }
}
static void blocks_need(u32 from, u32 n)               /* somebody is to read those */
{
    u32 b;
    if (!waiting) return;
    if (n >= BLOCKS) n = BLOCKS, waiting = 0;
    for (; n; n--, from++) if (b = from & (BLOCKS - 1), owner[b] != there[b]) block_put(&sent_all[owner[b] - 1], part_of[b]), there[b] = owner[b];
}
static void blocks_known(u32 from, u32 n)              /* they are written by somebody else: in part, maybe */
{
    u32 b;
    blocks_need(from, n);
    if (n > BLOCKS) n = BLOCKS;
    for (; n; n--, from++) b = from & (BLOCKS - 1), owner[b] = there[b] = 0;
}
static void look_all(void) { look_first(0, 512), memset(owner, 0, sizeof owner), memset(there, 0, sizeof there), waiting = 0; }       /* the memory is another one */
static void sent_forget(SENT *s)
{
    int i, me = s - sent_all + 1;
    for (i = 0; i < s->n; i++) {
        u32 b = s->blocks[i];
        if (owner[b] == me) blocks_known(b, 1);
        else if (there[b] == me) there[b] = 0;
    }
    if (s->data) free(s->data), s->data = 0, sent_kept -= (s->size & 0xFFF) * (s->size >> 32 & 0xFFF);
    s->n = 0;
}

/* 1: there is nothing to write. And if it has to be, who it is of is known here already */
static int sent(const u8 *p, u32 bytes, u32 bits)
{
    u32 bp = bitblt >> 32 & 0x3FFF, bw = bitblt >> 48 & 63, psm = bitblt >> 56 & 63, x0 = trxpos >> 32 & 0x7FF, y0 = trxpos >> 48 & 0x7FF, w = trxreg & 0xFFF, h = trxreg >> 32 & 0xFFF;
    u32 all = w * h * bits / 8, wide, high, x, y;
    u64 to = (bitblt >> 32) << 32 | y0 << 16 | x0, size = trxreg & 0xFFF00000FFFull, what;
    u8 rest[32] = { 0 };
    SENT *s;
    int i, me, is;

    if (!gs_card || trx_x || trx_y || !h || (w * h * bits & 7) || bytes < all || (psm != CT32 && psm != CT16 && psm != T8 && psm != T4)) return -1;
    memcpy(rest, p + (all & ~31u), all & 31);
    what = sum_of(p, all & ~31u) * 0x9E3779B97F4A7C15ull ^ sum_of(rest, 32);
    s = &sent_all[(u32)((to ^ size * 0x9E3779B97F4A7C15ull ^ what) * 0xC2B2AE3D27D4EB4Full >> 53) & (SENT_MOST - 1)], me = s - sent_all + 1;
    is = s->n && s->to == to && s->size == size && s->what == what;
    if (is) {
        for (i = 0; i < s->n && owner[s->blocks[i]] == me; i++) {}
        if (i == s->n) return 1;                       /* and nothing over it since */
        if (s->whole && all >= SENT_LEAST) {
            if (!s->data) {
                if (sent_kept + w * h > SENT_KEPT) for (i = 0; i < SENT_MOST; i++) if (&sent_all[i] != s && sent_all[i].data) sent_forget(&sent_all[i]);
                if ((s->data = malloc(all))) memcpy(s->data, p, all), sent_kept += w * h;
            }
            if (s->data) {
                for (i = 0; i < s->n; i++) owner[s->blocks[i]] = me, part_of[s->blocks[i]] = i;
                waiting = 1;
                return 2;
            }
        }
    } else {
        sent_forget(s);
        wide = psm == CT32 ? 8 : psm == T4 ? 32 : 16, high = psm == CT32 || psm == CT16 ? 8 : 16;
        s->to = to, s->size = size, s->what = what, s->whole = !(x0 % wide || y0 % high || w % wide || h % high);
        for (y = y0 & ~(high - 1), i = 0; y < y0 + h; y += high) i += (x0 + w + wide - 1) / wide - x0 / wide;
        if (i > BLOCKS || !(s->blocks = realloc(s->blocks, i * sizeof *s->blocks))) return -1;
        for (y = y0 & ~(high - 1); y < y0 + h; y += high) for (x = x0 & ~(wide - 1); x < x0 + w; x += wide)
            s->blocks[s->n++] = (psm == CT32 ? at32(bp, bw, x, y) >> 6 : psm == CT16 ? at16(bp, bw, x, y) >> 7 : psm == T8 ? at8(bp, bw, x, y) >> 8 : at4(bp, bw, x, y) >> 9) & (BLOCKS - 1);
    }
    for (i = 0; i < s->n; i++) {
        if (!s->whole) blocks_need(s->blocks[i], 1);
        owner[s->blocks[i]] = there[s->blocks[i]] = me, part_of[s->blocks[i]] = i;
    }
    return 0;
}

_Static_assert(CARD_OWN == HD_SHEETS, "port.h's CARD_OWN is how many pictures hd.h has");
static int hd_there[CARD_OWN];                        /* the card has hd.c's pictures: which of each */
static int places_for;
static int hd_of[CARD_OWN], hd_rows[CARD_OWN];      /* the one that is on its way, and how much of it has gone */
void gs_card_new(void) { blocks_need(0, BLOCKS), look_first(0, 512), memset(hd_there, 0, sizeof hd_there), memset(hd_of, 0, sizeof hd_of), memset(kept, 0, sizeof kept), memset(kept_at, 0, sizeof kept_at), memset(kept_what, 0, sizeof kept_what), kept_dots = 0, places_for = 0; }

/* a number for what a piece of the video memory has; n: a multiple of 32 */
static u64 sum_of(const u8 *p, u32 n)
{
    __m128i a = _mm_set_epi32(0x9E3779B1, 0x85EBCA77, 0xC2B2AE3D, 0x27D4EB2F), b = _mm_set_epi32(0x165667B1, 0x9E3779B9, 0x1B873593, 0xCC9E2D51);
    const __m128i k = _mm_set_epi32(0x7C9A8F35, 0x2545F491, 0x5BD1E995, 0x1F83D9AB);
    u64 r[2];

    if (n >= 1024) {                        /* four at a time: each step has to wait for the one before it, and the processor can do the others meanwhile */
        __m128i s[8];
        int i;
        for (i = 0; i < 4; i++) s[i] = _mm_add_epi32(a, _mm_set1_epi32(i * 0x3C6EF35F)), s[i + 4] = _mm_add_epi32(b, _mm_set1_epi32(i * 0x19660D01));
#define STEP(i) { __m128i x = _mm_loadu_si128((const __m128i *)(p + 32 * i)), y = _mm_loadu_si128((const __m128i *)(p + 32 * i + 16)), u = _mm_xor_si128(_mm_add_epi32(x, s[i]), k), v = _mm_xor_si128(_mm_add_epi32(y, s[i + 4]), k); \
            s[i] = _mm_add_epi64(_mm_add_epi64(_mm_mul_epu32(u, _mm_srli_epi64(u, 32)), _mm_shuffle_epi32(s[i], 0x39)), y); \
            s[i + 4] = _mm_add_epi64(_mm_add_epi64(_mm_mul_epu32(v, _mm_srli_epi64(v, 32)), _mm_shuffle_epi32(s[i + 4], 0x93)), x); }
        for (; n >= 128; n -= 128, p += 128) { STEP(0) STEP(1) STEP(2) STEP(3) }
#undef STEP
        return sum_of((const u8 *)s, sizeof s) * 0x9E3779B97F4A7C15ull ^ sum_of(p, n);
    }
    for (; n >= 32; n -= 32, p += 32) {
        __m128i x = _mm_loadu_si128((const __m128i *)p), y = _mm_loadu_si128((const __m128i *)(p + 16)), u = _mm_xor_si128(_mm_add_epi32(x, a), k), v = _mm_xor_si128(_mm_add_epi32(y, b), k);
        a = _mm_add_epi64(_mm_add_epi64(_mm_mul_epu32(u, _mm_srli_epi64(u, 32)), _mm_shuffle_epi32(a, 0x39)), y);
        b = _mm_add_epi64(_mm_add_epi64(_mm_mul_epu32(v, _mm_srli_epi64(v, 32)), _mm_shuffle_epi32(b, 0x93)), x);
    }
    _mm_storeu_si128((__m128i *)r, _mm_xor_si128(a, _mm_shuffle_epi32(b, 0x4E)));
    return (r[0] ^ r[0] >> 29) * 0x9E3779B97F4A7C15ull ^ (r[1] ^ r[1] >> 31) * 0xC2B2AE3D27D4EB4Full;
}

static const u32 *looked;                    /* the dots of a new texture, 256 wide */
static int dot_white(int x, int y) { return (looked[y * 256 + x] & 0xE0E0E0) == 0xE0E0E0 && looked[y * 256 + x] >> 24 >= 0x70; }
static u32 looked_w = 256;
static unsigned dot_seen(int x, int y)
{
    u32 c = looked[y * looked_w + x];
    return c >> 24 ? 0xFF000000 | (c & 255) << 16 | (c & 0xFF00) | (c >> 16 & 255) : 0;
}

/* The pictures of the main menu, known by a sum of some of their dots (HD_NAMES: with what mainmenu.c writes in it). solid: the alpha of what there is */
static const struct { u8 tex, tw, th, which, solid; u64 sum; } menus[] = {
    { BYTES, 8, 9, HD_NAMES, 64, 0xf01a03a0c9efdeeaull }, { BYTES, 8, 9, HD_WHEEL, 64, 0x8b0652ea9b9db98bull }, { NIBBLES, 8, 8, HD_RING, 128, 0x4f751f72e8a20759ull },
    { BYTES, 8, 8, HD_BONES, 255, 0x2554919901b93159ull }, { BYTES, 10, 9, HD_COMPLETE, 64, 0x4539f447ed726d3eull },
    { BYTES, 8, 9, HD_LISTS, 64, 0x6e4b2645ad731e00ull }, { BYTES, 8, 9, HD_BATTLE, 64, 0x45fa24d67789aaaaull }, { BYTES, 8, 9, HD_SCREEN, 64, 0x537f82e69c01b9b3ull },
    { BYTES, 8, 9, HD_KEYS, 64, 0x3efaa3a10c511066ull }, { BYTES, 8, 9, HD_RESULTS, 64, 0x1d8d61f24b2c2d0full }, { BYTES, 8, 9, HD_RANKLIST, 64, 0xa887892a470366acull }, { BYTES, 8, 9, HD_FACES, 128, 0x61a1db219f054f84ull },
    { BYTES, 8, 9, HD_PRACTICE, 64, 0xc1185d0b3aac7b63ull },
    { BYTES, 8, 9, HD_CHALLENGE, 64, 0x0da8ca87d273d2f9ull },
    { BYTES, 8, 9, HD_BLANK, 64, 0xbb1cf3322f41ca05ull },
    { BYTES, 8, 9, HD_BACK, 64, 0x83fb7432b2e36863ull },
    { BYTES, 8, 9, HD_DONE, 64, 0x5740a6b4a4f13363ull },
    { BYTES, 8, 9, HD_GALLERY, 64, 0xdb0f22bc48ef8aeeull },
    { BYTES, 8, 9, HD_COMMAND, 64, 0xc5c755f539aa1575ull },
    { BYTES, 8, 9, HD_CARD, 64, 0 },                             /* its sum is port_card_sum: the picture is made here (cards.c) */
    { BYTES, 8, 9, HD_TITLES, 64, 1 },                           /* and port_titles_sum */
    { NIBBLES, 10, 9, HD_PHRASES, 128, 0x1f4794ed18f7c827ull },
    { BYTES, 8, 9, HD_FACES1, 128, 0x7232cb6796791ed6ull },
    { BYTES, 8, 9, HD_FACES1, 128, 0x6505d2216791ed6ull }, { BYTES, 8, 9, HD_FACES, 128, 0x62583bb09f054f84ull },       /* the same two in RANKING, half as solid */
    { BYTES, 8, 9, HD_CSET, 128, 0x7bfec6ffff024088ull } };        /* the last one: only of its first 384 lines, under them there is the colour being changed */
#define MENUS (int)(sizeof menus / sizeof *menus)
static u32 solid_of(int which) { int i; for (i = 0; i < MENUS && menus[i].which != which; i++) {} return i < MENUS ? menus[i].solid : 128; }
static const ORDER *whose;
static u32 whole_dot(int x, int y) { return whose->tex == COLOURS ? dot(whose, COLOURS, x, y) : whose->tex == BYTES ? dot(whose, BYTES, x, y) : dot(whose, NIBBLES, x, y); }
static unsigned menu_dot(int x, int y)
{
    u32 c = whole_dot(x, y);
    return c >> 24 ? 0xFF000000 | (c & 255) << 16 | (c & 0xFF00) | (c >> 16 & 255) : 0;
}
static unsigned time_much(int x, int y) { u32 a = whole_dot(x, y) >> 24; a = a > 127 ? 255 : a * 2; return a ? 0xFF000000 | a * 0x10101u : 0; }
static unsigned menu_much(int x, int y) { u32 a = whole_dot(x, y) >> 24; return a ? 0xFF000000 | a * 0x10101u : 0; }     /* it is white: how much of it */
static int menu_of(const ORDER *o)
{
    u64 sum = 14695981039346656037ull;
    u32 i, at = 12345, w = 1 << o->c.tw, h = 1 << o->c.th;

    if (o->tex == COLOURS && w == 128 && h == 128) {                /* what turns around the time in a fight */
        whose = o;
        if ((i = hd_large(128, 128, time_much))) hd_keep(i - 1, 128, 128, time_much);
        return i;
    }
    for (i = 0; i < MENUS && !(menus[i].tex == o->tex && menus[i].tw == o->c.tw && menus[i].th == o->c.th); i++) {}
    if (i == MENUS) return 0;
    whose = o;
    if (w > 640) w = 640;                                           /* of the frame: at its right there are names that change */
    if (h == 512 && w == 640) h = 480;
again:
    for (i = 0; i < 1500; i++) at = at * 1103515245 + 12345, sum = (sum ^ whole_dot((at >> 8) % w, (at >> 19) % h)) * 1099511628211ull;
    for (i = 0; i < MENUS; i++) if (menus[i].sum == sum || (menus[i].which == HD_CARD && port_card_sum == sum) || (menus[i].which == HD_TITLES && port_titles_sum == sum)) {
        hd_keep(menus[i].which, 1 << o->c.tw, 1 << o->c.th, menus[i].which == HD_BONES ? menu_much : menu_dot);
        return 1 + menus[i].which;
    }
    if (o->tex == BYTES && w == 256 && h == 512) { h = 384, at = 12345, sum = 14695981039346656037ull; goto again; }
    return 0;
}

/* a part of a large sheet: the first time, the rest of the sheet may have been still to come */
/* a number for what a texture has, by whose its blocks are, without reading it. 0: of some it is not known */
static int blocks_sum(const ORDER *o, u32 x0, u32 y0, u32 w, u32 h, u64 *to)
{
    const CTX *c = &o->c;
    u32 psm = c->tpsm, wide = psm == CT32 ? 8 : psm == T4 ? 32 : 16, high = psm == CT32 || psm == CT16 ? 8 : 16, x, y, b;
    u64 sum = 14695981039346656037ull;

    if (psm != CT32 && psm != CT16 && psm != T8 && psm != T4) return 0;
    for (y = y0 & ~(high - 1); y < y0 + h; y += high) for (x = x0 & ~(wide - 1); x < x0 + w; x += wide) {
        const SENT *s;
        b = (psm == CT32 ? at32(c->tbp, c->tbw, x, y) >> 6 : psm == CT16 ? at16(c->tbp, c->tbw, x, y) >> 7 : psm == T8 ? at8(c->tbp, c->tbw, x, y) >> 8 : at4(c->tbp, c->tbw, x, y) >> 9) & (BLOCKS - 1);
        if (!owner[b]) return 0;
        s = &sent_all[owner[b] - 1];
        if (!s->whole) return 0;
        sum = (sum ^ s->what ^ s->to ^ s->size << 20 ^ part_of[b]) * 1099511628211ull, sum ^= sum >> 29;
    }
    *to = sum;
    return 1;
}

static void look_again(KEPT *k, const ORDER *o)
{
    if (!k->text && k->h < 1u << k->th && k->looks < 8 && k->used != card_frame) k->looks++, k->text = menu_of(o);
}

static void card_strong(void);
static u32 last_is[17], last_slot;           /* what the last one was, and 1 + where it is */
static int card_slot(const ORDER *o, u32 ua, u32 ub, u32 va, u32 vb)      /* with the dots from ua to ub and from va to vb */
{
    static u32 dots[1024 * 1024];
    static const u32 *pal_was;
    static u32 pal_time;
    static u64 pal;
    const CTX *c = &o->c;
    u32 w = 1 << c->tw, h = 1 << c->th, p = c->tbp >> 5, end, time = 0, x, y, x0 = 0, y0 = 0, most = 0, sum, worst, where;
    u64 what;
    int i, n;
    KEPT *k;

    if (o->tex >= BYTES) {
        if (o->pal != pal_was || pal_time != clut_time) {
            for (pal = 14695981039346656037ull, i = 0, n = o->tex == BYTES ? 256 : 16; i < n; i++) pal = (pal ^ o->pal[i]) * 1099511628211ull;
            pal_was = o->pal, pal_time = clut_time;
        }
    }
    if (w > 256) x0 = ua & ~127, w = ((ub + 128) & ~127) - x0;      /* of the large ones, only the part */
    if (h > 256) y0 = va & ~127, h = ((vb + 128) & ~127) - y0;
    sum = (x0 / 128 * 977 + y0 / 128 * 1409 + w * 13 + h * 11 + c->tbp * 31 + c->tpsm * 7 + c->tw * 3 + c->th * 5 + (o->tex >= BYTES ? (u32)(pal >> 20) : 0)) & 4095;
    {   /* most times it is the one of the triangle before */
        u32 is[17] = { c->tbp, c->tbw, c->tpsm, c->tw, c->th, x0, y0, w, h, o->tex, o->t0, o->t1, o->te, (u32)pal, (u32)(pal >> 32), now_time, card_frame };
        if (last_slot && !memcmp(is, last_is, sizeof is)) return last_slot - 1;
        memcpy(last_is, is, sizeof is), last_slot = 0;
    }
    end = pages_end(c->tpsm, c->tbp, c->tbw, w, h);
    if (end > p + 512) end = p + 512;
    for (; p < end; p++) if (page_time[p & 511] > time) time = page_time[p & 511];
    if (kept_at[sum]) {
        k = &kept[i = kept_at[sum] - 1];
        if (k->tbp == c->tbp && k->tbw == c->tbw && k->tpsm == c->tpsm && k->tw == c->tw && k->th == c->th && k->x == x0 && k->y == y0 && k->w == w && k->h == h && k->made >= time && k->made &&
            (o->tex >= BYTES ? k->pal == pal : o->tex == COLOURS || (k->a0 == o->t0 && k->a1 == o->t1 && k->ae == o->te))) { look_again(k, o), k->used = card_frame; last_slot = i + 1; return i; }
    }
    /* it was written since, but the game sends the same textures in every frame: has it changed? */
    where = sum;
    if (blocks_sum(o, x0, y0, w, h, &what)) what = (what ^ pal * (o->tex >= BYTES)) * 0x9E3779B97F4A7C15ull, what ^= what >> 32, what ^= (u64)c->tbp << 40;
    else {
        u32 ph = c->tpsm == T4 ? 7 : c->tpsm == CT32 ? 5 : 6, stride = c->tpsm == T4 || c->tpsm == T8 ? c->tbw >> 1 : c->tbw, pw = c->tpsm == T4 || c->tpsm == T8 ? 7 : 6;
        u32 from, size, r0 = y0 >> ph, r1 = (y0 + h - 1) >> ph;
        for (what = pal * (o->tex >= BYTES), y = r0; y <= r1; y++) {
            from = (c->tbp * 256 + (y * stride + (x0 >> pw)) * 8192) & 0x3FFFFF, size = (((x0 + w - 1) >> pw) - (x0 >> pw) + 1) * 8192;
            blocks_need(from >> 8, size >> 8);
            if (from + size > 0x400000) size = 0x400000 - from;
            what = (what ^ sum_of(gs_memory + from, size)) * 0x9E3779B97F4A7C15ull, what ^= what >> 32;
        }
        what ^= (u64)c->tbp << 40;          /* a palette and a place in the page go with it */
    }
    sum = (u32)(what >> 16) & 4095;
    if (kept_what[sum]) {
        k = &kept[i = kept_what[sum] - 1];
        if (k->made && k->what == what && k->tbp == c->tbp && k->tbw == c->tbw && k->tpsm == c->tpsm && k->tw == c->tw && k->th == c->th && k->x == x0 && k->y == y0 && k->w == w && k->h == h &&
            (o->tex >= BYTES ? k->pal == pal : o->tex == COLOURS || (k->a0 == o->t0 && k->a1 == o->t1 && k->ae == o->te))) {
            k->used = card_frame, k->made = now_time, kept_at[where] = i + 1;
            look_again(k, o);
            return i;
        }
    }
    for (;;) {                              /* the one not used for longest; if they take too much, more of them go */
        for (n = 0, i = -1, worst = ~0u; n < CARD_SLOTS - CARD_OWN; n++) {
            if (!kept[n].made && kept_dots + w * h <= KEPT_MOST) { i = n; break; }
            if (kept[n].made && kept[n].used < worst) worst = kept[n].used, i = n;
        }
        if (kept[i].made) {
            if (kept[i].used == card_frame) card_strong(), card_flush();
            kept_dots -= kept[i].w * kept[i].h, kept[i].made = 0;
            if (kept_dots + w * h > KEPT_MOST) { card_texture(i, 1, 1, 0); continue; }
        }
        break;
    }
    k = &kept[i];
    if (waiting) blocks_need((c->tbp & ~31u), (pages_end(c->tpsm, c->tbp, c->tbw, 1 << c->tw, 1 << c->th) - (c->tbp >> 5)) * 32);
#define ALL(t) for (y = 0; y < h; y++) for (x = 0; x < w; x++) { u32 d = dot(o, t, x0 + x, y0 + y); dots[y * w + x] = d; if (d > most) most = d; }
    switch (o->tex) { case COLOURS: ALL(COLOURS); break; case HALVES: ALL(HALVES); break; case BYTES: ALL(BYTES); break; default: ALL(NIBBLES); }
    k->tbp = c->tbp, k->tbw = c->tbw, k->tpsm = c->tpsm, k->tw = c->tw, k->th = c->th, k->a0 = o->t0, k->a1 = o->t1, k->ae = o->te, k->pal = pal, k->x = x0, k->y = y0, k->w = w, k->h = h, kept_dots += w * h;
    k->made = now_time, k->used = card_frame, k->most = most >> 24;
    k->text = k->at = k->looks = 0;
    if (signs_new && (o->tex == HALVES || o->tex == COLOURS) && c->tw <= 8 && c->th <= 8 && w >= 64 && h >= 64) {
        int which = 0;
        k->at = signs_tile((unsigned *)dots, w, h, o->tex == COLOURS, &which), k->text = k->at ? 1 + which : 0;
    }
    if (w == 256 && h == 256 && c->tw == 8 && c->th == 8) {
        if (o->tex == NIBBLES && (looked = dots, hd_letters(dot_white))) hd_keep(HD_LETTERS, 256, 256, dot_seen), k->at = 1, k->text = 1 + HD_LETTERS;
    }
    if (!k->text) k->text = menu_of(o);
    if (!k->text && o->tex == BYTES && w == 256 && h == 256 && c->tw == 8 && c->th == 8 && (looked = dots, k->at = portrait_look(dot_seen))) k->text = 1 + HD_PORTRAIT;
    if (!k->text && w == 128 && h == 128 && c->tw == 7 && c->th == 7 && (looked = dots, looked_w = 128, k->at = portrait_team_look(dot_seen), looked_w = 256, k->at)) k->text = 1 + HD_TEAM;
    if (!k->text && o->tex == COLOURS && w == 64 && h == 64 && c->tw == 6 && c->th == 6 && (looked = dots, looked_w = 64, k->at = logo_look(dot_seen), looked_w = 256, k->at)) k->text = 1 + HD_LOGO;
    if (!k->text && o->tex == BYTES && w == 32 && h == 32 && c->tw == 5 && c->th == 5 && (looked = dots, looked_w = 32, k->at = hd_tile(dot_seen), looked_w = 256, k->at)) k->text = 1 + HD_EDIT;
    k->what = what, kept_at[where] = i + 1, kept_what[sum] = i + 1;
    card_texture(i, w, h, dots);
    return i;
}

/* Blending above 128 goes past white and black: the console stops there, and the card has to be told, with the same shape
 * again. It waits for the ones that follow with the same colours, to do them all together. */
static CARD_DOT *strong;
static int strong_n, strong_most;
static CARD_HOW strong_how;
static void round_draw(void);
static void card_strong(void)
{
    int n;

    round_draw();
    n = strong_n;
    if (!n) return;
    strong_n = 0;
    strong_how.blend = 2, memcpy(card_add(&strong_how, n), strong, n * sizeof *strong);
    strong_how.blend = 3, memcpy(card_add(&strong_how, n), strong, n * sizeof *strong);
}

/* hd.c's pictures, to the card. One of them is up to 64 MB, and whole it held the game some 100 ms: so they go in parts, one or two in each frame, and are not used until all of it is there */
#define HD_PART (64 * 1024 * 8)                      /* dots: 2 MB */
static int hd_waits = -1;                           /* one that this frame asked for */
double gs_hd_ms;                                    /* what it has taken, for the log */
static int hd_send(int which, int dots)             /* so many dots more. 1: all of it is there */
{
    static u32 p[HD_PART];
    const HD *b = &hd[which];
    u32 w = b->w * b->times, h = b->h * b->times, solid = solid_of(which), y, k, rows = sizeof p / 4 / w;
    double from = window_clock();

    if (hd_of[which] != b->made) hd_of[which] = b->made, hd_rows[which] = 0;
    card_strong(), card_flush();
    for (y = hd_rows[which]; y < h && dots > 0; y += rows, dots -= w * rows) {
        if (rows > h - y) rows = h - y;
        for (k = 0; k < w * rows; k++) { u32 c = b->dots[y * w + k]; p[k] = ((c >> 24) * solid + 127) / 255 << 24 | (c & 0xFF00) | (c >> 16 & 255) | (c & 255) << 16; }
        card_texture_rows(CARD_SLOTS - CARD_OWN + which, w, h, y, rows, p);
    }
    hd_rows[which] = y;
    if (y >= h) hd_there[which] = b->made, hd_of[which] = 0;
    gs_hd_ms += window_clock() - from;
    return y >= h;
}
static int hd_next(void)                            /* of those that were seen not long ago, the last one that the card has not got; -1: none */
{
    int i, n = -1;
    if (!options.filter || card_times() < 2) return -1;
    for (i = 0; i < HD_PORTRAIT; i++) if (hd[i].dots && hd[i].times && hd_there[i] != hd[i].made && hd_last(i) && (n < 0 || hd_last(i) > hd_last(n))) n = i;
    if (n < 0 && hd[HD_SMALL].dots && hd[HD_SMALL].times && hd_there[HD_SMALL] != hd[HD_SMALL].made) n = HD_SMALL;       /* it is made long before it is seen */
    if (n < 0 && hd[HD_ICONS].dots && hd[HD_ICONS].times && hd_there[HD_ICONS] != hd[HD_ICONS].made) n = HD_ICONS;
    return n;
}
int gs_hd_waits(void) { int n; return gs_card && (n = hd_next()) >= 0 && n != HD_SMALL && n != HD_ICONS; }
/* The largest ones have their place in the card's memory from the start, in black. That memory is asked for in blocks of 64 MB (SDL, with Vulkan): one more in the middle of the
 * select screen held the game 41 ms, and 22 more to put the others in order */
static int places_n;
static double places_ms, places_worst;
static int hd_places(void)                          /* one in each picture. 1: this one had one to do */
{
    static const short which[] = { HD_SIGNS, HD_SELECT, HD_ORDER, HD_SMALL, HD_WIN };
    static const u32 nothing;
    int times = card_times() > 4 ? 4 : card_times(), i, h;
    double from;

    if (places_for != times) places_for = times, places_n = 0, places_ms = places_worst = 0;
    if (!options.filter || times < 2 || places_n >= (int)(sizeof which / sizeof *which) || port_frames < 3) return 0;
    i = which[places_n++], h = i == HD_SMALL ? portrait_small_high() : hd_high(i, i == HD_WIN ? 512 : 1024);
    from = window_clock();
    if (!hd_there[i] && hd_of[i] == 0 && h > 0) card_texture_rows(CARD_SLOTS - CARD_OWN + i, 1024 * times, h * times, 0, 0, &nothing);     /* without a dot yet */
    from = window_clock() - from, places_ms += from, places_worst = from > places_worst ? from : places_worst;
    if (places_n == sizeof which / sizeof *which) port_log("the card's memory for the HD texts: %.0f ms, %.0f the longest\n", places_ms, places_worst);
    return 1;
}
static void hd_parts(void)                          /* once in each picture */
{
    if (hd_places()) return;
    int n = hd_waits >= 0 && hd[hd_waits].dots && hd[hd_waits].times ? hd_waits : hd_next(), parts = curtain >= 1 ? 3 : hd_waits >= 0 ? 2 : 1;       /* nobody sees anything: faster */
    hd_waits = -1;
    if (n >= 0) hd_send(n, parts * HD_PART);
}

/* A piece drawn from its last dot to its first, as a mirror does: the console asks for the dot at the left edge of each of the screen's, so a dot of the picture goes on from there to the
 * right as any other. In smaller steps it would go to the left of there: the gauges of 1P, that are 2P's in a mirror, had a line between their edge and what fills them. How much to add */
static float back_u, back_v;

/* A text of the game: its place in the picture of hd.c, if it is there. a: the part of the piece it reads. With the same dots of the
 * screen and one texture for another, it costs the card the same */
static int card_hd(int slot, const float *a, CARD_DOT *d, int n, CARD_HOW *how)
{
    int t = kept[slot].at - 1, which = kept[slot].text - 1;
    int own, i, N;
    const HD *b;
    int tiled = which == HD_SIGNS || (which >= HD_SELECT && which <= HD_WIN) || (which >= HD_CONTINUE && which != HD_PHRASES && which != HD_EDIT && which < HD_PORTRAIT);
    float small[4];
    float x = tiled ? (t & 3) * 256 : 0, y = tiled ? (t >> 2) * 256 : 0, dx, dy;      /* a tells of the whole texture, not of the part that is kept */

    if (which < 0 || !options.filter || card_times() < 2) return 0;
    if (which == HD_PORTRAIT) which = portrait_sheet(kept[slot].at, card_times());
    else if (which == HD_TEAM) which = portrait_team(kept[slot].at, card_times());
    else if (which == HD_LOGO) which = logo_sheet(card_times()), x = LOGO_X(kept[slot].at), y = LOGO_Y(kept[slot].at);
    else if (which == HD_EDIT) x = (t & 15) * 32, y = (t >> 4) * 32;
    if (which >= 0 && portrait_icon(which, card_times(), x + a[0], y + a[2], x + a[1], y + a[3], &dx, &dy)) which = HD_ICONS;
    if (which < 0 || which == HD_FACES1 || (which < HD_PORTRAIT && !hd_ready(which, card_times()))) return 0;
    own = CARD_SLOTS - CARD_OWN + which; b = &hd[which];
    if (which == HD_HOW) {                              /* the band under the text is some black dots across all the screen: they are as good as they were, and here they would have the edge of what is beside them */
        float x0 = d[0].x, x1 = x0, u0 = d[0].u, u1 = u0;
        for (i = 1; i < n; i++) x0 = fminf(x0, d[i].x), x1 = fmaxf(x1, d[i].x), u0 = fminf(u0, d[i].u), u1 = fmaxf(u1, d[i].u);
        if (x1 - x0 > 6 * (u1 - u0)) return 0;
    }
    if (which == HD_BATTLE) {
        /* BGM LEVEL's piece goes on past the picture's end */
        static const struct { short from, to, y, end; } less[] = { { 96, 288, 320, 256 } };
        for (i = 0; i < 1; i++) if (fabsf(a[0] - less[i].from) < 1 && fabsf(a[1] - less[i].to) < 1 && fabsf(a[2] - less[i].y) < 1) {
            float x0 = d[0].x, x1 = x0, u0 = d[0].u, u1 = u0, wide;
            int k;
            for (k = 1; k < n; k++) x0 = fminf(x0, d[k].x), x1 = fmaxf(x1, d[k].x), u0 = fminf(u0, d[k].u), u1 = fmaxf(u1, d[k].u);
            wide = (x1 - x0) / (u1 - u0);
            for (k = 0; k < n; k++) if (d[k].u > less[i].end) d[k].x -= (d[k].u - less[i].end) * wide, d[k].u = less[i].end;
            small[0] = a[0], small[1] = less[i].end, small[2] = a[2], small[3] = a[3], a = small;
            break;
        }
    }
    if (which != HD_ICONS && !hd_place(which, x + a[0], y + a[2], x + a[1], y + a[3], &dx, &dy)) {
        if (which == HD_SIGNS) {
            if ((which = portrait_gauge(card_times(), x + a[0], y + a[2], x + a[1], y + a[3], &dx, &dy)) < 0) which = logo_small(card_times(), x + a[0], y + a[2], x + a[1], y + a[3], &dx, &dy);
        }
        else which = which == HD_SELECT && portrait_small(card_times(), x + a[0], y + a[2], x + a[1], y + a[3], &dx, &dy) ? HD_SMALL : -1;
        if (which < 0) return 0;
        own = CARD_SLOTS - CARD_OWN + which; b = &hd[which];
    }
    if (hd_there[which] != b->made) {
        if (which == HD_SMALL) { if (!hd_there[which] || !portrait_small_same) { hd_waits = which; return 0; } }
        else if (!hd_there[which] && (which < HD_PORTRAIT || which == HD_ICONS) && b->w * b->times * b->h * b->times > HD_PART) { hd_waits = which; return 0; }      /* the game's own are still seen: it goes in parts (hd_parts) */
        else hd_send(which, 1 << 30);
    }
    /* the ring of the face in play is in two pieces, and the first shows a dot of the second: this goes on from there, or there would be a step in
     * the circle. So is that of the power, at the left */
    if (which == HD_SIGNS) {
        float x0 = x + a[0], x1 = x + a[1], y1 = y + a[3], tall = a[3] - a[2];
        if (tall > 90 ? y1 < 201 && ((x0 > 247 && x1 < 297) || (x0 > 303 && x1 < 353)) : tall > 46 && y1 > 250 && y1 < 257 && x0 > 215 && x1 < 257) dx += d[0].x < 320 ? 1.0f / b->times : 1;        /* 1P: beside one in a mirror */
    }
    for (N = b->times, i = 0; i < n; i++) {
        if (which == HD_NAMES || which == HD_WHEEL || (which >= HD_LISTS && which <= HD_FACES) || tiled || which >= HD_TIME) {      /* they ask from the middle of the first dot */
            if (fabsf(d[i].u - floorf(d[i].u) - 0.5f) < 0.01f) d[i].u -= 0.5f;
            if (fabsf(d[i].v - floorf(d[i].v) - 0.5f) < 0.01f) d[i].v -= 0.5f;
        }
        d[i].u = (d[i].u + x + dx + back_u) * N + 0.5f, d[i].v = (d[i].v + y + dy + back_v) * N + 0.5f;     /* the shader's smooth dots are from middle to middle */
    }
    how->slot = own, how->look = 2, how->blend = 1, how->own_alpha = 1, how->test = 0;
    if (which == HD_ICONS && kept[slot].most <= 64) {       /* one sheet for all of them: how solid it is goes in the corners */
        for (i = 0; i < n; i++) d[i].c[3] = (d[i].c[3] + 1) / 2;
        return 64;
    }
    return solid_of(which);
}

/* "Complete" is in a picture as large as the screen: only that piece of it, over the picture. From its triangle with the first corner; and again after
 * the second one, that is where the word is and has just gone over it */
static void card_complete(int slot, const CARD_DOT *d, const float *a, CARD_HOW how)
{
    static const float at[4] = { 500, 600, 438, 458 };
    static const u8 corner[6][2] = { { 0, 2 }, { 1, 2 }, { 0, 3 }, { 0, 3 }, { 1, 2 }, { 1, 3 } };
    static CARD_DOT q[6];
    static u32 when;
    int i;
    float x0 = 0, x1 = 0, y0 = 0, y1 = 0, first = 0;

    if (a[0] > at[0] || a[1] < at[1] || a[2] > at[2] || a[3] < at[3]) return;
    for (i = 0; i < 3; i++) {
        if (d[i].u == a[0]) x0 = d[i].x;
        if (d[i].u == a[1]) x1 = d[i].x;
        if (d[i].v == a[2]) y0 = d[i].y;
        if (d[i].v == a[3]) y1 = d[i].y;
        if (d[i].u == a[0] && d[i].v == a[2]) first = 1;
    }
    if (!first) {
        CARD_DOT again[6];
        memcpy(again, q, sizeof q);
        if (when == card_frame && card_hd(slot, at, again, 6, &how)) memcpy(card_add(&how, 6), again, sizeof again);
        return;
    }
    when = card_frame;
    for (i = 0; i < 6; i++) {
        q[i] = d[0], q[i].u = at[corner[i][0]], q[i].v = at[corner[i][1]];
        q[i].x = x0 + (q[i].u - a[0]) * (x1 - x0) / (a[1] - a[0]), q[i].y = y0 + (q[i].v - a[2]) * (y1 - y0) / (a[3] - a[2]);
    }
    {
        CARD_DOT one[6];
        memcpy(one, q, sizeof q);
        if (card_hd(slot, at, one, 6, &how)) memcpy(card_add(&how, 6), one, sizeof one);
    }
}

static void card_put(const CARD_HOW *how, const CARD_DOT *d, int n, int most)
{
    if (strong_n && memcmp(how, &strong_how, sizeof *how)) card_strong();
    memcpy(card_add(how, n), d, n * sizeof *d);
    if (how->blend && most > 128) {
        if (strong_n + n > strong_most) strong = realloc(strong, (strong_most = strong_most * 2 + 3000) * sizeof *strong);
        memcpy(strong + strong_n, d, n * sizeof *d), strong_n += n, strong_how = *how;
    }
}

/* What turns behind the PS2 version's menu is of flat rings of some 48 sides, which are seen. Its triangles are kept until there are no more
 * of them; then each side goes through more points, on the curve that it makes with the sides before and after it. The triangles are in
 * strips, two for each side: of its three edges, the one that is not of the strip's zigzag is the ring's */
#define ROUND 4                         /* pieces of a side */
#define SIDES 8192
typedef struct { CARD_HOW how; CARD_DOT d[3]; int most; signed char side; int at[3], edge[3]; } ROUND_ONE;       /* at: its spots. edge: 1 + the side across from each corner */
typedef struct { float x, y; } SPOT;
typedef struct { SPOT a, b; signed char bent; SPOT on[ROUND - 1]; int next_a, next_b, at_a, at_b; float curve; char other; } SIDE;       /* next: the others that have its a, and its b: 2 * side + end, and 1. at: its two spots */
typedef struct { SPOT p; int sides; } PLACE;           /* each point there is, once, and the last side that has it */
static ROUND_ONE *rounds;
static int rounds_n, rounds_most;
static SIDE *sides;
static PLACE *spots;
static int sides_n, spots_n, *side_at, *spot_at;

static int same(const CARD_DOT *a, const CARD_DOT *b) { return a->x == b->x && a->y == b->y; }
static u32 spot_sum(float x, float y) { return ((u32)(s32)(x * 16) * 73856093u ^ (u32)(s32)(y * 16) * 19349663u) >> 7 & (SIDES - 1); }

static int spot_of(const CARD_DOT *d)              /* -1: there are too many */
{
    u32 k;
    for (k = spot_sum(d->x, d->y); spot_at[k]; k = (k + 1) & (SIDES - 1)) if (spots[spot_at[k] - 1].p.x == d->x && spots[spot_at[k] - 1].p.y == d->y) return spot_at[k] - 1;
    if (spots_n >= SIDES / 2) return -1;
    spots[spots_n] = (PLACE){ { d->x, d->y }, 0 };
    return (spot_at[k] = ++spots_n) - 1;
}

static int side_of(int p, int q, int make)         /* between two spots. 1 and which, 0: none */
{
    SPOT a, b;
    u32 k;
    if (p < 0 || q < 0) return 0;
    a = spots[p].p, b = spots[q].p;
    if (a.x > b.x || (a.x == b.x && a.y > b.y)) { SPOT t = a; int o = p; a = b; b = t; p = q; q = o; }
    for (k = ((u32)p * 2654435761u ^ (u32)q * 0x85EBCA77u) >> 19; side_at[k]; k = (k + 1) & (SIDES - 1)) if (sides[side_at[k] - 1].at_a == p && sides[side_at[k] - 1].at_b == q) return side_at[k];
    if (!make || sides_n >= SIDES / 2) return 0;
    {
        SIDE *s = &sides[sides_n];
        s->a = a; s->b = b; s->at_a = p; s->at_b = q; s->bent = -1; s->other = 0;
        s->next_a = spots[p].sides; spots[p].sides = 2 * sides_n + 1;
        s->next_b = spots[q].sides; spots[q].sides = 2 * sides_n + 2;
    }
    return side_at[k] = ++sides_n;
}

/* the ring goes from `from` to `at`: where to after that? The side that turns least */
static int goes_on(int from, int at, SPOT *to)
{
    SPOT a = spots[at].p;
    float x = a.x - spots[from].p.x, y = a.y - spots[from].p.y, best = 0.9f, all = x * x + y * y;       /* 25 degrees */
    int i;
    for (i = spots[at].sides; i; ) {
        const SIDE *s = &sides[(i - 1) >> 1];
        int end = (i - 1) & 1, who = end ? s->at_a : s->at_b;
        i = end ? s->next_b : s->next_a;
        if (who != from) {
            float u = spots[who].p.x - a.x, v = spots[who].p.y - a.y, c = x * u + y * v;
            if (c > 0 && (c /= sqrtf(all * (u * u + v * v))) > best) best = c, *to = spots[who].p;
        }
    }
    return best > 0.9f;
}

static void bend(SIDE *s)
{
    SPOT p[4];
    float t[4], turn = 0, back = 0, far = hypotf(s->b.x - s->a.x, s->b.y - s->a.y);
    int n = 0, i, j, k, first;

    s->bent = 0;
    if (far < 1) return;
    if (goes_on(s->at_b, s->at_a, &p[0])) n = 1, back = (s->a.x - p[0].x) * (s->b.y - s->a.y) - (s->a.y - p[0].y) * (s->b.x - s->a.x);
    first = n;
    p[n++] = s->a; p[n++] = s->b;
    if (goes_on(s->at_a, s->at_b, &p[n])) turn = (s->b.x - s->a.x) * (p[n].y - s->b.y) - (s->b.y - s->a.y) * (p[n].x - s->b.x), n++;
    if (n < 3 || turn * back < 0) return;           /* alone, or it is no ring */
    for (t[0] = 0, i = 1; i < n; i++) t[i] = t[i - 1] + hypotf(p[i].x - p[i - 1].x, p[i].y - p[i - 1].y);
    for (k = 0; k < ROUND - 1; k++) {
        float at = t[first] + far * (k + 1) / ROUND, x = 0, y = 0;
        for (i = 0; i < n; i++) {
            float w = 1;
            for (j = 0; j < n; j++) if (j != i) w *= (at - t[j]) / (t[i] - t[j]);
            x += p[i].x * w; y += p[i].y * w;
        }
        s->on[k].x = x; s->on[k].y = y;
        if (hypotf(x - s->a.x - (s->b.x - s->a.x) * (k + 1) / ROUND, y - s->a.y - (s->b.y - s->a.y) * (k + 1) / ROUND) > far * 0.12f) return;
    }
    s->curve = fabsf(n == 4 ? turn + back : 2 * (turn + back)) / (far * far);
    if (s->other && (n < 4 || fabsf(turn) > 2 * fabsf(back) || fabsf(back) > 2 * fabsf(turn))) return;     /* a spoke that goes through the middle */
    if (s->curve > 0.02f) s->bent = 1;             /* and not a straight line that goes on */
}

static void round_keep(const CARD_HOW *how, const CARD_DOT *d, int most)
{
    if (rounds_n == rounds_most) rounds = realloc(rounds, (rounds_most = rounds_most * 2 + 2048) * sizeof *rounds);
    rounds[rounds_n].how = *how; memcpy(rounds[rounds_n].d, d, 3 * sizeof *d); rounds[rounds_n++].most = most;
}

/* The disc behind the menu is ten layers, each less than 1 of the console's depth before the one under it, and each corner is rounded to a
 * whole number: bent, their triangles are others and one layer goes through another. They come from the furthest to the nearest, so all go
 * in the disc's own plane, each a little nearer than the one before. What is not of that plane stays as it is */
#define UNIT 4294967296.0
static int plane_of(int n, const double *at, double far, double *to, const double (*spot)[4])       /* only with those that were not further than that from the one before */
{
    double m[3][4] = { { 0 } }, f;
    int i, j, k, l, used = 0;
    for (i = 0; i < n; i++) {
        const CARD_DOT *d = rounds[i].d;
        if (fabs(at[i]) > far) continue;
        if (d[0].z > 0.5 || d[1].z > 0.5 || d[2].z > 0.5) continue;       /* behind who looks */
        for (used++, j = 0; j < 3; j++) {
            const double *v = spot[i * 3 + j];
            for (k = 0; k < 3; k++) for (l = 0; l < 4; l++) m[k][l] += v[k] * v[l];
        }
    }
    for (k = 0; k < 3; k++) {
        if (fabs(m[k][k]) < 1e-9) return 0;
        for (j = 0; j < 3; j++) if (j != k) for (f = m[j][k] / m[k][k], l = 0; l < 4; l++) m[j][l] -= f * m[k][l];
    }
    for (k = 0; k < 3; k++) to[k] = m[k][3] / m[k][k];
    return used;
}
static void round_flat(int n)
{
    static const double far[] = { 1, 400, 60, 20, 9, 9 };
    static double *at, (*spot)[4];
    static int most;
    double p[3], first = 0, last = 0;
    int i, j, k, pass, own = 0, done = 0, few;

    if (n < 200) return;
    if (n > most) at = realloc(at, (most = n + 1000) * sizeof *at), spot = realloc(spot, most * 3 * sizeof *spot);
    for (i = 0; i < n; i++) for (at[i] = 0, j = 0; j < 3; j++) spot[i * 3 + j][0] = rounds[i].d[j].x - 320, spot[i * 3 + j][1] = rounds[i].d[j].y - 240, spot[i * 3 + j][2] = 1, spot[i * 3 + j][3] = rounds[i].d[j].z * UNIT;
    for (pass = 0; pass < 6; pass++) {
        if (plane_of(n, at, far[pass], p, (const double (*)[4])spot) < 100) return;
        for (i = 0; i < n; i++) for (at[i] = 0, j = 0; j < 3; j++) at[i] += (spot[i * 3 + j][3] - p[0] * spot[i * 3 + j][0] - p[1] * spot[i * 3 + j][1] - p[2]) / 3;
    }
    for (i = 0; i < n; i++) own += fabs(at[i]) <= 9;
    if (own * 2 < n || (few = own / 20) < 5) return;
    for (i = k = 0; k < few; i++) if (fabs(at[i]) <= 9) first += at[i] / few, k++;
    for (i = n - 1, k = 0; k < few; i--) if (fabs(at[i]) <= 9) last += at[i] / few, k++;
    if (last > first - 1) last = first - 1;
    for (i = 0; i < n; i++) if (fabs(at[i]) <= 9) {
        CARD_DOT *d = rounds[i].d;
        double off = p[2] + first + (last - first) * done++ / own;
        if (at[i] < last - 2) off = p[2] + at[i];           /* it is over all of them */
        for (j = 0; j < 3; j++) d[j].z = (p[0] * (d[j].x - 320) + p[1] * (d[j].y - 240) + off) / UNIT;
    }
}

static void round_draw(void)
{
    int n = rounds_n, i, k, j;

    if (!n) return;
    rounds_n = 0;
    round_flat(n);
    if (!sides) sides = malloc(SIDES / 2 * sizeof *sides), side_at = malloc(SIDES * sizeof *side_at), spot_at = malloc(SIDES * sizeof *spot_at), spots = malloc(SIDES / 2 * sizeof *spots);
    memset(side_at, 0, SIDES * sizeof *side_at); memset(spot_at, 0, SIDES * sizeof *spot_at); sides_n = spots_n = 0;
    for (i = 0; i < n; i++) {               /* side: the corner that is across from it */
        const CARD_DOT *d = rounds[i].d, *e = i + 1 < n ? rounds[i + 1].d : 0, *b = i ? rounds[i - 1].d : 0;
        k = -1;
        if (e && same(&e[0], &d[0]) && same(&e[1], &d[2])) k = 0;
        else if (e && same(&e[0], &d[2]) && same(&e[1], &d[1])) k = 1;
        else if (b && same(&d[0], &b[0]) && same(&d[1], &b[2])) k = 1;
        else if (b && same(&d[0], &b[2]) && same(&d[1], &b[1])) k = 0;
        rounds[i].side = k;
        for (j = 0; j < 3; j++) {           /* most of its corners are of the one before: they go in strips */
            int was = !b ? 3 : same(&d[j], &b[0]) ? 0 : same(&d[j], &b[1]) ? 1 : same(&d[j], &b[2]) ? 2 : 3;
            rounds[i].at[j] = was < 3 ? rounds[i - 1].at[was] : spot_of(&d[j]);
            rounds[i].edge[j] = -1;
        }
        if (k >= 0) {
            const int *at = rounds[i].at;
            rounds[i].edge[k] = side_of(at[(k + 1) % 3], at[(k + 2) % 3], 1);
            j = sides_n;
            if ((rounds[i].edge[k ? 0 : 2] = side_of(at[k], at[k ? 2 : 1], 1)) && sides_n > j) sides[j].other = 1;          /* and its other one: the third is what divides the piece */
        }
    }
    for (i = 0; i < n; i++) {
        const CARD_DOT *d = rounds[i].d, *a, *b;
        CARD_DOT q[ROUND * 3], last;
        SIDE *s = 0;
        double zx, zy;
        int best;
        for (best = -1, j = 0; j < 3; j++) {
            k = (rounds[i].side + j + 3) % 3;
            if ((k = rounds[i].edge[k] >= 0 ? rounds[i].edge[k] : side_of(rounds[i].at[(k + 1) % 3], rounds[i].at[(k + 2) % 3], 0))) {
                SIDE *t = &sides[k - 1];
                if (t->bent < 0) bend(t);
                if (t->bent > 0 && (best < 0 || t->curve > s->curve)) s = t, best = j;
            }
        }
        j = best < 0 ? 3 : best;
        if (j == 3) { card_put(&rounds[i].how, d, 3, rounds[i].most); continue; }
        k = (rounds[i].side + j + 3) % 3;
        a = &d[(k + 1) % 3]; b = &d[(k + 2) % 3];
        {   /* it is flat: how far each point is, by the triangle's plane */
            double x1 = d[1].x - d[0].x, y1 = d[1].y - d[0].y, z1 = (double)d[1].z - d[0].z, x2 = d[2].x - d[0].x, y2 = d[2].y - d[0].y, z2 = (double)d[2].z - d[0].z, all = x1 * y2 - x2 * y1;
            if (fabs(all) < 0.5) { card_put(&rounds[i].how, d, 3, rounds[i].most); continue; }
            zx = (z1 * y2 - z2 * y1) / all; zy = (z2 * x1 - z1 * x2) / all;
        }
        last = *a;
        for (j = 1; j <= ROUND; j++) {
            float t = j / (float)ROUND;
            CARD_DOT next = *b;
            if (j < ROUND) {
                const SPOT *o = &s->on[a->x == s->a.x && a->y == s->a.y ? j - 1 : ROUND - 1 - j];
                int c;
                next.x = o->x, next.y = o->y, next.z = d[0].z + (o->x - d[0].x) * zx + (o->y - d[0].y) * zy, next.u = a->u + (b->u - a->u) * t, next.v = a->v + (b->v - a->v) * t;
                for (c = 0; c < 4; c++) next.c[c] = (u8)(a->c[c] + (b->c[c] - a->c[c]) * t + 0.5f);
            }
            q[j * 3 - 3] = d[k]; q[j * 3 - 2] = last; q[j * 3 - 1] = next; last = next;
        }
        card_put(&rounds[i].how, q, ROUND * 3, rounds[i].most);
    }
}

static void card_order(const ORDER *o, const VERTEX *v, int three)
{
    const CTX *c = &o->c;
    CARD_HOW how = { c->fbp, 0, 0, 0, 0, o->blend, 0, 0, o->ztest ? c->ztst : 0, o->zwrite };
    static const u8 corner[6][2] = { { 0, 0 }, { 1, 0 }, { 0, 1 }, { 0, 1 }, { 1, 0 }, { 1, 1 } };
    CARD_DOT d[6];
    u32 most;
    int i, n = three ? 3 : 6, sign = 0, complete = -1, round = 0, text;
    CARD_DOT whole[3];
    float part[4];

    for (i = 0; i < n; i++) {
        const VERTEX *p = &v[three ? i : corner[i][0]], *q = &v[three ? i : corner[i][1]], *l = three ? (o->pr & 8 ? p : &v[2]) : &v[1];
        d[i].x = p->x / 16.0f, d[i].y = q->y / 16.0f, d[i].z = (4294967296.0 - (three ? p : l)->z) / 4294967296.0;
        d[i].c[0] = l->r, d[i].c[1] = l->g, d[i].c[2] = l->b, d[i].c[3] = l->a;
        if (o->pr & 256) d[i].u = p->u / 16.0f, d[i].v = q->v / 16.0f;
        else d[i].u = p->s / (p->q ? p->q : 1) * (1 << c->tw), d[i].v = q->t / (q->q ? q->q : 1) * (1 << c->th);
    }
    if (o->pass) how.test = c->atst ? c->atst : 1, how.against = c->aref;
    if (o->tex) {
        float a[4] = { d[0].u, d[0].u, d[0].v, d[0].v };
        s32 k[4], w = (1 << c->tw) - 1, h = (1 << c->th) - 1;
        for (i = 1; i < n; i++) {
            if (d[i].u < a[0]) a[0] = d[i].u;
            if (d[i].u > a[1]) a[1] = d[i].u;
            if (d[i].v < a[2]) a[2] = d[i].v;
            if (d[i].v > a[3]) a[3] = d[i].v;
        }
        for (i = 0; i < 4; i++) k[i] = (s32)a[i] + (i & 1 ? 1 : -1), k[i] = k[i] < 0 ? 0 : k[i] > (i < 2 ? w : h) ? (i < 2 ? w : h) : k[i];
        how.look = c->mmag ? 2 : 1, how.modulate = o->modulate, how.own_alpha = o->own_alpha, how.slot = card_slot(o, k[0], k[1], k[2], k[3]), text = how.slot;
        back_u = back_v = 0;
        if (!three && d[0].x != d[5].x && d[0].y != d[5].y) {
            float u = (d[5].u - d[0].u) / (d[5].x - d[0].x), v = (d[5].v - d[0].v) / (d[5].y - d[0].y), step = 1 - 1.0f / card_times();
            if (u < 0) back_u = -u * step;
            if (v < 0) back_v = -v * step;
        }
        if (kept[how.slot].text == 1 + HD_COMPLETE) { if (three) complete = how.slot, memcpy(whole, d, sizeof whole), memcpy(part, a, sizeof part); }
        else sign = kept[how.slot].text && card_hd(how.slot, a, d, n, &how);
        round = three && options.filter && card_times() > 1 && (kept[text].text == 1 + HD_RING || kept[text].text == 1 + HD_BONES);
        for (i = 0; !sign && i < n; i++) d[i].u += back_u - kept[how.slot].x, d[i].v += back_v - kept[how.slot].y;
        back_u = back_v = 0;
    }
    most = v[1].a;
    if (three) most = v[2].a, most = o->pr & 8 && v[0].a > most ? v[0].a : most, most = o->pr & 8 && v[1].a > most ? v[1].a : most;
    if (o->tex && o->own_alpha) most = o->modulate ? most * (sign ? sign : kept[how.slot].most) >> 7 : sign ? sign : kept[how.slot].most;
    if (round) { round_keep(&how, d, most); return; }
    round_draw();
    card_put(&how, d, n, most);
    if (complete >= 0) card_complete(complete, whole, part, how);
}

static void draw(const CTX *c, u32 pr, const VERTEX *v, int three)
{
    ORDER *o;
    u64 look[SETS] = { 0 }, on[SETS] = { 0 }, deep[SETS] = { 0 };
    s32 ya = v[0].y < v[1].y ? v[0].y : v[1].y, yb = v[0].y < v[1].y ? v[1].y : v[0].y;

    if (!hands && !gs_card) hands_start();
    if (!gs_card && waiting) blocks_need(0, BLOCKS);
    if (three) ya = v[2].y < ya ? v[2].y : ya, yb = v[2].y > yb ? v[2].y : yb;
    ya >>= 4, yb = (yb + 15) >> 4;
    if (ya < (s32)c->y0) ya = c->y0;
    if (yb > (s32)c->y1 + 1) yb = c->y1 + 1;
    if (ya >= yb) return;
    if (gs_card) {
        static ORDER one;
        static int told;
        if (order_of(&one, c, pr)) card_order(&one, v, three);
        else if (!told++) port_log("frame %u: something the card does not draw (%X)\n", port_frames, pr);
        return;
    }
    if (ring_end - ring_at[0] >= RING - 1) gs_wait();
    o = &ring[ring_end % RING];
    if (!order_of(o, c, pr)) {
        gs_wait();
        if (three) triangle(c, pr, &v[0], &v[1], &v[2], 0, 0); else sprite(c, pr, &v[0], &v[1], 0, 0);
        return;
    }
    o = &ring[ring_end % RING];
    o->triangle = three, o->v[0] = v[0], o->v[1] = v[1];
    if (three) o->v[2] = v[2];
    pages_add(on, c->fbp + (ya >> 5) * c->fbw, c->fbp + (((yb - 1) >> 5) + 1) * c->fbw);
    if (o->ztest || o->zwrite) pages_add(deep, c->zbp + (ya >> 5) * c->fbw, c->zbp + (((yb - 1) >> 5) + 1) * c->fbw);
    if (o->tex) pages_add(look, c->tbp >> 5, pages_end(c->tpsm, c->tbp, c->tbw, c->wms > 1 ? 1024 : 1 << c->tw, c->wmt == 2 ? c->maxv + 1 : c->wmt == 3 ? 1024 : 1 << c->th));
    if (pages_meet(look, on) || pages_meet(look, deep) || pages_meet(on, deep)) {       /* it looks at itself: one thread, in its order */
        HAND *h = hand[0];
        gs_wait();
        h->all = 1;
        if (three) triangle(&o->c, pr, &v[0], &v[1], &v[2], o, h); else sprite(&o->c, pr, &v[0], &v[1], o, h);
        h->all = hands;
        return;
    }
    if (pages_meet(look, drawn_pages) || pages_meet(on, read_pages) || pages_meet(deep, read_pages) ||
        ((aim[0] != c->fbp || aim[1] != c->fbw || aim[2] != c->zbp) && (pages_meet(on, drawn_pages) || pages_meet(deep, drawn_pages)))) gs_wait();
    aim[0] = c->fbp, aim[1] = c->fbw, aim[2] = c->zbp;
    {
        int i;
        for (i = 0; i < SETS; i++) read_pages[i] |= look[i], drawn_pages[i] |= on[i] | deep[i];
    }
    __atomic_store_n(&ring_end, ring_end + 1, __ATOMIC_SEQ_CST);
    if (ring_end % 32 == 0) wake();
}

static void line(const CTX *c, u32 pr, const VERTEX *a, const VERTEX *b)
{
    s32 dx = (b->x - a->x) / 16, dy = (b->y - a->y) / 16, n = abs(dx) > abs(dy) ? abs(dx) : abs(dy), i;

    for (i = 0; i < (n ? n : 1); i++) {
        float k = n ? (float)i / n : 0;
        s32 x = (a->x + (b->x - a->x) * k) / 16, y = (a->y + (b->y - a->y) * k) / 16;
        if (x < (s32)c->x0 || x > (s32)c->x1 || y < (s32)c->y0 || y > (s32)c->y1) continue;
#define L(m) (pr & 8 ? (u32)(a->m + ((float)b->m - a->m) * k) : b->m)
        pixel(c, pr & ~16u, x, y, b->z, L(r), L(g), L(b), L(a), b->f, 0, 0);
    }
}

static void vertex(u32 x, u32 y, u32 z, u32 f, int kick)
{
    static const u8 need[8] = { 1, 2, 2, 3, 3, 3, 2, 3 };
    u32 pr = prmodecont ? prim : (prim & 7) | (prmode & ~7u), type = prim & 7;
    const CTX *c = &ctx[pr >> 9 & 1];
    VERTEX *q = &queue[queued++], t[3];

    q->x = (s32)x - (s32)c->ofx, q->y = (s32)y - (s32)c->ofy, q->z = z, q->r = now.r, q->g = now.g, q->b = now.b, q->a = now.a, q->f = f;
    q->s = now_s, q->t = now_t, q->q = now.q, q->u = now_u, q->v = now_v;
    if (queued < need[type]) return;
    memcpy(t, queue, sizeof t);
    switch (type) {
    case 2: queue[0] = queue[1], queued = 1; break;
    case 4: queue[0] = queue[1], queue[1] = queue[2], queued = 2; break;
    case 5: queue[1] = queue[2], queued = 2; break;
    default: queued = 0;
    }
    if (!kick) return;
    if (type < 3) { if (gs_card) return; gs_wait(); }
    switch (type) {
    case 0: if (t[0].x >> 4 >= (s32)c->x0 && t[0].x >> 4 <= (s32)c->x1 && t[0].y >> 4 >= (s32)c->y0 && t[0].y >> 4 <= (s32)c->y1)
                pixel(c, pr & ~16u, t[0].x >> 4, t[0].y >> 4, t[0].z, t[0].r, t[0].g, t[0].b, t[0].a, 0, 0, 0);
            break;
    case 1: case 2: line(c, pr, &t[0], &t[1]); break;
    case 3: case 4: case 5: draw(c, pr, t, 1); break;
    case 6:
        if (!(pr & 16)) {                   /* it wipes or tints the picture from side to side of its 448 lines: of the 480 */
            VERTEX *a = &t[t[0].y > t[1].y], *b = &t[t[0].y <= t[1].y];
            if (a->y <= ABOVE * 16 && b->y >= (ABOVE + 448) * 16) a->y = a->y > 0 ? 0 : a->y, b->y = b->y < 480 * 16 ? 480 * 16 : b->y;
        }
        draw(c, pr, t, 0);
        if ((pr & 272) == 272 && t[1].y == 479 * 16 && t[1].y - t[0].y >= 64 * 16 && t[1].x - t[0].x >= 256 * 16 && t[1].v - t[0].v >= 64 * 16) {
            /* a piece of a stage that ends a line too soon, where the console's picture did not get to: its last line again */
            t[0].y = t[1].y, t[1].y += 16, t[0].v = t[1].v - 8, t[1].v = t[0].v + 1;
            draw(c, pr, t, 0);
        }
        break;
    }
}

static void tex0(CTX *c, u64 v)
{
    c->tbp = v & 0x3FFF, c->tbw = v >> 14 & 63, c->tpsm = v >> 20 & 63, c->tw = v >> 26 & 15, c->th = v >> 30 & 15, c->tcc = v >> 34 & 1, c->tfx = v >> 35 & 3;
    c->cbp = v >> 37 & 0x3FFF, c->cpsm = v >> 51 & 15, c->csm = v >> 55 & 1, c->csa = v >> 56 & 31;
    if (c->tw > 10) c->tw = 10;
    if (c->th > 10) c->th = 10;
    clut_load(c, v >> 61 & 7);
}

static float real(u32 v) { float f; memcpy(&f, &v, 4); return f; }

static void set(u32 a, u64 v)
{
    CTX *c = &ctx[a & 1];

    switch (a) {
    case 0x00: prim = v & 0x7FF, queued = 0; break;
    case 0x01: now.r = v & 255, now.g = v >> 8 & 255, now.b = v >> 16 & 255, now.a = v >> 24 & 255, now.q = real(v >> 32); break;
    case 0x02: now_s = real(v), now_t = real(v >> 32); break;
    case 0x03: now_u = v & 0x3FFF, now_v = v >> 16 & 0x3FFF; break;
    case 0x04: vertex(v & 0xFFFF, v >> 16 & 0xFFFF, v >> 32 & 0xFFFFFF, v >> 56, 1); break;
    case 0x05: vertex(v & 0xFFFF, v >> 16 & 0xFFFF, v >> 32, now_f, 1); break;
    case 0x06: case 0x07: tex0(c, v); break;
    case 0x08: case 0x09:
        c->wms = v & 3, c->wmt = v >> 2 & 3, c->minu = v >> 4 & 1023, c->maxu = v >> 14 & 1023, c->minv = v >> 24 & 1023, c->maxv = v >> 34 & 1023; break;
    case 0x0A: now_f = v >> 56; break;
    case 0x0C: vertex(v & 0xFFFF, v >> 16 & 0xFFFF, v >> 32 & 0xFFFFFF, v >> 56, 0); break;
    case 0x0D: vertex(v & 0xFFFF, v >> 16 & 0xFFFF, v >> 32, now_f, 0); break;
    case 0x14: case 0x15: c->mmag = (v >> 5 & 1) && options.filter; break;      /* the player may want none, not even the game's */
    case 0x16: case 0x17:
        c->tpsm = v >> 20 & 63, c->cbp = v >> 37 & 0x3FFF, c->cpsm = v >> 51 & 15, c->csm = v >> 55 & 1, c->csa = v >> 56 & 31;
        clut_load(c, v >> 61 & 7); break;
    case 0x18: case 0x19: c->ofx = v & 0xFFFF, c->ofy = (v >> 32 & 0xFFFF) - ABOVE * 16; break;
    case 0x1A: prmodecont = v & 1; break;
    case 0x1B: prmode = v & 0x7F8; break;
    case 0x1C: clut_width = v & 63, clut_u = v >> 6 & 63, clut_v = v >> 12 & 1023; break;
    case 0x3B: ta0 = v & 255, aem = v >> 15 & 1, ta1 = v >> 32 & 255; break;
    case 0x3D: fogcol = v & 0xFFFFFF; break;
    case 0x40: case 0x41: c->x0 = v & 0x7FF, c->x1 = v >> 16 & 0x7FF, c->y0 = v >> 32 & 0x7FF, c->y1 = v >> 48 & 0x7FF;
        if (!c->y0 && c->y1 >= 447) c->y1 = 479; else c->y0 += ABOVE, c->y1 += ABOVE;
        break;
    case 0x42: case 0x43: c->a = v & 3, c->b = v >> 2 & 3, c->c = v >> 4 & 3, c->d = v >> 6 & 3, c->fix = v >> 32 & 255; break;
    case 0x46: colclamp = v & 1; break;
    case 0x47: case 0x48:
        c = &ctx[a == 0x48];
        c->ate = v & 1, c->atst = v >> 1 & 7, c->aref = v >> 4 & 255, c->afail = v >> 12 & 3, c->date = v >> 14 & 1, c->datm = v >> 15 & 1, c->zte = v >> 16 & 1, c->ztst = v >> 17 & 3; break;
    case 0x49: pabe = v & 1; break;
    case 0x4A: case 0x4B: c->fba = v & 1; break;
    case 0x4C: case 0x4D: c->fbp = placed(v & 0x1FF), c->fbw = v >> 16 & 63, c->fpsm = v >> 24 & 63, c->fmask = v >> 32; break;
    case 0x4E: case 0x4F: c->zbp = placed(v & 0x1FF), c->zpsm = (v >> 24 & 15) | 48, c->zmask = v >> 32 & 1; break;
    case 0x50: bitblt = v; break;
    case 0x51: trxpos = v; break;
    case 0x52: trxreg = v; break;
    case 0x53:
        trx_x = trx_y = 0, trx_on = (v & 3) == 0;
        if ((v & 3) == 2) {                 /* from one place of the video memory to another */
            gs_wait(), look_first(0, 512), blocks_known(0, BLOCKS);
            u32 w = trxreg & 0xFFF, h = trxreg >> 32 & 0xFFF, x, y, dir = trxpos >> 59 & 3;
            for (y = 0; y < h; y++) for (x = 0; x < w; x++) {
                u32 xx = dir & 2 ? w - 1 - x : x, yy = dir & 1 ? h - 1 - y : y;
                store(bitblt >> 56 & 63, bitblt >> 32 & 0x3FFF, bitblt >> 48 & 63, (trxpos >> 32 & 0x7FF) + xx, (trxpos >> 48 & 0x7FF) + yy,
                      load(bitblt >> 24 & 63, bitblt & 0x3FFF, bitblt >> 16 & 63, (trxpos & 0x7FF) + xx, (trxpos >> 16 & 0x7FF) + yy));
            }
        }
        break;
    }
}

static void image(const u8 *p, u32 bytes)
{
    u32 bp = bitblt >> 32 & 0x3FFF, bw = bitblt >> 48 & 63, psm = bitblt >> 56 & 63, x0 = trxpos >> 32 & 0x7FF, y0 = trxpos >> 48 & 0x7FF;
    u32 w = trxreg & 0xFFF, h = trxreg >> 32 & 0xFFF, i = 0, bits, v, half = 0, from, to;
    int is;

    if (!trx_on || !w) return;
    bits = psm == CT32 || psm == Z32 ? 32 : psm == CT24 || psm == Z24 ? 24 : psm == T8 || psm == T8H ? 8 : psm == T4 || psm == T4HL || psm == T4HH ? 4 : 16;
    from = (bp >> 5) + (y0 >> (psm == T4 ? 7 : bits == 32 || bits == 24 || psm == T8H || psm == T4HL || psm == T4HH ? 5 : 6)) * (psm == T8 || psm == T4 ? bw >> 1 : bw), to = pages_end(psm, bp, bw, x0 + w, y0 + h);
    is = sent(p, bytes, bits);
    if (is != 1) look_first(from, to);
    if (is > 0) { trx_x = 0, trx_y = h, trx_on = 0; return; }
    if (is < 0) blocks_known(from * 32, (to - from) * 32);
    while (i < bytes && trx_y < h) {
        if (bits != 24 && !half && (psm == CT32 || psm == CT16 || psm == T8 || psm == T4)) {       /* what is left of the row, at once */
            u32 left = (bytes - i) * 8 / bits, n = w - trx_x < left ? w - trx_x : left, x = x0 + trx_x, y = y0 + trx_y, e = x + n;
            const u8 *q = p + i;

            if (psm != T4 || !(n & 1)) {
                if (psm == CT32) {
                    const u16 *t = page32[y & 31];
                    u32 at = bp * 64 + (y >> 5) * bw * 2048;
                    for (; x < e; x++, q += 4) W32[(at + (x >> 6) * 2048 + t[x & 63]) & 0xFFFFF] = *(const u32 *)q;
                } else if (psm == CT16) {
                    const u16 *t = page16[y & 63];
                    u32 at = bp * 128 + (y >> 6) * bw * 4096;
                    for (; x < e; x++, q += 2) W16[(at + (x >> 6) * 4096 + t[x & 63]) & 0x1FFFFF] = *(const u16 *)q;
                } else if (psm == T8) {
                    const u16 *t = page8[y & 63];
                    u32 at = bp * 256 + (y >> 6) * (bw >> 1) * 8192;
                    for (; x < e; x++) gs_memory[(at + (x >> 7) * 8192 + t[x & 127]) & 0x3FFFFF] = *q++;
                } else {
                    const u16 *t = page4[y & 127];
                    u32 at = bp * 512 + (y >> 7) * (bw >> 1) * 16384, k;
                    for (k = 0; x < e; x++, k++) {
                        u32 a = (at + (x >> 7) * 16384 + t[x & 127]) & 0x7FFFFF, s = (a & 1) * 4;
                        gs_memory[a >> 1] = (gs_memory[a >> 1] & ~(15 << s)) | (q[k >> 1] >> (k & 1) * 4 & 15) << s;
                    }
                }
                i += n * bits / 8, trx_x += n;
                if (trx_x == w) trx_x = 0, trx_y++;
                continue;
            }
        }
        switch (bits) {
        case 32: v = *(u32 *)(p + i), i += 4; break;
        case 24: v = p[i] | p[i + 1] << 8 | p[i + 2] << 16, i += 3; break;
        case 16: v = *(u16 *)(p + i), i += 2; break;
        case 8: v = p[i++]; break;
        default: v = half ? p[i] >> 4 : p[i] & 15; i += half; half ^= 1;
        }
        store(psm, bp, bw, x0 + trx_x, y0 + trx_y, v);
        if (++trx_x == w) trx_x = 0, trx_y++;
    }
    if (trx_y >= h) trx_on = 0;
}

void gs_store(u32 bp, u32 bw, u32 psm, u32 x0, u32 y0, u32 w, u32 h, void *to)
{
    u8 *o = to;
    u32 x, y, half = 0;

    gs_wait(), blocks_need(0, BLOCKS);
    for (y = 0; y < h; y++) for (x = 0; x < w; x++) {
        u32 v = load(psm, bp, bw, x0 + x, y0 + y);
        switch (psm) {
        case CT32: case Z32: *(u32 *)o = v, o += 4; break;
        case CT24: case Z24: o[0] = v, o[1] = v >> 8, o[2] = v >> 16, o += 3; break;
        case T8: case T8H: *o++ = v; break;
        case T4: case T4HL: case T4HH: if (half) *o++ |= v << 4; else *o = v; half ^= 1; break;
        default: *(u16 *)o = v, o += 2;
        }
    }
}

/* ---- the packets ---- */
static u32 loops, flg, nreg, at_reg, last;
static u64 regs;

void gs_packet(const void *qw, u32 count)
{
    const u64 *p = qw;

    if (!page8[1][1]) columns(), pages();
    while (count) {
        if (!loops) {
            u64 t = p[0];
            loops = t & 0x7FFF, last = t >> 15 & 1, flg = t >> 58 & 3, nreg = t >> 60 & 15, regs = p[1], at_reg = 0;
            if (!nreg) nreg = 16;
            if (flg == 0) {
                now.q = 1;
                if (t >> 46 & 1) set(0, t >> 47 & 0x7FF);
            }
            p += 2, count--;
            continue;
        }
        if (flg >= 2) {
            u32 n = loops < count ? loops : count;
            image((const u8 *)p, n * 16);
            p += n * 2, count -= n, loops -= n;
        } else if (flg == 1) {
            int k;
            for (k = 0; k < 2 && loops; k++) {
                set(regs >> at_reg * 4 & 15, p[k]);
                if (++at_reg == nreg) at_reg = 0, loops--;
            }
            p += 2, count--;
        } else {
            u32 r = regs >> at_reg * 4 & 15;
            u64 a = p[0], b = p[1];
            switch (r) {
            case 0: set(0, a & 0x7FF); break;
            case 1: now.r = a & 255, now.g = a >> 32 & 255, now.b = b & 255, now.a = b >> 32 & 255; break;
            case 2: now_s = real(a), now_t = real(a >> 32), now.q = real(b); break;
            case 3: now_u = a & 0x3FFF, now_v = a >> 32 & 0x3FFF; break;
            case 4: vertex(a & 0xFFFF, a >> 32 & 0xFFFF, b >> 4 & 0xFFFFFF, b >> 36 & 255, !(b >> 47 & 1)); break;
            case 5: vertex(a & 0xFFFF, a >> 32 & 0xFFFF, b, now_f, !(b >> 47 & 1)); break;
            case 10: now_f = b >> 36 & 255; break;
            case 14: set(b & 255, a); break;
            case 15: break;
            default: set(r, a);
            }
            if (++at_reg == nreg) at_reg = 0, loops--;
            p += 2, count--;
        }
    }
    (void)last;
}

/* the picture on the screen */
u32 gs_picture[1024 * 1024];
u32 gs_width, gs_height;
int gs_view[4] = { 0, 0, 640, 480 };

/* SNK's logo and the title's pictures are of 592 x 444 in a black frame, for the edge that televisions hid: they fill the screen without it */
static void view(void)
{
    static const int whole[4] = { 0, 0, 640, 480 }, framed[4] = { 24, 18, 592, 444 };
    int scene = *(volatile u16 *)0x9BDAB0;

    memcpy(gs_view, scene == 0 || scene == 0x100 ? framed : whole, sizeof whole);
}
void gs_show(u32 fbp, u32 fbw, u32 psm, u32 x0, u32 y0, u32 w, u32 h)
{
    u32 x, y;

    if (!page8[1][1]) columns(), pages();
    gs_wait();
    if (w > 1024) w = 1024;
    if (h > 1024) h = 1024;
    if (h == 448) h = 480;
    view();
    gs_width = w, gs_height = h, fbp = placed(fbp / 8192) * 8192;
    if (gs_card) {
        int i;
        for (i = 0; i < HD_SHEETS; i++) if (hd_there[i] && !hd[i].times) card_texture(CARD_SLOTS - CARD_OWN + i, 1, 1, 0), hd_there[i] = 0;     /* thrown away */
        hd_parts();
        card_strong(), card_show(fbp / 8192), card_frame++;
        hd_buttons(options.confirm, port_xbox());
        portraits_pace(options.filter ? card_times() : 1, *(volatile u16 *)0x9BDAB0 == 0x303);
        if (options.filter && card_times() > 1) {
            void *sheet = portraits_select();
            if (sheet) signs_look(sheet), free(sheet);
            portrait_early(card_times()), logo_early(card_times());
        }
        if (port_card_sum && options.filter && card_times() > 1) hd_early(HD_DONE, 256, 512, card_times());       /* a challenge ends of a sudden */
        return;
    }
    for (y = 0; y < h; y++) for (x = 0; x < w; x++) {
        u32 v = load(psm, fbp / 256, fbw / 64, x0 + x, y0 + y);
        gs_picture[y * w + x] = psm == CT16 || psm == CT16S ? wide15(v) : v & 0xFFFFFF;
    }
}

/* ---- the training point (point.c) ---- */
void gs_state(PART *part)
{
#define ONE(v) part(&v, sizeof v)
    if (gs_card) card_strong(); else gs_wait();
    blocks_need(0, BLOCKS);
    part(gs_memory, sizeof gs_memory);
    ONE(ctx), ONE(clut), ONE(clut_width), ONE(clut_u), ONE(clut_v), ONE(prim), ONE(prmode), ONE(prmodecont), ONE(colclamp), ONE(pabe);
    ONE(ta0), ONE(ta1), ONE(aem), ONE(fogcol), ONE(now), ONE(now_s), ONE(now_t), ONE(now_u), ONE(now_v), ONE(now_f);
    ONE(bitblt), ONE(trxpos), ONE(trxreg), ONE(trx_x), ONE(trx_y), ONE(trx_on), ONE(queue), ONE(queued);
    ONE(loops), ONE(flg), ONE(nreg), ONE(at_reg), ONE(last), ONE(regs);
#undef ONE
}
void gs_changed(void) { clut_time++, look_all(); }
