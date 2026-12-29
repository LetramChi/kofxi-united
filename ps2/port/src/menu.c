/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* menu.c - see menu.h; the same menu as the arcade port's (kofxi-atomiswave), with what the console's version has. On the left what can
 * be done and the groups of options; on the right the options of the group; below, what the one that is marked does. */
#ifdef _WIN32
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "window.h"
#include "pads.h"
#include "options.h"
#include "over.h"
#include "netplay.h"
#include "menu.h"
#include "keys.h"
#include "training.h"
#include "dummy.h"
#include "place.h"
#include "about.h"
#include "point.h"
#include "practice.h"
#include "update.h"
#include "curtain.h"

int port_exit_escape(void);             /* mainmenu.c */
int port_escape_backs(void);

/* the left column. page: of the table of options, or one of these */
enum { RESUME = -1, HELP = -2, ARCADE = -3, RESTART = -4, QUIT = -5 };
static const struct { const char *name; int page; const char *help; const char *really; } list[] = {
    { "RESUME", RESUME, "BACK TO THE GAME" },
    { "TRAINING", TRAINING, "WHAT IS SEEN OF THE FIGHT. THE DUMMY, LIFE AND GAUGES ARE IN PRACTICE" },
    { "GAME", GAME, "LANGUAGE, CHARACTERS AND MATCHES" },
    { "CONTROLS", CONTROLS, "THE KEYBOARD, THE GAMEPADS AND THEIR BUTTONS" },
    { "VIDEO & SOUND", VIDEO, "THE WINDOW, THE PICTURE AND THE VOLUMES" },
    { "UPDATES", UPDATES, "NEW VERSIONS OF THIS PROGRAM. THE ONE BEFORE IS KEPT" },
    { "HELP", HELP, "THE HOTKEYS, AND WHO MADE THIS" },
    { "ARCADE VERSION", ARCADE, "THE ATOMISWAVE'S, FROM ITS INTRO", "GO NOW?" },
    { "RESTART GAME", RESTART, "AS IF THE CONSOLE WERE TURNED OFF AND ON", "REALLY RESTART?" },
    { "QUIT GAME", QUIT, "CLOSES THE PROGRAM", "REALLY QUIT?" },
};
#define LIST ((int)(sizeof list / sizeof list[0]))
static int gap_before(int i) { return i == 1 || list[i].page == CONTROLS || list[i].page == ARCADE; }

#define W 440
#define H 268                           /* 16 rows on the right: a page with more has to be parted */
#define ROW 12
#define TOP 34                          /* the first row */
#define LEFT 136                        /* where the options start */
#define VALUE 318
#define KEY_AT 254                      /* the controls: a player's key, and the button of its gamepad */
#define PAD_AT 338
enum { CHOOSE_ONE, BUTTONS_PAGE };        /* the pages of the controls */
#define ROWS 48
#define GAP 5                           /* before the factory settings */

static int open, item, line, right;     /* right: the cursor is among the options */
static int high(int n) { return n > 17 ? 10 : ROW; }     /* of a row on the right: the page of the buttons has 19 */
static int sure;                        /* RESTART, QUIT or the factory settings: it was pressed once */
static int last_item, last_line;        /* where the options were left */
static int reading;                     /* a page of text, HOTKEYS or ABOUT */
static int waiting;                     /* for a key or a button */
static int player, under_controls;      /* whose controls are shown; which page of them */
static int mapping, mapped_for;         /* the quick remap: 1 to 7, the button it waits for, A to E, START and SELECT; 8: done, and for how many pictures */
#define MAPPED 7
static unsigned long kept_down;         /* START or BACK, while they are held in it: a touch is like any other button, longer is to stop or to skip */
static int kept_for;
#define LONG_ENOUGH 40
static char mapped[MAPPED][16];              /* what each one got */
static int dirty = 1;
static int trying, leaving;             /* the controls are being tried; frames START has been held */
static int paused, step;
static unsigned long held;
static char notice[60];
static int notice_left;                 /* pictures */

int menu_is_open(void) { return open; }

void menu_notice(const char *what, const char *value)
{
    snprintf(notice, sizeof notice, value ? "%s: %s" : "%s", what, value);
    notice_left = 120;
    dirty = 1;
}

/* the rows on the right: of the table, or less than 0. BIND - d: the key and the button of DO_ d. TITLE - i: the title of option i */
enum { PLAYER = -1, FACTORY = -2, QUICK = -3, TRY = -5, HOTKEYS = -7, ABOUT = -8, DEVICE = -11, CHANGE = -12, LAYOUT = -14, LOOK = -15, BIND = -50, TITLE = -100 };
#define IS_BIND(r) ((r) <= BIND && (r) > TITLE)

static int is_device(const OPTION *o) { return o->value == &options.device[0] || o->value == &options.device[1]; }
/* whether the option is of the page that is seen: the file has more groups than the menu */
static int mine(const OPTION *o)
{
    int page = list[item].page;

    if (!o->label) return 0;
    if (page == VIDEO) return o->page == VIDEO || o->page == SOUND;
    if (page != CONTROLS) return o->page == page;
    if (under_controls == CHOOSE_ONE) return o->page == CONTROLS || is_device(o);
    return o->page == KEYS1 + player || (o->page == PAD1 + player && !is_device(o));
}

static int rows(int *row)
{
    int page = list[item].page, i, n = 0;

    if (page == HELP) { row[n++] = HOTKEYS; row[n++] = ABOUT; }
    if (page < 0) return n;
    if (page == CONTROLS && under_controls == CHOOSE_ONE) {
        row[n++] = PLAYER;
        row[n++] = DEVICE;
        row[n++] = LAYOUT;
        row[n++] = CHANGE;
        row[n++] = QUICK;
        row[n++] = TRY;
    }
    if (page == CONTROLS && under_controls == BUTTONS_PAGE) {
        row[n++] = PLAYER;
        for (i = 0; i < DO_COUNT; i++) row[n++] = BIND - i;
        row[n++] = FACTORY;
        return n;
    }
    for (i = 0; i < options_count; i++) if (mine(&option_table[i]) && !is_device(&option_table[i])) {
        const int *v = option_table[i].value;
        if (option_table[i].title) row[n++] = TITLE - i;
        row[n++] = i;
    }
    if (page == UPDATES) { row[n++] = LOOK; return n; }
    row[n++] = FACTORY;
    return n;
}

