/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* over.h - what the port draws around the game and over it: the sides of a wide window, with their art and
 * the information, the frames per second, the menu. The game's own picture never has any of it. */
#ifndef PORT_OVER_H
#define PORT_OVER_H

enum { ART_BUILT_IN, ART_PNG, ART_NONE };       /* options.art */

typedef struct {
    int w, h;
    unsigned long *dots;                /* ARGB; 0: there is none */
    int fresh;                          /* it has changed since who shows it took it */
    int x, y, times;                    /* its place in the window, and how many of the window's dots each one is */
} LAYER;
enum { OVER_ART, OVER_BOXES, OVER_METER, OVER_INFO, OVER_COMBO1, OVER_COMBO2, OVER_SCORE, OVER_EVENT, OVER_SAID1, OVER_SAID2, OVER_SAID3, OVER_WRITE, OVER_CHECK, OVER_CHECK_PANEL, OVER_REPLAY, OVER_LEAVE, OVER_MENU, OVER_CURTAIN, OVERS }; /* the first one goes behind the game */
extern LAYER over[OVERS];
extern int over_fps, over_ping;                    /* to be shown, or -1 */

void over_place(int sw, int sh, int *x, int *y, int *w, int *h);        /* where the game goes in the window: 4:3 */
void over_frame(int sw, int sh);        /* prepares them for a window of that size */
void bar_over(int gx, int gy, int gw, int gh);           /* bar.c: what a replay says */
void over_tick(void);                   /* a frame of the game: what each one has pressed */
void over_restart(void);
const char *over_name(int character);

/* to draw in one of them */
int over_size(LAYER *l, int w, int h);  /* empty, of that size; 0: there is no memory */
void over_none(LAYER *l);
void over_box(LAYER *l, int x, int y, int w, int h, unsigned long c);
void over_write(LAYER *l, int x, int y, int k, const char *s, unsigned long c);        /* 6 x 7 a letter, k times */

#define C_WHITE  0xFFF4F4F4UL
#define C_GREY   0xFF9CA2B0UL
#define C_DIM    0xFF666C7AUL
#define C_GOLD   0xFFFFC828UL
#define C_GREEN  0xFF50E070UL
#define C_ORANGE 0xFFF08018UL

#endif
