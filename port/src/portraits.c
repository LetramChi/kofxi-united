/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* portraits.c - the 47 faces of the select screen, four times larger. They are made from the player's own files, on that player's PC (enlarge.c), with
 * what the processor has to spare, and kept in data/hd, a file each, for the next times. Until one is there, the game's own is drawn.
 * The disc's faces and the cartridge's are the same dots: what one version made, the other finds. */
#include "game.h"
#include "portraits.h"
#include "enlarge.h"
#include "hd.h"
#include "portraits_at.h"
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

enum { ACROSS = 256, LARGE = 4 * ACROSS, MOST = 96, WAITS = 0, MAKING, THERE, NEVER, HEAD = 16, BYTES = HEAD + LARGE * LARGE * 3 / 2 };
#define FOLDER "data/hd"
static const char mark[8] = "KOFXIhd1";         /* another number here, and all are made again */
#define RING 0x000020                           /* the colour of the ring around each one */

typedef unsigned long long KEY;
static struct { KEY key; int state, soon; unsigned char *own; } face[MOST];
static int faces, workers, busy;
volatile int portraits_rest;
static volatile int not_now = 1;
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

static void name_of(KEY key, char *name, size_t room) { snprintf(name, room, FOLDER "/%08x%08x.bin", (unsigned)(key >> 32), (unsigned)key); }
static unsigned char *load(KEY key)
{
    char name[64];
    unsigned char *b = malloc(BYTES + 1);
    FILE *f;

    name_of(key, name, sizeof name);
    if (b && (f = fopen(name, "rb"))) {
        size_t n = fread(b, 1, BYTES + 1, f);
        fclose(f);
        if (n == BYTES && !memcmp(b, mark, 8) && !memcmp(b + 8, &key, 8)) return b;
    }
    free(b);
    return 0;
}
static int exists(KEY key)      /* not by stat: the PS2 port's -malign-double moves what is in its struct */
{
    char name[64], head[HEAD];
    FILE *f;
    int ok;

    name_of(key, name, sizeof name);
    if (!(f = fopen(name, "rb"))) return 0;
    ok = fread(head, 1, HEAD, f) == HEAD && !memcmp(head, mark, 8) && !fseek(f, 0, SEEK_END) && ftell(f) == BYTES;
    fclose(f);
    return ok;
}

/* light in all its dots, and the colour in one of each four: half the room, and it is still twice as fine as the game's */
static int keep(KEY key, const unsigned char *rgb)
{
    char name[64], part[80];
    unsigned char *b = malloc(BYTES), *l, *c;
    int x, y, i, ok = 0;
    FILE *f;

    if (!b) return 0;
    memcpy(b, mark, 8); memcpy(b + 8, &key, 8);
    l = b + HEAD; c = l + LARGE * LARGE;
    for (y = 0; y < LARGE; y += 2) for (x = 0; x < LARGE; x += 2, c += 2) {
        int red = 0, green = 0, blue = 0;
        for (i = 0; i < 4; i++) {
            int at = (y + i / 2) * LARGE + x + i % 2;
            const unsigned char *p = rgb + at * 3;
            l[at] = (19595 * p[0] + 38470 * p[1] + 7471 * p[2] + 32768) >> 16;
            red += p[0]; green += p[1]; blue += p[2];
        }
        c[0] = (-11059 * red - 21709 * green + 32768 * blue + (128 << 18) + 131071) >> 18;
        c[1] = (32768 * red - 27439 * green - 5329 * blue + (128 << 18) + 131071) >> 18;
    }
    name_of(key, name, sizeof name);
    snprintf(part, sizeof part, "%s.%p", name, (void *)b);      /* whole or not at all: the program may end, and the other version may be making it */
    if ((f = fopen(part, "wb"))) {
        ok = fwrite(b, 1, BYTES, f) == BYTES;
        ok = !fclose(f) && ok;
        if (!ok || rename(part, name)) remove(part);
        ok = ok && exists(key);
    }
    free(b);
    return ok;
}

static void *work(void *unused)
{
    unsigned char *out = malloc(LARGE * LARGE * 3);
    int i, n;

#ifdef _WIN32
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_IDLE);
#elif defined(__linux__)
    setpriority(PRIO_PROCESS, 0, 19);           /* there it is of this thread alone */
#endif
    for (;;) {
        while (portraits_resting()) usleep(200000);
        unsigned char *own;
        KEY key;
        int ok;
        pthread_mutex_lock(&lock);
        for (n = -1, i = 0; i < faces; i++) if (face[i].state == WAITS && (n < 0 || face[i].soon > face[n].soon)) n = i;
        if (n < 0 || !out) { workers--; pthread_mutex_unlock(&lock); break; }
        face[n].state = MAKING; own = face[n].own; key = face[n].key;
        pthread_mutex_unlock(&lock);
        ok = exists(key) || (enlarge(own, ACROSS, ACROSS, out) && keep(key, out));
        pthread_mutex_lock(&lock);
        face[n].state = ok ? THERE : NEVER; face[n].own = 0;
        pthread_mutex_unlock(&lock);
        free(own);
    }
    free(out);
    return 0;
}
int portraits_making(void)
{
    int i, n = 0;
    pthread_mutex_lock(&lock);
    for (i = 0; i < faces; i++) n += face[i].state == WAITS || face[i].state == MAKING;
    pthread_mutex_unlock(&lock);
    return n;
}
static int processors(void)
{
#ifdef _WIN32
    SYSTEM_INFO s;
    GetSystemInfo(&s);
    return s.dwNumberOfProcessors;
#else
    return sysconf(_SC_NPROCESSORS_ONLN);
#endif
}
int portraits_resting(void) { return portraits_rest || not_now; }
void portraits_pace(int times, int fights)
{
    static int few = -1;
    if (few < 0) few = processors() < 4, enlarge_rests = portraits_resting;
    not_now = times < 2 || (few && fights);
}
static void hire(void)                          /* with the lock */
{
    pthread_attr_t how;
    pthread_t t;
    int cores = processors(), most, waiting = 0, i;

    most = cores / 3 < 1 ? 1 : cores / 3 > 3 ? 3 : cores / 3;           /* the game has the others, and its memory: each takes some 80 MB while it works */
    for (i = 0; i < faces; i++) waiting += face[i].state == WAITS;
    mkdir("data", 0755); mkdir(FOLDER, 0755);
    pthread_attr_init(&how); pthread_attr_setdetachstate(&how, PTHREAD_CREATE_DETACHED); pthread_attr_setstacksize(&how, 1 << 20);
    while (workers < most && workers < waiting && !pthread_create(&t, &how, work, 0)) workers++;
    pthread_attr_destroy(&how);
}

