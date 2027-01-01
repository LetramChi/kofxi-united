/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* menu.c - see menu.h. On the left what can be done and the groups of options; on the right the options of the group; below, what the one that is marked does. It is drawn in a
 * layer of its own (over.h), so the game's picture stays as it was behind it. It is compiled once for each version: menu_own.c has what is only of one */
#include "options.h"
#include "graphics.h"
#if defined _WIN32 || defined WITH_SDL || defined OF_ARCADE || defined MENU_BENCH
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "window.h"
#include "pads.h"
#include "shots.h"
#include "over.h"
#include "menu.h"
#include "menu_own.h"
#include "training.h"
#include "dummy.h"
#include "place.h"
#include "keys.h"
#include "about.h"

#ifdef ARCADE_ALONE
#define CIRCLE 0
#else
#define CIRCLE !options.confirm
#endif

/* the left column. page: of the table of options, or one of these */
enum { RESUME = -1, HELP = -2, RESTART = -4, QUIT = -5, OTHER = -7 };
static const struct { const char *name; int page; const char *help; const char *really; } list[] = {
    { "RESUME", RESUME, "BACK TO THE GAME" },
    { "TRAINING", TRAINING, EACH("WHAT IS SEEN OF THE FIGHT, ITS SPEED AND WHO MOVES WHOM", "WHAT IS SEEN OF THE FIGHT. THE DUMMY, LIFE AND GAUGES ARE IN PRACTICE") },
    { "GAME", GAME, EACH("CHARACTERS, MATCHES AND TOURNAMENTS", "LANGUAGE, CHARACTERS AND MATCHES") },
#ifdef OF_ARCADE
    { "ARCADE BOARD", BOARD, "THE ATOMISWAVE'S SETTINGS, AND ITS OWN TEST MENU" },
#endif
    { "CONTROLS", CONTROLS, "THE KEYBOARD, THE GAMEPADS AND THEIR BUTTONS" },
    { "VIDEO & SOUND", VIDEO, "THE WINDOW, THE PICTURE AND THE VOLUMES" },
#ifndef ARCADE_ALONE
    { "UPDATES", UPDATES, "NEW VERSIONS OF THIS PROGRAM. THE ONE BEFORE IS KEPT" },
#endif
    { "HELP", HELP, "THE HOTKEYS, AND WHO MADE THIS" },
#ifndef ARCADE_ALONE
    { EACH("PS2 VERSION", "ARCADE VERSION"), OTHER, EACH("THE CONSOLE'S, TO ITS MAIN MENU", "THE ATOMISWAVE'S, FROM ITS INTRO"), "GO NOW?" },
#endif
    { "RESTART GAME", RESTART, EACH("AS IF THE BOARD WERE TURNED OFF AND ON", "AS IF THE CONSOLE WERE TURNED OFF AND ON"), "REALLY RESTART?" },
    { "QUIT GAME", QUIT, "CLOSES THE PROGRAM", "REALLY QUIT?" },
};
#define LIST ((int)(sizeof list / sizeof list[0]))
/* the program was started with --arcade: there is no other place to go to, and a frontend waits for it to end */
static int hidden(int i) { return list[i].page == OTHER && menu_own_alone(); }
#ifdef ARCADE_ALONE
#define OTHER_AT RESTART
#else
#define OTHER_AT OTHER
#endif
static int gap_at(int i) { return i == 1 || list[i].page == CONTROLS || list[i].page == OTHER_AT; }
static int gap_before(int i) { return !hidden(i) && (gap_at(i) || (list[i].page == RESTART && hidden(i - 1))); }

#define W 440
#define H 268                           /* 16 rows on the right: a page with more has to be parted */
#define ROW 12
static int high(int n) { return n > 17 ? 10 : n > 16 ? 11 : ROW; }     /* of a row on the right: the page of the buttons has 18, and VIDEO & SOUND 17 */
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

