/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* swap.h - a picture of OpenGL to the screen, with what V-SYNC says: the same in both versions. */
#ifndef PORT_SWAP_H
#define PORT_SWAP_H

/* dc: Windows' HDC, with its context in use. present: V-SYNC, 0 on, 1 less lag, 2 off. sooner: as less lag, whatever it says. 0: it could not be */
int swap_picture(void *dc, int present, int sooner);
void swap_again(void);                  /* the context is another one, or somebody else has drawn: it is told again */

#endif
