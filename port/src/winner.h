/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* winner.h - the place of the seven's portraits, 41 to 47, in the winner's screen. */
#ifndef PORT_WINNER_H
#define PORT_WINNER_H

enum { WINNER_LARGE, WINNER_MEDIUM, WINNER_SMALL };

/* the size that a portrait would have in the cartridge */
int winner_wide(int which, int ch);
int winner_high(int which, int ch);

/* movie: Win_Movie.Mdp as it was loaded. The clip that shows the portrait of ch gets its place: clip is the character whose clip
 * it is, and wide and high the size of its frame */
void winner_place(void *movie, int which, int clip, int ch, int wide, int high);

#endif
