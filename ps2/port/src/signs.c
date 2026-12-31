/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* signs.c - see signs.h. The game's signs are one texture of 1024 x 1024, with whole words and the numbers of HIT
 * COMBO. The letters needed are cut from it while the game runs: only the white of each one, at any size, and the
 * edge is drawn here. Nothing of the game is kept in this file but where each letter is. */
#include <stdlib.h>
#include <string.h>
#include "signs.h"
#include "letter_alone.h"
#include "hd.h"
#include "portraits.h"

#define LETTERS 19
#define EDGE_MAX 8                      /* dots of edge, at the most */
static const struct { char is; short x0, x1, y0, y1; } from[LETTERS] = {
    { '0', 7, 49, 271, 320 }, { '1', 67, 96, 272, 319 }, { '2', 121, 161, 271, 319 }, { '3', 176, 217, 271, 320 }, { '4', 230, 273, 272, 319 },
    { '5', 286, 328, 272, 320 }, { '6', 342, 385, 271, 320 }, { '7', 401, 439, 273, 320 }, { '8', 455, 497, 271, 320 }, { '9', 510, 553, 271, 320 },
    { 'D', 342, 394, 126, 186 }, { 'A', 453, 509, 127, 184 }, { 'M', 637, 683, 213, 251 }, { 'E', 689, 715, 213, 251 }, { 'G', 7, 136, 624, 735 },
    { 'S', 661, 694, 652, 692 }, { 'T', 697, 729, 653, 691 }, { 'U', 732, 766, 653, 692 }, { 'N', 772, 805, 653, 691 } };
static struct { int w, h; unsigned char *white; } cut[LETTERS];

/* the disc has it in tiles of 256 x 256, a dot in 16 bits: 5 of red, green and blue and 1 that says if there is any */
static float white(const unsigned short *t, int x, int y)
{
    int c = t[((y >> 8) * 4 + (x >> 8)) * 65536 + (y & 255) * 256 + (x & 255)], r = c & 31, g = c >> 5 & 31, b = c >> 10 & 31, m = r < g ? r : g;
    float v = ((m < b ? m : b) / 31.0f * (c >> 15) - 0.25f) / 0.7f;

    return v < 0 ? 0 : v > 1 ? 1 : v;
}

static float column(const unsigned short *t, int i, int x)
{
    float most = 0, v;
    int y;

    for (y = from[i].y0; y < from[i].y1; y++) if ((v = white(t, x, y)) > most) most = v;
    return most;
}

int signs_ready(void) { return cut[0].white != 0; }

/* The disc has the pictures in tiles of 256 x 256, or as large as the picture: 16 bits a dot, or 32 with how much there is of it. A tile is
 * known by a sum of its colours */
static struct { unsigned long long sum[16]; int w, h, tile_w, tile_h, deep; } pieces[HD_SHEETS];
static const void *whole;
static int whole_w, whole_h;
int signs_new;

static unsigned long long add(unsigned long long sum, unsigned c) { return (sum ^ c) * 1099511628211ull; }
static int least(int a, int b) { return a < b ? a : b; }

int signs_tile(const unsigned *dots, int w, int h, int deep, int *which)
{
    unsigned long long sum = 1;
    int i, k, some = 0;

    for (i = 0; i < HD_SHEETS; i++) some |= pieces[i].tile_w == w && pieces[i].tile_h == h && pieces[i].deep == deep;
    if (!some) return 0;
    for (i = 0; i < w * h; i += 3) sum = add(sum, deep ? dots[i] : (dots[i] >> 3 & 31) | (dots[i] >> 6 & 0x3E0) | (dots[i] >> 9 & 0x7C00));
    for (i = 0; i < HD_SHEETS; i++) for (k = 0; pieces[i].tile_w == w && pieces[i].tile_h == h && pieces[i].deep == deep && k < pieces[i].w / w * (pieces[i].h / h); k++)
        if (pieces[i].sum[k] == sum) { *which = i; return 1 + k % (pieces[i].w / w) + k / (pieces[i].w / w) * 4; }
    return 0;
}

static int at_of(int x, int y)
{
    int w = least(whole_w, 256), h = least(whole_h, 256);
    return (y / h * (whole_w / w) + x / w) * w * h + y % h * w + x % w;
}
unsigned signs_dot(int x, int y)
{
    int c = ((const unsigned short *)whole)[at_of(x, y)];
    return c & 0x8000 ? 0xFF000000 | (c & 31) * 255 / 31 << 16 | (c >> 5 & 31) * 255 / 31 << 8 | (c >> 10 & 31) * 255 / 31 : 0;
}
static unsigned deep_dot(int x, int y)
{
    unsigned c = ((const unsigned *)whole)[at_of(x, y)], a = c >> 24;
    return (a > 127 ? 255 : a * 2) << 24 | (c & 255) << 16 | (c & 0xFF00) | (c >> 16 & 255);
}

