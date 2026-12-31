/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* logo.c - the logo of the title screen, four times larger. As the faces of the select screen (portraits.c), it is made from what the player's own game draws, on
 * that player's PC (enlarge.c), and kept in data/hd: here there is nothing of it but some numbers to know its pieces by.
 *
 * It is 640 x 256, in pieces of 64 x 64. The arcade's has how much there is of each dot; the console's is there or is not, over black, so its edge is made here: a dot
 * of the edge is as dark as little of it there was, and where all is black already it is told by how many there are around. */
#include "game.h"
#include "logo.h"
#include "enlarge.h"
#include "hd.h"
#include "portraits.h"
#include "logo_at.h"
#include <math.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#ifdef _WIN32
#include <windows.h>
#include <direct.h>
#define mkdir(name, mode) _mkdir(name)
#else
#include <sys/resource.h>
#include <sys/stat.h>
#endif

enum { W = 640, H = 256, ALL = W * H, PIECE = 64, ACROSS = 10, PIECES = 40, STEP = 192, PART = 256, HEAD = 8, BYTES = ALL * 16 * 4 };
static const char mark[HEAD] = "KOFXIlg1";      /* another number here, and it is made again */
static const char *const file_of[2] = { "data/hd/logo-arcade.bin", "data/hd/logo-ps2.bin" };

static unsigned *own;                           /* the game's own, 0xAARRGGBB */
static unsigned char seen[PIECES];
static int left, failed, none;                  /* left: pieces to see; none: there is no file */
static struct { int times, make; unsigned *own, *dots, *small; } asked;
static int working, done;

/* ---- how it is made ---- */
typedef float DOT3[3];
static int near_of(const unsigned char *is, int x, int y, int cross)     /* how many of the eight around it, or the four */
{
    int i, j, n = 0;
    for (j = -1; j <= 1; j++) for (i = -1; i <= 1; i++)
        if ((i || j) && !(cross && i && j) && x + i >= 0 && y + j >= 0 && x + i < W && y + j < H) n += is[(y + j) * W + x + i];
    return n;
}
/* the colours of those that are in `is` go on, `times` dots further */
static void spread(DOT3 *c, unsigned char *is, int times)
{
    unsigned char *more = malloc(ALL);
    int x, y, i, j, k;

    while (more && times--) {
        memcpy(more, is, ALL);
        for (y = 0; y < H; y++) for (x = 0; x < W; x++) if (!is[y * W + x]) {
            float s[3] = { 0, 0, 0 };
            int n = 0;
            for (j = -1; j <= 1; j++) for (i = -1; i <= 1; i++) {
                int at = (y + j) * W + x + i;
                if (x + i < 0 || y + j < 0 || x + i >= W || y + j >= H || !is[at]) continue;
                for (k = 0; k < 3; k++) s[k] += c[at][k];
                n++;
            }
            if (!n) continue;
            for (k = 0; k < 3; k++) c[y * W + x][k] = s[k] / n;
            more[y * W + x] = 1;
        }
        memcpy(is, more, ALL);
    }
    free(more);
}
/* the largest thing there is, and not the mark at its side: from the middle on, all that touches */
static int body_of(const unsigned char *is, unsigned char *body)
{
    int *next = malloc(ALL * sizeof *next), n = 0, i, j, at;

    if (!next) return 0;
    memset(body, 0, ALL);
    for (at = H / 2 * W + W / 2; at < ALL && !is[at]; at++) {}
    if (at < ALL) next[n++] = at, body[at] = 1;
    while (n) {
        at = next[--n];
        for (j = -1; j <= 1; j++) for (i = -1; i <= 1; i++) {
            int x = at % W + i, y = at / W + j, to = y * W + x;
            if (x >= 0 && y >= 0 && x < W && y < H && is[to] && !body[to]) body[to] = 1, next[n++] = to;
        }
    }
    free(next);
    return 1;
}
/* enlarge.c takes the more memory the larger it is: in parts, that go one over another, and of each the middle */
static int large(const unsigned char *from, unsigned char *to)
{
    unsigned char *a = malloc(PART * H * 3), *b = malloc(PART * H * 48);
    int part, y, ok = a && b;

    for (part = 0; ok && part * STEP + PART <= W; part++) {
        int x = part * STEP, x0 = part ? (PART - STEP) / 2 : 0, x1 = x + PART == W ? PART : PART - (PART - STEP) / 2;
        for (y = 0; y < H; y++) memcpy(a + y * PART * 3, from + (y * W + x) * 3, PART * 3);
        while (portraits_resting()) usleep(200000);
        ok = enlarge(a, PART, H, b);
        for (y = 0; ok && y < H * 4; y++) memcpy(to + (y * W * 4 + (x + x0) * 4) * 3, b + (y * PART * 4 + x0 * 4) * 3, (x1 - x0) * 12);
    }
    free(a); free(b);
    return ok;
}

