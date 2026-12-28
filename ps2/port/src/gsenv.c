/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* gsenv.c - Sony's libgraph and libdma: the environments the game fills and sends, and the packets on their way to gs.c */
#include <stdio.h>
#include <string.h>
#include "port.h"
#include "point.h"

typedef struct { u64 pmode, smode2, dispfb, display, bgcolor; } DISP;       /* sceGsDispEnv */
typedef struct { u64 v, a; } REG;

#define CHCR(ch) (*(volatile u32 *)(REGISTERS + 0x8000 + 0x1000 * (ch)))

static DISP shown;
static int frame_mode;                      /* whole pictures; 0: the odd lines, then the even ones */

/* sceGsResetGraph */
void sceGsResetGraph(int mode, int inter, int omode, int ff) { if (mode == 0) frame_mode = !inter || ff; }
void sceGsResetPath(void) { }                /* sceGsResetPath */
void sceDmaReset(int m) { }               /* sceDmaReset */
void sceDevVu0Reset(void) { }                /* sceDevVu0Reset */
void sceDevGifReset(void) { }                /* sceDevGifReset */
u32 sceDmaGetChan(int n) { return REGISTERS + 0x8000 + 0x1000 * n; }                /* sceDmaGetChan */
int sceDmaSync(void *ch, int mode, int t) { return 0; }                  /* sceDmaSync */
int sceGsSyncPath(int mode, int t) { return 0; }                            /* sceGsSyncPath */
void *sceGsSyncVCallback(void *f) { return 0; }                                  /* sceGsSyncVCallback: only the sound asks */

static int zbase(int psm, int w, int h)     /* the picture's size in pages of 8 KB */
{
    int across = (w + 63) >> 6, down = psm & 2 ? (h + 63) >> 6 : (h + 31) >> 5;

    return across * down * (frame_mode ? 2 : 1);
}

/* sceGsSetDefDispEnv */
void gs_setup_mode(DISP *d, s16 psm, s16 w, s16 h, s16 dx, s16 dy)
{
    d->pmode = 0x66;
    d->smode2 = frame_mode ? 3 : 1;
    d->dispfb = (u64)(((w + 63) >> 6) & 63) << 9 | (u64)(psm & 15) << 15;
    d->display = (u64)(dx + 0x27C) & 0xFFF | (u64)((dy + 0x32) & 0xFFF) << 12 | (u64)3 << 23 | (u64)(w * 4 - 1) << 32 | (u64)(h - 1) << 44;
    d->bgcolor = 0;
}

static int draw_env(REG *r, int ctx, s16 psm, s16 w, s16 h, s16 ztest, s16 zpsm)
{
    r[0].v = (u64)(((w + 63) >> 6) & 63) << 16 | (u64)(psm & 15) << 24, r[0].a = 0x4C + ctx;
    r[1].v = (u64)(zbase(psm, w, h) & 0xFFFF) | (u64)(zpsm & 15) << 24 | (ztest ? 0 : 1ull << 32), r[1].a = 0x4E + ctx;
    r[2].v = (u64)(0x800 - (w >> 1)) << 4 | (u64)(0x800 - (h >> 1)) << 36, r[2].a = 0x18 + ctx;
    r[3].v = (u64)(w - 1) << 16 | (u64)(h - 1) << 48, r[3].a = 0x40 + ctx;
    r[4].v |= 1, r[4].a = 0x1A;
    r[5].v |= 1, r[5].a = 0x46;
    if (psm & 2) r[6].v |= 1; else r[6].v &= ~1ull;
    r[6].a = 0x45;
    r[7].v = ztest ? (u64)(ztest & 3) << 17 | 0x10000 : 0x30000, r[7].a = 0x47 + ctx;
    return 8;
}
int sceGsSetDefDrawEnv(REG *r, s16 psm, s16 w, s16 h, s16 ztest, s16 zpsm) { return draw_env(r, 0, psm, w, h, ztest, zpsm); }    /* sceGsSetDefDrawEnv */
int sceGsSetDefDrawEnv2(REG *r, s16 psm, s16 w, s16 h, s16 ztest, s16 zpsm) { return draw_env(r, 1, psm, w, h, ztest, zpsm); }    /* ...DrawEnv2 */

