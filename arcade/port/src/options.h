/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* options.h - the port's options: settings.h has them, for the two versions; here, what is of the arcade's */
#ifndef PORT_OPTIONS_H
#define PORT_OPTIONS_H
#define OF_ARCADE
#include "settings.h"
#define table option_table
void options_progress(const char *what, int percent);  /* a screen of its own, before the game starts */

/* from board.c */
void board_open(void);                  /* before the game starts */
void board_test(void);                  /* opens the operator's test menu */
int board_testing(void);                /* it is open */
void board_again(void);                 /* as if it were turned off and on */
void board_frame(void);                 /* after each frame: coins, credits, the time it has been on */
void board_apply(void);                 /* the game takes the board's settings again */

/* from event.c */
void event_frame(void);                 /* after each frame */
void event_draw(void);                  /* what is behind its screen */
void event_over(int gx, int gy, int gw, int gh);        /* its screen, and in a fight the set's score */
int event_set(int won[2], int *number); /* to how many wins it is, or 0 */
int event_shows(void);                  /* it is up */
int event_looks(void);                  /* it needs the next frame drawn */

#endif
