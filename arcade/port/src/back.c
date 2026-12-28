/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* back.c - see back.h.
 *
 * A fight's frame changes some 40 pages of 4 KB of the 12 MB there are. So there is one copy of everything, as it was at the last
 * frame kept, and for each frame what the pages it changed had before. To go back they are put again, from the last to the first.
 * Which ones were written Windows says, for the memory the game asks for; its variables are 2 MB, and are compared whole.
 * A texture is written in two places of ninja.c only: what it had is taken there. The sounds are few variables and what they play,
 * that does not change: it is not copied, only counted who has it (sound.c). */
#include <emmintrin.h>
#include <stdlib.h>
#include <string.h>
#include "system.h"
#include "gfx.h"
#include "point.h"
#include "report.h"
#include "back.h"
#include "board.h"

#define PAGE 4096UL
#define MOST 32

typedef struct { unsigned char *p; unsigned long n, room; } BYTES;
typedef struct { unsigned long at, n; } PLACE;                  /* and what was there */
typedef struct { TEX *t; unsigned long at, n; } WRITTEN;        /* what was there, and this after it: they are read from the end */

typedef struct {
    BYTES vars, heap, tex;              /* to go to the one before */
    void *textures, *sounds;            /* which there were, at this one */
    long number;
} FRAME;

int back_on, back_quiet;
long back_number;
#define LONGEST 12
BACK_COST back_kept, back_gone;
static FRAME frames[MOST + 1];
static int room, count, last;           /* frames there can be, those there are, and the last one */
static BYTES vars, heap;                /* as they were at the last frame */
static BYTES writing;                   /* the textures, since then */
static int failed;
static int beyond;                      /* frames since the last one kept that could not be: the fight has ended */

static int grow(BYTES *b, unsigned long n)
{
    unsigned long more = (n + n / 2 + 65535) & ~65535UL;
    unsigned char *p;

    if (n <= b->room) return 1;
    if (!(p = realloc(b->p, more))) { failed = 1; return 0; }
    memset(p + b->room, 0, more - b->room);
    b->p = p;
    b->room = more;
    return 1;
}

static void add(BYTES *b, const void *p, unsigned long n)
{
    if (!grow(b, b->n + n)) return;
    memcpy(b->p + b->n, p, n);
    b->n += n;
}

static int same(const unsigned char *a, const unsigned char *b, unsigned long n)
{
    for (; n >= 64; n -= 64, a += 64, b += 64) {
#define LOOK(i) _mm_cmpeq_epi32(_mm_loadu_si128((const __m128i *)(a + i)), _mm_loadu_si128((const __m128i *)(b + i)))
        if (_mm_movemask_epi8(_mm_and_si128(_mm_and_si128(LOOK(0), LOOK(16)), _mm_and_si128(LOOK(32), LOOK(48)))) != 0xFFFF) return 0;
    }
    return !n || !memcmp(a, b, n);
}

/* what has changed in a page goes to `old`, and the copy is as the game's */
static void page(const unsigned char *now, BYTES *copy, unsigned long at, unsigned long n, BYTES *old)
{
    PLACE h = { at, n };

    if (same(now, copy->p + at, n)) return;
    if (old) add(old, copy->p + at, n), add(old, &h, sizeof h);
    if (failed) return;
    memcpy(copy->p + at, now, n);
    back_kept.pages++;
}

static unsigned long offset;            /* of the variables, that go one piece after another */
static BYTES *into;

/* the board's battery memory too, with its hours and its coins: a training point leaves it, but here nothing can have been played twice */
void event_state(PART *part);
void back_parts(PART *part)
{
    point_parts(part);
    part(board_sram, 0x20000);
    event_state(part);
}

static void take(void *p, unsigned long n)
{
    unsigned long i;

    if (!grow(&vars, offset + n)) return;
    for (i = 0; i < n; i += PAGE) page((unsigned char *)p + i, &vars, offset + i, n - i < PAGE ? n - i : PAGE, into);
    offset += n;
}

static void put(void *p, unsigned long n)
{
    unsigned long i, m;

    for (i = 0; i < n; i += PAGE) {
        m = n - i < PAGE ? n - i : PAGE;
        if (!same((unsigned char *)p + i, vars.p + offset + i, m)) memcpy((unsigned char *)p + i, vars.p + offset + i, m);
    }
    offset += n;
}

static void undo(BYTES *copy, BYTES *old)
{
    PLACE h;

    while (old->n) {
        memcpy(&h, old->p + (old->n -= sizeof h), sizeof h);
        memcpy(copy->p + h.at, old->p + (old->n -= h.n), h.n);
    }
}

void back_texture(TEX *t, unsigned long at, unsigned long n)
{
    WRITTEN h = { t, at, n };

    if (!t->kept || !count) return;     /* it was not there at the last frame */
    add(&writing, t->raw + at, n);
    add(&writing, &h, sizeof h);
}

static void undo_textures(BYTES *old)
{
    WRITTEN h;

    while (old->n) {
        memcpy(&h, old->p + (old->n -= sizeof h), sizeof h);
        memcpy(h.t->raw + h.at, old->p + (old->n -= h.n), h.n);
        h.t->dirty = 1;
    }
}

