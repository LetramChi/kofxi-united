/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* only.c - of the training (port/src/training.c), what only this version has or does in its own way. */
#include "game.h"
#include "training.h"
#include "gfx.h"

/* ---- the second player comes in, with a credit from the SERVICE switch ---- */
static int joining, who_joins;          /* frames left */

int training_join(void)
{
    int one, two;

    if (replay_playing()) return 0;
    one = training_people() & 1, two = training_people() >> 1;
    if (g_scene_number == 0x303 && one && two) return 0;
    who_joins = two && !one ? 0 : 1;
    joining = 40;
    return 1;
}

void game_input(void)
{
    teams_input();
    if (!joining) return;
    joining--;
    if (joining > 32) port_switch |= SWITCH_SERVICE;
    if (joining < 8) port_pad[who_joins] |= 0x8000;
}

long clip_is_playing(long clip, long slot);  /* exdir.c: that clip is on; 7 SUPERCANCEL, 8 DREAMCANCEL */

void game_signs(FIGHT_SIGNS *to)
{
    SIGNS seen[2];
    int i;

    if (!to) return;
    gfx_signs(seen);
    for (i = 0; i < 2; i++) to->combo[i] = seen[i].combo, to->counter[i] = seen[i].counter;
    to->across = clip_is_playing(7, 2) || clip_is_playing(8, 2);
}

/* stage.c asks which one: 0 to 8 */
int training_stage(int drawn)
{
    int stage = replay_stage(options.stage);
    return stage ? stage - 1 : drawn;
}