int menu_is_open(void) { return open || menu_own_waits(); }
void menu_redraw(void) { dirty = 1; }

void menu_notice(const char *what, const char *value)
{
    snprintf(notice, sizeof notice, value ? "%s: %s" : "%s", what, value);
    notice_left = 120;
    dirty = 1;
}

/* the rows on the right: of the table, or less than 0. BIND - d: the key and the button of DO_ d. TITLE - i: the title of option i */
enum { PLAYER = -1, FACTORY = -2, QUICK = -3, TRY = -5, HOTKEYS = -7, ABOUT = -8, DEVICE = -11, CHANGE = -12, LAYOUT = -14, LOOK = -16, GRAPHICS = -18, OWN_ROW = -20, BIND = -50, TITLE = -100 };
#define TURNS(r) ((r) == PLAYER || (r) == DEVICE || (r) == LAYOUT || (r) == GRAPHICS)     /* it has values, and is not of the table */
#define IS_BIND(r) ((r) <= BIND && (r) > TITLE)
#define IS_TITLE(r) ((r) <= TITLE)
#define IS_OWN(r) ((r) <= OWN_ROW && (r) > BIND)        /* OWN_ROW - i: menu_own_rows[i] */
#define APART(r) ((r) == FACTORY || (IS_OWN(r) && !menu_own_rows[OWN_ROW - (r)].after))
/* a row of the buttons: the control that it is now. A to E are the shots, wherever they are, and the three after COIN the other buttons, for what they do */
static int slot_of(int d) { return d >= DO_A && d <= DO_E ? shot_slot(player, d - DO_A) : d >= DO_L1 && d <= DO_R2 ? shot_extra(player, d - DO_L1) : -1; }
static int control(int d) { int k = slot_of(d); return k >= 0 ? shot_slots[k] : d >= DO_A && d <= DO_E ? -1 : d; }
static const char *does_name(int is) { int i; for (i = 0; option_table[i].value != &options.does[0][0]; i++) {} return option_table[i].names[is]; }
static int is_other(int d) { return d >= DO_L1 && d <= DO_R2; }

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

static const char *const graphics_name[] = { "AUTO", "LOW", "HIGH", "CUSTOM" };
static const char *const graphics_help[] = { "AS LARGE AS THE WINDOW ASKS AND THIS PC CAN", "FOR SLOW PCS: 640 X 480, 4:3 AND A LIGHT FILTER", "1920 X 1440 ALWAYS, WHATEVER THE WINDOW", "AS IT IS BELOW. LEFT OR RIGHT: AUTO" };

static int rows(int *row)
{
    int page = list[item].page, i, k, n = 0;

    if (page == HELP) { row[n++] = HOTKEYS; row[n++] = ABOUT; }
    if (page < 0) return n;
    if (page == VIDEO) row[n++] = GRAPHICS;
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
        for (i = 0; i < DO_COUNT; i++) if (EACH(i != DO_TAPE, 1)) row[n++] = BIND - i;     /* the dummy is of the console's PRACTICE */
        row[n++] = FACTORY;
        return n;
    }
    for (i = 0; i < options_count; i++) if (mine(&option_table[i]) && !is_device(&option_table[i])) {
        const int *v = option_table[i].value;
        if (option_table[i].title) row[n++] = TITLE - i;
        row[n++] = i;
        for (k = 0; k < menu_own_count; k++) if (menu_own_rows[k].page == page && menu_own_rows[k].after == v) row[n++] = OWN_ROW - k;
    }
    if (page == UPDATES) { row[n++] = LOOK; return n; }
    for (k = 0; k < menu_own_count; k++) if (menu_own_rows[k].page == page && !menu_own_rows[k].after) row[n++] = OWN_ROW - k;
    row[n++] = FACTORY;
    return n;
}