static void tiles_of(int which, const void *t, int w, int h, int deep)
{
    int i, x, a = least(w, 256), b = least(h, 256);

    for (i = 0; i < w / a * (h / b); i++)
        for (pieces[which].sum[i] = 1, x = 0; x < a * b; x += 3) pieces[which].sum[i] = add(pieces[which].sum[i], deep ? ((const unsigned *)t)[i * a * b + x] : ((const unsigned short *)t)[i * a * b + x] & 0x7FFFu);
    pieces[which].w = w; pieces[which].h = h; pieces[which].tile_w = a; pieces[which].tile_h = b; pieces[which].deep = deep;
    signs_new = 1;
    whole = t; whole_w = w; whole_h = h;
    hd_keep(which, w, h, deep ? deep_dot : signs_dot);        /* the picture is only here now */
}

void signs_look(const void *picture)
{
    const unsigned char *p = picture;
    const unsigned short *t = (const unsigned short *)(p + 32);
    int i, x, y, w, h, deep;

    if (!p || memcmp(p, "GBIX", 4) || memcmp(p + 16, "PVRT", 4) || p[25] != 1 || (p[24] && p[24] != 2)) return;
    w = *(const unsigned short *)(p + 28); h = *(const unsigned short *)(p + 30); deep = p[24] == 2;
    if (w < 64 || h < 64 || w > 1024 || h > 1024) return;
    whole = t; whole_w = w; whole_h = h;
    if ((i = hd_large(w, h, deep ? deep_dot : signs_dot))) { if (!hd_kept(i - 1) || i - 1 == HD_HOW) tiles_of(i - 1, t, w, h, deep); return; }
    if (w == 128 && h == 128 && !deep) { portrait_team_soon(portrait_team_look(signs_dot)); return; }
    if (signs_ready() || w != 1024 || h != 1024 || deep) return;
    /* each number has white in its first and last columns, and none beside them */
    for (i = 0; i < 10; i++)
        if (column(t, i, from[i].x0) < 0.4f || column(t, i, from[i].x1 - 1) < 0.4f || column(t, i, from[i].x0 - 2) > 0.3f || column(t, i, from[i].x1 + 1) > 0.3f) return;
    tiles_of(HD_SIGNS, t, 1024, 1024, 0);
    for (i = 0; i < LETTERS; i++) {
        cut[i].w = from[i].x1 - from[i].x0;
        cut[i].h = from[i].y1 - from[i].y0;
        if (!(cut[i].white = malloc(cut[i].w * cut[i].h))) { cut[0].white = 0; return; }
        for (y = 0; y < cut[i].h; y++) for (x = 0; x < cut[i].w; x++)
            cut[i].white[y * cut[i].w + x] = (unsigned char)(white(t, from[i].x0 + x, from[i].y0 + y) * 255);
        letter_alone(cut[i].white, cut[i].w, cut[i].h);
    }
}

/* the game's list of a screen's textures: where they are, and how many. The game leaves in the address of each one where its picture is, in
 * the console's 32 MB, or a small number when it has none */
void signs_list(const void *list)
{
    const struct { const struct { const void *name; unsigned attr, addr; } *of; unsigned n; } *l = list;
    unsigned i;

    if (l && l->of && l->n < 100) for (i = 0; i < l->n; i++) if (l->of[i].addr >= 0x100000 && l->of[i].addr < 0x1FFFFE0 && !(l->of[i].addr & 3)) signs_look((const void *)(size_t)l->of[i].addr);
}

/* the letter i, w x h dots: how much of each dot is white */
static void scale(int i, int w, int h, unsigned char *to)
{
    int x, y, k;

    for (y = 0; y < h; y++) for (x = 0; x < w; x++) {
        float all = 0;
        for (k = 0; k < 16; k++) {
            float u = (x + (k % 4 + 0.5f) / 4) * cut[i].w / w - 0.5f, v = (y + (k / 4 + 0.5f) / 4) * cut[i].h / h - 0.5f;
            int a, b, c, d;
            if (u < 0) u = 0;
            if (v < 0) v = 0;
            a = (int)u; b = (int)v; u -= a; v -= b;
            c = a + 1 < cut[i].w ? a + 1 : a; d = b + 1 < cut[i].h ? b + 1 : b;
#define AT(p, q) cut[i].white[(q) * cut[i].w + (p)]
            all += (AT(a, b) * (1 - u) + AT(c, b) * u) * (1 - v) + (AT(a, d) * (1 - u) + AT(c, d) * u) * v;
#undef AT
        }
        to[y * w + x] = (unsigned char)(all / 16);
    }
}

