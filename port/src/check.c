/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* check.c - see check.h. Everything here is of this PC: the match gets what is pressed, not how the buttons are. */
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "pen.h"
#include "options.h"
#include "window.h"
#include "pads.h"
#include "shots.h"
#include "keys.h"
#include "check.h"

enum { MOVES = 0x125, CHOOSES = 0x126, GOES_BACK = 0x13E };
enum { DEVICE, TYPE, REMAP, TEST, DONE, ROWS };

static const char *const shots[5] = { "A : LIGHT PUNCH", "B : LIGHT KICK", "C : STRONG PUNCH", "D : STRONG KICK", "E : SPECIAL ATTACK" };
static int below;                               /* he is among the options. If not, all that he does is to try: the lever too */
#define LONG_ENOUGH 45                          /* frames of START, held, to go to the options: a touch is to try it */
static int kept;
static int changed;                             /* there is something to keep, when he goes */
static int stands, asks, other;                 /* asks: the shot whose button is waited for, 1 to 5; other: a gamepad that is not 1P's has been used */
static int used_key[5], used_pad[5];
static unsigned long held[PADS];
static unsigned drawn;

static const struct { float x, y, w; } at[ROWS] = { { 110, 464, 740 }, { 110, 528, 176 }, { 298, 528, 176 }, { 486, 528, 176 }, { 674, 528, 176 } };

static void upper(char *s) { for (; *s; s++) if (*s >= 'a' && *s <= 'z') *s -= 32; }
static void device(char *s, int size)
{
    int n = shot_device();
    if (n < 0) snprintf(s, size, "KEYBOARD");
    else snprintf(s, size, "%d : %s", n + 1, pads_name(n));
    upper(s);
}
static const char *type(void) { static const char *const types[3] = { "TYPE A", "TYPE B", "CUSTOM" }; return types[shot_type(0)]; }
const char *check_device(void)
{
    static char s[120];
    char d[80];
    device(d, sizeof d);
    snprintf(s, sizeof s, "YOUR BUTTONS :  %s   %s", d, type());
    return s;
}

static void keeps(void) { if (changed) page_keeps(); changed = 0; }
void check_shuts(void) { asks = 0, keeps(); }
static void look(void) { int i; for (i = 0; i < PADS; i++) held[i] = window_pad(i); }
void check_open(void) { stands = DONE, below = asks = kept = changed = 0, other = -1, drawn = ~0u, look(); }

static void turn_device(int by)         /* to the next one that is plugged in; the keyboard always is */
{
    int i, n = shot_device() + 1;
    for (i = 0; i < PADS + 1; i++) {
        n = (n + by + PADS + 1) % (PADS + 1);
        if (!n || pads_name(n - 1)) break;
    }
    options.device[0] = n, other = -1;
}

/* the buttons one after the other, A to E */
static int remaps(int key, unsigned long pads, unsigned long fresh, int out)
{
    int i, d = asks - 1, skip = 0;

    if (out || key == KEY_ESC || key == KEY_ENTER || pads & PAD_START) { asks = 0, page_sound(GOES_BACK); return 2; }
    used_key[d] = used_pad[d] = 0;
    if (pads & PAD_BACK || key == KEY_DELETE) {
        i = shot_slot(0, d), skip = 1;
        if (i >= 0) used_key[d] = options.key[0][shot_slots[i]], used_pad[d] = options.pad[0][shot_slots[i]];
    } else if (key > 0 && key < 256 && (key < KEY_F1 || key > KEY_F12)) {
        for (i = 0; i < d; i++) if (used_key[i] == key) return 0;       /* it is of one of these already */
        shot_key(0, d, used_key[d] = key);
    } else {
        fresh &= ~(unsigned long)(PAD_UP | PAD_DOWN | PAD_LEFT | PAD_RIGHT | PAD_START | PAD_BACK | PAD_GUIDE);
        for (i = 0; i < buttons_count && !(fresh & buttons[i].bit); i++) {}
        if (i == buttons_count) return 0;
        for (d = 0; d < asks - 1; d++) if (used_pad[d] == buttons[i].bit) return 0;
        shot_pad(0, d, used_pad[d] = buttons[i].bit);
    }
    if (!skip) buttons_changed(), changed = 1;
    page_sound(CHOOSES);
    if (++asks > 5) asks = below = 0, stands = DONE;       /* and now, to try them. It is not kept yet: writing kofxi.ini may take Windows half a second, and it was seen as the last button staying down */
    return 2;
}

