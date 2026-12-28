/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* point.c - see point.h.
 *
 * The game's variables are together (mark.c), and so is the memory it asks for (sys.c): both are copied whole, some
 * 10 MB. With them go the port's own variables that answer the game. The textures stay where they are, because the
 * game keeps their addresses: only what is in them is copied, and those the game lets go meanwhile are not freed.
 *
 * It is done between two frames, always at the same place of the game's main loop, so there is no stack to keep. */
#include <stdlib.h>
#include <string.h>
#include "kofxi.h"
#include "system.h"
#include "options.h"
#include "menu.h"
#include "report.h"
#include "dummy.h"
#include "training.h"
#include "replay.h"

extern unsigned char mark_data0[], mark_data1[], mark_bss0[], mark_bss1[];
extern unsigned short g_scene_number;       /* the scene; 0x303: the fight */
extern long g_8C189110;                 /* main.c: 0 while the game's loop runs, and not the board's menu */
void board_apply(void);
int board_testing(void);

#define PAGE 4096UL
#define PIECES 80

struct MOMENT {
    const MOMENT *base;
    PIECE piece[PIECES];
    int pieces;
    unsigned long bytes;
    void *textures, *sounds;
};

/* ---- a piece of memory: a page that is as in the base is the base's ---- */
int piece_keep(PIECE *k, const void *p, unsigned long n, const PIECE *base)
{
    const unsigned char *q = p;
    unsigned long i, pages = (n + PAGE - 1) / PAGE;

    memset(k, 0, sizeof *k);
    k->n = n;
    if (!(k->page = calloc(pages + 1, sizeof *k->page))) return 0;
    if (!base || base->n != n) {
        if (!(k->whole = malloc(n + 1))) return 0;
        memcpy(k->whole, p, n);
        for (i = 0; i < pages; i++) k->page[i] = k->whole + i * PAGE;
        k->bytes = n;
        return 1;
    }
    for (i = 0; i < pages; i++) {
        unsigned long m = n - i * PAGE < PAGE ? n - i * PAGE : PAGE;
        if (!memcmp(q + i * PAGE, base->page[i], m)) { k->page[i] = base->page[i]; continue; }
        if (!(k->page[i] = malloc(m))) return 0;
        memcpy(k->page[i], q + i * PAGE, m);
        k->bytes += m;
    }
    return 1;
}

void piece_back(const PIECE *k, void *p)
{
    unsigned long i;

    if (k->whole) { memcpy(p, k->whole, k->n); return; }
    for (i = 0; i * PAGE < k->n; i++) memcpy((unsigned char *)p + i * PAGE, k->page[i], k->n - i * PAGE < PAGE ? k->n - i * PAGE : PAGE);
}

int piece_same(const PIECE *k, const void *p)
{
    unsigned long i;

    if (k->whole) return !memcmp(p, k->whole, k->n);
    for (i = 0; i * PAGE < k->n; i++)
        if (memcmp((const unsigned char *)p + i * PAGE, k->page[i], k->n - i * PAGE < PAGE ? k->n - i * PAGE : PAGE)) return 0;
    return 1;
}

void piece_free(PIECE *k, const PIECE *base)
{
    unsigned long i;

    if (!k->whole && k->page) for (i = 0; i * PAGE < k->n; i++) if (k->page[i] != base->page[i]) free(k->page[i]);
    free(k->whole);
    free(k->page);
    memset(k, 0, sizeof *k);
}

/* ---- the variables ---- */
static MOMENT *with;                     /* the one that is being kept or brought back */
static int next, failed;

static void out(void *p, unsigned long n)
{
    const PIECE *base = with->base && next < with->base->pieces ? &with->base->piece[next] : 0;

    if (failed) return;
    if (next == PIECES || !piece_keep(&with->piece[next], p, n, base)) failed = 1;
    with->bytes += with->piece[next].bytes;
    with->pieces = ++next;
}

static void in(void *p, unsigned long n)
{
    if (with->piece[next].n == n) piece_back(&with->piece[next], p);
    next++;
}

static void rest(PART *part)
{
    ninja_state(part);
    text_state(part);
    training_state(part);
    dummy_state(part);
    board_state(part);
}

static void variables(PART *part)
{
    part(mark_data0, mark_data1 - mark_data0);
    part(mark_bss0, mark_bss1 - mark_bss0);
}

static void all(PART *part, int keep)
{
    variables(part);
    sys_state(part, keep);
    rest(part);
}

void point_parts(PART *part)
{
    variables(part);
    sys_rest(part);
    rest(part);
}

char *side_fighter(long side);            /* who fights for a side; 0 while the fight is being loaded, when there is work half done elsewhere */

static int not_now(void)
{
    return g_scene_number != 0x303 || !side_fighter(0) || !side_fighter(1) || g_8C189110 || board_testing() || files_open();
}

int point_can(void) { return !not_now() && !sound_loading(); }

unsigned long point_bytes(const MOMENT *p) { return p->bytes; }

void point_free(MOMENT *p)
{
    int i;

    if (!p) return;
    for (i = 0; i < p->pieces; i++) piece_free(&p->piece[i], p->base && i < p->base->pieces ? &p->base->piece[i] : 0);
    if (p->textures) ninja_let_go(p->textures, p->base ? p->base->textures : 0);
    if (p->sounds) sound_let_go(p->sounds);
    free(p);
}

MOMENT *point_new(const MOMENT *base)
{
    MOMENT *p;
    unsigned long bytes = 0;

    if (not_now() || !(p = calloc(1, sizeof *p))) return 0;
    p->base = base;
    with = p;
    next = failed = 0;
    all(out, 1);
    if (!failed && (p->sounds = sound_keep(0))) p->textures = ninja_keep(base ? base->textures : 0, &bytes);
    p->bytes += bytes;
    if (p->textures) return p;
    point_free(p);
    return 0;
}

int point_go(const MOMENT *p)
{
    if (g_8C189110 || board_testing() || files_open()) return 0;
    with = (MOMENT *)p;
    next = 0;
    ninja_back(p->textures);            /* before the game's memory: it tells which textures there are now */
    all(in, 0);
    sound_back(p->sounds);
    return 1;
}

/* ---- the training point ---- */
static MOMENT *mine;
int point_held;

void point_forget(void)
{
    point_free(mine);
    mine = 0;
}

int point_keep(void)
{
    double from = report_clock();

    if (replay_playing() || not_now()) return 0;
    point_forget();
    if (!(mine = point_new(0))) return 0;
    report_note("training point kept: %lu KB, %.1f ms", mine->bytes >> 10, report_clock() - from);
    return 1;
}

int point_back(void)
{
    double from = report_clock();
    int played = dummy_playing();

    if (!mine || !point_go(mine)) return 0;
    replay_drop();
    dummy_back(played);
    board_apply();                      /* the options are the ones there are now */
    report_note("back to the training point: %.1f ms", report_clock() - from);
    return 1;
}

/* F5 keeps it and F8 goes back (menu.c). With the gamepad, one button: held keeps it, a touch goes back */
void point_frame(void)
{
    static int frames;

    if (!training_on() || options.event) { frames = 0; return; }       /* in a match nobody goes back by a touch */
    if (point_held) {
        if (++frames == 30) menu_notice("TRAINING POINT", point_keep() ? "KEPT" : "ONLY IN A FIGHT");
    } else {
        if (frames && frames < 30 && !point_back()) menu_notice("TRAINING POINT", "NONE YET. HOLD THE BUTTON TO KEEP ONE");
        frames = 0;
    }
}
