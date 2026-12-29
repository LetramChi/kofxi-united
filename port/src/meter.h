/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* meter.h - the frame meter: what each fighter does, a cell a frame, and what each move takes. */
#ifndef PORT_METER_H
#define PORT_METER_H

#include "point.h"

enum { DOES_NOTHING, DOES_MOVE, DOES_STARTUP, DOES_ACTIVE, DOES_RECOVERY, DOES_HIT, DOES_GUARD, DOES_KINDS };
#define DOES 15                         /* of a cell; and besides, */
#define CELL_STOP 16                    /* the hit's stop holds this one, and not the other */
#define CELL_SHOT 32                    /* something it threw can hit */
#define CELL_SAFE 64                    /* no blow can touch it; a throw may */

#define CELLS 76
#define HITS 6                          /* times a move becomes active */
typedef struct {
    int there;                          /* it has done one */
    int startup;                        /* the frame that hits first, 1 the first one; 0: it does not hit */
    int hits, active[HITS], gap[HITS];  /* gap: after each one, up to the next */
    int recovery, thrown;               /* thrown: what hits is not the fighter */
    int cancelled;
    int contact;                        /* 0 none, or DOES_HIT, DOES_GUARD */
    int down, known, advantage;         /* down: it fell to the ground. known: both are free again */
} MOVE;
typedef struct { int cells; unsigned char cell[2][CELLS]; MOVE move[2]; } METER;
extern METER meter;

/* each frame of the fight: who fights for each side, or 0; 1: its boxes hit, 2: only throw; what it threw has one that hits; no blow can touch it */
void meter_frame(const char *const who[2], const int hits[2], const int shots[2], const int safe[2]);
void meter_restart(void);
void meter_state(PART *part);

/* meter_draw.c: over the game's picture, that is at x, y, w, h of the window */
void meter_draw(int x, int y, int w, int h, int seen);

#endif
