/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* raster.c - draws the frame's strips in main memory, the way the board's chip orders them: first
 * the opaque ones by depth, then the translucent ones from the farthest to the nearest (at the same
 * depth, in the order they came). */
#include <math.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "report.h"
#include "gfx.h"
#include "signs.h"
#include "hd.h"
#include "gpu.h"
#include "options.h"

unsigned long gfx_palette[1024];
int gfx_palette_mode;
unsigned long gfx_back[3];
float gfx_fade = 1.0f;
unsigned long gfx_screen[480][640];

int gfx_skip;

static float depth[480][640];
unsigned long gfx_colours[1024];
VTX *gfx_vtx;
#define colours gfx_colours
#define vtx gfx_vtx
static STRIP *strips;
int gfx_vtx_n;
#define nv gfx_vtx_n
static int ns, maxv, maxs;
int gfx_card, gfx_waiting;

static int changed_n;
void gfx_begin(void) { nv = ns = gfx_waiting = changed_n = 0; }

VTX *gfx_strip(int n, TEX *tex, int trans, int src, int dst, int filter, int clamp)
{
    STRIP *s;

    if (n < 3) return 0;
    if (nv + n > maxv) vtx = realloc(vtx, (maxv = maxv * 2 + n + 4096) * sizeof *vtx);
    if (ns == maxs) strips = realloc(strips, (maxs = maxs * 2 + 1024) * sizeof *strips);
    s = &strips[ns++];
    s->tex = tex; s->first = nv; s->n = n; s->trans = trans; s->src = src; s->dst = dst;
    s->filter = filter; s->clamp = clamp; s->bank = tex ? tex->bank : 0;
    nv += n;
    return &vtx[s->first];
}

void gfx_drop(VTX *v)
{
    if (ns && &vtx[strips[ns - 1].first] == v) nv = strips[--ns].first;
}

/* what the game writes in this frame around its HIT COMBO, on each half of the screen */
void gfx_signs(SIGNS *to)
{
    int i, j, k;

    memset(to, 0, 2 * sizeof *to);
    for (i = 0; i < ns; i++) {
        const STRIP *s = &strips[i];
        float x0 = 9999, x1 = -9999, u = 9, v = 9;
        if (!s->n || !s->tex) continue;
        signs_look(s->tex);
        if (s->tex != signs_from) continue;
        for (j = 0; j < s->n; j++) {
            const VTX *p = &vtx[s->first + j];
            if (p->x < x0) x0 = p->x;
            if (p->x > x1) x1 = p->x;
            if (p->u < u) u = p->u;
            if (p->v < v) v = p->v;
        }
        u *= 1024; v *= 1024;
        for (k = 0; k < 2; k++) {
            if (k) { float was = x0; x0 = 640 - x1; x1 = 640 - was; }
            if (x0 + x1 < 640 && v > 262 && v < 266 && u < 512 && x1 - x0 < 60) to[k].combo = 1;       /* a figure of its number, that grows when it leaves */
            if (x0 + x1 < 640 && v > 302 && v < 306 && u > 702 && u < 706) to[k].counter = 1;
        }
    }
}

void gfx_forget(TEX *t)
{
    int i;
    for (i = 0; i < ns; i++) if (strips[i].tex == t) strips[i].n = 0;
    if (t == signs_from) signs_from = 0;
    gpu_forget(t);
}

static unsigned long argb(unsigned long c, int fmt)
{
    unsigned long r, g, b, a = 255;

    switch (fmt) {
    case 0: a = c & 0x8000 ? 255 : 0;   /* 1555 */
    case 5: r = c >> 10 & 31; g = c >> 5 & 31; b = c & 31;
        return a << 24 | (r << 3 | r >> 2) << 16 | (g << 3 | g >> 2) << 8 | (b << 3 | b >> 2);
    case 1: r = c >> 11 & 31; g = c >> 5 & 63; b = c & 31;
        return a << 24 | (r << 3 | r >> 2) << 16 | (g << 2 | g >> 4) << 8 | (b << 3 | b >> 2);
    case 2: return (c >> 12 & 15) * 0x11000000UL | (c >> 8 & 15) * 0x110000UL | (c >> 4 & 15) * 0x1100UL | (c & 15) * 0x11UL;
    default: return c;
    }
}

