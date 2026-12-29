/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* meter.c - see meter.h; the same in the two versions.
 *
 * What a fighter does is what the game's own flags say, not a list of moves: it asks the same ones to know if an
 * attack may begin. Frames as players count them:
 *   - a hit stops both; the frames both are stopped, or a super's flash stops one, are not counted;
 *   - startup includes the first frame that hits, and recovery is what is left after the last one;
 *   - the advantage is how much before the other one the attacker is free. It was tried by pressing a button in each
 *     frame, from the same training point: who guarded can attack as soon as its guard ends, as after a hit. */
#include <string.h>
#include "meter.h"

#define WORD(p, at) (*(const unsigned long *)((p) + (at)))
#define SHORT(p, at) (*(const short *)((p) + (at)))
/* a fighter's words */
#define HOW       1164                  /* how it stands: */
#define HOW_MOVES 0x03007FE0UL          /* it leaves the ground, is in the air, lands, runs, rolls; not walking, nor crouching */
#define HOW_HELD  0x03006000UL          /* of those, it cannot attack: it rolls, or comes in for another */
#define HOW_WINS  0x04000000UL
#define ATTACKS   1168                  /* 3: it attacks */
#define IN_AIR    0x3000UL
#define SUFFERS   1172
#define IS_HIT    1UL
#define IS_DOWN   0x10UL
#define GUARDED   0x400UL               /* a hit it guarded holds it */
#define STOPPED   0x08000000UL          /* by a hit */
#define DRAWN     624                   /* its drawing: */
#define FLASH     0xD8000UL             /* stopped for the other's super */
#define FLASH2    0x3000UL
#define ACTION    236
#define MOTION    630
#define IS_OVER   0x80                  /* the motion has ended */

#define NORMALS   120                   /* the actions before this one: a strong one is also a throw, in its first frame */
#define QUIET 20                        /* frames of nothing: it waits for the next thing */

METER meter;
static struct {
    int running, quiet, clock;
    struct { int open, action, over, air, stage, run, shot; } m[2];     /* stage: DOES_STARTUP... */
    struct { int waits, down, free[2]; } hit[2];        /* the last contact of each side's attacks; free: when each one was */
    int stop[2];
} at;

void meter_restart(void)
{
    memset(&meter, 0, sizeof meter);
    memset(&at, 0, sizeof at);
}

static int is_free(int does, const char *who) { return does == DOES_NOTHING || (does == DOES_MOVE && !(WORD(who, HOW) & HOW_HELD)); }

/* the move of a side, in a frame that counts */
static int attack(int i, const char *me, int hits, int shot)
{
    MOVE *v = &meter.move[i];
    int action = SHORT(me, ACTION), air = !!(WORD(me, ATTACKS) & IN_AIR), now;

    if (hits == 2 && action < NORMALS) hits = 0;

    /* another action goes on with the same move if the motion had ended, it lands, or it hits from its first frame,
     * as no move does; if not, it is a cancel */
    if (at.m[i].open && action != at.m[i].action && !at.m[i].over && !hits && !(at.m[i].air && !air)) {
        v->cancelled = 1;
        at.m[i].open = 0;
    }
    if (!at.m[i].open) {
        memset(v, 0, sizeof *v);
        memset(&at.m[i], 0, sizeof at.m[i]);
        v->there = at.m[i].open = 1;
        at.m[i].stage = DOES_STARTUP;
        at.hit[i].waits = 0;            /* nor is the advantage of the one before */
        at.m[i].shot = shot;            /* one from before is not of this move */
    }
    at.m[i].action = action;
    at.m[i].over = SHORT(me, MOTION) & IS_OVER;
    at.m[i].air = air;
    if (!shot) at.m[i].shot = 0;
    now = hits ? DOES_ACTIVE : at.m[i].stage == DOES_STARTUP ? DOES_STARTUP : DOES_RECOVERY;
    if (now == DOES_STARTUP && shot && !at.m[i].shot) {
        v->startup = at.m[i].run + 1;
        v->thrown = 1;
        now = DOES_RECOVERY;
    }
    if (now != at.m[i].stage) {
        if (now == DOES_ACTIVE) {
            if (at.m[i].stage == DOES_STARTUP) v->startup = at.m[i].run + 1;
            else if (v->hits && v->hits < HITS) v->gap[v->hits - 1] = v->recovery;
            v->recovery = 0;
            if (v->hits < HITS) v->hits++;
        }
        at.m[i].stage = now;
        at.m[i].run = 0;
    }
    at.m[i].run++;
    if (now == DOES_ACTIVE) v->active[v->hits - 1]++;
    if (now == DOES_RECOVERY) v->recovery++;
    return now;
}

