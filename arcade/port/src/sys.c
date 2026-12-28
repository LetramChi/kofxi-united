/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* sys.c - Shinobi's routines (sy*) that the game calls: memory, copies, timer. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "system.h"
#include "point.h"

void sbInitSystemAw(void) {}
void sbExitSystemAw(void) {}
void syMngInit(void) {}
void syMngFinish(void) {}

/* ---- heap: a piece of memory of the port's own, first fit ----
 * What is freed stays as it was until it is given again, as on the board. The game counts on it:
 * leader.c queues the portraits' textures and frees them at once, and they are read at the end of
 * the frame. Windows takes a big block back when it is freed, so there the game crashed.
 * Blocks are cleared when given, so that what the game reads before writing it is the same in
 * every run. */
#define HEAP_SIZE (13 * 1024 * 1024)    /* what is left of the board's 16 MB after the program */
#define ARENA_SIZE (3 * HEAP_SIZE)      /* with room to spare, so that holes do not matter */

typedef struct CELL {
    struct CELL *next, *prev;
    unsigned long room;                 /* bytes after this header */
    unsigned long size;                 /* what was asked for; */
    unsigned long used;                 /* USED if it is taken */
    unsigned long pad[3];
} CELL;                                 /* 32 bytes */
#define USED 0x4B4F4658

#ifdef _WIN32
/* Windows can say which of its pages have been written (back.c), if it is asked for so */
#define API(type) __declspec(dllimport) type __stdcall
API(void *) VirtualAlloc(void *at, unsigned long n, unsigned long how, unsigned long can);
API(unsigned) GetWriteWatch(unsigned long flags, void *at, unsigned long n, void **pages, unsigned long *count, unsigned long *size);
static unsigned char *arena;
#else
static unsigned char arena[ARENA_SIZE] __attribute__((aligned(4096)));
#endif
static CELL *cells;
static unsigned long heap_used;
static unsigned long furthest;          /* of the arena: after it nothing has ever been written */
static int unknown = 1;

static int arena_make(void)
{
#ifdef _WIN32
    if (!arena && !(arena = VirtualAlloc(0, ARENA_SIZE, 0x203000, 4))) arena = VirtualAlloc(0, ARENA_SIZE, 0x3000, 4);      /* MEM_WRITE_WATCH */
    return arena != 0;
#else
    return 1;
#endif
}

unsigned char *sys_heap(unsigned long *n) { *n = furthest; return arena; }
void sys_unknown(void) { unknown = 1; }

int sys_watched;
long sys_written(const unsigned long **at)
{
#ifdef _WIN32
    static void *pages[ARENA_SIZE / 4096];
    static unsigned long places[ARENA_SIZE / 4096];
    unsigned long n = ARENA_SIZE / 4096, size, i;
    int was = unknown;

    if (!arena || GetWriteWatch(1, arena, ARENA_SIZE, pages, &n, &size) || size != 4096) return -1;     /* 1: and it counts again from here */
    unknown = 0;
    sys_watched = 1;
    for (i = 0; i < n; i++) places[i] = (unsigned char *)pages[i] - arena;
    *at = places;
    return was ? -1 : (long)n;
#else
    return -1;
#endif
}

void *syMalloc(unsigned long size)
{
    unsigned long room = (size + 32 + 31) & ~31UL;      /* 32 bytes more, for who writes past the end */
    CELL *c, *n;

    if (size > HEAP_SIZE || heap_used + size + 32 > HEAP_SIZE) return 0;
#ifdef HEAP_CHECK                       /* each block from the C library: for valgrind */
    if (posix_memalign((void **)&c, 32, sizeof *c + size)) return 0;
    memset(c, 0, sizeof *c + size);
#else
    if (!cells) {
        if (!arena_make()) return 0;
        cells = (CELL *)arena;
        cells->room = ARENA_SIZE - sizeof *cells;
    }
    for (c = cells; c && (c->used || c->room < room); c = c->next) {}
    if (!c) return 0;
    if (c->room >= room + sizeof *c + 64) {
        n = (CELL *)((unsigned char *)(c + 1) + room);
        n->next = c->next;
        n->prev = c;
        n->room = c->room - room - sizeof *n;
        n->used = 0;
        if (n->next) n->next->prev = n;
        c->next = n;
        c->room = room;
    }
    memset(c + 1, 0, c->room);
    { unsigned long to = (unsigned char *)(c + 2) + c->room - arena; if (to > furthest) furthest = to > ARENA_SIZE ? ARENA_SIZE : to; }
#endif
    c->size = size;
    c->used = USED;
    heap_used += size + 32;
    return c + 1;
}

void syFree(void *p)
{
    CELL *c = (CELL *)p - 1, *n;

    if (!p || c->used != USED) return;
    heap_used -= c->size + 32;
    c->used = 0;
#ifdef HEAP_CHECK
    free(c);
#else
    if ((n = c->next) && !n->used) {
        c->room += n->room + sizeof *n;
        if ((c->next = n->next)) c->next->prev = c;
    }
    if ((n = c->prev) && !n->used) {
        n->room += c->room + sizeof *c;
        if ((n->next = c->next)) n->next->prev = n;
    }
#endif
}

void sys_restart(void)
{
    if (cells) memset(arena, 0, sizeof *cells);
    cells = 0;
    heap_used = 0;
}

void *syCalloc(unsigned long n, unsigned long size) { return syMalloc(n * size); }

void *syRealloc(void *p, unsigned long size)
{
    void *q = syMalloc(size);

    if (q && p) {
        unsigned long old = ((CELL *)p)[-1].size;
        memcpy(q, p, old < size ? old : size);
        syFree(p);
    }
    return q;
}

void syMallocStat(unsigned long *total, unsigned long *largest)
{
    *total = *largest = HEAP_SIZE - heap_used;
}