static int clear_env(REG *r, int ctx, s16 ztest, s16 x, s16 y, s16 w, s16 h, u8 cr, u8 cg, u8 cb, u8 ca, u32 z)
{
    r[0].v = 0x30000, r[0].a = 0x47 + ctx;
    r[1].v = 6 | ctx << 9, r[1].a = 0;
    r[2].v = cr | cg << 8 | cb << 16 | (u32)ca << 24 | 0x3F800000ull << 32, r[2].a = 1;
    r[3].v = (u64)((x << 4 & 0xFFFF) | (u32)(y << 4) << 16) | (u64)z << 32, r[3].a = 5;
    r[4].v = (u64)(((x + w) << 4 & 0xFFFF) | (u32)((y + h) << 4) << 16) | (u64)z << 32, r[4].a = 5;
    r[5].v = ztest ? (u64)(ztest & 3) << 17 | 0x10000 : 0x30000, r[5].a = 0x47 + ctx;
    return 6;
}
int sceGsSetDefClear2(REG *r, s16 ztest, s16 x, s16 y, s16 w, s16 h, u8 cr, u8 cg, u8 cb, u8 ca, u32 z)     /* sceGsSetDefClear2 */
{
    return clear_env(r, 1, ztest, x, y, w, h, cr, cg, cb, ca, z);
}

static void tag(u64 *t, int n, int flg)     /* the bits the game's own do not use are kept */
{
    t[0] = (t[0] & 0x0FFFFFFFFFFF8000ull) | n | 0x8000 | (flg ? (u64)flg << 58 : 1ull << 60);
    t[1] = (t[1] & ~15ull) | 14;
}

/* sceGsSetDefDBuffDc: two pictures, what shows each and what draws the other */
typedef struct { DISP disp[2]; u64 tag0[2]; REG draw0[8], clear0[6]; u64 tag1[2]; REG draw1[8], clear1[6]; } DBUFF;
void sceGsSetDefDBuffDc(DBUFF *d, s16 psm, s16 w, s16 h, s16 ztest, s16 zpsm, s16 clear)
{
    int k, page = zbase(psm, w, h) / 2 & 0x1FF;

    gs_setup_mode(&d->disp[0], psm, w, h, 0, 0);
    gs_setup_mode(&d->disp[1], psm, w, h, 0, 0);
    draw_env(d->draw0, 0, psm, w, h, ztest, zpsm);
    draw_env(d->draw1, 0, psm, w, h, ztest, zpsm);
    if (clear) {
        clear_env(d->clear0, 0, ztest, 0x800 - (w >> 1), 0x800 - (h >> 1), w, h, 0, 0, 0, 0, 0);
        clear_env(d->clear1, 0, ztest, 0x800 - (w >> 1), 0x800 - (h >> 1), w, h, 0, 0, 0, 0, 0);
    }
    memset(d->tag0, 0, 16), memset(d->tag1, 0, 16);
    k = clear ? 14 : 8;
    tag(d->tag0, k, 0), tag(d->tag1, k, 0);
    if (!frame_mode) return;
    d->disp[1].dispfb = (d->disp[1].dispfb & ~0x1FFull) | page;
    d->draw0[0].v = (d->draw0[0].v & ~0x1FFull) | page;
}

/* sceGsPutDrawEnv: a packet of its own */
int sceGsPutDrawEnv(u64 *t)
{
    gs_packet(t, (t[0] & 0x7FFF) + 1);
    return 0;
}

/* how things blend by default, with 16-bit colours half transparent: over what there is, or added to it */
static void blend(int b)
{
    static u64 p[10] __attribute__((aligned(16)));

    p[0] = 4 | 0x8000 | 1ull << 60, p[1] = 14;
    p[2] = 0 | b << 2 | 0 << 4 | 1 << 6, p[3] = 0x42;       /* ALPHA */
    p[4] = 0, p[5] = 0x49;                                  /* PABE */
    p[6] = 0x80ull << 32, p[7] = 0x3B;                      /* TEXA */
    p[8] = 0, p[9] = 0x4A;                                  /* FBA */
    gs_packet(p, 5);
}
void blend_mode_mix(void) { blend(1); }
void blend_mode_add(void) { blend(2); }

/* sceGsSwapDBuffDc */
int sceGsSwapDBuffDc(DBUFF *d, int n)
{
    shown = d->disp[n & 1];
    return sceGsPutDrawEnv(n & 1 ? d->tag1 : d->tag0);
}

