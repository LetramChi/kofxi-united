/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* keys.c - see keys.h */
#include "game.h"
#include "options.h"
#include "training.h"
#include "window.h"
#include "keys.h"

int key_means(int key, int circle)
{
    static const struct { int is, means; } same[] = { { DO_UP, 0x26 }, { DO_DOWN, 0x28 }, { DO_LEFT, 0x25 }, { DO_RIGHT, 0x27 } };    /* as Windows numbers them */
    int p, i;

    if (!key || key == 0x0D || key == 0x1B || (key >= 0x25 && key <= 0x28)) return key;
    for (p = 0; p < 2; p++) {
        if (key == options.key[p][circle ? DO_D : DO_B]) return 0x0D;
        if (key == options.key[p][circle ? DO_B : DO_D]) return 0x1B;
        for (i = 0; i < (int)(sizeof same / sizeof *same); i++) if (key == options.key[p][same[i].is]) return same[i].means;
    }
    return key;
}

int enter_picks(int player)
{
    int n = g_scene_number;

    return ((n >= 0x300 && n <= 0x302) || n == 0x307 || n == 0x308) && training_people() >> player & 1;
}

/* the port's pages in the game's main menu (netplay.c) go with the game's own buttons: PAD_A is here what the game takes as yes, circle or CONFIRM BUTTON's cross, wherever it is on
 * each gamepad, and PAD_B the other one */
unsigned long pads_mean(unsigned long fresh)
{
    unsigned long to = 0, p;
    int i, k;

    for (i = 0; i < 4; i++) if ((p = fresh & window_pad(i))) {
        const int *b;
        k = options.device[1] == i + 1 && options.device[0] != i + 1;
        b = options.pad[k];
        to |= p & (PAD_UP | PAD_DOWN | PAD_LEFT | PAD_RIGHT);
        if (p & b[options.confirm ? DO_B : DO_D]) to |= PAD_A;
        if (p & b[options.confirm ? DO_D : DO_B]) to |= PAD_B;
        if (p & b[DO_START]) to |= PAD_START;
        if (p & b[DO_SELECT]) to |= PAD_BACK;
    }
    return to | (fresh & (PAD_UP | PAD_DOWN | PAD_LEFT | PAD_RIGHT));           /* a direction that repeats */
}
