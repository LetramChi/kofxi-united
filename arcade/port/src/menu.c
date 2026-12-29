/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* menu.c - see menu.h. On the left what can be done and the groups of options; on the right the options of
 * the group; below, what the one that is marked does. It is drawn in a layer of its own (over.h), so the
 * game's picture stays as it was behind it. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "system.h"
#include "window.h"
#include "pads.h"
#include "point.h"
#include "replay.h"
#include "options.h"
#include "over.h"
#include "gpu.h"
#include "menu.h"
#include "training.h"
int training_join(void);                /* only.c: the player that is not there comes in; 0: both are */
#include "dummy.h"
#include "place.h"
#include "about.h"
#include "report.h"
#include "united.h"
#include "leave.h"
#include "keys.h"
#include "net.h"
#ifdef KOFXI_UNITED
#define CIRCLE !options.confirm
#else
#define CIRCLE 0
#endif

extern unsigned short g_scene_number;       /* the scene; 0x3..: from the choice of the characters on */

int select_ask(void);                   /* event.c */

/* the left column. page: of the table of options, or one of these */
enum { RESUME = -1, HELP = -2, RESTART = -4, QUIT = -5, OTHER = -7 };
static const struct { const char *name; int page; const char *help; const char *really; } list[] = {
    { "RESUME", RESUME, "BACK TO THE GAME" },
    { "TRAINING", TRAINING, "WHAT IS SEEN OF THE FIGHT, ITS SPEED AND WHO MOVES WHOM" },
    { "GAME", GAME, "CHARACTERS, MATCHES AND TOURNAMENTS" },
    { "ARCADE BOARD", BOARD, "THE ATOMISWAVE'S SETTINGS, AND ITS OWN TEST MENU" },
#ifndef KOFXI_UNITED                    /* there it is in the main menu: ps2/port/src/watch.c */
    { "REPLAYS", REPLAYS, "YOUR LAST FIGHTS, TO SEE THEM AGAIN" },
#endif
    { "CONTROLS", CONTROLS, "THE KEYBOARD, THE GAMEPADS AND THEIR BUTTONS" },
    { "VIDEO & SOUND", VIDEO, "THE WINDOW, THE PICTURE AND THE VOLUMES" },
#ifdef KOFXI_UNITED
    { "UPDATES", UPDATES, "NEW VERSIONS OF THIS PROGRAM. THE ONE BEFORE IS KEPT" },
#endif
    { "HELP", HELP, "THE HOTKEYS, AND WHO MADE THIS" },
#ifdef KOFXI_UNITED
    { "PS2 VERSION", OTHER, "THE CONSOLE'S, TO ITS MAIN MENU", "GO NOW?" },
#endif
    { "RESTART GAME", RESTART, "AS IF THE BOARD WERE TURNED OFF AND ON", "REALLY RESTART?" },
    { "QUIT GAME", QUIT, "CLOSES THE PROGRAM", "REALLY QUIT?" },
};
#define LIST ((int)(sizeof list / sizeof list[0]))
#ifdef KOFXI_UNITED
#define OTHERS 1
#else
#define OTHERS 0
#endif
/* the program was started with --arcade: there is no other place to go to, and a frontend waits for it to end */
static int hidden(int i)
{
#ifdef KOFXI_UNITED
    return list[i].page == OTHER && united->alone;
#else
    return 0;
#endif
}
static int gap_at(int i) { return i == 1 || list[i].page == CONTROLS || list[i].page == (OTHERS ? OTHER : RESTART); }
static int gap_before(int i) { if (OTHERS && list[i].page == RESTART && hidden(i - 1)) return 1; return !hidden(i) && gap_at(i); }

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
static int sure;                        /* RESTART, QUIT or the factory settings: it was pressed once */
static int last_item, last_line;        /* where the options were left */
static int reading;                     /* a page of text, HOTKEYS or ABOUT */
static int waiting;                     /* for a key or a button */
static int player, under_controls;      /* whose controls are shown; which page of them */
static int mapping, mapped_for;         /* the quick remap: 1 to 7, the button it waits for, A to E, START and COIN; 8: done, and for how many pictures */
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

int menu_is_open(void) { return open || leave_asks(); }

void menu_notice(const char *what, const char *value)
{
    snprintf(notice, sizeof notice, value ? "%s: %s" : "%s", what, value);
    notice_left = 120;
    dirty = 1;
}

