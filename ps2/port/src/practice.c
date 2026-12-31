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

#include "training.h"
int training_life(long side);
#include "pen.h"
#include "practice.h"

extern u8 game_mode, g_paused, g_options_game;
extern s32 g_pause_cursor;
void sound_play(s32 sound, s32 how);
enum { MOVES = 0x125, CHOOSES = 0x126, GOES_BACK = 0x13E };
enum { SELECT = 1, START = 8, UP = 0x10, RIGHT = 0x20, DOWN = 0x40, LEFT = 0x80, L1 = 0x400, R1 = 0x800, YES = 0x2000 };

enum { VALUE, GAP, RECORD, PLAY, VERSION, SLOT, REACT, CHANCE, TEAMS };
typedef struct { const char *label; int kind; int *value; const char *help; } ROW;
/* The first page is the game's. Its GUARD, and POWER and SKILL in the places of GAUGE and AUTO CHARACTER, are the port's: port_practice_item */
static const ROW dummy_rows[] = {
    { "THROW ESCAPE", VALUE, &options.throws, "OF THE THROWS THAT CAN BE ESCAPED" },
    { "UKEMI", VALUE, &options.ukemi, "HOW IT ROLLS AS IT FALLS" },
    { "STUN RECOVERY", VALUE, &options.stun_recovery, "NORMAL : 5 SECONDS. FAST : 2.5, AS WHO PRESSES WITHOUT REST" },
    { 0, GAP, 0, 0 },
    { "WAKING UP", REACT, &options.react[0], "WHAT IT DOES IN THE FIRST FRAME IT CAN" },
    { "AFTER GUARD", REACT, &options.react[1], "IT HAS TO GUARD : SEE PRACTICE. F-GC AND B-GC COST POWER" },
    { "AFTER A HIT", REACT, &options.react[2], "S-SHIFT : ANOTHER OF ITS TEAM COMES. IT COSTS SKILL" },
    { "DELAY", VALUE, &options.react_delay, "FRAMES IT WAITS BEFORE A SLOT, IN THE THREE OF THEM" },
    { 0 }
}, record_rows[] = {
    { "SLOT", SLOT, &options.tape, "EIGHT RECORDINGS, AND HOW LONG EACH ONE IS. THEY ARE KEPT" },
    { "RECORDING STARTS", VALUE, &options.record_delay, "WITH WHAT YOU PRESS FIRST, OR AFTER A COUNT" },
    { "RECORD", RECORD, 0, "YOU MOVE THE DUMMY. START, OR F6 : END" },
    { 0, GAP, 0, 0 },
    { "PLAYBACK", VALUE, &options.plays, "RANDOM : ANY OF THEM EACH TIME, BY ITS CHANCE" },
    { "CHANCE", CHANCE, options.chance, "OF THIS SLOT, WITH RANDOM. IF THEY MAKE LESS THAN 100, IT MAY DO NOTHING" },
    { "REPEAT PAUSE", VALUE, &options.play_rest, "BETWEEN ONE TIME AND THE NEXT, WITH REPEATS OR RANDOM" },
    { "PLAY", PLAY, 0, "THE DUMMY DOES WHAT YOU RECORDED" },
    { 0 }
}, fight_rows[] = {
    { "GAME VERSION", VERSION, 0, "NETPLAY IS ARCADE. IT CHANGES AT THE CHARACTER SELECT" },
    { "LIFE OF 1P", VALUE, &options.life_of[0], "WHAT IT BEGINS WITH, AND COMES BACK TO" },
    { "LIFE OF 2P", VALUE, &options.life_of[1], "WHAT IT BEGINS WITH, AND COMES BACK TO" },
    { "AUTO CHARACTER", TEAMS, 0, "WHO COMES AFTER A K.O. ONLY WITH LIFE IN 0-LIFE : SEE PRACTICE" },
    { "GUARD GAUGE", VALUE, &options.guard_gauge, "WHEN IT IS EMPTY THE GUARD IS CRUSHED" },
    { "STUN", VALUE, &options.no_stun, "OFF : NEVER STUNNED, HOWEVER LONG THE COMBO" },
    { "LEADER DESPERATION", VALUE, &options.all_lead, "WHO MAY DO IT. IT COSTS THE SAME POWER" },
    { 0, GAP, 0, 0 },
    { "COMBO RECORD", VALUE, &options.records_shown, "THE LAST COMBO AND THE BEST ONE : HITS, DAMAGE AND STUN" },
    { "GUARD GAPS", VALUE, &options.gaps, "HOW MANY FRAMES IT WAS FREE BETWEEN TWO HITS" },
    { 0 }
};
#define PAGES_ 4
static const struct { const char *name; const ROW *rows; } pages[PAGES_] = { { "PRACTICE", 0 }, { "DUMMY", dummy_rows }, { "RECORDING", record_rows }, { "FIGHT", fight_rows } };
extern u8 g_practice_life, g_practice_gauges, g_practice_teams, D_009CB245;     /* the game's own GUARD, GAUGE, AUTO CHARACTER and LIFE */
extern char D_003D2BD0[][20];                   /* the names of AUTO CHARACTER */

