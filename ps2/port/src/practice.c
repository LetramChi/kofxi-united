/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* practice.c - see practice.h. The game's page has 15 rows and no room for more. L1 and R1, that its menu does not use, go from one page to another; so do left and
 * right on GAME START, where they did nothing.
 *
 * What the pages change are the training's options (training.c, dummy.c), that are only here since 27 Dec 2026 (they were in F1). In PRACTICE they have the values of these pages, and out of it none: they are
 * changed for one another when the fight begins and ends. What the game's page has already (its life that comes back, its COUNTER, a clock that does not run) is off here. */
#include <stdio.h>
#include <string.h>
#include "port.h"
#include "game.h"
#include "options.h"
#include "dummy.h"

int training_life(long side);
#include "pen.h"
#include "practice.h"

extern u8 game_mode, g_paused, g_options_game;
extern s32 g_pause_cursor;
void sound_play(s32 sound, s32 how);
enum { MOVES = 0x125, CHOOSES = 0x126, GOES_BACK = 0x13E };
enum { SELECT = 1, START = 8, UP = 0x10, RIGHT = 0x20, DOWN = 0x40, LEFT = 0x80, L1 = 0x400, R1 = 0x800, YES = 0x2000 };

enum { VALUE, GAP, RECORD, PLAY, VERSION };
typedef struct { const char *label; int kind; int *value; const char *help; } ROW;
static const ROW dummy_rows[] = {
    { "GUARD TYPE", VALUE, &options.dummy_guard, "NORMAL : AS GUARD, IN THE FIRST PAGE" },
    { "THROW ESCAPE", VALUE, &options.throws, "OF THE THROWS THAT CAN BE ESCAPED" },
    { "UKEMI", VALUE, &options.ukemi, "HOW IT ROLLS AS IT FALLS" },
    { "STUN RECOVERY", VALUE, &options.stun_recovery, "NORMAL : 5 SECONDS. FAST : 2.5, AS WHO PRESSES WITHOUT REST" },
    { 0, GAP, 0, 0 },
    { "SLOT", VALUE, &options.tape, "FOUR RECORDINGS. THEY ARE KEPT" },
    { "RECORDING STARTS", VALUE, &options.record_delay, "WITH WHAT YOU PRESS FIRST, OR AFTER A COUNT" },
    { "RECORD", RECORD, 0, "YOU MOVE THE DUMMY. START, OR F6 : END" },
    { "PLAYBACK", VALUE, &options.plays, "RANDOM : ANY OF THE FOUR EACH TIME" },
    { "PLAY", PLAY, 0, "THE DUMMY DOES WHAT YOU RECORDED" },
    { "REVERSAL", VALUE, &options.dummy_reversal, "PLAYS THE SLOT IN THE FIRST FRAME IT CAN" },
    { 0 }
}, fight_rows[] = {
    { "GAME VERSION", VERSION, 0, "NETPLAY IS ARCADE. IT CHANGES AT THE CHARACTER SELECT" },
    { "LIFE OF 1P", VALUE, &options.life_of[0], "WHAT IT BEGINS WITH, AND COMES BACK TO" },
    { "LIFE OF 2P", VALUE, &options.life_of[1], "WHAT IT BEGINS WITH, AND COMES BACK TO" },
    { "POWER", VALUE, &options.power, "THE BAR OF THE SUPERS" },
    { "SKILL", VALUE, &options.skill, "THE BAR OF QUICK AND SAVING SHIFTS" },
    { "GUARD GAUGE", VALUE, &options.guard_gauge, "WHEN IT IS EMPTY THE GUARD IS CRUSHED" },
    { "STUN", VALUE, &options.no_stun, "OFF : NEVER STUNNED, HOWEVER LONG THE COMBO" },
    { "LEADER DESPERATION", VALUE, &options.all_lead, "WHO MAY DO IT. IT COSTS THE SAME POWER" },
    { 0 }
};
static const struct { const char *name; const ROW *rows; } pages[3] = { { "PRACTICE", 0 }, { "DUMMY", dummy_rows }, { "FIGHT", fight_rows } };

