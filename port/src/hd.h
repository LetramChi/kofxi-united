/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* hd.h - the game's texts made again, larger, from its own pictures of them, for who draws with a graphics card at more than 640 x 480.
 * The same file in both ports. */
#ifndef PORT_HD_H
#define PORT_HD_H

/* the game's pictures: the signs of the fight, 1024 x 1024 (HIT COMBO, K.O...); and the small letters. And of the PS2
 * version's main menu: the names, the wheel with the titles, what turns around it, the drawing behind, "Complete",
 * the names in GAME OPTION and GALLERY; HD_BATTLE to HD_FACES: the texts of GAME OPTION's screens, and of the ranking's, with HD_PRACTICE, PRACTICE's menu, HD_CHALLENGE, the list of challenges, HD_BLANK and HD_BACK, what is behind what each one asks for, HD_DONE, CLEAR!! and FAILED!!, HD_COMMAND, PRACTICE's command screen, with the square letters, HD_GALLERY, GALLERY's screens, HD_TITLES, the names of its ENDING pictures (ours: hd_titles), and HD_CARD, that: ours, not the game's picture (hd_card). HD_SELECT and HD_ORDER: the select screen and what comes after it, 1024 x 1024.
 * HD_WIN: the winner's screen, 1024 x 512. HD_TIME, HD_CLOCK and HD_HAND: what turns around the time in a fight, 128 x 128, as how much there is.
 * HD_CONTINUE and HD_MASK, HD_SERVICE, HD_OVER: CONTINUE?, CONTINUE SERVICE, GAME OVER. HD_RANK and HD_RANKS: the ranking and its letters.
 * HD_COMES: HERE COMES A NEW CHALLENGER. HD_NEXT: NEXT STAGE. HD_PHRASES: the letters of the winner's phrases and of the scenes' texts, in English and Spanish, 1024 x 1024; HD_NARROW: the arcade's. HD_HOW: HOW TO PLAY, one for each language */
enum { HD_SIGNS, HD_LETTERS, HD_NAMES, HD_WHEEL, HD_RING, HD_BONES, HD_COMPLETE, HD_LISTS, HD_BATTLE, HD_SCREEN, HD_KEYS, HD_RESULTS, HD_RANKLIST, HD_CSET, HD_PRACTICE, HD_CHALLENGE, HD_BLANK, HD_BACK, HD_CARD, HD_DONE, HD_COMMAND, HD_GALLERY, HD_TITLES, HD_FACES, HD_SELECT, HD_ORDER, HD_WIN, HD_TIME, HD_CLOCK,
    HD_CONTINUE, HD_MASK, HD_SERVICE, HD_OVER, HD_RANK, HD_RANKS, HD_COMES, HD_NEXT, HD_HOW, HD_HAND, HD_PHRASES, HD_NARROW, HD_ROUND, HD_EDIT = HD_ROUND + 6, HD_PORTRAIT, HD_SMALL = HD_PORTRAIT + 6, HD_TEAM, HD_GAUGE = HD_TEAM + 8, HD_LOGO = HD_GAUGE + 8, HD_LOGOS, HD_ICONS, HD_FACES1, HD_SHEETS };      /* HD_LOGO: the title's logo, and HD_LOGOS, the small one of the demonstration's fights (logo.c). HD_ICONS: the ranking's faces (portraits.c), in HD_RANK, HD_FACES and HD_FACES1, the first ones of the menus, that is only the game's */
/* HD_EDIT: the buttons under CHARACTER SETTING's colours and R2 PAUSE, 512 x 96: they are in the drawing behind, that comes in tiles of 32 x 32. Two rows from the screen's line 416, and one from 96 */
/* HD_ROUND: what is behind a member of the team, of each side, and around the face where each side's cursor is, that goes from one colour to another */
#define HD_PORTRAITS (HD_SMALL - HD_PORTRAIT)     /* the select screen's faces, those being drawn: portraits.c. One of them in each; and HD_SMALL, its small ones */

#define HD_TEAMS (HD_GAUGE - HD_TEAM)             /* and those of the leader's screen and the order's, one in each: 128 x 128. HD_GAUGE, as many: the life bars', the two of one in each */

/* what the picture has: 0xFFRRGGBB, and 0 where there is nothing; the last three, 0xAARRGGBB. It is copied, the first time (HD_HOW, when it is another) */
void hd_keep(int which, int w, int h, unsigned (*dot)(int x, int y));
int hd_kept(int which);
int hd_tile(unsigned (*dot)(int x, int y));      /* a picture of 32 x 32, 0xAARRGGBB: one of HD_EDIT's? 1 and which, 16 in each row; 0: no */
unsigned hd_game(int which, int x, int y);       /* a dot of it */
/* HD_CARD is of this challenge, 0 to 39, in English or Spanish (1); and its dots at the game's size, 512 x 192, 0xAARRGGBB */
void hd_card(int which, int spanish);
int hd_card_dots(unsigned *to);
/* HD_TITLES is in English or Spanish (1); and its dots at the game's size, 256 x 512, 0xAARRGGBB. Where the title n of 34 is in it, and how wide it is */
void hd_titles(int spanish);
int hd_title_dots(unsigned *to);
int hd_title_at(int n, int *x, int *y, int *h);
/* the game has yes in circle and no in cross, in its pictures too; with yes here, the other way */
void hd_buttons(int crossed, int xbox);
/* made before the game draws it: for those that need nothing of the game's picture (HD_DONE). Each frame until it is there */
void hd_early(int which, int w, int h, int times);
/* they are there for a picture that many times larger. If not, a thread starts to make them, and until then the game's own are drawn */
int hd_ready(int which, int times);
/* when it was last asked for, a number that only goes up; 0: long ago, or it is not there */
unsigned hd_last(int which);
/* those that hd_keep has and were not asked for yet: the game takes its pictures from their files some time before it draws them. In each frame */
void hd_ahead(int times);
/* a sheet is being drawn or read: what is on the screen may still have the game's own */
int hd_busy(void);
/* the new one: ARGB, w * times by h * times. made: a number that changes each time */
typedef struct { unsigned *dots; int w, h, times, made; } HD;
int hd_high(int which, int h);                   /* how high the new one of a picture so high is to be (before times); all are 1024 wide. For who keeps a place for it before it is there */
extern HD hd[HD_SHEETS];                         /* times 0: it has been thrown away, for others to have room */
/* a piece of the game's, from x0, y0 to x1, y1: what to add to have its place in the new one (before times). 0: it is not in it */
int hd_place(int which, float x0, float y0, float x1, float y1, float *dx, float *dy);
int hd_large(int w, int h, unsigned (*dot)(int x, int y));     /* is it one of the last ones? By its size and some of its dots. 1 and which; 0: no */
/* a text of the port's own, over what there is in w x h dots, 0xAARRGGBB: x, its left; base, its base line; cap, how high its capitals are; around, the colour of an edge so wide, or 0.
 * Returns where it ends; with `to` 0, only that */
enum { WRITE_ANTON = 7, WRITE_ARCHIVO, WRITE_OTHER };    /* the last one: letters that who writes brings, in UTF-8 */
extern const char *(*hd_letter)(const char **s);     /* the outline of the letter at *s, which goes on to the next one. Its capitals: hd_other_cap high */
void hd_other(const char *(*letter)(const char **), int cap);
float hd_write(unsigned *to, int w, int h, int font, const char *s, float x, float base, float cap, unsigned ink, unsigned around, float edge);
int hd_letters(int (*is_white)(int x, int y));  /* is this picture the one of the small letters? */

#endif
