/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* window_sdl.c - Linux: this version in the window of the PS2 one (united.h), that is SDL's. The controls are in options.c; F1: the menu.
 * F2 and F3: the operator's switches, TEST and SERVICE. Alone, this version has no window in Linux: it is for the tests. */
#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "system.h"
#include "gfx.h"
#include "window.h"
#include "options.h"
#include "graphics.h"
#include "shots.h"
#include "net.h"
#include "talk.h"
#include "chat.h"
#include "gpu.h"
#include "over.h"
#include "report.h"
#include "pads.h"
#include "point.h"
#include "dummy.h"
#include "place.h"
#include "united.h"
#include "keys.h"
#include "training.h"
#include "desk.h"

#define full (united->full)
static SDL_Window *win;
static int card_on;                     /* the graphics card shows the picture; if not, the processor does */
static int pads_on;
static int menu_up;
static int keys[16], key_in, key_out;
static MOUSE mouse;
int window_paused, window_passes;
int window_can_pick;

void desk_size(int *w, int *h) { SDL_GetWindowSizeInPixels(win ? win : united->window, w, h); }
void desk_show(const unsigned long *dots, int w, int h) { united->dots(dots, w, h); }
static void toggle_full(void) { united->full_screen(!full); options.fullscreen = full; }
int window_png(unsigned long *dots, int w, int h) { return desk_png(dots, w, h); }
void window_mouse(MOUSE *m) { *m = mouse; mouse.left = mouse.right = mouse.wheel = 0; }
void window_cursor(int menu) { united->pointer = menu_up = menu; }
int window_key(void) { return key_out < key_in ? keys[key_out++ & 15] : 0; }
void window_key_name(int key, char *s, int size) { desk_key_name(key, s, size); }

/* what happens to the window, from the PS2 version's file, that sees it first. The full screen, and closing it, are its own */
static int heard(unsigned what, unsigned a, long b)
{
    switch (what) {
    case DESK_TYPES: return talk_types();
    case DESK_KEY: if (a != KEY_F1) keys[key_in++ & 15] = a; break;         /* F1: window_input looks at it */
    case DESK_LETTER: if (talk_types()) keys[key_in++ & 15] = CHAT_TYPED | a; break;
    case DESK_SIZE: options.maximized = a; if (b) options.window_w = b >> 16, options.window_h = b & 0xFFFF; break;
    case DESK_MOVES: mouse.x = b >> 16; mouse.y = (short)b; break;
    case DESK_CLICK: if (a == SDL_BUTTON_LEFT) mouse.left = 1; else if (a == SDL_BUTTON_RIGHT) mouse.right = 1; break;
    case DESK_WHEEL: mouse.wheel += a ? 1 : -1; break;
    }
    return 1;
}

#define AHEAD 4                         /* frames of sound kept waiting: 67 ms */
/* The sound card's clock is not the one that paces the frames: the answer is how many samples more
 * or fewer the next frame should have to keep the queue as long as it should be. */
int window_sound(const short *data, int n)
{
    int i, waiting = desk_sound_waiting(n);

    if (n > 1024) return 0;
    if (!waiting) for (i = 0; i < AHEAD - 1; i++) desk_sound_put(0, n);
    if (waiting < AHEAD * 2 + 2) desk_sound_put(data, n);
    return waiting && waiting < AHEAD - 1 ? 2 : waiting > AHEAD + 1 ? -2 : 0;
}

void window_system(char *s, int size) { *s = 0; }           /* the PS2 version has said it */

FILE *window_pick(int what)
{
    char path[1400];

    if (!win) return 0;
    if (!desk_pick(what == PICK_ISO ? "CHOOSE YOUR PS2 DISC IMAGE: THE KING OF FIGHTERS XI, JAPAN (SLPS-25660)" : united->only_ready ? "CHOOSE YOUR COPY OF THE GAME: THE KING OF FIGHTERS XI, ATOMISWAVE" :
                   "CHOOSE YOUR ROM SET: KOFXI.ZIP", what == PICK_ISO ? ".iso" : ".zip", path, sizeof path)) return 0;
    return fopen(path, "rb");
}
void window_rest(void) { SDL_Delay(1); }
int window_ask(const char *text) { return desk_ask(text, "YES", "NO"); }
void window_error(const char *text) { desk_ask(text, "OK", 0); }

