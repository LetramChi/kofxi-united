/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* point.c - see point.h.
 *
 * Everything the game has is in the console's memory, at its own place: 29 MB that are copied whole. With them go the port's own
 * variables that answer the game: the video memory, the sound, the training. It is done always at the same point of the game's main
 * loop (port_frame), so there is no stack to keep; if it is not called from there, nothing is done. */
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "game.h"
#include "options.h"
#include "menu.h"
#include "dummy.h"
#include "training.h"
#include "place.h"
#include "window.h"
#include "point.h"

#define FROM ((char *)0x358400)
#define UPTO ((char *)SCRATCHPAD)
#define SCRATCH_SIZE 0x4000

static char *kept;
static unsigned long size, room, at;
static int there, failed;
static const void *place, *caller;      /* where in the stack it was */
int point_asked, point_held;

/* ---- memory ---- */
static struct { void *p, *copy; unsigned n; char same, live, kept; } block[128];
#define BLOCKS (int)(sizeof block / sizeof block[0])

void *port_alloc(unsigned n, int same)
{
    int i;

    for (i = 0; i < BLOCKS && block[i].p; i++) {}
    if (i == BLOCKS) port_fail("too many pieces of memory");
    if (!(block[i].p = calloc(1, n))) port_fail("there is no memory for %u bytes", n);
    block[i].copy = 0, block[i].n = n, block[i].same = same, block[i].live = 1, block[i].kept = 0;
    return block[i].p;
}
static void gone(int i) { free(block[i].p), free(block[i].copy), memset(&block[i], 0, sizeof block[i]); }
void port_free(void *p)
{
    int i;

    for (i = 0; p && i < BLOCKS; i++) if (block[i].p == p) {
        if (block[i].kept) block[i].live = 0; else gone(i);
        return;
    }
}

static void point_forget(void)
{
    int i;

    there = 0;
    for (i = 0; i < BLOCKS; i++) {
        if (!block[i].kept) continue;
        free(block[i].copy), block[i].copy = 0, block[i].kept = 0;
        if (!block[i].live) gone(i);
    }
}

/* ---- */
static void out(void *p, unsigned long n)
{
    if (at + n > room) {
        unsigned long more = at + n + (1 << 20);
        char *q = realloc(kept, more);
        if (!q) { failed = 1; return; }
        kept = q, room = more;
    }
    memcpy(kept + at, p, n), at += n;
}
static void in(void *p, unsigned long n) { memcpy(p, kept + at, n), at += n; }

static void of_the_port(PART *part)
{
    gs_state(part);
    gsenv_state(part);
    sound_state(part);
    cri_state(part);
    mc_state(part);
    training_state(part);
    dummy_state(part);
}

static void all(PART *part)
{
    if (part == out && !kept && (kept = malloc(36 << 20))) room = 36 << 20;     /* at once: a 32-bit program has no room to grow it by steps */
    part(FROM, UPTO - FROM);
    part((void *)SCRATCHPAD, SCRATCH_SIZE);
    of_the_port(part);
}

/* ---- RESTART GAME: what the port's variables were before the game's first instruction. Most of it is zeros, and has no copy */
static struct { char *copy; unsigned long n; } first[128];
static int firsts, first_at;
static void first_out(void *p, unsigned long n)
{
    unsigned long i;

    if (firsts == 128) port_fail("too many parts");
    for (i = 0; i < n && !((char *)p)[i]; i++) {}
    if (i < n && (first[firsts].copy = malloc(n))) memcpy(first[firsts].copy, p, n);
    first[firsts++].n = n;
}
static void first_in(void *p, unsigned long n)
{
    if (first[first_at].copy) memcpy(p, first[first_at].copy, n); else memset(p, 0, n);
    first_at++;
}
void point_first(void) { of_the_port(first_out); }
void point_restart(void)
{
    int i;

    point_forget();
    first_at = 0, of_the_port(first_in);
    for (i = 0; i < BLOCKS; i++) if (block[i].p) gone(i);
    gs_changed();
    sound_volumes();
    point_asked = point_held = placing = place_held = 0;
}

static int fighting(void) { return g_scene_number == 0x303 && !mc_open() && !placing; }

static int point_keep(const void *stack, const void *from)
{
    double t = window_clock();
    int i;

    if (!fighting()) return 0;
    point_forget();
    at = failed = 0;
    all(out);
    size = at;
    for (i = 0; i < BLOCKS && !failed; i++) {
        if (!block[i].p) continue;
        if (!block[i].same) { if ((block[i].copy = malloc(block[i].n))) memcpy(block[i].copy, block[i].p, block[i].n); else failed = 1; }
        block[i].kept = 1;
    }
    if (failed) return point_forget(), 0;
    there = 1, place = stack, caller = from;
    port_log("training point kept: %lu KB, %.1f ms\n", size >> 10, window_clock() - t);
    return 1;
}

static int point_back(const void *stack, const void *from)
{
    double t = window_clock();
    int played = dummy_playing(), i;

    if (!there || stack != place || from != caller || mc_open()) return 0;
    at = 0;
    all(in);
    for (i = 0; i < BLOCKS; i++) {
        if (!block[i].p) continue;
        if (!block[i].kept) { gone(i); continue; }
        block[i].live = 1;
        if (block[i].copy) memcpy(block[i].p, block[i].copy, block[i].n);
    }
    gs_changed();
    sound_volumes();                    /* the options are the ones there are now */
    dummy_back(played);
    port_log("back to the training point: %.1f ms\n", window_clock() - t);
    return 1;
}

/* F5 keeps it and F8 goes back (menu.c). With the gamepad, one button: held keeps it, a touch goes back */
void __attribute__((noinline)) point_frame(void)
{
    static int frames;
    const void *stack = __builtin_frame_address(0), *from = port_caller;
    int ask = point_asked;

    point_asked = POINT_NONE;
    if (!training_on()) frames = 0;
    else if (point_held) { if (++frames == 30) ask = POINT_KEEP; }
    else {
        if (frames && frames < 30) ask = POINT_BACK;
        frames = 0;
    }
    if (ask == POINT_KEEP) menu_notice("TRAINING POINT", point_keep(stack, from) ? "KEPT" : "ONLY IN A FIGHT");
    if (ask == POINT_BACK && !point_back(stack, from)) menu_notice("TRAINING POINT", there ? "NOT NOW" : "NONE YET. F5, OR HOLD THE BUTTON, KEEPS ONE");
}
