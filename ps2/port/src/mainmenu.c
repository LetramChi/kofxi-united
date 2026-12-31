/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* mainmenu.c - what the port changes in the game's main menu: NETWORK MATCH is NETPLAY, and over it there is ATOMISWAVE, for the arcade version.
 * The two names are written with the letters of the game's own (its picture has no others): a piece of the picture each, as D_003D18F0 has them,
 * a name every 32 lines. Under PRACTICE there is REPLAYS, of the same letters, and under GAME OPTION, EXIT GAME, that asks first; its name goes in the picture, in the one button that had none. */
#include <string.h>
#include "port.h"
#include "netplay.h"
#include "menu.h"

typedef struct { u16 x, y, w, h; u8 z; char pad[3]; } PIECE;    /* the game's */

void menu_part_draw_stretched(PIECE *r, s32 x, s32 y, s32 w, s32 h);       /* a piece at a place, with a size */
void menu_part_draw(PIECE *r, s32 x, s32 y);
void menu_part_draw_alpha(PIECE *r, s32 x, s32 y, s32 alpha);
void menu_quad_add(s32 x, s32 y, s32 z, s32 w, s32 h, s32 u, s32 v, s32 uw, s32 vh, u8 alpha, s32 e, u8 picture);
s8 menu_cursor_left_right(s8 at, s8 n);
s32 menu_button_held(s32 buttons, s8 who);
void sound_play(s32 sound, s32 how);
extern s32 main_menu_row, main_menu_column;
extern PIECE D_003D19A4, D_003D19B0, D_003D19BC, D_003D19EC, D_003D19F8, D_003D1A04;       /* a button: its two ends and its middle; and one that is chosen */

#define TOP 6                   /* the letters are 17 lines, from the sixth of the 32 */
#define TALL 17
#define END 223                 /* the names of the right side end here */
enum { ARCADE = 32, SINGLE = 96, TEAM = 160, NETWORK = 320, GALLERY = 352, OPTION = 384, EXIT = 416, ENDLESS = 224 };     /* where each name is in the picture */

static const struct { unsigned char gap; short x, y, w, h; }
    atomiswave[] = { { 0, 35, ARCADE + TOP, 17, TALL }, { 0, 36, TEAM + TOP, 15, TALL }, { 1, 133, OPTION + TOP, 16, TALL }, { 2, 83, TEAM + TOP, 18, TALL },
                     { 2, 52, SINGLE + TOP, 5, TALL }, { 2, 37, SINGLE + TOP, 13, TALL }, { 1, 61, NETWORK + TOP, 21, TALL },
                     { 0, 35, ARCADE + TOP, 17, TALL }, { 0, 34, 11, 16, 16 }, { 1, 117, ARCADE + TOP, 13, TALL } },
    netplay[] = { { 0, 14, NETWORK + TOP, 47, TALL }, { 1, 108, TEAM + TOP, 62, TALL } },
    replays[] = { { 0, 53, ARCADE + TOP, 16, TALL }, { 1, 117, ARCADE + TOP, 13, TALL }, { 0, 108, TEAM + TOP, 62, TALL }, { 1, 115, ENDLESS + TOP, 13, TALL } },
    yes[] = { { 0, 183, ARCADE + TOP, 16, TALL }, { 1, 117, ARCADE + TOP, 13, TALL }, { 1, 115, ENDLESS + TOP, 13, TALL } },
    no[] = { { 0, 14, NETWORK + TOP, 16, TALL }, { 1, 83, NETWORK + TOP, 16, TALL } };

/* the picture of a name has the button's edge too: GALLERY's, all but its letters */
static const PIECE edge[] = { { 0, GALLERY, 112, 32, 1 }, { 112, GALLERY, 112, TOP, 1 }, { 112, GALLERY + TOP + TALL, 112, 32 - TOP - TALL, 1 }, { 224, GALLERY, 32, 32, 1 } };

