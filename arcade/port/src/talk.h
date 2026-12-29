/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* talk.h - what the two players write to each other in a match, and between fights those who watch too; and what the port says to who watches a fight.
 * It goes beside the buttons and never in them: the game does not know of it, and nothing of it goes back with a frame. */
#ifndef PORT_TALK_H
#define PORT_TALK_H

void talk_opens(void);                  /* a match begins */
void talk_ends(void);
void talk_frame(void);                  /* once for each frame that is seen */
int talk_types(void);                   /* a line is being written: the keyboard is for it */
int talk_holds(void);                   /* the phrases are open: the gamepad is for them */
void talk_over(int gx, int gy, int gw, int gh);
int talk_place(void);                   /* a fight of others: their names are at the sides, under the inputs */
extern const char *talk_test;           /* tests: it is said every 600 frames; with ? it stays being written, with ! the phrases are open */

#endif