static int page, cursor, version = -1;          /* cursor: 0 GAME START, then the rows, and GAME EXIT. version: what GAME VERSION is going to be */
static int view, late;                          /* the page that is drawn. What the game draws of its own is seen LATE frames after: to or from it, this waits */
#define NOT_IN -1000
#define ROW_X 64
#define LATE_BY 3                       /* of these frames; the window shows it in the next one (port_frame: window_frame goes before training) */
static int asking, was_at;                       /* frames that GAME EXIT, or the character select, is still being asked; the row of the game's page before that, + 1 */
static int sure;                                /* RECORD was chosen, and the slot has one: once more */
static int first_ready;                         /* the game's rows are in their places */
static int row_x[2] = { NOT_IN, NOT_IN };       /* where the game has the names of the port's two, that come in from the left as the rest */
static int seen, first, fresh, unsaved, does;   /* seen: frames it is still shown; does: what to do when the menu has closed */

static int rows(void) { int n = 0; while (pages[page].rows && (pages[page].rows[n].label || pages[page].rows[n].kind == GAP)) n++; return n; }
static const OPTION *option(const int *value) { int i; for (i = 0; i < options_count - 1 && option_table[i].value != value; i++) {} return &option_table[i]; }

/* ---- the values: here, those of any other fight when it is PRACTICE, and the pages' when it is not ---- */
static int *const its[] = { &options.dummy_guard, &options.throws, &options.ukemi, &options.tape, &options.record_delay, &options.plays, &options.stun_recovery, &options.play_rest, &options.gaps, &options.records_shown,
    &options.react[0], &options.react[1], &options.react[2], &options.react_delay,
    &options.chance[0], &options.chance[1], &options.chance[2], &options.chance[3], &options.chance[4], &options.chance[5], &options.chance[6], &options.chance[7],
    &options.life_of[0], &options.life_of[1], &options.power, &options.skill, &options.guard_gauge, &options.no_stun, &options.all_lead,
    /* and these are off */ &options.dummy, &options.dummy_counter, &options.life, &options.time_stop };
#define ITS (int)(sizeof its / sizeof *its)
#define KEPT 29
static const char *const its_name[KEPT] = { "guard_type", "throw_escape", "ukemi", "slot", "recording_starts", "playback", "stun_recovery", "playback_pause", "guard_gaps", "combo_record",
    "waking_up", "after_guard", "after_a_hit", "delay", "chance_1", "chance_2", "chance_3", "chance_4", "chance_5", "chance_6", "chance_7", "chance_8",
    "life_of_1p", "life_of_2p", "power", "skill", "guard_gauge", "stun", "leader_desperation" };
static int other[ITS], inside, loaded;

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
    FILE *f = (ini_wait(), fopen("kofxi.ini", "r"));

    loaded = 1;
    for (i = 0; i < KEPT; i++) other[i] = option(its[i])->def;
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
    INI *f = unsaved ? ini_new() : 0;
    char s[40];
    int i, v;

    if (!f) return;
    unsaved = 0;
    ini_put(f, "[practice_pages]\n");
    for (i = 0; i < KEPT; i++) {
        v = *its[i];
        if (!inside) *its[i] = other[i];
        options_say(option(its[i]), s, sizeof s);
        *its[i] = v;
        ini_put(f, "practice_%s = %s\n", its_name[i], s);
    }
    ini_keep(f);
}

void practice_away(int yes)
{
    static int was;
    if (yes) { if ((was = inside)) change(); }
    else if (was) change(), was = 0;
}

static void record_frame(int now);
static void take_over(void);
void practice_frame(void)
{
    int now = game_mode == 8 && g_scene_number == 0x303;

    if (!loaded) load();
    if (now != inside) change();
    if (g_scene_number == 0x202) page = view = 0;       /* the main menu: a new PRACTICE begins in the first page. In the same one, also after the character select, it is the last one */
    if (now) take_over();
    record_frame(now);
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
    cursor = sure = first_ready = 0, row_x[0] = row_x[1] = NOT_IN, version = -1, does = 0, fresh = 1, was_at = 0;
    seen = 60;                                  /* the page is there while the game's own menu comes in */
}

