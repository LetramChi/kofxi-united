/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* pen.h - to draw over the game with the shapes, the colours and the letters of its own menus, at the size of the window (the PS2 version's netplay.c and practice.c, the arcade's leave.c).
 * The places are of a picture of 960 x 720. */
#ifndef PORT_PEN_H
#define PORT_PEN_H
#include "over.h"

#define WHITE  0xFFFFFFFFu
#define ORANGE 0xFFF07800u
#define LIGHT  0xFFFFB251u              /* the title's */
#define CHOSEN 0xFFFEAF3Fu
#define TEAL   0xFF2FC4B2u
#define DARK   0xFF3B3B3Bu
#define GREY   0xB87D7D7Du
#define EXITS  0xD8646860u
#define PLATE  0xA06B6B6Bu              /* GAME START and GAME EXIT, when they are not chosen */
#define PINK   0xFFE6186Eu
#define BLUE   0xFF3D9BEFu

int pen_on(LAYER *to, int x, int y, int w, int h);              /* that layer, empty, over the game's picture. 0: there is no memory */
void pen_more(LAYER *to);               /* on with what pen_on began */
int pen_part(LAYER *to, int x, int y, int h, float x0, float y0, float x1, float y1);     /* only from x0, y0 to x1, y1 of it: what moves goes in a small one */
/* a box with round corners, with a line around it, and only from cut0 to cut1 */
void shape(float x0, float y0, float x1, float y1, float r, unsigned fill, unsigned line, float wide, float cut0, float cut1);
void pen_font(int which);               /* hd.h's: the letters of what is written from now on. Put it back to WRITE_ARCHIVO */
float wide_of(const char *s, float size);
void text(float x, float middle, const char *s, float size, unsigned c, unsigned around);        /* around: its edge's colour, or 0 */
void text_mid(float x, float middle, const char *s, float size, unsigned c, unsigned around);
void text_end(float x, float middle, const char *s, float size, unsigned c, unsigned around);
void arrow(float x, float y, float r, int way, unsigned fill, unsigned line);   /* way: as the numbers of a keyboard. r: from its middle to its point */
void title(const char *s);              /* the plate of the game's menus */

#endif