/* the rows on the right: of the table, or less than 0. BIND - d: the key and the button of DO_ d. TITLE - i: the title of option i */
enum { PLAYER = -1, FACTORY = -2, QUICK = -3, JOIN = -4, TRY = -5, SELECT = -6, DEVICE = -11, CHANGE = -12, TEST = -13, LAYOUT = -14, STOP_IT = -15, LOOK = -16, HOTKEYS = -7, ABOUT = -8, BIND = -50, TITLE = -100, SEEN = -400 };
#define IS_BIND(r) ((r) <= BIND && (r) > TITLE)
#define IS_TITLE(r) ((r) <= TITLE && (r) > SEEN)
#define IS_REPLAY(r) ((r) <= SEEN)      /* SEEN - i: the i-th fight of the list */
#define MANY 11                         /* of them at once */
static REPLAY replays[400];
static struct { int at, n; } listed[400];                /* a row: that fight, and if n is more than 0, the n of its set: all those that follow it. In a set, from the first one */
static struct { unsigned long set[2]; int number; } inside;             /* the set that is open; number 0: none */
static int on_disk, replay_count, replay_from, seen_one;         /* the first one on the screen; the last one that was looked at */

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
        for (i = 0; i < DO_COUNT; i++) if (i != DO_TAPE) row[n++] = BIND - i;            /* the dummy is of the console's PRACTICE */
        row[n++] = FACTORY;
        return n;
    }
    for (i = 0; i < options_count; i++) if (mine(&table[i]) && !is_device(&table[i])) {
        const int *v = table[i].value;
        if (table[i].title) row[n++] = TITLE - i;
        row[n++] = i;
        if (v == &options.swap) row[n++] = JOIN, row[n++] = SELECT;
    }
    if (page == REPLAYS) {
        if (replay_playing()) row[n++] = STOP_IT;
        for (i = replay_from; i < replay_count && i < replay_from + MANY; i++) row[n++] = SEEN - i;
        return n;
    }
    if (page == UPDATES) { row[n++] = LOOK; return n; }
    if (page == BOARD) row[n++] = TEST;
    row[n++] = FACTORY;
    return n;
}

/* ---- the replays: those of one set online are one row, that opens ---- */
#define SHOWN(r) (&replays[listed[SEEN - (r)].at])
static int of_set(const REPLAY *p, const unsigned long *set, int number) { return number && p->number == number && p->set[0] == set[0] && p->set[1] == set[1]; }

static void find_replays(void)
{
    int n = on_disk = replay_list(replays, sizeof replays / sizeof replays[0]), i, k;

    for (;;) {
        replay_count = 0;
        if (inside.number) { for (i = n - 1; i >= 0; i--) if (of_set(&replays[i], inside.set, inside.number)) listed[replay_count].at = i, listed[replay_count++].n = 0; }
        else for (i = 0; i < n; i++) {
            for (k = 0; k < i && !of_set(&replays[i], replays[k].set, replays[k].number); k++) {}
            if (k < i) continue;                        /* it is in the row of its set */
            for (k = i, listed[replay_count].n = 0; k < n; k++) listed[replay_count].n += of_set(&replays[k], replays[i].set, replays[i].number);
            listed[replay_count++].at = i;
        }
        if (replay_count || !inside.number) break;
        inside.number = 0;                              /* its last one has been deleted */
    }
    if (replay_from > replay_count - MANY) replay_from = replay_count > MANY ? replay_count - MANY : 0;
}

static void go_in(const REPLAY *p)              /* to its set; 0: out of it */
{
    int i = 0, row[ROWS], n;
    REPLAY was = replays[0];

    if (!p && replay_count) was = replays[listed[0].at];
    inside.number = p ? p->number : 0;
    if (p) inside.set[0] = p->set[0], inside.set[1] = p->set[1];
    replay_from = sure = 0;
    find_replays();
    if (!p) for (i = 0; i < replay_count; i++) if (of_set(&was, replays[listed[i].at].set, replays[listed[i].at].number)) { replay_from = i >= MANY ? i - MANY + 1 : 0; break; }
    n = rows(row);
    for (line = 0; line < n - 1 && !(IS_REPLAY(row[line]) && (p || SEEN - row[line] == i)); line++) {}
    last_line = line;
    dirty = 1;
}

/* how it was: 3 - 2 */
static void score_of(const REPLAY *p, int won[2])
{
    int i;
    won[0] = won[1] = 0;
    for (i = 0; i < on_disk; i++) if (of_set(&replays[i], p->set, p->number) && replays[i].winner >= 0) won[replays[i].winner & 1]++;
}

/* why an option does nothing now; 0: it does */
static const char *idle(const OPTION *o)
{
    if (options.event) {
        if (o->value == &options.free_play || o->value == &options.vs_mode) return "ALWAYS ON IN THE EVENT MODE";
    }
    if (o->value == &options.sprites && !options.filter) return "WITH FILTER OFF, NOTHING IS SMOOTHED";
    if (o->value == &options.swap && training_people() == 1) return "THE OTHER SIDE IS THE COMPUTER'S. IT HAS TO JOIN FIRST";
    return 0;
}