/* where pixel x, y is in the chip's order: the bits of y and x one after the other */
static unsigned long spread(unsigned long n)
{
    n = (n | n << 8) & 0x00FF00FF;
    n = (n | n << 4) & 0x0F0F0F0F;
    n = (n | n << 2) & 0x33333333;
    return (n | n << 1) & 0x55555555;
}

static unsigned long order(unsigned long x, unsigned long y, unsigned long w, unsigned long h)
{
    unsigned long m = w < h ? w : h;
    return (spread(y & (m - 1)) | spread(x & (m - 1)) << 1) + (x / m + y / m) * m * m;
}

static unsigned long yuv(int y, int u, int v)
{
    int r = y + (11 * v) / 8, g = y - (11 * u + 22 * v) / 32, b = y + (110 * u) / 64;
#define C(x) (unsigned long)((x) < 0 ? 0 : (x) > 255 ? 255 : (x))
    return 0xFF000000UL | C(r) << 16 | C(g) << 8 | C(b);
}

static void decode(TEX *t)
{
    unsigned long x, y, i, c, off = 0, s, w = t->w, h = t->h;
    int kind = t->type >> 8 & 0xFF, fmt = t->type & 7;
    unsigned short *p16;

    if (!t->pix) t->pix = malloc(w * h * sizeof *t->pix);
    t->dirty = 0;
    t->text = -1;
    t->fresh = 1;
    for (s = w / 2; s; s /= 2) off += s * s;    /* the smaller copies come first */
    switch (kind) {
    case 5: case 6: case 7: case 8:
        off = kind == 6 ? off / 2 + 1 : kind == 8 ? off + 3 : 0;
        for (y = 0; y < h; y++)
            for (x = 0; x < w; x++) {
                i = order(x, y, w, h);
                t->pix[y * w + x] = kind >= 7 ? t->raw[off + i] : t->raw[off + i / 2] >> (i & 1) * 4 & 15;
            }
        return;
    case 3: case 4: case 0x10: {
        unsigned long book = kind == 0x10 ? (w <= 16 ? 16 : w <= 32 ? 32 : 128) * 8 : 2048;
        unsigned char *idx = t->raw + book + (kind == 4 ? off / 4 + 1 : 0);
        for (y = 0; y < h; y++)
            for (x = 0; x < w; x++) {
                i = idx[order(x / 2, y / 2, w / 2, h / 2)];
                t->pix[y * w + x] = argb(((unsigned short *)t->raw)[i * 4 + (x & 1) * 2 + (y & 1)], fmt);
            }
        return;
    }
    }
    p16 = (unsigned short *)(t->raw + (kind == 2 || kind == 0x12 ? off * 2 + 6 : 0));
    for (y = 0; y < h; y++)
        for (x = 0; x < w; x++) {
            int tw = kind != 9 && kind != 11;
#define AT(x) p16[tw ? order(x, y, w, h) : y * w + (x)]
            if (fmt == 3) {
                int a = AT(x & ~1UL), b = AT(x | 1);
                t->pix[y * w + x] = yuv((x & 1 ? b : a) >> 8, (a & 255) - 128, (b & 255) - 128);
            } else {
                c = AT(x);
                t->pix[y * w + x] = argb(c, fmt);
            }
        }
}

/* the texture's colour at a pixel */
static unsigned long texel(const STRIP *s, int x, int y)
{
    TEX *t = s->tex;
    unsigned long c;

    if (s->clamp) {
        x = x < 0 ? 0 : x >= (int)t->w ? (int)t->w - 1 : x;
        y = y < 0 ? 0 : y >= (int)t->h ? (int)t->h - 1 : y;
    } else {
        x &= t->w - 1; y &= t->h - 1;
    }
    c = t->pix[y * t->w + x];
    switch (t->type >> 8 & 0xFF) {
    case 5: case 6: return colours[((s->bank & 63) * 16 + c) & 1023];
    case 7: case 8: return colours[((s->bank & 48) * 16 + c) & 1023];
    default: return c;
    }
}

static unsigned long mix(unsigned long a, unsigned long b, unsigned long f)     /* f: 0-256 */
{
    unsigned long rb = ((a & 0xFF00FF) * (256 - f) + (b & 0xFF00FF) * f) >> 8 & 0xFF00FF;
    unsigned long ag = ((a >> 8 & 0xFF00FF) * (256 - f) + (b >> 8 & 0xFF00FF) * f) & 0xFF00FF00;
    return rb | ag;
}