/* dots: 0xFFRRGGBB or 0. The colours by their 5 high bits, that both versions have the same */
static int is_face(const unsigned *p)
{
    static const unsigned char out[4][2] = { { 0, 0 }, { 255, 0 }, { 0, 255 }, { 255, 255 } }, in[4][2] = { { 128, 3 }, { 128, 252 }, { 3, 128 }, { 252, 128 } };
    int i;
    for (i = 0; i < 4; i++) if (p[out[i][1] * ACROSS + out[i][0]] || (p[in[i][1] * ACROSS + in[i][0]] & 0xF8F8F8) != RING) return 0;
    return p[128 * ACROSS + 128] != 0;
}
static int know(const unsigned *p, int soon)
{
    KEY key = 14695981039346656037ull;
    int i, n;

    for (i = 0; i < ACROSS * ACROSS; i++) key = (key ^ (p[i] ? 1 | (p[i] & 0xF8F8F8) << 1 : 0)) * 1099511628211ull;
    pthread_mutex_lock(&lock);
    for (n = 0; n < faces && face[n].key != key; n++) {}
    if (n == faces && faces < MOST) {
        face[n].key = key; face[n].soon = 0; face[n].state = THERE;
        if (!exists(key)) {
            unsigned char *own = face[n].own = malloc(ACROSS * ACROSS * 3);
            face[n].state = own ? WAITS : NEVER;
            for (i = 0; own && i < ACROSS * ACROSS; i++) {
                unsigned c = p[i] ? p[i] : RING;
                *own++ = c >> 16; *own++ = c >> 8; *own++ = c;
            }
        }
        faces++;
    }
    if (n == MOST) n = -1;
    if (n >= 0 && soon) face[n].soon = ++busy;
    if (n >= 0 && face[n].state == WAITS) hire();
    pthread_mutex_unlock(&lock);
    return n + 1;
}
int portrait_look(unsigned (*dot)(int x, int y))
{
    unsigned *p;
    int i, n = 0;

    if (dot(0, 0) || dot(255, 255) || (dot(128, 3) & 0xF8F8F8) != RING || !(p = malloc(ACROSS * ACROSS * sizeof *p))) return 0;
    for (i = 0; i < ACROSS * ACROSS; i++) p[i] = dot(i % ACROSS, i / ACROSS);
    if (is_face(p)) n = know(p, 1);
    free(p);
    return n;
}

/* ---- those being drawn ---- */
static struct { int face, times; unsigned used; } slot[HD_PORTRAITS];
static unsigned now;
static unsigned char clip(int v) { return v < 0 ? 0 : v > 255 ? 255 : v; }

/* b, as many times larger as the screen asks: the average of what goes in each dot. And the circle, by its measures */
static void put(const unsigned char *b, int times, unsigned *to)
{
    const unsigned char *l = b + HEAD, *c = l + LARGE * LARGE;
    int w = ACROSS * times, x, y, k;
    unsigned char (*line)[LARGE][3] = malloc(4 * sizeof *line);         /* its own: two threads may be here at once */
    if (!line) return;

    for (y = 0; y < w; y++) {
        int y0 = y * 4 / times, y1 = ((y + 1) * 4 + times - 1) / times, rows = y1 - y0;
        float cy = (y + 0.5f) / times - 128;
        for (k = 0; k < rows; k++) {
            int v = y0 + k, a = v / 2 + (v & 1 ? 1 : -1);
            const unsigned char *n = c + v / 2 * LARGE, *m = c + (a < 0 ? 0 : a >= LARGE / 2 ? LARGE / 2 - 1 : a) * LARGE;        /* the colour, from the middle of its dots */
            for (x = 0; x < LARGE; x++) {
                int at = x / 2, on = at + (x & 1 ? 1 : -1), u, r, light = l[v * LARGE + x] << 16;
                on = on < 0 ? 0 : on >= LARGE / 2 ? LARGE / 2 - 1 : on;
                u = 9 * n[2 * at] + 3 * n[2 * on] + 3 * m[2 * at] + m[2 * on] - 2048; r = 9 * n[2 * at + 1] + 3 * n[2 * on + 1] + 3 * m[2 * at + 1] + m[2 * on + 1] - 2048;
                line[k][x][0] = clip((light + 5743 * r + 32768) >> 16);
                line[k][x][1] = clip((light - 1410 * u - 2925 * r + 32768) >> 16);
                line[k][x][2] = clip((light + 7258 * u + 32768) >> 16);
            }
        }
        for (x = 0; x < w; x++) {
            int x0 = x * 4 / times, x1 = ((x + 1) * 4 + times - 1) / times, s[3] = { 0, 0, 0 }, all = 0, i, j;
            float cx = (x + 0.5f) / times - 128, away = sqrtf(cx * cx + cy * cy), part = (away - 122.4f) * times + 0.5f, there = (127.8f - away) * times + 0.5f;
            if (there <= 0) { to[y * w + x] = RING; continue; }
            for (j = 0; j < rows; j++) for (i = x0; i < x1; i++) {      /* in 1/times of its dots */
                int a = (i + 1) * times < (x + 1) * 4 ? (i + 1) * times : (x + 1) * 4, d = i * times > x * 4 ? i * times : x * 4;
                int e = (y0 + j + 1) * times < (y + 1) * 4 ? (y0 + j + 1) * times : (y + 1) * 4, g = (y0 + j) * times > y * 4 ? (y0 + j) * times : y * 4, much = (a - d) * (e - g);
                for (k = 0; k < 3; k++) s[k] += much * line[j][i][k];
                all += much;
            }
            if (part > 0) {
                int m = part > 1 ? 256 : (int)(part * 256);
                for (k = 0; k < 3; k++) s[k] = (s[k] * (256 - m) + (RING >> (16 - 8 * k) & 255) * all * m) >> 8;
            }
            to[y * w + x] = (unsigned)(there >= 1 ? 255 : there * 255) << 24 | (s[0] / all) << 16 | (s[1] / all) << 8 | s[2] / all;
        }
    }
    free(line);
}

/* It takes some milliseconds: a thread does it, and the game's own is drawn meanwhile, a frame or two. All that the game shows is asked for in each frame */
static struct { int face, times; KEY key; unsigned *dots; } asked;      /* dots: it is there */
static int preparing, prepared;
static void *prepare(void *unused)
{
    unsigned char *b = load(asked.key);

    if (b && (asked.dots = malloc(ACROSS * asked.times * ACROSS * asked.times * sizeof *asked.dots))) put(b, asked.times, asked.dots);
    free(b);
    __atomic_store_n(&prepared, 1, __ATOMIC_RELEASE);
    return 0;
}