/* why an option does nothing now; 0: it does */
static const char *idle(const OPTION *o)
{
    if (o->value == &options.sprites && !options.filter) return "WITH FILTER OFF, NOTHING IS SMOOTHED";
    if (o->value == &options.swap && training_people() == 1) return "ONLY WITH TWO PLAYERS";
    return 0;
}

/* ---- a new version (update.c): a row of the menu, and a box by itself as soon as it is known, over whatever there is but a fight ---- */
static int news_x, news_y;                      /* the box's place in its layer, that covers the window to darken it */
static int news, news_at, news_for, news_said;      /* the box is seen; which of its three; pictures since it came; it has been seen, or its end was said */

static const char *look_says(char *s, int size)
{
    int u = update_state();

    *s = 0;
    if (u == UPDATE_THERE || u == UPDATE_READY) snprintf(s, size, "V%s", update_version());
    if (u == UPDATE_LOADS) snprintf(s, size, "%d%%", update_done());
    if (u == UPDATE_LATEST) snprintf(s, size, "YOU HAVE THE LAST");
    return u == UPDATE_ASKS ? "LOOKING..." : u == UPDATE_THERE ? "UPDATE NOW" : u == UPDATE_LOADS ? "DOWNLOADING" : u == UPDATE_READY ? "START IT NOW" : u == UPDATE_FAILED ? "TRY AGAIN" : "LOOK NOW";
}
static const char *look_helps(void)
{
    int u = update_state();
    return u == UPDATE_FAILED ? update_why() : u == UPDATE_READY ? "THE PROGRAM STARTS AGAIN. IF NOT, IT IS THERE THE NEXT TIME" : u == UPDATE_THERE || u == UPDATE_LOADS ?
           "THIS VERSION GOES TO BACKUP/KOFXI.EXE.OLD" : "ASKS GITHUB FOR THE LAST RELEASE";
}

/* the same row in the arcade version's menu (united.h) */
const char *menu_news(char *value, int size, const char **help)
{
    *help = look_helps();
    return look_says(value, size);
}
int menu_news_go(void)
{
    if (update_state() == UPDATE_READY) return 1;
    if (update_state() == UPDATE_THERE) update_load();
    else if (update_state() != UPDATE_LOADS) news_said = 1, update_look();        /* the answer is in this page, and not in the box too */
    return 0;
}

#define NEWS_W 300
#define NEWS_H 118
static void news_draw(LAYER *l)
{
    static const char *const what[] = { "UPDATE NOW", "SKIP THIS VERSION", "REMIND ME LATER" };
    static const char *const help[] = { "THE GAME STARTS AGAIN WITH IT", "UNTIL THERE IS ANOTHER ONE", "THE NEXT TIME IT STARTS" };
    int u = update_state(), i;
    char s[60];

    over_box(l, 0, 0, NEWS_W, NEWS_H, 0xF40E0F13UL);
    over_box(l, 0, 0, NEWS_W, 2, C_ORANGE);
    over_write(l, 12, 12, 1, "NEW UPDATE AVAILABLE", C_ORANGE);
    snprintf(s, sizeof s, "V%s   YOU HAVE V" RELEASE, update_version());
    over_write(l, 12, 26, 1, s, C_WHITE);
    over_box(l, 10, 38, NEWS_W - 20, 1, 0xFF34363EUL);
    if (u == UPDATE_THERE) for (i = 0; i < 3; i++) {
        if (i == news_at) over_box(l, 8, 45 + i * 14, NEWS_W - 16, 13, C_ORANGE);
        over_write(l, 14, 48 + i * 14, 1, what[i], i == news_at ? 0xFF101010UL : C_GREY);
    } else if (u == UPDATE_LOADS) {
        snprintf(s, sizeof s, "DOWNLOADING   %d%%", update_done());
        over_write(l, 14, 50, 1, s, C_WHITE);
        over_box(l, 14, 64, NEWS_W - 28, 6, 0xFF34363EUL);
        over_box(l, 14, 64, (NEWS_W - 28) * update_done() / 100, 6, C_ORANGE);
    } else over_write(l, 14, 50, 1, u == UPDATE_READY ? "READY: IT STARTS AGAIN" : update_why(), C_WHITE);
    over_box(l, 10, NEWS_H - 26, NEWS_W - 20, 1, 0xFF34363EUL);
    over_write(l, 12, NEWS_H - 16, 1, u == UPDATE_THERE ? help[news_at] : u == UPDATE_LOADS ? "ESC: GO ON PLAYING MEANWHILE" : u == UPDATE_READY ? "" : "ESC: BACK. F1, UPDATES: TRY AGAIN", C_DIM);
}

/* 1: the box is there and the game waits */
static int news_frame(int key, unsigned long fresh, const MOUSE *m)
{
    const LAYER *l = &over[OVER_MENU];
    int u = update_state(), ok, back;

    if (!news) {
        if (u == UPDATE_READY && news_said < 2) {       /* it came while the game went on */
            char s[60];
            news_said = 2;
            snprintf(s, sizeof s, "V%s IS READY: IT STARTS THE NEXT TIME", update_version());
            menu_notice(s, 0);
        }
        if (news_said || u != UPDATE_THERE || options.updates != UPDATES_ASK || options.skipped == update_number()) return 0;
        if (port_playing() || curtain > 0 || port_frames < 2) return 0;         /* a fight ends first; and there has to be a window to see it in */
        news = news_said = 1, news_at = news_for = 0, dirty = 1;
        window_cursor(1);
    }
    dirty = 1;
    ok = key == KEY_ENTER || fresh & (PAD_A | PAD_START), back = key == KEY_ESC || fresh & PAD_B || m->right;
    if (u == UPDATE_READY) {
        news_said = 2;
        if (++news_for > 60) news = 0, window_cursor(0), window_other();       /* it only comes back if it could not */
        return 1;
    }
    if (u == UPDATE_THERE) {
        if (key == KEY_UP || fresh & PAD_UP || m->wheel > 0) news_at = (news_at + 2) % 3;
        if (key == KEY_DOWN || fresh & PAD_DOWN || m->wheel < 0) news_at = (news_at + 1) % 3;
        if (m->moved || m->left) {
            int x = (m->x - l->x) / l->times - news_x, y = (m->y - l->y) / l->times - news_y - 45;
            if (x >= 8 && x < NEWS_W - 8 && y >= 0 && y < 42) { news_at = y / 14; if (m->left) ok = 1; }
        }
        if (++news_for < 30) return 1;          /* who was pressing for something else does not choose here */
        if (ok && !news_at) { news_for = 0, update_load(); return 1; }
        if (ok && news_at == 1) options.skipped = update_number(), options_save();
        if (!ok && !back) return 1;
    } else if (!back && !(ok && u == UPDATE_FAILED)) return 1;
    news = 0;
    window_cursor(0);
    return 1;
}