/* a value goes to the next one, or to the one before */
static void move(int *value, int k)
{
    const OPTION *o = option(value);
    int v = *value + (k & LEFT ? -1 : 1);
    *value = v < o->min ? o->max : v > o->max ? o->min : v;
    unsaved = 1;
}

/* ---- the port's three rows in the game's page: 5 GUARD, 7 POWER, 8 SKILL ---- */
void port_practice_change(int row, int k)
{
    if (row == 5 && !game_practice()) return;   /* there is no dummy */
    move(row == 5 ? &options.dummy_guard : row == 7 ? &options.power : &options.skill, k);
    sound_play(MOVES, 0);
}
void port_practice_default(void) { options.dummy_guard = options.power = options.skill = 0, unsaved = 1; }

/* what is seen in the game's place of each one: the even ones are values, in its letters. 1: it is the port's; *say, if there is something to write there */
int port_practice_item(int id, int x, signed char **say)
{
    static char s[40];
    int *v = id == 10 ? &options.dummy_guard : id == 14 ? &options.power : id == 16 ? &options.skill : 0;

    *say = 0;
    if (id == 13 || id == 15) {                 /* their names: practice_over */
        if (row_x[id == 15] != x) row_x[id == 15] = x, fresh = 1;
        return 1;
    }
    if (!v) return 0;
    options_say(option(v), s, sizeof s);
    *say = (signed char *)(v == &options.dummy_guard && !game_practice() ? "-----" : s);
    return 1;
}

/* what the memory card has of the game's own GUARD and GAUGE goes to the port's, once: they are always off */
static void take_over(void)
{
    static const signed char guard[8] = { -1, GUARD_AS_IT_IS, GUARD_AFTER, GUARD_CRASH, -1, GUARD_ALL, GUARD_ALL, -1 };
    int g = g_practice_life & 7;

    if (g_practice_life) {
        if (guard[g] >= 0) options.dummy_guard = guard[g];
        if (g == 4) options.ukemi = 1;
        if (g == 5 || g == 6) options.react[1] = REACT_OWN + g - 5;
        if (g == 7) options.react[2] = REACT_OWN;
        g_practice_life = 0, unsaved = fresh = 1;
    }
    if (g_practice_gauges) {
        options.skill = 4;
        if (g_practice_gauges > 1) options.power = 4;
        if (g_practice_gauges > 2) options.all_lead = 1;
        g_practice_gauges = 0, unsaved = fresh = 1;
    }
}

static int closes(int how)
{
    keep();
    if (version >= 0 && version != g_options_game) { g_options_game = version, again = 1; return PRACTICE_SELECT; }
    return how;
}

static void turn(int way)
{
    page = (page + way + PAGES_) % PAGES_;
    cursor = sure = 0;
    fresh = 1;
    sound_play(MOVES, 0);
}

