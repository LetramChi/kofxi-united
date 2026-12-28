/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* trial.h - can this PC play with rollback? Only in the test builds (kofxi-dev.exe --rollback-test). */
#ifndef PORT_TRIAL_H
#define PORT_TRIAL_H

extern int trial_on;                    /* it plays alone, and nothing of the player's is written */
void trial_start(void);
int trial_skips(void);                  /* out of the fights it goes as fast as it can */
void trial_shown(void);                 /* a frame is about to be shown, and */
void trial_frame(void);                 /* its time has gone by */

#endif