/* sceGsSyncV: waits for the next frame; says which field it is */
const void *port_caller;
int sceGsSyncV(int mode)
{
    port_caller = __builtin_return_address(0);
    if (shown.dispfb >> 9 & 63)
        gs_show((shown.dispfb & 0x1FF) * 8192, (shown.dispfb >> 9 & 63) * 64, shown.dispfb >> 15 & 31, shown.dispfb >> 32 & 0x7FF,
                shown.dispfb >> 43 & 0x7FF, ((shown.display >> 32 & 0xFFF) + 1) / ((shown.display >> 23 & 15) + 1), (shown.display >> 44 & 0x7FF) + 1);
    port_frame();
    return port_frames & 1;
}

/* sceGsSetDefLoadImage, sceGsExecLoadImage */
int sceGsSetDefLoadImage(u64 *t, s16 bp, s16 bw, s16 psm, s16 x, s16 y, s16 w, s16 h)
{
    int n, bits = psm == 0 ? 32 : psm == 1 ? 24 : psm == 2 || psm == 10 ? 16 : psm == 19 || psm == 27 ? 8 : psm == 20 || psm == 36 || psm == 44 ? 4
                : psm == 48 ? 32 : psm == 49 ? 24 : 16;

    memset(t, 0, 0x60);
    n = w * h * bits / 8 / 16;
    tag(t, 4, 0);
    t[0] &= ~0x8000ull;
    t[2] = (u64)(u16)bp << 32 | (u64)(u16)bw << 48 | (u64)psm << 56, t[3] = 0x50;
    t[4] = (u64)(u16)x << 32 | (u64)(u16)y << 48, t[5] = 0x51;
    t[6] = (u64)(u16)w | (u64)(u16)h << 32, t[7] = 0x52;
    t[8] = 0, t[9] = 0x53;
    t[10] = n | 0x8000 | 2ull << 58;
    return 6;
}
int sceGsExecLoadImage(u64 *t, const void *data)
{
    gs_packet(t, 6);
    gs_packet(data, t[10] & 0x7FFF);
    return 0;
}

/* sceGsSetDefStoreImage, sceGsExecStoreImage: back from the video memory */
int sceGsSetDefStoreImage(u32 *t, s16 bp, s16 bw, s16 psm, s16 x, s16 y, s16 w, s16 h)
{
    memset(t, 0, 0x70);
    *(u64 *)(t + 8) = (u64)(u16)bp | (u64)(u16)bw << 16 | (u64)psm << 24;
    *(u64 *)(t + 12) = (u64)(u16)x | (u64)(u16)y << 16;
    *(u64 *)(t + 16) = (u64)(u16)w | (u64)(u16)h << 32;
    return 7;
}
int sceGsExecStoreImage(u32 *t, void *to)
{
    u64 b = *(u64 *)(t + 8), p = *(u64 *)(t + 12), s = *(u64 *)(t + 16);

    gs_store(b & 0x3FFF, b >> 16 & 63, b >> 24 & 63, p & 0x7FF, p >> 16 & 0x7FF, s & 0xFFF, s >> 32 & 0xFFF, to);
    return 0;
}

/* sceDmaSend: a list of pieces, to the GIF */
void sceDmaSend(void *ch, u32 *t)
{
    u32 *back[2];
    int depth = 0, n;

    for (n = 0; n < 100000; n++) {
        u32 count = t[0] & 0xFFFF, at = t[1], *next;
        u32 *data = t + 4;

        if (at & 0x80000000) at = SCRATCHPAD | (at & 0x3FFF);
        switch (t[0] >> 28 & 7) {
        case 0: gs_packet((void *)at, count); return;                               /* refe */
        case 1: gs_packet(data, count); t = data + count * 4; break;                /* cnt */
        case 2: gs_packet(data, count); t = (u32 *)at; break;                       /* next */
        case 3: case 4: gs_packet((void *)at, count); t = data; break;              /* ref, refs */
        case 5: gs_packet(data, count); next = data + count * 4; if (depth < 2) back[depth++] = next; t = (u32 *)at; break;     /* call */
        case 6: gs_packet(data, count); if (!depth) return; t = back[--depth]; break;       /* ret */
        case 7: gs_packet(data, count); return;                                     /* end */
        }
    }
    port_fail("a list for the GIF without an end");
}

void gsenv_state(PART *part) { part(&shown, sizeof shown), part(&frame_mode, sizeof frame_mode); }