/* ---- drawing ---- */
static void read_it(LAYER *l)
{
    static const char *const keys[][2] = {
        { "F1", "THIS MENU" }, { "F4", "FRAME METER" }, { "F5", "TRAINING POINT: KEEPS THIS MOMENT" }, { "F8", "TRAINING POINT: BACK TO IT" },
        { "F6", "IN PRACTICE: RECORDS, AND ENDS IT" }, { "F7", "HITBOXES" }, { "F9", "IN PRACTICE: PLAYS, AND STOPS" },
        { "F10", "PAUSE, WITHOUT THE MENU" }, { "F11", "FULL SCREEN. ALT + ENTER TOO" }, { "F12", "ONE FRAME, AND PAUSE" },
        { "BACKSPACE", "START POSITIONS. HOLDING LEFT OR" }, { "", "RIGHT: THAT CORNER" }, { "ENTER", "START TOO, IF NOBODY USES IT" }, { 0, 0 } };
    int y = TOP;

    if (reading == HOTKEYS) {
        int i;
        for (i = 0; keys[i][0]; i++, y += 14) {
            over_write(l, LEFT + 2, y, 1, keys[i][0], C_ORANGE);
            over_write(l, LEFT + 68, y, 1, keys[i][1], C_WHITE);
        }
    } else {
        int i;
        for (i = 0; about[i][0]; i++) {
            const char *title = about[i][0], *line = about[i][1] ? about[i][1] : "";
            if (*title) over_write(l, LEFT + 2, y, 1, title, C_ORANGE);
            else over_write(l, LEFT + 14, y, 1, line, C_WHITE);
            y += *title || *line ? ROW : 5;
        }
    }
}

/* what each player presses, as the game gets it, and what the gamepad says */
static void disc(LAYER *l, int x, int y, int r, unsigned long c)
{
    int i, w;

    for (i = -r; i <= r; i++) {
        for (w = r; w * w + i * i > r * r + r; w--) {}
        over_box(l, x - w, y + i, 2 * w + 1, 1, c);
    }
}

/* the panel of player p: the lever, and square, cross, triangle, circle and R1 in their places. fight: with what each does in the fight, as KEY
 * SETTING has it. r: of a button; how: 2 hot, 1 done, 0 nothing, for each */
static void panel(LAYER *l, int p, int x, int y, int r, int dx, int dy, const int *how, const char (*under_it)[16], int fight)
{
    static const struct { int x, y; char name[3]; } at[5] = { { 0, 0, "SQ" }, { 0, 1, "X" }, { 1, 0, "TR" }, { 1, 1, "O" }, { 2, 0, "R1" } };
    static const char does[13][2] = { "-", "A", "B", "C", "D", "-", "E", "-", "-", "-", "-", "-", "-" };
    const u8 *setting = (const u8 *)0x9CB250 + 9 * p;
    int k, step = 2 * r + 6, big = r > 15 ? 2 : 1;

    disc(l, x + r + 6, y + r + 8, r + 6, 0xFF2A2C34UL);
    disc(l, x + r + 6 + dx * r / 2, y + r + 8 + dy * r / 2, r / 2, dx || dy ? C_ORANGE : C_GREY);
    for (k = 0; k < 5; k++) {
        const char *name;
        int cx = x + 3 * r + 18 + at[k].x * step + r, cy = y + r + at[k].y * (step + (under_it ? 12 : 0));
        disc(l, cx, cy, r, how[k] == 2 ? C_ORANGE : how[k] ? 0xFF3FA05AUL : 0xFF2A2C34UL);
        name = !fight ? at[k].name : setting[k] < 13 ? does[setting[k]] : "-";
        over_write(l, cx - 3 * big * (int)strlen(name) + 1, cy - 4 * big + 1, big, name, how[k] ? 0xFF101010UL : C_GREY);
        if (under_it) over_write(l, cx - 3 * (int)strlen(under_it[k]), cy + r + 4, 1, under_it[k], C_WHITE);
    }
}

static void small(LAYER *l, int x, int y, const char *name, int how)
{
    over_box(l, x, y, 6 * (int)strlen(name) + 10, 13, how == 2 ? C_ORANGE : how ? 0xFF3FA05AUL : 0xFF2A2C34UL);
    over_write(l, x + 5, y + 3, 1, name, how ? 0xFF101010UL : C_GREY);
}

static void device_name(int p, char *s, int size)
{
    const char *name = options.device[p] ? pads_name(options.device[p] - 1) : 0;

    if (!options.device[p]) snprintf(s, size, "KEYBOARD");
    else snprintf(s, size, name ? "%d: %s" : "GAMEPAD %d", options.device[p], name);
}

