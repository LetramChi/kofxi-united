/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* signs.h - letters cut from the game's own signs (HIT COMBO, DRAW, STUN!!), for what the port writes beside them. */
#ifndef PORT_SIGNS_H
#define PORT_SIGNS_H
#include "over.h"
#include "gfx.h"

extern const TEX *signs_from;           /* the texture they come from; 0: not seen yet */
void signs_look(const TEX *t);          /* is it this one? */
int signs_ready(void);                  /* the letters are cut */
void signs_prepare(float numbers, float words);  /* each frame: makes a letter at the sizes there will be */
/* s of 0-9 and the letters of DAMAGE and STUN, h dots high, white with an edge of that colour. x, y: the corner of
 * the letters, without the edge. Returns their width; with l 0, only that */
int signs_write(LAYER *l, int x, int y, float h, const char *s, unsigned long edge);

#endif