int port_practice_input(int k, int start, int ready, int first_row)
{
    const ROW *r;
    int n = rows(), i;

    seen = 2;
    if (was_at) g_pause_cursor = was_at - 1, was_at = 0;                /* it was NO */
    if (first != first_row) first = first_row, fresh = 1;
    if (first_ready != ready) first_ready = ready, fresh = 1;
    if (!ready) return page ? PRACTICE_STAYS : PRACTICE_GAMES;
    if (k & (L1 | R1)) { turn(k & L1 ? -1 : 1); return PRACTICE_STAYS; }
    if (page ? !cursor && k & (LEFT | RIGHT) && !(k & (UP | DOWN)) : first_row && k & (LEFT | RIGHT) && !(k & (UP | DOWN))) { turn(k & LEFT ? -1 : 1); return PRACTICE_STAYS; }
    if (!page) return start || (first_row && k & YES) ? closes(PRACTICE_GAMES) : PRACTICE_GAMES;
    if (start) return closes(PRACTICE_CLOSES);
    if (k & (UP | DOWN)) {
        sure = 0;
        do cursor = (cursor + (k & UP ? n + 1 : 1)) % (n + 2); while (cursor && cursor <= n && pages[page].rows[cursor - 1].kind == GAP);
        sound_play(MOVES, 0), fresh = 1;
        return PRACTICE_STAYS;
    }
    if (k & SELECT) {                           /* only this page */
        for (i = 0; i < n; i++) if (pages[page].rows[i].value) *pages[page].rows[i].value = option(pages[page].rows[i].value)->def;
        if (pages[page].rows == record_rows) for (i = 0; i < 8; i++) options.chance[i] = 10;
        if (pages[page].rows == fight_rows) version = 1, g_practice_teams = 0;
        sound_play(CHOOSES, 0), fresh = unsaved = 1;
        return PRACTICE_STAYS;
    }
    if (sure && k & (LEFT | RIGHT | UP | DOWN)) sure = 0, fresh = 1;
    r = cursor && cursor <= n ? &pages[page].rows[cursor - 1] : 0;
    if (k & (LEFT | RIGHT) && r) {
        if (r->kind == VERSION) version = !(version < 0 ? g_options_game : version);
        else if (r->kind == TEAMS && D_009CB245 == 1) g_practice_teams = (g_practice_teams + (k & LEFT ? 4 : 1)) % 5;
        else if (r->value) move(r->kind == CHANCE ? &options.chance[options.tape - 1] : r->value, k);
        else return PRACTICE_STAYS;
        sound_play(MOVES, 0), fresh = 1;
        return PRACTICE_STAYS;
    }
    if (!(k & YES)) return PRACTICE_STAYS;
    if (cursor > n) { was_at = g_pause_cursor + 1; sound_play(CHOOSES, 0); return PRACTICE_QUIT; }
    if (r && r->kind != RECORD && r->kind != PLAY) return PRACTICE_STAYS;
    if (r && r->kind == PLAY && options.plays != PLAYS_ANY && !dummy_tape(options.tape)) { sound_play(GOES_BACK, 0); return PRACTICE_STAYS; }
    sound_play(CHOOSES, 0);
    if (r && r->kind == RECORD && !sure && dummy_tape(options.tape)) { sure = fresh = 1; return PRACTICE_STAYS; }
    sure = 0;
    i = closes(PRACTICE_CLOSES);
    if (r && i == PRACTICE_CLOSES) does = r->kind == RECORD ? -8 : 8;           /* the button that chose it is not to be part of it */
    return i;
}

int practice_dummy(void) { return game_practice(); }       /* the port can move the dummy: F6 and F9 */

/* ---- the drawing ---- */
static void tabs(void)                  /* the pages there are, and how to go to them */
{
    float x = 506, w;
    int i;

    text(x, 46, port_xbox() ? "LB" : "L1", 16, WHITE, DARK);
    for (x += 32, i = 0; i < PAGES_; i++, x += w + 4) {
        w = wide_of(pages[i].name, 15) + 16;
        shape(x, 30, x + w, 62, 16, i == view ? CHOSEN : EXITS, DARK, 2, 0, 960);
        text_mid(x + w / 2, 46.5f, pages[i].name, 15, WHITE, 0);
    }
    text(x + 3, 46, port_xbox() ? "RB" : "R1", 16, WHITE, DARK);
}

static void plate(float y, const char *s, int chosen)
{
    shape(625.7f, y - 20.8f, 910.3f, y + 20.8f, 20.8f, chosen ? LIGHT : PLATE, DARK, 2.8f, 0, 960);    /* as the game's own, in the first page */
    text_mid(768, y - 0.7f, s, 32.6f, WHITE, 0);
}

/* ---- the last combo and the best one, of who practises: since the characters were chosen ---- */
static COMBO now_, last_, best_;
static int record_side = -1, record_shown, record_fresh;

static void record_frame(int now)
{
    int side = now ? dummy_side() : -1;
    COMBO *c;

    if (!now) { if (best_.times) memset(&last_, 0, sizeof last_), memset(&best_, 0, sizeof best_), record_fresh = 1; now_.times = 0; return; }
    if (side < 0) return;                       /* between two fights, or the other side is not the dummy */
    record_side = !side, c = &combo[!side];
    if (!c->times || (c->damage == now_.damage && c->stun == now_.stun && c->times == now_.times)) return;
    now_ = last_ = *c;
    if (c->damage > best_.damage || (c->damage == best_.damage && c->stun > best_.stun)) best_ = *c;
    record_fresh = 1;
}

static void record_line(float x, float y, const char *name, const COMBO *c, unsigned colour)
{
    char s[60];
    snprintf(s, sizeof s, c->times == 1 ? "%d HIT   %d DAMAGE   %d STUN" : "%d HITS   %d DAMAGE   %d STUN", c->times, c->damage, c->stun);
    text(x, y, name, 19, colour, DARK);
    text(x + 62, y, s, 19, WHITE, DARK);
}