void scene3d_moving_show(void);
void menu_curtain_task(void);
void port_practice_direct(void);
void *task_start(void (*)(void), s8 *, s32, s32, s32);
extern s8 D_00404648[];
extern u8 g_player_side;
extern s32 g_menu_fade;
extern s8 g_menu_step;

int port_arcade_here;           /* the menu is at ATOMISWAVE: the game believes it is at the VS beside it */

/* in the picture as it comes from the disc, 256 dots wide, EXIT GAME: the game's letters, and an X as they are, for there is none */
void port_menu_picture(u8 *dots)
{
    static const struct { short x, y, w, to; } from[] = { { 117, ARCADE + TOP, 13, 96 }, { 115, 288 + TOP, 5, 128 }, { 46, NETWORK + TOP, 15, 134 }, { 59, OPTION + TOP, 67, 156 } };
    u8 *button = dots + (EXIT + TOP) * 256, white = dots[(ARCADE + TOP) * 256 + 118];
    int i, y, at;

    if (white != dots[(NETWORK + TOP) * 256 + 50] || white == button[128]) return;         /* it is another picture, or it has it */
    for (y = 0; y < TALL; y++) {
        for (i = 0; i < 4; i++) memcpy(button + y * 256 + from[i].to, dots + (from[i].y + y) * 256 + from[i].x, from[i].w);
        at = (y < 8 ? y : 16 - y) * 5 / 8;
        memset(button + y * 256 + 110 + at, white, 6), memset(button + y * 256 + 110 + 17 - 6 - at, white, 6);
    }
}

#define COUNT(a) (int)(sizeof a / sizeof *a)
#define WRITE(a, X, Y, end) for (i = 0, at = (X) + (end); i < COUNT(a); i++) at -= a[i].gap + a[i].w; \
    for (i = 0; i < COUNT(a); i++) at += a[i].gap, p.x = a[i].x, p.y = a[i].y, p.w = a[i].w, p.h = a[i].h, p.z = 1, menu_part_draw_stretched(&p, at, (Y) + TOP, p.w, TALL), at += a[i].w

static void name_edge(int x, int y)
{
    PIECE p;
    int i;
    for (i = 0; i < 4; i++) p = edge[i], menu_part_draw_stretched(&p, x + p.x, y + p.y - GALLERY, p.w, p.h);
}

void port_menu_name(int which, int x, int y)                /* 6 NETPLAY, 9 ATOMISWAVE, 10 EXIT GAME, 11 REPLAYS */
{
    int i, at;
    PIECE p = { 0, EXIT, 256, 32, 1 };

    if (which == 10) { menu_part_draw(&p, x, y); return; }
    name_edge(x, y);
    if (which == 11) { WRITE(replays, x, y, 37 + 106); return; }       /* on the left the names begin at 37 */
    if (which == 9) { WRITE(atomiswave, x, y, END); } else { WRITE(netplay, x, y, END); }
}

/* ---- PC SETTING, in GAME OPTION where SAVE & LOAD was: the menu of F1 ---- of the letters of that list's picture, a name every 32 lines too */
void port_option_name(int x, int y)
{
    enum { KEY = 64, GRAPHIC = 128, RANKING = 192 };
    static const struct { short x, y, w, h, to, down; } from[] = { { 0, RANKING, 33, 32, 0, 0 }, { 33, RANKING, 107, 6, 33, 0 }, { 33, RANKING + 24, 107, 8, 33, 24 }, { 140, RANKING, 116, 32, 140, 0 },     /* the edge */
        { 82, GRAPHIC + 6, 13, 18, 33, 6 }, { 120, GRAPHIC + 6, 16, 18, 46, 6 }, { 86, KEY + 6, 98, 18, 69, 6 } };
    PIECE p = { 0, 0, 0, 0, 1 };
    int i;
    for (i = 0; i < 7; i++) p.x = from[i].x, p.y = from[i].y, p.w = from[i].w, p.h = from[i].h, menu_part_draw_stretched(&p, x + from[i].to, y + from[i].down, p.w, p.h);
}
void port_menu_opens(void) { sound_play(0x126, 0), menu_open(); }