static unsigned long sample(const STRIP *s, float u, float v)
{
    int x, y;

    u *= s->tex->w; v *= s->tex->h;
    if (!s->filter) return texel(s, (int)floorf(u), (int)floorf(v));
    u -= 0.5f; v -= 0.5f;
    x = floorf(u); y = floorf(v);
    return mix(mix(texel(s, x, y), texel(s, x + 1, y), (u - x) * 256),
               mix(texel(s, x, y + 1), texel(s, x + 1, y + 1), (u - x) * 256), (v - y) * 256);
}

/* one factor of the blending for a channel: Ninja's numbers */
static int factor(int mode, int s, int d, int sa, int da)
{
    switch (mode) {
    case 2: return da;
    case 3: return d;
    case 4: return 255 - da;
    case 5: return 255 - d;
    case 6: return 255 - sa;
    case 7: return 255 - s;
    case 8: return sa;
    case 9: return s;
    case 10: return 255;
    default: return 0;
    }
}

static unsigned long blend(unsigned long s, unsigned long d, int fs, int fd)
{
    int i, sa = s >> 24, da = d >> 24;
    unsigned long r = 0;

    for (i = 0; i < 32; i += 8) {
        int a = s >> i & 255, b = d >> i & 255, c;
        c = (a * factor(fs, a, b, sa, da) + b * factor(fd, a, b, sa, da) + 127) / 255;
        r |= (unsigned long)(c > 255 ? 255 : c) << i;
    }
    return r;
}

static float edge(const VTX *a, const VTX *b, float x, float y)
{
    return (b->x - a->x) * (y - a->y) - (b->y - a->y) * (x - a->x);
}

static int on(const VTX *a, const VTX *b)       /* a pixel on this side belongs to the triangle */
{
    return b->y < a->y || (b->y == a->y && b->x > a->x);
}

static float at(unsigned long a, unsigned long b, unsigned long c, int sh, float p, float q, float r)
{
    return (a >> sh & 255) * p + (b >> sh & 255) * q + (c >> sh & 255) * r;
}

/* narrows xa..xb to the pixels of a row on the inner side of an edge */
static void inside(const VTX *a, const VTX *b, int in, float y, int *xa, int *xb)
{
    float dx = a->y - b->y, e = edge(a, b, 0.5f, y);     /* the edge at x: e + dx * x */
#define IN(x) (e + dx * (x) > 0 || (in && e + dx * (x) == 0))
    if (dx == 0) {
        if (!IN(0)) *xb = *xa - 1;
    } else {
        float x = -e / dx;
        int k = x < -1 ? -1 : x > 641 ? 641 : (int)floorf(x);
        if (dx > 0) {
            k--;
            while (k <= *xb && !IN(k)) k++;
            if (k > *xa) *xa = k;
        } else {
            k += 2;
            while (k >= *xa && !IN(k)) k--;
            if (k < *xb) *xb = k;
        }
    }
}

/* what one pixel ends up as: colour by the texture's, plus the offset */
static unsigned long shade(unsigned long tex, unsigned long col, unsigned long off)
{
    unsigned long out = 0;
    int i;

    for (i = 0; i < 32; i += 8) {
        int k = ((tex >> i & 255) * (col >> i & 255) + 127) / 255 + (i < 24 ? off >> i & 255 : 0);
        out |= (unsigned long)(k > 255 ? 255 : k) << i;
    }
    return out;
}

static void put(const STRIP *s, unsigned long *d, unsigned long c)
{
    if (!s->trans) {
        *d = c | 0xFF000000UL;
    } else if (s->src == 8 && s->dst == 6) {
        unsigned long a = c >> 24;
        if (a == 255) *d = c;
        else if (a) *d = mix(*d, c, a + (a >> 7));
    } else {
        *d = blend(c, *d, s->src, s->dst);
    }
}