static unsigned long mix(unsigned long under, unsigned long c, unsigned a)
{
    unsigned below = (under >> 24) * (255 - a) / 255, all = a + below;
    unsigned long to = (unsigned long)all << 24;
    int k;

    if (!all) return 0;
    for (k = 0; k < 24; k += 8) to |= ((c >> k & 255) * a + (under >> k & 255) * below) / all << k;
    return to;
}

/* a letter at a size, ready to be put: how much ink and how much edge each dot has. Two sizes are kept, the numbers'
 * and the words' */
typedef struct { int w, h, r; unsigned char *ink, *edge; } TILE;
static struct { float size; TILE tile[LETTERS]; } made[2];

static float edge_of(float size)
{
    float o = size * 0.13f;
    return o < 1.2f ? 1.2f : o > EDGE_MAX ? EDGE_MAX : o;
}

static void make(TILE *t, int i, float size)
{
    int h = size < 4 ? 4 : (int)(size + 0.5f), w = (int)((float)cut[i].w * h / cut[i].h + 0.5f), r, x, y, dx, dy, k, W;
    float o = edge_of(size), close[(EDGE_MAX * 2 + 3) * (EDGE_MAX * 2 + 3)];

    r = (int)o + 1;
    W = w + 2 * r;
    t->w = w; t->h = h; t->r = r;
    t->ink = calloc(w, h);
    t->edge = calloc(W, h + 2 * r);
    if (!t->ink || !t->edge) return;
    scale(i, w, h, t->ink);
    for (dy = -r; dy <= r; dy++) for (dx = -r; dx <= r; dx++) {         /* what a dot of ink gives to another at that distance */
        float d2 = (float)(dx * dx + dy * dy), d = d2, v;
        for (k = 0; d2 && k < 12; k++) d = (d + d2 / d) / 2;
        v = o - d + 0.5f;
        close[(dy + r) * (2 * r + 1) + dx + r] = v < 0 ? 0 : v > 1 ? 1 : v;
    }
    for (y = 0; y < h; y++) for (x = 0; x < w; x++) {
        int ink = t->ink[y * w + x];
        if (!ink) continue;
        /* inside the letter it only covers itself */
        if (ink == 255 && x && y && x < w - 1 && y < h - 1 && t->ink[y * w + x - 1] == 255 && t->ink[y * w + x + 1] == 255
            && t->ink[(y - 1) * w + x] == 255 && t->ink[(y + 1) * w + x] == 255) { t->edge[(y + r) * W + x + r] = 255; continue; }
        for (dy = -r; dy <= r; dy++) for (dx = -r; dx <= r; dx++) {
            unsigned char *e = &t->edge[(y + r + dy) * W + x + r + dx], v = (unsigned char)(close[(dy + r) * (2 * r + 1) + dx + r] * ink);
            if (v > *e) *e = v;
        }
    }
}

static TILE *tile(int i, float size)
{
    static int next;
    int k, j;

    for (k = 0; k < 2 && made[k].size != size; k++) {}
    if (k == 2) {
        k = next; next = !next;
        for (j = 0; j < LETTERS; j++) { free(made[k].tile[j].ink); free(made[k].tile[j].edge); }
        memset(&made[k], 0, sizeof made[k]);
        made[k].size = size;
    }
    if (!made[k].tile[i].ink) make(&made[k].tile[i], i, size);
    return &made[k].tile[i];
}

void signs_prepare(float numbers, float words)
{
    static float n, w;
    static int at;

    if (!signs_ready()) return;
    if (n != numbers || w != words) { n = numbers; w = words; at = 0; }
    if (at < LETTERS) { tile(at, from[at].is <= '9' ? numbers : words); at++; }
}

int signs_write(LAYER *l, int x, int y, float size, const char *s, unsigned long edge)
{
    int start = x, gap = (int)(size * 0.13f + 0.5f), i, at, pass, px, py;

    for (pass = 0; pass < 2; pass++)                    /* all the edges first: no letter is under another's */
        for (x = start, at = 0; s[at]; at++) {
            const TILE *t;
            int r, w, h;
            for (i = 0; i < LETTERS && from[i].is != s[at]; i++) {}
            if (i == LETTERS) continue;
            t = tile(i, size);
            r = pass ? 0 : t->r; w = t->w + 2 * r; h = t->h + 2 * r;
            if (l && t->ink && t->edge) for (py = 0; py < h; py++) for (px = 0; px < w; px++) {
                int X = x + px - r, Y = y + py - r, v = (pass ? t->ink : t->edge)[py * w + px];
                if (v && X >= 0 && Y >= 0 && X < l->w && Y < l->h) l->dots[Y * l->w + X] = mix(l->dots[Y * l->w + X], pass ? 0xFFFFFFFAUL : edge, v);
            }
            x += t->w + gap;
        }
    return x - gap - start;
}
