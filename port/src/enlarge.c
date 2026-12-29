/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* enlarge.c - a drawing made four times larger: without steps nor the bands of its few colours, and its lines are lines. Nothing of the
 * game's art is in the program: each player's own is made larger on that player's PC, once (portraits.c).
 *
 * The first step is a small neural network for drawings, realesr-animevideov3 of Real-ESRGAN (Copyright (c) 2021, Xintao Wang, BSD 3-Clause:
 * arcade/port/res/Real-ESRGAN-LICENSE.txt): 18 layers of 3 x 3, whose numbers are in enlarge.net. What runs it is ours, and so are the steps after it, that keep it true:
 * made small again, it is the picture it came from. */
#include "enlarge.h"
#include <immintrin.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

enum { LAYERS = 18, DEEP = 64, LAST = 48, NUMBERS = 621424, AROUND = 8 };

/* the numbers, 16 bits each: for each layer, its weights (to, from, 3 x 3), what it adds, and the slopes of what is less than 0. Make runs from
 * ps2/port or arcade/port */
#if defined(_WIN32) || defined(__MINGW32__)
#define NAME(s) "_" s
__asm__(".section .rdata,\"dr\"\n.balign 4\n" NAME("enlarge_numbers") ":\n.incbin \"../../port/src/enlarge.net\"\n.text\n");
#else
#define NAME(s) s
__asm__(".section .rodata\n.balign 4\n" NAME("enlarge_numbers") ":\n.incbin \"../../port/src/enlarge.net\"\n.text\n");
#endif
extern const unsigned short enlarge_numbers[];

static float half(unsigned v)
{
    union { unsigned u; float f; } a = { (v & 0x7FFF) << 13 }, scale = { (254u - 15) << 23 };
    a.f *= scale.f;
    a.u |= (v & 0x8000) << 16;
    return a.f;
}

/* one layer, on w dots of a line: 8 of what it makes. in: the dot at the left of the first one, in the line above; line: from one to the next.
 * w8: for each of the 9 places and each number there, 8 weights */
typedef void ROW(const float *in, int line, int from, const float *w8, const float *add, const float *slope, float *out, int w, int deep);

__attribute__((target("avx2,fma"))) static void row_avx(const float *in, int line, int from, const float *w8, const float *add, const float *slope, float *out, int w, int deep)
{
    int x = 0, y, k, n = 3 * from;
    const __m256 more = _mm256_loadu_ps(add), less = _mm256_loadu_ps(slope), none = _mm256_setzero_ps();

#define SIX 6
    for (; x < w; ) {
        int many = w - x < SIX ? 1 : SIX;
        __m256 a0 = more, a1 = more, a2 = more, a3 = more, a4 = more, a5 = more;
        const float *w3 = w8;
        for (y = 0; y < 3; y++) {
            const float *p = in + y * line + x * from;
            if (many == 1) for (k = 0; k < n; k++, w3 += 8) a0 = _mm256_fmadd_ps(_mm256_broadcast_ss(p + k), _mm256_load_ps(w3), a0);
            else for (k = 0; k < n; k++, w3 += 8, p++) {
                __m256 v = _mm256_load_ps(w3);
                a0 = _mm256_fmadd_ps(v, _mm256_broadcast_ss(p), a0);
                a1 = _mm256_fmadd_ps(v, _mm256_broadcast_ss(p + from), a1);
                a2 = _mm256_fmadd_ps(v, _mm256_broadcast_ss(p + 2 * from), a2);
                a3 = _mm256_fmadd_ps(v, _mm256_broadcast_ss(p + 3 * from), a3);
                a4 = _mm256_fmadd_ps(v, _mm256_broadcast_ss(p + 4 * from), a4);
                a5 = _mm256_fmadd_ps(v, _mm256_broadcast_ss(p + 5 * from), a5);
            }
        }
#define KEEP(i, a) _mm256_storeu_ps(out + (x + i) * deep, _mm256_add_ps(_mm256_max_ps(a, none), _mm256_mul_ps(_mm256_min_ps(a, none), less)))
        KEEP(0, a0);
        if (many > 1) { KEEP(1, a1); KEEP(2, a2); KEEP(3, a3); KEEP(4, a4); KEEP(5, a5); }
        x += many;
#undef KEEP
    }
    _mm256_zeroupper();
}

