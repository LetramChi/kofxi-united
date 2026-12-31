/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* shots.c - see shots.h */
#include <string.h>
#include "options.h"
#include "shots.h"
#include "window.h"
#include "pads.h"

const int shot_slots[SLOTS] = { DO_A, DO_B, DO_C, DO_D, DO_E, DO_L1, DO_R2, DO_L2 };
const unsigned char shot_comes[SLOTS] = { DOES_A, DOES_B, DOES_C, DOES_D, DOES_E, DOES_TAUNT, DOES_AB, DOES_REPEATS };
static const unsigned char types[2][5] = { { DOES_A, DOES_B, DOES_C, DOES_D, DOES_E }, { DOES_A, DOES_C, DOES_B, DOES_D, DOES_E } };

int shot_type(int p)
{
    int type, k;
    for (type = 0; type < 2; type++) {
        for (k = 0; k < 5 && options.does[p][k] == types[type][k]; k++) {}
        if (k == 5) return type;
    }
    return 2;
}

static int one_shot(int does) { return does >= DOES_A && does <= DOES_E && does != DOES_TAUNT; }
void shot_set_type(int p, int type)
{
    int *does = options.does[p], k, i = 0;
    for (k = 5; k < SLOTS; k++) if (one_shot(does[k])) {        /* it was put there in place of what one of the five does now: that goes back */
        for (; i < 5 && one_shot(does[i]); i++) {}
        if (i < 5) does[k] = does[i++];
    }
    for (k = 0; k < 5; k++) does[k] = types[type & 1][k];
}

int shot_slot(int p, int shot)
{
    int k;
    for (k = 0; k < SLOTS; k++) if (options.does[p][k] == types[0][shot]) return k;
    return -1;
}

/* one of the eight for a shot that none does: the one that is given, if there is one, or one that does nothing here */
static int room_for(int p, int shot, int k)
{
    if (k < 0) for (k = SLOTS - 1; k > 0 && options.does[p][k] != DOES_NOTHING && options.does[p][k] != DOES_REPEATS; k--) {}
    options.does[p][k] = types[0][shot];
    return k;
}

static void change(int *a, int *b) { int was = *a; *a = *b, *b = was; }

int shot_extra(int p, int n)
{
    int k, i;
    for (k = 0; k < SLOTS; k++) {
        for (i = 0; i < 5 && shot_slot(p, i) != k; i++) {}
        if (i == 5 && !n--) return k;
    }
    return SLOTS - 1;           /* there are always three */
}

static int slot_with(int p, int button)
{
    int k;
    for (k = SLOTS - 1; k >= 0 && (!button || options.pad[p][shot_slots[k]] != button); k--) {}
    return k;
}

void slot_pad(int p, int k, int button)
{
    int *pad = options.pad[p], to = slot_with(p, button), i;

    if (k == to) return;
    if (to >= 0) {              /* the two change what they do; and so that the keys go on as they were, they change places */
        change(&options.does[p][k], &options.does[p][to]);
        change(&options.key[p][shot_slots[k]], &options.key[p][shot_slots[to]]);
        return;
    }
    for (i = DO_A; i < DO_COUNT; i++) if (button && pad[i] == button) pad[i] = pad[shot_slots[k]];
    pad[shot_slots[k]] = button;
}

void slot_key(int p, int k, int key)
{
    int was = options.key[p][shot_slots[k]], i, q;

    if (key) for (q = 0; q < 2; q++) for (i = 0; i < DO_COUNT; i++) if (options.key[q][i] == key) options.key[q][i] = was;
    options.key[p][shot_slots[k]] = key;
}

void shot_pad(int p, int shot, int button)
{
    int k = shot_slot(p, shot);
    slot_pad(p, k < 0 ? room_for(p, shot, slot_with(p, button)) : k, button);
}

void shot_key(int p, int shot, int key)
{
    int k = shot_slot(p, shot);
    slot_key(p, k < 0 ? room_for(p, shot, -1) : k, key);
}

