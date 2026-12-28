/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* practice.h - the pages that the port adds to the menu of the game's own PRACTICE: DUMMY, RECORDING and FIGHT. The first page is the game's, with GUARD, POWER and SKILL of the port's. */
#ifndef PORT_PRACTICE_H
#define PORT_PRACTICE_H

/* the menu's task asks (src/draft/338000.c), with what has been pressed: 0 the page is the game's and it goes on with it */
enum { PRACTICE_GAMES, PRACTICE_STAYS, PRACTICE_CLOSES, PRACTICE_SELECT, PRACTICE_QUIT };
int port_practice_input(int pressed, int start, int ready, int first_row);
int port_practice_page(void);           /* not 0: the game's rows are not seen */
void port_practice_open(void);          /* the menu opens */

int practice_dummy(void);               /* in PRACTICE, with a dummy that records and plays */
void practice_frame(void);              /* in each frame of the game's: the options of these pages are only of PRACTICE */
void practice_away(int yes);            /* those of F1 in their places meanwhile, to be written */
void practice_over(int gx, int gy, int gw, int gh);

#endif
