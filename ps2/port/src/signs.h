/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* signs.h - letters cut from the game's own signs (HIT COMBO, DRAW, STUN!!), for what the port writes beside them. */
#ifndef PORT_SIGNS_H
#define PORT_SIGNS_H
#include "over.h"

extern int signs_new;                   /* the picture has been seen: the pieces can be told */
void signs_look(const void *picture);   /* a picture of the game's, as it is taken from its file: is it the one with them, or another with texts? */
void signs_list(const void *list);      /* a list of the game's, of textures that are already in memory */
int signs_tile(const unsigned *dots, int w, int h, int deep, int *which);  /* a texture as the card has it: which of a picture's pieces, x + 4 y, and 1; 0: none. which: the picture, of hd.h */
unsigned signs_dot(int x, int y);       /* of the picture: 0xFFRRGGBB, or 0. Only while signs_look has it */
int signs_ready(void);                  /* the letters are cut */
void signs_prepare(float numbers, float words);  /* each frame: makes a letter at the sizes there will be */
/* s of 0-9 and the letters of DAMAGE and STUN, h dots high, white with an edge of that colour. x, y: the corner of
 * the letters, without the edge. Returns their width; with l 0, only that */
int signs_write(LAYER *l, int x, int y, float h, const char *s, unsigned long edge);

#endif