void meter_frame(const char *const who[2], const int hits[2], const int shots[2], const int safe[2])
{
    int does[2], stop[2], flash = 0, i, busy;

    if (!who[0] || !who[1]) return;
    for (i = 0; i < 2; i++) {           /* the poses before a fight */
        int action = SHORT(who[i], ACTION);
        if (action >= 256 && action < 296 && !(WORD(who[i], ATTACKS) & 3) && !(WORD(who[i], SUFFERS) & IS_HIT)) {
            if (!(WORD(who[i], HOW) & HOW_WINS)) meter_restart();
            at.running = 0;
            return;
        }
        if (WORD(who[i], DRAWN) & (FLASH | FLASH2)) flash = 1;
        stop[i] = !!(WORD(who[i], SUFFERS) & STOPPED);
    }
    at.clock++;
    for (i = 0; i < 2; i++) {
        unsigned long suffers = WORD(who[i], SUFFERS);
        int counts = !stop[i] && !flash;

        if (WORD(who[i], ATTACKS) & 3) does[i] = counts || !at.m[i].open ? attack(i, who[i], hits[i], shots[i]) : at.m[i].stage;
        else {
            at.m[i].open = 0;
            does[i] = suffers & IS_HIT ? DOES_HIT : suffers & GUARDED ? DOES_GUARD : WORD(who[i], HOW) & HOW_MOVES ? DOES_MOVE : DOES_NOTHING;
        }
    }
    for (i = 0; i < 2; i++) {           /* i attacks */
        int to = !i;
        MOVE *v = &meter.move[i];

        if (stop[to] && !at.stop[to] && (does[to] == DOES_HIT || does[to] == DOES_GUARD)) {
            v->contact = does[to];
            v->known = v->down = 0;
            memset(&at.hit[i], 0, sizeof at.hit[i]);
            at.hit[i].waits = 1;
        }
        if (!at.hit[i].waits) continue;
        if (does[to] == DOES_HIT && WORD(who[to], SUFFERS) & IS_DOWN) v->down = 1;
        if (!at.hit[i].free[0] && is_free(does[i], who[i])) at.hit[i].free[0] = at.clock;
        if (!at.hit[i].free[1] && is_free(does[to], who[to])) at.hit[i].free[1] = at.clock;
        if (does[i] == DOES_HIT || does[i] == DOES_GUARD) at.hit[i].waits = 0;  /* it got one too */
        else if (at.hit[i].free[0] && at.hit[i].free[1]) {
            at.hit[i].waits = 0;
            v->known = 1;
            v->advantage = at.hit[i].free[1] - at.hit[i].free[0];
        }
    }
    at.stop[0] = stop[0]; at.stop[1] = stop[1];

    busy = does[0] != DOES_NOTHING || does[1] != DOES_NOTHING;
    if (!at.running) {
        if (!busy) return;
        at.running = 1;
        at.quiet = meter.cells = 0;
        for (i = 0; i < 2; i++) if (!at.m[i].open) meter.move[i].there = 0;
    }
    if (flash || (stop[0] && stop[1])) return;
    if (meter.cells == CELLS) {
        for (i = 0; i < 2; i++) memmove(meter.cell[i], meter.cell[i] + 1, CELLS - 1);
        meter.cells--;
    }
    for (i = 0; i < 2; i++) meter.cell[i][meter.cells] = does[i] | (stop[i] ? CELL_STOP : 0) | (shots[i] ? CELL_SHOT : 0) | (safe[i] && does[i] != DOES_HIT ? CELL_SAFE : 0);       /* who falls has no use for it */
    meter.cells++;
    if (busy) at.quiet = 0;
    else if (++at.quiet == QUIET) {
        at.running = 0;
        meter.cells -= meter.cells < QUIET ? meter.cells : QUIET;
    }
}

void meter_state(PART *part)
{
    part(&meter, sizeof meter);
    part(&at, sizeof at);
}