/* ---- REPLAYS, under PRACTICE, and EXIT GAME, under GAME OPTION: a row more than the game's ---- */
int port_replays_here;                  /* the menu is at it: the game believes it is at PRACTICE, over it */
int port_exit_here;                     /* the menu is at it: the game believes it is at GAME OPTION, over it */
static int asking, leave;               /* it was chosen; the answer: 1, yes */
static int escape, in_screens;          /* ESC says no; one of the menu's screens is on */
extern s32 g_menu_cursor;

int port_exit_asks(void) { return asking; }
void port_exit_ask(void) { asking = 1, leave = escape = 0; }
void port_exit_no(void) { asking = port_exit_here = 0; if (!g_menu_step) port_replays_here = 0; }

/* ESC, in the main menu: the question of EXIT GAME, and once it is there, no. 0: it is not in it */
int port_escape_backs(void) { return *(volatile u16 *)0x9BDAB0 == 0x202 && !netplay_on() && !asking && (in_screens || g_menu_step != 2); }       /* in one of the menu's screens it goes back */
int port_exit_escape(void)
{
    if (*(volatile u16 *)0x9BDAB0 != 0x202 || in_screens || g_menu_step != 2 || netplay_on()) return 0;
    if (asking) escape = 1;
    else {
        port_arcade_here = port_replays_here = 0;
        main_menu_row = 5, main_menu_column = 1, port_exit_here = 1, g_menu_cursor = 20;
        sound_play(0x126, 0);
        port_exit_ask();
    }
    return 1;
}

void port_exit_answer(void)
{
    leave = menu_cursor_left_right(leave, 2);
    if (menu_button_held(0x4000, 3) || escape) { sound_play(0x13E, 0); asking = escape = 0; }
    else if (menu_button_held(0x2000, 3)) {
        if (leave) window_quit();
        sound_play(0x13E, 0);
        asking = 0;
    }
}

static void button(int x, int y, int chosen)               /* as main_menu_item_task */
{
    PIECE *m = chosen ? &D_003D19F8 : &D_003D19B0;
    if (chosen) menu_part_draw(&D_003D19EC, x, y); else menu_part_draw_alpha(&D_003D19A4, x, y, 0xFF);
    menu_quad_add(x + 32, y - 16, 0xA833, 192, 32, m->x, m->y, m->w, m->h, 0xFF, 0, 1);
    if (chosen) menu_part_draw(&D_003D1A04, x + 224, y); else menu_part_draw_alpha(&D_003D19BC, x + 224, y, 0xFF);
    name_edge(x, y);
}

/* the question, in the place of the list: no is what is chosen at first */
void port_exit_draw(void)
{
    PIECE p = { 96, EXIT + TOP, 127, TALL, 1 };
    int i, at;

    menu_quad_add(0, -16, 0xA833, 640, 480, 4, 4, 16, 16, 0x80, 0, 1);
    menu_part_draw_stretched(&p, 320 - 127, 238, 254, 34);
    button(56, 304, !leave); WRITE(no, 56, 304, 128 + 16);
    button(328, 304, leave); WRITE(yes, 328, 304, 128 + 23);
}

/* After the game has moved between the six rows (from `row`), and before it moves between the two sides: `sides` is its function for that.
 * ATOMISWAVE is over NETPLAY and to the right of SINGLE PLAY's VS. no_vs: only one plays, and VS cannot be chosen. */