/* a row of a triangle of one colour that faces the screen, not smoothed: nearly everything here */
static void fast_row(const STRIP *s, int y, int xa, int xb, float z, long u, long du, long v, long dv,
                     unsigned long col, unsigned long off)
{
    const TEX *t = s->tex;
    const unsigned long *pix = t->pix, *lut = 0;
    unsigned long mu = t->w - 1, mv = t->h - 1, w = t->w, c;
    unsigned long *d = &gfx_screen[y][xa];
    float *zb = &depth[y][xa];
    int kind = t->type >> 8 & 0xFF, plain = col == 0xFFFFFFFF && !off, n;

    if (kind == 5 || kind == 6) lut = &colours[(s->bank & 63) * 16];
    if (kind == 7 || kind == 8) lut = &colours[(s->bank & 48) * 16];
    for (n = xb - xa; n >= 0; n--, d++, zb++, u += du, v += dv) {
        if (z < *zb) continue;
        c = pix[(v >> 20 & mv) * w + (u >> 20 & mu)];
        if (lut) c = lut[c];
        if (!(c >> 24) && s->trans && s->src == 8 && s->dst == 6) continue;
        if (!plain) c = shade(c, col, off);
        put(s, d, c);
        if (!s->trans) *zb = z;
    }
}

/* the same, smoothed or not repeating at the edges */
static void smooth_row(const STRIP *s, int y, int xa, int xb, float z, long u, long du, long v, long dv,
                       unsigned long col, unsigned long off)
{
    const TEX *t = s->tex;
    const unsigned long *pix = t->pix, *lut = 0;
    unsigned long *d = &gfx_screen[y][xa];
    float *zb = &depth[y][xa];
    int kind = t->type >> 8 & 0xFF, plain = col == 0xFFFFFFFF && !off, n, w = t->w, h = t->h;

    if (kind == 5 || kind == 6) lut = &colours[(s->bank & 63) * 16];
    if (kind == 7 || kind == 8) lut = &colours[(s->bank & 48) * 16];
    for (n = xb - xa; n >= 0; n--, d++, zb++, u += du, v += dv) {
        int x0 = u >> 20, y0 = v >> 20, x1 = x0 + 1, y1 = y0 + 1;
        unsigned long fu = u >> 12 & 255, fv = v >> 12 & 255, c;

        if (z < *zb) continue;
#define KEEP(x, n) (s->clamp ? ((x) < 0 ? 0 : (x) >= (n) ? (n) - 1 : (x)) : ((x) & ((n) - 1)))
        x0 = KEEP(x0, w); x1 = KEEP(x1, w); y0 = KEEP(y0, h) * w; y1 = KEEP(y1, h) * w;
#define PIX(x, y) (lut ? lut[pix[(y) + (x)]] : pix[(y) + (x)])
        c = PIX(x0, y0);
        if (s->filter) {
            if (fu) c = mix(c, PIX(x1, y0), fu);
            if (fv) c = mix(c, fu ? mix(PIX(x0, y1), PIX(x1, y1), fu) : PIX(x0, y1), fv);
        }
        if (!(c >> 24) && s->trans && s->src == 8 && s->dst == 6) continue;
        if (!plain) c = shade(c, col, off);
        put(s, d, c);
        if (!s->trans) *zb = z;
    }
}