static void try_them(LAYER *l)
{
    static const unsigned long bits[5] = { 0x8000, 0x4000, 0x1000, 0x2000, 0x800 };    /* A to E: square, cross, triangle, circle, R1 */
    int i, k, x, y;

    for (i = 0; i < 2; i++) {
        unsigned b = window_pressed[i];
        unsigned long p = window_pad(options.device[i] - 1);
        int at, how[5];
        char s[24];

        for (k = 0; k < 5; k++) how[k] = b & bits[k] ? 2 : 0;
        x = LEFT + 2 + i * 152; y = TOP + 4;
        over_write(l, x, y, 2, i ? "2P" : "1P", i ? 0xFF5088FFUL : 0xFFFF4060UL);
        device_name(i, s, sizeof s);
        over_write(l, x, y + 20, 1, s, C_GREY);
        y += 38;
        panel(l, i, x, y, 12, !!(b & 0x20) - !!(b & 0x80), !!(b & 0x40) - !!(b & 0x10), how, 0, 1);
        y += 66;
        small(l, x, y, "START", b & 8 ? 2 : 0);
        small(l, x + 46, y, "SELECT", b & 1 ? 2 : 0);
        y += 16;
        small(l, x, y, "L1", b & 0x400 ? 2 : 0);
        small(l, x + 28, y, "L2", b & 0x100 ? 2 : 0);
        small(l, x + 56, y, "R2", b & 0x200 ? 2 : 0);
        y += 24;
        for (k = 0, at = x; k < buttons_count; k++) if (p & buttons[k].bit) {
            const char *name = pads_button(options.device[i] - 1, buttons[k].bit, buttons[k].name);
            int w = (int)strlen(name) * 6 + 6;
            if (at + w > x + 140) { at = x; y += 11; }
            over_write(l, at, y, 1, name, C_WHITE);
            at += w;
        }
    }
}

/* the buttons one after another, on the same panel */
static const char *const moves[] = { "UP", "DOWN", "LEFT", "RIGHT", "SQUARE", "CROSS", "TRIANGLE", "CIRCLE", "R1", "START", "SELECT", "L1", "L2", "R2",
                                     "TRAINING POINT", "DUMMY RECORDING", "START POSITIONS" };

static void quick_remap(LAYER *l)
{
    int k, how[MAPPED];
    char s[48], name[24];

    device_name(player, name, sizeof name);
    snprintf(s, sizeof s, "PLAYER %d   %s", player + 1, name);
    over_write(l, LEFT + 2, TOP, 1, s, C_GREY);
    if (mapping > MAPPED) over_write(l, LEFT + 2, TOP + 16, 2, "DONE", C_GOLD);
    else if (kept_down && kept_for >= LONG_ENOUGH) over_write(l, LEFT + 2, TOP + 16, 2, kept_down == PAD_START ? "LET GO: STOP" : "LET GO: SKIP", C_GOLD);
    else {
        snprintf(s, sizeof s, "PRESS %s", moves[DO_A + mapping - 1]);
        over_write(l, LEFT + 2, TOP + 16, 2, s, C_GOLD);
    }
    for (k = 0; k < MAPPED; k++) how[k] = k < mapping - 1 ? 1 : k == mapping - 1 ? 2 : 0;
    panel(l, player, LEFT + 14, TOP + 46, 22, 0, 0, how, (const char (*)[16])mapped, 0);
    small(l, LEFT + 14, TOP + 170, "START", how[5]);
    over_write(l, LEFT + 60, TOP + 173, 1, mapped[5], C_WHITE);
    small(l, LEFT + 134, TOP + 170, "SELECT", how[6]);
    over_write(l, LEFT + 186, TOP + 173, 1, mapped[6], C_WHITE);
}

