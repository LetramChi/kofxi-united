/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* buttons.h - BUTTON CHECK (check.h) in the page between the fights of a match online. The two boards know who is in it (event.c): the clock waits for him, up to a limit. What he does there is of
 * this PC and the board gets nothing of it, but a START when he has finished. */
#ifndef PORT_BUTTONS_H
#define PORT_BUTTONS_H

void buttons_frame(void);               /* once for each frame that is seen */
int buttons_open(void);                 /* the keys and the gamepad are for it */
unsigned long buttons_of(unsigned long pad);    /* what the board gets, of what is pressed */
void buttons_over(int gx, int gy, int gw, int gh);
extern int buttons_test;                /* tests: it is seen, whatever the board says */

int event_checks(int side);             /* event.c: that player is in it */
long event_random(int side, long at);
int event_checks_left(void);            /* seconds that the clock still waits */
#endif
