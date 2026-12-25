/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* place.h - both fighters back to where a fight begins, or to a corner. */
#ifndef PORT_PLACE_H
#define PORT_PLACE_H

void place_ask(void);                   /* with the training player's left or right held: that corner */
void place_frame(void);                 /* each frame, when the game has finished with it */
extern int placing;                     /* on the way: nobody's controls count, and nothing is shown */
extern int place_held;                  /* somebody holds the gamepad's button for it */

#endif