/* ---- pools: a heap inside a block the game gives (syMallocMulti*) ----
 * First fit over a list of blocks that lives in the pool itself. */
typedef struct BLOCK {
    struct BLOCK *next;
    unsigned long size;                 /* without this header */
    unsigned long used;
    unsigned long pad[5];
} BLOCK;                                /* 32 bytes */

typedef struct {
    BLOCK *first;
} POOL;

void syMallocMultiCreate(void *pool, void *mem, unsigned long size)
{
    BLOCK *b = (BLOCK *)(((unsigned long)mem + 31) & ~31UL);

    b->next = 0;
    b->size = ((unsigned long)mem + size - (unsigned long)(b + 1)) & ~31UL;
    b->used = 0;
    ((POOL *)pool)->first = b;
}

void syMallocMultiDelete(void *pool) { ((POOL *)pool)->first = 0; }

void *syMallocMulti(void *pool, unsigned long size)
{
    BLOCK *b, *n;

    size = (size + 31) & ~31UL;
    for (b = ((POOL *)pool)->first; b; b = b->next) {
        if (!b->used && b->size >= size) {
            if (b->size >= size + sizeof(BLOCK) + 32) {
                n = (BLOCK *)((char *)(b + 1) + size);
                n->next = b->next;
                n->size = b->size - size - sizeof(BLOCK);
                n->used = 0;
                b->next = n;
                b->size = size;
            }
            b->used = 1;
            return b + 1;
        }
    }
    return 0;
}

void syFreeMulti(void *pool, void *p)
{
    BLOCK *b;

    if (p) {
        ((BLOCK *)p)[-1].used = 0;
    }
    for (b = ((POOL *)pool)->first; b; b = b->next) {
        while (!b->used && b->next && !b->next->used) {
            b->size += b->next->size + sizeof(BLOCK);
            b->next = b->next->next;
        }
    }
}

void *syReallocMulti(void *pool, void *p, unsigned long size)
{
    void *q = syMallocMulti(pool, size);

    if (q && p) {
        unsigned long old = ((BLOCK *)p)[-1].size;
        memcpy(q, p, old < size ? old : size);
        syFreeMulti(pool, p);
    }
    return q;
}

/* ---- copies: the number in the name is the unit in bytes, and n counts units ---- */
void syMemCopy(void *d, const void *s, unsigned long n) { memmove(d, s, n); }
void syMemCopy2(void *d, const void *s, unsigned long n) { memmove(d, s, n * 2); }
void syMemCopy32(void *d, const void *s, unsigned long n) { memmove(d, s, n * 32); }
void syMemSet(void *d, long v, unsigned long n) { memset(d, v, n); }

void syMemSet2(void *d, long v, unsigned long n)
{
    unsigned short *p = d;
    while (n--) *p++ = v;
}

void syMemSet4(void *d, long v, unsigned long n)
{
    unsigned long *p = d;
    while (n--) *p++ = v;
}

void syMemSet32(void *d, long v, unsigned long n) { syMemSet4(d, v, n * 8); }

/* ---- timer: here a count is a microsecond ----
 * The clock goes by frames, not by the PC's. The game asks how much of the frame is left to know how
 * much to load, and in places it takes for granted that it had time for all of it (demoplay.c, demo_texture_tiles). A
 * frame that takes too long on a PC, as when changing to full screen, must not count. */
int port_clock_step = 10;               /* microseconds a look at the clock takes */
int port_same_seed;                     /* the same random numbers in every run */
unsigned long port_frames;
static unsigned long ahead;             /* the game's clock goes back with it to the training point */

unsigned long syTmrGetCount(void)
{
    /* it moves with each look because the game has loops that wait for time to pass */
    static unsigned long frame, looks;

    if (port_clock_step > 10) return (port_frames + ahead) * 16683 + (looks += port_clock_step);
    if (frame != port_frames) {
        frame = port_frames;
        looks = 0;
    }
    if (looks < 1600) looks++;
    return (port_frames + ahead) * 16683 + looks * 10;
}

unsigned long syTmrDiffCount(unsigned long a, unsigned long b) { return b - a; }
unsigned long syTmrCountToMicro(unsigned long n) { return n; }
unsigned long syTmrMicroToCount(unsigned long us) { return us; }

/* ---- Hitachi's rand(): 0 to 32767, the game counts on both the range and the sequence ---- */
static unsigned long seed = 1;

int rand(void)
{
    seed = seed * 1103515245 + 12345;
    return seed >> 16 & 0x7FFF;
}

unsigned long sys_seed(void) { return seed; }
unsigned long sys_clock(void) { return port_frames + ahead; }
void sys_random(unsigned long s, unsigned long clock) { seed = s; ahead = clock - port_frames; }

void srand(unsigned int n) { seed = port_same_seed ? n : n ^ (unsigned long)time(0) * 2654435761UL; }

/* ---- the training point ---- */
void sys_rest(PART *part)
{
    unsigned long now = port_frames + ahead;

    part(&cells, sizeof cells);
    part(&heap_used, sizeof heap_used);
    part(&seed, sizeof seed);
    part(&now, sizeof now);
    ahead = now - port_frames;
}

void sys_state(PART *part, int keep)
{
    static unsigned long used;          /* of the arena, up to the last block given */
    CELL *c;

    if (keep) for (used = 0, c = cells; c; c = c->next) used = (unsigned char *)(c + 1) - arena + (c->used ? c->room : 0);
    part(arena, used);
    sys_rest(part);
}

/* ---- what is not replaced yet ---- */
long port_missing(const char *name, int *seen)
{
    if (!*seen) {
        *seen = 1;
        fprintf(stderr, "missing: %s (frame %lu)\n", name, port_frames);
    }
    return 0;
}