static int page, cursor, version = -1;          /* cursor: 0 GAME START, then the rows, and GAME EXIT. version: what GAME VERSION is going to be */
static int view, late;                          /* the page that is drawn. What the game draws of its own is seen LATE frames after: to or from it, this waits */
#define LATE_BY 3                       /* of these frames; the window shows it in the next one (port_frame: window_frame goes before training) */
static int asking, was_at;                       /* frames that GAME EXIT, or the character select, is still being asked; the row of the game's page before that, + 1 */
static int seen, first, fresh, unsaved, does;   /* seen: frames it is still shown; does: what to do when the menu has closed */

static int rows(void) { int n = 0; while (pages[page].rows && (pages[page].rows[n].label || pages[page].rows[n].kind == GAP)) n++; return n; }
static const OPTION *option(const int *value) { int i; for (i = 0; i < options_count - 1 && option_table[i].value != value; i++) {} return &option_table[i]; }

/* ---- the values: here, those of any other fight when it is PRACTICE, and the pages' when it is not ---- */
static int *const its[] = { &options.dummy_guard, &options.throws, &options.ukemi, &options.tape, &options.record_delay, &options.plays, &options.dummy_reversal, &options.stun_recovery,
    &options.life_of[0], &options.life_of[1], &options.power, &options.skill, &options.guard_gauge, &options.no_stun, &options.all_lead,
    /* and these are off */ &options.dummy, &options.dummy_counter, &options.life, &options.time_stop };
#define ITS (int)(sizeof its / sizeof *its)
#define KEPT 15
static const char *const its_name[KEPT] = { "guard_type", "throw_escape", "ukemi", "slot", "recording_starts", "playback", "reversal", "stun_recovery", "life_of_1p", "life_of_2p", "power", "skill",
    "guard_gauge", "stun", "leader_desperation" };
static int other[ITS] = { 0, 0, 0, 1 }, inside, loaded;

static void change(void)
{
    int i, v;
    for (i = 0; i < ITS; i++) v = *its[i], *its[i] = other[i], other[i] = v;
    inside = !inside;
}

static void load(void)
{
    char s[200], name[80];
    int i, v;
    FILE *f = fopen("kofxi.ini", "r");

    loaded = 1;
    if (!f) return;
    while (fgets(s, sizeof s, f)) for (i = 0; i < KEPT; i++) {
        snprintf(name, sizeof name, "practice_%s = ", its_name[i]);
        if (strncmp(s, name, strlen(name))) continue;
        s[strcspn(s, "\r\n")] = 0;
        v = *its[i];
        options_read(its[i], s + strlen(name));
        other[i] = *its[i], *its[i] = v;
    }
    fclose(f);
}

static void keep(void)
{
    FILE *f = unsaved ? fopen("kofxi.new", "w") : 0;
    char s[40];
    int i, v;

    if (!f) return;
    unsaved = 0;
    fprintf(f, "[practice_pages]\n");
    for (i = 0; i < KEPT; i++) {
        v = *its[i];
        if (!inside) *its[i] = other[i];
        options_say(option(its[i]), s, sizeof s);
        *its[i] = v;
        fprintf(f, "practice_%s = %s\n", its_name[i], s);
    }
    fclose(f);
    ini_save("kofxi.new");
}

void practice_away(int yes)
{
    static int was;
    if (yes) { if ((was = inside)) change(); }
    else if (was) change(), was = 0;
}

void practice_frame(void)
{
    int now = game_mode == 8 && g_scene_number == 0x303;

    if (!loaded) load();
    if (now != inside) change();
    if (seen) seen--;
    if (asking && !--asking) fresh = 1;
    if (view == page) late = 0;
    else if ((view && page) || !seen || ++late >= LATE_BY) view = page, late = 0, fresh = 1;
    if (!now) does = 0;
    if (does && !g_paused) {
        if (does > 0) { if (!--does) dummy_play(); }
        else if (!++does) dummy_record();
    }
}

