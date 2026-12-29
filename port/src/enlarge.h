/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* enlarge.h - a drawing made four times larger, on the player's own PC: see enlarge.c */
#ifndef PORT_ENLARGE_H
#define PORT_ENLARGE_H

/* from: w x h, red, green and blue, 8 bits each. to: 4 w x 4 h, the same. About a second for 256 x 256. 0: there was no memory */
int enlarge(const unsigned char *from, int w, int h, unsigned char *to);
extern int (*enlarge_rests)(void);     /* asked all along the way: while it says yes, it waits */

#endif