int check_frame(int key, unsigned long pads, int click, int out)
{
    unsigned long fresh[PADS], mine;
    int i, was = stands, was_below = below, ok = 0, clicked = 0, n = shot_device();
    static char seen[120];

    for (i = 0; i < PADS; i++) fresh[i] = window_pad(i) & ~held[i];
    look();
    mine = n >= 0 ? fresh[n] : 0;
    if (asks) return remaps(key, pads, mine, out);
    for (i = 0; i < ROWS; i++) if (page_mouse(at[i].x, at[i].y, at[i].w, 41)) { stands = i, below = 1; if (click) clicked = 1; }
    if (out) { page_sound(GOES_BACK), keeps(); return 1; }
    if (!below) {
        for (i = 0; i < PADS; i++) if (fresh[i] & ~15ul && i != n && other != i) { other = i; return 2; }
        if (mine & ~15ul && other >= 0) { other = -1; return 2; }
        if (key == KEY_ESC) { page_sound(GOES_BACK), keeps(); return 1; }
        ok = (shots_got(0) & GOT_START) != 0;
        for (i = 0; i < PADS; i++) ok |= (held[i] & options.pad[0][DO_START]) != 0;         /* the one that is not 1P's too: to choose it */
        kept = ok ? kept + 1 : 0, ok = 0;
        if (kept > LONG_ENOUGH) { kept = 0, below = 1, stands = other >= 0 ? DEVICE : DONE, page_sound(CHOOSES); return 2; }
    } else {
        key = key_means(key, !options.confirm);         /* here they are a menu's */
        if (key == KEY_LEFT || pads & PAD_LEFT) stands = (stands + ROWS - 1) % ROWS;
        if (key == KEY_RIGHT || pads & PAD_RIGHT) stands = (stands + 1) % ROWS;
        if ((key == KEY_UP || pads & PAD_UP) && stands) stands = DEVICE;
        else if ((key == KEY_DOWN || pads & PAD_DOWN) && !stands) stands = DONE;
        ok = clicked || key == KEY_ENTER || pads & PAD_A;       /* not START: it does nothing in the game's own menus */
        if (!ok && (key == KEY_ESC || pads & PAD_B)) { page_sound(GOES_BACK), keeps(); return 1; }      /* out of here, as anywhere else: to try them again there is TEST */
        if (ok && stands == DONE) { page_sound(CHOOSES), keeps(); return 1; }
    }
    if (below != was_below) return 2;
    if (ok) {
        page_sound(CHOOSES);
        if (stands == TEST) { below = 0; return 2; }
        if (stands != REMAP) changed = 1;
        if (stands == DEVICE) turn_device(1);
        else if (stands == TYPE) buttons_set(0, shot_type(0) == 0);
        else asks = 1;
        return 2;
    }
    if (stands != was) { page_sound(MOVES); return 2; }
    if (strcmp(seen, check_device())) { snprintf(seen, sizeof seen, "%s", check_device()); return 2; }          /* a gamepad comes or goes */
    return 0;
}

/* ---- the drawing ---- */
#define DONE_IT 0xFF2FA84Fu
static void pill(float x, float y, float w, const char *s, int lit)
{
    float size = 19, wide = wide_of(s, size);
    if (wide > w - 20) size *= (w - 20) / wide;
    shape(x, y, x + w, y + 32, 16, lit ? DONE_IT : EXITS, DARK, 2, 0, 960);
    text_mid(x + w / 2, y + 16.5f, s, size, WHITE, 0);
}
/* the name of a control, on what 1P plays with */
static void control(int d, char *s, int size)
{
    int n = shot_device(), i, bit = options.pad[0][d];
    snprintf(s, size, "-");
    if (n < 0) { if (options.key[0][d]) window_key_name(options.key[0][d], s, size); }
    else for (i = 0; i < buttons_count; i++) if (bit && buttons[i].bit == bit) snprintf(s, size, "%s", pads_button(n, bit, buttons[i].name));
    upper(s);
}