static void menu(LAYER *l)
{
    static const unsigned long back = 0xEC0E0F13UL, rule = 0xFF34363EUL;
    int i, y, row[ROWS], n = rows(row);
    const char *help = sure && !right && list[item].page == ARCADE && port_playing() ? "THIS GAME WILL END" : list[item].help;
    char s[80];

    over_box(l, 0, 0, W, H, back);
    over_box(l, 0, 0, W, 2, C_ORANGE);
    over_write(l, 12, 12, 1, "THE KING OF FIGHTERS XI", C_WHITE);
    over_write(l, 12 + 25 * 6, 12, 1, "V" RELEASE, C_GREY);
    over_box(l, 10, 26, W - 20, 1, rule);
    over_box(l, LEFT - 10, 32, 1, H - 72, rule);
    over_box(l, 10, H - 34, W - 20, 1, rule);
    for (i = 0, y = TOP; i < LIST; i++, y += ROW) {
        int here = i == item;
        const char *name = here && sure && !right ? list[i].really : list[i].name;
        if (gap_before(i)) { over_box(l, 12, y, LEFT - 32, 1, rule); y += 7; }
        if (here) over_box(l, 7, y - 3, LEFT - 22, ROW, right ? 0xFF3A2A18UL : C_ORANGE);
        over_write(l, 13, y, 1, name, here ? right ? C_ORANGE : 0xFF101010UL : C_GREY);
    }
    if (reading) read_it(l);
    if (trying) { try_them(l); help = "THE LEVER AND THE BUTTONS, AS THE FIGHT GETS THEM"; }
    if (mapping) quick_remap(l);
    for (i = 0, y = TOP; i < n && !trying && !reading && !mapping; i++, y += high(n)) {
        int here = right && i == line;
        const OPTION *o = row[i] >= 0 ? &option_table[row[i]] : 0;
        unsigned long c = here ? C_WHITE : C_GREY;

        if (row[i] <= TITLE) {
            const char *title = option_table[TITLE - row[i]].title;
            over_write(l, LEFT + 2, y, 1, title, C_ORANGE);
            over_box(l, LEFT + 8 + 6 * (int)strlen(title), y + 3, W - LEFT - 20 - 6 * (int)strlen(title), 1, rule);
            continue;
        }
        if (row[i] == FACTORY) y += GAP;
        if (here) {
            over_box(l, LEFT - 4, y - (high(n) - 6) / 2, W - LEFT - 4, high(n), 0xFF3A2A18UL);
            over_box(l, LEFT - 4, y - (high(n) - 6) / 2, 2, high(n), C_ORANGE);
        }
        s[0] = 0;
        if (o) options_say(o, s, sizeof s);
        if (o && idle(o)) { strcpy(s, "-----"); if (!here) c = C_DIM; }
        if (row[i] == PLAYER) strcpy(s, player ? "2" : "1");
        if (row[i] == DEVICE) { device_name(player, s, sizeof s); s[17] = 0; }
        if (row[i] == LAYOUT) { static const char *const types[] = { "TYPE A", "TYPE B", "CUSTOM" }; strcpy(s, types[port_buttons_type(player)]); }
        if (row[i] == LOOK) { look_says(s, sizeof s); dirty |= update_state() == UPDATE_ASKS || update_state() == UPDATE_LOADS; }
        if (o && o->kind == 'P' && *o->value) {
            const char *name = pads_button(options.device[player] - 1, *o->value, 0);
            if (name) strcpy(s, name);
        }
        if (row[i] == PLAYER && under_controls == BUTTONS_PAGE) {         /* and the name of each column */
            const int *d = &options.device[player];
            over_write(l, LEFT + 2, y, 1, "PLAYER", c);
            over_write(l, LEFT + 60, y, 1, player ? "2" : "1", c);
            if (here) { over_write(l, LEFT + 50, y, 1, "<", C_ORANGE); over_write(l, LEFT + 70, y, 1, ">", C_ORANGE); }
            over_write(l, KEY_AT, y, 1, "KEYBOARD", C_ORANGE);
            snprintf(s, sizeof s, *d ? "GAMEPAD %d" : "NO GAMEPAD", *d);
            over_write(l, PAD_AT, y, 1, s, C_ORANGE);
        } else if (IS_BIND(row[i])) {
            int d = BIND - row[i], v = options.pad[player][d];
            const char *name = "-";
            over_write(l, LEFT + 2, y, 1, moves[d], c);
            if (here && waiting) over_write(l, KEY_AT, y, 1, d > DO_R2 ? "PRESS A BUTTON" : "PRESS A KEY OR A BUTTON", C_GOLD);
            else {
                strcpy(s, "-");
                if (options.key[player][d]) window_key_name(options.key[player][d], s, sizeof s);
                if (d > DO_R2) strcpy(s, d == DO_POINT ? "F5, F8" : d == DO_TAPE ? "F6, F9" : "BACKSPACE");
                over_write(l, KEY_AT, y, 1, s, d > DO_R2 ? C_DIM : c);
                for (int k = 0; k < buttons_count; k++) if (buttons[k].bit == v) name = pads_button(options.device[player] - 1, v, buttons[k].name);
                over_write(l, PAD_AT, y, 1, d < DO_A ? "D-PAD, STICK" : name, d < DO_A || !options.device[player] ? C_DIM : c);
            }
        } else {
            over_write(l, LEFT + 2, y, 1, o ? o->label : row[i] == LOOK ? look_says((char[24]){ 0 }, 24) : row[i] == PLAYER ? "PLAYER" : row[i] == DEVICE ? "DEVICE" : row[i] == LAYOUT ? "BUTTON LAYOUT" : row[i] == CHANGE ? "CHANGE BUTTONS..." : 
                       row[i] == TRY ? "TEST CONTROLLER" : row[i] == QUICK ? "QUICK REMAP" : 
                       row[i] == HOTKEYS ? "HOTKEYS" : row[i] == ABOUT ? "ABOUT" : here && sure ? "REALLY RESET THIS PAGE?" : "RESET THIS PAGE", c);
            if (here && waiting) over_write(l, VALUE, y, 1, "PRESS A BUTTON", C_GOLD);
            else over_write(l, VALUE, y, 1, s, c);
            if (here && s[0] && row[i] != LOOK && !(o && (o->kind || idle(o)))) {
                over_write(l, VALUE - 10, y, 1, "<", C_ORANGE);
                over_write(l, VALUE + 6 * (int)strlen(s) + 4, y, 1, ">", C_ORANGE);
            }
        }
        if (!here) continue;
        help = o ? o->help : row[i] == FACTORY ? (sure ? "ENTER AGAIN TO DO IT" : list[item].page == CONTROLS && !under_controls ? "BOTH PLAYERS, AS IT CAME. NOT THE BUTTONS: THEY HAVE THEIR OWN" : "EVERYTHING HERE, AS IT CAME") : row[i] == QUICK ? "PRESS THE BUTTONS IN ORDER: SQUARE, CROSS, TRIANGLE, CIRCLE, R1..." :
               row[i] == TRY ? "SEE WHAT EACH ONE SENDS TO THE GAME" : row[i] == HOTKEYS ? "WHAT EACH KEY DOES" : row[i] == ABOUT ? "WHO MADE THIS" : row[i] == PLAYER ? "WHOSE CONTROLS ARE HERE" : row[i] == LAYOUT ? port_buttons_type(player) == 2 ? "AS IT IS IN KEY SETTING. LEFT OR RIGHT: TYPE A OR B" : "KEY SETTING, FOR THE FIGHT. A: A C E OVER B D. B: A B E OVER C D" : row[i] == DEVICE ? (!options.device[player] ? "ONLY THE KEYBOARD" : pads_name(options.device[player] - 1) ? "THE KEYBOARD WORKS TOO" : "IT IS NOT PLUGGED IN. THE KEYBOARD WORKS TOO") :
               row[i] == CHANGE ? "EACH KEY AND EACH BUTTON OF THIS PLAYER" : 
               
               IS_BIND(row[i]) ? BIND - row[i] > DO_R2 ? "OF THE GAMEPAD, FOR TRAINING. THE KEYS ARE ALWAYS THOSE" : "A KEY OR A BUTTON OF ITS GAMEPAD: EACH GOES TO ITS PLACE" : "";
        if (row[i] == LOOK) help = look_helps();
        if (row[i] == PLAYER && under_controls && pads_name(options.device[player] - 1)) help = pads_name(options.device[player] - 1);
        if (o && o->value == &options.renderer) {
            help = window_card() ? window_card() : "SOFTWARE: THE PROCESSOR DRAWS THE GAME";
            if (window_renderer() != options.renderer) help = "IT CHANGES AS YOU LEAVE THIS MENU";
        } else if (o && !window_card() && (o->value == &options.resolution || o->value == &options.present)) help = "ONLY WITH A GRAPHICS CARD: THE PROCESSOR DRAWS NOW";
        else if (o && !options.wide && (o->value == &options.art || (o->value == &options.inputs && options.inputs == 1)))
            help = "ONLY SEEN WITH VIDEO & SOUND, WINDOW SHAPE: 16:9";
    }
    if (right && row[line] >= 0 && idle(&option_table[row[line]])) help = idle(&option_table[row[line]]);
    if (waiting) help = "ESC: LEAVE IT AS IT WAS";
    if (mapping) help = mapping > MAPPED ? "TEST CONTROLLER SHOWS HOW IT WAS LEFT" : "ON THE GAMEPAD OR THE KEYBOARD";
    if (help) {
        snprintf(s, (W - 24) / 6 + 1, "%s", help);
        over_write(l, 12, H - 26, 1, s, C_WHITE);
    }
    over_write(l, 12, H - 13, 1, reading ? "ESC: BACK" : trying ? "HOLD START, OR ESC: BACK" : mapping > MAPPED ? "ANY BUTTON: BACK" : mapping ? "HOLD START, OR ESC: STOP   HOLD BACK, OR F2: SKIP IT" : !right ? "UP/DOWN: MOVE   ENTER: CHOOSE   ESC: BACK TO THE GAME" :
               IS_BIND(row[line]) || (row[line] >= 0 && option_table[row[line]].kind) ? "ENTER: CHANGE   DELETE: NONE   ESC: BACK" :
               "UP/DOWN: MOVE   LEFT/RIGHT: CHANGE   ESC: BACK", C_DIM);
}