/* ---- the frames ---- */
#define AT(k) (&frames[(last - (k) + MOST + 1) % (MOST + 1)])           /* k before the last */

static void let_go(FRAME *f)
{
    f->vars.n = f->heap.n = f->tex.n = 0;
    if (f->textures) ninja_let_go(f->textures, 0);
    if (f->sounds) sound_let_go(f->sounds);
    f->textures = f->sounds = 0;
}

static void forget(void)
{
    beyond = 0;
    while (count) let_go(AT(--count));
    writing.n = 0;
}

int back_start(int n)
{
    back_stop();
    room = n > MOST ? MOST : n;
    vars.n = heap.n = 0;
    memset(&back_kept, 0, sizeof back_kept);
    memset(&back_gone, 0, sizeof back_gone);
    return back_on = 1;
}

static void none(BYTES *b) { free(b->p); memset(b, 0, sizeof *b); }

void back_stop(void)
{
    int i;

    forget();
    for (i = 0; i <= MOST; i++) none(&frames[i].vars), none(&frames[i].heap), none(&frames[i].tex);
    none(&vars), none(&heap), none(&writing);
    back_on = back_quiet = 0;
}

int back_beyond(void) { return beyond; }
int back_held(void) { return count ? count - 1 : 0; }

int back_keep(void)
{
    double from = report_clock();
    unsigned long pages = back_kept.pages, n, i;
    unsigned char *p = sys_heap(&n);
    FRAME *f;

    if (!back_on) return 0;
    if (!point_can()) {
        if (count && ++beyond > LONGEST) forget();  /* from the first ones it can still go back: what ended the fight may have been a wrong guess */
        return 0;
    }
    beyond = 0;
    failed = 0;
    last = (last + 1) % (MOST + 1);
    f = AT(0);
    if (count == room + 1) let_go(AT(count--));
    if (count) AT(count)->vars.n = AT(count)->heap.n = AT(count)->tex.n = 0;
    count++;
    f->number = back_number;
    f->vars.n = f->heap.n = 0;
    into = count > 1 ? &f->vars : 0;    /* the first has nowhere to go */
    offset = 0;
    back_parts(take);
    if (grow(&heap, n)) {
        const unsigned long *written;
        long some = sys_written(&written);

        BYTES *old = count > 1 ? &f->heap : 0;

        if (some < 0) for (i = 0; i < n; i += PAGE) page(p + i, &heap, i, n - i < PAGE ? n - i : PAGE, old);
        else for (; some > 0; some--, written++) if (*written < n) page(p + *written, &heap, *written, n - *written < PAGE ? n - *written : PAGE, old);
    }
    { BYTES b = f->tex; f->tex = writing; writing = b; writing.n = 0; }
    back_kept.textures += f->tex.n;
    if ((f->sounds = sound_keep(1))) f->textures = ninja_keep(0, 0);
    if (failed || !f->textures) { forget(); sys_unknown(); return 0; }
    pages = back_kept.pages - pages;
    if (pages > back_kept.most) back_kept.most = pages;
    back_kept.bytes += f->vars.n + f->heap.n;
    back_kept.frames++;
    from = report_clock() - from;
    back_kept.ms += from;
    if (from > back_kept.worst) back_kept.worst = from;
    return 1;
}

int back_to_number(long number)
{
    int k;

    for (k = 0; k < count && AT(k)->number != number; k++) {}
    return k < count && back_to(k);
}

int back_to(int k)
{
    double from = report_clock();
    unsigned long n, i;
    unsigned char *p = sys_heap(&n);
    const unsigned long *written;
    long some;
    int j;

    if (!back_on || k < 0 || k >= count) return 0;
    if (beyond) files_restart();        /* no point has a file open: these are of after it */
    beyond = 0;
    /* what the game has written after the last frame kept */
    some = sys_written(&written);
    if (some < 0) { for (i = 0; i < n; i += PAGE) if (!same(p + i, heap.p + i, n - i < PAGE ? n - i : PAGE)) memcpy(p + i, heap.p + i, n - i < PAGE ? n - i : PAGE); }
    else for (; some > 0; some--, written++) if (*written < n) memcpy(p + *written, heap.p + *written, n - *written < PAGE ? n - *written : PAGE);
    undo_textures(&writing);
    for (j = 0; j < k; j++) {
        FRAME *f = AT(j);
        unsigned long at = f->heap.n;
        PLACE h;

        while (at) {                    /* in the game's too: the pages are few */
            memcpy(&h, f->heap.p + (at -= sizeof h), sizeof h);
            memcpy(p + h.at, f->heap.p + (at -= h.n), h.n);
        }
        undo(&heap, &f->heap);
        undo(&vars, &f->vars);
        undo_textures(&f->tex);
        back_gone.pages++;
    }
    ninja_back(AT(k)->textures);        /* before the game's variables: it tells which there are now */
    offset = 0;
    back_parts(put);
    sound_back(AT(k)->sounds);
    for (j = 0; j < k; j++) let_go(AT(j));
    last = (last - k + MOST + 1) % (MOST + 1);
    count -= k;
    sys_written(&written);              /* what was written here is as in the copy */
    back_gone.frames++;
    from = report_clock() - from;
    back_gone.ms += from;
    if (from > back_gone.worst) back_gone.worst = from;
    return 1;
}
