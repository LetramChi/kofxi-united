/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* turns.c - see turns.h */
#include <stdio.h>
#include <string.h>
#include "port.h"
#include "window.h"
#include "hall.h"
#include "meet.h"
#include "room.h"
#include "turns.h"

#define THINKS 30000                    /* ms to say READY, when the rival has and others wait */
static char me[ROOM_NAME + 1];
static int entered, paired, met, over, said_is;        /* paired: the number of the pair whose line is open; over: of the one that did not work */
static double waits, said_at;

int turns_on(void) { return entered && hall_line()->on; }
int turns_mine(void)
{
    const HALL_ONE *o = hall_me();
    return turns_on() && o && hall_line()->pair && (o->role == ROLE_1P || o->role == ROLE_2P) ? o->role - 1 : -1;
}
int turns_left(void) { double left = waits ? THINKS - (window_clock() - waits) : 0; return left <= 0 ? 0 : (int)(left / 1000) + 1; }

void turns_begin(const char *name)
{
    snprintf(me, sizeof me, "%s", *name ? name : "PLAYER");
    entered = 1, paired = met = over = said_is = 0, waits = 0;
}

int turns_paired(void) { return paired; }
static void shut(void) { if (paired) room_close(); paired = met = 0; }

static void opens(const HALL_LINE *l, int side)
{
    shut();
    meet_detach();                      /* who has created the room had its door open until now: the room itself goes on */
    room_close();
    if (room_pair(side == 0, l->code, me, l->set)) paired = l->pair, hall_address();
    else over = l->pair;
}

int turns_frame(int is)
{
    const HALL_LINE *l = hall_line();
    const HALL_ONE *o, *he;
    const char *c;
    char s[1100];
    int side, state = ROOM_NONE, pair;

    if (!turns_on()) return ROOM_NONE;
    side = turns_mine();
    if (paired && (side < 0 || l->pair != paired)) shut();
    if (l->plays && !paired) return ROOM_NONE;      /* a match of others. In his own, 1P may have said so before this one has begun */
    if (side >= 0 && !paired && over != l->pair) opens(l, side);
    if (paired) {
        if ((c = meet_mine())) snprintf(s, sizeof s, "A%d\n%s", paired, c), hall_tell(s);
        if ((c = hall_address()) && sscanf(c, "pair=%d", &pair) == 1 && pair == paired) meet_theirs(c);
        if (side == 0) room_set(l->set);
        state = room_frame();
        if (state == ROOM_FOUND) met = 1;
        if (state == ROOM_FAILED) {
            snprintf(s, sizeof s, "Z%d %d", paired, met), hall_tell(s);
            over = paired, paired = met = 0, state = ROOM_NONE;
        }
    }
    o = hall_me();
    if (is != said_is || (o && o->is != is && window_clock() - said_at > 1500)) said_is = is, said_at = window_clock(), snprintf(s, sizeof s, "R%d", is), hall_tell(s);
    he = side < 0 ? 0 : hall_role(ROLE_2P - side);
    if (side < 0 || !he || he->is != 2 || is == 2 || !hall_waiting() || state != ROOM_FOUND) waits = 0;
    else if (!waits) waits = window_clock();
    else if (window_clock() - waits > THINKS) waits = 0, hall_tell("N");
    return state;
}

void turns_back(const NETLINE *l, int gone)
{
    said_is = 0;
    if (l && !l->taken && paired && room_back(l, gone)) return;
    if (l && !l->taken) { NETLINE k = *l; line_close(&k.doors); }
    room_leave();
    if (paired) { char s[40]; snprintf(s, sizeof s, "Z%d 1", paired); hall_tell(s); over = paired, paired = met = 0; }        /* another line for the same two */
}

void turns_end(void)
{
    if (!entered) return;
    hall_tell("B");
    meet_detach();
    entered = paired = met = over = 0, waits = 0;
}