static void row_sse(const float *in, int line, int from, const float *w8, const float *add, const float *slope, float *out, int w, int deep)
{
    int x, y, k, half8;
    const __m128 none = _mm_setzero_ps();

    for (half8 = 0; half8 < 8; half8 += 4) for (x = 0; x < w; ) {
        int many = w - x < 4 ? 1 : 4;
        __m128 a0 = _mm_loadu_ps(add + half8), a1 = a0, a2 = a0, a3 = a0, less = _mm_loadu_ps(slope + half8);
        const float *w3 = w8 + half8;
        for (y = 0; y < 3; y++) {
            const float *p = in + y * line + x * from;
            for (k = 0; k < 3 * from; k++, w3 += 8, p++) {
                __m128 v = _mm_load_ps(w3);
                a0 = _mm_add_ps(a0, _mm_mul_ps(v, _mm_set1_ps(p[0])));
                if (many == 1) continue;
                a1 = _mm_add_ps(a1, _mm_mul_ps(v, _mm_set1_ps(p[from])));
                a2 = _mm_add_ps(a2, _mm_mul_ps(v, _mm_set1_ps(p[2 * from])));
                a3 = _mm_add_ps(a3, _mm_mul_ps(v, _mm_set1_ps(p[3 * from])));
            }
        }
#define KEEP(i, a) _mm_storeu_ps(out + (x + i) * deep + half8, _mm_add_ps(_mm_max_ps(a, none), _mm_mul_ps(_mm_min_ps(a, none), less)))
        KEEP(0, a0);
        if (many > 1) { KEEP(1, a1); KEEP(2, a2); KEEP(3, a3); }
        x += many;
#undef KEEP
    }
}

int (*enlarge_rests)(void);
static void rests(void) { while (enlarge_rests && enlarge_rests()) usleep(100000); }

/* small: W x H x 3, 0 to 1. big: 4 W x 4 H x 3 */
static int network(const float *small, int W, int H, float *big)
{
    static const float one[DEEP] = { [0 ... DEEP - 1] = 1 };
    int line = (W + 2) * DEEP, layer, x, y, k, o, i, ok;
    size_t room = (size_t)line * (H + 2) * sizeof(float);
    float *a = _mm_malloc(room, 32), *b = _mm_malloc(room, 32), *w8 = _mm_malloc(DEEP * DEEP * 9 * sizeof(float), 32), *weights = malloc(DEEP * DEEP * 9 * sizeof(float));
    const unsigned short *n = enlarge_numbers;
    ROW *row = __builtin_cpu_supports("avx2") && __builtin_cpu_supports("fma") ? row_avx : row_sse;

    if ((ok = a && b && w8 && weights)) {
        memset(a, 0, room); memset(b, 0, room);
        for (y = 0; y < H; y++) memcpy(a + (y + 1) * (W + 2) * 3 + 3, small + y * W * 3, W * 3 * sizeof *a);
        for (layer = 0; layer < LAYERS; layer++) {
            int from = layer ? DEEP : 3, to = layer < LAYERS - 1 ? DEEP : LAST, in = (W + 2) * from;
            float add[DEEP], slope[DEEP];
            for (i = 0; i < to * from * 9; i++) weights[i] = half(*n++);
            for (i = 0; i < to; i++) add[i] = half(*n++);
            if (layer < LAYERS - 1) for (i = 0; i < to; i++) slope[i] = half(*n++); else memcpy(slope, one, sizeof slope);
            for (o = 0; o < to; o += 8) for (k = 0; k < 9; k++) for (i = 0; i < from; i++) for (x = 0; x < 8; x++)
                w8[(o / 8 * 9 * from + k * from + i) * 8 + x] = weights[((o + x) * from + i) * 9 + k];
            for (y = 0; y < H; y++) for (rests(), o = 0; o < to; o += 8)
                row(a + y * in, in, from, w8 + o * 9 * from, add + o, slope + o, b + (y + 1) * (W + 2) * to + to + o, W, to);
            if (!layer) memset(a, 0, room);         /* around there is nothing, at each layer */
            { float *t = a; a = b; b = t; }
            if (layer == LAYERS - 2) memset(b, 0, room);
        }
        for (y = 0; y < H * 4; y++) for (x = 0; x < W * 4; x++) for (k = 0; k < 3; k++)
            big[(y * W * 4 + x) * 3 + k] = a[((y / 4 + 1) * (W + 2) + x / 4 + 1) * LAST + k * 16 + y % 4 * 4 + x % 4] + small[(y / 4 * W + x / 4) * 3 + k];
    }
    _mm_free(a); _mm_free(b); _mm_free(w8); free(weights);
    return ok;
}

