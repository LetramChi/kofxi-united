/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* leave.h - EXIT GAME, NO or YES, with ESC or the button that goes back, while nobody plays: the opening, the demonstration, the rankings, the title. As in the arcade version */
#ifndef PORT_LEAVE_H
#define PORT_LEAVE_H

int leave_frame(int key, unsigned long fresh);      /* each frame, with what has just been pressed. 1: the question is there, and the game waits */
int leave_here(void);                   /* they ask */
int leave_asks(void);
void leave_no(void);
void leave_over(int x, int y, int w, int h);

#endif
