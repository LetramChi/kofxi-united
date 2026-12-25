/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* sound.h - the mixer's side of sound.c. */
#ifndef PORT_SOUND_H
#define PORT_SOUND_H

/* a frame's sound: pairs of samples at 44100 (some more or fewer if asked), and how many */
int sound_frame(const short **data, int more);
void sound_record(const char *file);    /* and all of it into a WAV file */

#endif