int portrait_sheet(int n, int times)
{
    int i, old = 0, state;

    if (n < 1 || n > faces) return -1;
    if (times > 4) times = 4;
    if (preparing && __atomic_load_n(&prepared, __ATOMIC_ACQUIRE)) {
        preparing = prepared = 0;
        if (!asked.dots) face[asked.face - 1].state = NEVER;            /* somebody took its file away: the next time the game starts */
        else {
            HD *h;
            for (i = 0; i < HD_PORTRAITS; i++) if (slot[i].used < slot[old].used) old = i;
            h = &hd[HD_PORTRAIT + old];
            free(h->dots);
            h->dots = asked.dots; h->w = h->h = ACROSS; h->times = asked.times; h->made++;
            slot[old].face = asked.face; slot[old].times = asked.times; slot[old].used = ++now;
        }
        asked.dots = 0;
    }
    for (i = 0; i < HD_PORTRAITS; i++) if (slot[i].face == n && slot[i].times == times && hd[HD_PORTRAIT + i].dots) { slot[i].used = ++now; return HD_PORTRAIT + i; }
    pthread_mutex_lock(&lock);
    state = face[n - 1].state;
    if (state == WAITS) face[n - 1].soon = ++busy;
    pthread_mutex_unlock(&lock);
    if (state == THERE && !preparing) {
        pthread_attr_t how;
        pthread_t t;
        asked.face = n; asked.times = times; asked.key = face[n - 1].key; asked.dots = 0;
        pthread_attr_init(&how); pthread_attr_setdetachstate(&how, PTHREAD_CREATE_DETACHED);
        preparing = !pthread_create(&t, &how, prepare, 0);
        pthread_attr_destroy(&how);
    }
    return -1;
}

/* ---- the small ones ----
 * The sheet has them in four groups, each in cells: of 36 dots and of 50, in colour, and then grey, those that are taken. The arcade's has four grey ones
 * more, of 50, after those in colour, and the PS2's characters go over all but the first of them: here these are at the end of that row */
enum { SMALL_TOP = 536, SMALL_HIGH = 472, CHARACTERS = sizeof small_face / sizeof *small_face };
static const struct { short y, cell, row, size, large, grey, many; float out, in; } group[5] = {      /* many: the last ones have no grey face */
    { 536, 40, 25, 36, 0, 0, 47, 17.9f, 15.9f }, { 616, 56, 18, 50, 1, 0, 47, 24.7f, 23.0f }, { 808, 40, 25, 36, 0, 1, 40, 17.9f, 15.9f }, { 888, 56, 18, 50, 1, 1, 36, 24.7f, 23.0f },
    { 616, 56, 18, 50, 1, 1, 40, 24.7f, 23.0f } };
enum { GREY = 36, GREYS = 4, OF_GREY = 47 };      /* the last group: these four, from that place on */
static struct { int times, many, own; unsigned *dots; char has[CHARACTERS]; } made;         /* own: 1 the sheet is the console's, 2 the arcade's */
static char has_small[CHARACTERS];
static int making_small, small_done, small_many, small_wait;

/* what the large one has at u, v from the middle of a small one: the average of the dots that go there, more of those in the middle. Where it has its ring, what is beside it */
static void from_large(const unsigned *large, const short *at, float u, float v, float each, int r, float *s)
{
    float cx = at[1] / 25.0f + u * at[0] / 25.0f - 0.5f, cy = at[2] / 25.0f + v * at[0] / 25.0f - 0.5f, all = 0;
    int x0 = (int)floorf(cx), y0 = (int)floorf(cy), i, j;

    for (j = -r; j <= r + 1; j++) for (i = -r; i <= r + 1; i++) {
        float a = fabsf(x0 + i - cx), b = fabsf(y0 + j - cy), much = (each - a) * (each - b), px = x0 + i - 511.5f, py = y0 + j - 511.5f, gone = px * px + py * py;
        unsigned c;
        if (a >= each || b >= each) continue;
        if (gone > 484 * 484) { gone = 484 / sqrtf(gone); px *= gone; py *= gone; }
        c = large[(int)(py + 512) * LARGE + (int)(px + 512)];
        s[0] += much * (c >> 16 & 255); s[1] += much * (c >> 8 & 255); s[2] += much * (c & 255); all += much;
    }
    s[0] /= all; s[1] /= all; s[2] /= all;
}
/* one of the small ones */
static void cut(const unsigned *large, int n, const short *at, int times, int grey, float out, float in, int left, int top)
{
    const float each = at[0] / 100.0f * 4 / times;          /* of the large one's 1024, for one of the new */
    const int w = n * times, r = (int)(each + 0.999f);
    int x, y, k;

    for (y = 0; y < w; y++) for (x = 0; x < w; x++) {
        float u = (x + 0.5f) / times - n / 2.0f, v = (y + 0.5f) / times - n / 2.0f, away = sqrtf(u * u + v * v);
        float there = (out - away) * times + 0.5f, ring = (away - in) * times + 0.5f, s[3] = { 0, 0, 0 };
        if (there <= 0) continue;
        if (ring < 1) {
            from_large(large, at, u, v, each, r, s);
            if (grey) s[0] = s[1] = s[2] = 0.299f * s[0] + 0.587f * s[1] + 0.114f * s[2];
            if (ring > 0) for (k = 0; k < 3; k++) s[k] *= 1 - ring;
        }
        made.dots[(top + y) * LARGE * times + left + x] = (unsigned)((there < 1 ? there : 1) * 255) << 24 | (unsigned)(s[0] + 0.5f) << 16 | (unsigned)(s[1] + 0.5f) << 8 | (unsigned)(s[2] + 0.5f);
    }
}
typedef struct { int size, at; float inside, in, out; } CUT;
static void repaint(const unsigned *large, const unsigned *own, const CUT *c, const short *at, int times, unsigned *to, int wide);
static int plain(unsigned c);
/* The large one ends where its circle does, and the small ones show more, some of them a lot (the hair of Terry): there `cut` only goes on with the last
 * dot. So they are painted as the leader's: what the game's own has in each dot is what these have around it. 0: the game's is not there, or it is not that one */
