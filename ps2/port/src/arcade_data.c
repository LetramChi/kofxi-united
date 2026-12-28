/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* arcade_data.c - what the console's files of the characters say otherwise than the arcade's, put as the arcade has it.
 * Only with the arcade's rules (GAME VERSION: ARCADE); ARRANGE is another game and stays as it is.
 *
 * ATG (Mad Gear Edition) found Yuri's first. All the 40 were compared, motion by motion (docs/port.md). Yuri is the one who fights differently: lengths of some of her
 * steps, and the box of a super. Each change: a motion, where in it, what the console has and what the arcade has. Nothing is
 * touched if it does not say what the console's says. */
#include "port.h"

extern u8 g_game_settings;           /* 1: the arcade's rules */

typedef struct { u16 motion, at; u8 console, arcade; } CHANGE;

static const CHANGE yuri[] = {
    { 43, 24, 5, 4 }, { 43, 44, 6, 5 }, { 43, 64, 5, 4 },                                                       /* the roll */
    { 141, 36, 3, 6 },                                                                                          /* a landing */
    { 157, 0, 7, 4 }, { 159, 0, 8, 5 },                                                       /* the run: its start */
    { 175, 32, 2, 1 }, { 175, 52, 2, 1 }, { 175, 84, 2, 1 }, { 175, 104, 2, 1 },                                /* the fireball: before it */
   
    { 178, 180, 3, 6 }, { 178, 212, 4, 6 }, { 178, 232, 3, 4 }, { 178, 264, 3, 4 }, { 178, 316, 2, 3 },         /* and after */
    { 179, 224, 4, 5 }, { 179, 256, 4, 5 },
    { 193, 212, 36, 31 }, { 193, 213, 18, 14 }, { 193, 214, 28, 23 }, { 193, 287, 14, 10 },                     /* a super's box: smaller */
};

/* chrdata.c tells of each character just loaded: his motions, a count and where each one is */
void port_character(int ch, void *motions)
{
    const u32 *where = motions;
    unsigned i, n = 0;

    if (ch != 10 || !g_game_settings || !where) return;
    for (i = 0; i < sizeof yuri / sizeof *yuri; i++) {
        u8 *p = (u8 *)motions + where[1 + yuri[i].motion] + yuri[i].at;
        if (yuri[i].motion < where[0] && *p == yuri[i].console) *p = yuri[i].arcade, n++;
    }
    port_log("Yuri as in the arcade: %u of %u\n", n, i);
}
