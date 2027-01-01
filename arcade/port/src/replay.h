/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* replay.h - the fights that are kept, to be seen again. */
#ifndef PORT_REPLAY_H
#define PORT_REPLAY_H
#include "replays.h"
#include "hall.h"

int replay_open(const char *path);      /* 1: it is the next thing the game does, once the board starts again */
int replay_live(const void *p, int n, const HALL_IS *who);      /* or a fight that others play now: how it begins, and the rest comes by net_hall */
int replay_live_is(HALL_IS *who);       /* it is one of those: who play */
int replay_live_new(void);
void replay_for(int who);               /* the fight that is being played, for one that has just come to watch */
const char *replay_wrong(void);         /* why not */
int replay_playing(void);
void replay_stop(void);
void replay_drop(void);                 /* what is being recorded is of no use: the fight has been changed */

int replay_begins(void *task);          /* nameentry.c, the board's first task: 1, it goes to the fight */
void replay_fight(void);                /* game.c: a fight begins */
void replay_over(void);                 /* rndend.c: and has ended */
void replay_online(int certain);        /* after each frame of a match online: the ones played again too. certain: nothing before it is a guess */
void replay_opens(void);                /* a match online begins: this is the set's number */
int replay_input(void);                 /* before the frame. 1: it has put the buttons */
void replay_input_was(void);            /* the buttons there are */
int replay_frame(void);                 /* after it. 1: it has all been seen */
int replay_stage(int mine);             /* the option there was */
int replay_ps2(int mine);
int replay_loads(void);                 /* frames that the screen before the fight stayed */
void replay_loads_one(void);            /* one more, of the one being written */
int replay_skips(void);                 /* this frame is not shown: it goes fast */
enum { IS_SEEN, IS_READY, IS_GOING, IS_WRONG };
typedef struct { int says, taken, people, second, length, going, ko[6]; } REPLAY_IS;   /* taken: whose place he has, 1 or 2; the rest in seconds; ko 0: no more */
int replay_is(REPLAY_IS *is);           /* for bar.c. 0: nothing is to be shown now */
void replay_restart(void);              /* the board starts again */
int replay_waits(void);                 /* TAKE OVER: a moment to get ready. The game stands still */
extern int replay_jumps;                /* a test */
int replay_was_wrong(void);             /* it has not been the same fight */

#endif