static int cut_as_own(const unsigned *large, int g, int i, int cell, int times, int off)
{
    CUT c = { group[g].size, 0, group[g].in - 0.9f, group[g].in, group[g].out };
    int n = c.size, x, y, k, in = 0, from = cell;
    unsigned own[50 * 50];

    if (g == 4 || !made.own) return 0;
    if (g == 1 && i >= 40 && made.own == 2) from++;             /* the arcade's has a grey one before them */
    for (y = 0; y < n; y++) for (x = 0; x < n; x++) {
        unsigned d = own[y * n + x] = hd_game(HD_SELECT, from % group[g].row * group[g].cell + off + x, group[g].y + from / group[g].row * group[g].cell + off + y);
        float u = x + 0.5f - n / 2.0f, v = y + 0.5f - n / 2.0f;
        if (u * u + v * v < 100) for (k = 0; k < 24; k += 8) in += d >> k & 255;
    }
    if (!in) return 0;                                          /* nothing there */
    repaint(large, own, &c, small_face[i].at[group[g].large], times, made.dots + (group[g].y - SMALL_TOP + cell / group[g].row * group[g].cell + off) * times * LARGE * times + (cell % group[g].row * group[g].cell + off) * times, LARGE * times);
    return 1;
}
static void *make_small(void *unused)
{
    unsigned *large = malloc(LARGE * LARGE * sizeof *large);
    int i, g, times = made.times;

#ifdef _WIN32
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);
#endif
    made.many = 0;
    made.dots = calloc(LARGE * times * SMALL_HIGH * times, sizeof *made.dots);
    for (i = 0; i < CHARACTERS; i++) {
        unsigned char *b = made.dots && large ? load(small_face[i].key) : 0;
        if ((made.has[i] = b != 0)) {
            put(b, 4, large);
            for (g = 0; g < 5; g++) if (i < group[g].many && (g < 4 || i >= GREY)) {
                int cell = g < 4 ? i : OF_GREY + i - GREY;
                int off = (group[g].cell - group[g].size) / 2;
                if (!cut_as_own(large, g, i, cell, times, off)) cut(large, group[g].size, small_face[i].at[group[g].large], times, group[g].grey, group[g].out, group[g].in, (cell % group[g].row * group[g].cell + off) * times, (group[g].y - SMALL_TOP + cell / group[g].row * group[g].cell + off) * times);
            }
            made.many++;
        }
        free(b);
    }
    free(large);
    __atomic_store_n(&small_done, 1, __ATOMIC_RELEASE);
    return 0;
}
static void team_ahead(int times);
static void icons_ahead(int times);
int portrait_small_same;
void portrait_early(int times)
{
    HD *h = &hd[HD_SMALL];

    if (times > 4) times = 4;
    if (making_small && __atomic_load_n(&small_done, __ATOMIC_ACQUIRE)) {
        making_small = small_done = 0;
        small_wait = 600;
        if (made.dots && made.many) {
            free(h->dots);
            h->dots = made.dots; h->w = LARGE; h->h = SMALL_HIGH; h->times = made.times; h->made++;
            portrait_small_same = !memcmp(has_small, made.has, sizeof has_small);
            memcpy(has_small, made.has, sizeof has_small); small_many = made.many;
        } else free(made.dots);
        made.dots = 0;
    }
    hd_ahead(times);
    team_ahead(times);
    icons_ahead(times);
    if (small_wait > 0) small_wait--;
    if (!making_small && hd_kept(HD_SELECT) && ((h->dots && h->times != times) || ((!h->dots || small_many < CHARACTERS) && !small_wait))) {        /* some were not there yet: again after some seconds. Never without the game's own: the first time they were seen a moment with stripes over the hair */
        pthread_attr_t how;
        pthread_t t;
        made.times = times;
        made.own = !hd_game(HD_SELECT, 862, 772) && !hd_game(HD_SELECT, 885, 774) ? 2 : 1;
        pthread_attr_init(&how); pthread_attr_setdetachstate(&how, PTHREAD_CREATE_DETACHED);
        making_small = !pthread_create(&t, &how, make_small, 0);
        pthread_attr_destroy(&how);
    }
}
static int plain(unsigned c) { int r = c >> 16 & 255, g = c >> 8 & 255, b = c & 255; return abs(r - g) < 10 && abs(g - b) < 10; }
int portrait_small_high(void) { return SMALL_HIGH; }
int portrait_small(int times, float x0, float y0, float x1, float y1, float *dx, float *dy)
{
    int g, i;

    if (times > 4) times = 4;
    if (y0 < SMALL_TOP - 0.6f || !hd[HD_SMALL].dots || hd[HD_SMALL].times != times) return 0;
    for (g = 0; g < 4; g++) {
        int c = group[g].cell, x = (int)((x0 + x1) / 2) / c, y = (int)floorf(((y0 + y1) / 2 - group[g].y) / c), cell = y * group[g].row + x, to;
        if (y < 0 || x >= group[g].row || cell >= (g == 1 ? CHARACTERS + 1 : group[g].many)) continue;
        if (x0 < x * c - 0.6f || x1 > x * c + c + 0.6f || y0 < group[g].y + y * c - 0.6f || y1 > group[g].y + y * c + c + 0.6f) continue;
        i = to = cell;
        if (g == 1 && cell >= 40) {
            int arcade = !hd_game(HD_SELECT, 862, 772) && !hd_game(HD_SELECT, 885, 774), k, grey = 1;      /* there the PS2's has a name */
            for (k = 12; k < 44; k += 3) grey &= plain(hd_game(HD_SELECT, x * c + k, 756)) && plain(hd_game(HD_SELECT, x * c + 28, 728 + k));
            if (!arcade) {}
            else if (cell < 40 + GREYS && grey) i = cell - 40 + GREY, to = OF_GREY + cell - 40;
            else i = to = cell - 1;
        }
        if (i >= CHARACTERS || !has_small[i]) continue;
        *dx = (to % group[g].row - x) * c; *dy = (to / group[g].row - y) * c - SMALL_TOP;
        return 1;
    }
    return 0;
}

/* ---- those of the leader's screen and the order's, and of the life bars ----
 * 128 x 128 the first; 72 x 72 and 32 x 32 the others, in the picture of the signs. They are the large ones too, but painted again: a shade from
 * below, and more contrast. So the large one gives the lines, and the game's own, that is at hand, the colour that there is around each place.
 * CUT: how many dots, which of small_face's measures; to where there is a face, a ring and something, from the middle */