static void triangle(const STRIP *s, const VTX *a, const VTX *b, const VTX *c, int top, int bottom)
{
    float area = edge(a, b, c->x, c->y), x0, x1, y0, y1, ddu = 0, ddv = 0;
    int x, y, xa, xb, ya, yb, one, oa, ob, oc, i, level, quick;
    const VTX *t;

    if (area == 0 || area != area) return;
    if (area < 0) { t = b; b = c; c = t; area = -area; }
    x0 = fminf(a->x, fminf(b->x, c->x)); x1 = fmaxf(a->x, fmaxf(b->x, c->x));
    y0 = fminf(a->y, fminf(b->y, c->y)); y1 = fmaxf(a->y, fmaxf(b->y, c->y));
    if (x1 <= 0 || y1 <= top || x0 >= 640 || y0 >= bottom) return;
    ya = y0 < top ? top : (int)y0; yb = y1 > bottom - 1 ? bottom - 1 : (int)y1;
    oa = on(b, c); ob = on(c, a); oc = on(a, b);
    one = a->col == b->col && b->col == c->col && a->off == b->off && b->off == c->off;
    level = a->z == b->z && b->z == c->z;
    quick = s->tex && one && level &&
            fmaxf(fabsf(a->u), fmaxf(fabsf(b->u), fabsf(c->u))) * s->tex->w < 2000.0f &&    /* 11 bits */
            fmaxf(fabsf(a->v), fmaxf(fabsf(b->v), fabsf(c->v))) * s->tex->h < 2000.0f;
    if (quick) {
        float dp = (b->y - c->y) / area, dq = (c->y - a->y) / area, dr = (a->y - b->y) / area;
        ddu = (a->u * dp + b->u * dq + c->u * dr) * s->tex->w * 1048576.0f;
        ddv = (a->v * dp + b->v * dq + c->v * dr) * s->tex->h * 1048576.0f;
    }
    for (y = ya; y <= yb; y++) {
        float py = y + 0.5f;

        xa = x0 < 0 ? 0 : (int)x0; xb = x1 > 639 ? 639 : (int)x1;
        inside(b, c, oa, py, &xa, &xb);
        inside(c, a, ob, py, &xa, &xb);
        inside(a, b, oc, py, &xa, &xb);
        if (xa > xb) continue;
        if (quick) {
            float px = xa + 0.5f, p = edge(b, c, px, py) / area, q = edge(c, a, px, py) / area, r = edge(a, b, px, py) / area;
            float half = s->filter ? 0.5f : 0;
            (s->filter || s->clamp ? smooth_row : fast_row)(s, y, xa, xb, a->z,
                     (long)(((a->u * p + b->u * q + c->u * r) * s->tex->w - half) * 1048576.0f + 128.0f), (long)ddu,
                     (long)(((a->v * p + b->v * q + c->v * r) * s->tex->h - half) * 1048576.0f + 128.0f), (long)ddv, a->col, a->off);
            continue;
        }
        for (x = xa; x <= xb; x++) {
            float px = x + 0.5f, p, q, r, z;
            unsigned long col = a->col, off = a->off, out;

            if (level && one && !s->tex) {
                p = q = r = 0; z = a->z;
            } else {
                p = edge(b, c, px, py) / area; q = edge(c, a, px, py) / area; r = edge(a, b, px, py) / area;
                z = level ? a->z : a->z * p + b->z * q + c->z * r;
            }
            if (z < depth[y][x]) continue;
            if (!one) {
                for (i = 0, col = off = 0; i < 32; i += 8) {
                    col |= (unsigned long)at(a->col, b->col, c->col, i, p, q, r) << i;
                    off |= (unsigned long)at(a->off, b->off, c->off, i, p, q, r) << i;
                }
            }
            out = col;
            if (s->tex) {
                if (!level) { p = p * a->z / z; q = q * b->z / z; r = r * c->z / z; }
                out = sample(s, a->u * p + b->u * q + c->u * r, a->v * p + b->v * q + c->v * r);
                if (col != 0xFFFFFFFF || off) out = shade(out, col, off);
            }
            put(s, &gfx_screen[y][x], out);
            if (!s->trans) depth[y][x] = z;
        }
    }
}

static void draw(const STRIP *s, int top, int bottom)
{
    const VTX *v = &vtx[s->first];
    int i;

    for (i = 2; i < s->n; i++) triangle(s, &v[i - 2], &v[i - 1], &v[i], top, bottom);
}

static int farther(const void *a, const void *b)
{
    const STRIP *p = *(STRIP **)a, *q = *(STRIP **)b;
    return p->z < q->z ? -1 : p->z > q->z ? 1 : p < q ? -1 : 1;
}

/* the screen goes in bands, each drawn whole by its own thread */
#define BANDS 4
STRIP **gfx_sorted;
int gfx_sorted_n;
#define sorted gfx_sorted
#define sorted_n gfx_sorted_n
static int opaque;

static void *band(void *arg)
{
    int k = (int)(long)arg, top = 480 * k / BANDS, bottom = 480 * (k + 1) / BANDS, i, x, y;

    for (y = top; y < bottom; y++)
        for (x = 0; x < 640; x++) {
            gfx_screen[y][x] = gfx_back[0] | 0xFF000000UL;
            depth[y][x] = 0;
        }
    for (i = 0; i < sorted_n; i++) draw(sorted[i], top, bottom);
    if (gfx_fade < 1.0f) {
        unsigned long f = gfx_fade <= 0 ? 0 : (unsigned long)(gfx_fade * 256);
        for (y = top; y < bottom; y++)
            for (x = 0; x < 640; x++) gfx_screen[y][x] = mix(0xFF000000UL, gfx_screen[y][x], f);
    }
    return 0;
}

