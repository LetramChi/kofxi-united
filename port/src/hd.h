/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* hd.h - the game's texts made again, larger, from its own pictures of them, for who draws with a graphics card at more than 640 x 480.
 * The same file in both ports. */
#ifndef PORT_HD_H
#define PORT_HD_H

/* the game's pictures: the signs of the fight, 1024 x 1024 (HIT COMBO, K.O...); and the small letters. And of the PS2
 * version's main menu: the names, the wheel with the titles, what turns around it, the drawing behind, "Complete",
 * the names in GAME OPTION and GALLERY; HD_BATTLE to HD_FACES: the texts of GAME OPTION's screens, and of the ranking's. HD_SELECT and HD_ORDER: the select screen and what comes after it, 1024 x 1024.
 * HD_WIN: the winner's screen, 1024 x 512. HD_TIME, HD_CLOCK and HD_HAND: what turns around the time in a fight, 128 x 128, as how much there is.
 * HD_CONTINUE and HD_MASK, HD_SERVICE, HD_OVER: CONTINUE?, CONTINUE SERVICE, GAME OVER. HD_RANK and HD_RANKS: the ranking and its letters.
 * HD_COMES: HERE COMES A NEW CHALLENGER. HD_NEXT: NEXT STAGE. HD_HOW: HOW TO PLAY, one for each language */
enum { HD_SIGNS, HD_LETTERS, HD_NAMES, HD_WHEEL, HD_RING, HD_BONES, HD_COMPLETE, HD_LISTS, HD_BATTLE, HD_SCREEN, HD_KEYS, HD_RESULTS, HD_RANKLIST, HD_CSET, HD_FACES, HD_SELECT, HD_ORDER, HD_WIN, HD_TIME, HD_CLOCK,
    HD_CONTINUE, HD_MASK, HD_SERVICE, HD_OVER, HD_RANK, HD_RANKS, HD_COMES, HD_NEXT, HD_HOW, HD_HAND, HD_SHEETS };

/* what the picture has: 0xFFRRGGBB, and 0 where there is nothing; the last three, 0xAARRGGBB. It is copied, the first time (HD_HOW, when it is another) */
void hd_keep(int which, int w, int h, unsigned (*dot)(int x, int y));
int hd_kept(int which);
/* they are there for a picture that many times larger. If not, a thread starts to make them, and until then the game's own are drawn */
int hd_ready(int which, int times);
/* the new one: ARGB, w * times by h * times. made: a number that changes each time */
typedef struct { unsigned *dots; int w, h, times, made; } HD;
extern HD hd[HD_SHEETS];                         /* times 0: it has been thrown away, for others to have room */
/* a piece of the game's, from x0, y0 to x1, y1: what to add to have its place in the new one (before times). 0: it is not in it */
int hd_place(int which, float x0, float y0, float x1, float y1, float *dx, float *dy);
int hd_large(int w, int h, unsigned (*dot)(int x, int y));     /* is it one of the last ones? By its size and some of its dots. 1 and which; 0: no */
int hd_letters(int (*is_white)(int x, int y));  /* is this picture the one of the small letters? */

#endif