static const CUT order_cut = { 128, 2, 41, 42.2f, 48.2f }, bar_cut = { 72, 3, 30.5f, 31.7f, 34.6f }, partner_cut = { 32, 4, 12, 13.2f, 15.5f };
enum { TEAM = 128, BAR = 72, PARTNER = 32 };
static unsigned *team_own[CHARACTERS];
static struct { int face, times; unsigned used; } team_slot[2][HD_TEAMS];
static struct { int bars, face, times; unsigned *dots; } team_asked;
static int team_making, team_done, soon[HD_TEAMS];

int portrait_team_look(unsigned (*dot)(int x, int y))
{
    KEY key = 14695981039346656037ull;
    unsigned *p;
    int i, n;

    if (dot(0, 0) || dot(127, 127) || dot(64, 13) || (dot(64, 18) & 0xFFF8F8F8) != 0xFF000000 || (dot(18, 64) & 0xFFF8F8F8) != 0xFF000000 || !(p = malloc(TEAM * TEAM * sizeof *p))) return 0;
    for (i = 0; i < TEAM * TEAM; i++) p[i] = dot(i % TEAM, i / TEAM), key = (key ^ (p[i] ? 1 | (p[i] & 0xF8F8F8) << 1 : 0)) * 1099511628211ull;
    for (n = 0; n < CHARACTERS && small_face[n].order != key; n++) {}
    if (n < CHARACTERS && !team_own[n]) team_own[n] = p; else free(p);          /* it stays: a thread may be reading it */
    return n < CHARACTERS ? n + 1 : 0;
}