extern unsigned char g_fade_state;       /* 3: the boxes that uncover the fight have gone */
static void record_over(LAYER *l, int x, int y, int w, int h)
{
    static int bw, bh, bx, by, was;
    float at = record_side ? 960 - 400 : 24, up = options.meter == 1 ? 52 : 0;      /* over the frame meter, when it is at the bottom */

    if (!inside || g_paused || g_fade_state != 3 || !options.records_shown || !best_.times || record_side < 0) {     /* only in the fight: not as its menu goes, nor as the screen closes */
        if (l->dots) over_none(l);
        record_shown = 0;
        return;
    }
    if (record_shown && !record_fresh && was == (int)up && bw == w && bh == h && bx == x && by == y) return;
    if (!pen_part(l, x, y, h, at - 8, 566 - up, at + 384, 622 - up)) return;
    bw = w, bh = h, bx = x, by = y, was = (int)up, record_shown = 1, record_fresh = 0;
    record_line(at, 581 - up, "LAST", &last_, TEAL);
    record_line(at, 607 - up, "BEST", &best_, ORANGE);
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
        bw = 0;
        record_over(l, x, y, w, h);
        return;
    }
    record_shown = 0;
    if (bw == w && bh == h && bx == x && by == y && (!fresh || view != page)) return;
    n = rows();
    bw = w, bh = h, bx = x, by = y, fresh = 0;
    if (!pen_on(l, x, y, w, h)) return;
    tabs();
    if (!view) {                                /* where the game writes GAUGE and AUTO CHARACTER */
        for (i = 0; i < 2; i++) if (row_x[i] != NOT_IN) text(100 + (row_x[i] - ROW_X) * 1.5f, 386 + 36 * i, i ? "SKILL" : "POWER", 34, ORANGE, WHITE);
        return;
    }
    title(pages[page].name);
    plate(121.5f, "GAME START", !cursor);
    plate(649.4f, "GAME EXIT", cursor > n);
    for (i = 0; i < n; i++, at += 42) {
        unsigned e;
        float wide;
        r = &pages[page].rows[i];
        if (r->kind == GAP) { at -= 24; continue; }
        on = cursor == i + 1, e = on ? 0 : WHITE;
        if (on) shape(80, at - 20, 912, at + 20, 20, CHOSEN, 0, 0, 0, 960), shape(94, at - 17, 898, at + 17, 17, WHITE, 0, 0, 0, 960);
        text(110, at, r->label, 28, ORANGE, e);
        if (r->kind == VERSION) strcpy(s, (version < 0 ? g_options_game : version) ? "ARCADE" : "ARRANGE");
        else if (r->kind == SLOT) {
            int f = dummy_tape(*r->value);
            if (f) snprintf(s, sizeof s, "%d :  %d.%d S", *r->value, f / 60, f % 60 / 6); else snprintf(s, sizeof s, "%d :  EMPTY", *r->value);
        } else if (r->kind == RECORD && on && sure) strcpy(s, "REPLACE IT ?");
        else if (r->kind == TEAMS) snprintf(s, sizeof s, "%.19s", D_009CB245 == 1 && g_practice_teams < 5 ? D_003D2BD0[g_practice_teams] : "-----");
        else if (r->value) {
            int *v = r->kind == CHANCE ? &options.chance[options.tape - 1] : r->value;
            options_say(option(v), s, sizeof s);
            if (r->kind == REACT && *v >= 1 && *v <= 8 && !dummy_tape(*v)) strcat(s, " : EMPTY");
            if (v == &options.react_delay) strcat(s, *v == 1 ? " FRAME" : *v ? " FRAMES" : "");
        }
        else *s = 0;
        if (*s) {
            float size = wide_of(s, 28) > 190 ? 28 * 190 / wide_of(s, 28) : 28;
            wide = wide_of(s, size) / 2;
            text_mid(768, at, s, size, TEAL, e);
            if (on && (r->value || r->kind == TEAMS)) text_mid(768 - wide - 20, at, "<", 26, ORANGE, 0), text_mid(768 + wide + 20, at, ">", 26, ORANGE, 0);
        }
        if (on) text(110, 612, r->kind == RECORD && sure ? "THE SLOT HAS ONE ALREADY. THE BUTTON AGAIN : RECORD OVER IT" :
                     r->kind == PLAY && options.plays != PLAYS_ANY && !dummy_tape(options.tape) ? "THE SLOT IS EMPTY : RECORD FIRST" : r->help, 20, WHITE, DARK);
    }
    if (asking) return;                 /* the question goes there */
    if (!cursor) text(110, 612, "LEFT / RIGHT : THE OTHER PAGES", 20, WHITE, DARK);
    text(110, 650, port_xbox() ? "LB / RB : PAGE.  BACK : DEFAULT" : "L1 / R1 : PAGE.  SELECT : DEFAULT", 20, ORANGE, WHITE);
}