/* the game has given all the life back (practice_life_refill): what the page says of it */
void port_practice_life(void)
{
    int i, k, most;
    for (i = 0; i < 2; i++) for (most = training_life(i), k = 0; k < 3; k++) {
        s16 *life = (s16 *)(SIDE_AT(i) + SIDE_TEAM + 32 * k + 8);       /* what there is, and what may come back */
        if (life[0] > most) life[0] = most;
        if (life[1] > most) life[1] = most;
    }
}

/* the dummy is stunned and has these frames left (hitreact.c): what leaves now. It is 300, one a frame, and each frame with something new pressed takes 4 more; FAST is
 * that in one frame of four, 150 in all. It keeps nothing of its own, for the training point */
int port_practice_stun(int side, int left)
{
    if (!inside || !options.stun_recovery || side != dummy_side() || left <= 0) return 0;
    return options.stun_recovery == 2 ? left : left % 8 == 4 ? 4 : 0;
}

/* ---- the menu ---- */
static int again;
int port_practice_again(void) { int was = again && game_mode == 8; again = 0; return was; }
void port_practice_direct(void) { again = 1; }   /* without HOW TO PLAY */
int port_practice_page(void) { return page; }
void port_practice_asking(void)          /* YES or NO: the page stays as it is, without what cannot be done now */
{
    if (!asking) fresh = 1;
    seen = asking = 2;
}
void port_practice_open(void)
{
    if (dummy_says()) dummy_record();           /* START ends the recording */
    cursor = 0, version = -1, does = 0, fresh = 1, was_at = 0;
    seen = 60;                                  /* the page is there while the game's own menu comes in */
}

static int closes(int how)
{
    keep();
    if (version >= 0 && version != g_options_game) { g_options_game = version, again = 1; return PRACTICE_SELECT; }
    return how;
}

static void turn(int way)
{
    page = (page + way + 3) % 3;
    cursor = 0;
    fresh = 1;
    sound_play(MOVES, 0);
}

int port_practice_input(int k, int start, int ready, int first_row)
{
    const ROW *r;
    const OPTION *o;
    int n = rows(), i;

    seen = 2;
    if (was_at) g_pause_cursor = was_at - 1, was_at = 0;                /* it was NO */
    if (first != first_row) first = first_row, fresh = 1;
    if (!ready) return page ? PRACTICE_STAYS : PRACTICE_GAMES;
    if (k & (L1 | R1)) { turn(k & L1 ? -1 : 1); return PRACTICE_STAYS; }
    if (page ? !cursor && k & (LEFT | RIGHT) && !(k & (UP | DOWN)) : first_row && k & (LEFT | RIGHT) && !(k & (UP | DOWN))) { turn(k & LEFT ? -1 : 1); return PRACTICE_STAYS; }
    if (!page) return start || (first_row && k & YES) ? closes(PRACTICE_GAMES) : PRACTICE_GAMES;
    if (start) return closes(PRACTICE_CLOSES);
    if (k & (UP | DOWN)) {
        do cursor = (cursor + (k & UP ? n + 1 : 1)) % (n + 2); while (cursor && cursor <= n && pages[page].rows[cursor - 1].kind == GAP);
        sound_play(MOVES, 0), fresh = 1;
        return PRACTICE_STAYS;
    }
    if (k & SELECT) {                           /* only this page */
        for (i = 0; i < n; i++) if (pages[page].rows[i].kind == VALUE) *pages[page].rows[i].value = pages[page].rows[i].value == &options.dummy_guard ? 0 : option(pages[page].rows[i].value)->def;
        if (pages[page].rows == fight_rows) version = 1;
        sound_play(CHOOSES, 0), fresh = unsaved = 1;
        return PRACTICE_STAYS;
    }
    r = cursor && cursor <= n ? &pages[page].rows[cursor - 1] : 0;
    if (k & (LEFT | RIGHT) && r) {
        if (r->kind == VERSION) version = !(version < 0 ? g_options_game : version);
        else if (r->kind == VALUE) {
            o = option(r->value);
            do *r->value = *r->value + (k & LEFT ? -1 : 1) < o->min ? o->max : *r->value + (k & LEFT ? -1 : 1) > o->max ? o->min : *r->value + (k & LEFT ? -1 : 1);
            while (r->value == &options.dummy_guard && *r->value == GUARD_AS_IT_IS);        /* it is the first page's */
            unsaved = 1;
        } else return PRACTICE_STAYS;
        sound_play(MOVES, 0), fresh = 1;
        return PRACTICE_STAYS;
    }
    if (!(k & YES)) return PRACTICE_STAYS;
    if (cursor > n) { was_at = g_pause_cursor + 1; sound_play(CHOOSES, 0); return PRACTICE_QUIT; }
    if (r && r->kind != RECORD && r->kind != PLAY) return PRACTICE_STAYS;
    sound_play(CHOOSES, 0);
    i = closes(PRACTICE_CLOSES);
    if (r && i == PRACTICE_CLOSES) does = r->kind == RECORD ? -8 : 8;           /* the button that chose it is not to be part of it */
    return i;
}