/* a: what there is in each dot, and how much it counts, smoothed around it */
static void around(float (*a)[4], float (*b)[4], int size)
{
    static const float part[5] = { 0.0833f, 0.2350f, 0.3325f, 0.2350f, 0.0833f };       /* 1.2 dots */
    int pass, x, y, i, k;
    for (pass = 0; pass < 2; pass++) for (y = 0; y < size; y++) for (x = 0; x < size; x++) for (k = 0; k < 4; k++) {
        float sum = 0;
        for (i = -2; i <= 2; i++) {
            int u = pass ? x : x + i, v = pass ? y + i : y;
            if (u >= 0 && v >= 0 && u < size && v < size) sum += part[i + 2] * (pass ? b : a)[v * size + u][k];
        }
        (pass ? a : b)[y * size + x][k] = sum;
    }
    for (i = 0; i < size * size; i++) for (k = 0; k < 3; k++) a[i][k] /= a[i][3] + 1e-4f;
}
/* where the large one has already ended (from_large only goes on with its last dot, in stripes): the game's own dots, softly */
static void past_it(const unsigned *own, const CUT *c, const short *at, int times, int x, int y, float *s)
{
    float half = c->size / 2.0f, u = (x + 0.5f) / times, v = (y + 0.5f) / times, px = at[1] / 25.0f + (u - half) * at[0] / 25.0f - 512, py = at[2] / 25.0f + (v - half) * at[0] / 25.0f - 512;
    float much = (sqrtf(px * px + py * py) - 470) / 14, sum[4] = { 0, 0, 0, 0 };
    int x0 = (int)floorf(u - 0.5f), y0 = (int)floorf(v - 0.5f), i, j, k;

    if (much <= 0) return;
    if (much > 1) much = 1;
    for (j = -1; j <= 2; j++) for (i = -1; i <= 2; i++) {
        int X = x0 + i, Y = y0 + j;
        float a = X + 0.5f - u, b = Y + 0.5f - v, w = 1.5f - sqrtf(a * a + b * b), d = (X + 0.5f - half) * (X + 0.5f - half) + (Y + 0.5f - half) * (Y + 0.5f - half);
        if (w <= 0 || X < 0 || Y < 0 || X >= c->size || Y >= c->size || d >= c->inside * c->inside) continue;
        w *= w;
        for (k = 0; k < 3; k++) sum[k] += w * (own[Y * c->size + X] >> (16 - 8 * k) & 255);
        sum[3] += w;
    }
    if (sum[3] > 0) for (k = 0; k < 3; k++) s[k] += much * (sum[k] / sum[3] - s[k]);
}
/* own: the game's, size x size; to: rows of wide dots */
static void repaint(const unsigned *large, const unsigned *own, const CUT *c, const short *at, int times, unsigned *to, int wide)
{
    const int size = c->size, w = size * times;
    const float each = at[0] / 100.0f * 4 / times, half = size / 2.0f, all = c->in + 1;
    float (*dot)[3] = calloc(w * w, sizeof *dot), (*a)[4] = malloc(size * size * sizeof *a), (*b)[4] = malloc(size * size * sizeof *b);
    int x, y, i, j, k, pass;

    if (dot && a && b) {
        for (y = 0; y < w; y++) for (x = 0; x < w; x++) {
            float u = (x + 0.5f) / times - half, v = (y + 0.5f) / times - half;
            if (u * u + v * v < all * all) from_large(large, at, u, v, each, (int)(each + 0.999f), dot[y * w + x]), past_it(own, c, at, times, x, y, dot[y * w + x]);
        }
        for (pass = 0; pass < 3; pass++) {
            for (y = 0; y < size; y++) for (x = 0; x < size; x++) {
                float *d = a[y * size + x], s[3] = { 0, 0, 0 }, u = x + 0.5f - half, v = y + 0.5f - half;
                if ((d[3] = u * u + v * v < c->inside * c->inside) == 0) { d[0] = d[1] = d[2] = 0; continue; }
                for (j = 0; j < times; j++) for (i = 0; i < times; i++) for (k = 0; k < 3; k++) s[k] += dot[(y * times + j) * w + x * times + i][k];
                for (k = 0; k < 3; k++) d[k] = (own[y * size + x] >> (16 - 8 * k) & 255) - s[k] / (times * times);
            }
            around(a, b, size);
            for (y = 0; y < w; y++) for (x = 0; x < w; x++) {
                float u = (x + 0.5f) / times, v = (y + 0.5f) / times, p[3], q[3];
                int x0 = (int)u, y0 = (int)v;
                if ((u - half) * (u - half) + (v - half) * (v - half) >= all * all) continue;
                u -= x0 + 0.5f; v -= y0 + 0.5f;         /* and between the dots, without corners */
                p[0] = (0.5f - u) * (0.5f - u) / 2; p[1] = 0.75f - u * u; p[2] = (0.5f + u) * (0.5f + u) / 2;
                q[0] = (0.5f - v) * (0.5f - v) / 2; q[1] = 0.75f - v * v; q[2] = (0.5f + v) * (0.5f + v) / 2;
                for (k = 0; k < 3; k++) {
                    float sum = dot[y * w + x][k];
                    for (j = 0; j < 3; j++) for (i = 0; i < 3; i++) {
                        int X = x0 + i - 1, Y = y0 + j - 1;
                        if (X >= 0 && Y >= 0 && X < size && Y < size) sum += p[i] * q[j] * a[Y * size + X][k];
                    }
                    dot[y * w + x][k] = sum < 0 ? 0 : sum > 255 ? 255 : sum;
                }
            }
        }
        for (y = 0; y < w; y++) for (x = 0; x < w; x++) {
            float u = (x + 0.5f) / times - half, v = (y + 0.5f) / times - half, away = sqrtf(u * u + v * v), there = (c->out - away) * times + 0.5f, in = (c->in - away) * times + 0.5f;
            const float *s = dot[y * w + x];
            in = in < 0 ? 0 : in > 1 ? 1 : in;
            to[y * wide + x] = there <= 0 ? 0 : (unsigned)((there < 1 ? there : 1) * 255) << 24 | (unsigned)(s[0] * in + 0.5f) << 16 | (unsigned)(s[1] * in + 0.5f) << 8 | (unsigned)(s[2] * in + 0.5f);
        }
    }
    free(dot); free(a); free(b);
}
/* where the life bars' two of a character are in the picture of the signs: rows of 14 and of 32, and the seven that the arcade has not at the end */
static void bar_place(int i, int partner, int *x, int *y)
{
    if (partner) *x = i < 40 ? i % 32 * 32 : 696 + 32 * (i - 40), *y = i < 40 ? 552 + i / 32 * 32 : 992;
    else if (i < 40) *x = i % 14 * 72, *y = 336 + i / 14 * 72;
    else *x = 696 + (i < 43 ? i - 40 : i - 43) * 72, *y = i < 43 ? 832 : 904;
}
static void *team_prepare(void *unused)
{
    int n = team_asked.face - 1, times = team_asked.times, w = team_asked.bars ? BAR + PARTNER : TEAM, h = team_asked.bars ? BAR : TEAM, k, i;
    unsigned char *b = load(small_face[n].key);
    unsigned *large = b ? malloc(LARGE * LARGE * sizeof *large) : 0, *to = large ? calloc(w * times * h * times, sizeof *to) : 0;

    if (to) {
        put(b, 4, large);
        if (!team_asked.bars) repaint(large, team_own[n], &order_cut, small_face[n].at[order_cut.at], times, to, w * times);
        else for (k = 0; k < 2; k++) {
            const CUT *c = k ? &partner_cut : &bar_cut;
            unsigned own[BAR * BAR];
            int x, y;
            bar_place(n, k, &x, &y);
            for (i = 0; i < c->size * c->size; i++) own[i] = hd_game(HD_SIGNS, x + i % c->size, y + i / c->size);
            repaint(large, own, c, small_face[n].at[c->at], times, to + (k ? BAR * times : 0), w * times);
        }
    }
    free(b); free(large);
    team_asked.dots = to;
    __atomic_store_n(&team_done, 1, __ATOMIC_RELEASE);
    return 0;
}
static int team(int bars, int n, int times)
{
    static unsigned count, not_yet;
    int i, old = 0;

    if (n < 1 || n > CHARACTERS || (bars ? !hd_kept(HD_SIGNS) : !team_own[n - 1])) return -1;
    if (times > 4) times = 4;
    if (team_making && __atomic_load_n(&team_done, __ATOMIC_ACQUIRE)) {
        team_making = team_done = 0;
        if (team_asked.dots) {
            int b = team_asked.bars;
            HD *h;
            for (i = 0; i < HD_TEAMS; i++) if (team_slot[b][i].used < team_slot[b][old].used) old = i;
            h = &hd[(b ? HD_GAUGE : HD_TEAM) + old];
            free(h->dots);
            h->dots = team_asked.dots; h->w = b ? BAR + PARTNER : TEAM; h->h = b ? BAR : TEAM; h->times = team_asked.times; h->made++;
            team_slot[b][old].face = team_asked.face; team_slot[b][old].times = team_asked.times; team_slot[b][old].used = ++count;
            team_asked.dots = 0;
        } else not_yet = 600;                   /* its large one is not made: again after a while */
    }
    for (i = 0; i < HD_TEAMS; i++) {
        int which = (bars ? HD_GAUGE : HD_TEAM) + i;
        if (team_slot[bars][i].face == n && team_slot[bars][i].times == times && hd[which].dots) { team_slot[bars][i].used = ++count; return which; }
    }
    if (not_yet) { not_yet--; return -1; }
    if (!team_making) {
        pthread_attr_t how;
        pthread_t t;
        team_asked.bars = bars; team_asked.face = n; team_asked.times = times; team_asked.dots = 0;
        pthread_attr_init(&how); pthread_attr_setdetachstate(&how, PTHREAD_CREATE_DETACHED);
        team_making = !pthread_create(&t, &how, team_prepare, 0);
        pthread_attr_destroy(&how);
    }
    return -1;
}
int portrait_team(int n, int times) { return team(0, n, times); }
void portrait_team_soon(int n)
{
    int i;
    for (i = 0; i < HD_TEAMS && soon[i]; i++) {}
    if (n && i < HD_TEAMS) soon[i] = n;
}
static void team_ahead(int times)
{
    int i;
    for (i = 0; i < HD_TEAMS && !soon[i]; i++) {}
    if (i < HD_TEAMS && portrait_team(soon[i], times) >= 0) soon[i] = 0;
}
int portrait_gauge(int times, float x0, float y0, float x1, float y1, float *dx, float *dy)
{
    int i, partner, x, y, n;

    if (y0 < 336 - 0.6f || (y1 > 616.6f && y0 < 832 - 0.6f)) return -1;
    for (partner = 0; partner < 2; partner++) for (i = 0; i < CHARACTERS; i++) {
        bar_place(i, partner, &x, &y);
        n = partner ? PARTNER : BAR;
        if (x0 < x - 0.6f || y0 < y - 0.6f || x1 > x + n + 0.6f || y1 > y + n + 0.6f) continue;
        *dx = (partner ? BAR : 0) - x; *dy = -y;
        return team(1, i + 1, times);
    }
    return -1;
}

/* ---- the ranking's, and those of the menus where a character is chosen ----
 * The same ones with other colours: as the small ones of 36, painted again with what the game's own have. In cells of 64, as the menus' are; and in the last ones
 * what goes over the one that is chosen, by its measures */