/* ---- drawing ---- */
static void read_it(LAYER *l)
{
    static const char *const keys[][2] = {
        { "F1", "THIS MENU" }, { "F2, F3", "THE BOARD'S TEST AND SERVICE" }, { "F4", "FRAME METER" }, { "F5", "KEEPS THE TRAINING POINT" },
        { "F7", "HITBOXES" }, { "F8", "BACK TO THE TRAINING POINT" },
        { "F10", "PAUSE, WITHOUT THE MENU" }, { "F11", "FULL SCREEN. ALT + ENTER TOO" }, { "F12", "ONE FRAME, AND PAUSE" },
        { "BACKSPACE", "START POSITIONS. HOLDING LEFT OR" }, { "", "RIGHT: THAT CORNER" }, { "ENTER", "START TOO, IF NOBODY USES IT" }, { 0, 0 } };
    int y = TOP;

    if (reading == HOTKEYS) {
        int i;
        for (i = 0; keys[i][0]; i++, y += 15) {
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

/* the panel of player p: the lever, and the buttons where they are on the gamepad (or the keyboard), if they are the five of always; if not, as
 * the arcade's, and so while they are being chosen. r: of a button; how: 2 hot, 1 done, 0 nothing, for each */
static void panel(LAYER *l, int p, int x, int y, int r, int dx, int dy, const int *how, const char (*under_it)[16])
{
    typedef struct { int x, y; char name[2]; } PLACE;
    static const PLACE official[5] = { { 0, 0, "A" }, { 0, 1, "B" }, { 1, 0, "C" }, { 1, 1, "D" }, { 2, 0, "E" } };
    PLACE at[5];
    int place, five = !mapping;

    memcpy(at, official, sizeof at);
    for (int b = 0; b < 5 && five; b++) {
        if ((place = buttons_place(p, b)) < 0) { five = 0; break; }
        at[b].x = official[place].x, at[b].y = official[place].y;
    }
    if (!five) memcpy(at, official, sizeof at);
    int k, step = 2 * r + 6, big = r > 15 ? 2 : 1;

    disc(l, x + r + 6, y + r + 8, r + 6, 0xFF2A2C34UL);
    disc(l, x + r + 6 + dx * r / 2, y + r + 8 + dy * r / 2, r / 2, dx || dy ? C_ORANGE : C_GREY);
    for (k = 0; k < 5; k++) {
        int cx = x + 3 * r + 18 + at[k].x * step + r, cy = y + r + at[k].y * (step + (under_it ? 12 : 0));
        disc(l, cx, cy, r, how[k] == 2 ? C_ORANGE : how[k] ? 0xFF3FA05AUL : 0xFF2A2C34UL);
        over_write(l, cx - 3 * big + 1, cy - 4 * big + 1, big, at[k].name, how[k] ? 0xFF101010UL : C_GREY);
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
    static const unsigned long bits[5] = { 0x10, 0x80, 0x20, 0x100, 0x40 };    /* A to E */
    int i, k, x, y;

    for (i = 0; i < 2; i++) {
        unsigned long b = window_pressed[i], p = window_pad(options.device[i] - 1);
        int at, how[5];
        char s[24];

        for (k = 0; k < 5; k++) how[k] = b & bits[k] ? 2 : 0;
        x = LEFT + 2 + i * 152; y = TOP + 4;
        over_write(l, x, y, 2, i ? "2P" : "1P", i ? 0xFF5088FFUL : 0xFFFF4060UL);
        device_name(i, s, sizeof s);
        over_write(l, x, y + 20, 1, s, C_GREY);
        y += 38;
        panel(l, i, x, y, 12, !!(b & 8) - !!(b & 4), !!(b & 2) - !!(b & 1), how, 0);
        y += 66;
        small(l, x, y, "START", b & 0x8000 ? 2 : 0);
        small(l, x + 46, y, "COIN", b & 0x10000 ? 2 : 0);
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
static const char *const moves[] = { "UP", "DOWN", "LEFT", "RIGHT", "A: LIGHT PUNCH", "B: LIGHT KICK", "C: STRONG PUNCH", "D: STRONG KICK", "E: SPECIAL ATTACK", "START", "COIN",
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
    panel(l, player, LEFT + 14, TOP + 46, 22, 0, 0, how, (const char (*)[16])mapped);
    small(l, LEFT + 14, TOP + 170, "START", how[5]);
    over_write(l, LEFT + 60, TOP + 173, 1, mapped[5], C_WHITE);
    small(l, LEFT + 134, TOP + 170, "COIN", how[6]);
    over_write(l, LEFT + 174, TOP + 173, 1, mapped[6], C_WHITE);
}

static void menu(LAYER *l)
{
    static const unsigned long back = 0xEC0E0F13UL, rule = 0xFF34363EUL;
    int i, y, row[ROWS], n = rows(row);
    const char *news = "", *news_help = "";
    const char *help = sure && !right && list[item].page == OTHER && (g_scene_number & 0xFF00) == 0x300 ? "THIS GAME WILL END" : list[item].help;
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
        if (hidden(i)) { y -= ROW; continue; }
        const char *name = here && sure && !right ? list[i].really : list[i].name;
        if (gap_before(i)) { over_box(l, 12, y, LEFT - 32, 1, rule); y += 7; }
        if (here) over_box(l, 7, y - 3, LEFT - 22, ROW, right ? 0xFF3A2A18UL : C_ORANGE);
        over_write(l, 13, y, 1, name, here ? right ? C_ORANGE : 0xFF101010UL : C_GREY);
    }
    if (reading) read_it(l);
    if (trying) { try_them(l); help = "THE LEVER AND THE BUTTONS, AS THE FIGHT GETS THEM"; }
    if (mapping) quick_remap(l);
    for (i = 0, y = TOP; i < n && !trying && !reading && !mapping; i++, y += ROW) {
        int here = right && i == line;
        const OPTION *o = row[i] >= 0 ? &table[row[i]] : 0;
        unsigned long c = here ? C_WHITE : C_GREY;

        if (IS_TITLE(row[i])) {
            const char *title = table[TITLE - row[i]].title;
            over_write(l, LEFT + 2, y, 1, title, C_ORANGE);
            over_box(l, LEFT + 8 + 6 * (int)strlen(title), y + 3, W - LEFT - 20 - 6 * (int)strlen(title), 1, rule);
            continue;
        }
        if (row[i] == FACTORY || row[i] == TEST) y += GAP;
        if (IS_REPLAY(row[i]) && row[i] == SEEN - replay_from) {
            const char *what = inside.number ? "THE FIGHTS OF THE SET" : "THE LAST FIGHTS";
            snprintf(s, sizeof s, replay_count > MANY ? "%s, %d TO %d OF %d" : "%s", what, replay_from + 1, replay_from + n - i, replay_count);
            y += GAP;
            over_write(l, LEFT + 2, y, 1, s, C_ORANGE);
            y += ROW;
        }
        if (here) {
            over_box(l, LEFT - 4, y - 3, W - LEFT - 4, ROW, 0xFF3A2A18UL);
            over_box(l, LEFT - 4, y - 3, 2, ROW, C_ORANGE);
        }
        s[0] = 0;
        if (o) options_say(o, s, sizeof s);
        if (o && o->value == &options.ps2 && !port_ps2_there()) strcpy(s, "ADD THEM...");
        else if (o && o->value == &options.ps2 && options.ps2 != port_ps2()) strcat(s, " (RESTART)");
        if (o && idle(o)) { strcpy(s, options.event && (o->value == &options.free_play || o->value == &options.vs_mode) ? "ON" : "-----"); if (!here) c = C_DIM; }
        if (row[i] == PLAYER) strcpy(s, player ? "2" : "1");
        if (row[i] == DEVICE) { device_name(player, s, sizeof s); s[17] = 0; }
        if (row[i] == LAYOUT) { static const char *const types[] = { "TYPE A", "TYPE B", "CUSTOM" }; strcpy(s, types[buttons_type(player)]); }
#ifdef KOFXI_UNITED
        if (row[i] == LOOK) {
            news = united->news(s, sizeof s, &news_help), dirty = 1;         /* it changes by itself */
            if (net_on()) strcpy(s, "-----"), news_help = "NOT ONLINE";
        }
#endif
        if (o && o->kind == 'P' && *o->value) {
            const char *name = pads_button(options.device[player] - 1, *o->value, 0);
            if (name) strcpy(s, name);
        }
        if (IS_REPLAY(row[i])) {
            const REPLAY *p = SHOWN(row[i]);
            time_t when = (time_t)p->when;
            struct tm *t = localtime(&when);
            if (t) strftime(s, sizeof s, "%Y-%m-%d %H:%M", t);
            over_write(l, LEFT + 2, y, 1, s, c);
            if (p->number) {            /* online */
                int won[2], many = listed[SEEN - row[i]].n;
                const char *a = p->name[0][0] ? p->name[0] : "1P", *b = p->name[1][0] ? p->name[1] : "2P";
                score_of(p, won);
                if (here && sure) snprintf(s, sizeof s, sure == 2 ? "DELETE?" : "SEE IT?");
                else {                  /* in the letters there are up to the edge */
                    int room = (W - 12 - LEFT - 110) / 6, each = (room - 7) / 2;
                    if (many) snprintf(s, sizeof s, "%.*s %d-%d %.*s", each, a, won[0], won[1], each, b);
                    else snprintf(s, sizeof s, p->winner < 0 ? "%d: %.*s" : "%d: %.*s WINS", p->match, room - 16, p->winner < 0 ? "NOBODY WINS" : p->winner ? b : a);
                }
                over_write(l, LEFT + 110, y, 1, s, here && sure ? C_GOLD : c);
                if (!many) {
                    snprintf(s, sizeof s, "%lu:%02lu", p->frames / 3600, p->frames / 60 % 60);
                    over_write(l, W - 12 - 6 * (int)strlen(s), y, 1, s, c);
                }
                goto wrote;
            }
            over_write(l, LEFT + 110, y, 1, p->winner < 0 ? "NOBODY WINS" : p->people != 3 && !(p->people >> p->winner & 1) ? "THE CPU WINS" : p->winner ? "2P WINS" : "1P WINS", c);
            snprintf(s, sizeof s, "%lu:%02lu", p->frames / 3600, p->frames / 60 % 60);
            over_write(l, LEFT + 200, y, 1, s, c);
            if (here && sure) over_write(l, LEFT + 236, y, 1, sure == 2 ? "DELETE?" : "SEE IT?", C_GOLD);
        wrote:;
        } else if (row[i] == PLAYER && under_controls == BUTTONS_PAGE) {         /* and the name of each column */
            const int *d = &options.device[player];
            over_write(l, LEFT + 2, y, 1, "PLAYER", c);
            over_write(l, LEFT + 60, y, 1, player ? "2" : "1", c);
            if (here) { over_write(l, LEFT + 50, y, 1, "<", C_ORANGE); over_write(l, LEFT + 70, y, 1, ">", C_ORANGE); }
            over_write(l, KEY_AT, y, 1, "KEYBOARD", C_ORANGE);
            snprintf(s, sizeof s, *d ? "GAMEPAD %d" : "NO GAMEPAD", *d);
            over_write(l, PAD_AT, y, 1, s, C_ORANGE);
        } else if (IS_BIND(row[i])) {
            static const char *const always[] = { "F5, F8", "F6, F9", "BACKSPACE" };
            int d = BIND - row[i], v = options.pad[player][d];
            const char *name = "-";
            over_write(l, LEFT + 2, y, 1, moves[d], c);
            if (here && waiting) over_write(l, KEY_AT, y, 1, d > DO_COIN ? "PRESS A BUTTON" : "PRESS A KEY OR A BUTTON", C_GOLD);
            else {
                strcpy(s, "-");
                if (options.key[player][d]) window_key_name(options.key[player][d], s, sizeof s);
                if (d > DO_COIN) strcpy(s, always[d - DO_POINT]);
                over_write(l, KEY_AT, y, 1, s, d > DO_COIN ? C_DIM : c);
                for (int k = 0; k < buttons_count; k++) if (buttons[k].bit == v) name = pads_button(options.device[player] - 1, v, buttons[k].name);
                over_write(l, PAD_AT, y, 1, d < DO_A ? "D-PAD, STICK" : name, d < DO_A || !options.device[player] ? C_DIM : c);
            }
        } else {
            over_write(l, LEFT + 2, y, 1, o ? o->label : row[i] == PLAYER ? "PLAYER" : row[i] == DEVICE ? "DEVICE" : row[i] == LAYOUT ? "BUTTON LAYOUT" : row[i] == CHANGE ? "CHANGE BUTTONS..." : row[i] == TEST ? "TEST MENU" : row[i] == LOOK ? news : row[i] == STOP_IT ? "STOP THE REPLAY" : row[i] == JOIN ? "THE OTHER PLAYER JOINS" : row[i] == SELECT ? "CHARACTER SELECT" :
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
        help = o ? o->help : row[i] == FACTORY ? (sure ? "ENTER AGAIN TO DO IT" : list[item].page == CONTROLS && !under_controls ? "BOTH PLAYERS, AS IT CAME. NOT THE BUTTONS: THEY HAVE THEIR OWN" : "EVERYTHING HERE, AS IT CAME") : row[i] == QUICK ? "PRESS THE BUTTONS IN ORDER: A TO E, START AND COIN" :
               row[i] == JOIN ? "PUTS A CREDIT AND PRESSES THE OTHER SIDE'S START" : row[i] == SELECT ? "LEAVES THE FIGHT, TO CHOOSE THE CHARACTERS AGAIN" :
               row[i] == TRY ? "SEE WHAT EACH ONE SENDS TO THE GAME" : row[i] == HOTKEYS ? "WHAT EACH KEY DOES" : row[i] == ABOUT ? "WHO MADE THIS" : row[i] == PLAYER ? "WHOSE CONTROLS ARE HERE" : row[i] == LAYOUT ? buttons_type(player) == 2 ? "AS IT IS IN CHANGE BUTTONS. LEFT OR RIGHT: TYPE A OR B" : "A: A C E OVER B D, OFFICIAL. B: A B E OVER C D" : row[i] == DEVICE ? (!options.device[player] ? "ONLY THE KEYBOARD" : pads_name(options.device[player] - 1) ? "THE KEYBOARD WORKS TOO" : "IT IS NOT PLUGGED IN. THE KEYBOARD WORKS TOO") :
               row[i] == CHANGE ? "EACH KEY AND EACH BUTTON OF THIS PLAYER" : row[i] == TEST ? "THE GAME'S OWN (F2): COINS, LANGUAGE AND THE REST. LEAVES THE FIGHT" :
               row[i] == STOP_IT ? "THE GAME STARTS AGAIN" : row[i] == LOOK ? news_help :
               IS_BIND(row[i]) ? BIND - row[i] > DO_COIN ? "OF THE GAMEPAD, FOR TRAINING. THE KEYS ARE ALWAYS THOSE" : "A KEY OR A BUTTON OF ITS GAMEPAD: EACH GOES TO ITS PLACE" : "";
        if (IS_REPLAY(row[i])) {
            static char teams[80];
            const REPLAY *p = SHOWN(row[i]);
            int many = listed[SEEN - row[i]].n;
            if (many && p->first_to) snprintf(teams, sizeof teams, "ONLINE, SET %d, FT%d. FIGHTS: %d", p->number, p->first_to, many);
            else if (many) snprintf(teams, sizeof teams, "ONLINE. FIGHTS: %d", many);
            else snprintf(teams, sizeof teams, "%s, %s, %s  V  %s, %s, %s", over_name(p->who[0][0]), over_name(p->who[0][1]), over_name(p->who[0][2]),
                     over_name(p->who[1][0]), over_name(p->who[1][1]), over_name(p->who[1][2]));
            help = sure == 2 ? many ? "DELETE AGAIN: ALL ITS FIGHTS ARE GONE" : "DELETE AGAIN: IT IS GONE" : sure ? "ENTER AGAIN: THE GAME THERE IS NOW IS LEFT" : teams;
        }
        if (row[i] == PLAYER && under_controls && pads_name(options.device[player] - 1)) help = pads_name(options.device[player] - 1);
        if (o && o->value == &options.renderer) help = gpu_name() ? gpu_name() : "SOFTWARE: THE PROCESSOR DRAWS THE GAME";
        else if (o && !gpu_name() && (o->value == &options.resolution || o->value == &options.present))
            help = "ONLY WITH A GRAPHICS CARD: THE PROCESSOR DRAWS NOW";
        else if (o && !options.wide && (o->value == &options.art || (o->value == &options.inputs && options.inputs == 1)))
            help = "ONLY SEEN WITH VIDEO & SOUND, WINDOW SHAPE: 16:9";
    }
    if (right && row[line] >= 0 && table[row[line]].value == &options.ps2)
        help = port_ps2_there() ? options.ps2 != port_ps2() ? "CHANGES WITH RESTART GAME" : "MAI, ROBERT, MR. BIG, GEESE, HOTARU, TUNG AND EX KYO" : "FROM YOUR .ISO OF THE PS2 GAME (JAPAN). THE GAME STARTS AGAIN";
    if (right && row[line] >= 0 && idle(&table[row[line]])) help = idle(&table[row[line]]);
    if (waiting) help = "ESC: LEAVE IT AS IT WAS";
    if (mapping) help = mapping > MAPPED ? "TEST CONTROLLER SHOWS HOW IT WAS LEFT" : "ON THE GAMEPAD OR THE KEYBOARD";
    if (help) {
        snprintf(s, (W - 24) / 6 + 1, "%s", help);
        over_write(l, 12, H - 26, 1, s, C_WHITE);
    }
    over_write(l, 12, H - 13, 1, reading ? "ESC: BACK" : trying ? "HOLD START, OR ESC: BACK" : mapping > MAPPED ? "ANY BUTTON: BACK" : mapping ? "HOLD START, OR ESC: STOP   HOLD BACK, OR F2: SKIP IT" : !right ? "UP/DOWN: MOVE   ENTER: CHOOSE   ESC: BACK TO THE GAME" :
               IS_BIND(row[line]) || (row[line] >= 0 && table[row[line]].kind) ? "ENTER: CHANGE   DELETE: NONE   ESC: BACK" :
               IS_REPLAY(row[line]) ? listed[SEEN - row[line]].n ? "ENTER: ITS FIGHTS   DELETE: DELETE THEM ALL   ESC: BACK" : "ENTER: SEE IT   DELETE: DELETE IT   ESC: BACK" :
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
    if (open) {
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
static void changed(void) { window_apply(); board_apply(); }

static void open_it(int yes)
{
    open = yes;
    dirty = 1;
    sure = waiting = mapping = trying = reading = 0;
    if (yes) find_replays();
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
    if (idle(o)) return;
    if (o->value == &options.ps2 && !port_ps2_there()) {        /* a window to choose the disc's image, and the game starts again */
        open_it(0);
        if (guest_add()) board_again();
        return;
    }
    int v = *o->value + by;

    *o->value = v > o->max ? (o->names ? o->min : o->max) : v < o->min ? (o->names ? o->max : o->min) : v;
    changed();
}

/* what is chosen on the left. 1: the menu is closed */
static int choose(void)
{
    int page = list[item].page, row[ROWS];

    if (page == RESUME) { open_it(0); return 1; }
    if (page == RESTART || page == QUIT || page == OTHER) {
        if (!sure) { sure = 1; return 0; }
        open_it(0);
        if (page == QUIT) exit(0);
#ifdef KOFXI_UNITED
        if (page == OTHER) { united_leave(); return 1; }
#endif
        board_again();
        return 1;
    }
    under_controls = CHOOSE_ONE;
    right = rows(row) > 0;
    line = right && IS_TITLE(row[0]);
    return 0;
}

static void change(int row, int by, int ok)
{
    const OPTION *o = row >= 0 ? &table[row] : 0;
    int i;

    if (row == PLAYER && (by || ok)) player = !player;
    else if (row == DEVICE && (by || ok)) options.device[player] = (options.device[player] + (by < 0 ? 4 : 1)) % 5, buttons_changed(0);
    else if (row == LAYOUT && (by || ok)) { int type = buttons_type(player); buttons_set(player, type == 2 ? by < 0 : !type); }
    else if (row == CHANGE && ok) { under_controls = BUTTONS_PAGE; line = 0; }
    else if (row == TEST && ok) {
        open_it(0);
        if (!board_testing()) board_test();
    }
#ifdef KOFXI_UNITED
    else if (row == LOOK && ok) {
        if (!net_on() && united->news_go()) open_it(0), united_new();
    }
#endif
    else if (IS_BIND(row)) waiting = ok;
    else if (row == TRY && ok) { trying = 1; leaving = 0; }
    else if (row == JOIN && ok) {
        int comes = training_join();
        open_it(0);
        if (!comes) menu_notice("BOTH PLAYERS ARE ALREADY IN", 0);
    } else if (row == SELECT && ok) {
        open_it(0);
        if (!select_ask()) menu_notice("CHARACTER SELECT", options.event ? "NOT IN THE EVENT MODE" : "ONLY IN A FIGHT");
    } else if ((row == HOTKEYS || row == ABOUT) && ok) reading = row;
    else if (row == STOP_IT && ok) {
        open_it(0);
        replay_stop();
        board_again();
    } else if (IS_REPLAY(row) && ok) {
        char path[60];
        if (listed[SEEN - row].n) { go_in(SHOWN(row)); return; }
        if (sure != 1) { sure = 1; return; }
        seen_one = SEEN - row;
        snprintf(path, sizeof path, "replays/%s", SHOWN(row)->file);
        open_it(0);
        if (!replay_open(path)) menu_notice("REPLAY", replay_wrong());
        else board_again();
    }
    else if (row == FACTORY && ok) {
        if (!sure) { sure = 1; return; }
        sure = 0;
        for (i = 0; i < options_count; i++) if (mine(&table[i])) *table[i].value = table[i].def;
        if (under_controls == CHOOSE_ONE) buttons_changed(0);
        if (list[item].page == CONTROLS && under_controls == CHOOSE_ONE) buttons_set(0, 0), buttons_set(1, 0);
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
    for (i = 0, at = TOP; i < n; i++, at += ROW) {
        if (!side && hidden(i)) { at -= ROW; continue; }
        if (!side && gap_before(i)) at += 7;
        if (side && (row[i] == FACTORY || row[i] == TEST)) at += GAP;
        if (side && row[i] == SEEN - replay_from) at += GAP + ROW;
        if (y >= at - 3 && y < at - 3 + ROW) return side && IS_TITLE(row[i]) ? -1 : i;
    }
    return -1;
}

/* the keys that work without the menu */
static int alone(int key)
{
    if (replay_playing() && (key == KEY_F5 || key == KEY_F8 || key == KEY_BACKSPACE)) {
        menu_notice("NOT IN A REPLAY", 0);
        key = 0;
    }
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
        if (options.event) menu_notice("TRAINING POINT", "NOT IN THE EVENT MODE");
        else if (key == KEY_F5) menu_notice("TRAINING POINT", point_keep() ? "KEPT" : "ONLY IN A FIGHT");
        else if (!point_back()) menu_notice("TRAINING POINT", "NONE YET. F5 KEEPS ONE");
        else if (paused) step = 1;      /* to see it */
    }
    if (key == KEY_BACKSPACE) place_ask();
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

/* a replay has ended: the list again, over what the board does when it starts */
void menu_replays(void)
{
    for (last_item = 0; list[last_item].page != REPLAYS; last_item++) {}
    last_line = 1;                      /* on the one that was seen: who still holds right to go fast changes nothing */
    open_it(1);
    if (seen_one < replay_count) {
        int row[ROWS], n;
        if (inside.number && seen_one < replay_count - 1) seen_one++;        /* the next one of the set */
        if (seen_one < replay_from || seen_one >= replay_from + MANY) replay_from = seen_one > replay_count - MANY ? replay_count > MANY ? replay_count - MANY : 0 : seen_one;
        n = rows(row);
        for (line = 0; line < n - 1 && row[line] != SEEN - seen_one; line++) {}
        last_line = line;
    } else if (!replay_count) line = last_line = 0;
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
    toggle = key == KEY_F1 || (options.menu_button == BY_GUIDE && now & PAD_GUIDE);
    if (!open) {
        if (!toggle) switch (leave_frame(key, now)) {
        case LEAVE_WAITS: return 1;
        case LEAVE_PLAYS: window_passes = 1; return 0;
#ifdef KOFXI_UNITED
        case LEAVE_GOES: united_leave(); return 1;
#endif
        }
        if (key == KEY_ESC && !leave_here()) menu_notice("F1", "MENU");
        if (toggle) leave_no();
        if (toggle ||
            (options.menu_button == BY_BOTH && now & (PAD_START | PAD_BACK) && pads & PAD_START && pads & PAD_BACK)) {
            open_it(1);
            return 1;
        }
        return alone(key);
    }
    if (key || now || m.left || m.right || m.wheel || m.moved) dirty = 1;
    n = rows(row);
    if (!mapping) buttons_changed(1);       /* what was done by hand may be of another type */
    if (waiting) {
        int done = 0;
        int d = IS_BIND(row[line]) ? BIND - row[line] : -1;
        unsigned long p = fresh & window_pad(options.device[player] - 1);

        if (key == KEY_ESC || m.right) waiting = 0;
        else if (d >= 0 && d <= DO_COIN && key && (key < KEY_F1 || key > KEY_F1 + 11)) { bind_key(d, key); done = 1; }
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
        leaving = (window_pressed[0] | window_pressed[1]) & 0x8000 ? leaving + 1 : 0;
        if (leaving > 60 || key == KEY_ESC || key == KEY_F1 || m.right) trying = 0;
        return 1;
    }
    if (reading) {
        key = key_means(key, CIRCLE);
        if (toggle || key == KEY_ESC || key == KEY_ENTER || now & (PAD_A | PAD_B) || m.left || m.right) reading = 0;
        return 1;
    }
    if (toggle) { open_it(0); return paused; }
    key = key_means(key, CIRCLE);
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
            if (at != item || right) { if (inside.number) inside.number = 0, find_replays(); item = at; right = under_controls = 0; line = 0; }
            if (m.left) ok = 1;
        } else if ((at = under(x, y, 1, row, n)) >= 0) {
            right = 1;
            line = at;
            if (line != last_line) sure = 0;
            if (m.left) {               /* to the left of the value it goes back */
                if (row[at] >= 0 ? !table[row[at]].kind : row[at] == PLAYER || row[at] == DEVICE || row[at] == LAYOUT) { if (x < VALUE && x >= VALUE - 14) less = 1; else more = 1; }
                else ok = 1;
            }
        }
        if (at < 0) sure = 0;
    }
    if (!right) {
        if (up || down) { do item = (item + (up ? LIST - 1 : 1)) % LIST; while (hidden(item)); sure = 0; }
        if (back) {
            if (!sure) { open_it(0); return paused; }
            sure = 0;
        } else if ((ok || (more && list[item].page != RESUME && rows(row))) && choose()) return paused;
        return 1;
    }
    if (up || down) {
        sure = 0;
        if (down && IS_REPLAY(row[line]) && line == n - 1 && SEEN - row[line] < replay_count - 1) replay_from++;
        else if (up && replay_from && row[line] == SEEN - replay_from) replay_from--;
        else {
            do line = (line + (up ? n - 1 : 1)) % n; while (IS_TITLE(row[line]));
            if (up && IS_REPLAY(row[line]) && line == n - 1 && replay_count > MANY) replay_from = replay_count - MANY;
            if (down && !line) replay_from = 0;
        }
        n = rows(row);
    }
    o = row[line] >= 0 ? &table[row[line]] : 0;
    if (back || less) sure = 0;
    last_item = item;
    last_line = line;
    if (back || (less && (o ? o->kind : row[line] != PLAYER && row[line] != DEVICE && row[line] != LAYOUT))) {
        if (inside.number && list[item].page == REPLAYS) { go_in(0); return 1; }
        if (under_controls) {
            under_controls = CHOOSE_ONE;
            n = rows(row);
            for (line = 0; row[line] != CHANGE; line++) {}
        }
        else right = 0;
    } else if (key == KEY_DELETE && o && o->kind) *o->value = 0;
    else if (key == KEY_DELETE && IS_BIND(row[line])) {
        if (BIND - row[line] <= DO_COIN) options.key[player][BIND - row[line]] = 0;
        options.pad[player][BIND - row[line]] = 0;
    }
    else if (key == KEY_DELETE && IS_REPLAY(row[line])) {
        if (sure != 2) sure = 2;
        else {
            char path[60];
            const REPLAY *p = SHOWN(row[line]);
            int all = listed[SEEN - row[line]].n;
            for (i = 0; i < on_disk; i++) {
                if (all ? !of_set(&replays[i], p->set, p->number) : p != &replays[i]) continue;
                snprintf(path, sizeof path, "replays/%s", replays[i].file);
                remove(path);
            }
            sure = 0;
            find_replays();
        }
        dirty = 1;
    }
    else change(row[line], less ? -1 : more ? 1 : 0, ok);
    if (!open) return paused;
    n = rows(row);
    if (line >= n) line = n - 1;
    if (IS_TITLE(row[line])) line++;
    last_line = line;
    return 1;
}
