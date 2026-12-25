/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* mainmenu.c - what the port changes in the game's main menu: NETWORK MATCH is NETPLAY, and over it there is ATOMISWAVE, for the arcade version.
 * Neither does anything yet: they sound and stay. The two names are written with the letters of the game's own (its picture has no others):
 * a piece of the picture each, as D_003D18F0 has them, a name every 32 lines. */
#include "port.h"

typedef struct { u16 x, y, w, h; u8 z; char pad[3]; } PIECE;    /* the game's */

void func_00302E00(PIECE *r, s32 x, s32 y, s32 w, s32 h);       /* a piece at a place, with a size */
extern s32 main_menu_row, main_menu_column;

#define TOP 6                   /* the letters are 17 lines, from the sixth of the 32 */
#define TALL 17
#define END 223                 /* the names of the right side end here */
enum { ARCADE = 32, SINGLE = 96, TEAM = 160, NETWORK = 320, GALLERY = 352, OPTION = 384 };     /* where each name is in the picture */

static const struct { unsigned char gap; short x, y, w, h; }
    atomiswave[] = { { 0, 35, ARCADE + TOP, 17, TALL }, { 0, 36, TEAM + TOP, 15, TALL }, { 1, 133, OPTION + TOP, 16, TALL }, { 2, 83, TEAM + TOP, 18, TALL },
                     { 2, 52, SINGLE + TOP, 5, TALL }, { 2, 37, SINGLE + TOP, 13, TALL }, { 1, 61, NETWORK + TOP, 21, TALL },
                     { 0, 35, ARCADE + TOP, 17, TALL }, { 0, 34, 11, 16, 16 }, { 1, 117, ARCADE + TOP, 13, TALL } },
    netplay[] = { { 0, 14, NETWORK + TOP, 47, TALL }, { 1, 108, TEAM + TOP, 62, TALL } };

/* the picture of a name has the button's edge too: GALLERY's, all but its letters */
static const PIECE edge[] = { { 0, GALLERY, 112, 32, 1 }, { 112, GALLERY, 112, TOP, 1 }, { 112, GALLERY + TOP + TALL, 112, 32 - TOP - TALL, 1 }, { 224, GALLERY, 32, 32, 1 } };

int port_arcade_here;           /* the menu is at ATOMISWAVE: the game believes it is at the VS beside it */

void port_menu_name(int arcade, int x, int y)
{
    int n = arcade ? sizeof atomiswave / sizeof *atomiswave : sizeof netplay / sizeof *netplay, i, at = END;
    PIECE p;

    for (i = 0; i < 4; i++) p = edge[i], func_00302E00(&p, x + p.x, y + p.y - GALLERY, p.w, p.h);
#define EACH (arcade ? &atomiswave[i] : &netplay[i])
    for (i = 0; i < n; i++) at -= EACH->gap + EACH->w;
    for (i = 0; i < n; i++) {
        at += EACH->gap;
        p.x = EACH->x, p.y = EACH->y, p.w = EACH->w, p.h = EACH->h, p.z = 1;
        func_00302E00(&p, x + at, y + TOP, p.w, TALL);
        at += EACH->w;
    }
}

/* After the game has moved between the six rows (from `row`), and before it moves between the two sides: `sides` is its function for that.
 * ATOMISWAVE is over NETPLAY and to the right of SINGLE PLAY's VS. no_vs: only one plays, and VS cannot be chosen. */
void port_menu_move(int row, signed char (*sides)(signed char, signed char), int no_vs)
{
    int was = port_arcade_here ? 2 : main_menu_column, now;

    if (main_menu_row != 2) {
        port_arcade_here = 0;
        main_menu_column = sides(main_menu_column, 2);
        return;
    }
    if (row == 3 && main_menu_column == 1) was = 2;
    now = sides(was, 3);
    if (now == 1 && no_vs) now = was == 2 ? 0 : 2;
    port_arcade_here = now == 2;
    main_menu_column = now ? 1 : 0;
}