enum { ICON = 64, ICON_ROW = 8, ICON_ROWS = 7, ICONS = ICON_ROW * ICON_ROWS, ICON_DOTS = 36, CHOSEN = 47 };
static const CUT icon_cut = { ICON_DOTS, 0, 15, 15.9f, 17.9f };
static struct { int times, many, there; unsigned *dots; char has[CHARACTERS]; } icons;      /* there: how many the game had */
static char has_icon[CHARACTERS];
static int making_icons, icons_done, icons_many, icons_of, icons_wait;

/* which one is in this cell of a menu's sheet: the first cell is black */
static int menu_icon(int which, int cell)
{
    if (!cell) return -1;
    if (which == HD_FACES1) return cell - 1;
    return cell > 19 ? -1 : cell > 16 ? CHOSEN + cell - 17 : cell == 5 ? 37 : cell == 7 ? 35 : cell + 30;
}
static int icon_own(int i, unsigned *own)       /* the game's, from the sheet that there is. 0: none */
{
    int which = HD_RANK, x = i % 12 * 40 + 2, y = i / 12 * 40 + 2, k, in = 0;

    if (!hd_kept(HD_RANK)) {
        for (which = i < 31 ? HD_FACES1 : HD_FACES, k = 1; menu_icon(which, k) != i; k++) {}
        x = k % 4 * ICON + 14; y = k / 4 * ICON + 14;
    }
    for (k = 0; k < ICON_DOTS * ICON_DOTS; k++) in |= (own[k] = hd_game(which, x + k % ICON_DOTS, y + k / ICON_DOTS)) & 0xFFFFFF;
    return in != 0;
}
static void chosen(int n, int times, unsigned *to)
{
    static const struct { short of; float out; unsigned c; } ring[] = {        /* the largest first; a colour of 0: nothing there */
        { 0, 18, 0xFF000000 }, { 0, 16, 0xFF7C7C7B }, { 1, 20, 0xFFFFFEA1 }, { 1, 16, 0 },
        { 2, 22, 0xFFFFFFFF }, { 2, 20, 0xFFFCB051 }, { 2, 18, 0xFFFFFFFF }, { 2, 16, 0xFFFCB051 }, { 2, 14, 0 } };
    int w = ICON * times, x, y, i, k;

    for (y = 0; y < w; y++) for (x = 0; x < w; x++) {
        float u = (x + 0.5f) / times - ICON / 2, v = (y + 0.5f) / times - ICON / 2, away = sqrtf(u * u + v * v), s[3] = { 0, 0, 0 }, much = 0;
        for (i = 0; i < (int)(sizeof ring / sizeof *ring); i++) {
            float in = (ring[i].out - away) * times + 0.5f;
            if (ring[i].of != n || in <= 0) continue;
            if (in > 1) in = 1;
            if (!much) for (k = 0; k < 3; k++) s[k] = ring[i].c >> (16 - 8 * k) & 255;
            else if (ring[i].c) for (k = 0; k < 3; k++) s[k] += in * ((ring[i].c >> (16 - 8 * k) & 255) - s[k]);
            much = ring[i].c ? much + in * (1 - much) : much * (1 - in);
        }
        to[y * LARGE / 2 * times + x] = much <= 0 ? 0 : (unsigned)(much * 255 + 0.5f) << 24 | (unsigned)(s[0] + 0.5f) << 16 | (unsigned)(s[1] + 0.5f) << 8 | (unsigned)(s[2] + 0.5f);
    }
}
/* all of them are kept, for the next times: a second or so to make, and a moment to read */
static const char icons_mark[8] = "KOFXIic1";   /* another number here, and they are made again */
static void icons_name(char *name, size_t room, int times) { snprintf(name, room, FOLDER "/icons-%s-x%d.bin", LOGO_OF ? "ps2" : "arcade", times); }
static int icons_file(int keep, size_t size)
{
    char name[64], part[80], head[8];
    FILE *f;
    int ok;

    icons_name(name, sizeof name, icons.times);
    if (!keep) {
        f = fopen(name, "rb");
        ok = f && fread(head, 1, 8, f) == 8 && !memcmp(head, icons_mark, 8) && fread(icons.dots, 1, size, f) == size;
        if (f) fclose(f);
        return ok;
    }
    snprintf(part, sizeof part, "%s.new", name);
    mkdir("data", 0755); mkdir(FOLDER, 0755);
    if (!(f = fopen(part, "wb"))) return 0;
    ok = fwrite(icons_mark, 1, 8, f) == 8 && fwrite(icons.dots, 1, size, f) == size;
    ok = !fclose(f) && ok;
    if (ok) remove(name);
    if (!ok || rename(part, name)) remove(part);
    return ok;
}
static void *make_icons(void *unused)
{
    /* the arcade's ranking has the seven of the other version cut in another way: how many times larger, and how far from there, by 1000 */
    static const short other[7][3] = { { 890, -243, -1592 }, { 967, -50, -1395 }, { 970, -88, -1555 }, { 971, -918, 1149 }, { 915, 804, -983 }, { 951, -795, -1710 }, { 933, -126, -1383 } };
    unsigned *large = malloc(LARGE * LARGE * sizeof *large);
    int i, k, times = icons.times, wide = ICON * ICON_ROW * times;

#ifdef _WIN32
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);
#endif
    icons.many = 0;
    icons.dots = calloc(wide * ICON * ICON_ROWS * times, sizeof *icons.dots);
    if (icons.dots && icons_file(0, wide * ICON * ICON_ROWS * times * sizeof *icons.dots)) {
        memset(icons.has, 1, sizeof icons.has); icons.many = icons.there = CHARACTERS;
        free(large);
        __atomic_store_n(&icons_done, 1, __ATOMIC_RELEASE);
        return 0;
    }
    if (icons.dots) memset(icons.dots, 0, wide * ICON * ICON_ROWS * times * sizeof *icons.dots);        /* half a file */
    for (i = 0; i < CHARACTERS; i++) {
        unsigned own[ICON_DOTS * ICON_DOTS];
        unsigned char *b = icons.dots && large && icon_own(i, own) ? load(small_face[i].key) : 0;
        if ((icons.has[i] = b != 0)) {
            short at[3];
            for (k = 0; k < 3; k++) at[k] = small_face[i].at[0][k];
            if (i >= 40 && !LOGO_OF && hd_kept(HD_RANK)) {
                const short *o = other[i - 40];
                at[1] += o[1] * at[0] / 1000; at[2] += o[2] * at[0] / 1000; at[0] = at[0] * o[0] / 1000;
            }
            put(b, 4, large);
            repaint(large, own, &icon_cut, at, times, icons.dots + (i / ICON_ROW * ICON + 14) * times * wide + (i % ICON_ROW * ICON + 14) * times, wide);
            icons.many++;
        }
        free(b);
    }
    for (i = 0; icons.dots && i < 3; i++) chosen(i, times, icons.dots + (CHOSEN + i) / ICON_ROW * ICON * times * wide + (CHOSEN + i) % ICON_ROW * ICON * times);
    if (icons.dots && icons.many == CHARACTERS) icons_file(1, wide * ICON * ICON_ROWS * times * sizeof *icons.dots);
    free(large);
    __atomic_store_n(&icons_done, 1, __ATOMIC_RELEASE);
    return 0;
}
static void icons_ahead(int times)              /* in each frame: as soon as the game has them */
{
    HD *h = &hd[HD_ICONS];
    int all = hd_kept(HD_RANK) ? CHARACTERS : (hd_kept(HD_FACES1) ? 31 : 0) + (hd_kept(HD_FACES) ? CHARACTERS - 31 : 0);     /* a menu's second sheet comes when somebody in it is seen */

    if (making_icons && __atomic_load_n(&icons_done, __ATOMIC_ACQUIRE)) {
        making_icons = icons_done = 0;
        icons_wait = 600;
        if (icons.dots && icons.many) {
            free(h->dots);
            h->dots = icons.dots; h->w = ICON * ICON_ROW; h->h = ICON * ICON_ROWS; h->times = icons.times; h->made++;
            memcpy(has_icon, icons.has, sizeof has_icon); icons_many = icons.many; icons_of = icons.there;
        } else free(icons.dots);
        icons.dots = 0;
    }
    if (icons_wait > 0) icons_wait--;
    if (!making_icons && times > 1 && all && ((h->dots && (h->times != times || all > icons_of)) || ((!h->dots || icons_many < all) && !icons_wait))) {
        pthread_attr_t how;
        pthread_t t;
        icons.times = times; icons.there = all;
        pthread_attr_init(&how); pthread_attr_setdetachstate(&how, PTHREAD_CREATE_DETACHED);
        making_icons = !pthread_create(&t, &how, make_icons, 0);
        pthread_attr_destroy(&how);
    }
}
int portrait_icon(int which, int times, float x0, float y0, float x1, float y1, float *dx, float *dy)
{
    int rank = which == HD_RANK, c = rank ? 40 : ICON, row = rank ? 12 : 4, x = (int)((x0 + x1) / 2) / c, y = (int)((y0 + y1) / 2) / c, i;

    if ((!rank && which != HD_FACES && which != HD_FACES1) || !hd[HD_ICONS].dots || x >= row || (rank && y > 3)) return 0;
    if (times > 4) times = 4;
    if (hd[HD_ICONS].times != times || x0 < x * c - 0.6f || x1 > x * c + c + 0.6f || y0 < y * c - 0.6f || y1 > y * c + c + 0.6f) return 0;
    i = rank ? y * row + x : menu_icon(which, y * row + x);
    if (i < 0 || (rank && i >= CHARACTERS) || (i < CHARACTERS && !has_icon[i])) return 0;
    *dx = i % ICON_ROW * ICON - x * c + (ICON - c) / 2; *dy = i / ICON_ROW * ICON - y * c + (ICON - c) / 2;
    return 1;
}