int practice_dummy(void) { return game_practice(); }       /* the port can move the dummy: F6 and F9 */

/* ---- the drawing ---- */
static void tabs(void)                  /* the pages there are, and how to go to them */
{
    float x = 520, w;
    int i;

    text(x, 46, "L1", 20, WHITE, DARK);
    for (x += 44, i = 0; i < 3; i++, x += w + 6) {
        w = wide_of(pages[i].name, 19) + 28;
        shape(x, 30, x + w, 62, 16, i == view ? CHOSEN : EXITS, DARK, 2, 0, 960);
        text_mid(x + w / 2, 46.5f, pages[i].name, 19, WHITE, 0);
    }
    text(x + 4, 46, "R1", 20, WHITE, DARK);
}

static void plate(float y, const char *s, int chosen)
{
    shape(628, y - 18, 908, y + 18, 18, chosen ? CHOSEN : EXITS, 0, 0, 0, 960);
    text_mid(768, y, s, 28, WHITE, 0);
}

void practice_over(int x, int y, int w, int h)
{
    static int bw, bh, bx, by;
    LAYER *l = &over[OVER_PRACTICE];
    const ROW *r;
    char s[40];
    float at = 176;
    int i, on, n;

    if (!seen) {
        if (l->dots) over_none(l);
        bw = 0;
        return;
    }
    if (bw == w && bh == h && bx == x && by == y && (!fresh || view != page)) return;
    n = rows();
    bw = w, bh = h, bx = x, by = y, fresh = 0;
    if (!pen_on(l, x, y, w, h)) return;
    tabs();
    if (!view) return;
    title(pages[page].name);
    plate(121, "GAME START", !cursor);
    plate(650, "GAME EXIT", cursor > n);
    for (i = 0; i < n; i++, at += 42) {
        unsigned e;
        float wide;
        r = &pages[page].rows[i];
        if (r->kind == GAP) { at -= 24; continue; }
        on = cursor == i + 1, e = on ? 0 : WHITE;
        if (on) shape(80, at - 20, 912, at + 20, 20, CHOSEN, 0, 0, 0, 960), shape(94, at - 17, 898, at + 17, 17, WHITE, 0, 0, 0, 960);
        text(110, at, r->label, 28, ORANGE, e);
        if (r->kind == VERSION) strcpy(s, (version < 0 ? g_options_game : version) ? "ARCADE" : "ARRANGE");
        else if (r->kind == VALUE) { if (r->value == &options.dummy_guard && !*r->value) strcpy(s, "NORMAL"); else options_say(option(r->value), s, sizeof s); }
        else *s = 0;
        if (*s) {
            float size = wide_of(s, 28) > 190 ? 28 * 190 / wide_of(s, 28) : 28;
            wide = wide_of(s, size) / 2;
            text_mid(768, at, s, size, TEAL, e);
            if (on) text_mid(768 - wide - 20, at, "<", 26, ORANGE, 0), text_mid(768 + wide + 20, at, ">", 26, ORANGE, 0);
        }
        if (on) text(110, 612, r->help, 20, WHITE, DARK);
    }
    if (asking) return;                 /* the question goes there */
    if (!cursor) text(110, 612, "LEFT / RIGHT : THE OTHER PAGES", 20, WHITE, DARK);
    text(110, 650, "L1 / R1 : PAGE.  SELECT : DEFAULT", 20, ORANGE, WHITE);
}
