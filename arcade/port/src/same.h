/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* same.h - whether the same buttons make the same fight: what a replay and a game over the net rest on. */
#ifndef PORT_SAME_H
#define PORT_SAME_H

extern const char *same_file;           /* --same FILE: what there is in each frame, to compare two runs */
extern long same_back;                  /* --rollback N: every frame of a fight goes N back, and they are played again */
extern long same_every;                 /* 0: only the ends of the fights. Only one of so many is with the wrong buttons too, and is compared */
extern int same_looked;                 /* it was just done */
void same_result(char *s, unsigned long n);     /* how it is going, after what s has; and it begins to count again */
extern long same_again;                 /* --again N: plays N frames of a fight, goes back and plays them again */
int same_input(void);                   /* before the frame. 1: it has put the buttons, those of the first time */
void same_input_was(void);              /* the buttons there are */
void same_frame(void);                  /* after it */
void same_end(void);
unsigned long same_sum(void);           /* a number for what there is to be seen of the fight */

#endif
