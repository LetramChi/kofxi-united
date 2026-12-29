/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* keys.c - see keys.h */
#include "game.h"
#include "options.h"
#include "training.h"
#include "keys.h"

int key_means(int key, int circle)
{
    static const struct { int is, means; } same[] = { { DO_UP, 0x26 }, { DO_DOWN, 0x28 }, { DO_LEFT, 0x25 }, { DO_RIGHT, 0x27 }, { DO_START, 0x0D } };    /* as Windows numbers them */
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
