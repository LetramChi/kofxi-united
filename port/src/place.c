/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* place.c - see place.h. The same in the two versions (game.h).
 *
 * It writes what the game writes when a fight begins (rndpose.c). A fighter that is doing something first ends it: the
 * game goes on until both stand, as fast as it can and without showing it. */
#include "game.h"
#include "options.h"
#include "menu.h"
#include "training.h"
#include "dummy.h"
#include "meter.h"
#include "place.h"

#define SHORT(p, at) (*(short *)((p) + (at)))
#define WORD(p, at) (*(unsigned long *)((p) + (at)))
#define FLOOR   672
#define APART   160                     /* each one, from the middle */
#define EDGE    32                      /* as near an end as they get */
#define CLOSE   128                     /* in a corner, from one to the other */
#define TOO_LONG 400

int placing, place_held;
static int corner, played;

void place_ask(void)
{
    int people = training_people(), who = people == 3 ? options.swap : people == 2;

    if (EVENT_MODE) { menu_notice("START POSITIONS", "NOT IN THE EVENT MODE"); return; }
    if (g_8C27CB64 != 0x303 || !people) { menu_notice("START POSITIONS", "ONLY IN A FIGHT"); return; }
    if (placing) return;
    corner = board_pad[who] & 4 ? -1 : board_pad[who] & 8 ? 1 : 0;
    played = dummy_stop();
    game_changed();
    placing = 1;
}

/* nothing holds it, nor does it do anything (meter.c has the words) */
static int stands(const char *me)
{
    int action;

    if (!me) return 0;
    action = SHORT(me, 236);            /* some have a rest of their own, so 0 is not the only one; from 256, poses */
    return !WORD(me, 1164) && !(WORD(me, 1168) & 0x3003) && !(WORD(me, 1172) & 0x08000401) && SHORT(me, 2) == FLOOR &&
           (action < 39 || action > 53) && (action < 256 || action > 295);
}

static void put(char *me, int x, int right)
{
    SHORT(me, 0) = SHORT(me, 18) = x;
    SHORT(me, 2) = SHORT(me, 20) = FLOOR;
    if (right) me[140] |= 2; else me[140] &= ~2;        /* where it looks */
}

void place_frame(void)
{
    static int held;
    char *a, *b;
    int x[2], to, end = g_8C2179A0[1];

    if (place_held && !held) place_ask();
    held = place_held;
    if (!placing) return;
    if (g_8C27CB64 != 0x303 || ++placing > TOO_LONG) {
        placing = 0;
        menu_notice("START POSITIONS", "NOT NOW");
        return;
    }
    a = f_8C0A3866(0);
    b = f_8C0A3866(1);
    if (!stands(a) || !stands(b)) return;
    x[0] = corner < 0 ? EDGE : corner ? end - EDGE - CLOSE : g_8C2179A0[3] - APART;
    x[1] = corner < 0 ? EDGE + CLOSE : corner ? end - EDGE : g_8C2179A0[3] + APART;
    put(a, x[0], 1);
    put(b, x[1], 0);
    to = (x[0] + x[1]) / 2 - 320;
    g_8C27CAA8[0] = to < 0 ? 0 : to > end - 640 ? end - 640 : to;
    g_8C27CAA8[1] = g_8C2179A0[2] - 480;
    f_8C0DB580();
    meter_restart();
    placing = 0;
    dummy_back(played);
}