void menu_draw(int sw, int sh)
{
    static int w0, h0;
    LAYER *l = &over[OVER_MENU];
    int gx, gy, gw, gh, k;
    const char *say = notice_left ? notice : paused ? "PAUSE   F10: GO ON   F12: ONE FRAME" : dummy_says();
    static char said[64];

    if (notice_left && !--notice_left) dirty = 1;
    if (strcmp(said, say ? say : "")) { snprintf(said, sizeof said, "%s", say ? say : ""); dirty = 1; }
    if (!dirty && w0 == sw && h0 == sh) return;
    dirty = 0;
    w0 = sw; h0 = sh;
    over_place(sw, sh, &gx, &gy, &gw, &gh);
    if (news) {
        k = gw / (NEWS_W + 60) < gh / (NEWS_H + 60) ? gw / (NEWS_W + 60) : gh / (NEWS_H + 60);
        l->times = k < 1 ? 1 : k;
        k = l->times;
        if (!over_size(l, (sw + k - 1) / k, (sh + k - 1) / k)) return;
        over_box(l, 0, 0, l->w, l->h, 0x900A0A12UL);
        news_x = (gx + (gw - NEWS_W * k) / 2) / k, news_y = (gy + (gh - NEWS_H * k) / 2) / k;
        if (news_x >= 0 && news_y >= 0 && news_x + NEWS_W <= l->w && news_y + NEWS_H <= l->h) {
            LAYER box = *l;
            box.dots += news_y * l->w + news_x;
            box.h = NEWS_H;
            news_draw(&box);
        }
        l->x = l->y = 0;
    } else if (open) {
        k = gw / W < gh / H ? gw / W : gh / H;          /* inside the game's picture, whatever the window's shape */
        l->times = k < 1 ? 1 : k;
        if (!over_size(l, W, H)) return;
        menu(l);
        l->x = gx + (gw - W * l->times) / 2;
        l->y = gy + (gh - H * l->times) / 2;
    } else if (say) {
        k = (int)strlen(say) * 6 + 9;
        l->times = gh < 720 ? 1 : gh / 360;
        if (!over_size(l, k, 15)) return;
        over_box(l, 0, 0, k, 15, 0xD80E0F13UL);
        over_box(l, 0, 14, k, 1, C_ORANGE);
        over_write(l, 5, 4, 1, say, C_WHITE);
        l->x = (sw - k * l->times) / 2;
        l->y = gy + gh / 5;
    } else over_none(l);
}

/* ---- what is pressed ---- */
static void changed(void) { window_apply(); sound_volumes(); }

static void open_it(int yes)
{
    open = yes;
    dirty = 1;
    sure = waiting = mapping = trying = reading = 0;
    if (yes) {                          /* where it was: with the training one comes back to the same options */
        item = last_item;
        line = last_line;
        right = item > 0;
    }
    else options_save();
    window_cursor(yes);
}

/* the control that had it takes what this one leaves. A key is of one player only */
static void bind_key(int d, int v)
{
    int p, k, was = options.key[player][d];

    for (p = 0; p < 2; p++) for (k = 0; k < DO_COUNT; k++) if (options.key[p][k] == v) options.key[p][k] = was;
    options.key[player][d] = v;
}

static void bind_pad(int d, int v)
{
    int k, was = options.pad[player][d];

    for (k = 0; k < DO_COUNT; k++) if (options.pad[player][k] == v) options.pad[player][k] = was;
    options.pad[player][d] = v;
}

static void turn(const OPTION *o, int by)
{
    int v = *o->value + by;

    if (idle(o)) return;

    *o->value = v > o->max ? (o->names ? o->min : o->max) : v < o->min ? (o->names ? o->max : o->min) : v;
    changed();
}

void menu_shut(void) { if (open) open_it(0); }           /* a match begins */

/* what is chosen on the left. 1: the menu is closed */
static int choose(void)
{
    int page = list[item].page, row[ROWS];

    if (page == RESUME) { open_it(0); return 1; }
    if (page == RESTART || page == QUIT || page == ARCADE) {
        if (!sure) { sure = 1; return 0; }
        open_it(0);
        if (page == QUIT) exit(0);
        if (page == ARCADE) window_arcade(); else window_again();
        return 1;
    }
    under_controls = CHOOSE_ONE;
    right = rows(row) > 0;
    line = right && row[0] <= TITLE;
    return 0;
}