/* to: BYTES, red, green, blue and how much */
static int build(const unsigned *o, int binary, unsigned char *to)
{
    DOT3 *c = calloc(ALL, sizeof *c);
    float *much = calloc(ALL, sizeof *much), *soft = calloc(ALL, sizeof *soft), part[4], sum = 0;
    unsigned char *is = malloc(ALL), *body = malloc(ALL), *good = malloc(ALL), *small = malloc(ALL * 3), *big = malloc(ALL * 48);
    int i, j, k, x, y, ok = c && much && soft && is && body && good && small && big;

    if (ok) for (i = 0; i < ALL; i++) is[i] = o[i] >> 24 != 0;
    ok = ok && body_of(is, body);
    if (ok) {
        for (i = 0; i < 4; i++) part[i] = expf(-0.5f * i * i), sum += i ? 2 * part[i] : part[i];
        for (y = 0; y < H; y++) for (x = 0; x < W; x++) for (j = -3; j <= 3; j++) for (i = -3; i <= 3; i++)
            if (binary && x + i >= 0 && y + j >= 0 && x + i < W && y + j < H && body[(y + j) * W + x + i]) soft[y * W + x] += part[abs(i)] * part[abs(j)] / (sum * sum);
        for (y = 0; y < H; y++) for (x = 0; x < W; x++) {
            i = y * W + x;
            good[i] = body[i] && (binary ? near_of(body, x, y, 1) == 4 : o[i] >> 24 >= 200);
            for (k = 0; k < 3; k++) c[i][k] = o[i] >> (16 - 8 * k) & 255;
        }
        spread(c, good, 24);
        for (i = 0; i < ALL; i++) {
            int r = o[i] >> 16 & 255, g = o[i] >> 8 & 255, b = o[i] & 255, most = r > g ? r : g;
            if (b > most) most = b;
            if (!is[i]) continue;
            if (!body[i]) much[i] = most / 255.0f * (o[i] >> 24);           /* the mark is white, over black */
            else if (!binary) much[i] = o[i] >> 24;
            else if (near_of(body, i % W, i / W, 1) == 4) much[i] = 255;
            else {
                float light = c[i][0] + c[i][1] + c[i][2], sure = (light - 90) / 160, dark = light > 1 ? (r + g + b) / light : 1, round = (soft[i] - 0.75f) * 3 + 0.5f;
                sure = sure < 0 ? 0 : sure > 1 ? 1 : sure; dark = dark > 1 ? 1 : dark; round = round < 0 ? 0 : round > 1 ? 1 : round;
                much[i] = 255 * (sure * dark + (1 - sure) * round);
            }
        }
        for (y = 0; y < H; y++) for (x = 0; x < W; x++) if (is[y * W + x] && !body[y * W + x])
            for (j = -4; j <= 4; j++) for (i = -4; i <= 4; i++) if (x + i >= 0 && y + j >= 0 && x + i < W && y + j < H && !body[(y + j) * W + x + i])
                for (k = 0; k < 3; k++) c[(y + j) * W + x + i][k] = 255;
        for (i = 0; i < ALL; i++) for (k = 0; k < 3; k++) small[i * 3 + k] = (unsigned char)(c[i][k] + 0.5f);
        ok = large(small, big);
        for (i = 0; ok && i < ALL * 16; i++) for (k = 0; k < 3; k++) to[i * 4 + k] = big[i * 3 + k];
        for (i = 0; i < ALL; i++) small[i * 3] = small[i * 3 + 1] = small[i * 3 + 2] = (unsigned char)(much[i] + 0.5f);
        ok = ok && large(small, big);
        for (i = 0; ok && i < ALL * 16; i++) { int a = big[i * 3 + 1]; to[i * 4 + 3] = a < 6 ? 0 : a > 249 ? 255 : a; }
    }
    free(c); free(much); free(soft); free(is); free(body); free(good); free(small); free(big);
    return ok;
}

