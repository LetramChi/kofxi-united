/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* portraits.h - the select screen's faces, four times larger. The same file in both ports: see portraits.c */
#ifndef PORT_PORTRAITS_H
#define PORT_PORTRAITS_H

/* a new picture of 256 x 256, 0xFFRRGGBB or 0: 1 and its number if it is one of the faces; 0: it is not. If its large one is not made yet it is next */
int portrait_look(unsigned (*dot)(int x, int y));
/* the sheet of hd.h that has the face n, that many times larger; -1: it is not there yet, or not at all */
int portrait_sheet(int n, int times);
/* the same for those of the leader's screen and the order's, 128 x 128, that are made from the large ones */
int portrait_team_look(unsigned (*dot)(int x, int y));
int portrait_team(int n, int times);
void portrait_team_soon(int n);         /* the game has it now, and may draw it later */
/* and those of the life bars, that are in the picture of the signs (HD_SIGNS): is this piece of it one of them? The sheet that has it, moved so much; or -1 */
int portrait_gauge(int times, float x0, float y0, float x1, float y1, float *dx, float *dy);
/* the small faces, that are in the select's sheet (HD_SELECT), from the large ones: is this piece of it one of them? Then it is in HD_SMALL, moved so much */
int portrait_small_high(void);          /* HD_SMALL's height, before times */
int portrait_small(int times, float x0, float y0, float x1, float y1, float *dx, float *dy);
/* the ranking's, that are in its sheet (HD_RANK) and in two of the menus' (HD_FACES1, HD_FACES): is this piece of it one of them, or what goes over the one that is chosen? Then it is in HD_ICONS */
int portrait_icon(int which, int times, float x0, float y0, float x1, float y1, float *dx, float *dy);
extern int portrait_small_same;         /* the last one that was made has the same faces as the one before, in the same places: what goes to the card in parts may be seen meanwhile */
/* so that they are there when the screen comes: in each frame */
void portrait_early(int times);
/* all those in the disc's PS.GRC are made, in the background: only the first time, they are kept in data/hd */
void portraits_from(const char *file);
void *portraits_select(void);           /* and the select screen's sheet, that is in it too, as the disc has it: once, for who asks, who frees it */
int portraits_making(void);             /* how many are being made, or wait for it, in the background */
extern volatile int portraits_rest;     /* not now: a match is online, or the other version is the one that is played */
/* in each frame: how large the picture is, and whether there is a fight. At the console's own size nobody sees them, and a PC of few processors makes none in a fight */
void portraits_pace(int times, int fights);
int portraits_resting(void);

#endif
