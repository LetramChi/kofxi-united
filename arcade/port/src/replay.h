/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* replay.h - the fights that are kept, to be seen again. */
#ifndef PORT_REPLAY_H
#define PORT_REPLAY_H

typedef struct {
    char file[40];
    unsigned long long when;            /* seconds since 1970 */
    unsigned long frames;               /* 60 a second */
    signed char winner;                 /* 0, 1, or -1: nobody */
    unsigned char who[2][3], people;    /* in the order they fought; people: 1 the first player, 2 the second, 3 both */
    char version[16];
} REPLAY;

int replay_list(REPLAY *list, int most);        /* the ones there are, the last one first */
int replay_open(const char *path);      /* 1: it is the next thing the game does, once the board starts again */
const char *replay_wrong(void);         /* why not */
int replay_playing(void);
void replay_stop(void);
void replay_drop(void);                 /* what is being recorded is of no use: the fight has been changed */

int replay_begins(void *task);          /* nameentry.c, the board's first task: 1, it goes to the fight */
void replay_fight(void);                /* game.c: a fight begins */
void replay_over(void);                 /* rndend.c: and has ended */
int replay_input(void);                 /* before the frame. 1: it has put the buttons */
void replay_input_was(void);            /* the buttons there are */
int replay_frame(void);                 /* after it. 1: it has all been seen */
int replay_stage(int mine);             /* the option there was */
int replay_ps2(int mine);
int replay_skips(void);                 /* this frame is not shown: it goes fast */
const char *replay_says(void);          /* over the game, or 0 */
void replay_restart(void);              /* the board starts again */
int replay_waits(void);                 /* TAKE OVER: a moment to get ready. The game stands still */
extern int replay_jumps;                /* a test */
int replay_was_wrong(void);             /* it has not been the same fight */

#endif