static void change(int row, int by, int ok)
{
    const OPTION *o = row >= 0 ? &option_table[row] : 0;
    int i;

    if (row == PLAYER && (by || ok)) player = !player;
    else if (row == DEVICE && (by || ok)) options.device[player] = (options.device[player] + (by < 0 ? 4 : 1)) % 5;
    else if (row == LAYOUT && (by || ok)) { int type = port_buttons_type(player); port_buttons_set(player, type == 2 ? by < 0 : !type); }
    else if (row == CHANGE && ok) { under_controls = BUTTONS_PAGE; line = 0; }
    else if (IS_BIND(row)) waiting = ok;
    else if (row == LOOK && ok) {
        if (menu_news_go()) { open_it(0); window_other(); }
    }
    else if (row == TRY && ok) { trying = 1; leaving = 0; }
    else if ((row == HOTKEYS || row == ABOUT) && ok) reading = row;
    else if (row == FACTORY && ok) {
        if (!sure) { sure = 1; return; }
        sure = 0;
        for (i = 0; i < options_count; i++) if (mine(&option_table[i])) *option_table[i].value = option_table[i].def;
        if (list[item].page == CONTROLS && under_controls == CHOOSE_ONE) port_buttons_set(0, 0), port_buttons_set(1, 0);
        changed();
    } else if (row == QUICK && ok) {
        mapping = 1;
        kept_down = 0;
        for (i = 0; i < MAPPED; i++) mapped[i][0] = 0;
    } else if (o && o->kind) waiting = ok;
    else if (o && (by || ok)) turn(o, by ? by : 1);
}

/* the row of the menu under the pointer: 0 to n - 1 on that side, or -1 */
static int under(int x, int y, int side, const int *row, int n)
{
    int i, at;

    if (side ? x < LEFT - 4 || x >= W - 8 : x < 7 || x >= LEFT - 14) return -1;
    for (i = 0, at = TOP; i < n; i++, at += side ? high(n) : ROW) {
        if (!side && gap_before(i)) at += 7;
        if (side && (row[i] == FACTORY)) at += GAP;
        if (y >= at - 3 && y < at - 3 + (side ? high(n) : ROW)) return side && row[i] <= TITLE ? -1 : i;
    }
    return -1;
}

/* the keys that work without the menu */
static int alone(int key)
{
    if (key == KEY_F7) {
        options.boxes = !options.boxes;
        menu_notice("HITBOXES", options.boxes ? "ON" : "OFF");
    }
    if (key == KEY_F4) {
        static int place = 1;
        if (options.meter) place = options.meter;
        options.meter = options.meter ? 0 : place;
        menu_notice("FRAME METER", options.meter ? "ON" : "OFF");
    }
    if (key == KEY_F5 || key == KEY_F8) {
        point_asked = key == KEY_F5 ? POINT_KEEP : POINT_BACK;
        if (paused) step = 1;           /* it is done, and seen, with the next frame */
    }
    if (key == KEY_BACKSPACE) place_ask();
    if (key == KEY_F6 || key == KEY_F9) {
        if (!practice_dummy()) menu_notice("THE DUMMY", "ONLY IN PRACTICE");
        else if (key == KEY_F6) dummy_record();
        else dummy_play();
    }
    if (key == KEY_F10) { paused = !paused; dirty = 1; }
    if (key == KEY_F12) {
        if (paused) step = 1;
        paused = 1;
        dirty = 1;
    }
    if (!paused) return 0;
    if (!step) return 1;
    step = 0;
    return 0;
}

/* the port's pages in the game's main menu (netplay.c) go with the game's own buttons: PAD_A is here what the game takes as yes, circle or CONFIRM BUTTON's cross, wherever it is on
 * each gamepad, and PAD_B the other one */
static unsigned long as_the_game(unsigned long fresh)
{
    unsigned long to = 0, p;
    int i, k;

    for (i = 0; i < 4; i++) if ((p = fresh & window_pad(i))) {
        const int *b;
        k = options.device[1] == i + 1 && options.device[0] != i + 1;
        b = options.pad[k];
        to |= p & (PAD_UP | PAD_DOWN | PAD_LEFT | PAD_RIGHT);
        if (p & b[options.confirm ? DO_B : DO_D]) to |= PAD_A;
        if (p & b[options.confirm ? DO_D : DO_B]) to |= PAD_B;
        if (p & b[DO_START]) to |= PAD_START;
        if (p & b[DO_SELECT]) to |= PAD_BACK;
    }
    return to | (fresh & (PAD_UP | PAD_DOWN | PAD_LEFT | PAD_RIGHT));           /* a direction that repeats */
}

