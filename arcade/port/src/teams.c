/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* teams.c - see teams.h.
 *
 * In the character, leader and order selects, who has finished with its own team goes on with the other's: its
 * controls are given to that side, once everything is let go. The other side's own controls work too. */
#include "kofxi.h"
#include "system.h"
#include "options.h"
#include "training.h"
#include "teams.h"

typedef struct { char unk0[80]; unsigned char chosen; char unk81[423]; } SIDE;         /* chosen: 2, its leader */
extern SIDE g_teams[4];
extern unsigned short g_scene_number;       /* the scene */
extern unsigned char g_select_done;        /* select.c: who has its three characters, a bit each */

static int ordered[2];                  /* who has its order */
void teams_ordered(long side, int all) { if (side < 2) ordered[side] = all; }          /* select.c says it */

int teams_choosing(void)
{
    return options.dummy && !options.event && training_people() == 3 && (g_scene_number == 0x301 || g_scene_number == 0x302);
}

static int finished(int side)
{
    if (g_scene_number == 0x301) return g_select_done >> side & 1;
    if (!(g_teams[0].chosen & g_teams[1].chosen & 2)) return g_teams[side].chosen >> 1 & 1;
    return ordered[side];
}

void teams_input(void)
{
    static int moves = -1, waits;       /* whose team it is choosing; for the buttons to be let go */
    int me = options.swap, to;

    if (g_scene_number != 0x302) ordered[0] = ordered[1] = 0;
    if (!teams_choosing()) { moves = -1; return; }
    to = finished(me) && !finished(!me) ? !me : me;
    if (moves < 0) moves = to;
    if (to != moves) { moves = to; waits = 1; }
    if (!(port_pad[me] & 0x81FF)) waits = 0;
    if (waits) port_pad[me] &= ~0x81FFUL;
    else if (moves != me) {
        port_pad[!me] |= port_pad[me] & 0x81FF;
        port_pad[me] &= ~0x81FFUL;
    }
}