static int as_it_comes(const int *value)
{
    int i;
    for (i = 0; i < options_count; i++) if (option_table[i].value == value) return option_table[i].def == *value;
    return 1;
}
int shots_plain(int p)
{
    int k;
    if (shot_type(p) == 2) return 0;
    for (k = 0; k < 5; k++) if (!as_it_comes(&options.pad[p][shot_slots[k]]) || !as_it_comes(&options.key[p][shot_slots[k]])) return 0;
    return 1;
}

/* they are the ones it came with: nobody had chosen them, and TYPE A or B, that somebody did choose, goes before */
static int as_they_came(const int *own, const int *now)
{
    int i, k;
    for (i = 0; i < 5; i++) if (own[i] >= 0) for (k = 0; k < options_count; k++) if (option_table[k].value == &now[DO_A + i] && option_table[k].def != own[i]) return 0;
    return 1;
}
void shots_adopt(int p, const SHOTS_OWN *own)
{
    int i;
    if (!as_they_came(own->pad, options.pad[p])) for (i = 0; i < 5; i++) if (own->pad[i] > 0) shot_pad(p, i, own->pad[i]);
    if (!as_they_came(own->key, options.key[p])) for (i = 0; i < 5; i++) if (own->key[i] >= 0) shot_key(p, i, own->key[i]);
}

const char *shot_name(int does)
{
    static const char *const names[DOES_COUNT] = { "-", "A", "B", "C", "D", "TAUNT", "E", "A+B", "A+C", "B+D", "C+D+E", "C+E", "-" };
    return names[does >= 0 && does < DOES_COUNT ? does : 0];
}

int shot_device(void)
{
    int n = options.device[0] - 1, i;
    if (n < 0 || pads_name(n)) return n;
    for (i = 0; i < PADS; i++) if (pads_name(i)) return i;
    return -1;
}

/* what a player presses, as the fight gets it: each version has its own bits. The five shots, and START, SELECT and the lever */
unsigned shots_got(int p)
{
    static const struct { unsigned long is; unsigned to; } all[] = {
#ifdef OF_ARCADE
        { 0x10, 1 }, { 0x80, 2 }, { 0x20, 4 }, { 0x100, 8 }, { 0x40, 16 }, { 0x8000, GOT_START }, { 0x10000, GOT_SELECT }, { 1, GOT_UP }, { 2, GOT_DOWN }, { 4, GOT_LEFT }, { 8, GOT_RIGHT } };
#else
        { 8, GOT_START }, { 1, GOT_SELECT }, { 0x10, GOT_UP }, { 0x40, GOT_DOWN }, { 0x80, GOT_LEFT }, { 0x20, GOT_RIGHT } };
    static const unsigned char shots[DOES_COUNT] = { 0, 1, 2, 4, 8, 0, 16, 1 | 2, 1 | 4, 2 | 8, 4 | 8 | 16, 4 | 16, 0 };
#endif
    unsigned r = 0;
    int k;
    for (k = 0; k < (int)(sizeof all / sizeof *all); k++) if (window_pressed[p] & all[k].is) r |= all[k].to;
#ifndef OF_ARCADE
    for (k = 0; k < SLOTS; k++) if (window_slots[p] >> k & 1) r |= shots[options.does[p][k]];
#endif
    return r;
}

/* A page to try them: what was down as it opened (the button that chose it) is not seen until it is let go */
static unsigned since[2];
static int opens;
static unsigned all_got(int p) { return shots_got(p) | (unsigned)window_slots[p] << 16; }
void shots_start(void) { opens = 3, since[0] = since[1] = ~0u; }           /* some frames: what is held may still be of before */
void shots_frame(void)
{
    if (opens) { opens--; return; }
    since[0] &= all_got(0), since[1] &= all_got(1);
}
unsigned shots_new(int p) { return all_got(p) & ~since[p]; }
