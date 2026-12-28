/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* only.c - of the training (port/src/training.c), what only this version has or does in its own way. */
#include "game.h"
#include "options.h"
#include "training.h"

void game_input(void) {}

int clip_is_playing(int clip, int slot);  /* that clip is on; of the fight's: 3 and 4 COUNTER!, one for each side, 7 SUPERCANCEL, 8 DREAMCANCEL */

static int sign[2];                     /* the game's HIT COMBO is there, on each side */
void training_sign(int side, int on) { if (side >= 0 && side < 2) sign[side] = on; }

void game_signs(FIGHT_SIGNS *to)
{
    int i;

    if (!to) { sign[0] = sign[1] = 0; return; }
    for (i = 0; i < 2; i++) to->combo[i] = sign[i], to->counter[i] = clip_is_playing(3 + i, 2);
    to->across = clip_is_playing(7, 2) || clip_is_playing(8, 2);
}

/* stage.c asks which one: 0 to 16 */
int training_stage(int drawn) { return options.stage ? options.stage - 1 : drawn; }
