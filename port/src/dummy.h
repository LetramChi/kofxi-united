/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* dummy.h - the one who is there to be hit, in training: how it stands, and when it guards. */
#ifndef PORT_DUMMY_H
#define PORT_DUMMY_H

#include "point.h"

/* options.dummy and options.dummy_guard */
enum { DUMMY_OFF, DUMMY_STANDS, DUMMY_CROUCHES, DUMMY_JUMPS, DUMMY_JUMPS_FRONT, DUMMY_JUMPS_BACK };
/* AS_IT_IS: high or low, as it stands; the others, as the attack needs. AFTER 1, 2 and 3 hits. CRASH: with nothing left in its gauge */
enum { GUARD_OFF, GUARD_AS_IT_IS, GUARD_ALL, GUARD_RANDOM, GUARD_AFTER, GUARD_AFTER2, GUARD_AFTER3, GUARD_CRASH };

enum { REVERSAL_OFF, REVERSAL_WAKING, REVERSAL_GUARD, REVERSAL_HIT };       /* options.react has one for each of the last three: */
enum { REACT_OFF, REACT_RANDOM = 9, REACT_OWN };    /* 1 to 8 a slot; and from REACT_OWN on, a move that needs no recording: F-GC and B-GC, or S-SHIFT */
enum { PLAYS_ONCE, PLAYS_AGAIN, PLAYS_ANY };    /* options.plays */

int dummy_side(void);                   /* whose side it is, in a fight and with somebody to play; -1 */
void dummy_input(void);                 /* after the controls are read: what it does in this frame */
extern unsigned long dummy_pressed[2];  /* what it presses for the computer, to show it */
void dummy_record(void);                /* begins a recording, or ends it */
void dummy_play(void);                  /* plays, or stops */
void dummy_frame(void);                 /* each frame, when the game has finished with it: the gamepad's button */
extern int dummy_held;                  /* somebody holds it */
int dummy_tape(int slot);                /* the frames of a recording, 1 to 8; 0: there is none */
const char *dummy_says(void);           /* over the game while it records, or 0 */
int dummy_playing(void);
int dummy_stop(void);                   /* what it plays or records; not 0: it was playing */
void dummy_back(int was);               /* back at the training point; was: it was playing */
void dummy_state(PART *part);

#endif
