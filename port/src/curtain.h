/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* curtain.h - the window goes to black, and comes from it, between one version and the other. Over all there is; nothing of the game knows of it. */
#ifndef PORT_CURTAIN_H
#define PORT_CURTAIN_H

extern float curtain;                   /* 0: it is not there; 1: all black */
void curtain_over(int sw, int sh);      /* its layer, for a window of that size */

#endif