/* ---- what goes after it ---- */
static void blur(float *a, float *b, int w, int h, float wide)       /* three numbers in each dot; b: as much room */
{
    float part[64], all = 0;
    int r = (int)(wide * 3 + 0.5f), i, k, x, y;

    if (r > 31) r = 31;
    for (i = -r; i <= r; i++) all += part[i + r] = expf(-i * i / (2 * wide * wide));
    for (i = 0; i <= 2 * r; i++) part[i] /= all;
#define WITHIN(v, n) ((v) < 0 ? 0 : (v) >= (n) ? (n) - 1 : (v))
    for (y = 0; y < h; y++) for (x = 0; x < w; x++) for (k = 0; k < 3; k++) {
        float s = 0;
        for (i = -r; i <= r; i++) s += part[i + r] * a[(y * w + WITHIN(x + i, w)) * 3 + k];
        b[(y * w + x) * 3 + k] = s;
    }
    memset(a, 0, w * h * 3 * sizeof *a);
    for (y = 0; y < h; y++) for (i = -r; i <= r; i++) {
        const float *f = b + WITHIN(y + i, h) * w * 3;
        for (x = 0; x < w * 3; x++) a[y * w * 3 + x] += part[i + r] * f[x];
    }
}
static void smaller(const float *big, int w, int h, float *to)
{
    int x, y, i, k;
    for (y = 0; y < h; y++) for (x = 0; x < w; x++) for (k = 0; k < 3; k++) {
        float s = 0;
        for (i = 0; i < 16; i++) s += big[((y * 4 + i / 4) * w * 4 + x * 4 + i % 4) * 3 + k];
        to[(y * w + x) * 3 + k] = s / 16;
    }
}
/* the small one at a dot of the large one, from the middle of each of its own to the next */
static inline void between(const float *a, int w, int h, int x, int y, float *c)
{
    float u = (x + 0.5f) / 4 - 0.5f, v = (y + 0.5f) / 4 - 0.5f;
    int x0 = (int)floorf(u), y0 = (int)floorf(v), k;
    const float *p = a + (WITHIN(y0, h) * w + WITHIN(x0, w)) * 3, *q = a + (WITHIN(y0, h) * w + WITHIN(x0 + 1, w)) * 3;
    const float *r = a + (WITHIN(y0 + 1, h) * w + WITHIN(x0, w)) * 3, *s = a + (WITHIN(y0 + 1, h) * w + WITHIN(x0 + 1, w)) * 3;
    u -= x0; v -= y0;
    for (k = 0; k < 3; k++) c[k] = (p[k] * (1 - u) + q[k] * u) * (1 - v) + (r[k] * (1 - u) + s[k] * u) * v;
}
static float clamp(float v) { return v < 0 ? 0 : v > 1 ? 1 : v; }

/* The game's drawings have 256 colours, and what goes from one to another does it in bands. Each dot takes from those around it that are nearly its colour,
 * from near and then farther; but where there is a line, or something small, it stays as it was */