/* the average of what goes in each dot, in 1/times of the large one's */
static unsigned *fit(const unsigned char *b, int times)
{
    int w = W * times, h = H * times, x, y, i, j, k;
    unsigned *to = malloc(w * h * sizeof *to);

    if (to) for (y = 0; y < h; y++) for (x = 0; x < w; x++) {
        unsigned s[3] = { 0, 0, 0 }, much = 0, all = 0;
        for (j = y * 4 / times; j * times < (y + 1) * 4; j++) for (i = x * 4 / times; i * times < (x + 1) * 4; i++) {
            int x0 = i * times > x * 4 ? i * times : x * 4, x1 = (i + 1) * times < (x + 1) * 4 ? (i + 1) * times : (x + 1) * 4;
            int y0 = j * times > y * 4 ? j * times : y * 4, y1 = (j + 1) * times < (y + 1) * 4 ? (j + 1) * times : (y + 1) * 4, part = (x1 - x0) * (y1 - y0);
            const unsigned char *p = b + (j * W * 4 + i) * 4;
            for (k = 0; k < 3; k++) s[k] += p[k] * p[3] * part;
            much += p[3] * part; all += part;
        }
        if (much) to[y * w + x] = (much + all / 2) / all << 24 | (s[0] + much / 2) / much << 16 | (s[1] + much / 2) / much << 8 | (s[2] + much / 2) / much;
        else to[y * w + x] = (unsigned)b[(y * 4 / times * W * 4 + x * 4 / times) * 4] << 16 | b[(y * 4 / times * W * 4 + x * 4 / times) * 4 + 1] << 8 | b[(y * 4 / times * W * 4 + x * 4 / times) * 4 + 2];
    }
    return to;
}

/* The one of the demonstration's fights is this one, smaller and without the mark at its side: by measures, where each dot of it is in the title's */
enum { SMALL_X = 696, SMALL_Y = 696, SMALL_W = 328, SMALL_H = 136 };
static unsigned *fit_small(const unsigned char *b, int times)
{
    const float each = 1.78602f, left = 25.9338f, top = 6.0432f, reach = each * 4 / times;        /* of the large one's, for one of the new */
    int w = SMALL_W * times, h = SMALL_H * times, r = (int)(reach + 1), x, y, i, j, k;
    unsigned *to = malloc(w * h * sizeof *to);

    if (to) for (y = 0; y < h; y++) for (x = 0; x < w; x++) {
        float cx = ((x + 0.5f) / times * each + left) * 4 - 0.5f, cy = ((y + 0.5f) / times * each + top) * 4 - 0.5f, s[3] = { 0, 0, 0 }, much = 0, all = 0;
        int x0 = (int)floorf(cx), y0 = (int)floorf(cy);
        for (j = -r; j <= r + 1; j++) for (i = -r; i <= r + 1; i++) {
            float a = reach - fabsf(x0 + i - cx), d = reach - fabsf(y0 + j - cy);
            int X = x0 + i, Y = y0 + j;
            const unsigned char *p = b + (Y * W * 4 + X) * 4;
            if (a <= 0 || d <= 0) continue;
            all += a *= d;
            if (X < 0 || Y < 0 || X >= W * 4 || Y >= H * 4 || (X > 465 * 4 && Y > 166 * 4)) continue;
            for (k = 0; k < 3; k++) s[k] += p[k] * p[3] * a;
            much += p[3] * a;
        }
        to[y * w + x] = much < 1 ? 0 : (unsigned)(much / all + 0.5f) << 24 | (unsigned)(s[0] / much + 0.5f) << 16 | (unsigned)(s[1] / much + 0.5f) << 8 | (unsigned)(s[2] / much + 0.5f);
    }
    return to;
}

static int load(const char *name, unsigned char *b)
{
    char head[HEAD];
    FILE *f = fopen(name, "rb");
    int ok = f && fread(head, 1, HEAD, f) == HEAD && !memcmp(head, mark, HEAD) && fread(b, 1, BYTES, f) == BYTES;
    if (f) fclose(f);
    return ok;
}
static void keep(const char *name, const unsigned char *b)
{
    char part[80];
    FILE *f;
    int ok;

    snprintf(part, sizeof part, "%s.new", name);
    mkdir("data", 0755); mkdir("data/hd", 0755);
    if (!(f = fopen(part, "wb"))) return;
    ok = fwrite(mark, 1, HEAD, f) == HEAD && fwrite(b, 1, BYTES, f) == BYTES;
    ok = !fclose(f) && ok;
    if (ok) remove(name);
    if (!ok || rename(part, name)) remove(part);
}