void port_menu_move(int row, signed char (*sides)(signed char, signed char), int no_vs)
{
    int was = port_arcade_here ? 2 : main_menu_column, now, last = port_exit_here || port_replays_here;

    if (last) {                                             /* row: 5, the one over it */
        if (main_menu_row == 4) main_menu_row = 5, last = 0;
        else if (main_menu_row != 5) last = 0;
    } else if ((row == 5 && !main_menu_row) || (!row && main_menu_row == 5)) main_menu_row = 5, last = 1;
    port_exit_here = port_replays_here = 0;
    if (main_menu_row != 2) {
        port_arcade_here = 0;
        main_menu_column = sides(main_menu_column, 2);
        if (last) { if (main_menu_column) port_exit_here = 1; else port_replays_here = 1; }
        return;
    }
    if (row == 3 && main_menu_column == 1) was = 2;
    now = sides(was, 3);
    if (now == 1 && no_vs) now = was == 2 ? 0 : 2;
    port_arcade_here = now == 2;
    if (port_arcade_here) arcade_ahead();           /* its first files: some seconds go by until its character select */
    main_menu_column = now ? 1 : 0;
}

/* ---- NETPLAY ---- as GAME OPTION, but that the buttons and the title are the port's (netplay.c): the game draws what is behind */
extern s8 g_menu_which;
extern s32 g_menu_cursor;
void menu_page_load(s32 a, s32 b);
void menu_pages_setup_main(s32 n);
void menu_state_clear(void);
void scene3d_moving_hide(void);
void task_set(void (*to)(void));
void task_main_menu(void);

/* ---- the menu's music ---- it goes on in GALLERY, CHALLENGE, GAME OPTION and NETPLAY, that the console had in silence, until something else begins */
extern u8 D_0035E058;                   /* the tune there is; 0xFF: none */
void music_play(u32 tune);
void music_stop(void);
enum { MENU_TUNE = 15, NO_TUNE = 0xFF };
static int in_screens, scene_in;        /* the scene they are in: GALLERY keeps that of what it has just shown */

void port_menu_music(int screens)       /* 1: into one of its screens; 0: in the menu itself; -1: a scene of GALLERY begins */
{
    in_screens = screens > 0, scene_in = *(volatile u16 *)0x9BDAB0;
    if (screens < 0) music_stop();
    else if (D_0035E058 != MENU_TUNE) music_stop(), music_play(MENU_TUNE);
}
void mainmenu_frame(void)
{
    if (!in_screens) return;
    if (*(volatile u16 *)0x9BDAB0 != 0x202 && *(volatile u16 *)0x9BDAB0 != scene_in) {   /* a challenge begins */
        if (D_0035E058 == MENU_TUNE) music_stop();
        in_screens = 0;
    } else if (D_0035E058 == NO_TUNE) music_play(MENU_TUNE);   /* a tune of the sound page has been stopped */
}

void port_netplay_task(void)
{
    static int frames;
    int to;

    if (!netplay_on()) {
        menu_page_load(0, 0);
        menu_page_load(0, 1);
        menu_pages_setup_main(4);
        menu_state_clear();
        if (port_replays_here) netplay_replays(); else netplay_open();
        frames = 0;
    }
    g_menu_step = 2;
    if (++frames == 0x55) scene3d_moving_hide();
    if ((to = netplay_frame()) == 2) {          /* as the main menu does with PRACTICE */
        music_stop();
        in_screens = 0;
        port_practice_direct();
        g_menu_cursor = 8;
        g_player_side = 0;
        menu_state_clear();
        scene3d_moving_show();
        task_start(menu_curtain_task, D_00404648, 0, 0, 0);
        g_menu_fade = 0;
        g_menu_step = 4;
        g_menu_which = 0;
        task_set(task_main_menu);
        return;
    }
    if (to) {
        g_menu_which = 0;
        g_menu_step = 9;
        main_menu_row = port_replays_here ? 5 : 3;
        main_menu_column = !port_replays_here;
        task_set(task_main_menu);
        return;
    }
    g_menu_which = netplay_dim() ? 2 : 1;
    g_menu_cursor = netplay_cursor();
}