int menu_frame(void)
{
    static int again;
    const LAYER *l = &over[OVER_MENU];
    unsigned long pads = 0, now, fresh;
    int row[ROWS], n, key, up, down, less, more, ok, back, i, toggle;
    const OPTION *o;
    MOUSE m;

    key = window_key();
    window_mouse(&m);
    for (i = 0; i < 4; i++) pads |= window_pad(i);
    now = fresh = pads & ~held;
    if (pads & (PAD_UP | PAD_DOWN | PAD_LEFT | PAD_RIGHT)) {    /* a direction held repeats */
        if (pads != held) again = 0;
        else if (++again > 24 && again % 5 == 0) now |= pads & 15;
    }
    held = pads;
    if (!open && !netplay_on() && news_frame(key_means(key, !options.confirm), now, &m)) return 1;
    toggle = key == KEY_F1 || (options.menu_button == BY_GUIDE && now & PAD_GUIDE);
    if (!open) {
        if (netplay_on() && !toggle) {
            netplay_input(netplay_letters() ? key : key_means(key, !options.confirm), as_the_game(now), m.moved || m.left ? m.x : -1, m.y, m.left, m.right);
            return 0;
        }
        if (key == KEY_ESC && !port_escape_backs() && !port_exit_escape()) menu_notice("F1", "MENU");
        if (toggle ||
            (options.menu_button == BY_BOTH && now & (PAD_START | PAD_BACK) && pads & PAD_START && pads & PAD_BACK)) {
            open_it(1);
            return 1;
        }
        return alone(key);
    }
    if (key || now || m.left || m.right || m.wheel || m.moved) dirty = 1;
    n = rows(row);
    if (waiting) {
        int done = 0;
        int d = IS_BIND(row[line]) ? BIND - row[line] : -1;
        unsigned long p = fresh & window_pad(options.device[player] - 1);

        if (key == KEY_ESC || m.right) waiting = 0;
        else if (d >= 0 && d <= DO_R2 && key && (key < KEY_F1 || key > KEY_F1 + 11)) { bind_key(d, key); done = 1; }
        else if (d < DO_A) {}     /* the gamepad's directions are what they are */
        else for (i = 0; i < buttons_count; i++) if (p & buttons[i].bit) {
            bind_pad(d, buttons[i].bit);
            done = 1;
            break;
        }
        if (done) waiting = 0;
        return 1;
    }
    if (mapping) {
        static int used_key[MAPPED], used[MAPPED];
        unsigned long p = fresh & window_pad(options.device[player] - 1);
        int d = DO_A + mapping - 1, again_it = 0, skip = 0;

        if (key == KEY_ESC || key == KEY_F1 || m.right) { mapping = 0; return 1; }
        if (mapping > MAPPED) {
            dirty = 1;
            if (!mapped_for-- || key || p) mapping = 0;
            return 1;
        }
        if (kept_down) {
            if (window_pad(options.device[player] - 1) & kept_down) {
                if (++kept_for == LONG_ENOUGH) dirty = 1;
                return 1;
            }
            p = kept_down;
            kept_down = 0;
            dirty = 1;
            if (kept_for >= LONG_ENOUGH) {
                if (p == PAD_START) { mapping = 0; return 1; }
                skip = 1;
            }
        } else if (p & (PAD_START | PAD_BACK)) {
            kept_down = p & PAD_START ? PAD_START : PAD_BACK;
            kept_for = 0;
            return 1;
        }
        if (skip || key == KEY_F1 + 1) {        /* it stays as it was, and nobody else takes it now */
            used_key[mapping - 1] = options.key[player][d];
            used[mapping - 1] = options.pad[player][d];
            strcpy(mapped[mapping - 1], "SAME");
        } else if (key && (key < KEY_F1 || key > KEY_F1 + 11)) {
            for (i = 0; i < mapping - 1; i++) again_it |= used_key[i] == key;
            if (again_it) return 1;     /* it is already of one of these */
            bind_key(d, key);
            window_key_name(key, mapped[mapping - 1], sizeof mapped[0]);
            used_key[mapping - 1] = key;
            used[mapping - 1] = 0;
        } else {
            for (i = 0; i < buttons_count && !(p & buttons[i].bit); i++) {}
            if (i == buttons_count) return 1;
            for (d = 0; d < mapping - 1; d++) if (used[d] == buttons[i].bit) return 1;
            bind_pad(DO_A + mapping - 1, buttons[i].bit);
            snprintf(mapped[mapping - 1], sizeof mapped[0], "%s", pads_button(options.device[player] - 1, buttons[i].bit, buttons[i].name));
            used[mapping - 1] = buttons[i].bit;
            used_key[mapping - 1] = 0;
        }
        if (++mapping > MAPPED) mapped_for = 60;
        return 1;
    }
    if (trying) {
        dirty = 1;
        leaving = (window_pressed[0] | window_pressed[1]) & 8 ? leaving + 1 : 0;
        if (leaving > 60 || key == KEY_ESC || key == KEY_F1 || m.right) trying = 0;
        return 1;
    }
    if (reading) {
        key = key_means(key, !options.confirm);
        if (toggle || key == KEY_ESC || key == KEY_ENTER || now & (PAD_A | PAD_B) || m.left || m.right) reading = 0;
        return 1;
    }
    if (toggle) { open_it(0); return paused; }
    key = key_means(key, !options.confirm);
    up = key == KEY_UP || now & PAD_UP || m.wheel > 0;
    down = key == KEY_DOWN || now & PAD_DOWN || m.wheel < 0;
    less = key == KEY_LEFT || now & PAD_LEFT;
    more = key == KEY_RIGHT || now & PAD_RIGHT;
    ok = key == KEY_ENTER || now & PAD_A || (now & PAD_START && !(pads & PAD_BACK));
    back = key == KEY_ESC || now & PAD_B || m.right;
    if (m.moved || m.left) {
        int x = (m.x - l->x) / l->times, y = (m.y - l->y) / l->times, at = under(x, y, 0, row, LIST);
        if (at >= 0) {
            if (at != item) sure = 0;
            if (at != item || right) { item = at; right = under_controls = 0; line = 0; }
            if (m.left) ok = 1;
        } else if ((at = under(x, y, 1, row, n)) >= 0) {
            right = 1;
            line = at;
            if (line != last_line) sure = 0;
            if (m.left) {               /* to the left of the value it goes back */
                if (row[at] >= 0 ? !option_table[row[at]].kind : row[at] == PLAYER || row[at] == DEVICE || row[at] == LAYOUT) { if (x < VALUE && x >= VALUE - 14) less = 1; else more = 1; }
                else ok = 1;
            }
        }
        if (at < 0) sure = 0;
    }
    if (!right) {
        if (up || down) { item = (item + (up ? LIST - 1 : 1)) % LIST; sure = 0; }
        if (back) {
            if (!sure) { open_it(0); return paused; }
            sure = 0;
        } else if ((ok || (more && list[item].page != RESUME && rows(row))) && choose()) return paused;
        return 1;
    }
    if (up || down) {
        sure = 0;
        do line = (line + (up ? n - 1 : 1)) % n; while (row[line] <= TITLE);
    }
    o = row[line] >= 0 ? &option_table[row[line]] : 0;
    if (back || less) sure = 0;
    last_item = item;
    last_line = line;
    if (back || (less && (o ? o->kind : row[line] != PLAYER && row[line] != DEVICE && row[line] != LAYOUT))) {
        if (under_controls) {
            under_controls = CHOOSE_ONE;
            n = rows(row);
            for (line = 0; row[line] != CHANGE; line++) {}
        }
        else right = 0;
    } else if (key == KEY_DELETE && o && o->kind) *o->value = 0;
    else if (key == KEY_DELETE && IS_BIND(row[line])) {
        if (BIND - row[line] <= DO_R2) options.key[player][BIND - row[line]] = 0;
        options.pad[player][BIND - row[line]] = 0;
    }
    else change(row[line], less ? -1 : more ? 1 : 0, ok);
    if (!open) return paused;
    n = rows(row);
    if (line >= n) line = n - 1;
    if (row[line] <= TITLE) line++;
    last_line = line;
    return 1;
}
#endif