static void even(const float *a, float *to, int w, int h, int step, float near)
{
    static const signed char at[8][2] = { { -1, 0 }, { 1, 0 }, { 0, -1 }, { 0, 1 }, { -1, -1 }, { 1, -1 }, { -1, 1 }, { 1, 1 } };
    const float each = 1 / (9 * near * near);
    int x, y, i, k;

    for (y = 0; y < h; y++) for (x = 0; x < w; x++) {
        const float *p = a + (y * w + x) * 3;
        float s[3] = { p[0], p[1], p[2] }, all = 1;
        for (i = 0; i < 8; i++) {
            int u = x + at[i][0] * step, v = y + at[i][1] * step;
            const float *q = a + (WITHIN(v, h) * w + WITHIN(u, w)) * 3;
            float d = 1 - ((p[0] - q[0]) * (p[0] - q[0]) + (p[1] - q[1]) * (p[1] - q[1]) + (p[2] - q[2]) * (p[2] - q[2])) * each;
            if (d <= 0) continue;
            d *= d;
            for (k = 0; k < 3; k++) s[k] += d * q[k];
            all += d;
        }
        for (k = 0; k < 3; k++) to[(y * w + x) * 3 + k] = s[k] / all;
    }
}
/* how much of a line there is at each place of the small one: 0, all of it even; 1, as it was */
static void lines(const float *a, float *to, int w, int h)
{
    int x, y, i, k;
    for (y = 0; y < h; y++) for (x = 0; x < w; x++) {
        float low = 9, high = -9, v;
        for (i = 0; i < 9; i++) {
            const float *p = a + (WITHIN(y + i / 3 - 1, h) * w + WITHIN(x + i % 3 - 1, w)) * 3;
            v = (p[0] + p[1] + p[2]) / 3;
            if (v < low) low = v;
            if (v > high) high = v;
        }
        v = clamp((high - low - 0.05f) / 0.05f);
        for (k = 0; k < 3; k++) to[(y * w + x) * 3 + k] = v;
    }
}

int enlarge(const unsigned char *from, int w, int h, unsigned char *to)
{
    int W = w + 2 * AROUND, H = h + 2 * AROUND, BW = 4 * w, BH = 4 * h, x, y, k, pass, ok;
    float *in = malloc(W * H * 3 * sizeof *in), *all = malloc(W * H * 48 * sizeof *all), *big = malloc(BW * BH * 3 * sizeof *big), *soft = malloc(BW * BH * 3 * sizeof *soft);
    float *own = malloc(w * h * 3 * sizeof *own), *diff = malloc(w * h * 3 * sizeof *diff), *room = malloc(w * h * 3 * sizeof *room);

    if ((ok = in && all && big && soft && own && diff && room)) {
        for (x = 0; x < w * h * 3; x++) own[x] = from[x] / 255.0f;
        for (y = 0; y < H; y++) for (x = 0; x < W; x++) memcpy(in + (y * W + x) * 3, own + (WITHIN(y - AROUND, h) * w + WITHIN(x - AROUND, w)) * 3, 3 * sizeof *in);
        ok = network(in, W, H, all);
    }
    if (ok) {
        for (y = 0; y < BH; y++) memcpy(big + y * BW * 3, all + ((y + 4 * AROUND) * W * 4 + 4 * AROUND) * 3, BW * 3 * sizeof *big);
        for (pass = 0; pass < 2; pass++) {                      /* its colours are those of the picture it came from */
            smaller(big, w, h, diff);
            for (x = 0; x < w * h * 3; x++) diff[x] = own[x] - diff[x];
            blur(diff, room, w, h, 1.6f);
            for (y = 0; y < BH; y++) for (x = 0; x < BW; x++) { float c[3]; between(diff, w, h, x, y, c); for (k = 0; k < 3; k++) big[(y * BW + x) * 3 + k] += c[k]; }
        }
        smaller(big, w, h, diff);
        lines(diff, room, w, h);
        even(big, soft, BW, BH, 1, 0.045f); even(soft, all, BW, BH, 2, 0.045f); even(all, soft, BW, BH, 4, 0.04f); even(soft, all, BW, BH, 8, 0.035f); even(all, soft, BW, BH, 5, 0.03f);
        for (y = 0; y < BH; y++) for (x = 0; x < BW; x++) {
            float c[3], *s = soft + (y * BW + x) * 3, *b = big + (y * BW + x) * 3;
            between(room, w, h, x, y, c);
            for (k = 0; k < 3; k++) s[k] += (b[k] - s[k]) * c[0];
        }
        smaller(soft, w, h, diff);
        blur(diff, room, w, h, 9);                              /* what is around each place, to give it a little depth */
        for (y = 0; y < BH; y++) for (x = 0; x < BW; x++) {
            float c[3];
            between(diff, w, h, x, y, c);
            for (k = 0; k < 3; k++) {
                float v = clamp(soft[(y * BW + x) * 3 + k]), t = 4 * v * (1 - v);
                to[(y * BW + x) * 3 + k] = (unsigned char)(clamp(v + 0.12f * (v - c[k]) * t) * 255 + 0.5f);
            }
        }
    }
    free(in); free(all); free(big); free(soft); free(own); free(diff); free(room);
    return ok;
}