/* the textures and the order, for whoever draws it */
static void prepare(void)
{
    static int room;
    int i, j;

    if (!options.filter) for (i = 0; i < ns; i++) strips[i].filter = 0;     /* the player wants none, not even the game's */

    if (ns > room) sorted = realloc(sorted, (room = maxs) * sizeof *sorted);
    for (i = 0; i < 1024; i++) colours[i] = argb(gfx_palette[i], gfx_palette_mode);
    for (i = sorted_n = 0; i < ns; i++) {
        STRIP *s = &strips[i];
        if (s->n && !s->trans) sorted[sorted_n++] = s;
    }
    opaque = sorted_n;
    for (i = 0; i < ns; i++) {
        STRIP *s = &strips[i];
        if (s->n && s->tex && (s->tex->dirty || !s->tex->pix)) decode(s->tex);
        if (!s->n || !s->trans) continue;
        for (j = 0, s->z = 0; j < s->n; j++) s->z += vtx[s->first + j].z / s->n;
        sorted[sorted_n++] = s;
    }
    qsort(sorted + opaque, sorted_n - opaque, sizeof *sorted, farther);
}

/* the signs of the fight, from the picture of hd.c. Only for the card: here they are drawn at the game's own size */
static struct { STRIP s, *at; float uv[8]; } changed[512];
static const STRIP *looked;                     /* whose texture is being looked at */
static unsigned long texel(const STRIP *s, int x, int y);
static unsigned sheet_dot(int x, int y)
{
    unsigned long c = texel(looked, x, y);
    return c >> 24 ? 0xFF000000 | c : 0;
}
static unsigned sheet_much(int x, int y) { unsigned a = texel(looked, x, y) >> 24; return a ? 0xFF000000 | a * 0x10101u : 0; }
static unsigned sheet_all(int x, int y) { return texel(looked, x, y); }
static int sheet_white(int x, int y) { return (texel(looked, x, y) & 0xFFE0E0E0UL) == 0xFFE0E0E0UL; }

/* is it one of the pictures with texts? It is asked once for each texture loaded */
static void look(const STRIP *s)
{
    TEX *t = s->tex;
    int form = t->type & 0xFF, kind = t->type >> 8 & 0xFF, i;

    if (t->text >= 0) return;
    looked = s;
    t->text = 0;
    if (t->w == 1024 && t->h == 1024) {
        signs_look(t);
        if (t == signs_from) t->text = 1 + HD_SIGNS, hd_keep(HD_SIGNS, t->w, t->h, sheet_dot);
    }
    if (t->w == 512 && t->h == 512 && kind == 5) {
        if (hd_letters(sheet_white)) t->text = 1 + HD_LETTERS, hd_keep(HD_LETTERS, t->w, t->h, sheet_dot);
    } else if (!t->text && form != 1 && t->w >= 64 && t->h >= 64) {       /* what turns around the time is told by how much there is of it */
        unsigned (*dot)(int x, int y) = form == 2 ? sheet_all : sheet_dot;
        if (t->w == 128 && t->h == 128 && (i = hd_large(128, 128, sheet_much)) && (i == 1 + HD_TIME || i == 1 + HD_CLOCK || i == 1 + HD_HAND)) dot = sheet_much;
        else i = hd_large(t->w, t->h, dot);
        if ((t->text = i)) hd_keep(i - 1, t->w, t->h, dot);
    }
}

static void hd_undo(void)
{
    int i, k;

    while (changed_n) {
        STRIP *s = changed[--changed_n].at;
        i = s->n;
        *s = changed[changed_n].s;
        if (!i) s->n = 0;                               /* gfx_forget */
        for (k = 0; k < 4; k++) { vtx[s->first + k].u = changed[changed_n].uv[2 * k]; vtx[s->first + k].v = changed[changed_n].uv[2 * k + 1]; }
    }
}