/* ---- those of the disc: PS.GRC is packed, and has 56 parts: 8 to 54 are the faces, a number for each dot, and the last one their colours ---- */
static void *select_sheet;
void *portraits_select(void) { return __atomic_load_n(&select_sheet, __ATOMIC_ACQUIRE) ? __atomic_exchange_n(&select_sheet, (void *)0, __ATOMIC_ACQUIRE) : 0; }
static void *read_all(void *name)
{
    enum { ROOM = 8 << 20 };
    unsigned char *b = 0, *u = malloc(ROOM);
    unsigned *p = malloc(ACROSS * ACROSS * sizeof *p), at[56], n = 0, i, k, size = 0;
    FILE *f = fopen(name, "rb");

    if (f) {
        fseek(f, 0, SEEK_END); size = ftell(f); fseek(f, 0, SEEK_SET);
        if ((b = calloc(size + 2, 1)) && fread(b, 1, size, f) != size) size = 0;
        fclose(f);
    }
    if (b && u && p) for (i = 0; i < size; ) {           /* 11 and a count: that many, from so far back; or one that is like those */
        unsigned c = b[i++], back;
        if ((c & 0xC0) != 0xC0) { if (n >= ROOM) break; u[n++] = c; continue; }
        if (!(c &= 63)) break;
        back = b[i++];
        if (n + c > ROOM || (c > 1 && back > n)) break;
        if (c == 1) u[n++] = back; else for (; c; c--, n++) u[n] = u[n - back];
    }
    if (n > 228 && *(unsigned *)u == 56) {
        memcpy(at, u + 4, sizeof at);
        if (at[2] <= n && at[2] - at[1] == (2 << 20) + 64) {              /* the first is the select screen's sheet: its small faces are made from now on, and not as it is seen */
            void *one = malloc(at[2] - at[1]);
            if (one) memcpy(one, u + at[1], at[2] - at[1]), __atomic_store_n(&select_sheet, one, __ATOMIC_RELEASE);
        }
        if (at[55] < n && n - at[55] >= 47 * 512) for (i = 0; i < 47; i++) {
            const unsigned char *from = u + at[8 + i] + 32;
            const unsigned short *colour = (const unsigned short *)(u + at[55]) + i * 256;
            if (at[8 + i] + 32 + ACROSS * ACROSS > n) break;
            for (k = 0; k < ACROSS * ACROSS; k++) {
                unsigned c = colour[(from[k] & 0xE7) | (from[k] & 8) << 1 | (from[k] & 16) >> 1];
                p[k] = c & 0x8000 ? 0xFF000000 | (c & 31) << 19 | (c & 31) >> 2 << 16 | (c >> 5 & 31) << 11 | (c >> 7 & 7) << 8 | (c >> 10 & 31) << 3 | (c >> 12 & 7) : 0;
            }
            if (is_face(p)) know(p, 0);
        }
    }
    free(b); free(u); free(p); free(name);
    return 0;
}
void portraits_from(const char *file)
{
    pthread_attr_t how;
    pthread_t t;
    char *name = strdup(file);

    pthread_attr_init(&how); pthread_attr_setdetachstate(&how, PTHREAD_CREATE_DETACHED);
    if (!name || pthread_create(&t, &how, read_all, name)) free(name);
    pthread_attr_destroy(&how);
}