static void *work(void *unused)
{
    unsigned char *b = malloc(BYTES);

#ifdef _WIN32
    if (asked.make) SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_IDLE);
#elif defined(__linux__)
    if (asked.make) setpriority(PRIO_PROCESS, 0, 19);
#endif
    if (b && load(file_of[LOGO_OF], b)) asked.dots = fit(b, asked.times), asked.small = fit_small(b, asked.times);
    else if (b && asked.make && build(asked.own, LOGO_OF, b)) {
        keep(file_of[LOGO_OF], b);
        asked.dots = fit(b, asked.times); asked.small = fit_small(b, asked.times);
    }
    free(b);
    __atomic_store_n(&done, 1, __ATOMIC_RELEASE);
    return 0;
}

static void ask(int times, int make)
{
    pthread_attr_t how;
    pthread_t t;

    if (working || failed || (none && !make)) return;
    asked.times = times; asked.make = make; asked.own = own; asked.dots = asked.small = 0;
    pthread_attr_init(&how); pthread_attr_setdetachstate(&how, PTHREAD_CREATE_DETACHED); pthread_attr_setstacksize(&how, 1 << 20);
    working = !pthread_create(&t, &how, work, 0);
    pthread_attr_destroy(&how);
}

int logo_look(unsigned (*dot)(int x, int y))
{
    unsigned long long key = 14695981039346656037ull;
    int i, n;

    for (i = 0; i < PIECE * PIECE; i++) { unsigned c = dot(i % PIECE, i / PIECE); key = (key ^ (c >> 24 ? 1 | (c & 0xF0F0F0F0u) >> 3 : 0)) * 1099511628211ull; }
    for (n = 0; n < (int)(sizeof logo_at / sizeof *logo_at) && (logo_at[n].key != key || logo_at[n].of != LOGO_OF); n++) {}      /* some are the same in both */
    if (n == (int)(sizeof logo_at / sizeof *logo_at)) return 0;
    if (!own) {
        for (i = 0; i < (int)(sizeof logo_at / sizeof *logo_at); i++) left += logo_at[i].of == LOGO_OF;
        if (!(own = calloc(ALL, sizeof *own))) { left = 0; return 0; }
    }
    n = logo_at[n].at;
    if (!seen[n]) {
        seen[n] = 1, left--;
        for (i = 0; i < PIECE * PIECE; i++) own[(n / ACROSS * PIECE + i / PIECE) * W + n % ACROSS * PIECE + i % PIECE] = dot(i % PIECE, i / PIECE);
    }
    return n + 1;
}

static void take(void)
{
    HD *h = &hd[HD_LOGO];

    if (!working || !__atomic_load_n(&done, __ATOMIC_ACQUIRE)) return;
    working = done = 0;
    if (!asked.dots) { if (asked.make) failed = 1; else none = 1; return; }
    free(h->dots);
    h->dots = asked.dots; h->w = W; h->h = H; h->times = asked.times; h->made++;
    if (asked.small) {
        h = &hd[HD_LOGOS];
        free(h->dots);
        h->dots = asked.small; h->w = SMALL_W; h->h = SMALL_H; h->times = asked.times; h->made++;
    }
    asked.dots = asked.small = 0;
}

int logo_sheet(int times)
{
    if (times > 4) times = 4;
    take();
    if (hd[HD_LOGO].dots && hd[HD_LOGO].times == times) return HD_LOGO;
    ask(times, own && !left);
    return -1;
}

int logo_small(int times, float x0, float y0, float x1, float y1, float *dx, float *dy)
{
    if (x0 < SMALL_X - 0.6f || y0 < SMALL_Y - 0.6f || x1 > SMALL_X + SMALL_W + 0.6f || y1 > SMALL_Y + SMALL_H + 0.6f) return -1;
    if (times > 4) times = 4;
    if (logo_sheet(times) < 0 || !hd[HD_LOGOS].dots || hd[HD_LOGOS].times != times) return -1;
    *dx = -SMALL_X; *dy = -SMALL_Y;
    return HD_LOGOS;
}

void logo_early(int times)
{
    static int asked_for;

    if (times > 4) times = 4;
    take();
    if (!asked_for) asked_for = 1, ask(times, 0);
}