/* ---- who draws ---- */
static void picture_now(void)
{
    static const int all_of_it[4] = { 0, 0, 640, 480 };
    static unsigned long *all;
    static int room;
    int sw, sh, x, y, w, h;

    desk_size(&sw, &sh);
    if (sw < 1 || sh < 1) return;
    if (sw * sh > room) free(all), all = malloc((room = sw * sh) * sizeof *all);
    if (!all) { room = 0; return; }
    over_frame(sw, sh);
    over_place(sw, sh, &x, &y, &w, &h);
    desk_mix(all, sw, sh, gfx_screen, 640, 480, all_of_it, 0, options.filter > 2, x, y, w, h);
    desk_show(all, sw, sh);
}

/* the card goes: what was made in it goes first */
static void let_go(void)
{
    gpu_close();
    card_on = 0;
}

/* this one draws with the PS2 version's card, in its window. If it cannot, the processor draws it, and the other shows it */
static void make(int with_card)
{
    int i;

    win = united->window;
    let_go();
    for (i = 0; i < OVERS; i++) over[i].fresh = 1;
    card_on = with_card && united->drawing != DRAW_SOFTWARE && gpu_open(win);
    if (!card_on) gfx_here();
}

/* the options say another card, or the one there was has stopped */
static void another_card(int stopped)
{
    let_go();
    united->again(stopped, options.renderer, options.card);         /* said here: online, kofxi.ini is not written */
    make(1);
}

static int fresh_here;                  /* frames in which what was pressed in the other version may be held still */
void window_hide(void)
{
    if (pads_on) { pads_close(); pads_on = 0; }
    menu_up = united->pointer = 0;
}

void window_again(void)
{
    int i;

    options.fullscreen = full;
    united->pointer = 0;
    fresh_here = 3;
    key_out = key_in;
    memset(&mouse, 0, sizeof mouse);
    if (!card_on || win != united->window) make(1);
    gpu_present();                      /* the v-sync is the window's: the other version may have left its own */
    for (i = 0; i < OVERS; i++) over[i].fresh = 1;
    window_apply();
}
void window_apply(void)
{
    static int started, renderer, card, present, wide;

    if (started && !fresh_here) {       /* and not what was changed in the other version */
        if (renderer != options.renderer || card != options.card) another_card(0);
        if (present != options.present) united->present(options.present), gpu_present();
        if (wide != options.wide) united->shape(options.wide);
    }
    started = 1;
    renderer = options.renderer; card = options.card; present = options.present; wide = options.wide;
    if (options.fullscreen != full) toggle_full();
}

int window_open(void)
{
    desk_sound_open(44100);
    united->message = heard;
    united->let_go = let_go;
    window_again();
    window_can_pick = 1;
    return 1;
}

void window_show(void)
{
    static double next, second, work, shows, away;         /* ms: of the game, of the card, and when the last picture ended */
    static int frames, fps = -1, ping = -1;
    double from = report_clock(), now;
    int w, h;

    desk_size(&w, &h);
    over_fps = options.show_fps && full ? fps : -1, over_ping = ping;
    if (away) work += from - away;
    if (card_on && w && h && !gpu_show(w, h)) another_card(1);      /* minimized, there is nothing to show */
    if (!card_on) picture_now();
    united->shown();
    report_spent(SPENT_CARD, from);
    now = report_clock();
    shows += now - from;
    if (!next) next = now;
    frames++;
    if (now - second >= 1000) {
        static char title[80];
        if (second) {
            fps = (int)(frames * 1000 / (now - second) + 0.5);
            ping = net_ping();
            if (*net_says() && !net_plays()) snprintf(title, sizeof title, "The King of Fighters XI - %s", net_says());
            else if (!options.show_fps || full) snprintf(title, sizeof title, "The King of Fighters XI");
            else if (ping < 0) snprintf(title, sizeof title, "The King of Fighters XI - %d fps", fps);
            else snprintf(title, sizeof title, "The King of Fighters XI - %d fps, ping %d ms", fps, ping);
            united->title(title);
            if (card_on && !window_paused && graphics_second(fps, work / frames, shows / frames)) fprintf(stderr, "the picture is drawn %d times the board's at most\n", graphics_most());      /* too much for this card */
        }
        second = now;
        frames = 0, work = shows = 0;
    }
    next += 1000 / 59.94 * net_pace();
    now = report_clock();
    if (next > now) SDL_DelayPrecise((Uint64)((next - now) * 1e6)), now = report_clock();
    if (now - next > 100) next = now;   /* far behind: do not rush */
    away = report_clock();
}

