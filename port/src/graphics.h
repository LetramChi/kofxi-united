/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* graphics.h - GRAPHICS, the first of VIDEO & SOUND: several options at once, for the PC there is; and how large RESOLUTION: AUTO draws. */
#ifndef PORT_GRAPHICS_H
#define PORT_GRAPHICS_H

enum { GRAPHICS_AUTO, GRAPHICS_LOW, GRAPHICS_HIGH, GRAPHICS_CUSTOM };
int graphics_is(void);                  /* what the options are now: it is not kept anywhere else, as the TYPE of the buttons */
void graphics_set(int which);
int graphics_most(void);                /* with AUTO, how many times the game's size at most */
void graphics_again(void);              /* AUTO forgets what it had found out */
/* once a second: the frames of it, and of each one, on average, what the processor took and what was waited for the card. 1: from now on it is less */
int graphics_second(int fps, double work, double show);
#endif
