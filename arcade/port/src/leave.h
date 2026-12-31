/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* leave.h - back to the PS2 version's main menu with the button that goes back, while nobody plays: MAIN MENU, NO or YES. With --arcade there is none, and it is EXIT GAME. */
#ifndef PORT_LEAVE_H
#define PORT_LEAVE_H

/* each frame, with what has just been pressed: a key, and the gamepads' buttons. LEAVE_WAITS: the question is there, and the game waits */
enum { LEAVE_NOT, LEAVE_WAITS, LEAVE_GOES, LEAVE_PLAYS };       /* GOES: yes. PLAYS: somebody pressed START, and that is for the game */
int leave_frame(int key, unsigned long fresh);
int leave_here(void);                   /* nobody plays: ESC and the button that goes back ask */
int leave_asks(void);
void leave_no(void);
void leave_over(int x, int y, int w, int h);

#endif