static unsigned pressed(void) { return below && !asks ? 0 : shots_got(0) | (unsigned)window_slots[0] << 16; }        /* among the options the lever chooses: it is not seen there */
int check_moves(void) { return pressed() != drawn || (!below && kept); }
void check_panel(void)
{
    static const struct { float x, y; } place[5] = { { 404, 252 }, { 404, 362 }, { 506, 252 }, { 506, 362 }, { 608, 252 } };       /* as the official panel */
    unsigned b = drawn = pressed();
    int k, n = 0, right = !!(b & GOT_RIGHT) - !!(b & GOT_LEFT), low = !!(b & GOT_DOWN) - !!(b & GOT_UP), asked = asks ? shot_slot(0, asks - 1) : -1;
    float x = 222, y = 286;
    static const unsigned char has[DOES_COUNT] = { 0, 1, 2, 4, 8, 0, 16, 3, 5, 10, 28, 20, 0 };          /* A to E, a bit each */
    int all = 0;
    char s[48], name[40];

    shape(x - 62, y - 62, x + 62, y + 62, 62, EXITS, DARK, 3, 0, 960);
    x += right * 24, y += low * 24;
    shape(x - 30, y - 30, x + 30, y + 30, 30, right || low ? DONE_IT : WHITE, DARK, 3, 0, 960);
    pill(162, 380, 120, "START", b & GOT_START);
    if (!below && kept > 8) {                   /* how much is left */
        float w = 120.0f * (kept - 8) / (LONG_ENOUGH - 8);
        shape(162, 418, 282, 426, 4, EXITS, 0, 0, 0, 960), shape(162, 418, 162 + (w > 120 ? 120 : w < 8 ? 8 : w), 426, 4, CHOSEN, 0, 0, 0, 960);
    }
    for (k = 0; k < SLOTS; k++) if (b >> 16 >> k & 1) all |= has[options.does[0][k]];
    for (k = 0; k < SLOTS; k++) {
        int does = options.does[0][k], lit = b >> 16 >> k & 1 || (k < 5 && has[does] & all);
        control(shot_slots[k], name, sizeof name);
        if (k < 5) {
            const char *is = shot_name(does);
            shape(place[k].x - 38, place[k].y - 38, place[k].x + 38, place[k].y + 38, 38, lit ? DONE_IT : EXITS, k == asked ? CHOSEN : DARK, k == asked ? 6 : 3, 0, 960);
            text_mid(place[k].x, place[k].y + 1, is, strlen(is) > 1 ? wide_of(is, 24) > 62 ? 24 * 62 / wide_of(is, 24) : 24 : 40, WHITE, 0);
            text_mid(place[k].x, place[k].y + 54, name, wide_of(name, 20) > 96 ? 20 * 96 / wide_of(name, 20) : 20, WHITE, DARK);
        } else if (does != DOES_NOTHING && does != DOES_REPEATS) {              /* that one is of PRACTICE */
            snprintf(s, sizeof s, "%s : %s", name, shot_name(does));
            pill(672, 228 + 46 * n++, 164, s, lit);
        }
    }
}

static void option(int i, const char *s)
{
    int here = below && stands == i && !asks;
    float size = 25, wide = wide_of(s, size);
    if (wide > at[i].w - 40) size *= (at[i].w - 40) / wide;
    shape(at[i].x, at[i].y, at[i].x + at[i].w, at[i].y + 41, 20, here ? CHOSEN : EXITS, DARK, 3, 0, 960);
    text_mid(at[i].x + at[i].w / 2, at[i].y + 20.5f, s, size, WHITE, 0);
}
void check_draw(void)
{
    char s[140], d[80];

    page_head("BUTTON CHECK");
    if (asks) snprintf(s, sizeof s, "PRESS THE BUTTON FOR   %s", shots[asks - 1]);
    else if (other >= 0) snprintf(s, sizeof s, "THAT IS CONTROLLER %d, AND YOU PLAY WITH ANOTHER ONE : CHOOSE IT BELOW", other + 1);
    else if (below) snprintf(s, sizeof s, "CHOOSE BELOW");
    else snprintf(s, sizeof s, "PRESS EACH BUTTON : THIS IS WHAT THE FIGHT GETS");
    text_mid(480, 168, s, wide_of(s, 24) > 740 ? 24 * 740 / wide_of(s, 24) : 24, WHITE, asks || other >= 0 ? ORANGE : DARK);
    shape(110, 190, 850, 446, 16, 0xD0202020u, DARK, 2, 0, 960);
    device(d, sizeof d);
    snprintf(s, sizeof s, "CONTROLLER    %s", d);
    option(DEVICE, s), option(TYPE, type()), option(REMAP, "REMAP"), option(TEST, "TEST"), option(DONE, "OK");
    if (asks) snprintf(s, sizeof s, "%s : STOP.   %s : LEAVE IT AS IT IS", shot_device() < 0 ? "ENTER" : "START", shot_device() < 0 ? "DELETE" : "SELECT");
    else if (!below) snprintf(s, sizeof s, "HOLD %s : THE OPTIONS, AND %s", shot_device() < 0 ? "ENTER" : "START", page_back);
    else snprintf(s, sizeof s, "%s", stands == DEVICE ? "ANOTHER CONTROLLER, OR THE KEYBOARD" : stands == TYPE ? "A C E OVER B D, OR A B E OVER C D" : stands == REMAP ? "A TO E, ONE AFTER THE OTHER" : stands == TEST ? "PRESS THEM, TO SEE WHAT THE FIGHT GETS" : page_back);
    page_foot(s);
}
