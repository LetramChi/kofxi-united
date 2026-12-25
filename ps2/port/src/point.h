/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* point.h - the training point: a moment of the game that is kept, to go back to it. */
#ifndef PORT_POINT_H
#define PORT_POINT_H

enum { POINT_NONE, POINT_KEEP, POINT_BACK };
extern int point_asked;                 /* the menu: F5 and F8 */
extern int point_held;                  /* somebody holds the gamepad's button for it */
void point_frame(void);                 /* the last thing of each frame */

/* What there is to keep. Each file tells its own variables, always in the same order: `part` copies them, one way or
 * the other */
typedef void PART(void *p, unsigned long n);
void gs_state(PART *part);              /* gs.c: the video memory and how it is being drawn */
void gs_changed(void);                  /* and all of it is new to the card */
void gsenv_state(PART *part);
void sound_state(PART *part);
void cri_state(PART *part);
void mc_state(PART *part);
int mc_open(void);                      /* the memory card has a file open */
void training_state(PART *part);

/* memory of the PC's that the game, or its library, asks for */
void *port_alloc(unsigned n, int same); /* same: what is put in it does not change */
void port_free(void *p);

void point_first(void);                 /* RESTART GAME: before the game starts, */
void point_restart(void);               /* and before it starts again */
#endif