/* why an option does nothing now; 0: it does. says: what is seen as its value */
static const char *idle_says(const OPTION *o, const char **says)
{
    *says = "-----";
    if (o->value == &options.sprites && !options.filter) return "WITH FILTER OFF, NOTHING IS SMOOTHED";
    if (o->value == &options.swap && training_people() == 1) return EACH("THE OTHER SIDE IS THE COMPUTER'S. IT HAS TO JOIN FIRST", "ONLY WITH TWO PLAYERS");
    return menu_own_idle(o, says);
}
static const char *idle(const OPTION *o) { const char *says; return idle_says(o, &says); }

/* ---- drawing ---- */
static void read_it(LAYER *l)
{
    static const char *const keys[][2] = {
#ifdef OF_ARCADE
        { "F1", "THIS MENU" }, { "F2, F3", "THE BOARD'S TEST AND SERVICE" }, { "F4", "FRAME METER" }, { "F5", "TRAINING POINT: KEEPS THIS MOMENT" }, { "F7", "HITBOXES" }, { "F8", "TRAINING POINT: BACK TO IT" },
#else
        { "F1", "THIS MENU" }, { "F4", "FRAME METER" }, { "F5", "TRAINING POINT: KEEPS THIS MOMENT" }, { "F8", "TRAINING POINT: BACK TO IT" },
        { "F6", "IN PRACTICE: RECORDS, AND ENDS IT" }, { "F7", "HITBOXES" }, { "F9", "IN PRACTICE: PLAYS, AND STOPS" },
#endif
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
        if ((place = shot_slot(p, b)) < 0 || place > 4) { five = 0; break; }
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
    int i, k, x, y;

    for (i = 0; i < 2; i++) {
        unsigned long p = window_pad(options.device[i] - 1);
        unsigned b = shots_new(i);
        int at, how[5];
        char s[24];

        for (k = 0; k < 5; k++) how[k] = b >> k & 1 ? 2 : 0;
        x = LEFT + 2 + i * 152; y = TOP + 4;
        over_write(l, x, y, 2, i ? "2P" : "1P", i ? 0xFF5088FFUL : 0xFFFF4060UL);
        device_name(i, s, sizeof s);
        over_write(l, x, y + 20, 1, s, C_GREY);
        y += 38;
        panel(l, i, x, y, 12, !!(b & GOT_RIGHT) - !!(b & GOT_LEFT), !!(b & GOT_DOWN) - !!(b & GOT_UP), how, 0);
        y += 66;
        small(l, x, y, "START", b & GOT_START ? 2 : 0);
        small(l, x + 46, y, EACH("COIN", "SELECT"), b & GOT_SELECT ? 2 : 0);
        for (k = 0, at = x, y += 16; k < 3; k++) {              /* the other three, for what they do */
            int slot = shot_extra(i, k), wide;
            const char *name = slot < 0 || options.does[i][slot] == DOES_NOTHING ? 0 : options.does[i][slot] == DOES_REPEATS ? "PLAY" : does_name(options.does[i][slot]);
            if (!name) continue;
            wide = 6 * (int)strlen(name) + 10;
            if (at + wide > x + 146) at = x, y += 16;
            small(l, at, y, name, window_slots[i] >> slot & 1 ? 2 : 0);
            at += wide + 4;
        }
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
static const char *const moves[] = { "UP", "DOWN", "LEFT", "RIGHT", "A: LIGHT PUNCH", "B: LIGHT KICK", "C: STRONG PUNCH", "D: STRONG KICK", "E: SPECIAL ATTACK", "START", EACH("COIN", "SELECT"), "", "", "",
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
    small(l, LEFT + 134, TOP + 170, EACH("COIN", "SELECT"), how[6]);
    over_write(l, LEFT + EACH(174, 186), TOP + 173, 1, mapped[6], C_WHITE);
}

static void menu(LAYER *l)
{
    static const unsigned long back = 0xEC0E0F13UL, rule = 0xFF34363EUL;
    int i, y, row[ROWS], n = rows(row);
    const char *news = "", *news_help = "";
    const char *help = sure && !right && list[item].page == OTHER && menu_own_playing() ? "THIS GAME WILL END" : list[item].help;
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
    for (i = 0, y = TOP; i < n && !trying && !reading && !mapping; i++, y += high(n)) {
        int here = right && i == line;
        const OPTION *o = row[i] >= 0 ? &option_table[row[i]] : 0;
        unsigned long c = here ? C_WHITE : C_GREY;

        if (IS_TITLE(row[i])) {
            const char *title = option_table[TITLE - row[i]].title;
            over_write(l, LEFT + 2, y, 1, title, C_ORANGE);
            over_box(l, LEFT + 8 + 6 * (int)strlen(title), y + 3, W - LEFT - 20 - 6 * (int)strlen(title), 1, rule);
            continue;
        }
        if (APART(row[i])) y += GAP;
        if (here) {
            over_box(l, LEFT - 4, y - (high(n) - 6) / 2, W - LEFT - 4, high(n), 0xFF3A2A18UL);
            over_box(l, LEFT - 4, y - (high(n) - 6) / 2, 2, high(n), C_ORANGE);
        }
        s[0] = 0;
        if (o) options_say(o, s, sizeof s);
        if (o) menu_own_says(o, s, sizeof s);
        if (o) { const char *says; if (idle_says(o, &says)) { snprintf(s, sizeof s, "%s", says); if (!here) c = C_DIM; } }
        if (row[i] == PLAYER) strcpy(s, player ? "2" : "1");
        if (row[i] == DEVICE) { device_name(player, s, sizeof s); s[17] = 0; }
        if (row[i] == LAYOUT) { static const char *const types[] = { "TYPE A", "TYPE B", "CUSTOM" }; strcpy(s, types[shot_type(player)]); }
        if (row[i] == GRAPHICS) strcpy(s, graphics_name[graphics_is()]);
        if (row[i] == LOOK) news = menu_own_news(s, sizeof s, &news_help), dirty = 1;           /* it changes by itself */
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
            static const char *const always[] = { "F5, F8", "F6, F9", "BACKSPACE" };
            int d = BIND - row[i], at = control(d), v = at < 0 ? 0 : options.pad[player][at];
            const char *name = "-";
            if (is_other(d)) {
                const char *does = does_name(options.does[player][slot_of(d)]);
                over_write(l, LEFT + 2, y, 1, does, c);
                if (here && !waiting) over_write(l, LEFT + 10 + 6 * (int)strlen(does), y, 1, "< >", C_ORANGE);
            } else over_write(l, LEFT + 2, y, 1, moves[d], c);
            if (here && waiting) over_write(l, KEY_AT, y, 1, d > DO_R2 ? "PRESS A BUTTON" : "PRESS A KEY OR A BUTTON", C_GOLD);
            else {
                strcpy(s, "-");
                if (at >= 0 && options.key[player][at]) window_key_name(options.key[player][at], s, sizeof s);
                if (d > DO_R2) strcpy(s, always[d - DO_POINT]);
                over_write(l, KEY_AT, y, 1, s, d > DO_R2 ? C_DIM : c);
                for (int k = 0; k < buttons_count; k++) if (buttons[k].bit == v) name = pads_button(options.device[player] - 1, v, buttons[k].name);
                over_write(l, PAD_AT, y, 1, d < DO_A ? "D-PAD, STICK" : name, d < DO_A || !options.device[player] ? C_DIM : c);
            }
        } else {
            over_write(l, LEFT + 2, y, 1, o ? o->label : row[i] == PLAYER ? "PLAYER" : row[i] == DEVICE ? "DEVICE" : row[i] == LAYOUT ? "BUTTON LAYOUT" : row[i] == GRAPHICS ? "GRAPHICS" : row[i] == CHANGE ? "CHANGE BUTTONS..." : row[i] == LOOK ? news : IS_OWN(row[i]) ? menu_own_rows[OWN_ROW - row[i]].label :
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
        help = o ? o->help : row[i] == FACTORY ? (sure ? "ENTER AGAIN TO DO IT" : list[item].page == CONTROLS && !under_controls ? "BOTH PLAYERS, AS IT CAME. NOT THE BUTTONS: THEY HAVE THEIR OWN" : "EVERYTHING HERE, AS IT CAME") : row[i] == QUICK ? "PRESS THE BUTTONS IN ORDER: A TO E, START AND " EACH("COIN", "SELECT") :
               IS_OWN(row[i]) ? menu_own_rows[OWN_ROW - row[i]].help :
               row[i] == TRY ? "SEE WHAT EACH ONE SENDS TO THE GAME" : row[i] == HOTKEYS ? "WHAT EACH KEY DOES" : row[i] == ABOUT ? "WHO MADE THIS" : row[i] == PLAYER ? "WHOSE CONTROLS ARE HERE" : row[i] == LAYOUT ? shot_type(player) == 2 ? "AS IT IS IN CHANGE BUTTONS. LEFT OR RIGHT: TYPE A OR B" : "A: A C E OVER B D, OFFICIAL. B: A B E OVER C D" : row[i] == DEVICE ? (!options.device[player] ? "ONLY THE KEYBOARD" : pads_name(options.device[player] - 1) ? "THE KEYBOARD WORKS TOO" : "IT IS NOT PLUGGED IN. THE KEYBOARD WORKS TOO") :
               row[i] == GRAPHICS ? graphics_help[graphics_is()] :
               row[i] == CHANGE ? "EACH KEY AND EACH BUTTON OF THIS PLAYER" : row[i] == LOOK ? news_help :
               IS_BIND(row[i]) ? is_other(BIND - row[i]) ? options.does[player][slot_of(BIND - row[i])] == DOES_REPEATS ? EACH("LEFT OR RIGHT: WHAT IT DOES. THIS ONE IS OF THE PS2 VERSION'S PRACTICE", "LEFT OR RIGHT: WHAT IT DOES. IN PRACTICE IT PLAYS WHAT IS RECORDED") : "LEFT OR RIGHT: WHAT IT DOES. ENTER: WHICH KEY OR BUTTON IT IS" : BIND - row[i] > DO_R2 ? "OF THE GAMEPAD, FOR TRAINING. THE KEYS ARE ALWAYS THOSE" : "A KEY OR A BUTTON OF ITS GAMEPAD: EACH GOES TO ITS PLACE" : "";
        if (row[i] == PLAYER && under_controls && pads_name(options.device[player] - 1)) help = pads_name(options.device[player] - 1);
        if (o && o->value == &options.renderer) help = menu_own_renderer() != options.renderer ? "IT CHANGES AS YOU LEAVE THIS MENU" : menu_own_card() ? menu_own_card() : "SOFTWARE: THE PROCESSOR DRAWS THE GAME";
        else if (o && !menu_own_card() && (o->value == &options.resolution || o->value == &options.present))
            help = "ONLY WITH A GRAPHICS CARD: THE PROCESSOR DRAWS NOW";
        else if (o && !options.wide && (o->value == &options.art || (o->value == &options.inputs && options.inputs == 1)))
            help = "ONLY SEEN WITH VIDEO & SOUND, WINDOW SHAPE: 16:9";
        else if (o && menu_own_help(o)) help = menu_own_help(o);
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
    if (menu_own_draw(l, sw, sh)) {}
    else if (open) {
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
static void changed(void) { window_apply(); menu_own_changed(); }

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

    if (d >= DO_A && d <= DO_E) { shot_key(player, d - DO_A, v); return; }
    if (is_other(d)) { slot_key(player, slot_of(d), v); return; }
    for (p = 0; p < 2; p++) for (k = 0; k < DO_COUNT; k++) if (options.key[p][k] == v) options.key[p][k] = was;
    options.key[player][d] = v;
}

static void bind_pad(int d, int v)
{
    int k, was = options.pad[player][d];

    if (d >= DO_A && d <= DO_E) { shot_pad(player, d - DO_A, v); return; }
    if (is_other(d)) { slot_pad(player, slot_of(d), v); return; }
    for (k = 0; k < DO_COUNT; k++) if (options.pad[player][k] == v) options.pad[player][k] = was;
    options.pad[player][d] = v;
}

static void turn(const OPTION *o, int by)
{
    if (idle(o)) return;
    if (menu_own_turn(o)) return;
    int v = *o->value + by;

    if (o->value == &options.resolution) graphics_again();
#ifdef WITH_SDL
    if (o->value == &options.renderer && (v == 2 || v == 3)) v = by > 0 ? 4 : 1;        /* DIRECT3D 12 and OPENGL are only in Windows */
#endif
    *o->value = v > o->max ? (o->names ? o->min : o->max) : v < o->min ? (o->names ? o->max : o->min) : v;
    changed();
}

void menu_open(void) { if (!open) open_it(1), held = ~0ul; while (window_key()) {} }        /* what chose it is not for the menu */
void menu_shut(void) { if (open) open_it(0); }           /* a match begins */

/* what is chosen on the left. 1: the menu is closed */
static int choose(void)
{
    int page = list[item].page, row[ROWS];

    if (page == RESUME) { open_it(0); return 1; }
    if (page == RESTART || page == QUIT || page == OTHER) {
        if (!sure) { sure = 1; return 0; }
        open_it(0);
        if (page == QUIT) exit(0);
        if (page == OTHER) menu_own_other(); else menu_own_restart();
        return 1;
    }
    under_controls = CHOOSE_ONE;
    right = rows(row) > 0;
    line = right && IS_TITLE(row[0]);
    return 0;
}

static void change(int row, int by, int ok)
{
    const OPTION *o = row >= 0 ? &option_table[row] : 0;
    int i;

    if (row == PLAYER && (by || ok)) player = !player;
    else if (row == DEVICE && (by || ok)) options.device[player] = (options.device[player] + (by < 0 ? 4 : 1)) % 5;
    else if (row == LAYOUT && (by || ok)) { int type = shot_type(player); buttons_set(player, type == 2 ? by < 0 : !type); }
    else if (row == GRAPHICS && (by || ok)) { int is = graphics_is(); graphics_set(is == GRAPHICS_CUSTOM ? GRAPHICS_AUTO : (is + (by < 0 ? 2 : 1)) % 3); changed(); }
    else if (row == CHANGE && ok) { under_controls = BUTTONS_PAGE; line = 0; }
    else if (IS_OWN(row) && ok) open_it(0), menu_own_rows[OWN_ROW - row].go();
    else if (row == LOOK && ok) menu_own_news_go();
    else if (IS_BIND(row)) {
        int d = BIND - row;
        if (by && is_other(d)) {        /* a shot is put in its own row: here, the rest */
            static const int others[] = { DOES_NOTHING, DOES_TAUNT, DOES_AB, DOES_AC, DOES_BD, DOES_CDE, DOES_CE, DOES_REPEATS };
            enum { N = sizeof others / sizeof *others };
            int *does = &options.does[player][slot_of(d)];
            for (i = 0; i < N && others[i] != *does; i++) {}
            *does = i == N ? DOES_NOTHING : others[(i + (by < 0 ? N - 1 : 1)) % N];
        } else waiting = ok;
    }
    else if (row == TRY && ok) { trying = 1; leaving = 0; shots_start(); }
    else if ((row == HOTKEYS || row == ABOUT) && ok) reading = row;
    else if (row == FACTORY && ok) {
        if (!sure) { sure = 1; return; }
        sure = 0;
        for (i = 0; i < options_count; i++) if (mine(&option_table[i])) *option_table[i].value = option_table[i].def;
        if (list[item].page == VIDEO) graphics_again();
        if (list[item].page == CONTROLS && under_controls == CHOOSE_ONE) buttons_set(0, 0), buttons_set(1, 0);
        else if (list[item].page == CONTROLS) { for (i = 0; i < SLOTS; i++) options.does[player][i] = shot_comes[i]; buttons_set(player, 0); }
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
        if (!side && hidden(i)) { at -= ROW; continue; }
        if (!side && gap_before(i)) at += 7;
        if (side && APART(row[i])) at += GAP;
        if (y >= at - 3 && y < at - 3 + (side ? high(n) : ROW)) return side && IS_TITLE(row[i]) ? -1 : i;
    }
    return -1;
}

/* the keys that work without the menu */
static int alone(int key)
{
    key = menu_own_key(key, &step);
    if (step && !paused) step = 0;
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
        int says = menu_own_frame(key, now, &m, toggle);
        if (says >= 0) return says;
        if (toggle ||
            (options.menu_button == BY_BOTH && now & (PAD_START | PAD_BACK) && pads & PAD_START && pads & PAD_BACK)) {
            open_it(1);
            return 1;
        }
        return alone(key);
    }
    if (key || now || m.left || m.right || m.wheel) dirty = 1;
    n = rows(row);
    if (!mapping) buttons_changed();       /* what was done by hand may be of another type */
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
            int is = control(d);
            used_key[mapping - 1] = is < 0 ? 0 : options.key[player][is];
            used[mapping - 1] = is < 0 ? 0 : options.pad[player][is];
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
        shots_frame();
        leaving = (shots_new(0) | shots_new(1)) & GOT_START ? leaving + 1 : 0;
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
    ok = key == KEY_ENTER || now & PAD_A;
    back = key == KEY_ESC || now & PAD_B || m.right;
    if (m.left) {                       /* only what is clicked: a touch of the mouse, or a menu that opens under it, changes nothing */
        int x = (m.x - l->x) / l->times, y = (m.y - l->y) / l->times, at = under(x, y, 0, row, LIST);
        if (at >= 0) {
            if (at != item) sure = 0;
            if (at != item || right) { item = at; right = under_controls = 0; line = 0; }
            ok = 1;
        } else if ((at = under(x, y, 1, row, n)) >= 0) {
            right = 1;
            line = at;
            if (line != last_line) sure = 0;
            /* to the left of the value it goes back */
            if (row[at] >= 0 ? !option_table[row[at]].kind : TURNS(row[at])) { if (x < VALUE && x >= VALUE - 14) less = 1; else more = 1; }
            else ok = 1;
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
        do line = (line + (up ? n - 1 : 1)) % n; while (IS_TITLE(row[line]));
        n = rows(row);
    }
    o = row[line] >= 0 ? &option_table[row[line]] : 0;
    if (back || less) sure = 0;
    last_item = item;
    last_line = line;
    if (back || (less && (o ? o->kind : !TURNS(row[line]) && !(IS_BIND(row[line]) && is_other(BIND - row[line]))))) {
        if (under_controls) {
            under_controls = CHOOSE_ONE;
            n = rows(row);
            for (line = 0; row[line] != CHANGE; line++) {}
        }
        else right = 0;
    } else if (key == KEY_DELETE && o && o->kind) *o->value = 0;
    else if (key == KEY_DELETE && IS_BIND(row[line])) {
        int d = control(BIND - row[line]);
        if (d >= 0 && d <= DO_R2) options.key[player][d] = 0;
        if (d >= 0) options.pad[player][d] = 0;
    }
    else change(row[line], less ? -1 : more ? 1 : 0, ok);
    if (!open) return paused;
    n = rows(row);
    if (line >= n) line = n - 1;
    if (IS_TITLE(row[line])) line++;
    last_line = line;
    return 1;
}
#endif