void gfx_hd(int times)
{
    static TEX own[HD_SHEETS];
    static int made[HD_SHEETS];
    int i, k, ready[HD_SHEETS];

    hd_undo();
    if (!options.hd_text || !options.filter || times < 2) return;
    for (i = 0; i < ns; i++) if (strips[i].n && strips[i].tex) look(&strips[i]);
    memset(ready, 0, sizeof ready);
    for (i = 0; i < ns; i++) if (strips[i].n && strips[i].tex && strips[i].tex->text > 0) ready[strips[i].tex->text - 1] = 1;
    for (i = 0; i < HD_SHEETS; i++) {
        TEX *t = &own[i];
        if (ready[i]) ready[i] = hd_ready(i, times);                /* only those that this frame has: the others may go */
        if (!hd[i].times && made[i]) gpu_forget(t), t->pix = 0, made[i] = 0;
        if (!ready[i] || made[i] == hd[i].made) continue;
        gpu_forget(t);
        made[i] = hd[i].made;
        t->type = 0x900; t->w = hd[i].w * hd[i].times; t->h = hd[i].h * hd[i].times;
        t->pix = (unsigned long *)hd[i].dots;
        t->fresh = 1;
    }
    for (i = 0; i < ns && changed_n < 512; i++) {
        STRIP *s = &strips[i];
        VTX *v = &vtx[s->first];
        float x0 = 1e9f, y0 = 1e9f, x1 = -1e9f, y1 = -1e9f, dx, dy;
        int which = s->tex ? s->tex->text - 1 : -1;
        if (s->n != 4 || which < 0 || !ready[which] || !s->trans || s->src != 8 || s->dst != 6) continue;
        for (k = 0; k < 4; k++) {
            float x = v[k].u * s->tex->w, y = v[k].v * s->tex->h;
            if (x < x0) x0 = x;
            if (x > x1) x1 = x;
            if (y < y0) y0 = y;
            if (y > y1) y1 = y;
        }
        if (!hd_place(which, x0, y0, x1, y1, &dx, &dy)) continue;
        changed[changed_n].s = *s; changed[changed_n].at = s;
        for (k = 0; k < 4; k++) {
            changed[changed_n].uv[2 * k] = v[k].u; changed[changed_n].uv[2 * k + 1] = v[k].v;
            v[k].u = (v[k].u * s->tex->w + dx) / hd[which].w; v[k].v = (v[k].v * s->tex->h + dy) / hd[which].h;
        }
        changed_n++;
        s->tex = &own[which]; s->filter = s->clamp = 1;
    }
}

void gfx_here(void)
{
    pthread_t th[BANDS];
    int i;

    if (!gfx_waiting) return;
    gfx_waiting = 0;
    hd_undo();
    for (i = 1; i < BANDS; i++) if (pthread_create(&th[i], 0, band, (void *)(long)i)) { th[i] = pthread_self(); band((void *)(long)i); }
    band(0);
    for (i = 1; i < BANDS; i++) if (!pthread_equal(th[i], pthread_self())) pthread_join(th[i], 0);
}

void gfx_end(int here)
{
    if (gfx_skip) return;
    prepare();
    gfx_waiting = 1;
    if (here || !gfx_card) {
        double from = report_clock();
        gfx_here();
        report_drawn(from);
    }
}

/* At 640 x 480 the game's pieces read the texture in the middle of its dots. Drawn larger they also read
 * between them, and on the edge of a piece that is a dot of the piece at its side in the texture: a line.
 * So there a flat piece keeps to the middle of its own first and last dots. */
void gfx_edges(const STRIP *s, int times, float *e)
{
    const VTX *v = &vtx[s->first];
    int i;

    e[0] = e[1] = -1e6f;
    e[2] = e[3] = 1e6f;
    if (times < 2 || !s->tex || s->n != 4) return;
    for (i = 1; i < 4; i++) if (v[i].z != v[0].z) return;
    for (i = 0; i < 2; i++) {
        float size = i ? s->tex->h : s->tex->w, lo = 1e9f, hi = -1e9f;
        int k;
        for (k = 0; k < 4; k++) {
            float at = (i ? v[k].v : v[k].u) * size;
            if (at < lo) lo = at;
            if (at > hi) hi = at;
        }
        lo = floorf(lo + 0.01f) + 0.5f;
        hi = ceilf(hi - 0.01f) - 0.5f;
        if (hi < lo) continue;
        e[i] = lo;
        e[i + 2] = hi;
    }
}
