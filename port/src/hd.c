/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* hd.c - see hd.h. The game has its signs at 640 x 480, of a few flat colours, and draws them dot by dot. Here each dot is taken apart:
 * how much it has of each of its sign's colours, and of nothing. Those amounts are made larger, smoothly, and each new dot is of the
 * colour that has most there; between two, the edge is one new dot wide. So the letters keep their shape, and have no steps.
 *
 * Of the game there is nothing here but where each sign is and which colours it has. It is made once, in a thread: while it is not
 * ready the game's own are drawn. It is kept in data/hd, a file for each sheet and size, and from then on it is only read. It only changes what is seen: nothing of the match depends on it. */
#include <stdio.h>
#include <stddef.h>
#include <math.h>
#include <pthread.h>
#include <sys/stat.h>
#ifdef _WIN32
#include <direct.h>
#define mkdir(a, b) _mkdir(a)
#endif
#include <stdlib.h>
#include <string.h>
#include "hd.h"
#include "anton.h"
#include "archivo.h"
#include "words.h"
#include "phrases.h"
#include "challenges.h"
#include "titles.h"
#include "thin.h"
#include "letters_at.h"
#include "release.h"

#define WIDE 1024                       /* of the pictures made, before times */
#define INKS 12                         /* at the most, and one more: nothing */
#define AROUND 5                        /* dots looked at, to each side */
#define TAPS (2 * AROUND)
#define APART 2                         /* dots left between two signs */
#define BLACK 0xFF000000
#define ORANGE 0xFFFFB251
#define NAMES { 0xFFFFFFFF, ORANGE, 0xFF3A3A3A, 0xFF6C6C6C, BLACK }
#define TITLE { 0xFFFFFFFF, ORANGE }
/* how a piece is made. SOFT: letters of one ink whose edges go to a paper's colour: how much ink there is, on nothing. BOX: the same with its paper.
 * EDGE: SOFT with an edge of the paper's colour. SEEN: black, more or less, over whatever there is behind. GLOW: white, and around it the inks
 * one after another, a dot each. ROUND: see drawn. DISC: SOFT on a disc of the ink, with its paper.
 * BUTTON: EDGE, and over it the PlayStation's shape if it is there. LIGHT: the dots only say how much there is, of the first ink.
 * PANEL: SOFT, with a black disc at its left with something white in it. LOCAL: any colours, that may be seen through.
 * SQUARE: the outline of each colour, of straight lines; CURVED, of curves */
enum { PLAIN, SOFT, BOX, EDGE, SEEN, GLOW, ROUND, DISC, BUTTON, LIGHT, PANEL, LOCAL, SQUARE, CURVED };
static const struct { short sheet, x, y, w, h; unsigned ink[INKS]; char how; } sign[] = {     /* 0: no more */        /* the tallest first */
    { HD_SIGNS, 296, 584, 216, 152, { 0xFFFFFFF7, 0xFF4A5A5A, 0xFFFF9C00 } }, /* ready?, */
    { HD_SIGNS, 512, 584, 144, 144, { 0xFFFFFFF7, 0xFF4A5A5A } },            /* and what goes behind GO */
    { HD_SIGNS, 0, 616, 296, 128, { 0xFFFFFFF7, 0xFF4A5A5A } },           /* GO */
    { HD_SIGNS, 584, 40, 320, 120, { 0xFFFFFFF7, 0xFF4A5A5A } },          /* K.O. */
    { HD_SIGNS, 904, 40, 120, 96, { 0xFFFFFFFF, 0xFF104ACE } },           /* GREAT!!, GOOD!!, NICE!! */
    { HD_SIGNS, 336, 120, 248, 72, { 0xFFFFFFF7, 0xFF4A5A5A } },          /* DRAW */
    { HD_SIGNS, 0, 264, 560, 64, { 0xFFFFFFFF, 0xFF104ACE } },            /* its number */
    { HD_SIGNS, 656, 584, 280, 64, { 0xFFFFFFF7, 0xFFFF7300 } },          /* DOWN!! */
    { HD_SIGNS, 360, 0, 72, 72, { BLACK }, ROUND },                    /* the disc behind the time */
    { HD_SIGNS, 296, 192, 272, 48, { 0xFFFFFFF7, 0xFF4A5A5A } },          /* YOU LOSE */
    { HD_SIGNS, 584, 160, 232, 48, { 0xFFFFFFF7, 0xFF4A5A5A } },          /* WINNER */
    { HD_SIGNS, 816, 160, 80, 48, { 0xFFFFFFF7, 0xFF296BEF } },           /* P2 */
    { HD_SIGNS, 896, 160, 72, 48, { 0xFFFFFFF7, 0xFFEF315A } },           /* P1 */
    { HD_SIGNS, 576, 208, 304, 48, { 0xFFFFFFF7, 0xFF4A5A5A } },          /* TIME OVER */
    { HD_SIGNS, 560, 256, 240, 48, { 0xFFFFFFF7, 0xFF4A5A5A } },          /* CRUSH!! */
    { HD_SIGNS, 656, 648, 200, 48, { 0xFFFFFFF7, 0xFFFF007B } },          /* STUN!! */
    { HD_SIGNS, 440, 0, 240, 40, { 0xFFFFFFFF } },                    /* the time: of one colour, its edges are of a darker one instead */
    { HD_SIGNS, 360, 80, 216, 40, { 0xFFFFFFF7, 0xFF4A5A5A } },           /* ready? */
    { HD_SIGNS, 800, 256, 160, 40, { 0xFFFFFFF7, 0xFF296BEF } },          /* PERFECT */
    { HD_SIGNS, 688, 0, 120, 32, { 0xFFFFFFF7, 0xFF4A5A5A } },            /* L.FINISH */
    { HD_SIGNS, 816, 0, 128, 32, { 0xFFFFFFF7, 0xFF4A5A5A } },            /* S.FINISH */
    { HD_SIGNS, 888, 208, 120, 32, { 0xFFFFFFFF, 0xFFFF3A84 } },          /* CHANGE */
    { HD_SIGNS, 560, 304, 144, 32, { 0xFFFFFFF7, 0xFF4A5A5A } },          /* SS.FINISH */
    { HD_SIGNS, 704, 304, 208, 32, { 0xFFFFF77B, 0xFF31C59C } },          /* COUNTER!: the PS2 version's begins 64 dots further */
    { HD_SIGNS, 0, 744, 120, 32, { 0xFFDEFFD6, 0xFF315AD6 } },            /* SAVING */
    { HD_SIGNS, 128, 744, 112, 32, { 0xFFFFF77B, 0xFFFF4A00 } },        /* QUICK */
    { HD_SIGNS, 440, 48, 144, 24, { 0xFFFFFFFF } },                   /* the power */
    { HD_SIGNS, 304, 240, 120, 24, { 0xFFFFFFFF, 0xFF104A94, 0xFF9CFF9C } },   /* HIT COMBO */
    /* what the lives, the power and the faces go in: see hud. A little wider than the game's: what is beside them goes on in the next picture */
    { HD_SIGNS, 0, 0, 298, 96, { 0xFFFFFFE7, BLACK }, ROUND }, { HD_SIGNS, 302, 0, 54, 96, { 0xFFFFFFE7, BLACK }, ROUND }, { HD_SIGNS, 0, 104, 298, 96, { 0xFFFFFFE7, BLACK }, ROUND },
    { HD_SIGNS, 0, 205, 210, 51, { 0xFFFFFFE7, BLACK }, ROUND }, { HD_SIGNS, 214, 205, 44, 51, { 0xFFFFFFE7, BLACK }, ROUND }, { HD_SIGNS, 262, 220, 36, 36, { BLACK }, ROUND },
    { HD_SIGNS, 302, 102, 36, 36, { BLACK }, ROUND }, { HD_SIGNS, 302, 142, 36, 34, { BLACK }, ROUND }, { HD_SIGNS, 303, 176, 10, 9, { BLACK }, ROUND }, { HD_SIGNS, 319, 176, 10, 9, { BLACK }, ROUND },
    { HD_SIGNS, 263, 207, 10, 10, { BLACK }, ROUND }, { HD_SIGNS, 279, 207, 10, 10, { BLACK }, ROUND },
    /* white letters with a black edge: one by one, CHALLENGER, SCORE, PRESS START... The cartridge's is larger, with the ranking's titles */
    { HD_LETTERS, 0, 0, 256, 240, { 0xFFFFFFFF, BLACK } },
    { HD_LETTERS, 0, 240, 256, 16, { 0xFFFFFFFF, BLACK } },
    { HD_LETTERS, 0, 384, 104, 16, { 0xFFFFFFFF, BLACK } },            /* (C) SNK PLAYMORE, there */
    /* the PS2 version's main menu: the names with their buttons, one in each 32 lines */
    { HD_NAMES, 0, 32, 256, 32, NAMES },
    { HD_NAMES, 0, 64, 256, 32, NAMES },
    { HD_NAMES, 0, 96, 256, 32, NAMES },
    { HD_NAMES, 0, 128, 256, 32, NAMES },
    { HD_NAMES, 0, 160, 256, 32, NAMES },
    { HD_NAMES, 0, 192, 256, 32, NAMES },
    { HD_NAMES, 0, 224, 256, 32, NAMES },
    { HD_NAMES, 0, 256, 256, 32, NAMES },
    { HD_NAMES, 0, 288, 256, 32, NAMES },
    { HD_NAMES, 0, 320, 256, 32, NAMES },
    { HD_NAMES, 0, 352, 256, 32, NAMES },
    { HD_NAMES, 0, 384, 256, 32, NAMES },
    { HD_NAMES, 0, 416, 256, 32, NAMES },
    { HD_NAMES, 0, 0, 32, 32, NAMES },
    { HD_NAMES, 32, 0, 64, 32, NAMES },
    { HD_NAMES, 96, 0, 64, 32, NAMES },
    { HD_NAMES, 160, 0, 96, 32, NAMES },
    { HD_NAMES, 0, 448, 80, 32, NAMES },
    { HD_NAMES, 80, 448, 80, 32, NAMES },
    { HD_NAMES, 160, 448, 96, 32, NAMES },
    { HD_NAMES, 0, 480, 160, 32, NAMES },
    { HD_NAMES, 160, 480, 96, 32, NAMES },
    { HD_WHEEL, 64, 0, 192, 192, { 0xFFFFFFFF, ORANGE, 0xFFEBEBEB, 0xFF6B6B6B, 0xFF9EE482, 0xFFFBFAEA, 0xFF79D255 } },               /* the wheel, and the bars with each screen's title */
    { HD_LISTS, 0, 32, 256, 32 }, { HD_LISTS, 0, 64, 256, 32 }, { HD_LISTS, 0, 96, 256, 32 }, { HD_LISTS, 0, 128, 256, 32 }, { HD_LISTS, 0, 160, 256, 32 },
    { HD_LISTS, 0, 192, 256, 32 }, { HD_LISTS, 0, 224, 256, 32 }, { HD_LISTS, 0, 256, 256, 32 }, { HD_LISTS, 0, 288, 256, 32 }, { HD_LISTS, 0, 320, 256, 32 },
    { HD_LISTS, 0, 352, 256, 32 }, { HD_LISTS, 0, 0, 32, 32 }, { HD_LISTS, 64, 0, 96, 32 }, { HD_LISTS, 160, 0, 96, 32 },       /* GAME OPTION's and GALLERY's */
    /* GAME OPTION's screens and the ranking's */
    { HD_BATTLE, 0, 0, 256, 32 }, { HD_BATTLE, 0, 32, 256, 32 }, { HD_BATTLE, 0, 64, 256, 32 }, { HD_BATTLE, 0, 96, 256, 32 }, { HD_BATTLE, 0, 128, 256, 32 },
    { HD_BATTLE, 0, 160, 256, 32 }, { HD_BATTLE, 0, 192, 256, 32 }, { HD_BATTLE, 0, 224, 256, 32 }, { HD_BATTLE, 0, 256, 256, 32 }, { HD_BATTLE, 0, 288, 256, 32 },
    { HD_BATTLE, 0, 320, 256, 32 }, { HD_BATTLE, 0, 352, 256, 32 }, { HD_BATTLE, 0, 384, 256, 32 }, { HD_BATTLE, 0, 416, 256, 32 }, { HD_BATTLE, 0, 448, 256, 32 },
    { HD_BATTLE, 0, 480, 512, 32 }, { HD_SCREEN, 0, 0, 256, 32 }, { HD_SCREEN, 0, 32, 256, 32 }, { HD_SCREEN, 0, 64, 256, 32 }, { HD_SCREEN, 0, 96, 256, 32 },
    { HD_SCREEN, 0, 128, 256, 32 }, { HD_SCREEN, 0, 160, 256, 32 }, { HD_SCREEN, 0, 192, 256, 32 }, { HD_SCREEN, 0, 224, 256, 32 }, { HD_SCREEN, 0, 256, 256, 32 },
    { HD_SCREEN, 0, 288, 256, 32 }, { HD_SCREEN, 0, 320, 256, 32 }, { HD_SCREEN, 0, 352, 256, 32 }, { HD_SCREEN, 0, 384, 256, 32 }, { HD_SCREEN, 0, 416, 256, 32 },
    { HD_SCREEN, 0, 448, 256, 32 }, { HD_SCREEN, 0, 480, 512, 32 }, { HD_KEYS, 0, 0, 256, 32 }, { HD_KEYS, 0, 32, 256, 32 }, { HD_KEYS, 0, 64, 256, 32 },
    { HD_KEYS, 0, 96, 256, 32 }, { HD_KEYS, 0, 128, 256, 32 }, { HD_KEYS, 0, 160, 256, 32 }, { HD_KEYS, 0, 192, 256, 32 }, { HD_KEYS, 0, 224, 256, 32 },
    { HD_KEYS, 0, 256, 256, 32 }, { HD_KEYS, 0, 288, 256, 32 }, { HD_KEYS, 0, 320, 256, 32 }, { HD_KEYS, 0, 352, 256, 32 }, { HD_KEYS, 0, 384, 256, 32 },
    { HD_KEYS, 0, 416, 256, 32 }, { HD_KEYS, 0, 448, 32, 32 }, { HD_KEYS, 32, 448, 32, 32 }, { HD_KEYS, 64, 448, 32, 32 }, { HD_KEYS, 96, 448, 32, 32 }, { HD_KEYS, 128, 448, 32, 32 }, { HD_KEYS, 160, 448, 32, 32 }, { HD_KEYS, 192, 448, 32, 32 }, { HD_KEYS, 224, 448, 32, 32 }, { HD_KEYS, 0, 480, 256, 32 }, { HD_RANKLIST, 0, 0, 256, 32 }, { HD_RANKLIST, 0, 32, 256, 32 }, { HD_RANKLIST, 0, 64, 256, 32 },
    { HD_RANKLIST, 0, 96, 256, 32 }, { HD_RANKLIST, 0, 128, 256, 32 }, { HD_RANKLIST, 0, 160, 256, 32 }, { HD_RANKLIST, 0, 192, 256, 32 }, { HD_RANKLIST, 0, 304, 256, 16 },
    { HD_RESULTS, 0, 320, 256, 80, { BLACK, 0xFFFFFFFF }, SOFT }, { HD_RESULTS, 0, 448, 128, 64 }, { HD_RESULTS, 0, 400, 256, 48, { BLACK, 0xFFFFFFFF }, SOFT }, { HD_RESULTS, 0, 0, 128, 32 }, { HD_RESULTS, 0, 32, 128, 32 }, { HD_RESULTS, 184, 192, 72, 32 }, { HD_RESULTS, 184, 224, 72, 32 },
    { HD_RESULTS, 0, 256, 256, 32 }, { HD_RESULTS, 0, 288, 256, 32 }, { HD_RESULTS, 128, 448, 128, 32 }, { HD_RESULTS, 128, 480, 128, 32 },
    { HD_CSET, 0, 32, 256, 64 }, { HD_CSET, 0, 96, 64, 64 }, { HD_CSET, 32, 0, 96, 32 }, { HD_CSET, 128, 0, 96, 32 }, { HD_CSET, 64, 128, 64, 32, { 0 }, SQUARE }, { HD_CSET, 224, 16, 32, 16, { 0 }, SQUARE }, { HD_EDIT, 0, 0, 512, 64 }, { HD_EDIT, 128, 64, 96, 32 }, { HD_EDIT, 0, 64, 32, 32 }, { HD_CSET, 64, 96, 96, 32 }, { HD_CSET, 160, 96, 96, 32 },
/* PRACTICE's menu */
    { HD_PRACTICE, 0, 0, 256, 32 }, { HD_PRACTICE, 0, 32, 256, 32 }, { HD_PRACTICE, 0, 64, 256, 32 }, { HD_PRACTICE, 0, 96, 256, 32 }, { HD_PRACTICE, 0, 128, 256, 32 }, { HD_PRACTICE, 0, 160, 256, 32 }, { HD_PRACTICE, 0, 192, 256, 32 }, { HD_PRACTICE, 0, 224, 256, 32 }, { HD_PRACTICE, 0, 256, 200, 32 }, { HD_PRACTICE, 0, 288, 194, 32 }, { HD_PRACTICE, 0, 320, 194, 32 }, { HD_PRACTICE, 0, 352, 96, 32 }, { HD_PRACTICE, 0, 384, 96, 32 }, { HD_PRACTICE, 96, 384, 98, 32 }, { HD_PRACTICE, 0, 416, 224, 32 }, { HD_PRACTICE, 0, 448, 224, 32 }, { HD_PRACTICE, 0, 480, 224, 32 }, { HD_PRACTICE, 224, 256, 32, 256 },
    /* PRACTICE's command screen, and the square letters that the pauses and the ranking have too */
    { HD_COMMAND, 0, 0, 32, 32 }, { HD_COMMAND, 32, 0, 64, 32, { 0 }, SQUARE }, { HD_COMMAND, 96, 0, 32, 32, { 0 }, SQUARE }, { HD_COMMAND, 128, 0, 64, 32, { 0 }, SQUARE }, { HD_COMMAND, 192, 0, 32, 32, { 0 }, SQUARE },
    { HD_COMMAND, 224, 0, 32, 32, { 0 }, SQUARE }, { HD_COMMAND, 0, 32, 32, 32, { 0 }, SQUARE }, { HD_COMMAND, 32, 32, 32, 32, { 0 }, SQUARE }, { HD_COMMAND, 64, 32, 32, 32, { 0 }, SQUARE }, { HD_COMMAND, 96, 32, 32, 32, { 0 }, SQUARE },
    { HD_COMMAND, 128, 32, 32, 32, { 0 }, SQUARE }, { HD_COMMAND, 160, 32, 32, 32, { 0 }, SQUARE }, { HD_COMMAND, 192, 32, 32, 32, { 0 }, SQUARE }, { HD_COMMAND, 224, 32, 32, 32, { 0 }, SQUARE }, { HD_COMMAND, 0, 64, 32, 32, { 0 }, SQUARE },
    { HD_COMMAND, 32, 64, 32, 32, { 0 }, SQUARE }, { HD_COMMAND, 64, 64, 32, 32, { 0 }, SQUARE }, { HD_COMMAND, 96, 64, 32, 32, { 0 }, SQUARE }, { HD_COMMAND, 128, 64, 32, 32, { 0 }, SQUARE }, { HD_COMMAND, 160, 64, 32, 32, { 0 }, SQUARE },
    { HD_COMMAND, 192, 64, 64, 32, { 0 }, SQUARE }, { HD_COMMAND, 0, 96, 32, 32, { 0 }, SQUARE }, { HD_COMMAND, 32, 96, 32, 32, { 0 }, SQUARE }, { HD_COMMAND, 64, 96, 32, 32, { 0 }, SQUARE }, { HD_COMMAND, 96, 96, 32, 32, { 0 }, SQUARE },
    { HD_COMMAND, 128, 96, 32, 32, { 0 }, SQUARE }, { HD_COMMAND, 160, 96, 32, 32, { 0 }, SQUARE }, { HD_COMMAND, 192, 96, 64, 32, { 0 }, SQUARE }, { HD_COMMAND, 160, 240, 96, 32 }, { HD_COMMAND, 0, 272, 128, 32 },
    { HD_COMMAND, 160, 272, 96, 32 }, { HD_COMMAND, 0, 240, 32, 32 }, { HD_COMMAND, 32, 240, 96, 32, { 0 }, SQUARE }, { HD_COMMAND, 128, 240, 32, 32, { 0 }, SQUARE }, { HD_COMMAND, 128, 272, 32, 16, { 0 }, SQUARE },
    { HD_COMMAND, 128, 288, 32, 16, { 0 }, LOCAL }, { HD_COMMAND, 0, 304, 256, 16 }, { HD_COMMAND, 0, 128, 16, 16, { 0 }, SQUARE }, { HD_COMMAND, 16, 128, 16, 16, { 0 }, SQUARE }, { HD_COMMAND, 32, 128, 16, 16, { 0 }, SQUARE },
    { HD_COMMAND, 48, 128, 16, 16, { 0 }, SQUARE }, { HD_COMMAND, 64, 128, 16, 16, { 0 }, SQUARE }, { HD_COMMAND, 80, 128, 16, 16, { 0 }, SQUARE }, { HD_COMMAND, 96, 128, 16, 16, { 0 }, SQUARE }, { HD_COMMAND, 112, 128, 16, 16, { 0 }, SQUARE },
    { HD_COMMAND, 128, 128, 16, 16, { 0 }, SQUARE }, { HD_COMMAND, 144, 128, 16, 16, { 0 }, SQUARE }, { HD_COMMAND, 160, 128, 16, 16, { 0 }, SQUARE }, { HD_COMMAND, 176, 128, 16, 16, { 0 }, SQUARE }, { HD_COMMAND, 192, 128, 16, 16, { 0 }, SQUARE },
    { HD_COMMAND, 208, 128, 16, 16, { 0 }, SQUARE }, { HD_COMMAND, 224, 128, 16, 16, { 0 }, SQUARE }, { HD_COMMAND, 240, 128, 16, 16, { 0 }, SQUARE }, { HD_COMMAND, 0, 320, 256, 16, { 0 }, SQUARE }, { HD_COMMAND, 0, 336, 256, 16, { 0 }, SQUARE },
    { HD_COMMAND, 0, 352, 256, 16, { 0 }, SQUARE }, { HD_COMMAND, 0, 368, 256, 16, { 0 }, SQUARE }, { HD_COMMAND, 0, 384, 256, 16, { 0 }, SQUARE }, { HD_COMMAND, 0, 400, 256, 16, { 0 }, SQUARE }, { HD_COMMAND, 0, 416, 256, 16, { 0 }, SQUARE },
    { HD_COMMAND, 0, 432, 256, 16, { 0 }, SQUARE }, { HD_COMMAND, 0, 448, 256, 16, { 0 }, SQUARE }, { HD_COMMAND, 0, 464, 256, 16, { 0 }, SQUARE }, { HD_COMMAND, 0, 480, 256, 16, { 0 }, SQUARE }, { HD_COMMAND, 0, 496, 256, 16, { 0 }, SQUARE },
    { HD_RANKLIST, 0, 320, 256, 16, { 0 }, SQUARE }, { HD_RANKLIST, 0, 336, 256, 16, { 0 }, SQUARE }, { HD_RANKLIST, 0, 352, 256, 16, { 0 }, SQUARE }, { HD_RANKLIST, 0, 368, 256, 16, { 0 }, SQUARE }, { HD_RANKLIST, 0, 384, 256, 16, { 0 }, SQUARE }, { HD_RANKLIST, 0, 400, 256, 16, { 0 }, SQUARE }, { HD_RANKLIST, 0, 416, 256, 16, { 0 }, SQUARE }, { HD_RANKLIST, 0, 432, 256, 16, { 0 }, SQUARE }, { HD_RANKLIST, 0, 448, 256, 16, { 0 }, SQUARE }, { HD_RANKLIST, 0, 464, 256, 16, { 0 }, SQUARE }, { HD_RANKLIST, 0, 480, 256, 16, { 0 }, SQUARE }, { HD_RANKLIST, 0, 496, 256, 16, { 0 }, SQUARE },
    { HD_PRACTICE, 96, 352, 96, 32, { 0 }, SQUARE },
    { HD_CSET, 0, 176, 256, 16, { 0 }, SQUARE }, { HD_CSET, 0, 192, 256, 16, { 0 }, SQUARE }, { HD_CSET, 0, 208, 256, 16, { 0 }, SQUARE }, { HD_CSET, 0, 224, 256, 16, { 0 }, SQUARE }, { HD_CSET, 0, 240, 256, 16, { 0 }, SQUARE }, { HD_CSET, 0, 256, 256, 16, { 0 }, SQUARE }, { HD_CSET, 0, 288, 256, 64, { 0 }, SQUARE }, { HD_CSET, 0, 352, 256, 16, { 0 }, SQUARE }, { HD_CSET, 0, 368, 256, 16, { 0 }, SQUARE }, { HD_CSET, 0, 384, 256, 16, { 0 }, SQUARE }, { HD_CSET, 0, 400, 256, 16, { 0 }, SQUARE },
    /* GALLERY's; and what the buttons do there, that is in the sheet of the results */
    { HD_GALLERY, 0, 0, 32, 32 }, { HD_GALLERY, 64, 0, 96, 32 }, { HD_GALLERY, 160, 0, 96, 32 }, { HD_GALLERY, 64, 32, 64, 32 }, { HD_GALLERY, 128, 32, 64, 32 },
    { HD_GALLERY, 0, 32, 64, 32 }, { HD_GALLERY, 0, 64, 64, 32 }, { HD_GALLERY, 64, 64, 64, 32 }, { HD_GALLERY, 0, 96, 64, 32 }, { HD_GALLERY, 127, 96, 129, 32 }, { HD_GALLERY, 0, 128, 256, 32 },
    { HD_GALLERY, 0, 160, 256, 32 }, { HD_GALLERY, 0, 192, 256, 32 }, { HD_GALLERY, 0, 224, 128, 32 }, { HD_GALLERY, 0, 256, 128, 32 }, { HD_GALLERY, 128, 224, 64, 64 },
    { HD_GALLERY, 192, 224, 64, 64, { 0 }, CURVED }, { HD_GALLERY, 128, 288, 128, 64 }, { HD_GALLERY, 128, 352, 128, 64, { 0 }, CURVED }, { HD_GALLERY, 0, 288, 128, 64 }, { HD_GALLERY, 0, 352, 128, 64 },
    { HD_GALLERY, 0, 416, 128, 64 },
    { HD_RESULTS, 128, 0, 64, 32 }, { HD_RESULTS, 128, 32, 64, 32 }, { HD_RESULTS, 0, 64, 32, 32 }, { HD_RESULTS, 64, 64, 192, 64 }, { HD_RESULTS, 0, 128, 256, 64 }, { HD_RESULTS, 0, 192, 256, 64 },
    /* CHALLENGE's: the title is in two pieces */
    { HD_CHALLENGE, 0, 32, 256, 64 }, { HD_CHALLENGE, 0, 96, 96, 64 }, { HD_CHALLENGE, 64, 0, 96, 32 }, { HD_CHALLENGE, 160, 0, 96, 32 }, { HD_CHALLENGE, 0, 0, 32, 32 }, { HD_CHALLENGE, 128, 96, 128, 32 },
    { HD_CHALLENGE, 96, 128, 32, 32 }, { HD_CHALLENGE, 96, 160, 32, 32 }, { HD_CHALLENGE, 144, 144, 32, 32 }, { HD_CHALLENGE, 192, 128, 64, 64 }, { HD_CHALLENGE, 0, 192, 256, 32 }, { HD_CHALLENGE, 0, 224, 256, 32 },
    { HD_CHALLENGE, 0, 256, 256, 32 }, { HD_CHALLENGE, 0, 288, 256, 32 }, { HD_CHALLENGE, 0, 320, 256, 32 }, { HD_CHALLENGE, 0, 448, 256, 64 },
    { HD_BLANK, 32, 0, 192, 512 }, { HD_BACK, 32, 0, 192, 512 }, { HD_CARD, 32, 0, 192, 512 }, { HD_DONE, 0, 0, 256, 512 },
    TITLE_PIECES
    { HD_CSET, 128, 128, 128, 32 }, { HD_CSET, 0, 160, 256, 16 }, { HD_CSET, 0, 272, 256, 16 }, { HD_FACES, 0, 416, 256, 32 }, { HD_FACES, 0, 448, 256, 32 }, { HD_FACES, 0, 480, 256, 32 },
    { HD_WHEEL, 0, 0, 64, 32, { BLACK } },
    { HD_WHEEL, 0, 32, 64, 64, TITLE },
    { HD_WHEEL, 0, 96, 64, 64, TITLE },
    { HD_WHEEL, 0, 160, 64, 32, TITLE },
    { HD_WHEEL, 0, 192, 224, 64, TITLE },
    { HD_WHEEL, 0, 256, 224, 64, TITLE },
    { HD_WHEEL, 0, 320, 224, 64, TITLE },
    { HD_WHEEL, 0, 384, 224, 64, TITLE },
    { HD_WHEEL, 0, 448, 224, 64, TITLE },
    { HD_RING, 0, 0, 256, 256, { ORANGE, 0xFFFFFFFF } },   /* what turns around the wheel */
    { HD_BONES, 0, 0, 256, 256, { 0xFFFFFFFF } },           /* the drawing behind: only how much there is of it */
    { HD_COMPLETE, 500, 438, 100, 20, { 0xFFFFFFFF, 0xFF7EB182 } },
#define WHITE 0xFFFFFFFF
#define GREY 0xFF626262
    { HD_SELECT, 0, 0, 376, 376, { 0xFFF65A73, WHITE }, ROUND }, { HD_SELECT, 376, 0, 376, 376, { 0xFF5A8BFF, WHITE }, ROUND },      /* PLAYER ONE PLEASE SELECT */
    { HD_SELECT, 0, 392, 960, 144, { WHITE, BLACK }, SOFT }, { HD_SELECT, 0, 784, 960, 24, { WHITE, BLACK }, SOFT }, { HD_SELECT, 832, 760, 128, 24, { WHITE, BLACK }, SOFT }, { HD_SELECT, 752, 112, 272, 96, { WHITE, BLACK }, SOFT },   /* the names */
    { HD_SELECT, 760, 0, 40, 40, { BLACK }, ROUND }, { HD_SELECT, 808, 0, 40, 40, { BLACK }, ROUND }, { HD_SELECT, 856, 0, 40, 40, { BLACK }, ROUND },
    { HD_SELECT, 752, 48, 272, 40, { BLACK }, ROUND }, { HD_SELECT, 904, 0, 120, 16, { 0xFF101010, WHITE }, BOX }, { HD_SELECT, 904, 16, 120, 16, { BLACK, WHITE }, BOX },
    { HD_SELECT, 0, 376, 504, 16, { 0xFF101010, WHITE }, BOX },
    { HD_ROUND + 0, 0, 0, 64, 64, { 0xFFFF77AA }, ROUND }, { HD_ROUND + 1, 0, 0, 64, 64, { 0xFF77AAFF }, ROUND }, { HD_ROUND + 2, 0, 0, 64, 64, { 0xFFFF0066 }, ROUND },
    { HD_ROUND + 3, 0, 0, 64, 64, { 0xFFFF88BB }, ROUND }, { HD_ROUND + 4, 0, 0, 64, 64, { 0xFF3300FF }, ROUND }, { HD_ROUND + 5, 0, 0, 64, 64, { 0xFF7799FF }, ROUND },
    { HD_SELECT, 752, 88, 16, 16, { BLACK, WHITE }, ROUND },      /* more at the side */
    { HD_ORDER, 0, 664, 176, 360, { 0xFFFFA4B4, WHITE }, DISC }, { HD_ORDER, 176, 664, 176, 360, { 0xFFA4C5FF, WHITE }, DISC },         /* 1 and 2 */
    { HD_ORDER, 0, 0, 200, 200, { 0xFFEEEEE6 }, ROUND },
    { HD_ORDER, 0, 208, 144, 144, { BLACK }, ROUND }, { HD_ORDER, 152, 208, 144, 144, { BLACK }, ROUND }, { HD_ORDER, 304, 208, 144, 144, { BLACK }, ROUND },
    { HD_ORDER, 456, 208, 144, 144, { BLACK }, ROUND }, { HD_ORDER, 608, 208, 144, 144, { BLACK }, ROUND }, { HD_ORDER, 760, 208, 144, 144, { BLACK }, ROUND },
    { HD_ORDER, 0, 360, 144, 144, { WHITE }, ROUND }, { HD_ORDER, 152, 360, 144, 144, { 0xFFFF4A6A }, ROUND }, { HD_ORDER, 304, 360, 144, 144, { 0xFF4A73FF }, ROUND },
    { HD_ORDER, 456, 360, 144, 144, { 0xFF00FFAC }, ROUND }, { HD_ORDER, 608, 360, 144, 144, { 0xFFFF9C20 }, ROUND }, { HD_ORDER, 760, 360, 144, 144, { BLACK }, ROUND },
    { HD_ORDER, 0, 512, 144, 144, { BLACK }, ROUND },
    { HD_ORDER, 152, 512, 144, 144, { WHITE, BLACK }, BUTTON }, { HD_ORDER, 304, 512, 144, 144, { WHITE, BLACK }, BUTTON }, { HD_ORDER, 456, 512, 144, 144, { WHITE, BLACK }, BUTTON },  /* which button */
    { HD_ORDER, 360, 664, 584, 136, { 0xFF00F6FF, 0xFF10A47B, 0xFF206241, 0xFF294139, 0xFF313931 }, GLOW },                  /* LEADER SELECT */
    { HD_ORDER, 360, 800, 560, 136, { 0xFFFFB400, 0xFFAC8310, 0xFF625220, 0xFF414129, 0xFF313131 }, GLOW },                  /* ORDER SELECT */
    { HD_ORDER, 528, 64, 392, 128, { BLACK }, SEEN }, { HD_ORDER, 544, 32, 376, 24, { BLACK }, SEEN }, { HD_ORDER, 576, 0, 344, 24, { BLACK }, SEEN },      /* what each button is for */
    { HD_ORDER, 208, 48, 96, 80, { 0xFF5A5A5A, WHITE }, SOFT }, { HD_ORDER, 208, 0, 160, 16, { 0xFF737373, 0xFFEEEEE6 }, SOFT }, { HD_ORDER, 208, 24, 72, 16, { 0xFF737373, 0xFFEEEEE6 }, SOFT },
    { HD_ORDER, 376, 0, 192, 24, { GREY, WHITE }, SOFT }, { HD_ORDER, 288, 32, 248, 16, { 0xFF9C9C9C, WHITE }, SOFT }, { HD_ORDER, 312, 56, 208, 24, { GREY, WHITE }, SOFT },
    { HD_ORDER, 312, 88, 184, 8, { 0xFF9C9C9C, WHITE }, SOFT }, { HD_ORDER, 312, 104, 40, 24, { GREY, WHITE }, SOFT }, { HD_ORDER, 360, 104, 40, 24, { GREY, WHITE }, SOFT },
    { HD_ORDER, 408, 104, 112, 24, { GREY, WHITE }, SOFT }, { HD_ORDER, 208, 136, 112, 16, { 0xFF737373, 0xFFEEEEE6 }, SOFT }, { HD_ORDER, 328, 136, 56, 8, { 0xFF9C9C9C, WHITE }, SOFT },
    { HD_ORDER, 208, 160, 24, 24, { 0xFF7B7B7B }, ROUND }, { HD_ORDER, 272, 152, 56, 56, { WHITE, BLACK }, EDGE }, { HD_ORDER, 336, 152, 64, 56, { WHITE, BLACK }, EDGE }, { HD_ORDER, 408, 152, 64, 56, { WHITE, BLACK }, EDGE },
    { HD_SIGNS, 0, 808, 640, 160, { 0xFFFFA4FF, 0xFFFFA4FF, 0xFFD531E6, 0xFFA420AC, 0xFF73187B, 0xFF52105A, 0xFF390841, 0xFF290829, 0xFF180018, 0xFF100010, 0xFF080008, BLACK }, GLOW },     /* DREAMCANCEL */
    { HD_SIGNS, 352, 744, 344, 64, { 0xFFC8F8FF, 0xFF82D7D7, 0xFF3C9189, 0xFF24554D, 0xFF1C3431, 0xFF182020, 0xFF181818 }, GLOW },                          /* SUPERCANCEL */
    { HD_WIN, 0, 184, 936, 160, { WHITE, BLACK }, EDGE }, { HD_WIN, 32, 0, 152, 104, { WHITE, 0xFF313131 }, EDGE },                             /* the names, winner */
    { HD_WIN, 208, 56, 592, 64, { WHITE, BLACK }, EDGE }, { HD_WIN, 208, 0, 400, 48, { WHITE, BLACK }, EDGE }, { HD_WIN, 616, 0, 152, 48, { WHITE, BLACK }, EDGE },
    { HD_WIN, 808, 56, 136, 32, { WHITE, BLACK }, EDGE }, { HD_WIN, 776, 24, 136, 24, { WHITE, BLACK }, EDGE }, { HD_WIN, 808, 88, 128, 24, { WHITE, BLACK }, EDGE },
    { HD_WIN, 776, 0, 96, 24, { WHITE, BLACK }, EDGE }, { HD_WIN, 880, 0, 104, 24, { WHITE, BLACK }, EDGE }, { HD_WIN, 16, 112, 160, 24, { WHITE, BLACK }, EDGE },
    { HD_WIN, 16, 144, 176, 24, { 0xFF10FF00, 0xFF292929 }, BOX },
    { HD_TIME, 0, 0, 128, 64, { 0xFFFFFFEE }, LIGHT }, { HD_TIME, 0, 64, 128, 64, { WHITE }, ROUND }, { HD_CLOCK, 0, 0, 128, 128, { 0xFFFFFFEE }, ROUND }, { HD_HAND, 0, 0, 128, 128, { WHITE }, ROUND },
    { HD_CONTINUE, 0, 0, 480, 112, { 0xFF4A4A4A, WHITE }, SOFT }, { HD_CONTINUE, 0, 112, 320, 112, { 0xFF4A4A4A, WHITE }, SOFT }, { HD_CONTINUE, 320, 112, 56, 56, { 0xFF313131 }, ROUND },
    { HD_CONTINUE, 0, 224, 240, 40, { 0xFF181818, WHITE }, SOFT }, { HD_MASK, 0, 0, 64, 64, { 0xFF333333 }, ROUND },
    { HD_SERVICE, 0, 48, 256, 64, { BLACK, WHITE }, PANEL }, { HD_SERVICE, 256, 48, 256, 64, { BLACK, WHITE }, PANEL }, { HD_SERVICE, 0, 112, 256, 64, { BLACK, WHITE }, PANEL }, { HD_SERVICE, 256, 112, 256, 64, { BLACK, WHITE }, PANEL }, { HD_SERVICE, 0, 176, 256, 64, { BLACK, WHITE }, PANEL }, { HD_SERVICE, 256, 176, 256, 64, { BLACK, WHITE }, PANEL }, { HD_SERVICE, 0, 240, 256, 64, { BLACK, WHITE }, PANEL }, { HD_SERVICE, 256, 240, 256, 64, { BLACK, WHITE }, PANEL }, { HD_SERVICE, 0, 336, 256, 64, { BLACK, WHITE }, PANEL }, { HD_SERVICE, 256, 336, 256, 64, { BLACK, WHITE }, PANEL }, { HD_SERVICE, 0, 400, 256, 64, { BLACK, WHITE }, PANEL }, { HD_SERVICE, 256, 400, 256, 64, { BLACK, WHITE }, PANEL },
    { HD_SERVICE, 0, 0, 224, 40, { BLACK, WHITE }, SOFT }, { HD_SERVICE, 232, 0, 168, 40, { BLACK, WHITE }, SOFT }, { HD_SERVICE, 408, 0, 72, 16, { BLACK, WHITE }, SOFT }, { HD_SERVICE, 0, 304, 160, 24, { BLACK, WHITE }, SOFT },
    { HD_OVER, 0, 0, 120, 96, { BLACK, WHITE }, BOX }, { HD_OVER, 0, 0, 128, 40, { BLACK, WHITE }, BOX },
    { HD_RANK, 72, 160, 408, 16, { BLACK, WHITE }, SOFT }, { HD_RANK, 72, 176, 72, 16, { BLACK, WHITE }, SOFT }, { HD_RANK, 0, 200, 344, 40, { BLACK, WHITE }, SOFT }, { HD_RANK, 0, 240, 256, 40, { BLACK, WHITE }, SOFT },
    { HD_RANK, 0, 160, 40, 40, { BLACK }, ROUND }, { HD_RANKS, 0, 0, 256, 256, { BLACK, WHITE }, SOFT },
    { HD_COMES, 0, 184, 200, 200, { 0xFF00FF88 }, ROUND }, { HD_COMES, 0, 0, 264, 64, { BLACK }, LOCAL }, { HD_COMES, 0, 64, 32, 56, { BLACK }, LOCAL }, { HD_COMES, 0, 120, 368, 64, { BLACK }, LOCAL },
    { HD_NEXT, 0, 0, 512, 256, { WHITE }, LOCAL }, { HD_NEXT, 0, 256, 512, 256, { WHITE }, LOCAL }, { HD_HOW, 0, 0, 1024, 960, { WHITE }, LOCAL }, { HD_PHRASES, 0, 0, 1024, 72, { WHITE, BLACK } }, { HD_NARROW, 0, 0, 1024, 48, { WHITE, BLACK } } };
/* the first ink is the one on top, for those drawn by their outlines */
#define SIGNS (int)(sizeof sign / sizeof *sign)
#define ROOM (40 << 20)                 /* dots kept, of all of them: from there on the one not used for longest goes */
#define MOST 4                          /* times: from there on the card makes it larger */
#define LETTERS_SUM 0x8bde562af24f6cf9ull
#define EMPTY 0xFF8C9C9C                  /* what fills the sheet where there is nothing */

static struct { short x, y; } place[SIGNS];
static struct { unsigned *dots; int w, h, wanted, ahead; unsigned used; unsigned long long sum; } sheet[HD_SHEETS];      /* the game's; wanted: the times it was asked for; used: when, last */
static unsigned asked;
static int kept_n;
static int working;                     /* a thread is at one of them, and 1 */
static unsigned *new_dots;
static int new_h, done;                 /* set by the thread, the last thing */
HD hd[HD_SHEETS];

/* in rows, as they come */
static int arrange(int which)
{
    int i, x = 0, y = 0, row = 0;

    for (i = 0; i < SIGNS; i++) {
        if (sign[i].sheet != which || sign[i].y + sign[i].h > sheet[which].h) continue;
        if (x + sign[i].w > WIDE) x = 0, y += row + APART, row = 0;
        place[i].x = x; place[i].y = y;
        x += sign[i].w + APART;
        if (sign[i].h > row) row = sign[i].h;
    }
    return y + row;
}

int hd_high(int which, int h)
{
    int i, x = 0, y = 0, row = 0;

    for (i = 0; i < SIGNS; i++) {                       /* as arrange */
        if (sign[i].sheet != which || sign[i].y + sign[i].h > h) continue;
        if (x + sign[i].w > WIDE) x = 0, y += row + APART, row = 0;
        x += sign[i].w + APART;
        if (sign[i].h > row) row = sign[i].h;
    }
    return y + row;
}

/* the weight of a dot at a distance: a cubic between the dots, of what each has with some of its neighbours */
static float cubic(float d)
{
    d = fabsf(d);
    return d < 1 ? (1.5f * d - 2.5f) * d * d + 1 : d < 2 ? ((-0.5f * d + 2.5f) * d - 4) * d + 2 : 0;
}

static void weights(float *w, int times, float width)          /* for each place in a dot, those of the TAPS around it */
{
    float g[4], sum;
    int i, k, j;

    for (i = 0; i < 4; i++) g[i] = width > 0 ? expf(-i * i / (2 * width * width)) : i == 0;
    sum = g[0] + 2 * (g[1] + g[2] + g[3]);
    for (i = 0; i < times; i++)
        for (k = 0; k < TAPS; k++) {
            float d = (i + 0.5f) / times - 0.5f - (k - AROUND + 1), all = 0;
            for (j = -3; j <= 3; j++) all += g[j < 0 ? -j : j] / sum * cubic(d - j);
            w[i * TAPS + k] = all;
        }
}

static int make(int n, int times)
{
    int w = sign[n].w, h = sign[n].h, inks = 0, x, y, i, j, k, W = w + TAPS, H = h + TAPS;
    const unsigned *from_sheet = sheet[sign[n].sheet].dots;
    int wide = sheet[sign[n].sheet].w;
    int small = sign[n].sheet == HD_LETTERS, goes_on = sign[n].sheet >= HD_NAMES;
    float ink[INKS][3], *have, *row, inner[8 * TAPS], outer[8 * TAPS], near[INKS] = { 0 }, slope;

    while (inks < INKS && sign[n].ink[inks]) {
        for (k = 0; k < 3; k++) ink[inks][k] = sign[n].ink[inks] >> (16 - 8 * k) & 255;
        inks++;
    }
    have = calloc((inks + 1) * W * H, sizeof *have);
    row = malloc((inks + 1) * W * sizeof *row);
    if (!have || !row) { free(have); free(row); return 0; }
    weights(inner, times, small ? 0.3f : 0.45f);       /* the game's letters have their edges smooth already, */
    weights(outer, times, inks > 1 ? 1.35f : 0.45f);        /* but not where the sign ends: a dot is there or it is not */
    slope = inks > 1 ? 3.0f : 1.4f;
    for (y = 0; y < H; y++) for (x = 0; x < W; x++) {
        int sx = x - AROUND, sy = y - AROUND, out = sx < 0 || sy < 0 || sx >= w || sy >= h, near_by = ~0;
        unsigned c;
        float *to = have + y * W + x, best = 1e9f, part = 0;
        int a = 0, b = 0;
        if (out && goes_on) {                   /* its neighbour on the screen is not the one in the sheet */
            sx = sx < 0 ? 0 : sx >= w ? w - 1 : sx; sy = sy < 0 ? 0 : sy >= h ? h - 1 : sy;
            out = 0;
        }
        c = out ? 0 : from_sheet[(sign[n].y + sy) * wide + sign[n].x + sx];
        if (!c || (sign[n].sheet == HD_SIGNS && c == EMPTY)) { to[inks * W * H] = 1; continue; }
        if (inks == 1) {
            part = ((c >> 16 & 255) + (c >> 8 & 255) + (c & 255)) / 765.0f;
            if (sign[n].sheet == HD_SIGNS) part = part * 1.7f - 0.7f;
            to[0] = part < 0 ? 0 : part;
            to[W * H] = 1 - to[0];
            continue;
        }
        if (inks > 3) {                         /* with many, a mix of two may look as a third: only those that are there, whole, within two dots */
            int p, q;
            for (near_by = 0, q = sy - 2; q <= sy + 2; q++) for (p = sx - 2; p <= sx + 2; p++) {
                unsigned o = q < 0 || p < 0 || q >= h || p >= w ? 0 : from_sheet[(sign[n].y + q) * wide + sign[n].x + p];
                for (i = 0; o && i < inks; i++) {
                    int d = 0, e;
                    for (k = 0; k < 3; k++) e = (int)(o >> (16 - 8 * k) & 255) - (int)ink[i][k], d += e * e;
                    if (d < 60) near_by |= 1 << i;
                }
            }
            if (!(near_by & (near_by - 1))) near_by = near_by ? near_by | near_by << 1 | near_by >> 1 : ~0;
        }
        for (i = 0; i < inks; i++) for (j = i + 1; j < inks; j++) {      /* the mix of two of the colours nearest to it */
            float up = 0, down = 0, t, off = 0;
            if (!(near_by >> i & 1) || !(near_by >> j & 1)) continue;
            for (k = 0; k < 3; k++) {
                float d = ink[j][k] - ink[i][k];
                up += ((int)(c >> (16 - 8 * k) & 255) - ink[i][k]) * d; down += d * d;
            }
            t = down ? up / down : 0;
            t = t < 0 ? 0 : t > 1 ? 1 : t;
            for (k = 0; k < 3; k++) {
                float d = ink[i][k] + t * (ink[j][k] - ink[i][k]) - (int)(c >> (16 - 8 * k) & 255);
                off += d * d;
            }
            if (off < best) best = off, a = i, b = j, part = t;
        }
        to[a * W * H] += 1 - part;
        to[b * W * H] += part;
    }
    for (j = 0; inks > 1 && j < 3; j++)         /* the colours go on a little where there is nothing, for the edge to have them */
        for (y = 1; y < H - 1; y++) for (x = 1; x < W - 1; x++) {
            float *to = have + y * W + x, all = 0;
            for (i = 0; i < inks; i++) all += to[i * W * H];
            if (all > 0) continue;
            for (i = 0; i < inks; i++) for (k = 0; k < 4; k++) {
                float v = to[i * W * H + (k == 0 ? -1 : k == 1 ? 1 : k == 2 ? -W : W)];
                if (v > 0) near[i] += v, all += v;
            }
            for (i = 0; i < inks; i++) { if (all > 0) to[i * W * H] = near[i] / all; near[i] = 0; }
        }
    for (y = 0; y < h * times; y++) {
        const float *down = 0;
        unsigned *to = new_dots + (place[n].y * times + y) * (WIDE * times) + place[n].x * times;
        for (i = 0; i <= inks; i++) {
            const float *from = have + i * W * H + (y / times + 1) * W;
            down = (i == inks ? outer : inner) + y % times * TAPS;
            for (x = 0; x < W; x++) {
                float all = 0;
                for (k = 0; k < TAPS; k++) all += down[k] * from[k * W + x];
                row[i * W + x] = all;
            }
        }
        for (x = 0; x < w * times; x++) {
            float first = 0, second = 0, t, v = 0;
            int a = 0, b = 0, c, r[3];
            unsigned alpha;
            for (i = 0; i <= inks; i++) {
                const float *across = (i == inks ? outer : inner) + x % times * TAPS, *from = row + i * W + x / times + 1;
                v = 0;
                for (k = 0; k < TAPS; k++) v += across[k] * from[k];
                if (i == inks) break;
                if (v > first) second = first, b = a, first = v, a = i;
                else if (v > second) second = v, b = i;
            }
            v = 0.5f + (0.5f - v) * times * slope;      /* half of nothing: the sign ends there */
            alpha = v <= 0 ? 0 : v >= 1 ? 255 : (unsigned)(v * 255 + 0.5f);
            t = first > 0 ? 0.5f + (first - second) / (first + second) * times * 0.7f : 1;
            if (small) {                        /* so small, their edges are of greys that make them fat: a little less */
                if (a) t = first > 0 ? 1 - first / (first + second) : 0; else t = first / (first + second);
                t = 0.5f + (t - 0.62f) * 2 * times * 0.7f;
                a = 0; b = 1;
                if (t < 0 || t != t) t = 0;
            }
            if (t > 1) t = 1;
            for (k = 0; k < 3; k++) {
                c = (int)(ink[a][k] * t + ink[b][k] * (1 - t) + 0.5f);
                r[k] = c < 0 ? 0 : c > 255 ? 255 : c;
            }
            to[x] = alpha << 24 | r[0] << 16 | r[1] << 8 | r[2];
        }
    }
    free(have); free(row);
    return 1;
}

/* The small letters have a black edge one dot wide, too thin to be made as the rest: here it is what is within a dot of the white. The
 * piece comes with how white each new dot is, in its red */
static int edge_around(int n, int times)
{
    int w = sign[n].w * times, h = sign[n].h * times, r = times + 1, x, y, dx, dy, k;
    unsigned *at = new_dots + place[n].y * times * (WIDE * times) + place[n].x * times;
    unsigned char *white = malloc(w * h), *all = calloc(w, h), *near = malloc((2 * r + 1) * (2 * r + 1));

    if (!white || !all || !near) { free(white); free(all); free(near); return 0; }
    for (y = 0; y < h; y++) for (x = 0; x < w; x++) white[y * w + x] = (at[y * WIDE * times + x] >> 16 & 255) * (at[y * WIDE * times + x] >> 24) / 255;
    for (dy = -r; dy <= r; dy++) for (dx = -r; dx <= r; dx++) {
        float v = times * 1.1f + 0.5f - sqrtf(dx * dx + dy * dy);
        near[(dy + r) * (2 * r + 1) + dx + r] = v <= 0 ? 0 : v >= 1 ? 255 : (unsigned char)(v * 255);
    }
    for (y = 0; y < h; y++) for (x = 0; x < w; x++) {
        int c = white[y * w + x];
        if (!c) continue;
        if (c == 255 && x && y && x < w - 1 && y < h - 1 && white[y * w + x - 1] == 255 && white[y * w + x + 1] == 255 && white[(y - 1) * w + x] == 255 && white[(y + 1) * w + x] == 255) {
            all[y * w + x] = 255;               /* inside: it covers no other */
            continue;
        }
        for (dy = y < r ? -y : -r; dy <= r && y + dy < h; dy++) for (dx = x < r ? -x : -r; dx <= r && x + dx < w; dx++) {
            unsigned char *to = &all[(y + dy) * w + x + dx];
            k = near[(dy + r) * (2 * r + 1) + dx + r] * c / 255;
            if (k > *to) *to = k;
        }
    }
    for (y = 0; y < h; y++) for (x = 0; x < w; x++) {
        unsigned a = all[y * w + x], c = a ? white[y * w + x] * 255u / a : 0;
        if (c > 255) c = 255;
        at[y * WIDE * times + x] = a << 24 | c << 16 | c << 8 | c;
    }
    free(white); free(all); free(near);
    return 1;
}

/* ---- by outlines ----
 * What has no smooth edges at all (the PS2 version's main menu) is drawn again: the outline of each colour, as lines and curves */
typedef struct { float x, y; } PT;
typedef struct { int x, y; } DOT;

/* the straight runs of a closed path: at[i] is where each begins, m of them */
static int length(const int *at, int m, int i) { i = (i % m + m) % m; return at[i + 1] - at[i]; }
/* does the path turn the same way at both ends of a run? If so it is the end of something; if not, a step */
static int is_end(const DOT *p, int n, const int *at, int m, int i)
{
    const DOT *a, *b, *c, *d;
    i = (i % m + m) % m;
    a = &p[(at[i] - 1 + n) % n]; b = &p[at[i] % n]; c = &p[at[i + 1] % n]; d = &p[(at[i + 1] + 1) % n];
    return (b->x - a->x) == -(d->x - c->x) && (b->y - a->y) == -(d->y - c->y);
}
/* is the turn between runs i - 1 and i a corner of the drawing? Of two long ones; at the end of a thin thing; or where a steep slope
 * comes to a flat side, as in the feet of an A */
static int corner(const DOT *p, int n, const int *at, int m, int i)
{
    int a = length(at, m, i - 1), b = length(at, m, i);

    if (a >= 3 && b >= 3) return 1;
    if (a < 3 && b >= 3 && is_end(p, n, at, m, i - 1) && length(at, m, i - 2) >= 3) return 1;
    if (b < 3 && a >= 3 && is_end(p, n, at, m, i) && length(at, m, i + 1) >= 3) return 1;
    if (a == 2 && b >= 3 && !is_end(p, n, at, m, i - 1) && length(at, m, i - 2) == 1) return 1;
    if (b == 2 && a >= 3 && !is_end(p, n, at, m, i) && length(at, m, i + 1) == 1) return 1;
    return 0;
}

/* A closed path of n points one dot apart, as a line to be filled. The path is of straight runs, across and down. Where two of 3 dots or
 * more meet there is a corner, and it stays. The others are the steps of a slope or of a curve, that goes by their middles; a long run
 * is left as it is but near its ends, as much as the next step is long. Returns how many points */
static int smooth(const DOT *p, int n, PT *out, int most)
{
    int *at = malloc((n + 1) * sizeof *at), m = 0, i, k, made = 0;
    PT *a = malloc(n * 10 * sizeof *a), *b = malloc(n * 10 * sizeof *b), *t;
    char *fixed = malloc(n * 10), *f2 = malloc(n * 10), *c;

#define P(i) p[((i) % n + n) % n]
    for (i = 0; i < n; i++) if ((P(i).x - P(i - 1).x) != (P(i + 1).x - P(i).x)) at[m++] = i;
    at[m] = at[0] + n;
    for (i = 0; i < m; i++) {
        int l = at[i + 1] - at[i], next = length(at, m, i + 2), last = length(at, m, i - 2), here = corner(p, n, at, m, i), there = corner(p, n, at, m, (i + 1) % m);
        float dx = P(at[i] + 1).x - P(at[i]).x, dy = P(at[i] + 1).y - P(at[i]).y, e;
        if (here) a[made].x = P(at[i]).x, a[made].y = P(at[i]).y, fixed[made++] = 1;
        else {
            e = last / 2.0f + 0.5f; if (l > 3 * last && e > 1.5f) e = 1.5f; if (e > l / 2.0f) e = l / 2.0f;
            a[made].x = P(at[i]).x + dx * e; a[made].y = P(at[i]).y + dy * e; fixed[made++] = 0;
        }
        if (!there) {
            e = next / 2.0f + 0.5f; if (l > 3 * next && e > 1.5f) e = 1.5f; if (e > l / 2.0f) e = l / 2.0f;
            if (e < l / 2.0f || here) a[made].x = P(at[i] + l).x - dx * e, a[made].y = P(at[i] + l).y - dy * e, fixed[made++] = 0;
        }
    }
    for (k = 0; k < 2; k++) {                   /* round: each corner that is not one, cut twice */
        int to = 0;
        for (i = 0; i < made; i++) {
            PT q = a[i], r = a[(i + 1) % made], o = a[(i + made - 1) % made];
            if (fixed[i]) { b[to] = q; f2[to++] = 1; continue; }
            b[to].x = q.x * 0.75f + o.x * 0.25f; b[to].y = q.y * 0.75f + o.y * 0.25f; f2[to++] = 0;
            b[to].x = q.x * 0.75f + r.x * 0.25f; b[to].y = q.y * 0.75f + r.y * 0.25f; f2[to++] = 0;
        }
        made = to; t = a; a = b; b = t; c = fixed; fixed = f2; f2 = c;
    }
    if (made > most) made = most;
    memcpy(out, a, made * sizeof *out);
    free(at); free(a); free(b); free(fixed); free(f2);
    return made;
}

/* an outline is filled in edges. Each adds what is at its right in each row: the sum along the row is the dot's part. turn: W + 2 to a row */
#define FINE 16                          /* lines looked at in each new dot */
static void edge(float *turn, int W, int H, PT a, PT b, float across, float down)
{
    float way = 1, ya, yb;
    int s, s0, s1;

    a.x *= across; a.y *= down * FINE; b.x *= across; b.y *= down * FINE;
    if (a.y == b.y) return;
    if (a.y > b.y) { PT t = a; a = b; b = t; way = -1; }
    ya = a.y; yb = b.y;
    s0 = (int)ceilf(ya - 0.5f); s1 = (int)ceilf(yb - 0.5f);
    if (s0 < 0) s0 = 0;
    if (s1 > H * FINE) s1 = H * FINE;
    for (s = s0; s < s1; s++) {
        float X = a.x + (s + 0.5f - ya) * (b.x - a.x) / (yb - ya), f;
        int c;
        if (X < 0) X = 0;
        if (X > W) X = W;
        c = (int)X; f = X - c;
        turn[s / FINE * (W + 2) + c] += way * (1 - f) / FINE;
        turn[s / FINE * (W + 2) + c + 1] += way * f / FINE;
    }
}
static void filled(const float *turn, int W, int H, float *to)
{
    int x, y;
    for (y = 0; y < H; y++) { float all = 0, v; for (x = 0; x < W; x++) all += turn[y * (W + 2) + x], v = fabsf(all), to[y * W + x] = v > 0.996f ? 1 : v < 0.004f ? 0 : v; }      /* what the sums leave over is not a dot */
}

/* the same for square letters: no curves. Stairs that go only two ways, of steps of up to 2 dots, are one line; all the rest stays as it is */
static int squared(const DOT *p, int n, PT *o)
{
    DOT *c = malloc((n + 1) * sizeof *c);           /* only the corners */
    int i, j, k, m = 0, first, many = 0;

    if (!c) return 0;
    for (i = 0; i < n; i++) {
        const DOT *a = &p[(i + n - 1) % n], *b = &p[i], *d = &p[(i + 1) % n];
        if ((b->x - a->x) * (d->y - b->y) != (b->y - a->y) * (d->x - b->x)) c[m].x = 2 * b->x, c[m++].y = 2 * b->y;      /* in halves of a dot */
    }
#define LONG(i) ((abs(c[((i) + 1) % m].x - c[(i) % m].x) + abs(c[((i) + 1) % m].y - c[(i) % m].y)) / 2)
#define WAY(i) (c[((i) + 1) % m].x > c[(i) % m].x ? 0 : c[((i) + 1) % m].x < c[(i) % m].x ? 2 : c[((i) + 1) % m].y > c[(i) % m].y ? 1 : 3)
    for (i = 0; m > 8 && i < m; i++)                 /* a nick of one dot in a side: a waist, as a V */
        if (LONG(i + 1) == 1 && LONG(i + 2) <= 2 && LONG(i + 3) == 1 && WAY(i) == WAY(i + 2) && WAY(i + 2) == WAY(i + 4) && WAY(i + 1) != WAY(i + 3) && LONG(i) > 2 && LONG(i + 4) > 2) {
            char *gone = calloc(m, 1);
            if (!gone) break;
            DOT *u = &c[(i + 1) % m], *v = &c[(i + 2) % m], *x = &c[(i + 3) % m], *y = &c[(i + 4) % m];
            v->x = (v->x + x->x) / 2; v->y = (v->y + x->y) / 2;
            u->x -= WAY(i) == 0 ? 2 : WAY(i) == 2 ? -2 : 0; u->y -= WAY(i) == 1 ? 2 : WAY(i) == 3 ? -2 : 0;
            y->x += WAY(i) == 0 ? 2 : WAY(i) == 2 ? -2 : 0; y->y += WAY(i) == 1 ? 2 : WAY(i) == 3 ? -2 : 0;
            gone[(i + 3) % m] = 1;
            for (j = k = 0; k < m; k++) if (!gone[k]) c[j++] = c[k];
            free(gone);
            m = j; i = -1;
        }
    for (first = 0; first < m && LONG(first) <= 2; first++) {}      /* from a side that is no step; */
    if (first == m) for (first = 0; first < m && WAY(first) == WAY((first + m - 2) % m); first++) {}     /* or where stairs turn */
    first %= m ? m : 1;
    for (i = 0; i < m; i = j) {
        int a = first + i, last;
        o[many].x = c[a % m].x / 2.0f; o[many++].y = c[a % m].y / 2.0f;
        for (last = i + 1; LONG(a) <= 2 && last < m && LONG(first + last) <= 2 && (last == i + 1 || WAY(first + last) == WAY(first + last - 2)); last++) {}
        for (j = last; j > i + 1; j--) {                /* the longest line that goes by all of its steps; a corner that is cut is of 1 and 1 */
            float dx = c[(first + j) % m].x - c[a % m].x, dy = c[(first + j) % m].y - c[a % m].y, l = hypotf(dx, dy), far = 0;
            int two[2] = { 0, 0 };
            for (k = i; k < j; k++) two[(k - i) & 1] += LONG(first + k) == 2;
            if ((two[0] || two[1]) && (j < i + 4 || (two[0] && two[1]) || two[0] + two[1] < 2)) continue;       /* a 2 among all 1 is the end of a stroke */
            for (k = i; k < j; k++) { float d = fabsf((c[(first + k) % m].x - c[a % m].x) * dy - (c[(first + k) % m].y - c[a % m].y) * dx) / l / 2; if (d > far) far = d; }
            if (far < (j > i + 6 ? 1.6f : 1.1f)) break;
        }
    }
#undef LONG
#undef WAY
    free(c);
    return many;
}

/* all the outlines of what is in mask (w x h), filled into to (w * times by h * times): how much of each dot, 0 to 1. square: of straight letters */
static int trace(const unsigned char *mask, int w, int h, int times, float *to, int square)
{
    int W = w * times, H = h * times, x, y, i, n, m;
    unsigned char *seen = calloc((w + 1) * (h + 1), 1);
    DOT *p = malloc((2 * (w + 1) * (h + 1) + 4) * sizeof *p);
    PT *o = malloc(14 * 2 * (w + 1) * (h + 1) * sizeof *o);
    float *turn = calloc((W + 2) * H, sizeof *turn);
    int ok = seen && p && o && turn;

#define IN(x, y) ((x) >= 0 && (y) >= 0 && (x) < w && (y) < h && mask[(y) * w + (x)])
    for (y = 0; ok && y < h; y++) for (x = 0; x < w; x++) {
        /* begins at the top of a dot that is in, under one that is not; goes to the right, with what is in at its right */
        int px = x, py = y, dx = 1, dy = 0;
        if (!IN(x, y) || IN(x, y - 1) || seen[y * (w + 1) + x]) continue;
        n = 0;
        do {
            if (dx == 1) seen[py * (w + 1) + px] = 1;
            p[n].x = px; p[n++].y = py;
            px += dx; py += dy;
            {   /* the dots ahead, at its left and at its right */
                int ax, ay, bx, by;
                if (dx == 1) ax = px, ay = py - 1, bx = px, by = py; else if (dy == 1) ax = px, ay = py, bx = px - 1, by = py;
                else if (dx == -1) ax = px - 1, ay = py, bx = px - 1, by = py - 1; else ax = px - 1, ay = py - 1, bx = px, by = py - 1;
                if (!IN(bx, by)) { int t = dx; dx = -dy; dy = t; }                      /* to the right */
                else if (IN(ax, ay)) { int t = dx; dx = dy; dy = -t; }                  /* to the left */
            }
        } while (px != x || py != y || dx != 1);
        m = square ? squared(p, n, o) : smooth(p, n, o, 14 * 2 * (w + 1) * (h + 1));
        for (i = 0; i < m; i++) edge(turn, W, H, o[i], o[(i + 1) % m], times, times);
    }
    if (ok) filled(turn, W, H, to);
    free(seen); free(p); free(o); free(turn);
    return ok;
}

static int outlines(int n, int times)
{
    const unsigned *from = sheet[sign[n].sheet].dots + sign[n].y * sheet[sign[n].sheet].w + sign[n].x;
    int w = sign[n].w, h = sign[n].h, W = w * times, H = h * times, inks = 0, x, y, i, j, k, ok, wide = sheet[sign[n].sheet].w;
    unsigned char *which = malloc(w * h), *mask = malloc(w * h);
    float *part = malloc((INKS + 1) * W * H * sizeof *part);
    unsigned *to = new_dots + place[n].y * times * (WIDE * times) + place[n].x * times;

    while (inks < INKS && sign[n].ink[inks]) inks++;
    if ((ok = which && mask && part)) {
        for (y = 0; y < h; y++) for (x = 0; x < w; x++) {               /* the nearest colour: the first one is over the others */
            unsigned c = from[y * wide + x];
            int best = 1 << 30;
            which[y * w + x] = inks;
            for (i = 0; c && i < inks; i++) {
                int d = 0, e;
                for (k = 0; k < 24; k += 8) e = (int)(c >> k & 255) - (int)(sign[n].ink[i] >> k & 255), d += e * e;
                if (d < best) best = d, which[y * w + x] = i;
            }
        }
        for (j = 0; ok && j < inks; j++) {      /* where there is that one or one over it: so they have the same outline where they end together */
            for (i = 0; i < w * h; i++) mask[i] = which[i] <= j;
            ok = trace(mask, w, h, times, part + j * W * H, 0);
        }
    }
    for (y = 0; ok && y < H; y++) for (x = 0; x < W; x++) {
        float c[3] = { 0, 0, 0 }, all = part[(inks - 1) * W * H + y * W + x], before = 0;
        for (j = 0; j < inks; j++) {
            float v = part[j * W * H + y * W + x], own = v - before;
            if (own > 0) for (k = 0; k < 3; k++) c[k] += own * (sign[n].ink[j] >> (16 - 8 * k) & 255);
            if (v > before) before = v;
        }
        if (before > all) all = before;
        to[y * WIDE * times + x] = all < 0.002f ? 0 : (unsigned)(all * 255 + 0.5f) << 24 | (unsigned)(c[0] / all + 0.5f) << 16 | (unsigned)(c[1] / all + 0.5f) << 8 | (unsigned)(c[2] / all + 0.5f);
    }
    for (y = 0; ok && y < H; y++) for (x = 0; x < W; x++) {             /* the first dots outside have the colour too: the card mixes them */
        unsigned *a = &to[y * WIDE * times + x], c = 0;
        if (*a) continue;
        if (x && a[-1] >> 24) c = a[-1]; else if (x < W - 1 && a[1] >> 24) c = a[1];
        else if (y && a[-WIDE * times] >> 24) c = a[-WIDE * times]; else if (y < H - 1 && a[WIDE * times] >> 24) c = a[WIDE * times];
        *a = c & 0xFFFFFF;
    }
    free(which); free(mask); free(part);
    return ok;
}

/* ---- the menu's letters ----
 * All of the main menu's names are of one alphabet, in three sizes. This one is our own, of lines and curves: 210 high, and as wide as the
 * first number says. M: begins, L: a line to, C: a curve to (its two points before). Each is put where the game has that letter */
static const char *const letter[] = {
    ['0'] = "164 M82 0 C140 0 164 36 164 105 C164 174 140 210 82 210 C24 210 0 174 0 105 C0 36 24 0 82 0 M82 44 C66 44 58 60 58 105 C58 150 66 166 82 166 C98 166 106 150 106 105 C106 60 98 44 82 44",
    ['1'] = "110 M60 0 L110 0 L110 210 L52 210 L52 76 C38 87 20 94 0 98 L0 52 C32 44 50 26 60 0",
    ['2'] = "162 M4 66 C6 22 34 0 82 0 C132 0 158 22 158 58 C158 90 138 110 104 134 C94 141 86 148 80 156 L162 156 L162 210 L0 210 C2 166 24 142 62 114 C88 95 100 82 100 66 C100 52 92 44 80 44 C68 44 60 52 58 72",
    ['3'] = "164 M4 60 C8 20 36 0 80 0 C130 0 156 22 156 56 C156 78 144 92 124 100 C150 106 164 122 164 148 C164 188 134 210 82 210 C32 210 6 190 0 146 L56 138 C60 158 68 166 82 166 C96 166 106 158 106 144 C106 128 96 122 76 122 L62 122 L62 82 L74 82 C90 82 100 74 100 62 C100 50 92 43 80 43 C68 43 60 50 58 68",
    ['4'] = "172 M94 0 L144 0 L144 126 L172 126 L172 170 L144 170 L144 210 L90 210 L90 170 L0 170 L0 124 M90 126 L90 62 L44 126",
    ['5'] = "164 M22 0 L154 0 L154 48 L68 48 L64 76 C74 71 84 69 96 69 C138 69 164 96 164 136 C164 182 132 210 80 210 C32 210 6 190 0 148 L56 140 C60 158 68 166 80 166 C96 166 106 156 106 138 C106 120 96 111 80 111 C70 111 62 114 54 122 L4 114",
    ['6'] = "166 M160 52 L104 60 C102 48 94 42 84 42 C66 42 58 56 56 88 C66 76 80 70 98 70 C138 70 166 98 166 138 C166 182 134 210 86 210 C28 210 0 174 0 108 C0 38 30 0 88 0 C130 0 154 18 160 52 M84 110 C68 110 58 120 58 138 C58 157 68 168 84 168 C100 168 109 157 109 138 C109 120 100 110 84 110",
    ['7'] = "160 M0 0 L160 0 L160 40 C122 84 102 140 98 210 L40 210 C44 148 62 98 96 52 L0 52",
    ['8'] = "168 M84 0 C132 0 160 20 160 55 C160 76 150 90 130 99 C156 108 168 124 168 148 C168 188 136 210 84 210 C32 210 0 188 0 148 C0 124 12 108 38 99 C18 90 8 76 8 55 C8 20 36 0 84 0 M84 40 C70 40 62 48 62 61 C62 74 70 82 84 82 C98 82 106 74 106 61 C106 48 98 40 84 40 M84 120 C68 120 58 129 58 144 C58 160 68 169 84 169 C100 169 110 160 110 144 C110 129 100 120 84 120",
    ['9'] = "166 M6 158 L62 150 C64 162 72 168 82 168 C100 168 108 154 110 122 C100 134 86 140 68 140 C28 140 0 112 0 72 C0 28 32 0 80 0 C138 0 166 36 166 102 C166 172 136 210 78 210 C36 210 12 192 6 158 M82 100 C98 100 108 90 108 72 C108 53 98 42 82 42 C66 42 57 53 57 72 C57 90 66 100 82 100",
    ['F'] = "160 M0 0 L160 0 L160 50 L64 50 L64 84 L146 84 L146 132 L64 132 L64 210 L0 210",
    ['.'] = "70 M0 140 L70 140 L70 210 L0 210",
    [','] = "70 M0 140 L70 140 L70 196 C70 226 50 240 8 244 L8 222 C28 220 36 216 36 210 L0 210",
    ['!'] = "76 M0 0 L76 0 L62 126 L14 126 M4 142 L72 142 L72 210 L4 210",
    ['-'] = "90 M0 110 L90 110 L90 154 L0 154",
    [':'] = "56 M0 50 L56 50 L56 104 L0 104 M0 156 L56 156 L56 210 L0 210",
    ['/'] = "100 M62 0 L100 0 L38 210 L0 210",
    ['+'] = "160 M56 30 L104 30 L104 82 L160 82 L160 128 L104 128 L104 180 L56 180 L56 128 L0 128 L0 82 L56 82",
    ['?'] = "166 M0 66 C4 22 36 0 86 0 C138 0 166 22 166 60 C166 84 152 100 130 114 C116 123 112 130 112 146 L58 146 C58 116 66 102 88 88 C102 79 108 72 108 62 C108 50 100 43 86 43 C70 43 62 52 58 72 M56 160 L114 160 L114 210 L56 210",
    ['('] = "84 M34 -6 L84 -6 C58 36 52 70 52 105 C52 150 60 190 84 246 L34 246 C10 200 0 160 0 118 C0 74 10 36 34 -6",
    [')'] = "84 M0 -6 L50 -6 C74 36 84 74 84 118 C84 160 74 200 50 246 L0 246 C24 190 32 150 32 105 C32 70 26 36 0 -6",
    ['@'] = "210 M105 0 C163 0 210 47 210 105 C210 163 163 210 105 210 C47 210 0 163 0 105 C0 47 47 0 105 0 M105 20 C58 20 20 58 20 105 C20 152 58 190 105 190 C152 190 190 152 190 105 C190 58 152 20 105 20 M150 85 L122 90 C119 80 113 76 105 76 C91 76 84 86 84 105 C84 124 91 134 105 134 C114 134 120 129 122 118 L150 124 C146 146 130 160 105 160 C73 160 52 139 52 105 C52 71 73 50 105 50 C129 50 145 62 150 85",      /* the circle of the copyright */
    ['J'] = "164 M102 0 L164 0 L164 134 C164 184 136 210 80 210 C26 210 0 184 0 126 L58 119 C58 150 66 162 80 162 C95 162 102 152 102 130",
    ['Q'] = "216 M105 0 C172 0 210 38 210 105 C210 134 203 157 189 174 C198 181 207 186 216 189 L198 226 C180 220 164 212 150 201 C137 207 122 210 105 210 C38 210 0 172 0 105 C0 38 38 0 105 0 M105 48 C79 48 64 66 64 105 C64 144 79 162 105 162 L112 162 C106 158 100 155 94 152 L108 122 C120 126 131 131 140 138 C144 130 146 119 146 105 C146 66 131 48 105 48",
    ['Z'] = "184 M8 0 L180 0 L180 46 L80 160 L184 160 L184 210 L0 210 L0 162 L98 50 L8 50",
    ['A'] = "218 M72 0 L146 0 L218 210 L152 210 L143 180 L75 180 L66 210 L0 210 M109 45 L87 130 L131 130",
    ['B'] = "182 M0 0 L108 0 C150 0 171 18 171 52 C171 75 161 89 140 97 C168 104 182 122 182 150 C182 188 158 210 108 210 L0 210 M62 44 L62 83 L90 83 C104 83 110 76 110 63 C110 50 104 44 90 44 M62 124 L62 165 L93 165 C110 165 117 157 117 144 C117 131 110 124 93 124",
    ['C'] = "190 M186 62 L126 76 C121 57 112 48 97 48 C74 48 63 67 63 105 C63 144 74 162 97 162 C114 162 123 152 127 132 L190 150 C180 190 148 210 99 210 C34 210 0 172 0 105 C0 38 36 0 98 0 C148 0 177 20 186 62",
    ['D'] = "182 M0 0 L92 0 C153 0 182 36 182 105 C182 174 153 210 92 210 L0 210 M63 50 L63 160 L80 160 C106 160 118 145 118 105 C118 65 106 50 80 50",
    ['E'] = "168 M0 0 L164 0 L164 50 L63 50 L63 80 L157 80 L157 130 L63 130 L63 160 L168 160 L168 210 L0 210",
    ['G'] = "208 M203 60 L140 74 C134 56 124 48 106 48 C78 48 64 68 64 106 C64 144 79 163 107 163 C122 163 136 159 147 151 L147 140 L110 140 L110 90 L208 90 L208 167 C180 196 146 210 108 210 C37 210 0 172 0 106 C0 38 40 0 108 0 C162 0 193 20 203 60",
    ['H'] = "198 M0 0 L62 0 L62 74 L136 74 L136 0 L198 0 L198 210 L136 210 L136 124 L62 124 L62 210 L0 210",
    ['I'] = "62 M0 0 L62 0 L62 210 L0 210",
    ['K'] = "212 M0 0 L62 0 L62 79 L129 0 L208 0 L130 85 L212 210 L135 210 L86 131 L62 157 L62 210 L0 210",
    ['L'] = "156 M0 0 L63 0 L63 159 L156 159 L156 210 L0 210",
    ['M'] = "224 M0 0 L84 0 L112 133 L140 0 L224 0 L224 210 L175 210 L175 45 L135 210 L89 210 L49 45 L49 210 L0 210",
    ['N'] = "193 M0 0 L62 0 L134 112 L134 0 L193 0 L193 210 L131 210 L59 97 L59 210 L0 210",
    ['O'] = "210 M105 0 C172 0 210 38 210 105 C210 172 172 210 105 210 C38 210 0 172 0 105 C0 38 38 0 105 0 M105 48 C79 48 64 66 64 105 C64 144 79 162 105 162 C131 162 146 144 146 105 C146 66 131 48 105 48",
    ['P'] = "173 M0 0 L110 0 C152 0 173 26 173 68 C173 112 152 137 108 137 L64 137 L64 210 L0 210 M64 49 L64 89 L90 89 C105 89 112 82 112 69 C112 56 105 49 90 49",
    ['R'] = "200 M0 0 L118 0 C163 0 184 22 184 60 C184 91 167 110 134 117 C146 121 152 127 159 140 L200 210 L128 210 L96 147 C90 134 84 128 72 128 L63 128 L63 210 L0 210 M63 50 L63 84 L96 84 C112 84 119 78 119 67 C119 56 112 50 97 50",
    ['S'] = "172 M162 62 L103 66 C100 50 94 42 80 42 C68 42 62 47 62 55 C62 64 72 68 96 74 C146 86 172 104 172 143 C172 186 138 210 86 210 C32 210 4 188 0 141 L60 137 C63 157 72 167 88 167 C102 167 109 160 109 150 C109 140 100 135 74 128 C26 116 5 96 5 62 C5 22 36 0 82 0 C130 0 156 20 162 62",
    ['T'] = "188 M0 0 L188 0 L188 50 L125 50 L125 210 L63 210 L63 50 L0 50",
    ['U'] = "193 M0 0 L62 0 L62 125 C62 150 74 162 97 162 C120 162 131 150 131 125 L131 0 L193 0 L193 124 C193 182 158 210 97 210 C36 210 0 182 0 124",
    ['V'] = "202 M0 0 L66 0 L101 143 L136 0 L202 0 L135 210 L67 210",
    ['W'] = "294 M0 0 L60 0 L84 118 L114 0 L180 0 L210 118 L234 0 L294 0 L244 210 L178 210 L147 92 L116 210 L50 210",
    ['X'] = "208 M3 0 L73 0 L105 60 L137 0 L205 0 L146 100 L208 210 L138 210 L103 144 L68 210 L0 210 L62 102",
    ['Y'] = "213 M0 0 L70 0 L107 70 L143 0 L213 0 L138 125 L138 210 L76 210 L76 125",
    ['&'] = "210 M88 0 C128 0 150 18 150 48 C150 74 134 88 108 102 L132 132 C138 122 142 114 145 106 L186 118 C180 134 173 148 164 162 C174 171 184 178 196 184 L172 210 C156 204 146 199 138 192 C120 204 98 210 74 210 C28 210 0 188 0 152 C0 126 18 110 48 96 C36 80 28 66 28 50 C28 20 52 0 88 0 M90 34 C78 34 70 42 70 52 C70 60 75 67 83 76 C99 68 107 61 107 51 C107 41 101 34 90 34 M72 118 C56 126 49 136 49 148 C49 163 61 172 78 172 C90 172 100 169 109 163",
};
/* the names: where, and how high; its colours; for each letter, its left and how wide it is, in tenths of a dot */
static const struct { short sheet; float y, h; unsigned ink, around; const char *text; short at[44]; } name[] = {     /* around: the colour of its edge. 0, 0: the menu's, white */
    { HD_NAMES, 38, 17, 0, 0, "ARCADEPLAY", { 350, 170, 530, 150, 690, 140, 830, 170, 1010, 140, 1170, 130, 1390, 130, 1540, 120, 1660, 170, 1820, 170 } },
    { HD_NAMES, 74, 17, 0, 0, "ARCADE", { 1500, 170, 1680, 150, 1840, 140, 1980, 170, 2160, 140, 2320, 130 } },
    { HD_NAMES, 102, 17, 0, 0, "SINGLEPLAY", { 370, 130, 520, 50, 600, 160, 780, 160, 960, 120, 1100, 130, 1320, 130, 1470, 120, 1590, 170, 1750, 170 } },
    { HD_NAMES, 138, 17, 0, 0, "SINGLE", { 1590, 130, 1740, 50, 1820, 160, 2000, 160, 2180, 120, 2320, 130 } },
    { HD_NAMES, 166, 17, 0, 0, "TEAMPLAY", { 360, 150, 520, 130, 650, 170, 830, 180, 1100, 130, 1250, 120, 1370, 170, 1530, 170 } },
    { HD_NAMES, 202, 17, 0, 0, "TEAM", { 1800, 150, 1960, 130, 2090, 170, 2270, 180 } },
    { HD_NAMES, 230, 17, 0, 0, "ENDLESS", { 370, 130, 520, 160, 700, 140, 860, 120, 1000, 130, 1150, 130, 1300, 130 } },
    { HD_NAMES, 262, 17, 0, 0, "CHALLENGE", { 370, 140, 530, 160, 690, 170, 870, 120, 1010, 120, 1150, 130, 1300, 160, 1480, 160, 1660, 130 } },
    { HD_NAMES, 294, 17, 0, 0, "PRACTICE", { 370, 130, 520, 150, 660, 170, 840, 140, 990, 150, 1150, 50, 1230, 140, 1390, 130 } },
    { HD_NAMES, 326, 17, 0, 0, "NETWORKMATCH", { 140, 160, 320, 130, 460, 150, 610, 210, 830, 160, 1010, 150, 1170, 170, 1400, 180, 1580, 170, 1750, 150, 1910, 140, 2070, 160 } },
    { HD_NAMES, 358, 17, 0, 0, "GALLERY", { 1160, 160, 1320, 170, 1500, 120, 1640, 120, 1780, 130, 1930, 150, 2070, 170 } },
    { HD_NAMES, 390, 17, 0, 0, "GAMEOPTION", { 590, 160, 750, 170, 930, 180, 1130, 130, 1330, 160, 1510, 130, 1650, 150, 1810, 50, 1890, 160, 2070, 160 } },
    { HD_NAMES, 422, 17, 0, 0, "EXITGAME", { 960, 130, 1100, 170, 1280, 50, 1340, 150, 1560, 160, 1720, 170, 1900, 180, 2100, 130 } },      /* the port's (mainmenu.c) */
    { HD_NAMES, 11, 16, 0, 0, "VS", { 340, 160, 520, 140 } },
    { HD_NAMES, 11, 16, 0, 0, "VS", { 980, 160, 1160, 140 } },
    { HD_NAMES, 11, 16, 0, 0, "VS", { 1620, 160, 1800, 140 } },
    { HD_LISTS, 39, 15, 0, 0, "BATTLESETTING", { 340, 130, 480, 150, 640, 140, 780, 140, 940, 100, 1070, 110, 1270, 120, 1420, 110, 1540, 140, 1680, 140, 1840, 40, 1920, 130, 2080, 150 } },
    { HD_LISTS, 71, 15, 0, 0, "KEYSETTING", { 340, 150, 510, 110, 630, 160, 870, 120, 1020, 110, 1140, 140, 1280, 140, 1440, 40, 1520, 130, 1680, 150 } },
    { HD_LISTS, 103, 15, 0, 0, "SOUNDSETTING", { 330, 120, 470, 150, 650, 130, 820, 130, 990, 130, 1210, 120, 1360, 110, 1480, 140, 1620, 140, 1780, 40, 1860, 130, 2020, 150 } },
    { HD_LISTS, 135, 15, 0, 0, "GRAPHICSETTING", { 330, 150, 510, 140, 650, 150, 830, 120, 970, 130, 1140, 40, 1210, 140, 1440, 120, 1590, 110, 1710, 140, 1850, 140, 2010, 40, 2090, 130, 2250, 150 } },
    { HD_LISTS, 166, 16, 0, 0, "CHARACTERSETTING", { 340, 120, 470, 120, 590, 150, 750, 120, 870, 140, 1010, 120, 1130, 120, 1260, 100, 1390, 120, 1580, 110, 1700, 100, 1810, 120, 1930, 120, 2070, 40, 2140, 120, 2280, 130 } },
    { HD_LISTS, 199, 15, 0, 0, "RANKING", { 340, 140, 480, 150, 660, 130, 830, 150, 1000, 40, 1080, 130, 1240, 150 } },
    { HD_LISTS, 231, 15, 0, 0, "SAVE&LOAD", { 330, 120, 460, 150, 620, 150, 800, 110, 1000, 160, 1260, 100, 1380, 150, 1540, 150, 1720, 130 } },
    { HD_LISTS, 262, 15, 0, 0, "CHARACTER", { 360, 140, 530, 130, 680, 150, 860, 140, 1000, 150, 1170, 140, 1320, 140, 1480, 110, 1620, 140 } },
    { HD_LISTS, 295, 15, 0, 0, "ARTWORK", { 350, 150, 530, 140, 670, 140, 880, 210, 1090, 150, 1270, 140, 1430, 150 } },
    { HD_LISTS, 327, 15, 0, 0, "ENDING", { 370, 110, 510, 130, 680, 130, 840, 40, 920, 130, 1080, 150 } },
    { HD_LISTS, 359, 15, 0, 0, "EXIT", { 390, 110, 510, 150, 690, 40, 750, 140 } },
    { HD_WHEEL, 211, 21, 0, 0, "MAINMENU", { 220, 224, 460, 220, 700, 64, 806, 194, 1130, 224, 1396, 169, 1596, 194, 1826, 194 } },
    { HD_WHEEL, 276, 21, 0, 0, "GAMEOPTION", { 26, 209, 246, 214, 480, 224, 746, 169, 1030, 210, 1270, 170, 1456, 189, 1670, 64, 1770, 210, 2010, 194 } },
    { HD_WHEEL, 341, 21, 0, 0, "GALLERY", { 400, 210, 626, 214, 860, 160, 1046, 159, 1230, 170, 1436, 200, 1631, 213 } },
    { HD_BATTLE, 9.25f, 12.50f, 0xFFF07500, 0xFFFFFFFF, ":", { 1750, 29 } },
    { HD_BATTLE, 11.00f, 12.90f, 0xFFEC1B83, 0xFFFFFFFF, "1P", { 1995, 65, 2100, 90 } },
    { HD_BATTLE, 11.00f, 12.90f, 0xFF3BA5FF, 0xFFFFFFFF, "2P", { 2309, 91, 2420, 90 } },
    { HD_BATTLE, 41.00f, 14.85f, 0xFFF07500, 0xFFFFFFFF, "CPU-LEVELPLAYTIME", { 25, 148, 200, 108, 340, 130, 490, 58, 580, 99, 710, 108, 829, 150, 1010, 108, 1150, 99, 1350, 108, 1490, 98, 1596, 156, 1762, 152, 1991, 136, 2150, 39, 2234, 142, 2420, 108 } },
    { HD_BATTLE, 73.00f, 14.85f, 0xFFF07500, 0xFFFFFFFF, "DEFENSELEVEL", { 130, 131, 290, 108, 430, 98, 560, 108, 700, 128, 856, 127, 1010, 108, 1220, 99, 1350, 108, 1469, 150, 1650, 108, 1790, 99 } },
    { HD_BATTLE, 72.90f, 15.10f, 0xFF34C6B6, 0xFFFFFFFF, "ON", { 1969, 151, 2150, 129 } },
    { HD_BATTLE, 104.85f, 15.05f, 0xFFF07500, 0xFFFFFFFF, "POWERGAUGE", { 230, 108, 359, 151, 516, 216, 740, 108, 880, 140, 1098, 154, 1256, 156, 1440, 130, 1598, 154, 1780, 108 } },
    { HD_BATTLE, 104.85f, 15.00f, 0xFF34C6B6, 0xFFFFFFFF, "OFF", { 1969, 151, 2150, 98, 2280, 98 } },
    { HD_BATTLE, 136.95f, 14.95f, 0xFFF07500, 0xFFFFFFFF, "SKILLGAUGE", { 58, 124, 209, 155, 380, 38, 460, 99, 590, 99, 778, 154, 936, 156, 1120, 130, 1278, 154, 1460, 108 } },
    { HD_BATTLE, 136.75f, 15.25f, 0xFF34C6B6, 0xFFFFFFFF, "LITTLE", { 1640, 99, 1770, 38, 1831, 136, 1971, 136, 2130, 99, 2260, 108 } },
    { HD_BATTLE, 168.75f, 15.25f, 0xFF34C6B6, 0xFFFFFFFF, "SLOW", { 1638, 124, 1790, 99, 1909, 151, 2066, 216 } },
    { HD_BATTLE, 200.75f, 15.25f, 0xFFFFFFFF, 0xFFF07500, "SOUNDSETTING", { 28, 124, 169, 151, 350, 130, 520, 129, 690, 131, 908, 124, 1060, 108, 1181, 136, 1321, 136, 1480, 38, 1560, 129, 1718, 153 } },
    { HD_BATTLE, 200.85f, 14.90f, 0xFF34C6B6, 0xFFFFFFFF, "FAST", { 1960, 98, 2066, 156, 2236, 126, 2371, 136 } },
    { HD_BATTLE, 233.00f, 14.85f, 0xFFFFFFFF, 0xFFF07500, "BATTLESETTING", { 300, 129, 436, 156, 601, 136, 741, 136, 900, 99, 1030, 108, 1226, 127, 1380, 108, 1501, 136, 1641, 136, 1800, 39, 1880, 128, 2038, 153 } },
    { HD_BATTLE, 233.00f, 14.65f, 0xFF34C6B6, 0xFFFFFFFF, "/", { 2370, 60 } },
    { HD_BATTLE, 265.00f, 14.85f, 0xFFF07500, 0xFFFFFFFF, "OUTPUTSELEVEL", { 258, 155, 440, 130, 591, 136, 820, 108, 960, 130, 1111, 136, 1486, 127, 1640, 108, 1850, 99, 1980, 108, 2099, 150, 2280, 108, 2420, 99 } },
    { HD_BATTLE, 296.75f, 15.25f, 0xFFF07500, 0xFFFFFFFF, "AUTOLOADSAVE", { 586, 156, 770, 130, 921, 136, 1069, 151, 1300, 99, 1419, 151, 1576, 156, 1760, 131, 1948, 124, 2076, 156, 2239, 150, 2420, 108 } },
    { HD_BATTLE, 329.00f, 14.90f, 0xFFF07500, 0xFFFFFFFF, "BGMLEVEL", { 1260, 129, 1408, 154, 1594, 142, 1850, 99, 1980, 108, 2099, 150, 2280, 108, 2420, 99 } },
    { HD_BATTLE, 361.00f, 14.90f, 0xFFF07500, 0xFFFFFFFF, "BGMCHECK", { 1160, 129, 1308, 154, 1494, 142, 1735, 148, 1910, 128, 2080, 108, 2205, 148, 2378, 155 } },
    { HD_BATTLE, 393.00f, 14.85f, 0xFF34C6B6, 0xFFFFFFFF, "STEREOMONAURAL", { 36, 127, 171, 136, 330, 108, 470, 140, 630, 108, 758, 155, 1004, 142, 1178, 155, 1360, 128, 1506, 156, 1690, 130, 1860, 140, 1996, 156, 2180, 99 } },
    { HD_BATTLE, 424.85f, 15.15f, 0xFF34C6B6, 0xFFFFFFFF, "01234567", { 110, 109, 442, 78, 750, 112, 1071, 112, 1381, 119, 1716, 102, 2030, 112, 2345, 110 } },
    { HD_BATTLE, 457.00f, 14.90f, 0xFF34C6B6, 0xFFFFFFFF, "89NORMALMAX", { 106, 116, 428, 112, 680, 129, 839, 151, 1020, 140, 1184, 142, 1346, 157, 1530, 99, 1964, 142, 2126, 157, 2290, 150 } },
    { HD_BATTLE, 490.75f, 11.15f, 0xFFF07500, 0xFFFFFFFF, "SELECTBUTTONTODEFAULT", { 109, 81, 210, 76, 310, 66, 400, 76, 499, 90, 602, 86, 760, 92, 868, 102, 982, 86, 1082, 86, 1190, 99, 1310, 99, 1482, 86, 1590, 99, 1759, 91, 1870, 76, 1970, 68, 2047, 115, 2168, 102, 2290, 66, 2372, 86 } },
    { HD_SCREEN, 9.00f, 14.85f, 0xFFFFFFFF, 0xFFF07500, "GRAPHICSETTING", { 438, 153, 620, 140, 756, 156, 940, 108, 1080, 129, 1250, 39, 1315, 147, 1546, 127, 1700, 108, 1821, 136, 1961, 136, 2120, 39, 2200, 128, 2358, 153 } },
    { HD_SCREEN, 40.75f, 15.25f, 0xFF34C6B6, 0xFFFFFFFF, "AUTO", { 359, 171, 539, 160, 712, 146, 860, 160 } },
    { HD_SCREEN, 41.00f, 14.85f, 0xFFF07500, 0xFFFFFFFF, "SYSTEM", { 1578, 135, 1711, 166, 1877, 135, 2021, 146, 2180, 128, 2331, 178 } },
    { HD_SCREEN, 104.85f, 15.05f, 0xFFF07500, 0xFFFFFFFF, "DEMOCUT", { 330, 140, 490, 129, 641, 178, 840, 160, 1088, 142, 1249, 160, 1421, 146 } },
    { HD_SCREEN, 137.00f, 14.90f, 0xFFF07500, 0xFFFFFFFF, "SINGLEROUND", { 88, 135, 240, 48, 318, 161, 500, 161, 680, 120, 820, 128, 1040, 150, 1200, 160, 1379, 160, 1558, 161, 1740, 140 } },
    { HD_SCREEN, 168.85f, 15.05f, 0xFFF07500, 0xFFFFFFFF, "LOADTYPE", { 260, 120, 399, 159, 558, 172, 740, 140, 961, 147, 1100, 168, 1280, 128, 1430, 129 } },
    { HD_SCREEN, 168.85f, 15.05f, 0xFF34C6B6, 0xFFFFFFFF, "SIMPLE", { 1638, 135, 1790, 48, 1871, 178, 2070, 128, 2220, 120, 2360, 129 } },
    { HD_SCREEN, 201.00f, 14.85f, 0xFF34C6B6, 0xFFFFFFFF, "ARCADEARRANGE", { 38, 154, 220, 140, 366, 144, 518, 154, 700, 131, 860, 108, 1318, 154, 1500, 140, 1659, 140, 1798, 153, 1980, 130, 2138, 153, 2320, 108 } },
    { HD_SCREEN, 232.75f, 15.25f, 0xFFF07500, 0xFFFFFFFF, "FOCUS", { 180, 98, 299, 151, 466, 142, 640, 130, 798, 124 } },
    { HD_SCREEN, 232.85f, 15.00f, 0xFF34C6B6, 0xFFFFFFFF, "STOP", { 998, 135, 1141, 146, 1300, 160, 1480, 128 } },
    { HD_SCREEN, 232.90f, 15.10f, 0xFFF07500, 0xFFFFFFFF, "BGM", { 2050, 129, 2198, 154, 2384, 142 } },
    { HD_SCREEN, 265.00f, 14.85f, 0xFFF07500, 0xFFFFFFFF, "SCREENCHARACTER", { 36, 127, 175, 147, 350, 140, 510, 108, 650, 108, 790, 128, 1125, 147, 1300, 129, 1446, 156, 1630, 140, 1766, 156, 1935, 147, 2091, 136, 2250, 108, 2390, 140 } },
    { HD_SCREEN, 296.85f, 15.05f, 0xFFF07500, 0xFFFFFFFF, "POSITION", { 1480, 108, 1609, 151, 1778, 124, 1930, 38, 1991, 136, 2150, 38, 2219, 151, 2400, 129 } },
    { HD_SCREEN, 329.15f, 14.60f, 0xFFF07500, 0xFFFFFFFF, "XY", { 2050, 150, 2372, 152 } },
    { HD_SCREEN, 360.85f, 15.05f, 0xFF34C6B6, 0xFFFFFFFF, "SOFTTYPENORMAL", { 28, 124, 169, 151, 350, 98, 461, 136, 672, 133, 813, 152, 990, 108, 1130, 108, 1310, 129, 1469, 151, 1650, 140, 1814, 142, 1976, 156, 2160, 99 } },
    { HD_SCREEN, 393.00f, 14.85f, 0xFF34C6B6, 0xFFFFFFFF, "STEREOMONAURAL", { 36, 127, 171, 136, 330, 108, 470, 140, 630, 108, 758, 155, 1004, 142, 1178, 155, 1360, 128, 1506, 156, 1690, 130, 1860, 140, 1996, 156, 2180, 99 } },
    { HD_SCREEN, 424.85f, 15.15f, 0xFF34C6B6, 0xFFFFFFFF, "01234567", { 110, 109, 442, 78, 750, 112, 1071, 112, 1381, 119, 1716, 102, 2030, 112, 2345, 110 } },
    { HD_SCREEN, 457.00f, 15.10f, 0xFF34C6B6, 0xFFFFFFFF, "89+-/AB", { 106, 116, 428, 110, 752, 104, 1092, 54, 1409, 60, 1635, 158, 1960, 129 } },
    { HD_SCREEN, 457.25f, 12.50f, 0xFFF07500, 0xFFFFFFFF, ":", { 2390, 29 } },
    { HD_SCREEN, 490.75f, 11.15f, 0xFFF07500, 0xFFFFFFFF, "SELECTBUTTONTODEFAULT", { 109, 81, 210, 76, 310, 66, 400, 76, 499, 90, 602, 86, 760, 92, 868, 102, 982, 86, 1082, 86, 1190, 99, 1310, 99, 1482, 86, 1590, 99, 1759, 91, 1870, 76, 1970, 68, 2047, 115, 2168, 102, 2290, 66, 2372, 86 } },
    { HD_KEYS, 10.90f, 11.00f, 0xFFCBFFFB, 0xFF000000, "LP+LKSP+SK+BO", { 1004, 87, 1108, 96, 1242, 81, 1345, 90, 1454, 122, 1629, 104, 1748, 96, 1864, 81, 1964, 104, 2080, 121, 2214, 81, 2328, 101, 2438, 106 } },
    { HD_KEYS, 42.90f, 11.00f, 0xFFCBFFFB, 0xFF000000, "LIGHTPUNCHLK+SPLK+SK", { 44, 87, 150, 35, 206, 118, 346, 108, 472, 104, 648, 96, 764, 110, 896, 108, 1024, 113, 1155, 108, 1324, 87, 1429, 122, 1564, 81, 1664, 104, 1784, 96, 1964, 87, 2069, 122, 2204, 81, 2304, 104, 2424, 122 } },
    { HD_KEYS, 74.90f, 11.00f, 0xFFCBFFFB, 0xFF000000, "LIGHTKICKSP+BO", { 44, 87, 150, 35, 206, 118, 346, 108, 472, 104, 649, 122, 782, 35, 839, 112, 969, 122, 1319, 104, 1438, 96, 1554, 81, 1668, 101, 1778, 106 } },
    { HD_KEYS, 106.90f, 11.00f, 0xFFCBFFFB, 0xFF000000, "STRONGPUNCHLP+SP", { 39, 104, 152, 104, 275, 111, 393, 120, 532, 106, 662, 118, 851, 96, 966, 108, 1102, 106, 1229, 112, 1359, 108, 1644, 87, 1748, 96, 1882, 81, 1982, 104, 2104, 96 } },
    { HD_KEYS, 138.90f, 10.95f, 0xFFCBFFFB, 0xFF000000, "STRONGKICK", { 38, 104, 152, 104, 275, 111, 393, 120, 532, 106, 661, 119, 851, 123, 988, 35, 1042, 112, 1171, 123 } },
    { HD_KEYS, 170.85f, 11.05f, 0xFFCBFFFB, 0xFF000000, "PROVOCATION", { 44, 96, 160, 112, 280, 118, 408, 120, 538, 118, 670, 111, 788, 124, 915, 108, 1040, 35, 1098, 118, 1235, 108 } },
    { HD_KEYS, 202.95f, 10.90f, 0xFFCBFFFB, 0xFF000000, "BLOWNOFF", { 45, 112, 169, 93, 272, 126, 403, 172, 583, 115, 766, 127, 906, 90, 1010, 91 } },
    { HD_KEYS, 235.00f, 10.90f, 0xFFCBFFFB, 0xFF000000, "COMMAND", { 39, 112, 164, 118, 301, 128, 451, 128, 593, 122, 726, 108, 862, 102 } },
    { HD_KEYS, 264.85f, 15.15f, 0xFFBE1D1D, 0xFFFFFFFF, "01234567", { 110, 109, 442, 78, 750, 112, 1071, 112, 1381, 119, 1716, 102, 2030, 112, 2345, 110 } },
    { HD_KEYS, 298.00f, 12.65f, 0xFFF07500, 0xFFFFFFFF, "ANALOG:", { 320, 128, 459, 111, 590, 128, 730, 75, 838, 114, 978, 112, 1211, 26 } },
    { HD_KEYS, 297.25f, 14.90f, 0xFFBE1D1D, 0xFFFFFFFF, "89+-", { 1386, 116, 1708, 111, 2032, 105, 2374, 52 } },
    { HD_KEYS, 329.00f, 14.85f, 0xFFFFFFFF, 0xFFF07500, "KEYSETTING", { 58, 155, 230, 108, 352, 152, 586, 127, 740, 108, 861, 136, 1001, 136, 1160, 39, 1240, 128, 1398, 153 } },
    { HD_KEYS, 329.00f, 15.00f, 0xFFBE1D1D, 0xFFFFFFFF, "/AB", { 1729, 60, 1955, 158, 2280, 129 } },
    { HD_KEYS, 363.00f, 12.75f, 0xFFEC1B83, 0xFFFFFFFF, "1PKEYSETTING", { 65, 65, 170, 90, 349, 125, 490, 88, 594, 122, 738, 92, 860, 88, 972, 104, 1092, 104, 1230, 29, 1289, 111, 1428, 112 } },
    { HD_KEYS, 395.00f, 12.75f, 0xFF3BA5FF, 0xFFFFFFFF, "2PKEYSETTING", { 61, 89, 170, 90, 349, 125, 490, 88, 594, 122, 738, 92, 860, 88, 972, 104, 1092, 104, 1230, 29, 1289, 111, 1428, 112 } },
    { HD_KEYS, 393.25f, 12.50f, 0xFFF07500, 0xFFFFFFFF, ":", { 1750, 29 } },
    { HD_KEYS, 426.75f, 11.15f, 0xFFF07500, 0xFFFFFFFF, "SELECTBUTTONTODEFAULT", { 109, 81, 210, 76, 310, 66, 400, 76, 499, 90, 602, 86, 760, 92, 868, 102, 982, 86, 1082, 86, 1190, 99, 1310, 99, 1482, 86, 1590, 99, 1759, 91, 1870, 76, 1970, 68, 2047, 115, 2168, 102, 2290, 66, 2372, 86 } },
    { HD_KEYS, 490.10f, 12.65f, 0xFFF07500, 0xFFFFFFFF, "VIBRATION:", { 50, 128, 200, 29, 259, 98, 389, 108, 511, 128, 640, 108, 780, 29, 838, 114, 979, 111, 1211, 26 } },
    { HD_KEYS, 489.75f, 12.15f, 0xFFFFFFFF, 0xFF000000, "ONOFF", { 1394, 148, 1566, 137, 2002, 135, 2158, 96, 2278, 96 } },
    { HD_RESULTS, 200.85f, 14.95f, 0xFFFFFFFF, 0xFFF07500, "VS", { 1969, 150, 2138, 124 } },
    { HD_RESULTS, 233.00f, 14.85f, 0xFFFFFFFF, 0xFFF07500, "BEAT", { 1940, 139, 2100, 128, 2236, 157, 2390, 149 } },
    { HD_RESULTS, 265.00f, 14.85f, 0xFFFFFFFF, 0xFFF07500, "ARCADERANKING", { 296, 156, 480, 140, 625, 147, 776, 156, 960, 131, 1120, 108, 1330, 140, 1466, 156, 1650, 128, 1818, 155, 1990, 39, 2070, 128, 2228, 153 } },
    { HD_RESULTS, 297.00f, 14.85f, 0xFFFFFFFF, 0xFFF07500, "BEATSINGLETEAM", { 20, 139, 180, 128, 316, 157, 470, 149, 736, 127, 890, 39, 970, 128, 1128, 153, 1310, 99, 1440, 108, 1891, 136, 2050, 108, 2166, 156, 2354, 142 } },
    { HD_RESULTS, 457.00f, 14.85f, 0xFFFFFFFF, 0xFFF07500, "ENDLESS", { 1510, 108, 1650, 128, 1820, 131, 1980, 99, 2110, 108, 2236, 127, 2376, 127 } },
    { HD_RANKLIST, 201.00f, 14.85f, 0xFFFFFFFF, 0xFFF07500, "RANKING", { 1350, 140, 1486, 156, 1670, 128, 1838, 155, 2010, 39, 2090, 128, 2248, 153 } },
    { HD_SCREEN, 73.00f, 14.85f, 0xFFF07500, 0xFFFFFFFF, "JUDGMENTINDICATOR", { 22, 128, 170, 148, 342, 134, 490, 161, 670, 158, 849, 118, 978, 152, 1141, 146, 1350, 49, 1418, 161, 1590, 141, 1740, 48, 1798, 144, 1929, 170, 2071, 147, 2220, 160, 2391, 150 } },
    { HD_BATTLE, 168.75f, 15.25f, 0xFFFFFFFF, 0xFFF07500, "SAVE&LOAD", { 28, 124, 156, 156, 319, 150, 500, 108, 698, 169, 960, 99, 1079, 151, 1236, 156, 1420, 131 } },
    { HD_BATTLE, 296.00f, 15.00f, 0xFF34C6B6, 0xFFFFFFFF, "-", { 130, 58 } },
    { HD_KEYS, 361.25f, 12.50f, 0xFFBE1D1D, 0xFFFFFFFF, ":", { 1750, 29 } },
    { HD_BATTLE, 7.00f, 14.85f, 0, 0, "EXIT", { 710, 108, 830, 150, 1010, 39, 1071, 136 } },
    { HD_SCREEN, 295.00f, 14.85f, 0, 0, "EXIT", { 390, 108, 510, 150, 690, 39, 751, 136 } },
    { HD_KEYS, 199.00f, 14.85f, 0, 0, "EXIT", { 1670, 108, 1790, 150, 1970, 39, 2031, 136 } },
    { HD_RESULTS, 487.00f, 14.85f, 0, 0, "EXIT", { 1700, 108, 1820, 150, 2000, 39, 2061, 136 } },
    { HD_RANKLIST, 39.00f, 15.75f, 0, 0, "ARCADERANKING", { 320, 153, 488, 136, 636, 139, 782, 153, 950, 133, 1107, 122, 1320, 136, 1461, 153, 1629, 138, 1797, 150, 1967, 45, 2041, 138, 2204, 146 } },
    { HD_RANKLIST, 71.00f, 15.75f, 0, 0, "ARCADEBEATRANKING", { 321, 119, 451, 105, 565, 108, 677, 119, 807, 103, 927, 94, 1104, 104, 1225, 94, 1324, 119, 1434, 105, 1620, 105, 1729, 119, 1859, 107, 1988, 117, 2118, 35, 2174, 107, 2299, 113 } },
    { HD_RANKLIST, 103.00f, 15.75f, 0, 0, "TEAMRANKING", { 320, 134, 471, 120, 598, 151, 764, 164, 1023, 134, 1162, 151, 1328, 136, 1494, 148, 1661, 44, 1735, 136, 1896, 144 } },
    { HD_RANKLIST, 135.00f, 15.75f, 0, 0, "SINGLERANKING", { 326, 128, 476, 44, 550, 136, 710, 144, 880, 114, 1013, 120, 1223, 134, 1362, 151, 1528, 136, 1694, 148, 1862, 44, 1936, 136, 2096, 144 } },
    { HD_RANKLIST, 167.00f, 15.75f, 0, 0, "ENDLESSRANKING", { 340, 118, 480, 134, 644, 129, 797, 112, 928, 118, 1060, 126, 1200, 126, 1417, 132, 1554, 149, 1717, 134, 1881, 146, 2046, 43, 2120, 134, 2278, 142 } },
    { HD_RANKLIST, 199.00f, 14.85f, 0, 0, "EXIT", { 390, 108, 510, 150, 690, 39, 751, 136 } },
    { HD_WHEEL, 406.00f, 20.85f, 0, 0, "RANKING", { 376, 196, 577, 213, 812, 190, 1040, 215, 1278, 62, 1382, 190, 1608, 205 } },
    { HD_WHEEL, 471.00f, 20.85f, 0, 0, "PRACTICE", { 350, 170, 551, 197, 747, 214, 976, 197, 1188, 185, 1401, 62, 1502, 196, 1725, 168 } },
    { HD_CSET, 52.90f, 21.85f, 0, 0, "CHARACTERSETTING", { 510, 120, 660, 129, 806, 157, 970, 130, 1106, 157, 1270, 120, 1420, 118, 1560, 108, 1700, 130, 1906, 115, 2050, 108, 2190, 118, 2330, 118, 2470, 39, 2538, 129, 2698, 132 } },
    { HD_CSET, 116.90f, 21.85f, 0, 0, "CHARACTERSETTING", { -2050, 120, -1900, 129, -1754, 157, -1590, 130, -1454, 157, -1290, 120, -1140, 118, -1000, 108, -860, 130, -654, 115, -510, 108, -370, 118, -230, 118, -90, 39, -22, 129, 138, 132 } },
    { HD_CSET, 9, 15, 0xFF34C6B6, 0xFFFFFFFF, "YES", { 330, 138, 499, 118, 656, 127 } }, { HD_CSET, 9, 15, 0xFF8E8E8E, 0xFFFFFFFF, "NO", { 900, 120, 1040, 140 } },
    { HD_CSET, 9, 15, 0xFF8E8E8E, 0xFFFFFFFF, "YES", { 1290, 138, 1459, 118, 1616, 127 } }, { HD_CSET, 9, 15, 0xFF34C6B6, 0xFFFFFFFF, "NO", { 1860, 120, 2000, 140 } },
    { HD_CSET, 135, 14.85f, 0, 0, "EXIT", { 1670, 108, 1790, 150, 1970, 39, 2031, 136 } },
    { HD_CHALLENGE, 53, 22, 0, 0, "CHALLENGE", { 800, 190, 1030, 180, 1240, 210, 1480, 150, 1670, 150, 1860, 160, 2060, 180, 2280, 200, 2520, 160 } }, { HD_CHALLENGE, 117, 22, 0, 0, "E", { -40, 160 } },
    { HD_CHALLENGE, 103, 14.85f, 0, 0, "EXIT", { 1670, 108, 1790, 150, 1970, 39, 2031, 136 } },
    { HD_COMMAND, 279, 14.85f, 0, 0, "EXIT", { 390, 108, 510, 150, 690, 39, 751, 136 } },
    { HD_GALLERY, 231, 14.85f, 0, 0, "EXIT", { 390, 108, 510, 150, 690, 39, 751, 136 } },
    { HD_GALLERY, 105, 14.85f, 0xFFFFFFFF, 0xFFF07500, "ARTWORK", { 1296, 156, 1480, 140, 1622, 136, 1828, 210, 2032, 155, 2220, 140, 2380, 150 } },
    { HD_GALLERY, 137, 14.85f, 0xFFFFFFFF, 0xFFF07500, "CHARACTERENDING", { 165, 147, 340, 129, 486, 156, 670, 140, 806, 156, 975, 147, 1131, 136, 1290, 108, 1430, 140, 1670, 108, 1810, 128, 1980, 131, 2140, 39, 2220, 128, 2378, 153 } },
    { HD_GALLERY, 169, 14.85f, 0xFFFFFFFF, 0xFFF07500, "12345678", { 50, 78, 353, 112, 673, 112, 984, 119, 1313, 105, 1633, 112, 1953, 110, 2273, 116 } },
    { HD_GALLERY, 201, 14.85f, 0xFF838383, 0xFF3B3B3B, "12345678", { 50, 78, 353, 112, 673, 112, 984, 119, 1313, 105, 1633, 112, 1953, 110, 2273, 116 } },
    /* the menu of PRACTICE */
    { HD_PRACTICE, 9, 15, 0xFF34C6B6, 0xFFFFFFFF, "YES", { 340, 120, 500, 120, 660, 120 } },
    { HD_PRACTICE, 9, 15, 0xFF8E8E8E, 0xFFFFFFFF, "NO", { 900, 120, 1060, 120 } },
    { HD_PRACTICE, 9, 15, 0xFF8E8E8E, 0xFFFFFFFF, "YES", { 1300, 120, 1460, 120, 1620, 120 } },
    { HD_PRACTICE, 9, 15, 0xFF34C6B6, 0xFFFFFFFF, "NO", { 1860, 120, 2020, 120 } },
    { HD_PRACTICE, 42, 15, 0xFFF07500, 0xFFFFFFFF, "STAGESELECTLIFE", { 40, 130, 170, 150, 310, 170, 490, 160, 660, 130, 880, 130, 1020, 130, 1160, 120, 1300, 130, 1440, 140, 1590, 150, 1960, 120, 2090, 50, 2160, 120, 2290, 130 } },
    { HD_PRACTICE, 74, 15, 0xFFF07500, 0xFFFFFFFF, "COMMANDCOUNTER", { 40, 140, 190, 160, 360, 180, 560, 180, 730, 170, 910, 160, 1080, 140, 1320, 140, 1470, 160, 1640, 160, 1820, 160, 1980, 150, 2130, 130, 2280, 150 } },
    { HD_PRACTICE, 106, 15, 0xFFF07500, 0xFFFFFFFF, "KEYSETTINGGAUGE", { 40, 170, 210, 130, 340, 170, 590, 130, 730, 130, 860, 150, 1010, 150, 1160, 50, 1230, 160, 1410, 160, 1640, 160, 1790, 170, 1970, 160, 2140, 160, 2310, 130 } },
    { HD_PRACTICE, 138, 15, 0xFFF07500, 0xFFFFFFFF, "CHARACTERSELECT", { 40, 140, 190, 160, 350, 170, 520, 150, 660, 170, 840, 140, 980, 150, 1140, 130, 1280, 150, 1510, 130, 1650, 130, 1790, 120, 1930, 130, 2070, 140, 2220, 150 } },
    { HD_PRACTICE, 170, 15, 0xFFF07500, 0xFFFFFFFF, "CONTROLATTACK", { 40, 140, 190, 160, 360, 160, 530, 150, 680, 150, 840, 160, 1010, 120, 1300, 170, 1470, 150, 1620, 150, 1750, 170, 1930, 140, 2080, 170 } },
    { HD_PRACTICE, 202, 15, 0xFFF07500, 0xFFFFFFFF, "AUTOCHARACTER", { 20, 170, 200, 160, 360, 150, 510, 160, 760, 140, 910, 160, 1070, 170, 1240, 150, 1380, 170, 1560, 140, 1710, 150, 1860, 130, 2000, 150 } },
    { HD_PRACTICE, 234, 15, 0xFFF07500, 0xFFFFFFFF, "SELECTBUTTON", { 40, 130, 180, 130, 320, 120, 460, 130, 600, 140, 750, 150, 970, 140, 1120, 160, 1290, 150, 1430, 150, 1590, 160, 1760, 160 } },
    { HD_PRACTICE, 266, 15, 0xFFF07500, 0xFFFFFFFF, "ACTIONGUARD", { 20, 170, 200, 140, 340, 150, 500, 50, 570, 160, 740, 160, 1000, 160, 1170, 160, 1320, 170, 1500, 150, 1650, 140 } },
    { HD_PRACTICE, 297, 15, 0, 0, "GAMESTART", { 220, 150, 370, 170, 550, 180, 740, 130, 950, 130, 1090, 150, 1230, 170, 1390, 160, 1550, 150 } },
    { HD_PRACTICE, 329, 15, 0, 0, "GAMEEXIT", { 290, 150, 440, 170, 620, 180, 810, 130, 1020, 130, 1150, 170, 1320, 50, 1390, 150 } },
    { HD_PRACTICE, 426, 15, 0xFF34C6B6, 0xFFFFFFFF, "0123456789,.+-", { 20, 120, 190, 90, 340, 120, 500, 120, 660, 120, 820, 120, 980, 120, 1140, 120, 1300, 120, 1460, 120, 1620, 50, 1780, 50, 1940, 110, 2120, 70 } },
    { HD_PRACTICE, 458, 15, 0xFF34C6B6, 0xFFFFFFFF, "ABCDEFGHIJKLMN", { 20, 120, 180, 120, 340, 120, 500, 120, 660, 120, 830, 110, 980, 120, 1140, 120, 1340, 40, 1460, 120, 1620, 120, 1780, 110, 1940, 120, 2100, 120 } },
    { HD_PRACTICE, 490, 15, 0xFF34C6B6, 0xFFFFFFFF, "OPQRSTUVWXYZ!?", { 20, 120, 180, 120, 340, 120, 500, 120, 660, 120, 820, 120, 980, 120, 1140, 120, 1300, 120, 1460, 120, 1620, 120, 1780, 120, 1970, 50, 2100, 120 } },
    { HD_PRACTICE, 235, -11, 0xFFF07500, 0xFFFFFFFF, "SELECTBUTTONTODEFAULT", { 110, 80, 210, 80, 310, 70, 400, 80, 500, 90, 600, 90, 760, 90, 870, 100, 980, 90, 1080, 90, 1190, 100, 1310, 100, 1480, 90, 1590, 100, 1760, 90, 1870, 80, 1970, 70, 2050, 110, 2170, 100, 2290, 70, 2370, 90 } },      /* this one goes up: from the line 512, and y is its left */
    { HD_FACES, 424.85f, 15.15f, 0xFFBE1D1D, 0xFFFFFFFF, "01234567", { 110, 109, 442, 78, 750, 112, 1071, 112, 1381, 119, 1716, 102, 2030, 112, 2345, 110 } },
    { HD_FACES, 457, 15.1f, 0xFFBE1D1D, 0xFFFFFFFF, "89+-/AB:", { 106, 116, 428, 110, 752, 104, 1092, 54, 1409, 60, 1635, 158, 1960, 129, 2380, 40 } },
    { HD_FACES, 489, 14.85f, 0xFFFFFFFF, 0xFFF07500, "CHARACTERSELECT", { 78, 142, 240, 159, 399, 171, 580, 151, 718, 172, 898, 142, 1051, 146, 1210, 128, 1361, 150, 1588, 135, 1740, 128, 1890, 120, 2030, 128, 2178, 142, 2331, 146 } },
};
#define NAMED (int)(sizeof name / sizeof *name)

/* the letters of the names that are in a piece of a sheet: part is what they have of each new dot */
static int letters(int which, int x, int y, int w, int h, int times, unsigned ink, unsigned around, float *part)
{
    int W = w * times, H = h * times, i, k, j;
    float *turn = calloc((W + 2) * H, sizeof *turn);

    if (!turn) return 0;
    for (i = 0; i < NAMED; i++) for (k = 0; name[i].sheet == which && name[i].ink == ink && name[i].around == around && name[i].text[k]; k++) {
        const char *s = letter[(unsigned char)name[i].text[k]];
        char *end, how;
        int up = name[i].h < 0;             /* it goes up, its top at the left */
        float left = name[i].at[k * 2] / 10.0f - x, top = name[i].y - y, across = name[i].at[k * 2 + 1] / 10.0f / strtol(s, &end, 10), down = fabsf(name[i].h) / 210.0f;
        PT first = { 0, 0 }, now = { 0, 0 }, p[3];
        if (up) { if (w != 32) continue; left += x, top += y - x; }
        else if (top + name[i].h * 1.2f <= 0 || top >= h || left >= w || left + name[i].at[k * 2 + 1] / 10.0f <= 0) continue;
        for (;;) {
            for (s = end; *s == ' '; s++) {}
            how = *s;
            if (how == 'M' || !how) edge(turn, W, H, now, first, times, times);
            if (!how) break;
            for (end = (char *)s + 1, j = 0; j < (how == 'C' ? 3 : 1); j++) p[j].x = left + strtol(end, &end, 10) * across, p[j].y = top + strtol(end, &end, 10) * down;
            if (up) for (j = 0; j < (how == 'C' ? 3 : 1); j++) { float t = p[j].x; p[j].x = p[j].y, p[j].y = 512 - y - t; }
            if (how == 'M') first = p[0];
            else if (how == 'L') edge(turn, W, H, now, p[0], times, times);
            else {
                PT from = now, to = now;
                for (j = 1; j <= 16; j++, from = to) {
                    float t = j / 16.0f, u = 1 - t, a = u * u * u, b = 3 * u * u * t, c = 3 * u * t * t, d = t * t * t;
                    to.x = a * now.x + b * p[0].x + c * p[1].x + d * p[2].x; to.y = a * now.y + b * p[0].y + c * p[1].y + d * p[2].y;
                    edge(turn, W, H, from, to, times, times);
                }
                p[0] = p[2];
            }
            now = p[0];
        }
    }
    filled(turn, W, H, part);
    free(turn);
    return 1;
}

/* ---- by geometry ----
 * The main menu's buttons, the ends of its title and its wheel are straight lines and circles: they are drawn as such. The numbers are
 * places in the sheet, in its dots */
static float square(float v) { return v * v; }
/* how far from the edge of a disc, and of a bar with round ends from x0 to x1 (their ends included), as thick as 2 r; less than 0: in it */
static float disc(float x, float y, float cx, float cy, float r) { return sqrtf(square(x - cx) + square(y - cy)) - r; }
static float bar(float x, float y, float x0, float x1, float cy, float r)
{
    float c = x < x0 + r ? x0 + r : x > x1 - r ? x1 - r : x;
    return disc(x, y, c, cy, r);
}
static float box(float x, float y, float x0, float x1, float y0, float y1)
{
    float a = x0 - x > x - x1 ? x0 - x : x - x1, b = y0 - y > y - y1 ? y0 - y : y - y1;
    return a > b ? a : b;
}

typedef struct { float r, g, b, a, sharp; } PAINT;         /* the colours already by a */
static float part_of(const PAINT *p, float far) { float v = 0.5f - far * p->sharp; return v < 0 ? 0 : v > 1 ? 1 : v; }
static void put(PAINT *p, float far, unsigned ink)          /* over what there is */
{
    float v = part_of(p, far);
    p->r += ((ink >> 16 & 255) - p->r) * v; p->g += ((ink >> 8 & 255) - p->g) * v; p->b += ((ink & 255) - p->b) * v; p->a += (1 - p->a) * v;
}
static void cut(PAINT *p, float far) { float v = 1 - part_of(p, far); p->r *= v; p->g *= v; p->b *= v; p->a *= v; }
#define DARK 0xFF3A3A3A
#define SHADE 0xFF6C6C6C
#define COLOURED 6                      /* colours of the texts of one piece, at the most */
#define FAR 1000                        /* it goes on out of the piece */

static float rounded(float x, float y, float x0, float x1, float y0, float y1, float r)
{
    float a = fabsf(x - (x0 + x1) / 2) - (x1 - x0) / 2 + r, b = fabsf(y - (y0 + y1) / 2) - (y1 - y0) / 2 + r, in = a > b ? a : b;
    return hypotf(a > 0 ? a : 0, b > 0 ? b : 0) + (in < 0 ? in : 0) - r;
}
static unsigned mixed(unsigned a, unsigned b, float t)
{
    unsigned c = 0xFF;
    int i;
    t = t < 0 ? 0 : t > 1 ? 1 : t;
    for (i = 16; i >= 0; i -= 8) c = c << 8 | (unsigned)((a >> i & 255) * (1 - t) + (b >> i & 255) * t + 0.5f);
    return c;
}
static float both(float a, float b) { return a > b ? a : b; }         /* inside the two */
/* the circle and the cross of the buttons, with their middle there */
static void circle(PAINT *p, float x, float y, float cx, float cy)
{
    float far = disc(x, y, cx, cy, 0);
    put(p, far - 10.1f, BLACK); put(p, far - 8.9f, mixed(0xFFB70404, 0xFFF06E6E, (y - cy + 9) / 18)); put(p, far - 3.9f, BLACK); cut(p, far - 2.7f);
}
static void cross(PAINT *p, float x, float y, float cx, float cy)
{
    float a = (fabsf(x - cx) + fabsf(y - cy)) / 2, u = fabsf(x - cx) - (a > 5.4f ? 5.4f : a), v = fabsf(y - cy) - (a > 5.4f ? 5.4f : a), far = hypotf(u, v);
    put(p, far - 4.5f, BLACK); put(p, far - 3.3f, mixed(0xFF004CDB, 0xFF86CCE6, (y - cy + 9) / 18));
}
/* where the game has the one of yes and the one of no: with the other CONFIRM BUTTON it is the other way (hd_buttons) */
enum { CROSSED = 1, XBOX = 2 };                             /* XBOX: those of an Xbox gamepad, over_signs */
static int signs_are, signs_made;
static int has_signs(int which) { return which == HD_CHALLENGE || which == HD_RESULTS || which == HD_GALLERY || which == HD_COMMAND || which == HD_ORDER || which == HD_KEYS || which == HD_CSET || which == HD_EDIT || which == HD_SERVICE; }
static int says(int which) { return which == HD_ORDER || which == HD_KEYS || which == HD_CSET || which == HD_SERVICE ? XBOX : CROSSED | XBOX; }         /* what changes there: in those two it is not of yes and no */
static void sign_o(PAINT *p, float x, float y, float cx, float cy) { if (!(signs_made & XBOX)) (signs_made & CROSSED ? cross : circle)(p, x, y, cx, cy); }
static void sign_x(PAINT *p, float x, float y, float cx, float cy) { if (!(signs_made & XBOX)) (signs_made & CROSSED ? circle : cross)(p, x, y, cx, cy); }

/* those of COMMAND, flat and smaller, and the two dots after each */
#define ROW_EDGE 0xFF686868
#define EDIT_GREY 0xFFAAAAAA
static void command_signs(PAINT *p, float x, float y)
{
    int low = y >= 256, i;
    float cy = low ? 264 : 248, a = x - 8, b = y - cy, u = fabsf(a - b), v = fabsf(a + b), far;

    if (x >= 16) { for (i = 0; i < 2; i++) { float d = box(x, y, 27, 30, cy - (i ? -2 : 5), cy + (i ? 5 : -2)); put(p, d - 1, ROW_EDGE); put(p, d, 0xFFCCCCCC); } return; }
    if (signs_made & XBOX) return;
    if (low == !(signs_made & CROSSED)) {
        far = both((u < v ? u : v) * 0.7071f - 2.2f, both(fabsf(a), fabsf(b)) - 7);
        put(p, far - 1, ROW_EDGE); put(p, far, 0xFF49D6FF);
    } else { far = hypotf(a, b); put(p, far - 8, ROW_EDGE); put(p, far - 7, 0xFFFF7878); put(p, far - 3.6f, ROW_EDGE); cut(p, far - 2.6f); }
}

static void sign_pad(PAINT *p, float x, float y, float cx, float cy)
{
    int i;
    float far = FAR;
    for (i = 0; i < 4; i++) {                   /* each arm ends in a point at the middle */
        float along = i == 0 ? x - cx : i == 1 ? cx - x : i == 2 ? y - cy : cy - y, aside = fabsf(i < 2 ? y - cy : x - cx), d = (aside - along + 1.8f) * 0.7071f;
        if (aside - 3.1f > d) d = aside - 3.1f;
        if (along - 9 > d) d = along - 9;
        if (d < far) far = d;
    }
    put(p, far - 1.2f, BLACK); put(p, far, mixed(0xFF707070, 0xFFDCDCDC, (y - cy + 9) / 18));
}
/* the triangle and the square: of the line round them, how far; and its hole */
static void sign_hole(PAINT *p, float far, float thick, float t, unsigned top, unsigned low)
{
    put(p, far - 1.2f, BLACK); put(p, far, mixed(top, low, t)); put(p, far + thick, BLACK); cut(p, far + thick + 1.3f);
}
static void sign_triangle(PAINT *p, float x, float y, float cx, float cy)
{
    float side = (fabsf(x - cx) - 1 - (y - cy + 9) * 0.4444f) * 0.9138f, far = fabsf(y - cy) - 9;
    if (!(signs_made & XBOX)) sign_hole(p, side > far ? side : far, 3.3f, (y - cy + 9) / 18, 0xFF14B414, 0xFF9CE69C);
}
static void sign_square(PAINT *p, float x, float y, float cx, float cy) { if (!(signs_made & XBOX)) sign_hole(p, box(x, y, cx - 9, cx + 9, cy - 9, cy + 9), 5, (y - cy + 9) / 18, 0xFF9A28BA, 0xFFDC9CE6); }
/* what frames each picture of GALLERY: from cx0 to cx1 */
static void frame(PAINT *p, float x, float y, float cx0, float cx1, float cy, unsigned out, unsigned line, unsigned in)
{
    float far = bar(x, y, cx0 - 25, cx1 + 25, cy, 25), high = fabsf(y - cy) - 25;
    put(p, both(far - 4, high), out);
    put(p, far, BLACK); put(p, far + 2, line); put(p, far + 3, in);
}

/* a button's edge, 2 dots thick, at a line of the sheet. The one with VS is 4 dots lower, and begins at x0 */
static void button(PAINT *p, float x, float y) { put(p, bar(x, y, 1, 255, 14, 14), DARK); cut(p, bar(x, y, 3, 253, 14, 12)); }

static float box_round(float x, float y, float x0, float x1, float y0, float y1, float r)
{
    float cx = x < x0 + r ? x0 + r : x > x1 - r ? x1 - r : x, cy = y < y0 + r ? y0 + r : y > y1 - r ? y1 - r : y;
    return x == cx && y == cy ? -r : disc(x, y, cx, cy, r);
}

/* ---- what the lives, the power and the faces go in ----
 * It is on the signs' sheet: straight lines and circles, measured on the game's. A place in it, as the game has it: the ring of the face in
 * play, the two small ones (or one, when they go one by one: its picture is 104 dots lower), the bars. Where the faces show, the black goes
 * a little further in, over their own edge, that has steps */
#define PALE 0xFFFFFFE7
#define SHADOW 0xFF94947B
static float slant(float x, float y, float x0, float y0, float slope) { return (x - x0 - (y - y0) * slope) / sqrtf(1 + slope * slope); }    /* right of a line: more than 0 */

/* the ring, pale at one side and of the player's colour at the other, with a black line between them. side: 1, the colour at its right */
static void ring(PAINT *p, float x, float y, float cx, float cy, float r, float black, float hole, const float cuts[4], float y0, float y1, int side, unsigned ink)
{
    float line = y < cy ? slant(x, y, cuts[0], y0, cuts[1]) : slant(x, y, cuts[2], y1, cuts[3]), in = disc(x, y, cx, cy, r);

    put(p, both(in, side * line - 0.5f), PALE);             /* under the black line: no pale edge around the colour */
    put(p, both(in, -side * line - 0.5f), ink);
    put(p, both(in, fabsf(line) - 1.08f), BLACK);
    put(p, disc(x, y, cx, cy, black), BLACK);
    cut(p, disc(x, y, cx, cy, hole));
}

static void small_ring(PAINT *p, float x, float y, float cx, float cy)
{
    put(p, disc(x, y, cx + 0.1f, cy - 0.1f, 20.8f), PALE); put(p, disc(x, y, cx, cy, 17), BLACK); cut(p, disc(x, y, cx, cy, 13.7f));
}

static int hud(float x, float y, PAINT *p)                  /* 0: it is not of those */
{
    static const float large[4] = { 252.95f, 0.514f, 259.09f, -0.394f }, red[4] = { 347.04f, -0.515f, 340.87f, 0.391f },
        power[4] = { 170.1f, 0.548f, 174.53f, -0.414f }, power_red[4] = { 253.4f, -0.548f, 248.51f, 0.43f };
    float far, a;

    if (y < 202 && x < 300) {
        int one = y > 100;
        if (one) y -= 104;
        far = disc(x, y, 274.3f, 47.55f, 0);
        put(p, box(x, y, 143.3f, 240, 19, 20), PALE);                           /* the thin line over the bars */
        a = ((x - 131) + (y - 32)) * 0.7071f;
        put(p, both(fabsf(a) - 0.42f, both(y - 32.5f, 19 - y)), PALE);
        if (one) {                                                              /* and under them */
            put(p, box(x, y, 116.5f, 210, 67, 68), PALE);
            put(p, both(fabsf(slant(x, y, 116.5f, 67.5f, 2)) - 0.42f, both(53 - y, y - 68)), PALE);
            put(p, both(-slant(x, y, 142.5f, 53, 1.88f), both(box(x, y, 140, 215, 52, 62), -FAR)), PALE);
            put(p, box(x, y, 173, 199, 55, 56), SHADOW);
        }
        put(p, box_round(x, y, 177, 245, 25, 40, 2), PALE);                     /* the small bar */
        put(p, box(x, y, 183, 240, 27, 32), BLACK);
        cut(p, both(box(x, y, 185, 240, 28, 31), 50.9f - far));
        a = y < 42.5f ? 7.05f - 4.1f * square((42.5f - y) / 10.5f) : 7.05f;     /* the life */
        put(p, both(a - x, box(x, y, 0, 245, 32, 50)), PALE);
        put(p, box(x, y, 16, 240, 35, 47), BLACK);
        cut(p, box(x, y, 18, 225.2f, 37, 45));
        if (!one) put(p, both(disc(x, y, 112.1f, 64.4f, 22.5f), y - 47), BLACK);
        put(p, both(disc(x, y, 219.1f, 63.4f, 22.5f), y - 47), BLACK);
        if (one) put(p, box(x, y, 7, 215, 52, 54), PALE);
        else {                                                                  /* those of the two who wait */
            put(p, box(x, y, 7, 215, 52, 54), PALE); put(p, box(x, y, 23, 215, 52, 64), PALE);
            put(p, box(x, y, 25, 210, 54, 62), BLACK);
            cut(p, both(box(x, y, 27, 210, 56, 60), both(23.1f - disc(x, y, 112.1f, 64.4f, 0), 23.1f - disc(x, y, 219.1f, 63.4f, 0))));
        }
        a = far - (y > 35 && y < 47 ? 46.4f : 47.5f);
        put(p, both(a, x - 250), PALE);
        /* the game's has there a shadow of the small one, cut straight: a grey triangle. Here the pale ring is whole */
        if (!one) small_ring(p, x, y, 112, 64.5f);
        small_ring(p, x, y, 219, 63.5f);
        if (x > 225) {
            PAINT q = *p;
            ring(p, x, y, 274.3f, 47.55f, 47.5f, 36.05f, 31.7f, large, 4, 82, 1, 0xFF4A73F7);
            if (far > 36.6f && (x < 246 || (y > 35 && y < 60 && x < 260))) *p = q;                 /* its pale part is there already, with what goes over it */
        }
    } else if (y < 100 && x < 356) ring(p, x, y, 325.86f, 47.55f, 47.5f, 36.05f, 31.7f, red, 4, 82, -1, 0xFFEF3152);
    else if (x > 298 && x < 338 && y > 100 && y < 176) {                        /* who has won */
        a = disc(x, y, 320, y < 138 ? 119.55f : 159.55f, 0);
        put(p, a - 16.1f, BLACK); put(p, a - 13.7f, y < 138 ? 0xFF4A73F7 : 0xFFF73152);
    } else if (y >= 176 && y < 186 && x > 300 && x < 332) put(p, disc(x, y, x < 314 ? 307.5f : 323.5f, 179.5f, 3.6f), x < 314 ? 0xFF39295A : 0xFFFFFFFF);
    else if (y >= 206 && y < 218 && x > 262 && x < 292) put(p, disc(x, y, x < 276 ? 267.5f : 283.5f, 211.5f, 3.6f), x < 276 ? 0xFF007BFF : 0xFFFFD600);
    else if (y >= 204 && y < 258 && x < 300) {
        unsigned top = sheet[HD_SIGNS].dots[206 * sheet[HD_SIGNS].w + 181];     /* the PS2 version's is two dots higher */
        if (top == EMPTY || !top) y -= 2;
        if (x > 262) put(p, disc(x, y, 278.84f, 237.17f, 15.26f), BLACK);
        else if (x > 212) ring(p, x, y, 241.6f, 229.48f, 23.45f, 15.95f, 13.5f, power_red, 209, 245, -1, 0xFFEF3152);
        else {
            far = disc(x, y, 181.37f, 229.48f, 0);
            put(p, box_round(x, y, 50, 160, 220, 229, 1.4f), PALE);
            put(p, box(x, y, 53, 135, 222, 227), BLACK); cut(p, box(x, y, 54, 134, 223, 226));
            put(p, box_round(x, y, 4, 176, 231, 244, 2.6f), PALE);
            put(p, box(x, y, 8, 156, 233, 242), BLACK); cut(p, box(x, y, 10, 154, 235, 240));
            put(p, disc(x, y, 143.5f, 224.5f, 8.6f), PALE);
            {
                PAINT q = *p;
                ring(p, x, y, 181.37f, 229.48f, 23.45f, 15.95f, 13.5f, power, 209, 245, 1, 0xFF2973E7);
                if (far > 16.5f && x < 166) { *p = q; put(p, far - 23.45f, PALE); }
            }
            a = disc(x, y, 156.5f, 224.5f, 0);
            if (far > 17 && y > 229) put(p, both(a - 10.4f, both(far - 23.45f, 156 - x)), 0xFFCECEBD);
            put(p, a - 8.6f, PALE);
            for (a = 143.5f; a < 160; a += 13) put(p, disc(x, y, a, 224.5f, 5), BLACK), cut(p, disc(x, y, a, 224.5f, 3.75f));
        }
    } else return 0;
    return 1;
}

static int drawn(int which, float x, float y, PAINT *p)     /* 0: it is not of those */
{
    if (which == HD_NAMES && y < 32) {
        float end = x < 96 ? 79 : x < 160 ? 143 : 207;
        if (x < 32) { put(p, -1, BLACK); return 1; }
        put(p, bar(x, y, -FAR, end, 18, 14), DARK);
        if (x >= 96 && x < 160) put(p, bar(x, y, -FAR, end - 2, 18, 12), ORANGE); else cut(p, bar(x, y, -FAR, end - 2, 18, 12));
    } else if (which == HD_NAMES && y < 448) {
        int row = (int)y / 32;
        y -= row * 32;
        if (row < 7 && row % 2) {               /* over the one with VS */
            put(p, bar(x, y, 12.5f, FAR, 18, 14), DARK);
            cut(p, bar(x, y, 14.5f, FAR, 18, 12));
            cut(p, bar(x, y, 1, 255, 14, 14));
            { PAINT q = { 0, 0, 0, 0, p->sharp }; button(&q, x, y); p->r += q.r; p->g += q.g; p->b += q.b; p->a += q.a; }
        } else button(p, x, y);
        if (row < 7 && row % 2 == 0) {          /* under it, and it is the one chosen */
            put(p, bar(x, y, 12.5f, FAR, 18, 14), DARK);
            put(p, bar(x, y, 14.5f, FAR, 18, 12), ORANGE);
        }
    } else if (which == HD_NAMES) {             /* what they are filled with */
        int low = y >= 480;
        y -= low ? 480 : 448;
        if (x >= 160) put(p, bar(x, y, 162, 254, 14, 13), low ? ORANGE : SHADE);
        else if (low) { put(p, bar(x, y, 2, 94, 14, 13), SHADE); cut(p, bar(x, y, 12.5f, FAR, 18, 14)); cut(p, 87 - x); }
        else { put(p, bar(x, y, 2, 94, 14, 13), SHADE); put(p, bar(x, y, 13.5f, 142, 18, 13), SHADE); }
    } else if (which == HD_WHEEL && x < 64 && y >= 32 && y < 160) {        /* the ends of the title: the right one is the left one, seen in a mirror */
        if (y >= 96) y -= 64, x = 64 - x;
        put(p, bar(x, y, 17, FAR, 64, 28), ORANGE);
        put(p, bar(x, y, 21.6f, FAR, 64, 25), 0xFFFFFFFF);
        put(p, bar(x, y, 38.5f, FAR, 64, 22), ORANGE);
    } else if (which == HD_WHEEL && y >= 192) {        /* between them: each screen's name */
        y -= (int)y / 64 * 64;
        put(p, box(x, y, -FAR, FAR, 4, 60), ORANGE);
        put(p, box(x, y, -FAR, FAR, 7, 57), 0xFFFFFFFF);
        put(p, box(x, y, -FAR, FAR, 10, 54), ORANGE);
    } else if (which >= HD_BATTLE && which <= HD_FACES) {       /* a button's place, and those that go behind it; what tells a line from the others */
        static const struct { short sheet, y0, y1; short x0, x1; float cy, r; unsigned ink; } round[] = {
            { HD_BATTLE, 320, 352, 2, 94, 334, 13, ORANGE }, { HD_BATTLE, 352, 384, 2, 94, 366, 13, SHADE }, { HD_BATTLE, 0, 32, 33, 159, 14, 14, 0 },
            { HD_SCREEN, 320, 352, 2, 94, 334, 13, ORANGE }, { HD_SCREEN, 320, 352, 98, 190, 334, 13, SHADE }, { HD_SCREEN, 288, 320, 1, 127, 302, 14, 0 },
            { HD_SCREEN, 96, 128, 162, 254, 113, 12, ORANGE }, { HD_SCREEN, 96, 128, 171, 245, 113, 10, WHITE },
            { HD_KEYS, 128, 160, 162, 254, 142, 13, ORANGE }, { HD_KEYS, 160, 192, 162, 254, 174, 13, SHADE }, { HD_KEYS, 192, 224, 129, 255, 206, 14, 0 },
            { HD_KEYS, 224, 256, 162, 254, 241, 12, ORANGE }, { HD_KEYS, 224, 256, 171, 245, 241, 10, WHITE },
            { HD_RESULTS, 0, 32, 34, 126, 14, 13, SHADE }, { HD_RESULTS, 32, 64, 34, 126, 46, 13, ORANGE }, { HD_RESULTS, 448, 512, 8, 120, 480, 24, WHITE }, { HD_RESULTS, 480, 512, 129, 255, 494, 14, 0 },
            { HD_RANKLIST, 0, 32, 66, 158, 14, 13, SHADE }, { HD_RANKLIST, 0, 32, 162, 254, 14, 13, ORANGE }, { HD_RANKLIST, 192, 224, 1, 127, 206, 14, 0 }, { HD_RANKLIST, 304, 320, 0, 256, 312, 8, 0xFFFFAF4C },
            { HD_PRACTICE, 352, 384, 2, 94, 369, 13, SHADE }, { HD_PRACTICE, 384, 416, 2, 94, 401, 13, ORANGE }, { HD_PRACTICE, 384, 416, 98, 190, 401, 12, ORANGE }, { HD_PRACTICE, 384, 416, 107, 181, 401, 10, WHITE },
            { HD_COMMAND, 240, 272, 162, 254, 254, 13, ORANGE }, { HD_COMMAND, 272, 304, 162, 254, 286, 13, SHADE }, { HD_COMMAND, 272, 304, 1, 127, 286, 14, 0 }, { HD_COMMAND, 304, 320, 0, 256, 312, 8, 0xFFFFAF4C },
            { HD_GALLERY, 0, 32, 66, 158, 14, 13, SHADE }, { HD_GALLERY, 0, 32, 162, 254, 14, 13, ORANGE }, { HD_GALLERY, 224, 256, 1, 127, 238, 14, 0 }, { HD_GALLERY, 256, 288, 1, 127, 270, 14, 0 },
            { HD_CHALLENGE, 0, 32, 66, 158, 14, 13, SHADE }, { HD_CHALLENGE, 0, 32, 162, 254, 14, 13, ORANGE },
            { HD_CSET, 96, 128, 66, 158, 110, 13, SHADE }, { HD_CSET, 96, 128, 162, 254, 110, 13, ORANGE }, { HD_CSET, 128, 160, 129, 255, 142, 14, 0 }, { HD_CSET, 160, 176, 0, 256, 168, 8, 0xFF686868 }, { HD_CSET, 272, 288, 0, 256, 280, 8, 0xFFFFAF4C } };
        int i;
        if (x < 32 && y < 32) put(p, -1, BLACK);
        if (which == HD_CHALLENGE && y >= 32 && y < 160 && (y < 96 || x < 96)) {
            float a = y < 96 ? x : x + 256, b = y < 96 ? y : y - 64;
            put(p, bar(a, b, 17, 335, 64, 28), ORANGE); put(p, bar(a, b, 21.6f, 330.4f, 64, 25), WHITE); put(p, bar(a, b, 38.5f, 313.5f, 64, 22), ORANGE);
        } else if (which == HD_CHALLENGE && y >= 96 && y < 128) { put(p, bar(x, y, 129, 255, 110, 14), DARK); cut(p, bar(x, y, 131, 253, 110, 12)); }
        else if (which == HD_CHALLENGE && y >= 128 && y < 192) {
            static const struct { float r; unsigned ink; } ring[] = { { 22, WHITE }, { 20, ORANGE }, { 18, WHITE }, { 16, ORANGE } };
            if (x < 128 && y < 160) put(p, disc(x, y, 112, 144, 16), BLACK), put(p, disc(x, y, 112, 144, 14), 0xFFA7A7A7);
            else if (x < 128) put(p, disc(x, y, 112, 176, 16), ORANGE);
            else if (x < 192) put(p, disc(x, y, 160, 160, 16), 0xFF979797);
            else { for (i = 0; i < 4; i++) put(p, disc(x, y, 224, 160, ring[i].r), ring[i].ink); cut(p, disc(x, y, 224, 160, 14)); }
        }
        if (which == HD_COMMAND && y >= 240 && y < 272 && x < 32) command_signs(p, x, y);
        if (which == HD_KEYS && y >= 448 && y < 480 && x < 128 && !(signs_made & XBOX)) sign_square(p, x, y, 16, 464), cross(p, x, y, 48, 464), sign_triangle(p, x, y, 80, 464), circle(p, x, y, 112, 464);
        if (which == HD_CHALLENGE && y >= 448) { sign_o(p, x, y, 138, 457.7f); sign_x(p, x, y, 138, 490.2f); }
        if (which == HD_RESULTS && y >= 64 && y < 128 && x < 64) put(p, -1, 0xFF474A47);
        if (which == HD_RESULTS && y >= 128 && y < 256) {
            sign_pad(p, x, y, 10, 146); sign_triangle(p, x, y, 10, 173); sign_square(p, x, y, 120, 173); sign_o(p, x, y, 252, 173);
            sign_o(p, x, y, -4, 237); sign_x(p, x, y, 98.5f, 237);
        }
        if (which == HD_GALLERY && y >= 64 && y < 128) { sign_o(p, x, y, 10, 74); sign_x(p, x, y, 73.5f, 74); if (y >= 96) sign_pad(p, x, y, 10, 106); }
        if (which == HD_GALLERY && y >= 224 && x >= 128) {
            if (y < 288) x < 192 ? frame(p, x, y, 160, 160, 257, 0xFFF3A600, 0xFFF3F3F3, 0xFFF3A600) : frame(p, x, y, 224, 224, 257, WHITE, 0xFFA2A0A1, 0xFFA2A0A1);
            else if (y < 352) frame(p, x, y, 160, 224, 321, 0xFFF3A600, 0xFFF3F3F3, 0xFFF3A600);
            else frame(p, x, y, 160, 224, 385, WHITE, 0xFFA2A0A1, 0xFFA2A0A1);
        } else if (which == HD_GALLERY && y >= 288) {
            if (y < 352) put(p, box(x, y, -FAR, FAR, 296, 298), BLACK), put(p, box(x, y, -FAR, FAR, 344, 346), BLACK);
            else put(p, y < 416 ? box(x, y, -FAR, FAR, 361, 409) : box(x, y, -FAR, FAR, 425, 473), y < 416 ? 0xFF6B6B6B : 0xFF003E96);
        }
        if (which == HD_BACK) put(p, rounded(x, y, 32, 224, 0, 512, 15.9f), ORANGE);
        if (which == HD_BACK || which == HD_BLANK) put(p, rounded(x, y, 35, 221, 3, 509, 13.3f), WHITE);
        if (which == HD_CSET && y >= 32 && y < 160 && (y < 96 || x < 64)) {        /* the title is in two pieces */
            float a = y < 96 ? x : x + 256, b = y < 96 ? y : y - 64;
            put(p, bar(a, b, 17, 319, 64, 28), ORANGE); put(p, bar(a, b, 21.6f, 314.4f, 64, 25), WHITE); put(p, bar(a, b, 38.5f, 297.5f, 64, 22), ORANGE);
        }
        if (which == HD_PRACTICE && y >= 288 && y < 352) { float d = bar(x, y, 1, 191, y < 320 ? 305 : 337, 14); put(p, d, DARK); cut(p, d + 2); }
        if (which == HD_SCREEN && x < 32 && y >= 32 && y < 64) put(p, -1, 0xFF222222);
        for (i = 0; i < (int)(sizeof round / sizeof *round); i++) if (round[i].sheet == which && y >= round[i].y0 && y < round[i].y1) {
            put(p, bar(x, y, round[i].x0, round[i].x1, round[i].cy, round[i].r), round[i].ink ? round[i].ink : DARK);
            if (!round[i].ink) cut(p, bar(x, y, round[i].x0 + 2, round[i].x1 - 2, round[i].cy, round[i].r - 2));
        }
        if (which == HD_RANKLIST && y >= 32 && y < 192) button(p, x, y - (int)y / 32 * 32);
        if (which == HD_KEYS && y >= 96 && y < 128 && x > 222) for (i = 0; i < 2; i++) { float d = box(x, y, 227.8f + i * 13.9f, 237 + i * 14, 113, 115); put(p, d - 1.1f, BLACK); put(p, d, 0xFFCBFFFB); }
    } else if (which == HD_LISTS && y < 32) {
        if (x < 32) put(p, -1, BLACK);
        else if (x < 160) put(p, bar(x, y, 66, 158, 14, 13), SHADE); else put(p, bar(x, y, 162, 254, 14, 13), ORANGE);
    } else if (which == HD_LISTS) {                     /* and the short one, EXIT */
        float end = y >= 352 ? 127 : 255;
        y -= (int)y / 32 * 32;
        put(p, bar(x, y, 1, end, 14, 14), DARK); cut(p, bar(x, y, 3, end - 2, 14, 12));
    } else if (which == HD_WHEEL && x >= 64 && y < 192) {
        static const struct { float r; unsigned ink; } ring[] = { { 82, 0xFFEBEBEB }, { 77.2f, 0xFF6B6B6B }, { 62.5f, 0xFFEBEBEB }, { 58, 0xFF6B6B6B }, { 54.7f, 0xFFEBEBEB } },
            middle[] = { { 48.7f, 0xFF6B6B6B }, { 46.7f, 0xFF79D255 }, { 45.7f, 0xFF9EE482 }, { 30.7f, 0xFF6B6B6B }, { 28.7f, 0xFFFBFAEA } };
        float far, along, aside, neck;
        int i;
        x -= 64;
        far = disc(x, y, 96, 96.5f, 0);
        put(p, disc(x, y, 95.5f, 95.5f, 92.5f), ORANGE);
        put(p, disc(x, y, 95.5f, 95.5f, 90.2f), 0xFFFFFFFF);
        /* the small one, and what joins it */
        along = ((x - 96) * -75 + (y - 96.5f) * 78) / 108.2f; aside = fabsf((x - 96) * 78 + (y - 96.5f) * 75) / 108.2f;
        neck = (aside - (10.2f - (along - 82) * 0.27f)) * 0.965f;
        if (along < 60) neck = FAR; else if (along > 100 && along - 100 > neck) neck = along - 100;
        put(p, neck, 0xFFEBEBEB);
        put(p, disc(x, y, 21, 174.5f, 15.8f), 0xFFEBEBEB);
        put(p, disc(x, y, 21, 174.5f, 12.7f), 0xFF6B6B6B);
        put(p, disc(x, y, 21, 174.5f, 10.3f), 0xFF79D255);
        for (i = 0; i < 5; i++) put(p, far - ring[i].r, ring[i].ink);
        /* its cross, only on the rings */
        neck = box(x, y, 93.5f, 98.5f, -FAR, FAR); aside = box(x, y, -FAR, FAR, 94, 99);
        if (aside < neck) neck = aside;
        if (far - 83 > neck) neck = far - 83;
        if (49.5f - far > neck) neck = 49.5f - far;
        put(p, neck, 0xFFFFFFFF);
        for (i = 0; i < 5; i++) put(p, far - middle[i].r, middle[i].ink);
    } else if (which == HD_SELECT && y < 376 && x < 752) {      /* the ring of light the face goes in. Its colours, by how far they are from the middle */
        static const struct { float r; unsigned ink; } light[] = { { 126, 0xFF000020 }, { 127.5f, 0xFF000052 }, { 129, 0xFF000883 }, { 130, 0xFF0031B4 }, { 131, 0xFF0039CD }, { 131.7f, 0xFF0073D5 },
            { 132.4f, 0xFF00FFDE }, { 135, 0xFF00FFDE }, { 136.5f, 0xFF10FF9C }, { 137.5f, 0xFF20FFA4 }, { 138.5f, 0xFF52FFC5 }, { 139.3f, 0xFFBDFFFF }, { 140.4f, 0xFFD5FFFF }, { 141.3f, WHITE } };
        float r = disc(x, y, x < 376 ? 192.17f : 568.17f, 184.17f, 0), f;
        unsigned c = 0xFF;
        int i, k;
        if (x < 8 && y < 45) { if (y < 16) put(p, -1, sheet[which].dots[0]); else if (y > 24) put(p, -1, BLACK); return 1; }
        if (r > 143) return 1;
        for (i = 1; i < 13 && r > light[i].r; i++) {}
        f = (r - light[i - 1].r) / (light[i].r - light[i - 1].r); f = f < 0 ? 0 : f > 1 ? 1 : f;
        for (k = 16; k >= 0; k -= 8) c = c << 8 | (unsigned)((light[i - 1].ink >> k & 255) * (1 - f) + (light[i].ink >> k & 255) * f + 0.5f);
        put(p, r - 141.2f, c);
    } else if (which == HD_SELECT && x >= 760 && x < 896 && y < 48) {
        float r = disc(x, y, x < 804 ? 780.17f : x < 852 ? 828.17f : 876.17f, 20.17f, 0);
        put(p, r - 20.2f, 0xFFE6FFFF); put(p, r - 19.2f, 0xFF52B4A4); put(p, r - 18.5f, BLACK);
    } else if (which == HD_SELECT && y >= 88) {
        float d = (x - 764.6f + fabsf(y - 96) * 1.92f) * 0.462f;
        put(p, box(x, y, 755, 765, 91, 101), WHITE); put(p, both(d, 755.9f - x), 0xFF101010);
    } else if (which == HD_SELECT) put(p, box_round(x, y, 752, 1021, 48, 84, 10), BLACK);
    else if (which == HD_ORDER && y < 200) put(p, x < 200 ? disc(x, y, 97.17f, 97.17f, 96.8f) : disc(x, y, 220.17f, 172.17f, 11.1f), x < 200 ? 0xFFEEEEE6 : 0xFF7B7B7B);
    else if (which == HD_TIME) { if (y >= 64) { put(p, disc(x, y, 63.67f, 64.8f, 43.3f), WHITE); cut(p, disc(x, y, 63.67f, 64.8f, 32.83f)); } }
    else if (which == HD_SIGNS && hud(x, y, p)) return 1;
    else if (which == HD_SIGNS) {                           /* what is behind ready?, and behind GO */
        if (y < 72) put(p, disc(x, y, 396.55f, 36.45f, 32.3f), BLACK);      /* the game's shows a little at the side of the ring around it: here it is under it */
        else if (x > 512) put(p, disc(x, y, 584, 656, 68.6f), 0xFFFFFFF7), put(p, disc(x, y, 584, 656, 64.05f), 0xFF4A5A5A);
        else put(p, disc(x, y, 398, 660, 73.7f), 0xFF4A5A5A), put(p, disc(x, y, 398, 660, 54.95f), 0xFFFF9C00);
    } else if (which == HD_CLOCK) {                         /* where the bars come to it, a little wider: they end in the game's dots */
        put(p, disc(x, y, 63.55f, 64.45f, y > 48 && y < 66 ? 35.1f : 33.65f), 0xFFFFFFEE); cut(p, disc(x, y, 63.55f, 64.45f, 30.9f)); }
    else if (which == HD_HAND) { put(p, box_round(x, y, 20, 31, 64, 65, 0.2f), WHITE); put(p, box_round(x, y, 96, 107, 64, 65, 0.2f), WHITE); put(p, box_round(x, y, 63, 64, 96, 108, 0.2f), 0xFFFFFFE7); }
    else if (which == HD_CONTINUE) put(p, disc(x, y, 347.17f, 139.17f, 26.75f), 0xFF313131);
    else if (which >= HD_ROUND && which < HD_ROUND + 6) {
        static const unsigned light[6] = { 0xFF77AA, 0x77AAFF, 0xFF0066, 0xFF88BB, 0x3300FF, 0x7799FF };
        unsigned c = light[which - HD_ROUND];
        float far = disc(x, y, which < HD_ROUND + 2 ? 29 : 32, which < HD_ROUND + 2 ? 29 : 32, 0), a, t;
        int k;
        if (which < HD_ROUND + 2) a = 0.21f * (far < 28 ? 1 : far > 29.3f ? 0 : (29.3f - far) / 1.3f), t = far < 28 ? 0 : (far - 28) / 1.3f;      /* a little light around it, whiter and whiter */
        else a = 0.87f * ((31.95f - far) * p->sharp + 0.5f), t = 0;
        a = a < 0 ? 0 : a > 0.87f ? 0.87f : a; t = t > 1 ? 1 : t;
        { float part[3]; for (k = 0; k < 3; k++) part[k] = ((c >> (16 - 8 * k) & 255) * (1 - t) + 255 * t) * a; p->r = part[0]; p->g = part[1]; p->b = part[2]; p->a = a; }
        if (which < HD_ROUND + 2) t = far < 23.3f ? 0 : 0.1f * (far - 23.3f), put(p, far - 26.75f, which == HD_ROUND ? 0xFF000000 | (unsigned)(255 * t) << 16 : 0xFF000000 | (unsigned)(255 * t));
        else put(p, far - 26.15f, BLACK);
    }
    else if (which == HD_MASK) put(p, disc(x, y, 27.18f, 27.2f, 26.65f), 0xFF333333);
    else if (which == HD_COMES) put(p, disc(x, y, 100.17f, 284.17f, 93.95f), 0xFF00FF88);
    else if (which == HD_RANK) { put(p, disc(x, y, 20.17f, 180.17f, 20.2f), 0xFFE6FFFF); put(p, disc(x, y, 20.17f, 180.17f, 19.2f), 0xFF52B4A4); put(p, disc(x, y, 20.17f, 180.17f, 18.5f), BLACK); }
    else if (which == HD_ORDER) {
        int at = (int)x / 152;
        if (y < 352) put(p, disc(x, y, at * 152 + 72.17f, 280.17f, 67.8f), BLACK);
        else if (y > 504) put(p, disc(x, y, 72.17f, 584.17f, 49.4f), BLACK);
        else {
            static const unsigned ink[] = { WHITE, 0xFFFF4A6A, 0xFF4A73FF, 0xFF00FFAC, 0xFFFF9C20, BLACK };
            float r = disc(x, y, at * 152 + 72.17f, 432.17f, 0);
            put(p, r - 66.1f, BLACK);
            if (at < 5) put(p, r - 63.8f, ink[at]), put(p, r - 49.8f, BLACK), put(p, r - 42.1f, ink[at]);
        }
    } else if (which == HD_WHEEL && x < 32 && y < 32) put(p, -1, BLACK);
    else return 0;
    return 1;
}

/* ---- by how much ink ----
 * Where the game's letters do have smooth edges, each dot says how much of it the letter takes: that is made larger, and its half is the edge */
static float part_in(unsigned c, unsigned ink, unsigned paper)
{
    float up = 0, all = 0;
    int k;
    if (!c) return 0;
    for (k = 0; k < 24; k += 8) {
        float d = (int)(ink >> k & 255) - (int)(paper >> k & 255);
        up += ((int)(c >> k & 255) - (int)(paper >> k & 255)) * d; all += d * d;
    }
    up /= all;
    return up < 0 ? 0 : up > 1 ? 1 : up;
}

/* w x h amounts, times larger: between each four dots of a line, and then of a row, by a curve that goes through them */
static int larger(const float *from, int w, int h, int times, float *to)
{
    int W = w * times, H = h * times, x, y, k, c;
    float *mid = malloc(W * h * sizeof *mid), t[MOST][4];

    if (!mid) return 0;
    for (k = 0; k < times; k++) {
        float f = (k + 0.5f) / times - 0.5f;
        if (f < 0) f += 1;
        t[k][0] = ((-0.5f * f + 1) * f - 0.5f) * f; t[k][1] = (1.5f * f - 2.5f) * f * f + 1; t[k][2] = ((-1.5f * f + 2) * f + 0.5f) * f; t[k][3] = (0.5f * f - 0.5f) * f * f;
    }
#define NEAR(v, n) ((v) < 0 ? 0 : (v) >= (n) ? (n) - 1 : (v))
    for (y = 0; y < h; y++) for (x = 0; x < W; x++) {
        float all = 0;
        c = x / times - (x % times * 2 + 1 < times) - 1;
        for (k = 0; k < 4; k++) all += from[y * w + NEAR(c + k, w)] * t[x % times][k];
        mid[y * W + x] = all;
    }
    for (y = 0; y < H; y++) {
        const float *row[4], *f = t[y % times];
        c = y / times - (y % times * 2 + 1 < times) - 1;
        for (k = 0; k < 4; k++) row[k] = mid + NEAR(c + k, h) * W;
        for (x = 0; x < W; x++) to[y * W + x] = row[0][x] * f[0] + row[1][x] * f[1] + row[2][x] * f[2] + row[3][x] * f[3];
    }
    free(mid);
    return 1;
}

/* how far each dot is from the half of `part`, up to `most`, in new dots */
static int away(const float *part, int W, int H, float *to, int most)
{
    int x, y, k;
    float *up = malloc(W * H * sizeof *up);

    if (!up) return 0;
    for (x = 0; x < W; x++) {
        float d = 1e6f;
        for (y = 0; y < H; y++) { float v = part[y * W + x]; if (v >= 0.5f) d = 0; else if (v > 0 && 0.5f - v < d + 1) d = 0.5f - v; else d++; up[y * W + x] = d; }
        for (d = 1e6f, y = H - 1; y >= 0; y--) { d++; if (up[y * W + x] < d) d = up[y * W + x]; else up[y * W + x] = d; }
    }
    for (y = 0; y < H; y++) for (x = 0; x < W; x++) {
        float best = up[y * W + x]; best *= best;
        for (k = 1; k <= most && k * k < best; k++) {
            float a = x >= k ? up[y * W + x - k] : 1e6f, b = x + k < W ? up[y * W + x + k] : 1e6f, d = (a < b ? a : b);
            d = d * d + k * k;
            if (d < best) best = d;
        }
        to[y * W + x] = sqrtf(best);
    }
    free(up);
    return 1;
}

static unsigned dot_of(const PAINT *p, unsigned last)       /* outside, the colour of the last one: the card mixes them */
{
    unsigned a = (unsigned)(p->a * 255 + 0.5f), c = 0;
    int i;
    const float all[3] = { p->r, p->g, p->b };
    if (!a) return last & 0xFFFFFF;
    for (i = 0; i < 3; i++) { float v = all[i] / p->a + 0.5f; c = c << 8 | (unsigned)(v > 255 ? 255 : v); }
    return a << 24 | c;
}

/* the square, the cross and the triangle */
static float inside(float x, float y, const float (*at)[2], int n)       /* of a shape without hollows, in the way of the clock */
{
    float most = -1e9f, d;
    int i;
    for (i = 0; i < n; i++) {
        const float *a = at[i], *b = at[(i + 1) % n], u = b[0] - a[0], v = b[1] - a[1];
        d = ((x - a[0]) * v - (y - a[1]) * u) / sqrtf(u * u + v * v);
        if (d > most) most = d;
    }
    return most;
}
static void pad(int which, float x, float y, PAINT *p)
{
    static const float a[][2] = { { 522, 559 }, { 534, 559 }, { 548, 588 }, { 548, 597 }, { 508, 597 }, { 508, 588 } }, b[][2] = { { 524, 561 }, { 532, 561 }, { 546, 589 }, { 546, 595 }, { 510, 595 }, { 510, 589 } },
        c[][2] = { { 528, 568 }, { 538.5f, 589 }, { 517.5f, 589 } }, d[][2] = { { 528, 572.5f }, { 535.3f, 587 }, { 520.7f, 587 } };
    if (which == 1) {
        x = fabsf(x - 224); y = fabsf(y - 578); if (y > x) x = y;
        put(p, x - 19, BLACK); put(p, x - 17, 0xFFE673FF); put(p, x - 11, BLACK); cut(p, x - 9);
    } else if (which == 2) {
        float u = fabsf(x - 376 + y - 578) / 1.4142f, v = fabsf(x - 376 - y + 578) / 1.4142f;
        if (v > u) { float t = u; u = v; v = t; }
        put(p, box_round(u, v, -24.6f, 24.6f, -5.5f, 5.5f, 2), BLACK); put(p, box_round(u, v, -22.4f, 22.4f, -3.3f, 3.3f, 0.8f), 0xFF8BD5FF);
    } else { put(p, inside(x, y, a, 6), BLACK); put(p, inside(x, y, b, 6), 0xFF5AFF73); put(p, inside(x, y, c, 3), BLACK); cut(p, inside(x, y, d, 3)); }
}

/* the lines beside what each button is for: from one side to a corner, and from there on a slope */
static float lines(float x, float y)
{
    static const struct { float x0, x, y, to_x, to_y; } line[] = { { 576, 720.5f, 4.5f, 740.3f, 19.9f }, { 920, 774.5f, 4.5f, 754.7f, 19.9f }, { 544, 645.5f, 35.5f, 661.5f, 52.5f }, { 792, 689.5f, 35.5f, 673.5f, 52.5f },
        { 528, 683.5f, 82.5f, 697.8f, 68.1f }, { 888, 731.5f, 82.5f, 717.2f, 68.1f }, { 528, 672, 100.5f, 692.3f, 115.9f }, { 872, 727, 100.5f, 706.7f, 115.9f },
        { 528, 629.5f, 131.5f, 645.5f, 148.5f }, { 776, 673.5f, 131.5f, 657.5f, 148.5f }, { 528, 683.5f, 178.5f, 697.8f, 164.1f }, { 888, 731.5f, 178.5f, 717.2f, 164.1f } };
    float best = FAR, d;
    int i;
    for (i = 0; i < 12; i++) {
        float x0 = line[i].x0 < line[i].x ? line[i].x0 : line[i].x, x1 = line[i].x0 < line[i].x ? line[i].x : line[i].x0, u = line[i].to_x - line[i].x, v = line[i].to_y - line[i].y, t;
        if (fabsf(y - line[i].y) > 20) continue;
        d = box(x, y, x0, x1, line[i].y - 0.5f, line[i].y + 0.5f); if (d < best) best = d;
        t = ((x - line[i].x) * u + (y - line[i].y) * v) / (u * u + v * v); t = t < 0 ? 0 : t > 1 ? 1 : t;
        d = disc(x, y, line[i].x + t * u, line[i].y + t * v, 0.5f); if (d < best) best = d;
    }
    return best;
}

/* the steps of what has no smooth edges, away */
static void soften(float *v, int w, int h, float width)
{
    float g[4], row[1024], all;
    int x, y, k, pass;
    for (k = 0; k < 4; k++) g[k] = expf(-k * k / (2 * width * width));
    for (all = g[0] + 2 * (g[1] + g[2] + g[3]), k = 0; k < 4; k++) g[k] /= all;
    for (pass = 0; pass < 2; pass++) {
        int n = pass ? h : w, m = pass ? w : h, on = pass ? w : 1, down = pass ? 1 : w;
        for (y = 0; y < m; y++) {
            float *at = v + y * down;
            for (x = 0; x < n; x++) for (row[x] = at[x * on] * g[0], k = 1; k < 4; k++) row[x] += g[k] * ((x >= k ? at[(x - k) * on] : 0) + (x + k < n ? at[(x + k) * on] : 0));
            for (x = 0; x < n; x++) at[x * on] = row[x];
        }
    }
}

/* any colours, and how much there is of them: each of the four made larger, and then its steps sharper, between the least and the most
 * that there is around */
static int local(int n, int times)
{
    int w = sign[n].w, h = sign[n].h, W = w * times, H = h * times, x, y, i, j, k, ok, wide = sheet[sign[n].sheet].w;
    const unsigned *from = sheet[sign[n].sheet].dots + sign[n].y * wide + sign[n].x;
    unsigned *to = new_dots + place[n].y * times * (WIDE * times) + place[n].x * times;
    float *had = malloc(w * h * sizeof *had), *part = malloc(W * H * sizeof *part);

    ok = had && part;
    for (k = 24; ok && k >= 0; k -= 8) {                /* how much, first; the colours by it */
        for (i = 0; i < w * h; i++) { unsigned c = from[i / w * wide + i % w]; had[i] = k == 24 ? c >> 24 : (c >> k & 255) * (c >> 24) / 255.0f; }
        if (!(ok = larger(had, w, h, times, part))) break;
        for (y = 0; y < h; y++) for (x = 0; x < w; x++) {
            float least = 255, most = 0;
            for (j = y ? y - 1 : 0; j <= y + 1 && j < h; j++) for (i = x ? x - 1 : 0; i <= x + 1 && i < w; i++) { float v = had[j * w + i]; if (v < least) least = v; if (v > most) most = v; }
            for (j = y * times; j < (y + 1) * times; j++) for (i = x * times; i < (x + 1) * times; i++) {
                float v = part[j * W + i];
                unsigned *t = &to[j * WIDE * times + i], a;
                if (most - least > 24) { v = 0.5f + ((v - least) / (most - least) - 0.5f) * (1 + (times - 1) * 0.6f); v = least + (most - least) * (v < 0 ? 0 : v > 1 ? 1 : v); }
                v = v < 0 ? 0 : v > 255 ? 255 : v;
                if (k == 24) { *t = (unsigned)(v + 0.5f) << 24; continue; }
                a = *t >> 24;
                v = a ? v * 255 / a + 0.5f : 0;
                *t |= (unsigned)(v > 255 ? 255 : v) << k;
            }
        }
    }
    free(had); free(part);
    return ok;
}

/* each colour by its outline, the darkest first, and each with those that are lighter under it: no line is left between two of them */
/* COMMAND's row of buttons, that is made of the game's dots, but for its circle and its cross. With XBOX the triangle and the square are left out
 * and the figure of R1, L1, R2 and L2 is a B or a T, drawn here as the letters beside it are, 3 dots thick and with their edge */
static unsigned command_dot(const unsigned *all, int wide, int x, int y)
{
    static const char *const letter[2][12] = { { "#######.", "########", "###..###", "###..###", "#######.", "#######.", "###..###", "###..###", "###..###", "########", "########", "#######." },
        { "#########", "#########", "#########", "...###...", "...###...", "...###...", "...###...", "...###...", "...###...", "...###...", "...###...", "...###..." } };
    int row = (y - 240) & 15, i, j, k = x >= 112, left = k ? 111 : 80, edge = 0;

    if (y < 240 || y >= 272 || x >= 128) return all[y * wide + x];
    if (!(signs_made & XBOX)) return all[y * wide + x];
    if (x < 48) return 0;
    if (x < left - 1 || x > left + 9 || (k ? x > 121 : x > 89)) return all[y * wide + x];
    for (j = -1; j <= 1; j++) for (i = -1; i <= 1; i++) {
        int a = x - left + i, b = row - 2 + j;
        if (a < 0 || b < 0 || b >= 12 || a >= (k ? 9 : 8) || letter[k][b][a] != '#') continue;
        if (!i && !j) return all[242 * wide + 68];
        edge = 1;
    }
    return edge ? all[241 * wide + 66] : 0;
}
static int over_signs(int n, int times, PAINT *on);
static int layers(int n, int times)
{
    int w = sign[n].w, h = sign[n].h, W = w * times, H = h * times, i, k, x, y, many = 0, ok, wide = sheet[sign[n].sheet].w;
    const unsigned *from = sheet[sign[n].sheet].dots + sign[n].y * wide + sign[n].x;
    unsigned *to = new_dots + place[n].y * times * (WIDE * times) + place[n].x * times, of[INKS], last = 0, t, *mine = 0;
    unsigned char *mask = malloc(w * h);
    float *part = malloc(W * H * sizeof *part);
    PAINT *on = malloc(W * H * sizeof *on);

    if (sign[n].sheet == HD_COMMAND && sign[n].y == 240 && sign[n].x == 32 && signs_made & XBOX && (mine = malloc(w * h * sizeof *mine))) {
        for (i = 0; i < w * h; i++) mine[i] = command_dot(sheet[HD_COMMAND].dots, wide, sign[n].x + i % w, sign[n].y + i / w);
        from = mine, wide = w;
    }
    if (sign[n].sheet == HD_CSET && sign[n].y == 288 && signs_made & XBOX && (mine = malloc(w * h * sizeof *mine))) {      /* R2 and L2 COLOR EDIT: RT and LT, with the T of EDIT */
        memcpy(mine, from, w * h * sizeof *mine);
        for (y = 16; y < 48; y++) memcpy(mine + y * w + 25, from + y * w + 177, 15 * sizeof *mine);
        from = mine;
    }
#define SHINE(c) (((c) >> 16 & 255) * 3 + ((c) >> 8 & 255) * 6 + ((c) & 255))
    for (i = 0; i < w * h; i++) {                       /* the colours there are; some are nearly another */
        unsigned c = from[i / w * wide + i % w];
        if (!c) continue;
        for (k = 0; k < many && abs((int)(c >> 16 & 255) - (int)(of[k] >> 16 & 255)) + abs((int)(c >> 8 & 255) - (int)(of[k] >> 8 & 255)) + abs((int)(c & 255) - (int)(of[k] & 255)) > 24; k++) {}
        if (k == many && many < INKS) of[many++] = c;
    }
    for (i = 0; i < many; i++) for (k = i + 1; k < many; k++) if (SHINE(of[k]) < SHINE(of[i])) t = of[i], of[i] = of[k], of[k] = t;
    ok = mask && part && on;
    for (i = 0; ok && i < W * H; i++) { PAINT p = { 0, 0, 0, 0, times }; on[i] = p; }
    for (k = 0; ok && k < many; k++) {
        for (i = 0; i < w * h; i++) { unsigned c = from[i / w * wide + i % w]; mask[i] = c && (!k || SHINE(c) * 2 > SHINE(of[k]) + SHINE(of[k - 1])); }
        if ((ok = trace(mask, w, h, times, part, sign[n].how == SQUARE))) for (i = 0; i < W * H; i++) if (part[i] > 0) put(&on[i], (0.5f - part[i]) / times, of[k]);
    }
    if (ok && sign[n].sheet == HD_CSET && sign[n].y == 128 && w == 64) for (i = 0; i < W * H; i++) {        /* more and less, on a disc */
        float a = 64 + (i % W + 0.5f) / times, b = 128 + (i / W + 0.5f) / times, cy = b < 144 ? 136 : 152;
        PAINT p = { 0, 0, 0, 0, times };
        if (a < 113) continue;
        put(&p, disc(a, b, 120, cy, 5.1f), WHITE); put(&p, box(a, b, 117, 123, cy - 1, cy + 1), 0xFFC05A00);
        if (b < 144) put(&p, box(a, b, 119, 121, cy - 3, cy + 3), 0xFFC05A00);
        on[i] = p;
    }
    if (ok) ok = over_signs(n, times, on);
    for (y = 0; ok && y < H; y++) for (x = 0; x < W; x++) {
        PAINT *p = &on[y * W + x];
        if (sign[n].sheet == HD_GALLERY) {              /* only the drawing in the middle: what frames it, by its measures */
            float a = sign[n].x + (x + 0.5f) / times, b = sign[n].y + (y + 0.5f) / times, t = 0.5f - (bar(a, b, w == 64 ? 201 : 137, 247, w == 64 ? 257 : 385, 23) + 0.2f) * times;
            PAINT q = { 0, 0, 0, 0, times };
            t = t < 0 ? 0 : t > 1 ? 1 : t;
            drawn(HD_GALLERY, a, b, &q);
            p->r = p->r * t + q.r * (1 - t); p->g = p->g * t + q.g * (1 - t); p->b = p->b * t + q.b * (1 - t); p->a = p->a * t + q.a * (1 - t);
        }
        to[y * WIDE * times + x] = last = dot_of(p, last);
    }
    free(mask); free(part); free(on); free(mine);
    return ok;
}

static int texts(int n, int times, PAINT *on);
static int geometry(int n, int times)
{
    int w = sign[n].w, h = sign[n].h, W = w * times, H = h * times, x, y, i, k, ok = 1, which = sign[n].sheet, many = 0;
    unsigned *to = new_dots + place[n].y * times * (WIDE * times) + place[n].x * times, last = 0;
    struct { unsigned ink, around; float *part, *out; } of[COLOURED];

    for (i = 0; i < NAMED; i++) {                       /* the colours there are in this piece */
        if (name[i].sheet == which && (name[i].h < 0) != (which == HD_PRACTICE && w == 32)) continue;
        if (name[i].sheet != which || (name[i].h > 0 && name[i].y + name[i].h < sign[n].y) || name[i].y > sign[n].y + h || name[i].at[0] > (sign[n].x + w) * 10) continue;
        for (k = 0; k < many && !(of[k].ink == name[i].ink && of[k].around == name[i].around); k++) {}
        if (k < many || many == COLOURED) continue;
        of[many].ink = name[i].ink; of[many].around = name[i].around; of[many].out = 0;
        of[many].part = malloc(W * H * sizeof(float));
        ok = ok && of[many].part && letters(which, sign[n].x, sign[n].y, w, h, times, name[i].ink, name[i].around, of[many].part);
        if (ok && name[i].around) ok = (of[many].out = malloc(W * H * sizeof(float))) != 0 && away(of[many].part, W, H, of[many].out, 3 * times);
        many++;
    }
    if (ok && (texts(n, times, 0) || (which == HD_COMMAND && w == 32))) {                     /* they need what is under them first */
        PAINT *on = malloc(W * H * sizeof *on);
        for (y = 0; on && y < H; y++) for (x = 0; x < W; x++) { PAINT p = { 0, 0, 0, 0, times }; on[y * W + x] = p; drawn(which, sign[n].x + (x + 0.5f) / times, sign[n].y + (y + 0.5f) / times, &on[y * W + x]); }
        for (k = 0; on && k < many; k++) for (i = 0; i < W * H; i++) {
            if (of[k].out) put(&on[i], of[k].out[i] / times - 1.9f, of[k].around);
            put(&on[i], (0.5f - of[k].part[i]) / times, of[k].ink ? of[k].ink : WHITE);
        }
        ok = on && (texts(n, times, on) || which == HD_COMMAND) && over_signs(n, times, on);
        for (y = 0; ok && y < H; y++) for (x = 0; x < W; x++) to[y * WIDE * times + x] = last = dot_of(&on[y * W + x], last);
        free(on);
        for (k = 0; k < many; k++) free(of[k].part), free(of[k].out);
        return ok;
    }
    for (y = 0; ok && y < H; y++) for (x = 0; x < W; x++) {
        PAINT p = { 0, 0, 0, 0, times };
        drawn(which, sign[n].x + (x + 0.5f) / times, sign[n].y + (y + 0.5f) / times, &p);
        for (k = 0; k < many; k++) if (of[k].out) put(&p, of[k].out[y * W + x] / times - (of[k].around == BLACK ? 1.1f : 1.9f), of[k].around);
        for (k = 0; k < many; k++) put(&p, (0.5f - of[k].part[y * W + x]) / times, of[k].ink ? of[k].ink : which == HD_NAMES && sign[n].y == 0 && sign[n].x == 160 ? SHADE : 0xFFFFFFFF);
        to[y * WIDE * times + x] = last = dot_of(&p, last);     /* outside, the colour of the last one: the card mixes them */
    }
    for (k = 0; k < many; k++) free(of[k].part), free(of[k].out);
    return ok;
}

/* ---- the letters of the select screen, of what comes after it and of the winner's ----
 * They are of another alphabet, anton.h, put over each of the game's: where the row begins and how high it is; in it, the base line, the top
 * of an x, of an l, of a capital, and the end of a p; for each letter its left and how wide it is, in twentieths of a dot */
static const struct { short sheet, y, h; float at_y[5]; const char *text; short at[102]; } word[] = {
    { HD_SIGNS, 808, 160, { 145.00f, 14.43f, 14.43f, 14.43f, 146.00f }, "DREAMCANCEL", { 203, 1053, 1420, 1020, 2605, 790, 3424, 1143, 4634, 1403, 6201, 1079, 7336, 1143, 8549, 1017, 9728, 1079, 10958, 790, 11874, 737 } },
    { HD_SIGNS, 744, 64, { 56.00f, 8.43f, 8.43f, 8.43f, 57.00f }, "SUPERCANCEL", { 7169, 563, 7805, 566, 8469, 531, 9069, 431, 9569, 551, 10200, 586, 10816, 618, 11489, 551, 12120, 586, 12809, 431, 13309, 397 } },
    { HD_ORDER, 664, 136, { 125.00f, 6.68f, 6.68f, 6.68f, 126.00f }, "LEADERSELECT", { 7280, 660, 8040, 706, 8776, 1024, 9880, 954, 10980, 706, 11820, 914, 13214, 926, 14280, 706, 15100, 660, 15860, 706, 16694, 966, 17734, 893 } },
    { HD_ORDER, 800, 136, { 125.00f, 6.68f, 6.68f, 6.68f, 126.00f }, "ORDERSELECT", { 7294, 946, 8400, 914, 9480, 954, 10580, 706, 11420, 914, 12814, 926, 13880, 706, 14720, 660, 15480, 706, 16294, 966, 17334, 893 } },
    { HD_ORDER, 48, 80, { 74.22f, 3.20f, 3.20f, 3.20f, 75.22f }, "VS", { 4224, 894, 5149, 837 } },
    { HD_SELECT, 392, 24, { 20.00f, 4.50f, 1.00f, 2.00f, 25.00f }, "ash", { 870, 205, 1105, 210, 1345, 210 } },
    { HD_SELECT, 392, 24, { 20.00f, 4.50f, 1.00f, 2.00f, 25.00f }, "oswald", { 3252, 213, 3497, 210, 3704, 325, 4039, 211, 4285, 92, 4422, 218 } },
    { HD_SELECT, 392, 24, { 20.00f, 4.25f, 1.00f, 2.00f, 25.00f }, "shen", { 6185, 210, 6425, 210, 6675, 208, 6913, 217 } },
    { HD_SELECT, 392, 24, { 20.00f, 4.50f, 1.25f, 2.00f, 24.00f }, "elisabeth", { 8455, 208, 8705, 93, 8832, 96, 8957, 209, 9181, 207, 9433, 217, 9685, 208, 9902, 145, 10072, 218 } },
    { HD_SELECT, 392, 24, { 20.00f, 4.35f, 1.00f, 2.00f, 24.25f }, "duolon", { 11433, 215, 11687, 208, 11932, 213, 12185, 92, 12315, 207, 12554, 216 } },
    { HD_SELECT, 392, 24, { 19.90f, 4.40f, 1.00f, 2.00f, 24.20f }, "benimaru", { 13873, 217, 14125, 208, 14365, 210, 14625, 92, 14757, 333, 15122, 206, 15365, 160, 15533, 217 } },
    { HD_SELECT, 392, 24, { 19.85f, 4.40f, 2.15f, 2.00f, 22.25f }, "terry", { 17047, 151, 17224, 209, 17465, 162, 17632, 172, 17793, 233 } },
    { HD_SELECT, 416, 24, { 19.90f, 4.40f, 1.00f, 2.00f, 23.50f }, "kim", { 875, 228, 1105, 92, 1237, 333 } },
    { HD_SELECT, 416, 24, { 20.00f, 4.35f, 1.00f, 2.00f, 24.25f }, "duck", { 3473, 215, 3727, 208, 3973, 202, 4213, 232 } },
    { HD_SELECT, 416, 24, { 20.00f, 4.40f, 0.00f, 2.00f, 22.25f }, "ryo", { 6372, 169, 6529, 241, 6769, 214 } },
    { HD_SELECT, 416, 24, { 20.00f, 4.40f, 2.25f, 2.00f, 22.25f }, "yuri", { 8990, 236, 9233, 217, 9485, 161, 9653, 97 } },
    { HD_SELECT, 416, 24, { 19.85f, 4.40f, 1.75f, 2.00f, 22.60f }, "king", { 11695, 228, 11925, 92, 12053, 217, 12299, 219 } },
    { HD_SELECT, 416, 24, { 19.75f, 4.25f, 2.25f, 2.00f, 22.25f }, "jenet", { 14292, 118, 14445, 208, 14693, 217, 14945, 208, 15167, 152 } },
    { HD_SELECT, 416, 24, { 19.90f, 4.50f, 2.25f, 2.00f, 22.50f }, "gato", { 17107, 225, 17362, 206, 17577, 151, 17749, 214 } },
    { HD_SELECT, 440, 24, { 19.85f, 4.40f, 1.10f, 2.00f, 22.50f }, "griffon", { 567, 225, 825, 166, 994, 93, 1107, 127, 1247, 132, 1404, 209, 1653, 217 } },
    { HD_SELECT, 440, 24, { 19.90f, 4.50f, 1.00f, 2.00f, 24.10f }, "ralf", { 3613, 164, 3778, 212, 4025, 92, 4147, 133 } },
    { HD_SELECT, 440, 24, { 20.00f, 4.50f, 1.00f, 2.00f, 24.00f }, "clark", { 6173, 202, 6412, 98, 6542, 206, 6785, 160, 6955, 226 } },
    { HD_SELECT, 440, 24, { 19.90f, 4.40f, 1.75f, 2.00f, 22.25f }, "whip", { 8894, 328, 9233, 215, 9485, 92, 9613, 217 } },
    { HD_SELECT, 440, 24, { 19.90f, 4.50f, 1.50f, 2.00f, 24.20f }, "athena", { 11430, 205, 11649, 146, 11823, 215, 12075, 210, 12325, 210, 12570, 205 } },
    { HD_SELECT, 440, 24, { 20.00f, 4.35f, 1.00f, 2.00f, 25.00f }, "kensou", { 14115, 228, 14344, 210, 14585, 210, 14835, 210, 15065, 208, 15313, 217 } },
    { HD_SELECT, 440, 24, { 20.00f, 4.35f, 1.00f, 2.00f, 23.50f }, "momoko", { 16717, 333, 17085, 208, 17337, 333, 17705, 208, 17945, 228, 18173, 212 } },
    { HD_SELECT, 464, 24, { 20.00f, 4.50f, -0.50f, 2.00f, 25.00f }, "vanessa", { 387, 230, 622, 206, 865, 210, 1115, 208, 1355, 209, 1574, 211, 1809, 206 } },
    { HD_SELECT, 464, 24, { 20.00f, 4.50f, 0.25f, 2.00f, 22.25f }, "mary", { 3457, 333, 3822, 206, 4065, 165, 4228, 222 } },
    { HD_SELECT, 464, 24, { 19.90f, 4.50f, 0.00f, 2.00f, 24.10f }, "ramon", { 6033, 164, 6198, 212, 6447, 330, 6812, 213, 7065, 210 } },
    { HD_SELECT, 464, 24, { 19.90f, 4.50f, 1.00f, 2.00f, 24.10f }, "malin", { 8837, 333, 9202, 206, 9445, 92, 9572, 96, 9705, 210 } },
    { HD_SELECT, 464, 24, { 20.00f, 4.50f, 1.00f, 2.00f, 25.00f }, "kasumi", { 11395, 227, 11619, 211, 11857, 210, 12093, 217, 12347, 330, 12712, 96 } },
    { HD_SELECT, 464, 24, { 20.00f, 4.25f, 2.25f, 2.00f, 22.25f }, "eiji", { 14515, 208, 14765, 93, 14870, 120, 15025, 92 } },
    { HD_SELECT, 464, 24, { 19.85f, 4.40f, 1.00f, 0.75f, 23.50f }, "k'", { 17455, 227, 17674, 78 } },
    { HD_SELECT, 488, 24, { 20.00f, 4.50f, 1.00f, 2.00f, 24.00f }, "kula", { 815, 228, 1046, 208, 1292, 98, 1422, 206 } },
    { HD_SELECT, 488, 24, { 19.90f, 4.50f, 2.15f, 2.00f, 24.10f }, "maxima", { 3177, 333, 3540, 208, 3753, 236, 3992, 98, 4127, 330, 4490, 205 } },
    { HD_SELECT, 488, 24, { 20.00f, 4.30f, 1.00f, 2.00f, 22.25f }, "kyo", { 6335, 227, 6546, 230, 6772, 213 } },
    { HD_SELECT, 488, 24, { 19.90f, 4.35f, 2.25f, 2.00f, 23.50f }, "iori", { 9052, 98, 9185, 208, 9432, 173, 9605, 92 } },
    { HD_SELECT, 488, 24, { 19.90f, 4.40f, 1.00f, 2.00f, 22.50f }, "shingo", { 11425, 210, 11665, 210, 11912, 96, 12045, 210, 12287, 225, 12545, 208 } },
    { HD_SELECT, 488, 24, { 19.90f, 4.50f, 2.15f, 2.00f, 22.50f }, "gai", { 14507, 225, 14762, 206, 15005, 92 } },
    { HD_SELECT, 488, 24, { 20.00f, 4.50f, 1.50f, 2.00f, 22.25f }, "hayate", { 16893, 215, 17142, 205, 17362, 234, 17602, 204, 17821, 142, 17994, 209 } },
    { HD_SELECT, 512, 24, { 19.90f, 4.35f, 1.10f, 2.00f, 24.20f }, "adelheid", { 330, 205, 573, 215, 825, 208, 1072, 98, 1205, 210, 1455, 208, 1705, 92, 1833, 215 } },
    { HD_SELECT, 512, 24, { 19.90f, 4.50f, 1.00f, 2.00f, 24.50f }, "silber", { 3367, 206, 3605, 92, 3735, 92, 3867, 213, 4117, 203, 4357, 153 } },
    { HD_SELECT, 512, 24, { 19.90f, 4.50f, 2.15f, 2.00f, 22.10f }, "jazu", { 6255, 112, 6403, 202, 6638, 166, 6817, 208 } },
    { HD_SELECT, 512, 24, { 20.00f, 4.40f, 1.00f, 2.00f, 25.00f }, "shion", { 8845, 210, 9085, 210, 9332, 96, 9465, 208, 9705, 210 } },
    { HD_SELECT, 512, 24, { 19.90f, 4.50f, 1.00f, 2.00f, 22.50f }, "magaki", { 11397, 333, 11762, 206, 11999, 219, 12250, 205, 12495, 228, 12725, 92 } },
    { HD_SELECT, 512, 24, { 20.00f, 4.50f, 1.00f, 2.00f, 24.00f }, "random", { 13633, 164, 13798, 212, 14045, 210, 14293, 215, 14545, 208, 14797, 333 } },
    { HD_SELECT, 512, 24, { 19.85f, 11.10f, 9.60f, 9.10f, 19.90f }, "(team)", { 15205, 73, 15330, 86, 15429, 125, 15572, 120, 15713, 202, 15980, 70 } },
    { HD_SELECT, 512, 24, { 20.00f, 4.50f, 1.00f, 2.00f, 24.00f }, "random", { 16353, 164, 16518, 212, 16765, 210, 17013, 215, 17265, 208, 17517, 333 } },
    { HD_SELECT, 512, 24, { 19.75f, 11.00f, 9.40f, 9.10f, 20.75f }, "(single)", { 17925, 73, 18060, 120, 18200, 53, 18275, 122, 18417, 131, 18563, 55, 18643, 127, 18832, 75 } },
    { HD_SELECT, 784, 24, { 19.90f, 4.50f, 2.15f, 2.00f, 24.10f }, "mai", { 937, 333, 1302, 206, 1545, 92 } },
    { HD_SELECT, 784, 24, { 20.00f, 4.25f, 1.50f, 2.00f, 24.00f }, "robert", { 3392, 169, 3566, 206, 3813, 217, 4065, 208, 4305, 167, 4459, 148 } },
    { HD_SELECT, 784, 24, { 20.00f, 4.25f, 0.00f, 1.00f, 24.00f }, "Mr.BIG", { 6128, 317, 6480, 160, 6602, 64, 6687, 243, 6960, 97, 7090, 235 } },
    { HD_SELECT, 784, 24, { 20.00f, 4.25f, -0.25f, 2.00f, 22.50f }, "geese", { 8779, 219, 9035, 208, 9275, 208, 9515, 210, 9755, 208 } },
    { HD_SELECT, 784, 24, { 19.90f, 4.50f, 1.50f, 2.00f, 24.10f }, "hotaru", { 11445, 210, 11692, 214, 11919, 148, 12090, 205, 12333, 166, 12507, 208 } },
    { HD_SELECT, 784, 24, { 19.85f, 4.35f, 2.25f, 2.00f, 22.60f }, "tung", { 14337, 152, 14514, 216, 14765, 210, 15008, 222 } },
    { HD_SELECT, 784, 24, { 19.90f, 4.40f, 1.00f, 1.10f, 22.25f }, "EXkyo", { 17013, 174, 17192, 233, 17555, 227, 17766, 230, 17992, 213 } },
    { HD_SELECT, 760, 24, { 19.90f, 4.35f, 2.25f, 2.00f, 24.65f }, "tizoc", { 17067, 150, 17244, 93, 17355, 172, 17546, 206, 17787, 203 } },
    { HD_SELECT, 112, 24, { 19.90f, 4.50f, 2.15f, 2.00f, 24.10f }, "mai", { 15977, 333, 16342, 206, 16585, 92 } },       /* and where they are in the arcade version: disc.c */
    { HD_SELECT, 112, 24, { 20.00f, 4.25f, 1.50f, 2.00f, 24.00f }, "robert", { 18432, 169, 18606, 206, 18853, 217, 19105, 208, 19345, 167, 19499, 148 } },
    { HD_SELECT, 136, 24, { 20.00f, 4.25f, 0.00f, 1.00f, 24.00f }, "Mr.BIG", { 15728, 317, 16080, 160, 16202, 64, 16287, 243, 16560, 97, 16690, 235 } },
    { HD_SELECT, 136, 24, { 20.00f, 4.25f, -0.25f, 2.00f, 22.50f }, "geese", { 18379, 219, 18635, 208, 18875, 208, 19115, 210, 19355, 208 } },
    { HD_SELECT, 160, 24, { 19.90f, 4.50f, 1.50f, 2.00f, 24.10f }, "hotaru", { 15605, 210, 15852, 214, 16079, 148, 16250, 205, 16493, 166, 16667, 208 } },
    { HD_SELECT, 160, 24, { 19.85f, 4.35f, 2.25f, 2.00f, 22.60f }, "tung", { 18497, 152, 18674, 216, 18925, 210, 19168, 222 } },
    { HD_SELECT, 184, 24, { 19.90f, 4.40f, 1.00f, 1.10f, 22.25f }, "EXkyo", { 15733, 174, 15912, 233, 16275, 227, 16486, 230, 16712, 213 } },
    { HD_SELECT, 784, 24, { 19.90f, 4.35f, 2.25f, 2.00f, 24.65f }, "tizoc", { 747, 150, 924, 93, 1035, 172, 1226, 206, 1467, 203 } },
    { HD_SELECT, 0, 16, { 11.75f, 3.75f, 2.60f, 2.00f, 14.50f }, "timecount", { 18118, 92, 18235, 55, 18322, 215, 18562, 128, 18723, 124, 18882, 128, 19040, 135, 19207, 135, 19350, 90 } },
    { HD_SELECT, 16, 16, { 13.90f, 4.50f, 2.00f, 3.75f, 16.50f }, "THEKINGOFFIGHTERS", { 18117, 115, 18250, 117, 18395, 90, 18550, 126, 18690, 47, 18765, 110, 18905, 118, 19093, 114, 19240, 88, 19390, 88, 19495, 48, 19570, 117, 19709, 118, 19845, 107, 19980, 91, 20084, 116, 20218, 120 } },
    { HD_SELECT, 376, 16, { 12.10f, 4.50f, 2.00f, 1.75f, 15.50f }, "0", { 97, 138 } },
    { HD_SELECT, 376, 16, { 11.75f, 4.50f, 2.00f, 2.25f, 15.50f }, "1", { 570, 95 } },
    { HD_SELECT, 376, 16, { 11.85f, 4.50f, 2.00f, 1.60f, 15.50f }, "2", { 1057, 128 } },
    { HD_SELECT, 376, 16, { 12.00f, 4.50f, 2.00f, 1.65f, 15.50f }, "3", { 1533, 137 } },
    { HD_SELECT, 376, 16, { 11.75f, 4.50f, 2.00f, 2.10f, 15.50f }, "4", { 2002, 143 } },
    { HD_SELECT, 376, 16, { 12.00f, 4.50f, 2.00f, 1.75f, 15.00f }, "5", { 2497, 141 } },
    { HD_SELECT, 376, 16, { 11.90f, 4.50f, 2.00f, 1.65f, 14.50f }, "6", { 2975, 145 } },
    { HD_SELECT, 376, 16, { 11.75f, 4.50f, 2.00f, 2.00f, 15.50f }, "7", { 3473, 117 } },
    { HD_SELECT, 376, 16, { 12.15f, 4.50f, 2.00f, 1.90f, 15.00f }, "8", { 3935, 142 } },
    { HD_SELECT, 376, 16, { 12.25f, 4.50f, 2.00f, 1.90f, 14.50f }, "9", { 4413, 144 } },
    { HD_SELECT, 376, 16, { 12.00f, 4.50f, 2.00f, 1.90f, 15.50f }, "10", { 4837, 93, 4960, 143 } },
    { HD_SELECT, 376, 16, { 11.75f, 4.50f, 2.00f, 2.25f, 15.50f }, "11", { 5313, 99, 5453, 99 } },
    { HD_SELECT, 376, 16, { 12.00f, 4.50f, 2.00f, 1.75f, 15.50f }, "12", { 5795, 95, 5920, 130 } },
    { HD_SELECT, 376, 16, { 11.90f, 4.50f, 2.00f, 1.85f, 15.75f }, "13", { 6275, 97, 6399, 136 } },
    { HD_SELECT, 376, 16, { 11.75f, 4.50f, 2.00f, 2.15f, 15.50f }, "14", { 6755, 98, 6868, 140 } },
    { HD_SELECT, 376, 16, { 12.00f, 4.50f, 2.00f, 1.85f, 15.00f }, "15", { 7235, 97, 7357, 146 } },
    { HD_SELECT, 376, 16, { 12.00f, 4.50f, 2.00f, 1.75f, 14.50f }, "16", { 7715, 95, 7835, 145 } },
    { HD_SELECT, 376, 16, { 11.75f, 4.50f, 2.00f, 2.00f, 15.50f }, "17", { 8195, 97, 8333, 117 } },
    { HD_SELECT, 376, 16, { 12.10f, 4.50f, 2.00f, 2.00f, 15.00f }, "18", { 8677, 93, 8795, 142 } },
    { HD_SELECT, 376, 16, { 12.15f, 4.50f, 2.00f, 2.10f, 14.50f }, "19", { 9157, 93, 9274, 144 } },
    { HD_SELECT, 376, 16, { 12.00f, 4.50f, 2.00f, 1.75f, 15.50f }, "20", { 9620, 130, 9762, 138 } },
    { HD_WIN, 184, 24, { 21.00f, 5.50f, 2.00f, 2.00f, 25.00f }, "ash", { 1250, 205, 1485, 210, 1725, 210 } },
    { HD_WIN, 184, 24, { 21.00f, 5.50f, 2.00f, 2.00f, 25.00f }, "oswald", { 2632, 213, 2877, 211, 3083, 329, 3419, 211, 3665, 93, 3802, 218 } },
    { HD_WIN, 184, 24, { 21.00f, 5.25f, 2.00f, 2.00f, 25.00f }, "shen", { 5145, 210, 5385, 210, 5632, 215, 5873, 217 } },
    { HD_WIN, 184, 24, { 20.90f, 5.40f, 2.50f, 2.00f, 24.10f }, "elisabeth", { 6335, 208, 6583, 95, 6712, 96, 6835, 209, 7061, 207, 7310, 225, 7565, 208, 7782, 145, 7952, 218 } },
    { HD_WIN, 184, 24, { 21.00f, 5.35f, 2.00f, 2.00f, 25.00f }, "duolon", { 8913, 215, 9162, 216, 9412, 213, 9665, 93, 9795, 207, 10034, 216 } },
    { HD_WIN, 184, 24, { 20.90f, 5.40f, 2.75f, 2.00f, 24.25f }, "benimaru", { 10450, 225, 10705, 208, 10945, 210, 11205, 92, 11337, 333, 11702, 206, 11945, 160, 12113, 217 } },
    { HD_WIN, 184, 24, { 20.85f, 5.35f, 3.15f, 2.00f, 23.25f }, "terry", { 13447, 151, 13624, 209, 13865, 162, 14032, 189, 14191, 235 } },
    { HD_WIN, 184, 24, { 20.90f, 5.40f, 2.75f, 2.00f, 22.00f }, "kim", { 15795, 228, 16025, 92, 16157, 333 } },
    { HD_WIN, 184, 24, { 21.00f, 5.35f, 2.00f, 2.00f, 25.00f }, "duck", { 17633, 215, 17882, 216, 18133, 202, 18373, 232 } },
    { HD_WIN, 216, 24, { 21.00f, 5.40f, 2.00f, 2.00f, 23.25f }, "ryo", { 1312, 189, 1469, 241, 1713, 217 } },
    { HD_WIN, 216, 24, { 21.00f, 5.40f, 3.25f, 2.00f, 23.25f }, "yuri", { 3250, 236, 3493, 217, 3745, 161, 3913, 97 } },
    { HD_WIN, 216, 24, { 20.85f, 5.40f, 2.75f, 2.00f, 23.60f }, "king", { 5275, 228, 5505, 92, 5633, 217, 5879, 219 } },
    { HD_WIN, 216, 24, { 20.75f, 5.25f, 3.25f, 2.00f, 23.25f }, "jenet", { 7152, 118, 7305, 208, 7553, 217, 7805, 208, 8027, 152 } },
    { HD_WIN, 216, 24, { 20.90f, 5.50f, 3.25f, 2.00f, 23.50f }, "gato", { 9387, 225, 9642, 206, 9857, 151, 10026, 219 } },
    { HD_WIN, 216, 24, { 20.85f, 5.40f, 2.15f, 2.00f, 23.50f }, "griffon", { 11027, 225, 11285, 166, 11454, 93, 11567, 127, 11707, 132, 11864, 209, 12113, 217 } },
    { HD_WIN, 216, 24, { 20.90f, 5.50f, 2.00f, 2.00f, 24.25f }, "ralf", { 13732, 166, 13898, 212, 14145, 93, 14267, 133 } },
    { HD_WIN, 216, 24, { 21.00f, 5.50f, 2.00f, 2.00f, 24.75f }, "clark", { 15513, 202, 15752, 98, 15882, 206, 16125, 160, 16297, 221 } },
    { HD_WIN, 216, 24, { 20.90f, 5.40f, 2.75f, 2.00f, 23.25f }, "whip", { 17634, 328, 17973, 215, 18225, 92, 18353, 217 } },
    { HD_WIN, 248, 24, { 20.90f, 5.50f, 2.50f, 2.00f, 23.75f }, "athena", { 590, 205, 809, 146, 983, 215, 1235, 210, 1485, 210, 1730, 205 } },
    { HD_WIN, 248, 24, { 21.00f, 5.35f, 2.00f, 2.00f, 25.00f }, "kensou", { 2595, 228, 2824, 208, 3065, 210, 3315, 210, 3545, 208, 3793, 217 } },
    { HD_WIN, 248, 24, { 21.00f, 5.35f, 2.00f, 2.00f, 24.00f }, "momoko", { 4417, 333, 4785, 208, 5037, 333, 5405, 208, 5645, 228, 5873, 212 } },
    { HD_WIN, 248, 24, { 21.00f, 5.50f, -0.50f, 2.00f, 25.00f }, "vanessa", { 6547, 230, 6782, 206, 7025, 210, 7275, 208, 7515, 209, 7734, 211, 7969, 206 } },
    { HD_WIN, 248, 24, { 21.00f, 5.50f, 1.50f, 2.00f, 23.25f }, "mary", { 9277, 333, 9642, 206, 9885, 165, 10046, 230 } },
    { HD_WIN, 248, 24, { 20.90f, 5.50f, 1.25f, 2.00f, 24.25f }, "ramon", { 11092, 168, 11260, 208, 11503, 335, 11872, 213, 12125, 210 } },
    { HD_WIN, 248, 24, { 20.90f, 5.50f, 2.55f, 2.00f, 24.25f }, "malin", { 13337, 333, 13702, 206, 13943, 95, 14072, 98, 14205, 210 } },
    { HD_WIN, 248, 24, { 21.00f, 5.50f, 2.75f, 2.00f, 24.25f }, "kasumi", { 15075, 227, 15299, 211, 15537, 210, 15773, 217, 16023, 335, 16392, 98 } },
    { HD_WIN, 248, 24, { 21.00f, 5.25f, 3.25f, 2.00f, 23.25f }, "eiji", { 17975, 208, 18225, 93, 18330, 120, 18485, 92 } },
    { HD_WIN, 280, 24, { 20.85f, 5.40f, 2.00f, 1.75f, 22.00f }, "k'", { 1655, 227, 1874, 78 } },
    { HD_WIN, 280, 24, { 21.00f, 5.50f, 2.00f, 2.00f, 24.25f }, "kula", { 3195, 228, 3422, 217, 3672, 98, 3802, 206 } },
    { HD_WIN, 280, 24, { 20.90f, 5.50f, 3.15f, 2.00f, 24.25f }, "maxima", { 4577, 333, 4940, 208, 5156, 226, 5392, 98, 5523, 335, 5890, 205 } },
    { HD_WIN, 280, 24, { 21.00f, 5.30f, 2.00f, 2.00f, 23.25f }, "kyo", { 7517, 222, 7726, 230, 7949, 214 } },
    { HD_WIN, 280, 24, { 20.90f, 5.35f, 3.25f, 2.00f, 24.00f }, "iori", { 9612, 98, 9745, 208, 9992, 173, 10165, 92 } },
    { HD_WIN, 280, 24, { 21.00f, 5.35f, 2.75f, 2.00f, 23.50f }, "shingo", { 11005, 210, 11245, 210, 11492, 98, 11625, 210, 11867, 225, 12125, 208 } },
    { HD_WIN, 280, 24, { 20.90f, 5.50f, 3.15f, 2.00f, 23.50f }, "gai", { 13827, 225, 14082, 206, 14325, 92 } },
    { HD_WIN, 280, 24, { 21.00f, 5.50f, 2.50f, 2.00f, 23.25f }, "hayate", { 15173, 215, 15422, 205, 15642, 234, 15882, 204, 16096, 152, 16274, 209 } },
    { HD_WIN, 280, 24, { 20.90f, 5.35f, 2.10f, 2.00f, 25.20f }, "adelheid", { 16850, 205, 17093, 215, 17345, 208, 17592, 98, 17725, 210, 17975, 208, 18225, 92, 18353, 215 } },
    { HD_WIN, 312, 24, { 20.90f, 5.40f, 2.10f, 2.00f, 25.20f }, "silber", { 785, 210, 1025, 92, 1152, 98, 1285, 211, 1535, 206, 1773, 167 } },
    { HD_WIN, 312, 24, { 20.90f, 5.50f, 3.15f, 2.00f, 23.10f }, "jazu", { 3235, 112, 3387, 205, 3610, 170, 3802, 208 } },
    { HD_WIN, 312, 24, { 21.00f, 5.35f, 2.75f, 2.00f, 25.00f }, "shion", { 5025, 210, 5265, 210, 5512, 98, 5645, 208, 5885, 210 } },
    { HD_WIN, 312, 24, { 20.90f, 5.50f, 2.75f, 2.00f, 23.50f }, "magaki", { 6757, 333, 7122, 206, 7359, 219, 7610, 205, 7855, 228, 8085, 92 } },
    { HD_WIN, 312, 24, { 20.90f, 5.25f, 3.25f, 2.00f, 24.75f }, "tizoc", { 9335, 149, 9499, 101, 9612, 175, 9795, 225, 10047, 210 } },
    { HD_WIN, 312, 24, { 20.90f, 5.50f, 3.15f, 2.00f, 23.75f }, "mai", { 11645, 335, 12012, 205, 12255, 82 } },
    { HD_WIN, 312, 24, { 20.85f, 5.50f, 2.50f, 2.00f, 24.15f }, "robert", { 13197, 153, 13365, 207, 13615, 213, 13865, 208, 14105, 163, 14262, 145 } },
    { HD_WIN, 312, 24, { 20.90f, 5.25f, 0.50f, 2.10f, 23.50f }, "Mr.BIG", { 15315, 308, 15657, 163, 15784, 64, 15871, 239, 16140, 100, 16270, 235 } },
    { HD_WIN, 312, 24, { 20.85f, 5.50f, 0.50f, 2.00f, 23.40f }, "geese", { 17388, 222, 17645, 208, 17885, 208, 18125, 210, 18365, 208 } },
    { HD_WIN, 344, 24, { 20.90f, 5.50f, 2.50f, 2.00f, 23.65f }, "hotaru", { 655, 210, 905, 207, 1132, 141, 1293, 204, 1547, 158, 1717, 211 } },
    { HD_WIN, 344, 24, { 20.85f, 5.50f, 3.25f, 2.00f, 23.40f }, "tung", { 3132, 141, 3307, 208, 3557, 210, 3798, 220 } },
    { HD_WIN, 344, 24, { 20.85f, 5.40f, 2.00f, 2.10f, 23.25f }, "EXkyo", { 4893, 174, 5073, 231, 5437, 222, 5646, 230, 5869, 214 } },
    { HD_WIN, 56, 64, { 60.25f, 20.00f, 3.00f, 3.00f, 67.00f }, "CONGRATULATIONS", { 4195, 770, 5065, 760, 5940, 740, 6785, 770, 7675, 750, 8460, 801, 9186, 719, 9965, 750, 10840, 537, 11415, 801, 12146, 719, 12925, 330, 13380, 755, 14245, 740, 15070, 770 } },
    { HD_WIN, 0, 48, { 44.25f, 15.00f, 4.00f, 5.50f, 49.50f }, "0123456789", { 4225, 680, 5090, 480, 5825, 655, 6610, 695, 7400, 700, 8195, 710, 9000, 705, 9925, 545, 10605, 705, 11410, 705 } },
    { HD_WIN, 0, 48, { 39.25f, 7.50f, 1.25f, 1.00f, 43.50f }, "beatby", { 12350, 440, 12845, 440, 13325, 441, 13776, 309, 14285, 446, 14746, 464 } },
    { HD_WIN, 144, 24, { 20.75f, 14.00f, 12.50f, 13.75f, 21.50f }, "THEKINGOFFIGHTERS", { 405, 153, 575, 158, 760, 125, 955, 172, 1135, 68, 1225, 160, 1410, 157, 1650, 156, 1833, 117, 2015, 114, 2139, 64, 2230, 157, 2415, 151, 2589, 146, 2755, 147, 2892, 156, 3059, 171 } },
    { HD_ORDER, 0, 16, { 13.00f, 6.00f, 3.00f, 2.75f, 14.75f }, "0123456789", { 4235, 143, 4570, 97, 4875, 130, 5192, 140, 5505, 142, 5832, 146, 6155, 145, 6492, 118, 6795, 143, 7112, 146 } },
    { HD_ORDER, 24, 16, { 12.85f, 4.60f, 3.40f, 2.00f, 15.40f }, "timecount", { 4197, 87, 4305, 58, 4390, 217, 4637, 128, 4795, 130, 4955, 133, 5113, 139, 5280, 137, 5432, 90 } },
    { HD_ORDER, 0, 24, { 22.90f, 7.40f, 4.35f, 4.00f, 24.25f }, "SelectTeamLeader", { 7548, 232, 7807, 203, 8045, 93, 8187, 203, 8430, 196, 8645, 142, 8887, 214, 9098, 202, 9343, 204, 9585, 335, 10040, 191, 10217, 203, 10463, 204, 10705, 212, 10957, 203, 11205, 167 } },
    { HD_ORDER, 32, 16, { 14.85f, 8.50f, 7.40f, 7.10f, 16.75f }, "MoveyourjoystickupanddownandpressAbuttontoselect.", { 5790, 117, 5935, 77, 6026, 83, 6124, 76, 6250, 92, 6349, 79, 6450, 83, 6555, 60, 6658, 39, 6720, 78, 6813, 87, 6909, 74, 6995, 56, 7066, 31, 7122, 76, 7220, 85, 7350, 83, 7455, 83, 7595, 77, 7695, 83, 7800, 83, 7940, 83, 8045, 77, 8132, 140, 8280, 82, 8418, 79, 8520, 83, 8625, 83, 8765, 82, 8870, 60, 8939, 78, 9038, 75, 9135, 73, 9252, 98, 9400, 83, 9505, 83, 9601, 51, 9659, 54, 9730, 78, 9835, 83, 9967, 48, 10035, 77, 10173, 76, 10266, 76, 10370, 33, 10425, 77, 10527, 75, 10615, 56, 10686, 64 } },
    { HD_ORDER, 56, 24, { 22.90f, 7.50f, 4.60f, 4.10f, 24.25f }, "Select1stCharacter", { 6250, 227, 6508, 202, 6745, 93, 6888, 202, 7130, 196, 7345, 142, 7658, 154, 7837, 206, 8050, 145, 8385, 215, 8645, 210, 8892, 205, 9135, 153, 9303, 202, 9550, 196, 9765, 142, 9937, 203, 10175, 153 } },
    { HD_ORDER, 88, 8, { 8.10f, 1.50f, 0.40f, -0.40f, 8.50f }, "PressAbuttontoselectthecharacterorder.", { 6250, 79, 6349, 61, 6423, 72, 6523, 75, 6620, 73, 6737, 98, 6883, 86, 6989, 83, 7087, 46, 7144, 54, 7215, 77, 7315, 83, 7447, 48, 7522, 73, 7655, 72, 7750, 78, 7850, 33, 7907, 73, 8010, 76, 8101, 52, 8197, 49, 8263, 85, 8371, 76, 8507, 75, 8603, 85, 8708, 80, 8810, 60, 8883, 80, 8987, 75, 9077, 50, 9146, 74, 9245, 60, 9355, 77, 9455, 59, 9524, 83, 9631, 76, 9735, 61, 9786, 27 } },
    { HD_ORDER, 104, 24, { 22.90f, 7.40f, 4.00f, 3.50f, 24.25f }, "2nd", { 6308, 194, 6547, 210, 6785, 212 } },
    { HD_ORDER, 104, 24, { 23.00f, 7.60f, 4.00f, 3.65f, 24.25f }, "3rd", { 7285, 215, 7545, 156, 7715, 210 } },
    { HD_ORDER, 104, 24, { 22.90f, 8.00f, 3.50f, 4.00f, 24.50f }, "COMPLETE!!", { 8165, 215, 8432, 215, 8695, 297, 9032, 204, 9273, 175, 9462, 173, 9640, 206, 9872, 167, 10065, 103, 10195, 105 } },
    { HD_ORDER, 136, 16, { 12.90f, 5.00f, 2.00f, 2.75f, 16.20f }, "THEKINGOFFIGHTERS", { 4179, 111, 4309, 119, 4455, 90, 4610, 126, 4750, 47, 4825, 110, 4965, 118, 5153, 114, 5300, 88, 5450, 88, 5555, 48, 5630, 117, 5769, 118, 5907, 105, 6040, 91, 6144, 116, 6278, 120 } },
    { HD_ORDER, 136, 8, { 8.10f, 1.50f, -0.15f, -0.25f, 8.50f }, "Pleasewait.", { 6560, 78, 6660, 33, 6717, 73, 6815, 77, 6920, 73, 7013, 72, 7140, 132, 7283, 79, 7385, 33, 7433, 49, 7495, 33 } },
    { HD_ORDER, 3, 12, { 9.85f, 4.25f, 3.25f, 2.00f, 10.60f }, "lightpunchbutton", { 11552, 66, 11652, 66, 11740, 158, 11935, 157, 12110, 100, 12295, 152, 12485, 156, 12672, 153, 12862, 153, 13035, 157, 13293, 150, 13477, 153, 13650, 102, 13760, 102, 13884, 154, 14072, 153 } },
    { HD_ORDER, 3, 12, { 9.85f, 4.25f, 3.25f, 2.00f, 10.60f }, "lightpunchbutton", { 15672, 66, 15772, 66, 15860, 158, 16055, 157, 16230, 100, 16415, 152, 16605, 156, 16792, 153, 16982, 153, 17155, 157, 17413, 150, 17597, 153, 17770, 102, 17880, 102, 18004, 154, 18192, 153 } },
    { HD_ORDER, 35, 10, { 9.90f, 4.25f, 3.25f, 2.00f, 9.85f }, "lightkick", { 10932, 66, 11032, 65, 11118, 162, 11315, 157, 11490, 100, 11675, 160, 11852, 65, 11948, 152, 12128, 158 } },
    { HD_ORDER, 45, 10, { 8.85f, 3.25f, 2.35f, 2.00f, 10.10f }, "button", { 10933, 150, 11117, 153, 11290, 102, 11400, 102, 11524, 154, 11712, 153 } },
    { HD_ORDER, 35, 10, { 9.90f, 4.25f, 3.25f, 2.00f, 9.85f }, "lightkick", { 14452, 66, 14552, 65, 14638, 162, 14835, 157, 15010, 100, 15195, 160, 15372, 65, 15468, 152, 15648, 158 } },
    { HD_ORDER, 45, 10, { 8.85f, 3.25f, 2.35f, 2.00f, 10.10f }, "button", { 14855, 150, 15039, 153, 15212, 102, 15322, 102, 15446, 154, 15634, 153 } },
    { HD_ORDER, 72, 12, { 7.85f, 2.25f, 1.35f, 2.00f, 8.60f }, "strongpunchbutton", { 10627, 154, 10785, 99, 10914, 111, 11040, 152, 11220, 158, 11406, 157, 11660, 152, 11845, 156, 12035, 158, 12227, 153, 12400, 157, 12655, 152, 12842, 153, 13015, 100, 13125, 102, 13250, 152, 13432, 153 } },
    { HD_ORDER, 72, 12, { 7.85f, 2.25f, 1.35f, 2.00f, 8.60f }, "strongpunchbutton", { 14707, 154, 14865, 99, 14994, 111, 15120, 152, 15300, 158, 15486, 157, 15740, 152, 15925, 156, 16115, 158, 16307, 153, 16480, 157, 16735, 152, 16922, 153, 17095, 100, 17205, 102, 17330, 152, 17512, 153 } },
    { HD_ORDER, 152, 56, { 54.00f, 30.75f, 27.50f, 5.50f, 58.50f }, "1st", { 5510, 455, 6025, 287, 6312, 218 } },
    { HD_ORDER, 152, 56, { 54.00f, 30.50f, 25.50f, 5.50f, 58.00f }, "2nd", { 6750, 525, 7340, 260, 7635, 260 } },
    { HD_ORDER, 152, 56, { 54.25f, 30.75f, 25.50f, 5.75f, 59.75f }, "3rd", { 8185, 565, 8820, 190, 9015, 260 } },
    { HD_WIN, 0, 104, { 95.25f, 20.50f, 0.00f, 1.00f, 102.75f }, "winner", { 675, 740, 1450, 220, 1705, 490, 2225, 510, 2770, 495, 3305, 353 } },
};
#define WORDS (int)(sizeof word / sizeof *word)
static float between(float y, float y0, float y1, float to0, float to1) { return to0 + (y - y0) * (to1 - to0) / (y1 - y0); }

/* where a letter goes: its left and how wide each of its units is, in dots (round: in degrees, on a circle, and the heights are radii); the base
 * line, the top of an x, of an l, of a capital, and the end of a p; how much it leans.
 * round, 2 or 3: PLAYER ONE and PLAYER TWO PLEASE SELECT, where each letter is straight, and turned as many degrees */
typedef struct { float left, across, lean; const float *y; int small, round; float x0, y0, cap, turn; } SPOT;
#define ROUND_X 63.44f                  /* TIME COUNT goes around this */
#define ROUND_Y 64.0f
#define SELECT_Y 183.87f
static PT spot(const SPOT *a, float x, float y)
{
    const float *v = a->y;
    PT p;
    p.x = a->left + x * a->across;
    p.y = y < 0 ? between(y, ANTON_DESC, 0, v[4], v[0]) : !a->small ? between(y, 0, a->cap, v[0], v[3]) : y < ANTON_X ? between(y, 0, ANTON_X, v[0], v[1]) : between(y, ANTON_X, ANTON_ASC, v[1], v[2]);
    if (a->round > 1) {
        float turn = a->turn * 0.01745329f, r = p.y, s = sinf(turn), c = cosf(turn);
        p.y = SELECT_Y - c * r + s * p.x; p.x = (a->round == 2 ? 192.27f : 568.27f) + s * r + c * p.x;
    } else if (a->round) {
        float turn = p.x * 0.01745329f, r = p.y;
        p.x = ROUND_X + sinf(turn) * r; p.y = ROUND_Y - cosf(turn) * r;
    } else p.x += a->lean * (v[0] - p.y);
    p.x -= a->x0; p.y -= a->y0;
    return p;
}

/* what is drawn: how much of each dot is in, and, if there is `far`, how far it is from the outline, up to most */
typedef struct { float *turn, *far; int W, H, times; float most; } PAGE;
static void line(PAGE *g, PT a, PT b)
{
    int x, y, x0, x1, y0, y1;
    float dx, dy, l;

    edge(g->turn, g->W, g->H, a, b, g->times, g->times);
    if (!g->far) return;
    a.x *= g->times; a.y *= g->times; b.x *= g->times; b.y *= g->times;
    dx = b.x - a.x; dy = b.y - a.y; l = dx * dx + dy * dy;
    x0 = (a.x < b.x ? a.x : b.x) - g->most; x1 = (a.x > b.x ? a.x : b.x) + g->most + 1; y0 = (a.y < b.y ? a.y : b.y) - g->most; y1 = (a.y > b.y ? a.y : b.y) + g->most + 1;
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 > g->W) x1 = g->W;
    if (y1 > g->H) y1 = g->H;
    for (y = y0; y < y1; y++) for (x = x0; x < x1; x++) {
        float px = x + 0.5f - a.x, py = y + 0.5f - a.y, t = l > 0 ? (px * dx + py * dy) / l : 0, d;
        t = t < 0 ? 0 : t > 1 ? 1 : t;
        px -= t * dx; py -= t * dy; d = px * px + py * py;
        if (d < g->far[y * g->W + x]) g->far[y * g->W + x] = d;
    }
}

/* A half circle: from the upright at x0 to the one at x1, its end at height y, coming from height `from`. It is round on the screen, however
 * the letter is stretched. Returns, in the letter's units, how high it begins */
static float half_circle(const SPOT *a, float x0, float x1, float y, float from)
{
    float down = y > from ? -8 : 8;
    PT p = spot(a, x0, y), q = spot(a, x1, y), o = spot(a, x0, y + down);
    float wide = hypotf(q.x - p.x, q.y - p.y), high = hypotf(o.x - p.x, o.y - p.y) / 8;
    if (a->round) wide *= 1;
    return y + (down < 0 ? -1 : 1) * wide / 2 / high;
}

#define CURVE 16                        /* lines for each curve, */
#define CIRCLE 32                       /* for a half circle, */
#define BENT 8                          /* and for a line that goes on a circle */
static void letter_of(PAGE *g, const char *s, const SPOT *a)
{
    PT first = { 0, 0 }, now = { 0, 0 };        /* in the letter's units */
    char *end, how;

    strtol(s, &end, 10);                /* how wide */
    for (;;) {
        float v[4], x, y;
        int i, n;
        PT from, to;
        for (s = end; *s == ' '; s++) {}
        how = *s;
        if (how == 'M' || !how) {
            if (first.x != now.x || first.y != now.y) line(g, spot(a, now.x, now.y), spot(a, first.x, first.y));
            if (!how) return;
        }
        for (end = (char *)s + 1, i = 0; i < (how == 'Q' ? 4 : 2); i++) v[i] = strtol(end, &end, 10);
        if (how == 'M') { first.x = now.x = v[0]; first.y = now.y = v[1]; continue; }
        x = v[how == 'Q' ? 2 : 0]; y = v[how == 'Q' ? 3 : 1];
        if (how == 'A') {               /* the upright goes up to where it begins, if it is not there already */
            float begins = half_circle(a, now.x, x, y, now.y), r = y - begins, c = (now.x + x) / 2, w = (now.x - x) / 2;
            if (begins != now.y) line(g, spot(a, now.x, now.y), spot(a, now.x, begins));
            from = spot(a, now.x, begins);
            for (i = 1; i <= CIRCLE; i++, from = to) {
                float t = i * 3.14159265f / CIRCLE;
                to = spot(a, i == CIRCLE ? x : c + cosf(t) * w, i == CIRCLE ? begins : begins + sinf(t) * r);
                line(g, from, to);
            }
            now.x = x; now.y = begins;
            continue;
        }
        for (s = end; *s == ' '; s++) {}
        if (*s == 'A') {                /* what comes before a half circle ends where that begins */
            char *more;
            float x1 = strtol(s + 1, &more, 10), top = strtol(more, 0, 10);
            y = half_circle(a, x, x1, top, y);
        }
        from = spot(a, now.x, now.y);
        n = how == 'Q' ? CURVE : a->round == 1 ? BENT : 1;
        for (i = 1; i <= n; i++, from = to) {
            float t = (float)i / n, u = 1 - t;
            if (how == 'Q') to = spot(a, u * u * now.x + 2 * u * t * v[0] + t * t * x, u * u * now.y + 2 * u * t * v[1] + t * t * y);
            else to = spot(a, now.x + (x - now.x) * t, now.y + (y - now.y) * t);
            line(g, from, to);
        }
        now.x = x; now.y = y;
    }
}

/* ---- texts by their outlines, over what is drawn ----
 * Of the challenges' list and of what each asks for, and of what the buttons do. base: the line they are on; high: a capital. low: the ink at
 * their feet, if it is not the same as at the top. at, in tenths of a dot: the left of each letter and how wide it is; or, for a whole word, its left and how wide it is in all */
enum { ANTON, ARCHIVO, REGULAR, HEAVY, HEAVY_NARROW, BOLD, BOLD_NARROW };
static struct { const char *const *letter; int cap; } alphabet[] = { { anton, ANTON_CAP }, { archivo, ARCHIVO_CAP }, { plain_letter, 686 }, { challenge_letter[0], 686 }, { challenge_letter[1], 686 }, { title_letter[0], 686 }, { title_letter[1], 686 }, { words_anton, WORDS_ANTON_CAP }, { words_archivo, WORDS_ARCHIVO_CAP }, { 0, 700 } };
const char *(*hd_letter)(const char **s);
void hd_other(const char *(*letter)(const char **), int cap) { hd_letter = letter, alphabet[WRITE_OTHER].cap = cap; }
static const struct { short sheet, font; float base, high; unsigned ink, low, around; float edge; const char *text; short at[34]; } wrote[] = {
    { HD_CHALLENGE, ANTON, 215, 14, WHITE, WHITE, 0, 0, "0102030405060708", { 70, 80, 170, 60, 390, 80, 490, 70, 710, 80, 810, 80, 1030, 80, 1120, 90, 1350, 80, 1450, 80, 1670, 80, 1770, 80, 1990, 80, 2090, 70, 2310, 80, 2410, 80 } },
    { HD_CHALLENGE, ANTON, 247, 14, WHITE, WHITE, 0, 0, "0910111213141516", { 70, 80, 170, 80, 400, 60, 490, 80, 720, 60, 810, 60, 1040, 60, 1130, 70, 1360, 60, 1440, 80, 1680, 60, 1760, 90, 2000, 60, 2090, 80, 2320, 60, 2410, 80 } },
    { HD_CHALLENGE, ANTON, 279, 14, WHITE, WHITE, 0, 0, "1718192021222324", { 80, 60, 170, 70, 400, 60, 490, 80, 720, 60, 810, 80, 1040, 70, 1130, 80, 1360, 70, 1450, 60, 1680, 70, 1770, 70, 2000, 70, 2090, 80, 2320, 70, 2400, 90 } },
    { HD_CHALLENGE, ANTON, 311, 14, WHITE, WHITE, 0, 0, "2526272829303132", { 80, 70, 170, 80, 400, 70, 490, 80, 720, 70, 810, 70, 1040, 70, 1130, 80, 1360, 70, 1450, 80, 1670, 80, 1770, 80, 1990, 80, 2090, 60, 2310, 80, 2410, 70 } },
    { HD_CHALLENGE, ANTON, 343, 14, WHITE, WHITE, 0, 0, "3334353637383940", { 70, 80, 170, 80, 390, 80, 480, 90, 710, 80, 810, 80, 1030, 80, 1130, 80, 1350, 80, 1450, 70, 1670, 80, 1770, 80, 1990, 80, 2090, 80, 2310, 90, 2410, 80 } },
#define SILVER 0xFF707070, 0xFFDCDCDC, BLACK, 1.2f
#define CLEAR WHITE, WHITE, BLACK, 1.6f
#define KEYED WHITE, WHITE, BLACK, 1.2f
    { HD_KEYS, HEAVY, 473, 15.8f, KEYED, "L1", { 1310, 122, 1464, 82 } }, { HD_KEYS, HEAVY, 473, 15.8f, KEYED, "R1", { 1630, 138, 1782, 82 } },
    { HD_KEYS, HEAVY, 473, 15.8f, KEYED, "R2", { 1950, 138, 2100, 114 } }, { HD_KEYS, HEAVY, 473, 15.8f, KEYED, "L2", { 2270, 122, 2417, 114 } },
    { HD_CHALLENGE, ARCHIVO, 472, 14.9f, SILVER, "R2", { 10, 135, 148, 118 } }, { HD_CHALLENGE, ARCHIVO, 472, 14.9f, SILVER, "L2", { 650, 105, 768, 118 } },
    { HD_CHALLENGE, REGULAR, 478, 11.6f, CLEAR, "Next", { 270, 342 } }, { HD_CHALLENGE, REGULAR, 478, 11.6f, CLEAR, "Back", { 860, 395 } }, { HD_CHALLENGE, REGULAR, 478, 11.6f, CLEAR, "OK", { 1478, 236 } },
    { HD_CHALLENGE, REGULAR, 509.8f, 11.6f, CLEAR, "CANCEL", { 1498, 706 } },
    /* the results' sheet: in GALLERY, seeing a picture */
    { HD_RESULTS, ARCHIVO, 16, 14.9f, SILVER, "R2", { 1290, 135, 1430, 118 } }, { HD_RESULTS, ARCHIVO, 48, 14.9f, SILVER, "L2", { 1290, 105, 1410, 118 } },
    { HD_RESULTS, REGULAR, 30, 11.6f, CLEAR, "Next", { 1550, 342 } }, { HD_RESULTS, REGULAR, 62, 11.6f, CLEAR, "Back", { 1500, 395 } },
    { HD_RESULTS, HEAVY, 118, 9, SILVER, "START", { 1010, 72, 1088, 66, 1158, 76, 1240, 72, 1316, 66 } },
    { HD_RESULTS, REGULAR, 118, 11.6f, CLEAR, "Menu", { 1440, 400 } }, { HD_RESULTS, REGULAR, 118, 11.6f, CLEAR, "On", { 1910, 200 } }, { HD_RESULTS, REGULAR, 118, 11.6f, CLEAR, "Off", { 2180, 220 } },
    { HD_RESULTS, REGULAR, 155, 11.6f, CLEAR, "Move", { 270, 400 } }, { HD_RESULTS, HEAVY, 155, 14.9f, SILVER, "R1", { 1080, 135, 1220, 82 } },
    { HD_RESULTS, REGULAR, 155, 11.6f, CLEAR, "Speed", { 1400, 500 } }, { HD_RESULTS, REGULAR, 155, 11.6f, CLEAR, "UP", { 1970, 220 } }, { HD_RESULTS, ARCHIVO, 155, 14.9f, SILVER, "R2", { 2370, 135, 2510, 118 } },
    { HD_RESULTS, REGULAR, 182, 11.6f, CLEAR, "Zoom", { 270, 430 } }, { HD_RESULTS, REGULAR, 182, 11.6f, CLEAR, "In", { 755, 118 } },
    { HD_RESULTS, REGULAR, 182, 11.6f, CLEAR, "Zoom", { 1400, 430 } }, { HD_RESULTS, REGULAR, 182, 11.6f, CLEAR, "Out", { 1885, 262 } },
    { HD_RESULTS, ARCHIVO, 219, 14.9f, SILVER, "R2", { -190, 135, -50, 118 } }, { HD_RESULTS, REGULAR, 219, 11.6f, CLEAR, "Next", { 180, 342 } },
    { HD_RESULTS, ARCHIVO, 219, 14.9f, SILVER, "L2", { 860, 105, 980, 118 } }, { HD_RESULTS, REGULAR, 219, 11.6f, CLEAR, "Back", { 1190, 395 } },
    { HD_RESULTS, REGULAR, 246, 11.6f, CLEAR, "Reset", { 180, 445 } }, { HD_RESULTS, REGULAR, 246, 11.6f, CLEAR, "Exit", { 1200, 290 } },
    { HD_GALLERY, ARCHIVO, 48, 14.9f, SILVER, "R2", { 650, 135, 790, 118 } }, { HD_GALLERY, ARCHIVO, 48, 14.9f, SILVER, "L2", { 1290, 105, 1410, 118 } },
    { HD_GALLERY, REGULAR, 62, 11.6f, CLEAR, "Next", { 910, 342 } }, { HD_GALLERY, REGULAR, 62, 11.6f, CLEAR, "Back", { 1500, 395 } },
    { HD_GALLERY, REGULAR, 94, 11.6f, CLEAR, "Enter", { 200, 410 } }, { HD_GALLERY, REGULAR, 94, 11.6f, CLEAR, "Exit", { 860, 290 } }, { HD_GALLERY, REGULAR, 126, 11.6f, CLEAR, "Move", { 210, 400 } },
    /* turned, as the challenges' texts: here they are straight */
    { HD_DONE, ANTON, 104, 80, 0xFFFFFEF4, 0xFFFFFEF4, 0xFF505B5A, 8, "CLEAR!!", { 200, 810, 1110, 550, 1720, 600, 2360, 870, 3270, 770, 4130, 360, 4550, 360 } },
    { HD_DONE, ANTON, 233, 80, 0xFFFFFEF4, 0xFFFFFEF4, 0xFF505B5A, 8, "FAILED!!", { 140, 580, 700, 870, 1600, 340, 2050, 550, 2650, 600, 3320, 800, 4200, 360, 4620, 360 } },
};
#define WROTE (int)(sizeof wrote / sizeof *wrote)
/* the text up to its end or to a |. At x; returns where it ends. across: dots for each unit of the letter */
/* The letters of Spanish and its neighbours, as Windows numbers them: a letter of the ones there are, with its mark over it. In the fonts of what the port writes */
enum { ACUTE = 1, TILDE, DOTS, TURNED };
static int marked(unsigned char c, char *letter)
{
    static const char plain[] = "AAAAAAACEEEEIIIIDNOOOOOxOUUUUYPsaaaaaaaceeeeiiiidnooooo/ouuuuypy";
    if (c == 0xBF || c == 0xA1) return *letter = c == 0xBF ? '?' : '!', TURNED;
    if (c < 0xC0) return *letter = ' ', 0;
    *letter = plain[c - 0xC0];
    return strchr("\xC1\xC9\xCD\xD3\xDA\xE1\xE9\xED\xF3\xFA", c) ? ACUTE : c == 0xD1 || c == 0xF1 ? TILDE : c == 0xDC || c == 0xFC ? DOTS : 0;
}
/* it, on its head and hanging a little; or an i without its dot */
static void altered(char *to, int room, const char *o, int turned, int small)       /* small: how high an x is */
{
    char *end;
    int wide = strtol(o, &end, 10), n = snprintf(to, room, "%d", wide), i, skips = 0;

    while (n < room - 24) {
        int v[4];
        char how;
        while (*end == ' ') end++;
        if (!(how = *end)) break;
        end++;
        for (i = 0; i < (how == 'Q' ? 4 : 2); i++) v[i] = strtol(end, &end, 10);
        if (how == 'M') skips = !turned && v[1] > small + 15;
        if (skips) continue;
        n += snprintf(to + n, room - n, " %c", how);
        for (i = 0; i < (how == 'Q' ? 4 : 2); i++) n += snprintf(to + n, room - n, " %d", !turned ? v[i] : i & 1 ? small - v[i] : wide - v[i]);
    }
}
static void with_mark(PAGE *g, const char *o, int font, int mark, char letter, const SPOT *a, float base, float down)
{
    static const char *const marks[] = { 0, "0 M-85 585 L-5 735 L145 735 L20 585 L-85 585",
        "0 M-160 585 Q-160 705 -72 705 Q-40 705 5 684 Q42 667 60 667 Q86 667 90 705 L165 705 Q160 585 74 585 Q42 585 -5 606 Q-40 622 -58 622 Q-82 622 -86 585 L-160 585",
        "0 M-140 595 L-25 595 L-25 710 L-140 710 L-140 595 M25 595 L140 595 L140 710 L25 710 L25 595" };
    char other[1500];
    float at[5];
    SPOT m = *a;
    int k, small = font == WRITE_ANTON ? 733 : 525;

    if (mark == TURNED || letter == 'i') altered(other, sizeof other, o, mark == TURNED, small), o = other;
    letter_of(g, o, a);
    if (mark == TURNED) return;
    base -= down * ((letter < 'a' ? alphabet[font].cap : small + 5) - 525);
    if (font == WRITE_ANTON) m.across *= 0.68f;
    for (k = 0; k < 5; k++) at[k] = k == 0 ? base : base - down * alphabet[font].cap;
    m.left += strtol(o, 0, 10) / 2.0f * a->across, m.y = at;
    letter_of(g, marks[mark], &m);
}
static float text_line(PAGE *g, int font, const char *s, float x, float base, float across, float down)
{
    float at[5];
    int k;
    for (k = 0; k < 5; k++) at[k] = k == 0 ? base : base - down * alphabet[font].cap;
    at[4] = base - down * ANTON_DESC;
    while (*s && (*s != '|' || font >= WRITE_ANTON)) {          /* in what the port writes it is a letter like the others: a player's name may have it */
        const char *o;
        char letter = 0;
        int mark = font != WRITE_OTHER && (unsigned char)*s > 127 ? marked(*s, &letter) : 0;
        if (font == WRITE_OTHER) o = hd_letter(&s); else o = alphabet[font].letter[letter ? (unsigned char)letter : (unsigned char)*s], s++;
        SPOT a = { x, across, 0, at, 0, 0, 0, 0, alphabet[font].cap, 0 };
        if (!o) continue;
        if (g && mark) with_mark(g, o, font, mark, letter, &a, base, down);
        else if (g) letter_of(g, o, &a);
        x += strtol(o, 0, 10) * across;
    }
    return x;
}
/* what is written on w x h dots of g, put on them */
static int inks(PAGE *g, PAINT *on, float y0, float top, float high, unsigned ink, unsigned low, unsigned around, float edge)
{
    int i, n = g->W * g->H;
    float *part = malloc(n * sizeof *part), *far = around ? malloc(n * sizeof *far) : 0, *shut = 0;
    int ok = part && (far || !around);

    if (ok) filled(g->turn, g->W, g->H, part);
    if (ok && around) ok = away(part, g->W, g->H, far, (int)(edge > 6 ? edge + 6 : edge + 3) * g->times);
    if (ok && edge > 6 && (shut = calloc(2 * n, sizeof *shut))) {      /* the narrow gaps that such an edge leaves are of it too: those where a disc of 4 dots does not fit */
        for (i = 0; i < n; i++) shut[n + i] = far[i] > (edge + 4) * g->times;
        if (!away(shut + n, g->W, g->H, shut, 8 * g->times)) free(shut), shut = 0;
    }
    for (i = 0; ok && i < n; i++) {
        if (around) { float d = far[i] / g->times - edge, e = shut ? 4 - shut[i] / g->times : d; put(&on[i], e < d ? e : d, around); }
        if (part[i] > 0) put(&on[i], (0.5f - part[i]) / g->times, ink == low ? ink : mixed(ink, low, ((i / g->W + 0.5f) / g->times + y0 - top) / high));
    }
    free(part); free(far); free(shut);
    memset(g->turn, 0, (g->W + 2) * g->H * sizeof *g->turn);
    return ok;
}
/* those of w x h dots of a sheet from x0, y0. on: 0, are there any? */
float hd_write(unsigned *to, int w, int h, int font, const char *s, float x, float base, float cap, unsigned ink, unsigned around, float edge)
{
    float k = cap / alphabet[font].cap, end = text_line(0, font, s, x, 0, k, k);
    int room = (int)edge + 3, x0 = (int)x - room, y0 = (int)(base - cap * 1.3f) - room, i, j, c;
    PAGE g = { 0, 0, (int)(end - x) + 2 * room + 1, (int)(cap * 1.7f) + 2 * room + 1, 1, 0 };
    PAINT *on;

    if (!to || !*s) return end;
    g.turn = calloc((g.W + 2) * g.H, sizeof *g.turn);
    on = calloc(g.W * g.H, sizeof *on);
    for (i = 0; on && i < g.W * g.H; i++) on[i].sharp = 1;
    if (g.turn && on) {
        text_line(&g, font, s, x - x0, base - y0, k, k);
        if (inks(&g, on, 0, 0, 1, ink, ink, around, edge)) for (j = 0; j < g.H; j++) for (i = 0; i < g.W; i++) {
            const PAINT *p = &on[j * g.W + i];
            unsigned *d;
            float a, left;
            if (p->a <= 0 || i + x0 < 0 || i + x0 >= w || j + y0 < 0 || j + y0 >= h) continue;
            d = &to[(j + y0) * w + i + x0];
            left = (*d >> 24) / 255.0f * (1 - p->a);            /* of what there was */
            a = p->a + left;
            unsigned r = (unsigned)(a * 255 + 0.5f) << 24;
            for (c = 0; c < 3; c++) {
                float v = ((c == 0 ? p->r : c == 1 ? p->g : p->b) + (*d >> (16 - 8 * c) & 255) * left) / a + 0.5f;
                r |= (unsigned)(v > 255 ? 255 : v) << (16 - 8 * c);
            }
            *d = r;
        }
    }
    free(g.turn); free(on);
    return end;
}
static int texts_of(int which, int x0, int y0, int w, int h, int times, PAINT *on)
{
    PAGE g = { 0, 0, w * times, h * times, times, 0 };
    int i, k, some = 0, ok = 1;

    for (i = 0; i < WROTE; i++) {
        float down = wrote[i].high / alphabet[wrote[i].font].cap;
        if (wrote[i].sheet != which || wrote[i].base < y0 || wrote[i].base > y0 + h + 1) continue;
        if (!on) return 1;
        if (!g.turn && !(g.turn = calloc((g.W + 2) * g.H, sizeof(float)))) return 0;
        if (!wrote[i].at[2] && wrote[i].text[1]) {
            float wide = text_line(0, wrote[i].font, wrote[i].text, 0, 0, 1, 1);
            text_line(&g, wrote[i].font, wrote[i].text, wrote[i].at[0] / 10.0f - x0, wrote[i].base - y0, wrote[i].at[1] / 10.0f / wide, down);
        } else for (k = 0; wrote[i].text[k]; k++) {
            char one[2] = { wrote[i].text[k], 0 };
            int across = wrote[i].at[2 * k + 1];
            if (k && signs_made & XBOX && has_signs(which) && (*one == '1' || *one == '2') && (wrote[i].text[0] == 'L' || wrote[i].text[0] == 'R')) *one = *one == '1' ? 'B' : 'T', across = which == HD_KEYS ? 118 : 131;    /* LB, RB, LT and RT */
            text_line(&g, wrote[i].font, one, wrote[i].at[2 * k] / 10.0f - x0, wrote[i].base - y0, across / 10.0f / strtol(alphabet[wrote[i].font].letter[(unsigned char)*one], 0, 10), down);
        }
        some = 1;
        if (!(ok = inks(&g, on, y0, wrote[i].base - wrote[i].high, wrote[i].high, wrote[i].ink, wrote[i].low, wrote[i].around, wrote[i].edge))) break;
    }
    free(g.turn);
    return ok && some;
}
static int texts(int n, int times, PAINT *on) { return texts_of(sign[n].sheet, sign[n].x, sign[n].y, sign[n].w, sign[n].h, times, on); }

/* ---- the buttons of an Xbox gamepad ----
 * In the place of each shape of the PlayStation, the one that is there on the other: its letter on a dark disc. is: the shape; o and x, those of yes and no,
 * that CONFIRM BUTTON changes. r: up to the edge */
static const struct { short sheet; float x, y, r; char is; } shape[] = {
    { HD_CHALLENGE, 138, 457.7f, 10.1f, 'o' }, { HD_CHALLENGE, 138, 490.2f, 10.1f, 'x' }, { HD_GALLERY, 10, 74, 10.1f, 'o' }, { HD_GALLERY, 73.5f, 74, 10.1f, 'x' },
    { HD_RESULTS, 10, 173, 10.1f, 't' }, { HD_RESULTS, 120, 173, 10.1f, 's' }, { HD_RESULTS, 252, 173, 10.1f, 'o' }, { HD_RESULTS, -4, 237, 10.1f, 'o' }, { HD_RESULTS, 98.5f, 237, 10.1f, 'x' },
    { HD_COMMAND, 8, 248, 7.9f, 'o' }, { HD_COMMAND, 8, 264, 7.9f, 'x' }, { HD_COMMAND, 40, 248, 7.9f, 't' }, { HD_COMMAND, 40, 264, 7.9f, 's' },
    { HD_KEYS, 16, 464, 10.1f, 's' }, { HD_KEYS, 48, 464, 10.1f, 'c' }, { HD_KEYS, 80, 464, 10.1f, 't' }, { HD_KEYS, 112, 464, 10.1f, 'r' },
    { HD_EDIT, 40, 16, 7.9f, 'o' }, { HD_EDIT, 40, 32, 7.9f, 'x' }, { HD_EDIT, 184, 16, 7.9f, 't' }, { HD_EDIT, 184, 32, 7.9f, 's' },
    { HD_SERVICE, 27.12f, 76.64f, 27.2f, 's' }, { HD_SERVICE, 283.12f, 76.64f, 27.2f, 't' }, { HD_SERVICE, 27.12f, 140.64f, 27.2f, 'c' }, { HD_SERVICE, 283.12f, 140.64f, 27.2f, 'r' }, { HD_SERVICE, 27.12f, 204.64f, 27.2f, 's' }, { HD_SERVICE, 283.12f, 204.64f, 27.2f, 't' },
    { HD_SERVICE, 27.12f, 268.64f, 27.2f, 'c' }, { HD_SERVICE, 283.12f, 268.64f, 27.2f, 'r' }, { HD_SERVICE, 27.12f, 364.64f, 27.2f, 's' }, { HD_SERVICE, 283.12f, 364.64f, 27.2f, 't' }, { HD_SERVICE, 27.12f, 428.64f, 27.2f, 'c' }, { HD_SERVICE, 283.12f, 428.64f, 27.2f, 'r' },
    { HD_ORDER, 224, 577.5f, 21, 's' }, { HD_ORDER, 376, 577.5f, 21, 'c' }, { HD_ORDER, 528, 577.5f, 21, 't' } };
static int over_signs(int n, int times, PAINT *on)
{
    PAGE g = { 0, 0, sign[n].w * times, sign[n].h * times, times, 0 };
    int i, k, ok = 1, which = sign[n].sheet;

    if (!(signs_made & XBOX)) return 1;
    for (i = 0; ok && i < (int)(sizeof shape / sizeof *shape); i++) {
        static const unsigned ink[4][2] = { { 0xFF35B435, 0xFF7BE67B }, { 0xFFEB3C3C, 0xFFFF8C8C }, { 0xFF2F80F5, 0xFF7DB8FF }, { 0xFFF5BE1E, 0xFFFFE16E } };
        float cx = shape[i].x - sign[n].x, cy = shape[i].y - sign[n].y, r = shape[i].r, cap = r * 1.12f, across, wide, edge = which == HD_ORDER || which == HD_SERVICE ? 2 : 1.2f;
        char one[2] = { 0, 0 };
        int is = shape[i].is;
        if (shape[i].sheet != which || cx + r < 0 || cx - r > sign[n].w || cy + r < 0 || cy - r > sign[n].h) continue;
        if (!g.turn && !(g.turn = calloc((g.W + 2) * g.H, sizeof(float)))) return 0;
        k = is == 's' ? 2 : is == 't' ? 3 : is == 'c' ? 0 : is == 'r' ? 1 : (is == 'x') == !(signs_made & CROSSED) ? 0 : 1;        /* cross is A, circle B, square X and triangle Y: by their place */
        *one = "ABXY"[k];
        for (is = 0; is < g.W * g.H; is++) {
            float far = disc((is % g.W + 0.5f) / times, (is / g.W + 0.5f) / times, cx, cy, r);
            if (far > 1) continue;
            put(&on[is], far, which == HD_COMMAND || which == HD_EDIT ? 0xFF686868 : BLACK); put(&on[is], far + edge, mixed(0xFF3E414B, 0xFF1C1D22, ((is / g.W + 0.5f) / times - cy + r) / (2 * r)));
        }
        across = cap / alphabet[ARCHIVO].cap, wide = text_line(0, ARCHIVO, one, 0, 0, across, across);
        text_line(&g, ARCHIVO, one, cx - wide / 2, cy + cap / 2, across, across);
        ok = inks(&g, on, 0, cy - cap / 2, cap, ink[k][0], ink[k][1], 0, 0);
    }
    free(g.turn);
    return ok;
}

/* ---- HD_EDIT: the buttons under CHARACTER SETTING's colours, and R2 PAUSE ----
 * What is straight is as it was: each dot, larger. The letters by their outlines, START and SELECT written, and the signs as COMMAND's */
static const struct { unsigned long long sum; int at; } edit_tile[] = {
    { 0xd080ea7a9a8842e1ull, 1 }, { 0xff63c4e26a545ee5ull, 5 }, { 0x16d9197995901e64ull, 10 }, { 0xb8a7c6a8e727e7c5ull, 14 }, { 0x30419536544052efull, 15 }, { 0xe752432bf29e6505ull, 17 }, { 0x0a1fc6e54a009a03ull, 21 }, { 0x4fd3b12575c78594ull, 26 }, { 0xfba923f05ccee397ull, 30 }, { 0x0192e844312b3ae9ull, 31 }, { 0x00535d494a65636dull, 36 }, { 0x1886c28135a9de1dull, 37 }, { 0xbacec19c9f1031c9ull, 38 },
    { 0xfd13d8adfe312925ull, 3 }, { 0xe8aa5a3679175a03ull, 6 }, { 0x591955dbe97fcfb5ull, 32 } };            /* and the line over them: between two signs, and its end at the right */
#define EDIT_TILES (int)(sizeof edit_tile / sizeof *edit_tile)
static unsigned *edit_dots;
static unsigned edit_dot(int x, int y) { return edit_dots[y * 512 + x]; }

int hd_tile(unsigned (*dot)(int x, int y))
{
    static int seen, had[EDIT_TILES];
    unsigned long long sum = 14695981039346656037ull;
    int i, k, x, y;

    for (i = 0; i < 32 * 32; i++) sum = (sum ^ dot(i & 31, i >> 5)) * 1099511628211ull;
    for (k = 0; k < EDIT_TILES && edit_tile[k].sum != sum; k++) {}
    if (k == EDIT_TILES || (!edit_dots && seen < EDIT_TILES && !(edit_dots = calloc(512 * 96, sizeof *edit_dots)))) return 0;
    if (!had[k] && edit_dots) {
        for (had[k] = 1, seen++, i = 0; i < 32 * 32; i++) edit_dots[((edit_tile[k].at >> 4) * 32 + (i >> 5)) * 512 + (edit_tile[k].at & 15) * 32 + (i & 31)] = dot(i & 31, i >> 5);
        if (seen == EDIT_TILES) {                       /* those with nothing go on as the one before them */
            for (y = 0; y < 96; y++) for (x = 32; x < 512; x++) if (!edit_dots[y * 512 + x]) edit_dots[y * 512 + x] = edit_dots[y * 512 + x - 1];
            for (y = 0; y < 96; y++) for (x = 511; x >= 0; x--) if (!edit_dots[y * 512 + x] && x < 511) edit_dots[y * 512 + x] = edit_dots[y * 512 + x + 1];
            hd_keep(HD_EDIT, 512, 96, edit_dot);
            free(edit_dots), edit_dots = 0;
        }
    }
    return 1 + edit_tile[k].at;
}

static void edit_signs(PAINT *p, float x, float y)
{
    float a, b, u, v, far;
    int low = y >= 24, as_cross = low == !(signs_made & CROSSED);

    if (signs_made & XBOX) return;
    if (x < 50) {                                       /* circle and cross */
        a = x - 40, b = y - (low ? 32 : 16), u = fabsf(a - b), v = fabsf(a + b);
        if (fabsf(a) > 8.5f || fabsf(b) > 8.5f) return;
        if (as_cross) { far = both((u < v ? u : v) * 0.7071f - 2.2f, both(fabsf(a), fabsf(b)) - 7); put(p, far - 1, ROW_EDGE); put(p, far, 0xFF49D6FF); }
        else { far = hypotf(a, b); put(p, far - 8, ROW_EDGE); put(p, far - 7, 0xFFFF7878); put(p, far - 3.6f, ROW_EDGE); put(p, far - 2.6f, EDIT_GREY); }
    } else if (!low) {                                  /* triangle: how far in from its edge */
        far = both((fabsf(x - 184) - 1.6f - (y - 9) * 0.43f) * 0.9187f, fabsf(y - 16) - 7);
        put(p, far, ROW_EDGE); put(p, far + 1, 0xFFA7FFA7); put(p, far + 3.6f, ROW_EDGE); put(p, far + 4.5f, EDIT_GREY);
    } else {
        far = box(x, y, 177, 191, 25, 39);
        put(p, far, ROW_EDGE); put(p, far + 1, 0xFFFFA7FF); put(p, far + 4, ROW_EDGE); put(p, far + 5, EDIT_GREY);
    }
}

static int edit_frame(int n, int times)
{
    static const struct { short x, y, w, h; } less[] = { { 32, 8, 16, 32 }, { 177, 9, 14, 30 }, { 322, 9, 24, 30 }, { 464, 8, 32, 32 } };      /* what is drawn apart */
    int w = sign[n].w, h = sign[n].h, W = w * times, H = h * times, i, k, x, y, ok, top = sign[n].y == 0, xbox = signs_made & XBOX;
    const unsigned *from = sheet[HD_EDIT].dots + sign[n].y * 512 + sign[n].x;
    unsigned *to = new_dots + place[n].y * times * (WIDE * times) + place[n].x * times, last = 0, *mine = malloc(w * h * sizeof *mine);
    unsigned char *mask = calloc(w * h, 1);             /* R2 PAUSE's letters */
    float *part = malloc(W * H * sizeof *part);
    PAINT *on = malloc(W * H * sizeof *on);
    PAGE g = { 0, 0, W, H, times, 0 };

    ok = mine && mask && part && on;
    for (i = 0; ok && i < w * h; i++) {
        unsigned c = mine[i] = from[i / w * 512 + i % w];
        x = i % w, y = i / w;
        if (top) {
            for (k = 0; k < 4; k++) if (x >= less[k].x && x < less[k].x + less[k].w && y >= less[k].y && y < less[k].y + less[k].h && !(k == 2 && x >= 345)) mine[i] = EDIT_GREY;
        } else if (sign[n].x && y < 12) mask[i] = c == 0xFF2B2B2B, mine[i] = WHITE;
    }
    if (ok && xbox && sign[n].x) for (y = 1; y < 11; y++) for (x = 27; x < 35; x++) mask[y * w + x] = y < 3 || x == 30 || x == 31;     /* RT PAUSE */
    for (i = 0; ok && i < W * H; i++) { PAINT p = { 0, 0, 0, 0, times }; unsigned c = mine[i / W / times * w + i % W / times]; if (c) put(&p, -FAR, c); on[i] = p; }
    if (ok && !top && (ok = trace(mask, w, h, times, part, 1))) for (i = 0; i < W * H; i++) if (part[i] > 0) put(&on[i], (0.5f - part[i]) / times, 0xFF2B2B2B);
    for (i = 0; ok && top && i < W * H; i++) {
        float X = (i % W + 0.5f) / times, Y = (i / W + 0.5f) / times;
        if ((X < 50 || (X > 176 && X < 192)) && Y > 7 && Y < 41) edit_signs(&on[i], X, Y);
        else if (X > 463 && X < 497 && Y > 7 && Y < 41) {
            float y0 = Y < 23.5f ? 8 : 24, far = box_round(X, Y, 464, 496, y0, y0 + 15 + (y0 > 8), 2);
            put(&on[i], far, ROW_EDGE); put(&on[i], far + 1, 0xFFADADAD);
        }
    }
    for (k = 0; ok && top && k < 2; k++) {
        static const char *const word[2] = { "START", "SELECT" };
        float wide = text_line(0, HEAVY, word[k], 0, 0, 1, 1), base = k ? 36.8f : 20.3f, cap = 9;
        if ((ok = (g.turn || (g.turn = calloc((W + 2) * H, sizeof(float)))) != 0)) {
            text_line(&g, HEAVY, word[k], 467, base, 26 / wide, cap / alphabet[HEAVY].cap);
            ok = inks(&g, on, 0, base - cap, cap, WHITE, WHITE, 0, 0);
        }
        if (ok) {                                       /* R1 and L1, or RB and LB */
            float across = 12 / 15.8f, down = 12.0f / alphabet[HEAVY].cap;
            const char *one = k ? "L" : "R", *two = xbox ? "B" : "1";
            base = k ? 38 : 22;
            text_line(&g, HEAVY, one, 323, base, across * (k ? 12.2f : 13.8f) / text_line(0, HEAVY, one, 0, 0, 1, 1), down);
            text_line(&g, HEAVY, two, xbox ? 334 : 335, base, across * (xbox ? 12.4f : 8.2f) / text_line(0, HEAVY, two, 0, 0, 1, 1), down);
            ok = inks(&g, on, 0, base - 12, 12, WHITE, WHITE, ROW_EDGE, 1.1f);
        }
    }
    if (ok && top) ok = over_signs(n, times, on);
    for (y = 0; ok && y < H; y++) for (x = 0; x < W; x++) to[y * WIDE * times + x] = last = dot_of(&on[y * W + x], last);
    free(g.turn); free(mine); free(mask); free(part); free(on);
    return ok;
}

/* ---- what a challenge asks for ----
 * 512 x 192, and in the game's sheet it is turned: it goes up from its last line */
static int card_is, card_made;              /* the challenge, and 40 more in Spanish; which one the thread is at */
static float card_text(PAGE *g, const char *s, float x, float y, float size, float most);
/* a title of GALLERY's ENDING, in the middle of its place */
static int titles_are, titles_made;         /* 1: in Spanish; what the thread is at */
static int title_of(int n, int spanish, int times, PAINT *on)
{
    PAGE g = { calloc((title[n].w * times + 2) * TITLE_HIGH * times, sizeof(float)), 0, title[n].w * times, TITLE_HIGH * times, times, 0 };
    const char *s = title[n].text[spanish];
    float size = 19.5f, most = title[n].w - 6, wide = text_line(0, BOLD, s, 0, 0, size / 1000, 0);
    int i, ok, font = BOLD;

    if (!g.turn) return 0;
    if (wide > 158) font = BOLD_NARROW, wide = text_line(0, font, s, 0, 0, size / 1000, 0);
    if (wide > most) size *= most / wide, wide = most;
    for (i = 0; i < g.W * g.H; i++) { PAINT p = { 0, 0, 0, 0, times }; on[i] = p; }
    text_line(&g, font, s, (title[n].w - wide) / 2, 17, size / 1000, size / 1000);
    ok = inks(&g, on, 0, 0, 1, 0xFF3F3F3F, 0xFF3F3F3F, WHITE, 1.7f);
    free(g.turn);
    return ok;
}
static int title_piece(int n, int times)
{
    int i, x, y, ok, W = sign[n].w * times, H = sign[n].h * times;
    unsigned *to = new_dots + place[n].y * times * (WIDE * times) + place[n].x * times;
    PAINT *on = malloc(W * H * sizeof *on);

    for (i = 0; i < TITLES && !(title[i].x == sign[n].x && title[i].y == sign[n].y); i++) {}
    if ((ok = on && i < TITLES && title_of(i, titles_made, times, on))) for (y = 0; y < H; y++) for (x = 0; x < W; x++) to[y * WIDE * times + x] = dot_of(&on[y * W + x], WHITE);
    free(on);
    return ok;
}
int hd_title_dots(unsigned *to)
{
    PAINT *on = malloc(256 * TITLE_HIGH * sizeof *on);
    int n, x, y, ok = on != 0;

    memset(to, 0, 256 * 512 * sizeof *to);
    for (n = 0; ok && n < TITLES; n++) if ((ok = title_of(n, titles_are, 1, on)))
        for (y = 0; y < TITLE_HIGH; y++) for (x = 0; x < title[n].w; x++) to[(title[n].y + y) * 256 + title[n].x + x] = dot_of(&on[y * title[n].w + x], 0);
    free(on);
    return ok;
}
int hd_title_at(int n, int *x, int *y, int *h)
{
    if (n < 0 || n >= TITLES) return 0;
    *x = title[n].x; *y = title[n].y; *h = TITLE_HIGH;
    return title[n].w;
}
static float card_text(PAGE *g, const char *s, float x, float y, float size, float most)
{
    float across = size / 1000, wide = text_line(0, HEAVY, s, 0, 0, across, across);
    int font = HEAVY;
    if (wide > most) font = HEAVY_NARROW, wide = text_line(0, HEAVY_NARROW, s, 0, 0, across, across);
    text_line(g, font, s, x, y, wide > most ? across * most / wide : across, across);
    return x + (wide > most ? most : wide);
}
static int card(int which, int times, PAINT *on)
{
    PAGE g = { calloc((512 * times + 2) * 192 * times, sizeof(float)), 0, 512 * times, 192 * times, times, 0 };
    const char *const *w = challenge_word[which / 40];
    char s[64];
    int i, x, y, ok, pass;
    float at;

    if (!g.turn) return 0;
    for (y = 0; y < g.H; y++) for (x = 0; x < g.W; x++) {       /* its edge */
        PAINT p = { 0, 0, 0, 0, times };
        float X = (x + 0.5f) / times, Y = (y + 0.5f) / times;
        put(&p, rounded(X, Y, 0, 512, 0, 192, 15.9f), ORANGE); cut(&p, rounded(X, Y, 3, 509, 3, 189, 13.3f));
        on[y * g.W + x] = p;
    }
    for (pass = 0, ok = 1; ok && pass < 2; pass++) {
        if (!pass) {
            snprintf(s, sizeof s, "%s %d", w[0], which % 40 + 1); at = card_text(&g, s, 18, 35, 18, 200) + 26;
            snprintf(s, sizeof s, "%s %c", w[1], challenge[which % 40].level); at = card_text(&g, s, at, 35, 18, 120) + 26;
            snprintf(s, sizeof s, "%s: %d", w[2], challenge[which % 40].members); card_text(&g, s, at, 35, 18, 190);
        }
        for (i = 0; i < 2; i++) {
            const char *t = challenge[which % 40].text[which / 40][i];
            if (!pass) card_text(&g, w[3 + i], 34, 63 + i * 63, 13, 300);
            else for (y = 84 + i * 63; t; y += 20, t = strchr(t, '|'), t += t != 0) card_text(&g, t, 50, y, 16, 446);
        }
        ok = inks(&g, on, 0, 0, 1, pass ? 0xFFF07500 : 0xFF34C6B6, pass ? 0xFFF07500 : 0xFF34C6B6, 0xFF343434, 1.3f);
    }
    free(g.turn);
    return ok;
}
static int card_piece(int n, int times)      /* and the other sheet that is turned */
{
    int W = 512 * times, H = sign[n].w * times, x, y, ok, done = sign[n].sheet == HD_DONE;
    unsigned *to = new_dots + place[n].y * times * (WIDE * times) + place[n].x * times;
    PAINT *on = malloc(W * H * sizeof *on);

    if (on && done) for (x = 0; x < W * H; x++) { PAINT p = { 0, 0, 0, 0, times }; on[x] = p; }
    if ((ok = on && (done ? texts_of(HD_DONE, 0, 0, 512, 256, times, on) : card(card_made, times, on)))) for (y = 0; y < H; y++) for (x = 0; x < W; x++) to[(W - 1 - x) * WIDE * times + y] = dot_of(&on[y * W + x], done ? 0x505B5A : 0x343434);
    free(on);
    return ok;
}
int hd_card_dots(unsigned *to)
{
    PAINT *on = malloc(512 * 192 * sizeof *on);
    int i, ok;

    if ((ok = on && card(card_is, 1, on))) for (i = 0; i < 512 * 192; i++) to[i] = dot_of(&on[i], 0);
    free(on);
    return ok;
}

/* one word, on a piece of a sheet that begins at x, y */
static int anton_word(int n, int x, int y, int W, int H, int times, float *part)
{
    PAGE g = { calloc((W + 2) * H, sizeof(float)), 0, W, H, times, 0 };
    int i;

    if (!g.turn) return 0;
    for (i = 0; word[n].text[i]; i++) {
        unsigned char c = word[n].text[i];
        float at[5];
        SPOT a = { word[n].at[i * 2] / 20.0f, word[n].at[i * 2 + 1] / 20.0f / strtol(anton[c], 0, 10), 0, at, c >= 'a' && c <= 'z', 0, x, y, ANTON_CAP };
        int k;
        for (k = 0; k < 5; k++) at[k] = word[n].at_y[k] + word[n].y;
        letter_of(&g, anton[c], &a);
    }
    filled(g.turn, W, H, part);
    free(g.turn);
    return 1;
}

/* ---- the signs of the fight, the small letters and TIME COUNT ----
 * All by their outlines (letters_at.h): one of the set, on a piece. The edge around is as thick everywhere, by how far each dot is from the outline */
#define BEHIND_GO(n) (sign[n].sheet == HD_SIGNS && sign[n].x == 512 && sign[n].y == 584)      /* a disc, and no letters */
static int in_piece(int k, int n)
{
    float x = set[k].at[0] / 20.0f - sign[n].x, y = set[k].at_y[0] - sign[n].y;
    if (set[k].sheet != sign[n].sheet) return 0;
    return set[k].round > 1 ? sign[n].h == 376 && (sign[n].x > 0) == (set[k].round == 3) : set[k].round ? sign[n].y == 0 : x >= -2 && x < sign[n].w && y > 0 && y <= sign[n].h;
}

static int set_drawn(int k, int n, PAGE *g, float *part)
{
    int i, W = g->W, H = g->H;

    memset(g->turn, 0, (W + 2) * H * sizeof *g->turn);
    for (i = 0; g->far && i < W * H; i++) g->far[i] = 1e6f;
    for (i = 0; set[k].text[i]; i++) {
        unsigned char c = set[k].text[i];
        const char *s = c < 128 ? (set[k].font ? archivo : anton)[c] : 0;
        SPOT a = { 0, 0, set[k].lean, set[k].at_y, !set[k].font && c >= 'a' && c <= 'z', set[k].round, sign[n].x, sign[n].y, set[k].font && ((c >= '0' && c <= '9') || c >= 'A') && c != '[' && c != ']' && c != '^' ? ARCHIVO_CAP : ANTON_CAP };
        if (!s) return 0;
        if (set[k].round > 1 && c == 'L') s = "349 M0 0 L0 859 L172 859 L172 146 L299 146 L299 0 L0 0";      /* around the ring its foot is shorter: it does not touch the next one */
        a.left = set[k].at[i * 2] / (set[k].round ? 50.0f : 20.0f); a.across = set[k].at[i * 2 + 1] / (set[k].round ? 50.0f : 20.0f) / strtol(s, 0, 10);
        if (a.round > 1) a.turn = a.left, a.across *= 2.5f, a.left = set[k].at[i * 2 + 1] / -40.0f;
        letter_of(g, s, &a);
    }
    filled(g->turn, W, H, part);
    return 1;
}

/* what the set takes of the piece, in the game's dots */
static void set_room(int k, int n, int *x0, int *y0, int *x1, int *y1)
{
    int m = strlen(set[k].text), more = (int)(set[k].edge + 1.99f), high = set[k].at_y[0] - set[k].at_y[3] + 1;

    if (set[k].round) { *x0 = *y0 = 0; *x1 = sign[n].w; *y1 = 62; return; }
    *x0 = set[k].at[0] / 20 - more - sign[n].x; *x1 = (set[k].at[2 * m - 2] + set[k].at[2 * m - 1]) / 20 + 1 + more + (int)(set[k].lean * high + 0.99f) - sign[n].x;
    *y0 = (int)(set[k].at_y[2] < set[k].at_y[3] ? set[k].at_y[2] : set[k].at_y[3]) - more - sign[n].y; *y1 = (int)(set[k].at_y[4] > set[k].at_y[0] + 1 ? set[k].at_y[4] : set[k].at_y[0] + 1) + more - sign[n].y;
    if (!set[k].text[1] && !set[k].lean && set[k].at_y[0] < 100) {        /* one of those that go one by one, each 16 x 16: all of it */
        *x0 = (*x0 + *x1) / 2 / 16 * 16; *x1 = *x0 + 16; *y0 = (*y0 + *y1) / 2 / 16 * 16; *y1 = *y0 + 16;
    }
    if (*x0 < 0) *x0 = 0;
    if (*y0 < 0) *y0 = 0;
    if (*x1 > sign[n].w) *x1 = sign[n].w;
    if (*y1 > sign[n].h) *y1 = sign[n].h;
}

static float had_there(int n, int k, int x, int y)          /* how much of a dot of the game's is letter */
{
    unsigned c = sheet[sign[n].sheet].dots[(sign[n].y + y) * sheet[sign[n].sheet].w + sign[n].x + x];
    if (!c || (sign[n].sheet == HD_SIGNS && c == EMPTY)) return 0;
    if (set[k].around == BLACK) return (c >> 8 & 255) * (c >> 24) / 65025.0f;
    if (!set[k].around) return (c >> 8 & 255) / 255.0f;
    return part_in(c, set[k].ink, set[k].around);
}

/* GO and K.O.: the hollow of an O is all of the edge's colour. What the edge leaves and cannot be come to from outside */
static void hollows(PAGE *g, float edge)
{
    int n = g->W * g->H, *next = malloc(n * sizeof *next), i, k, most = 0, at = 0;
    char *seen = calloc(n, 1);

    if (next && seen) {
#define TO(j) do { int t = (j); if (!seen[t] && g->far[t] > edge * edge) seen[t] = 1, next[most++] = t; } while (0)
        for (i = 0; i < g->W; i++) { TO(i); TO(n - 1 - i); }
        for (i = 0; i < g->H; i++) { TO(i * g->W); TO(i * g->W + g->W - 1); }
        while (at < most) {
            i = next[at++]; k = i % g->W;
            if (k) TO(i - 1);
            if (k < g->W - 1) TO(i + 1);
            if (i >= g->W) TO(i - g->W);
            if (i < n - g->W) TO(i + g->W);
        }
        for (i = 0; i < n; i++) if (!seen[i] && g->far[i] > (edge - g->times) * (edge - g->times)) {
            int x = i % g->W, y = i / g->W, d, out = 0;
            for (d = 1; d <= g->times && !out; d++) out = x < d || seen[i - d] || x + d >= g->W || seen[i + d] || y < d || seen[i - d * g->W] || y + d >= g->H || seen[i + d * g->W];
            if (!out) g->far[i] = 0;
        }
    }
    free(next); free(seen);
}

/* 1: all of the piece is done; 0: there is something else in it, as it was; -1: no memory. The two versions of the game are not to be the same, nor the
 * patches: a word goes only where the game has it */
static int vectors(int n, int times)
{
    int w = sign[n].w, h = sign[n].h, W = w * times, H = h * times, x, y, k, i, j, all = 1, some = BEHIND_GO(n), X0, Y0, X1, Y1;
    PAGE g = { malloc((W + 2) * H * sizeof(float)), malloc(W * H * sizeof(float)), W, H, times, 0 };
    float *part = malloc(W * H * sizeof *part), *far = g.far;
    PAINT *p = calloc(W * H, sizeof *p);
    char *mine = calloc(W * H, 1);
    unsigned *to = new_dots + place[n].y * times * (WIDE * times) + place[n].x * times, last;

    if (!g.turn || !far || !part || !p || !mine) { free(g.turn); free(far); free(part); free(p); free(mine); return -1; }
    for (i = 0; i < W * H; i++) p[i].sharp = times;
    if (sign[n].sheet == HD_SIGNS) for (y = 0; y < H; y++) for (x = 0; x < W; x++) drawn(HD_SIGNS, sign[n].x + (x + 0.5f) / times, sign[n].y + (y + 0.5f) / times, &p[y * W + x]);
    for (k = 0; k < SETS; k++) {
        float wrong = 0, much = 0;
        if (!in_piece(k, n)) continue;
        g.far = set[k].around ? far : 0; g.most = (set[k].edge + 1) * times;
        if (!set_drawn(k, n, &g, part)) { all = 0; continue; }
        set_room(k, n, &X0, &Y0, &X1, &Y1);
        for (y = Y0; y < Y1; y++) for (x = X0; x < X1; x++) {
            float v = 0, had = had_there(n, k, x, y);
            for (j = 0; j < times; j++) for (i = 0; i < times; i++) v += part[(y * times + j) * W + x * times + i];
            v = fabsf(v / (times * times) - had);
            much += had; if (v > 0.3f) wrong += v;
        }
#ifdef HD_TEST
        if (times == 4) printf("%s%.0f%% %s", wrong > much * 0.53f ? "***" : "", 100 * wrong / much, set[k].text[0] < ' ' ? "(dibujo)" : set[k].text), puts("");
#endif
        if (wrong > much * 0.53f) { all = 0; continue; }
        if (set[k].edge > 6) hollows(&g, set[k].edge * times);
        some = 1;
        for (y = Y0 * times; y < Y1 * times; y++) for (x = X0 * times; x < X1 * times; x++) {
            i = y * W + x;
            if (set[k].around) {        /* under the letters of another that is there already */
                PAINT e = { 0, 0, 0, 0, times }, o = p[i];
                float d = part[i] >= 0.5f ? -1 : sqrtf(far[i]) / times - set[k].edge;
                if (!mine[i]) put(&p[i], d, set[k].around);
                else put(&e, d, set[k].around), p[i].r = o.r + e.r * (1 - o.a), p[i].g = o.g + e.g * (1 - o.a), p[i].b = o.b + e.b * (1 - o.a), p[i].a = o.a + e.a * (1 - o.a);
            }
            mine[i] = 1;
            if (part[i] > 0) put(&p[i], (0.5f - part[i]) / times, set[k].ink);
        }
    }
    for (y = 0; some && y < H; y++) for (last = 0, x = 0; x < W; x++) {
        if (!all && !mine[y * W + x]) continue;
        to[y * WIDE * times + x] = last = dot_of(&p[y * W + x], last);
    }
    free(g.turn); free(far); free(part); free(p); free(mine);
    return some && all;
}

/* the words of a piece, in the place of what was made of its own dots. Only the ones that are there: the two versions of the game are not to
 * be the same. had: how much of each dot of the game's is letter */
static int own_words(int n, int times, const float *had, float *part)
{
    int w = sign[n].w, h = sign[n].h, W = w * times, H = h * times, i, j, k, x, y;
    float *own = malloc(W * H * sizeof *own);

    if (!own) return 0;
    for (i = 0; i < WORDS; i++) {
        int m = strlen(word[i].text), x0 = word[i].at[0] / 20 - 1 - sign[n].x, x1 = (word[i].at[2 * m - 2] + word[i].at[2 * m - 1]) / 20 + 2 - sign[n].x, y0 = word[i].y - sign[n].y, y1 = y0 + word[i].h, far = 0;
        if (word[i].sheet != sign[n].sheet || x1 <= 0 || x0 >= w || y0 < 0 || y1 > h) continue;
        if (x0 < 0) x0 = 0;
        if (x1 > w) x1 = w;
        if (!anton_word(i, sign[n].x, sign[n].y, W, H, times, own)) { free(own); return 0; }
        for (y = y0; y < y1; y++) for (x = x0; x < x1; x++) {
            float v = 0;
            for (j = 0; j < times; j++) for (k = 0; k < times; k++) v += own[(y * times + j) * W + x * times + k];
            if (fabsf(v / (times * times) - had[y * w + x]) > 0.6f) far++;
        }
        if (far * (sign[n].how == SEEN ? 6 : 20) > (x1 - x0) * (y1 - y0)) continue;
        for (y = y0 * times; y < y1 * times; y++) memcpy(part + y * W + x0 * times, own + y * W + x0 * times, (x1 - x0) * times * sizeof *own);
    }
    free(own);
    return 1;
}

/* PLAYER ONE PLEASE SELECT, if it is what goes around the ring */
static int around_the_ring(int n, int times, const float *had, float *part)
{
    int w = sign[n].w, h = sign[n].h, W = w * times, H = h * times, k, i, j, x, y;
    float *own = malloc(W * H * sizeof *own), wrong = 0, much = 0;
    PAGE g = { malloc((W + 2) * H * sizeof(float)), 0, W, H, times, 0 };
    int ok = own && g.turn;

    for (k = 0; ok && k < SETS; k++) {
        if (!in_piece(k, n) || !set_drawn(k, n, &g, own)) continue;
        for (y = 0; y < h; y++) for (x = 0; x < w; x++) {
            float v = 0;
            if (hypotf(x + 0.5f - 192.17f, y + 0.5f - 184.17f) < 145) continue;
            for (j = 0; j < times; j++) for (i = 0; i < times; i++) v += own[(y * times + j) * W + x * times + i];
            v = fabsf(v / (times * times) - had[y * w + x]);
            much += had[y * w + x]; if (v > 0.3f) wrong += v;
        }
#ifdef HD_TEST
        printf("%s %.0f%%\n", set[k].text, 100 * wrong / much);
#endif
        if (wrong > much * 0.4f) break;
        for (y = 0; y < H; y++) for (x = 0; x < W; x++) {       /* under the ring they go on no further than its edge */
            float in = 0.5f + hypotf(x + 0.5f - 192.17f * times, y + 0.5f - 184.17f * times) - 141 * times;
            own[y * W + x] *= in < 0 ? 0 : in > 1 ? 1 : in;
        }
        memcpy(part, own, W * H * sizeof *part);
        break;
    }
    free(own); free(g.turn);
    return ok;
}

/* BUTTON, under the button that chooses each one in the order's screen: 7 dots high, wide and leaning. Made larger by itself it had no straight line left */
static int button_word(int n, int times, const float *had, float *part)
{
    static const struct { char is; float x, wide; } at[] = { { 'B', 44.3f, 8.5f }, { 'U', 54.3f, 8.6f }, { 'T', 64.1f, 8.8f }, { 'T', 73.9f, 8.8f }, { 'O', 83.4f, 8.9f }, { 'N', 93.2f, 8.7f } };
    int w = sign[n].w, h = sign[n].h, W = w * times, H = h * times, top = 604 - sign[n].y, low = 618 - sign[n].y, i, j, x, y, far = 0;
    float high[5] = { 614.95f, 0, 0, 607.6f, 616 }, *own = malloc(W * H * sizeof *own);
    PAGE g = { calloc((W + 2) * H, sizeof(float)), 0, W, H, times, 0 };
    int ok = own && g.turn;

    for (i = 0; ok && i < (int)(sizeof at / sizeof *at); i++) {
        const char *o = archivo[(int)at[i].is];
        SPOT a = { at[i].x, at[i].wide / strtol(o, 0, 10), 0.13f, high, 0, 0, 0, sign[n].y, ARCHIVO_CAP };
        letter_of(&g, o, &a);
    }
    if (ok) filled(g.turn, W, H, own);
    for (y = top; ok && y < low; y++) for (x = 0; x < w; x++) {           /* is it that word? */
        float v = 0;
        for (j = 0; j < times; j++) for (i = 0; i < times; i++) v += own[(y * times + j) * W + x * times + i];
        if (fabsf(v / (times * times) - had[y * w + x]) > 0.6f) far++;
    }
#ifdef HD_TEST
    printf("BUTTON: %d far\n", far);
#endif
    if (ok && far < 40) memcpy(part + top * times * W, own + top * times * W, (low - top) * times * W * sizeof *part);
    free(own); free(g.turn);
    return ok;
}

static int inked(int n, int times)
{
    int w = sign[n].w, h = sign[n].h, W = w * times, H = h * times, x, y, i, ok, how = sign[n].how, which = sign[n].sheet, wide = sheet[which].w, small = h <= 16;
    unsigned *to = new_dots + place[n].y * times * (WIDE * times) + place[n].x * times, last = 0, ink = sign[n].ink[0], paper = sign[n].ink[1];
    const unsigned *from = sheet[which].dots + sign[n].y * wide + sign[n].x;
    float *had = malloc(w * h * sizeof *had), *part = malloc(W * H * sizeof *part), *second = malloc(W * H * sizeof *second);

    PAINT *on = how == PANEL && signs_made & XBOX ? malloc(W * H * sizeof *on) : 0;
    unsigned at = how == BUTTON ? from[578 % 512 * wide + (sign[n].x == 304 ? 72 : sign[n].x == 152 ? 56 : 62)] : 0;      /* on it, or beside the arcade's letter */
    int glow = 0;
    const float edge = how == BUTTON ? 1 : which == HD_ORDER ? 1.9f : paper == BLACK ? 1.4f : 0.9f;
    const float half = (which == HD_SELECT && how == SOFT) || (which == HD_WIN && how == EDGE && h != 104) ? 0.62f : 0.5f;     /* white on black looks fatter than it is */
    int shape = at && (at & 0xFF) * 3 != (at & 0xFF) + (at >> 8 & 0xFF) + (at >> 16 & 0xFF);

    while (glow < INKS && sign[n].ink[glow]) glow++;
    if ((ok = had && part && second)) {
        for (y = 0; y < h; y++) for (x = 0; x < w; x++) {
            unsigned c = from[y * wide + x], most = c >> 16 & 255, least = most;
            float v;
            if (c == 0xFF8B9C9C || (how == SEEN && lines(sign[n].x + x + 0.5f, sign[n].y + y + 0.5f) < 0.9f)) c = most = least = 0;          /* what the sheet has between the pieces */
            for (i = 0; i < 16; i += 8) { unsigned k = c >> i & 255; if (k > most) most = k; if (k < least) least = k; }
            if (how == SEEN) { v = c ? 1 - most / 255.0f : 0; v = v > 0.8f ? 0 : v / 0.615f; if (v > 1) v = 1; }
            else if (how == GLOW) { const float from = which == HD_SIGNS ? 160 : 50; v = (least - from) / (255 - from); if (!c || v < 0) v = 0; }
            else if (how == LIGHT) v = most / 255.0f;
            else v = part_in(c, ink, paper);
            if (how == ROUND && hypotf(x + 0.5f - (sign[n].x ? 568.17f - 376 : 192.17f), y + 0.5f - 184.17f) < 141.5f) v = 0;
            if (how == ROUND && x < 8 && y < 45) v = 0;    /* the disc */
            if (how == PANEL) { float r = hypotf(x + 0.5f - 27.12f, y + 0.5f - 28.64f); if (r > 24.5f && r < 28.5f) v = 1; }
            had[y * w + x] = v;
        }
        if (how == ROUND) soften(had, w, h, 1.1f);
        if (how == LIGHT) soften(had, w, h, 0.7f);
        ok = larger(had, w, h, times, part);
        for (i = 0; ok && i < W * H; i++) { float v = 0.5f + (part[i] - half) * times * (small ? 0.6f : 1); part[i] = v < 0 ? 0 : v > 1 ? 1 : v; }
        if (ok && (which == HD_SELECT || which == HD_ORDER || which == HD_WIN || which == HD_SIGNS) && how != ROUND) ok = own_words(n, times, had, part);
        if (ok && how == BUTTON) ok = button_word(n, times, had, part);
        if (ok && which == HD_SELECT && how == ROUND) ok = around_the_ring(n, times, had, part);
        if (ok && (how == GLOW || how == EDGE || how == BUTTON)) ok = away(part, W, H, second, how == GLOW ? (glow + 1) * times : 3 * times);
    }
    for (y = 0; ok && y < H; y++) for (x = 0; x < W; x++) {
        PAINT p = { 0, 0, 0, 0, times };
        float v = part[y * W + x], X = sign[n].x + (x + 0.5f) / times, Y = sign[n].y + (y + 0.5f) / times;
        if (how == BOX && which == HD_WIN && X > 163.5f) {      /* the three discs after the name */
            put(&p, -1, paper);
            put(&p, disc(X, Y, 177.25f, 149.07f, 4.97f), ink); put(&p, disc(X, Y, 171.1f, 160.07f, 4.97f), ink); put(&p, disc(X, Y, 184, 160.07f, 4.97f), ink);
        } else if (how == BOX) { if (from[y / times * wide + x / times]) put(&p, -1, paper), put(&p, (0.5f - v) / times, ink); }
        else if (how == EDGE || (how == BUTTON && (Y > 599 || !shape))) { put(&p, second[y * W + x] / times - edge, paper); put(&p, (0.5f - v) / times, ink); }
        else if (how == SEEN) {
            float b = 0.5f - lines(X, Y) * times;
            v *= 0.615f; if (b > v) v = b > 1 ? 1 : b;
            p.a = v;
        } else if (how == GLOW) {
            float d = second[y * W + x] / times, f = d - (int)d;
            unsigned a = sign[n].ink[d >= glow - 1 ? glow - 1 : (int)d], b = sign[n].ink[d >= glow - 1 ? glow - 1 : (int)d + 1], c = 0xFF;
            for (i = 16; i >= 0; i -= 8) c = c << 8 | (unsigned)((a >> i & 255) * (1 - f) + (b >> i & 255) * f + 0.5f);
            put(&p, d - glow - (which == HD_SIGNS ? 0.2f : 0), c); put(&p, (0.5f - v) / times, WHITE);
        } else if (how == DISC) {
            float d = sign[n].x ? disc(X, Y, 355, 841.05f, 175.9f) : disc(X, Y, -4.06f, 841.05f, 175.8f);
            put(&p, -1, paper);
            put(&p, d > -4 ? d : (0.5f - v) / times, ink);
        } else if (how == PANEL) {
            float d = disc(X, Y, sign[n].x + 27.12f, sign[n].y + 28.64f, 27.2f);
            float x = X - sign[n].x - 45, y = Y - sign[n].y - 11.9f, k = (x * 14.4f - y * 11.4f) / (14.4f * 14.4f + 11.4f * 11.4f);
            k = k < 0 ? 0 : k > 1 ? 1 : k;
            put(&p, hypotf(x - k * 14.4f, y + k * 11.4f) - 0.55f, BLACK);      /* the line from the disc to the one over the name */
            put(&p, d, BLACK);
            if (d < -1.5f) { if (!on) put(&p, (v - 0.5f) / times, WHITE); } else if (d > 2.3f) put(&p, (0.5f - v) / times, ink);
        } else if (how == BUTTON) pad(sign[n].x / 152, X, Y, &p);
        else {
            drawn(which, X, Y, &p);
            put(&p, (0.5f - v) / times, ink);
        }
        if (on) on[y * W + x] = p;
        to[y * WIDE * times + x] = last = dot_of(&p, last);
    }
    if (ok && on && (ok = over_signs(n, times, on))) for (last = 0, y = 0; y < H; y++) for (x = 0; x < W; x++) to[y * WIDE * times + x] = last = dot_of(&on[y * W + x], last);      /* the letter, in the place of the shape */
    free(on);
    if (ok && how == BUTTON && shape && signs_made & XBOX) {
        PAINT *on = malloc(W * H * sizeof *on);
        for (i = 0; on && i < W * H; i++) {             /* the word under it, and then the button */
            PAINT p = { 0, 0, 0, 0, times };
            if (sign[n].y + (i / W + 0.5f) / times > 599) put(&p, second[i] / times - edge, paper), put(&p, (0.5f - part[i]) / times, ink);
            on[i] = p;
        }
        if ((ok = on && over_signs(n, times, on))) for (last = 0, y = 0; y < H; y++) for (x = 0; x < W; x++) to[y * WIDE * times + x] = last = dot_of(&on[y * W + x], last);
        free(on);
    }
    free(had); free(part); free(second);
    return ok;
}

/* the letters of the phrases, one in each cell: 24 x 24, 42 in a row, in the PS2 version; 12 x 24, 85 in a row, in the arcade's. All of the piece */
static int phrases(int n, int times)
{
    int W = sign[n].w * times, H = sign[n].h * times, wide = sign[n].sheet == HD_NARROW ? 12 : 24, row = 1020 / wide, i, j, k, x, y, ok;
    unsigned *to = new_dots + place[n].y * times * (WIDE * times) + place[n].x * times, last = 0;
    float *turn = calloc((W + 2) * H, sizeof *turn), *part = malloc(W * H * sizeof *part), *far = malloc(W * H * sizeof *far);

    if ((ok = turn && part && far)) {
        for (i = 0; i < (wide == 12 ? 98 : (int)(sizeof phrase / sizeof *phrase)); i++) {
            const char *s = phrase[i];
            char *end, how;
            PT first = { 0, 0 }, now = { 0, 0 }, p[2];
            for (; s; s = end) {
                while (*s == ' ') s++;
                how = *s;
                if (how == 'M' || !how) edge(turn, W, H, now, first, times, times);
                if (!how) break;
                for (end = (char *)s + 1, j = 0; j < (how == 'Q' ? 2 : 1); j++) p[j].x = i % row * wide + strtol(end, &end, 10) / 100.0f, p[j].y = i / row * 24 + strtol(end, &end, 10) / 100.0f;
                if (how == 'M') first = p[0];
                else if (how == 'L') edge(turn, W, H, now, p[0], times, times);
                else {
                    PT from = now, on = now;
                    for (k = 1; k <= 8; k++, from = on) {
                        float t = k / 8.0f, u = 1 - t;
                        on.x = u * u * now.x + 2 * u * t * p[0].x + t * t * p[1].x; on.y = u * u * now.y + 2 * u * t * p[0].y + t * t * p[1].y;
                        edge(turn, W, H, from, on, times, times);
                    }
                    p[0] = p[1];
                }
                now = p[0];
            }
        }
        filled(turn, W, H, part);
        ok = away(part, W, H, far, 3 * times);
    }
    for (y = 0; ok && y < H; y++) for (x = 0; x < W; x++) {
        PAINT p = { 0, 0, 0, 0, times };
        if (x < 12 * times && y < 24 * times) put(&p, -1, BLACK);      /* the first is a black box */
        put(&p, far[y * W + x] / times - 1.15f, sign[n].ink[1]);
        put(&p, (0.5f - part[y * W + x]) / times, sign[n].ink[0]);
        to[y * WIDE * times + x] = last = dot_of(&p, last);
    }
    free(turn); free(part); free(far);
    return ok;
}

/* the rankings' letters, by their outlines, in the place of what was made of the game's dots: one by one, and only where the game has that one */
static int thin_letters(int n, int times)
{
    int w = sign[n].w, h = sign[n].h, pass, i, j, k, m, x, y, ok = 1;
    unsigned *to = new_dots + place[n].y * times * (WIDE * times) + place[n].x * times;
    char *same = calloc(sizeof thin / sizeof *thin, 17);

    for (pass = 0; same && ok && pass < 2; pass++) for (i = 0; ok && i < (int)(sizeof thin / sizeof *thin); i++) {        /* first away with what was there: beside a letter there may be another */
        float base = thin[i].base - sign[n].y, high = thin[i].high;
        if (thin[i].sheet != sign[n].sheet || base < high - 1 || base > h) continue;
        for (k = 0; ok && thin[i].text[k]; k++) {
            const char *o = thin_letter[(unsigned char)thin[i].text[k]];
            float left = thin[i].at[2 * k] / 50.0f - sign[n].x, wide = thin[i].at[2 * k + 1] / 50.0f, wrong = 0, much = 0;
            int x0 = (int)floorf(left - 1.3f), x1 = (int)ceilf(left + wide + 1.3f), y0 = (int)floorf(base - high - 1.4f), y1 = (int)ceilf(base + (thin[i].text[k] == 'Q' ? 2 : 1.1f)), W;
            if (left < -1 || left >= w) continue;
            x0 = x0 < 0 ? 0 : x0; y0 = y0 < 0 ? 0 : y0; x1 = x1 > w ? w : x1; y1 = y1 > h ? h : y1; W = (x1 - x0) * times;
            {
                PAGE g = { calloc((W + 2) * (y1 - y0) * times, sizeof(float)), 0, W, (y1 - y0) * times, times, 0 };
                float *part = malloc(W * g.H * sizeof *part), at[5] = { base - y0, base - high - y0, base - high - y0, base - high - y0, base - y0 - high / THIN_CAP * ANTON_DESC };
                SPOT a = { left - x0, wide / strtol(o, 0, 10), 0, at, 0, 0, 0, 0, THIN_CAP, 0 };

                if ((ok = g.turn && part)) letter_of(&g, o, &a), filled(g.turn, W, g.H, part);
                if (ok && !pass) {
                    for (y = y0; y < y1; y++) for (x = x0; x < x1; x++) {
                        unsigned c = sheet[sign[n].sheet].dots[(sign[n].y + y) * sheet[sign[n].sheet].w + sign[n].x + x];
                        float v = 0, had = c >> 24 ? 1 - (c >> 8 & 255) / 255.0f : 0;
                        for (j = 0; j < times; j++) for (m = 0; m < times; m++) v += part[((y - y0) * times + j) * W + (x - x0) * times + m];
                        v = fabsf(v / (times * times) - had);
                        much += had; if (v > 0.3f && x > left - 0.5f && x < left + wide - 0.5f) wrong += v;
                    }
#ifdef HD_TEST
                    printf("%s%c %.0f%%\n", wrong > much * 0.4f ? "*** " : "", thin[i].text[k], 100 * wrong / much);
#endif
                    if ((same[i * 17 + k] = wrong <= much * 0.4f)) for (y = y0 * times; y < y1 * times; y++) memset(to + y * WIDE * times + x0 * times, 0, W * sizeof *to);
                } else if (ok && same[i * 17 + k]) for (y = 0; y < g.H; y++) for (x = 0; x < W; x++) {
                    unsigned *d = &to[(y + y0 * times) * WIDE * times + x0 * times + x], in = (unsigned)(part[y * W + x] * 255 + 0.5f);
                    if (in > *d >> 24) *d = in << 24;
                }
                free(g.turn); free(part);
            }
        }
    }
    ok = ok && same;
    free(same);
    return ok;
}

/* by their outlines, or, what we have not, larger from the game's own dots */
static int either(int n, int times)
{
    int which = sign[n].sheet, k, some = BEHIND_GO(n);
    for (k = 0; k < SETS && !some; k++) some = in_piece(k, n);
    if (some && which != HD_LETTERS && (k = vectors(n, times))) return k > 0;
    if (!(sign[n].how == LIGHT ? inked(n, times) : make(n, times) && (which != HD_LETTERS || edge_around(n, times)))) return 0;
    return !some || vectors(n, times) >= 0;
}

#define DRAWN (which == HD_NAMES || which == HD_WHEEL || (which >= HD_LISTS && which <= HD_FACES))
/* ---- kept in a file, for the next times: in runs, that of flat colours take little ----
 * LOOKS: one more each time that what is drawn here, or in the headers with its letters, changes. If not, what is seen is what was kept */
#define LOOKS 8
typedef struct { char what[4]; int looks, release[4], w, h, n; } KEPT;      /* n: how many numbers of 16 bits come after */
static const KEPT kept_as = { "KHD", LOOKS, { RELEASE_NUMBERS } };

static void kept_name(char *name, size_t room, int which, int times)
{
    unsigned long long sum = 14695981039346656037ull;
    int i, n = sheet[which].w * sheet[which].h, more = has_signs(which) ? signs_made & says(which) : which == HD_CARD ? card_made : which == HD_TITLES ? titles_made : 0;

    for (i = 0; i < n; i++) sum = (sum ^ sheet[which].dots[i]) * 1099511628211ull;
    sum = (sum ^ more) * 1099511628211ull;
    snprintf(name, room, "data/hd/sheet-%02d-x%d-%08x.bin", which, times, (unsigned)(sum >> 32 ^ sum));
}

static unsigned *kept_read(const char *name, int w, int h)
{
    FILE *f = fopen(name, "rb");
    KEPT k;
    unsigned short *in = 0;
    unsigned *to = 0;
    int i = 0, at = 0, all = w * h, n;

    if (!f) return 0;
    if (fread(&k, sizeof k, 1, f) == 1 && !memcmp(&k, &kept_as, offsetof(KEPT, w)) && k.w == w && k.h == h && k.n > 0 && k.n <= 3 * all && (in = malloc(k.n * 2)) && (int)fread(in, 2, k.n, f) == k.n && (to = malloc(all * 4))) {
        while (i < k.n && at < all) {
            n = in[i] & 0x7FFF;
            if (!n || n > all - at || i + (in[i] >> 15 ? 3 : 1 + 2 * n) > k.n) break;
            if (in[i] >> 15) { unsigned c; memcpy(&c, in + i + 1, 4); i += 3; while (n--) to[at++] = c; }
            else memcpy(to + at, in + i + 1, n * 4), at += n, i += 1 + 2 * n;
        }
        if (at != all || i != k.n) free(to), to = 0;    /* it is broken: made again */
    }
    free(in); fclose(f);
    return to;
}

static void kept_write(const char *name, const unsigned *from, int w, int h)
{
    int all = w * h, at = 0, n, i = 0, ok;
    unsigned short *out = malloc(all * 6);
    char part[80];
    KEPT k = kept_as;
    FILE *f;

    if (!out) return;
    while (at < all) {
        for (n = 1; at + n < all && n < 0x7FFF && from[at + n] == from[at]; n++) {}
        if (n > 1) { out[i] = 0x8000 | n; memcpy(out + i + 1, from + at, 4); i += 3; at += n; continue; }
        while (at + n < all && n < 0x7FFF && (at + n + 1 == all || from[at + n] != from[at + n + 1])) n++;
        out[i] = n; memcpy(out + i + 1, from + at, n * 4); i += 1 + 2 * n; at += n;
    }
    k.w = w; k.h = h; k.n = i;
    snprintf(part, sizeof part, "%s.%p", name, (void *)out);        /* whole or not at all, as those of portraits.c */
    mkdir("data", 0755); mkdir("data/hd", 0755);
    if ((f = fopen(part, "wb"))) {
        ok = fwrite(&k, sizeof k, 1, f) == 1 && (int)fwrite(out, 2, i, f) == i;
        ok = !fclose(f) && ok;
        if (ok) remove(name);           /* Windows does not put one in the place of another */
        if (!ok || rename(part, name)) remove(part);
    }
    free(out);
}

static void *work(void *p)
{
    char name[64];
    int times = (int)(long)p, which = working - 1, i, ok;

    signs_made = signs_are;
    new_h = arrange(which);
    kept_name(name, sizeof name, which, times);
    if ((new_dots = kept_read(name, WIDE * times, new_h * times))) { __atomic_store_n(&done, times, __ATOMIC_RELEASE); return 0; }
    new_dots = calloc(WIDE * times * new_h * times, sizeof *new_dots);
    ok = new_dots != 0;
    for (i = 0; ok && i < SIGNS; i++) if (sign[i].sheet == which && sign[i].y + sign[i].h <= sheet[which].h) ok = which == HD_EDIT ? edit_frame(i, times) : sign[i].how >= SQUARE ? layers(i, times) : which == HD_CARD || which == HD_DONE ? card_piece(i, times) : which == HD_TITLES ? title_piece(i, times) : which == HD_PHRASES || which == HD_NARROW ? phrases(i, times) : sign[i].how == LOCAL ? local(i, times) : sign[i].how == LIGHT ? either(i, times) : sign[i].how ? (sign[i].how != ROUND || (which == HD_SELECT && sign[i].h == 376) ? inked : geometry)(i, times) : DRAWN ? geometry(i, times) : which == HD_RING ? outlines(i, times) : either(i, times);
    for (i = 0; ok && i < SIGNS; i++) if ((which == HD_RANK || which == HD_RANKS || which == HD_RESULTS) && sign[i].sheet == which && sign[i].how == SOFT) ok = thin_letters(i, times);
    for (i = 0; ok && i < SIGNS; i++) if (which == HD_SIGNS && sign[i].x == 440 && !sign[i].y) {      /* the 5 of the time goes a little into the 4's place: it would be seen at its side */
        int y, x = (place[i].x + 5 * 24) * times - 1;
        for (y = place[i].y * times; y < (place[i].y + sign[i].h) * times; y++) new_dots[y * WIDE * times + x] &= 0xFFFFFF;
    }
    if (!ok) { free(new_dots); new_dots = 0; }
    else kept_write(name, new_dots, WIDE * times, new_h * times);
    __atomic_store_n(&done, times, __ATOMIC_RELEASE);
    return 0;
}

int hd_busy(void) { return working != 0; }
int hd_kept(int which) { return sheet[which].dots != 0; }
unsigned hd_game(int which, int x, int y) { return sheet[which].dots && x < sheet[which].w && y < sheet[which].h ? sheet[which].dots[y * sheet[which].w + x] : 0; }

void hd_keep(int which, int w, int h, unsigned (*dot)(int x, int y))
{
    int x, y;
    unsigned *to;

    if (sheet[which].dots) {                            /* HOW TO PLAY is another in each language */
        unsigned long long sum = 1;
        if (which != HD_HOW || working == which + 1) return;
        for (y = 200; y < h; y += 5) for (x = 0; x < w; x += 7) sum = (sum ^ dot(x, y)) * 1099511628211ull;
        if (sum == sheet[which].sum) return;
        free(sheet[which].dots); sheet[which].dots = 0; sheet[which].wanted = 0;
        free(hd[which].dots); hd[which].dots = 0; hd[which].times = 0;
    }
    if (!(to = malloc(w * h * sizeof *to))) return;
    if (which == HD_HOW) for (sheet[which].sum = 1, y = 200; y < h; y += 5) for (x = 0; x < w; x += 7) sheet[which].sum = (sheet[which].sum ^ dot(x, y)) * 1099511628211ull;
    for (y = 0; y < h; y++) for (x = 0; x < w; x++) to[y * w + x] = dot(x, y);
    if (which == HD_TIME || which == HD_CLOCK || which == HD_HAND) for (x = 0; x < w * h; x++) {       /* they come as they are, or as how much there is already */
        unsigned much = (to[x] >> 24) * (to[x] >> 8 & 255) / 255;
        to[x] = much ? 0xFF000000 | much * 0x10101u : 0;
    }
    if (which == HD_LETTERS) {                  /* it is filled with a drawing of 8 x 8 dots where there is nothing: away with it */
        unsigned fill[8][8];
        int k, same;
        for (y = 0; y < 8; y++) memcpy(fill[y], to + (64 + y) * w + 248, sizeof fill[y]);
        for (y = 0; y + 8 <= h; y += 8) for (x = 0; x + 8 <= w; x += 8) {
            for (same = 1, k = 0; same && k < 8; k++) same = !memcmp(fill[k], to + (y + k) * w + x, sizeof fill[k]);
            for (k = 0; same && k < 8; k++) memset(to + (y + k) * w + x, 0, sizeof fill[k]);
        }
    }
    sheet[which].dots = to; sheet[which].w = w; sheet[which].h = h;
    if (which < HD_PORTRAIT) sheet[which].ahead = ++kept_n;        /* of the others there is nothing to make here */
}

static void want(int which, int times)
{
    pthread_t t;
    pthread_attr_t how;

    if (times < 2 || !sheet[which].dots || working || sheet[which].wanted == times) return;
    sheet[which].wanted = times;
    working = which + 1;
    card_made = card_is; titles_made = titles_are;
    pthread_attr_init(&how);
    pthread_attr_setdetachstate(&how, PTHREAD_CREATE_DETACHED);
    pthread_attr_setstacksize(&how, 262144);
    if (pthread_create(&t, &how, work, (void *)(long)times)) working = 0;
    pthread_attr_destroy(&how);
}

static void make_room(void)
{
    for (;;) {
        int i, old = -1;
        unsigned all = 0;
        for (i = 0; i < HD_SHEETS; i++) if (hd[i].dots) {
            all += hd[i].w * hd[i].times * hd[i].h * hd[i].times;
            if (asked - sheet[i].used > 4000 && (old < 0 || asked - sheet[i].used > asked - sheet[old].used)) old = i;
        }
        if (all <= ROOM || old < 0) return;
        free(hd[old].dots); hd[old].dots = 0; hd[old].times = 0; sheet[old].wanted = 0;
    }
}

void hd_early(int which, int w, int h, int times)
{
    if (!sheet[which].dots && (sheet[which].dots = calloc(w * h, 4))) sheet[which].w = w, sheet[which].h = h;
    hd_ready(which, times);
}

void hd_card(int which, int spanish)
{
    which += spanish ? 40 : 0;
    if (which == card_is) return;
    card_is = which;
    sheet[HD_CARD].wanted = 0; hd[HD_CARD].times = 0;       /* made again, when it is asked for */
}

void hd_titles(int spanish)
{
    if (spanish == titles_are) return;
    titles_are = spanish;
    sheet[HD_TITLES].wanted = 0; hd[HD_TITLES].times = 0;
}

void hd_buttons(int crossed, int xbox)
{
    int i, is = (crossed ? CROSSED : 0) | (xbox ? XBOX : 0), other = is ^ signs_are;
    if (!other) return;
    signs_are = is;
    for (i = 0; i < HD_SHEETS; i++) if (has_signs(i) && other & says(i)) sheet[i].wanted = 0, hd[i].times = 0;
}

int hd_ready(int which, int times)
{
    int n = working ? __atomic_load_n(&done, __ATOMIC_ACQUIRE) : 0;

    if (times > MOST) times = MOST;
    if (which == HD_HOW && times > 2) times = 2;        /* it is as large as four of the others */
    if (sheet[which].dots) sheet[which].used = ++asked;
    if (n) {
        HD *h = &hd[working - 1];
        working = done = 0;
        if (new_dots && ((h == &hd[HD_CARD] && card_made != card_is) || (h == &hd[HD_TITLES] && titles_made != titles_are) || (has_signs(h - hd) && (signs_made ^ signs_are) & says(h - hd)))) free(new_dots), new_dots = 0;        /* it is another by now */
        if (new_dots) {
            free(h->dots);
            h->dots = new_dots; h->w = WIDE; h->h = new_h; h->times = n; h->made++;
            new_dots = 0;
            make_room();
        }
    }
    if (hd[which].times != times) want(which, times);
    return hd[which].dots && hd[which].times == times;
}

unsigned hd_last(int which) { return hd[which].dots && sheet[which].used && asked - sheet[which].used < 4000 ? sheet[which].used : 0; }

void hd_ahead(int times)
{
    int i, n = -1;

    for (i = 0; i < HD_SHEETS; i++) if (sheet[i].ahead && (n < 0 || sheet[i].ahead > sheet[n].ahead)) n = i;     /* the last one first */
    if (n >= 0 && hd_ready(n, times)) sheet[n].ahead = 0;
}

int hd_place(int which, float x0, float y0, float x1, float y1, float *dx, float *dy)
{
    static short of[HD_PORTRAIT + 1], list[SIGNS];         /* the signs of each sheet, in their order: it is asked for every triangle */
    int i, k;

    if (which >= HD_PORTRAIT) { *dx = *dy = 0; return 1; }
    if (!of[HD_PORTRAIT]) for (k = i = 0; k < HD_PORTRAIT; of[++k] = i) {
        int j;
        for (j = 0; j < SIGNS; j++) if (sign[j].sheet == k) list[i++] = j;
    }
    for (k = of[which]; k < of[which + 1]; k++)
        if (i = list[k], x0 > sign[i].x - 0.6f && y0 > sign[i].y - 0.6f && x1 < sign[i].x + sign[i].w + 0.6f && y1 < sign[i].y + sign[i].h + 0.6f
            && sign[i].y + sign[i].h <= sheet[which].h) {
            *dx = place[i].x - sign[i].x; *dy = place[i].y - sign[i].y;
            return 1;
        }
    return 0;
}

/* by its size, and by the colours in the middle of its circles or by where its letters are and are not */
int hd_large(int w, int h, unsigned (*dot)(int x, int y))
{
    static const struct { short sheet, w, h; } size[] = { { HD_SELECT, 1024, 1024 }, { HD_ORDER, 1024, 1024 }, { HD_HOW, 1024, 1024 }, { HD_WIN, 1024, 512 }, { HD_TIME, 128, 128 }, { HD_CLOCK, 128, 128 }, { HD_HAND, 128, 128 }, { HD_OVER, 128, 128 },
        { HD_CONTINUE, 512, 512 }, { HD_SERVICE, 512, 512 }, { HD_RANK, 512, 512 }, { HD_COMES, 512, 512 }, { HD_NEXT, 512, 512 }, { HD_NEXT, 512, 256 }, { HD_MASK, 64, 64 }, { HD_ROUND + 0, 64, 64 }, { HD_ROUND + 1, 64, 64 }, { HD_ROUND + 2, 64, 64 }, { HD_ROUND + 3, 64, 64 }, { HD_ROUND + 4, 64, 64 }, { HD_ROUND + 5, 64, 64 }, { HD_NARROW, 1024, 1024 }, { HD_PHRASES, 1024, 1024 }, { HD_RANKS, 256, 256 } };
#define PADDING 0x8B9C9C
    static const struct { short sheet, x, y; unsigned is; } at[] = {
        { HD_SELECT, 192, 184, 0x000020 }, { HD_SELECT, 568, 184, 0x000020 }, { HD_SELECT, 192, 50, 0x00FFDE }, { HD_SELECT, 568, 318, 0x00FFDE },
        { HD_ORDER, 224, 432, 0xFF4A6A }, { HD_ORDER, 376, 432, 0x4A73FF }, { HD_ORDER, 528, 432, 0x00FFAC }, { HD_ORDER, 680, 432, 0xFF9C20 }, { HD_ORDER, 97, 97, 0xEEEEE6 },
        { HD_WIN, 48, 80, WHITE }, { HD_WIN, 177, 149, 0x10FF00 }, { HD_WIN, 171, 160, 0x10FF00 }, { HD_WIN, 24, 150, 0x292929 }, { HD_WIN, 190, 146, 0x292929 },
        { HD_TIME, 24, 66, WHITE }, { HD_TIME, 64, 103, WHITE }, { HD_TIME, 64, 60, 0 }, { HD_TIME, 100, 70, WHITE }, { HD_TIME, 10, 66, 0 },
        { HD_CLOCK, 63, 32, WHITE }, { HD_CLOCK, 63, 96, WHITE }, { HD_CLOCK, 31, 64, WHITE }, { HD_CLOCK, 95, 64, WHITE }, { HD_CLOCK, 63, 64, 0 }, { HD_CLOCK, 10, 10, 0 },
        { HD_HAND, 25, 64, WHITE }, { HD_HAND, 100, 64, WHITE }, { HD_HAND, 63, 100, 0xFFFFFFF0 }, { HD_HAND, 63, 64, 0 }, { HD_HAND, 40, 64, 0 }, { HD_HAND, 25, 66, 0 }, { HD_HAND, 63, 80, 0 }, { HD_HAND, 61, 100, 0 }, { HD_HAND, 63, 112, 0 },
        { HD_CONTINUE, 347, 139, 0x313131 }, { HD_CONTINUE, 460, 300, 0x8B9C9C }, { HD_CONTINUE, 300, 240, 0x8B9C9C }, { HD_CONTINUE, 400, 140, 0x8B9C9C }, { HD_CONTINUE, 332, 180, 0xFF000000 },
        { HD_ROUND + 0, 32, 32, 0xFF000000 }, { HD_ROUND + 0, 1, 32, 0xFF77AA }, { HD_ROUND + 0, 0, 0, 0 }, { HD_ROUND + 0, 63, 63, 0 }, { HD_ROUND + 0, 60, 32, 0 },
        { HD_ROUND + 1, 32, 32, 0xFF000000 }, { HD_ROUND + 1, 1, 32, 0x77AAFF }, { HD_ROUND + 1, 0, 0, 0 }, { HD_ROUND + 1, 63, 63, 0 }, { HD_ROUND + 1, 60, 32, 0 },
        { HD_ROUND + 2, 32, 32, 0xFF000000 }, { HD_ROUND + 2, 1, 32, 0xFF0066 }, { HD_ROUND + 2, 0, 0, 0 }, { HD_ROUND + 2, 63, 63, 0 }, { HD_ROUND + 2, 60, 32, 0xFF0066 },
        { HD_ROUND + 3, 32, 32, 0xFF000000 }, { HD_ROUND + 3, 1, 32, 0xFF88BB }, { HD_ROUND + 3, 0, 0, 0 }, { HD_ROUND + 3, 63, 63, 0 }, { HD_ROUND + 3, 60, 32, 0xFF88BB },
        { HD_ROUND + 4, 32, 32, 0xFF000000 }, { HD_ROUND + 4, 1, 32, 0x3300FF }, { HD_ROUND + 4, 0, 0, 0 }, { HD_ROUND + 4, 63, 63, 0 }, { HD_ROUND + 4, 60, 32, 0x3300FF },
        { HD_ROUND + 5, 32, 32, 0xFF000000 }, { HD_ROUND + 5, 1, 32, 0x7799FF }, { HD_ROUND + 5, 0, 0, 0 }, { HD_ROUND + 5, 63, 63, 0 }, { HD_ROUND + 5, 60, 32, 0x7799FF },
        { HD_MASK, 27, 27, 0x333333 }, { HD_MASK, 10, 27, 0x333333 }, { HD_MASK, 27, 44, 0x333333 }, { HD_MASK, 60, 60, 0x000000 }, { HD_MASK, 2, 2, 0x000000 },
        { HD_SERVICE, 5, 76, 0xFF000000 }, { HD_SERVICE, 261, 76, 0xFF000000 }, { HD_SERVICE, 5, 364, 0xFF000000 }, { HD_SERVICE, 250, 60, 0x8B9C9C }, { HD_SERVICE, 400, 470, 0x8B9C9C }, { HD_SERVICE, 240, 200, 0x000000 },
        { HD_OVER, 4, 4, 0xFFFFFF }, { HD_OVER, 60, 42, 0xFFFFFF }, { HD_OVER, 124, 50, 0xFF000000 }, { HD_OVER, 100, 120, 0x8B9C9C }, { HD_OVER, 124, 70, 0x18CD00 },
        { HD_RANK, 20, 180, 0xFF000000 }, { HD_RANK, 400, 300, 0x8B9C9C }, { HD_RANK, 48, 170, 0x8B9C9C }, { HD_RANK, 60, 165, 0x18CD00 },
        { HD_COMES, 100, 284, 0x00FF88 }, { HD_COMES, 20, 284, 0x00FF88 }, { HD_COMES, 180, 284, 0x00FF88 }, { HD_COMES, 380, 8, 0xFF000000 }, { HD_COMES, 4, 190, 0x000000 },
        { HD_RANKS, 24, 104, 0xFF000000 }, { HD_RANKS, 40, 104, 0xFF000000 }, { HD_RANKS, 56, 104, 0xFF000000 }, { HD_RANKS, 10, 10, 0 }, { HD_RANKS, 200, 200, 0 },
        { HD_HOW, 300, 40, 0xEEEEEE }, { HD_HOW, 675, 45, 0xFF7788 }, { HD_HOW, 930, 55, 0xFF7788 }, { HD_HOW, 700, 220, 0xFFEE99 }, { HD_HOW, 385, 325, 0xFFCC44 }, { HD_HOW, 38, 325, 0x00AAAA },
        { HD_PHRASES, 510, 4, 0xFFFFFF }, { HD_PHRASES, 581, 5, 0xFFFFFF }, { HD_PHRASES, 388, 4, 0xFFFFFF }, { HD_PHRASES, 223, 11, 0xFFFFFF }, { HD_PHRASES, 774, 12, 0xFFFFFF }, { HD_PHRASES, 498, 6, 0 }, { HD_PHRASES, 833, 4, 0 }, { HD_PHRASES, 234, 4, 0 }, { HD_PHRASES, 691, 3, 0 },
        { HD_NARROW, 402, 7, 0xFFFFFF }, { HD_NARROW, 726, 9, 0xFFFFFF }, { HD_NARROW, 66, 4, 0xFFFFFF }, { HD_NARROW, 103, 12, 0xFFFFFF }, { HD_NARROW, 32, 15, 0xFFFFFF }, { HD_NARROW, 435, 5, 0 }, { HD_NARROW, 510, 4, 0 }, { HD_NARROW, 441, 4, 0 }, { HD_NARROW, 895, 3, 0 },
        { HD_NEXT, 4, 4, 0xFFFFFF }, { HD_NEXT, 300, 60, 0xFFFFFF }, { HD_NEXT, 204, 93, 0x0054A6 }, { HD_NEXT, 400, 42, 0x000000 },
    };
    int i, k, n;

    for (n = 0; n < (int)(sizeof size / sizeof *size); n++) {
        if (size[n].w != w || size[n].h != h) continue;
        for (i = 0; i < (int)(sizeof at / sizeof *at); i++) {
            unsigned c;
            int no = 0;
            if (at[i].sheet != size[n].sheet) continue;
            c = dot(at[i].x, at[i].y);
            if (!(c >> 24)) c = 0;
            if ((c != 0) != (at[i].is != 0)) break;
            for (k = 0; k < 24; k += 8) no |= abs((int)(c >> k & 255) - (int)(at[i].is >> k & 255)) > 18;
            if (no) break;
        }
        if (i == (int)(sizeof at / sizeof *at)) return 1 + size[n].sheet;
    }
    return 0;
}

/* which are white of the first 64 lines, 256 dots wide: the letters one by one are the same in both versions */
int hd_letters(int (*is_white)(int x, int y))
{
    unsigned long long sum = 14695981039346656037ull;
    int x, y;

    for (y = 0; y < 64; y++) for (x = 0; x < 256; x++) sum = (sum ^ (is_white(x, y) ? 1 : 2)) * 1099511628211ull;
    return sum == LETTERS_SUM;
}