static void read_pads(void)
{
    static int failed;
    if (!pads_on && !failed && !(pads_on = pads_open())) failed = 1;
    if (pads_on && !pads_read()) { pads_on = 0; failed = 1; }
}
unsigned long window_pad(int n) { return pads_on ? pads_held(n) : 0; }
int desk_look(void) { int closes = united->closing(); read_pads(); return !closes; }

unsigned long window_pressed[2];
unsigned char window_slots[2];

extern unsigned short g_scene_number;       /* 0x303: the fight */
void window_input(void)
{
    /* the board's bits. Its buttons are SHOT 1 to 5; the game's setup has A, C, E on the first row
     * and B, D on the second. And what each thing of the console's KEY SETTING is here (shots.h) */
    enum { A = 0x10, B = 0x80, C = 0x20, D = 0x100, E = 0x40, START = 0x8000 };
    static const unsigned long ways[4] = { 1, 2, 4, 8 };
    static const unsigned long shots[DOES_COUNT] = { 0, A, B, C, D, 0, E, A | B, A | C, B | D, C | D | E, C | E, 0 };
    static int before[2], released = 1;
    int i, k, here, enter, any = 0;

    if (!desk_look()) { options_save(); exit(0); }
    here = SDL_GetKeyboardFocus() == win;
    {                                       /* what is written to the others is not for the game, nor the key that ends it */
        static int writing;
        if (talk_types()) writing = 1;
        else if (writing && !((desk_held(KEY_ENTER) || desk_held(KEY_ESC)))) writing = 0;
        if (writing) here = 0;
    }
    {                                       /* F1 always opens the menu, whichever way the keys come */
        static int f1;
        int now = desk_held(KEY_F1);
        if (!here) now = 0;
        if (fresh_here) fresh_here--, f1 = 1;      /* what was pressed in the other version is not for this one */
        if (now && !f1) keys[key_in++ & 15] = KEY_F1;
        f1 = now;
    }
    point_held = dummy_held = place_held = 0;
    enter = here && desk_held(KEY_ENTER) && !desk_held(0x12);
    for (i = 0; i < 2; i++) for (k = 0; k < DO_COUNT; k++) if (options.key[i][k] == KEY_ENTER) enter = 0;
    for (i = 0; i < 2; i++) {
        unsigned long p = window_pad(!i && net_on() ? shot_device() : options.device[i] - 1), b = p & 15;
        int coin = 0, taunt = 0, slots = 0;

        for (k = 0; k < DO_COUNT; k++) {
            if (k == DO_POINT) { if (p & options.pad[i][k]) point_held = 1; continue; }
            if (k == DO_PLACE) { if (p & options.pad[i][k]) place_held = 1; continue; }
            if (k == DO_TAPE) { if (p & options.pad[i][k]) dummy_held = 1; continue; }
            if ((k >= DO_A && p & options.pad[i][k]) ||
                (here && options.key[i][k] && desk_held(options.key[i][k]))) {
                if (k < DO_A) b |= ways[k];
                else if (k == DO_START) b |= START;
                else if (k == DO_COIN) { coin = 1; b |= 0x10000; }
                else for (int slot = 0; slot < SLOTS; slot++) if (shot_slots[slot] == k) {
                    b |= shots[options.does[i][slot]], slots |= 1 << slot;
                    if (options.does[i][slot] == DOES_TAUNT) taunt = 1;
                }
            }
        }
        if (!i && enter) b |= enter_picks(0) ? A : START;           /* what one tries first */
        b = window_lever(i, b);
        if (b || coin || taunt) any = 1;
        if (released && coin && !before[i] && port_coin[i] < 9) port_coin[i]++;
        before[i] = coin;
        port_pad[i] = window_pressed[i] = b, window_slots[i] = slots;
        if (taunt && g_scene_number == 0x303 && (net_on() || training_people() >> i & 1)) port_pad[i] |= START;     /* in the fight START is that; anywhere else it would be START */
    }
    /* what was pressed in the menu is not for the game: not until all is let go */
    if (window_passes) released = 1, window_passes = 0;
    else if (window_paused) released = 0;
    else if (!any) released = 1;
    port_switch = 0;
    if (here && desk_held(KEY_F1 + 1)) port_switch |= SWITCH_TEST;
    if (here && desk_held(KEY_F1 + 2)) port_switch |= SWITCH_SERVICE;
    if (!released) port_pad[0] = port_pad[1] = port_switch = 0;
}
