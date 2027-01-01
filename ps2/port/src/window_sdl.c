/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* window_sdl.c - Linux: the window, the controls and the time of each frame, through SDL (window_win32.c is Windows'). All of it in the game's thread. The card is
 * Vulkan's; without one the processor draws, and what it draws goes to the window as it is. */
#ifdef WITH_SDL
#define SDL_MAIN_HANDLED
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/utsname.h>
#include <time.h>
#include <unistd.h>
#include "lever.h"
#include "port.h"
#include "options.h"
#include "graphics.h"
#include "shots.h"
#include "over.h"
#include "menu.h"
#include "update.h"
#include "pads.h"
#include "window.h"
#include "portraits.h"
#include "curtain.h"
#include "hd.h"
#include "netplay.h"
#include "hall.h"
#include "watch.h"
#include "place.h"
#include "dummy.h"
#include "point.h"
#include "united.h"
#include "desk.h"

#define TITLE "The King of Fighters XI"
#define SHAPE(h) (options.wide ? (h) * 16 / 9 : (h) * 4 / 3)
extern u32 gs_picture[], gs_width, gs_height;
extern u16 port_pad[2];
extern char port_from[];                    /* main.c: the folder it was started from */
extern char **port_said;                    /* and how */

static SDL_Window *win;
static int full, closing, menu_shown;
static int sound_gaps, fps_now = -1;
static int keys[16], key_in, key_out;
static MOUSE mouse;
static char card_name[180];
static int sdl, chosen, drawing;            /* the card draws and shows (card_sdl.c); what the option said */
static int holding, released = 1;           /* the game waits; what was pressed in the menu has been let go */
static int change;                          /* to the other version */
static UNITED u;                            /* the arcade version: it draws in this window, with this card */
static int drawn;                           /* the window has had a picture of the game */
static double opened;

double window_clock(void)                   /* the same one as the arcade version's report_clock */
{
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec * 1e3 + t.tv_nsec / 1e6;
}
void desk_size(int *w, int *h) { *w = *h = 0; if (win) SDL_GetWindowSizeInPixels(win, w, h); }

static int pointer_seen(void) { return !full || (port_elsewhere ? u.pointer : menu_shown); }
static void pointer(void)
{
    static int now = 1;
    if (now == pointer_seen()) return;
    if ((now = pointer_seen())) SDL_ShowCursor(); else SDL_HideCursor();
}
static void put_full(int yes)
{
    if (yes == full) return;
    SDL_SetWindowFullscreen(win, yes);
    options.fullscreen = full = u.full = yes;
    pointer();
}
/* its other shape: as high as it is, if the screen lets it */
static void put_shape(void)
{
    SDL_Rect r;
    int w, h;

    if (full) return;
    SDL_RestoreWindow(win);
    SDL_GetWindowSize(win, &w, &h);
    if (SDL_GetDisplayUsableBounds(SDL_GetDisplayForWindow(win), &r) && SHAPE(h) > r.w) h = options.wide ? r.w * 9 / 16 : r.w * 3 / 4;
    SDL_SetWindowSize(win, SHAPE(h), h);
}

/* ---- what happens to the window ---- */
static void pressed(int key) { if (port_elsewhere && u.message) u.message(DESK_KEY, key, 0); else keys[key_in++ & 15] = key; }
static int types(void) { return port_elsewhere ? u.message && u.message(DESK_TYPES, 0, 0) : netplay_types(); }
static void letters(const char *s)          /* UTF-8; those that the port has are the first 256 */
{
    for (; *s; s++) {
        int c = (unsigned char)*s;
        if ((c & 0xE0) == 0xC0 && s[1]) c = (c & 31) << 6 | (*++s & 63);
        else if (c & 0x80) continue;
        if (!((c >= ' ' && c <= '~') || (c > 0xA0 && c < 256))) continue;
        if (port_elsewhere && u.message) u.message(DESK_LETTER, c, 0); else keys[key_in++ & 15] = KEY_TYPED | c;
    }
}
static void pump(void)
{
    static int writing;
    SDL_Event e;
    int t = types(), k;
    float dense = SDL_GetWindowPixelDensity(win);

    if (t != writing) { if ((writing = t)) SDL_StartTextInput(win); else SDL_StopTextInput(win); }
    while (SDL_PollEvent(&e)) switch (e.type) {
    case SDL_EVENT_QUIT:
    case SDL_EVENT_WINDOW_CLOSE_REQUESTED: closing = 1; break;
    case SDL_EVENT_KEY_DOWN:
        k = desk_key(e.key.scancode);
        if (!k) break;
        if (k == KEY_ENTER && e.key.mod & SDL_KMOD_ALT) { if (!e.key.repeat) put_full(!full); break; }
        if (k == 0x7A) { if (!e.key.repeat) put_full(!full); break; }        /* F11 */
        if (k == 'V' && e.key.mod & SDL_KMOD_CTRL) { if (!e.key.repeat && !port_elsewhere) pressed(KEY_PASTE); break; }
        if (t && (k == 0x20 || (k >= '0' && k <= 'Z') || (k >= 0x60 && k <= 0x6F) || k >= 0xBA)) break;        /* it comes as a letter */
        if (!e.key.repeat || (k >= KEY_LEFT && k <= KEY_DOWN) || k == KEY_F12 || (k == KEY_BACKSPACE && t)) pressed(k);       /* these repeat */
        break;
    case SDL_EVENT_TEXT_INPUT: if (t) letters(e.text.text); break;
    case SDL_EVENT_WINDOW_RESIZED:
    case SDL_EVENT_WINDOW_MAXIMIZED:
    case SDL_EVENT_WINDOW_RESTORED:
        {
            SDL_WindowFlags f = SDL_GetWindowFlags(win);
            int w, h;
            if (full || f & (SDL_WINDOW_FULLSCREEN | SDL_WINDOW_MINIMIZED)) break;
            options.maximized = (f & SDL_WINDOW_MAXIMIZED) != 0;
            if (!options.maximized) SDL_GetWindowSize(win, &w, &h), options.window_w = w, options.window_h = h;
            if (port_elsewhere && u.message) u.message(DESK_SIZE, options.maximized, options.maximized ? 0 : (long)w << 16 | h);
        }
        break;
    case SDL_EVENT_MOUSE_MOTION:
        mouse.x = e.motion.x * dense, mouse.y = e.motion.y * dense;
        if (port_elsewhere && u.message) u.message(DESK_MOVES, 0, (long)mouse.x << 16 | (mouse.y & 0xFFFF));
        break;
    case SDL_EVENT_MOUSE_BUTTON_DOWN:
        if (port_elsewhere && u.message) u.message(DESK_CLICK, e.button.button, 0);
        else if (e.button.button == SDL_BUTTON_LEFT) mouse.left = 1;
        else if (e.button.button == SDL_BUTTON_RIGHT) mouse.right = 1;
        break;
    case SDL_EVENT_MOUSE_WHEEL:
        if (!e.wheel.y) break;
        if (port_elsewhere && u.message) u.message(DESK_WHEEL, e.wheel.y > 0, 0); else mouse.wheel += e.wheel.y > 0 ? 1 : -1;
        break;
    }
}

void window_quit(void) { port_save_closes(), options_save(); exit(0); }
void window_again(void) { holding = released = 0, port_save_closes(), options_save(), port_restart(); }
/* the new version, in this one's place: for who started it, it is the same program */
void window_other(void)
{
    char here[1024];

    if (!port_elsewhere) options_save();    /* the arcade version has saved them already, and it knows more of what is of both */
    ini_wait();
    if (!getcwd(here, sizeof here)) *here = 0;
    setenv("KOFXI_SAME_LOG", "1", 1);
    if (*port_from && chdir(port_from)) {}
    execv(update_file(), port_said);
    if (*here && chdir(here)) {}
    unsetenv("KOFXI_SAME_LOG");
    port_log("the new version does not start: %s\n", update_file());
}

/* another in its place: what Vulkan has drawn in is of no use to the processor */
static int make(void)
{
    int w = options.window_w >= 320 && options.window_h >= 240 ? options.window_w : SHAPE(720), h = options.window_w >= 320 && options.window_h >= 240 ? options.window_h : 720;
    SDL_WindowFlags f = SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY | (full ? SDL_WINDOW_FULLSCREEN : options.maximized ? SDL_WINDOW_MAXIMIZED : 0);

    if (win) SDL_DestroyWindow(win);
    if (!(win = SDL_CreateWindow(TITLE, w, h, f))) return port_log("no window: %s\n", SDL_GetError()), 0;
    SDL_SetWindowMinimumSize(win, 320, 240);
    desk_icon(win);
    return 1;
}

/* A graphics driver may bring the program down when it starts, every time. While it starts there is a file that says so: if it is there at
 * the beginning, it did, and from then on the processor draws. */
#define STARTING "kofxi-ps2.tmp"
static int proving;                         /* frames until the card is taken for good */
static void leaving(void) { if (proving) remove(STARTING); }
static void prove(int who)
{
    FILE *f = fopen(STARTING, "w");
    if (f) fprintf(f, "%d\n", who), fclose(f), proving = 30;
}

int window_renderer(void) { return chosen; }
static int card_was;                        /* options.card, of the one that draws */
static void card(int stopped)               /* who draws and shows. stopped: Vulkan did, in the middle */
{
    FILE *f;

    if (options.renderer == BY_DIRECT3D || options.renderer == BY_OPENGL) options.renderer = BY_AUTO;       /* a kofxi.ini from Windows */
    if (!stopped && (f = fopen(STARTING, "r"))) {
        fclose(f), remove(STARTING);
        if (options.renderer != BY_SOFTWARE) {
            options.renderer = BY_SOFTWARE;
            port_log("the graphics card brought the game down when it started: from now on, SOFTWARE\n");
            options_save();
        }
    }
    { static int said; if (!said++) atexit(leaving); }
    chosen = options.renderer, card_was = options.card;
    if (!stopped && chosen != BY_SOFTWARE) {
        prove(BY_VULKAN);
        if (!(sdl = sdl_open(win, 0, chosen == BY_VULKAN, options.resolution ? options.resolution : 1)) && sdl_took) make();
    }
    if (sdl) gs_card = 1, drawing = BY_VULKAN, snprintf(card_name, sizeof card_name, "%s", sdl_name), port_log("drawn by %s\n", card_name), gs_card_new();
    else drawing = BY_SOFTWARE, port_log("drawn by the processor\n");
    if (!sdl && proving) proving = 0, remove(STARTING);
}
static void another_card(int stopped)
{
    int i;

    if (stopped) port_log("the graphics card has stopped\n");
    if (proving) proving = 0, remove(STARTING);         /* the one that goes did start */
    if (u.let_go) u.let_go();                           /* it has things of its own there */
    if (sdl) sdl_none(), sdl = 0;
    gs_card = 0;
    make();
    card(stopped);
    for (i = 0; i < OVERS; i++) over[i].fresh = 1;
}
int window_restart(void)                    /* the option RENDERER, if it is another one now. 1: all that the card had is new */
{
    if (options.renderer == BY_DIRECT3D || options.renderer == BY_OPENGL) options.renderer = BY_AUTO;
    if (options.renderer == drawing || (options.renderer == BY_AUTO && drawing == BY_VULKAN)) chosen = options.renderer;     /* it is what draws now */
    if (options.renderer == chosen) return 0;
    another_card(0);
    return 1;
}

/* what the processor has drawn, all of the window; the first line first */
void desk_show(const unsigned long *dots, int w, int h)
{
    SDL_Surface *to, *from;

    if (sdl) { sdl_dots((const u32 *)dots, w, h); return; }
    if (!(to = SDL_GetWindowSurface(win)) || !(from = SDL_CreateSurfaceFrom(w, h, SDL_PIXELFORMAT_XRGB8888, (void *)dots, w * 4))) return;
    SDL_BlitSurface(from, 0, to, 0);
    SDL_DestroySurface(from);
    SDL_UpdateWindowSurface(win);
}

#define AHEAD 4                             /* frames of sound kept waiting: 67 ms */
int window_sound(const short *data, int n)
{
    int i, waiting;

    if (n > SOUND_MOST || placing || port_frames < port_fast || port_to_menu) return 0;
    if (options.speed) data = 0;            /* slower, there is not enough for all the time there is */
    if (data && curtain > 0 && !change) {   /* back from the other version: the music comes with the picture */
        static short low[SOUND_MOST][2];
        for (i = 0; i < n * 2; i++) low[0][i] = data[i] * (curtain < 1 ? 1 - curtain : 0);
        data = low[0];
    }
    waiting = desk_sound_waiting(n);
    if (!waiting) for (i = 0, sound_gaps++; i < AHEAD - 1; i++) desk_sound_put(0, n);
    if (waiting < AHEAD * 2 + 2) desk_sound_put(data, n);
    /* a computer that cannot keep up: longer frames of sound, so that it goes on without gaps */
    return waiting < 1 ? SOUND_MOST - 802 : waiting < 2 ? 100 : waiting < AHEAD - 1 ? 2 : waiting > AHEAD + 1 ? -2 : 0;
}

static void computer(void)                  /* for the log */
{
    char s[300], name[200] = "?", system[200] = "Linux", *c;
    const SDL_DisplayMode *m = SDL_GetDesktopDisplayMode(SDL_GetPrimaryDisplay());
    struct utsname is;
    FILE *f;

    if ((f = fopen("/proc/cpuinfo", "r"))) {
        while (fgets(s, sizeof s, f)) if (!strncmp(s, "model name", 10) && (c = strchr(s, ':'))) { c[strcspn(c, "\n")] = 0; snprintf(name, sizeof name, "%s", c + 2); break; }
        fclose(f);
    }
    if ((f = fopen("/etc/os-release", "r"))) {
        while (fgets(s, sizeof s, f)) if (!strncmp(s, "PRETTY_NAME=", 12)) { s[strcspn(s, "\n")] = 0; snprintf(system, sizeof system, "%s", s + 12); break; }
        fclose(f);
    }
    if (uname(&is)) *is.release = 0;
    port_log("%s, %s; %s, %d threads, %d MB; screen %dx%d at %.0f Hz, by %s\n", system, is.release, name, SDL_GetNumLogicalCPUCores(), SDL_GetSystemRAM(), m ? m->w : 0, m ? m->h : 0, m ? m->refresh_rate : 0, SDL_GetCurrentVideoDriver());
}

/* for the log: what each part of the start takes */
void window_took(const char *what)
{
    static double before;
    double now = window_clock();

    if (!before) before = opened;
    if (now - before > 20) port_log("   %.0f ms: %s\n", now - before, what);
    before = now;
}

int window_open(void)
{
    desk_libraries();
    SDL_SetMainReady();
    SDL_SetHint(SDL_HINT_VIDEO_ALLOW_SCREENSAVER, "0");
    SDL_SetHint(SDL_HINT_NO_SIGNAL_HANDLERS, "1");
    SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "x11,wayland");       /* the first one shows what the processor draws too; what is in the environment goes before */
    SDL_SetAppMetadata(TITLE, 0, "io.github.letramchi.kofxi-united");
    if (!SDL_Init(SDL_INIT_VIDEO)) return port_log("SDL: %s\n", SDL_GetError()), 0;
    computer();
    desk_sound_open(SOUND_RATE);
    if (port_full < 0 && desk_console()) port_full = 1;     /* there, there are no windows */
    full = u.full = port_full >= 0 ? port_full : options.fullscreen;
    if (!make()) return 0;
    SDL_SyncWindow(win);
    pointer(), pump();
    opened = window_clock();
    card(0);
    window_took("the graphics card");
    return 1;
}
int window_png(unsigned long *dots, int w, int h) { return desk_png(dots, w, h); }

/* 4:3, as wide or as high as the window lets it */
static void show(void)
{
    int w, h, x, y, sw, sh;
    static int lost;

    desk_size(&sw, &sh);
    if (sw < 1 || sh < 1 || !gs_width) return;
    if (!menu_shown && !holding && window_restart()) lost = 2;      /* RENDERER was changed: as the menu goes, for the reason below */
    if (sw * 3 > sh * 4) h = sh, w = h * 4 / 3; else w = sw, h = w * 3 / 4;
    x = (sw - w) / 2, y = (sh - h) / 2;
    over_frame(sw, sh, options.show_fps && full ? fps_now : -1);
    menu_draw(sw, sh);
    if (gs_card) {
        static int seen;
        int n = options.resolution ? options.resolution : (h + 479) / 480;
        card_flush();
        n = n < 1 ? 1 : !options.resolution && n > graphics_most() ? graphics_most() : n;
        if (!menu_shown && !holding && n != card_times()) {      /* it loses the pictures: not while the game waits, and the last one stays on the screen until there are new ones */
            if (seen) lost = 2;
            card_size(n);
        }
        seen = 1;
    }
    if (lost) { lost--; return; }
    if (sdl) {
        if (!sdl_show(sw, sh, x, y, w, h)) another_card(1);
    } else {
        static unsigned long *all;
        static int room;
        if (sw * sh > room) free(all), all = malloc((room = sw * sh) * sizeof *all);
        if (!all) { room = 0; return; }
        desk_mix(all, sw, sh, gs_picture, gs_width, gs_height, gs_view, 1, options.filter > 2, x, y, w, h);
        desk_show(all, sw, sh);
    }
}

/* ---- keys, mouse and gamepads ---- */
void window_copy(const char *text) { SDL_SetClipboardText(text); }
int window_paste(char *text, int size)
{
    char *s = SDL_GetClipboardText();
    snprintf(text, size, "%s", s ? s : "");
    SDL_free(s);
    return *text != 0;
}
int window_key(void) { return key_out != key_in ? key_in - key_out > 16 ? (key_out = key_in, 0) : keys[key_out++ & 15] : 0; }
void window_mouse(MOUSE *m) { *m = mouse; mouse.left = mouse.right = mouse.wheel = 0; }
void window_cursor(int menu) { menu_shown = menu; pointer(); }
void window_apply(void)
{
    static int before = -1, present;

    if (sdl && present != options.present) sdl_present();
    present = options.present;
    if (options.fullscreen != full) put_full(options.fullscreen);
    if (before >= 0 && before != options.wide) put_shape();
    before = options.wide;
}
const char *window_card(void) { return gs_card ? card_name : 0; }
void window_key_name(int key, char *s, int size) { desk_key_name(key, s, size); }

static int pads_on;
static void read_pads(void)
{
    static int failed;
    if (!pads_on && !failed && !(pads_on = pads_open())) failed = 1;
    if (pads_on && !pads_read()) pads_on = 0, failed = 1;
}
unsigned long window_pad(int n) { return pads_on ? pads_held(n) : 0; }
int desk_look(void) { pump(), read_pads(); return !closing; }

/* of two opposite directions, what the game gets: as the arcade port */
static unsigned lever(int player, unsigned b)
{
    static const unsigned both[2] = { 0x50, 0xA0 };
    static unsigned before[2], last[2];     /* last: of each pair, the one that came last */
    static LEVER levers[2];
    unsigned was = before[player], fresh = b & ~was;
    int i;

    before[player] = b & 0xF0;
    for (i = 0; i < 2; i++) {
        unsigned pair = both[i];
        if ((fresh & pair) == pair) last[player] &= ~pair;      /* both in the same frame: neither */
        else if (fresh & pair) last[player] = (last[player] & ~pair) | (fresh & pair);
        if ((b & pair) != pair) continue;
        b &= ~pair;
        if (options.socd == 1 && !i) b |= 0x10;
        if (options.socd == 2) b |= last[player] & pair;
    }
    return lever_passes(&levers[player], b, 0x40, 0x80, 0x20);
}

unsigned window_pressed[2];
unsigned char window_slots[2];

static void controls(void)
{
    /* the console's bits. A square, B cross, C triangle, D circle, E R1: as the game has them */
    static const u16 bits[DO_COUNT] = { 0x10, 0x40, 0x80, 0x20, 0x8000, 0x4000, 0x1000, 0x2000, 0x800, 8, 1, 0x400, 0x100, 0x200, 0, 0, 0 };
    static const u8 ways[4] = { 0x10, 0x40, 0x80, 0x20 };       /* up, down, left, right */
    static int enter = 1;
    int here = SDL_GetKeyboardFocus() == win && !desk_held(0x12), i, k, any = 0, esc;

    read_pads();
    for (enter = 1, i = 0; i < 2; i++) for (k = 0; k < DO_COUNT; k++) if (options.key[i][k] == KEY_ENTER) enter = 0;
    dummy_held = place_held = point_held = 0;
    for (i = 0; i < 2; i++) {
        unsigned long p = window_pad(!i && netplay_checks() ? shot_device() : options.device[i] - 1);
        unsigned b = 0;

        for (k = 0; k < 4; k++) if (p >> k & 1) b |= ways[k];
        for (k = 0; k < DO_COUNT; k++)
            if ((k >= DO_A && p & options.pad[i][k]) || (here && options.key[i][k] && desk_held(options.key[i][k]))) b |= bits[k];
        if (p & options.pad[i][DO_POINT]) point_held = 1;
        if (p & options.pad[i][DO_TAPE]) dummy_held = 1;
        if (p & options.pad[i][DO_PLACE]) place_held = 1;
        b = lever(i, b);
        any |= b, window_pressed[i] = b;
        for (window_slots[i] = k = 0; k < SLOTS; k++) if (b & bits[shot_slots[k]]) window_slots[i] |= 1 << k;
        port_pad[i] = port_confirm(i, b);
        if (i) continue;
        enter = enter && here && desk_held(KEY_ENTER), esc = here && desk_held(KEY_ESC);      /* what one tries first */
        if (enter) window_pressed[0] |= 8;
        any |= enter | esc;
        port_pad[0] = port_keyboard(port_pad[0], enter, esc);
    }
    /* what was pressed in the menu is not for the game: not until all is let go */
    if (holding) released = 0; else if (!any) released = 1;
    if (curtain > 0.5f) released = 0;       /* nor what was pressed in the other version: a gamepad opened again takes a while to say that it is held */
    if (netplay_checks()) port_pad[0] = port_pad[1] = 0;    /* what is tried is not for the game, that goes on behind */
    if (!released) port_pad[0] = port_pad[1] = dummy_held = place_held = point_held = 0;
}

/* The arcade version (`arcade/`) is in this same program: its whole port in one object, made by its own Makefile, with sound and gamepads of its
 * own. It draws in this window, with this card's device (or, with OpenGL, a context of its own), and this game waits meanwhile, as it was. */
void window_arcade(void) { netplay_forget(); change = 1; }
int window_alone;                           /* --arcade */
static struct { NETLINE line; char name[28], file[60]; int set, now, ready, replay, watch, begins_n; void *begins; HALL_IS room; } match;      /* a player waits, the files are asked for, or a fight is to be seen: one that is kept, or one that is being played */
void window_match(const NETLINE *line, const char *name, int set)
{
    match.line = *line;
    snprintf(match.name, sizeof match.name, "%s", name);
    match.set = set, match.now = 1;
    change = 1;
}
int window_match_begins(void) { return match.now && change; }
void window_match_ready(void) { match.ready = 1; change = 1; }
void window_replay(const char *file)
{
    snprintf(match.file, sizeof match.file, "replays/%s", file);
    match.replay = change = 1;
}
void window_watch(const void *begins, int n, const void *room)
{
    free(match.begins);
    if (!(match.begins = malloc(n))) return;
    memcpy(match.begins, begins, n), match.begins_n = n;
    memcpy(&match.room, room, sizeof match.room);
    match.watch = change = 1;
}
static int is_file(const char *name) { return !access(name, F_OK); }
int window_match_there(void) { return is_file("data/atomiswave") && is_file("data/atomiswave/guest"); }
static int with_files = 1;                  /* the PS2 version's are there */
static void whose(void)                     /* what it draws with */
{
    u.window = win, u.full = full, u.drawing = drawing;
    u.device = sdl ? sdl_device() : 0, u.sdl = sdl ? sdl_window() : 0;
}
static void arcade_full(int yes) { put_full(yes); }
static void arcade_shape(int wide) { options.wide = wide, put_shape(); }
static void arcade_title(const char *text) { SDL_SetWindowTitle(win, text); }
static int arcade_closing(void) { pump(); return closing; }          /* it asks each frame */
static void arcade_present(int how) { options.present = how; if (sdl) sdl_present(); }
static void arcade_shown(void)
{
    drawn = 1;
    if (proving && !--proving) remove(STARTING);
    pointer();
}
static void arcade_again(int stopped, int renderer, int which)
{
    options.renderer = renderer == BY_DIRECT3D || renderer == BY_OPENGL ? BY_AUTO : renderer, options.card = which;
    if (stopped && sdl) another_card(1);
    else if (!stopped && which == card_was && (options.renderer == drawing || (options.renderer == BY_AUTO && drawing == BY_VULKAN))) chosen = options.renderer;      /* it is what draws now */
    else another_card(0);
    whose();
}
static const char *match_said(void) { return u.said; }
/* 0: he comes back from it; otherwise why he could not go */
static const char *window_arcade_go(void)
{
    const char *wrong;

    port_save_closes();                     /* the program may end there */
    window_restart();                       /* chosen in the menu just before: the arcade version takes the one that draws */
    if (pads_on) pads_close(), pads_on = 0;
    u.net = match.now ? &match.line : 0, u.name = match.name, u.set = match.set, u.only_ready = match.ready, u.alone = window_alone, u.replay = match.replay ? match.file : 0, u.said[0] = 0;
    u.hall = &hall_here, u.begins = match.watch ? match.begins : 0, u.begins_n = match.begins_n, u.room = &match.room;
    u.full_screen = arcade_full, u.shape = arcade_shape, u.title = arcade_title, u.closing = arcade_closing, u.present = arcade_present, u.sized = sdl_sized, u.shown = arcade_shown;
    u.again = arcade_again, u.dots = desk_show, u.pointer = 0, whose();
    u.find = disc_place, u.read = disc_as_it_was, u.people = with_files, u.save = ini_save, u.saved = ini_wait, u.news = menu_news, u.news_go = menu_news_go, u.start_new = window_other;
    options_save();
    port_log("to the arcade version\n");
    if (gs_card && !proving) prove(drawing);        /* it brings the driver work it has not done yet */
    port_elsewhere = portraits_rest = 1;    /* and nothing of this version's works behind the other */
    wrong = (ini_wait(), atomiswave_run(&u));
    port_elsewhere = portraits_rest = 0;
    port_log("back from the arcade version%s%s\n", wrong && *wrong ? ": " : "", wrong ? wrong : "");
    return wrong;
}
/* The window has the arcade's last picture, all black, until this one shows its own */
static void window_arcade_back(const char *wrong)
{
    options_load();
    port_buttons_loaded();
    options.fullscreen = full;
    window_cursor(menu_shown);
    window_apply();
    if (wrong && *wrong) window_error(wrong);
}
int window_arcade_first(void)
{
    with_files = 0;
    window_arcade_back(window_arcade_go());
    with_files = 1;
    return !closing;
}
#define DARK_MOST 45
static double seen_from;                /* coming from the arcade version, for the log */
static int dark;                        /* frames it may still be in black: a few until the game has drawn, and then until the HD that it asks for is there */
static void window_seen_again(const char *wrong)
{
    seen_from = window_clock();
    curtain = 1;                        /* the arcade version has left in black: this one comes from it. It was left in black too (one_frame): the window has what it had until there is another picture */
    dark = DARK_MOST;
    window_arcade_back(wrong);
    show();
}

/* a frame that is much longer than the others is seen: where its time went, for the log. before: with the system and what is pressed, since the last one was shown */
static void stood(double before, double game, double shows)
{
    static int lines;
    double all = before + game + shows;

    if (all > 45 && drawn && curtain < 1 && port_frames > 60 && !options.speed && lines < 200) {
        lines++;
        port_log("SLOW, frame %u, scene %03X%s: %.0f ms. The game %.0f (files %.0f, HD texts to the card %.0f), to show it %.0f, the window and the controls %.0f\n", port_frames, *(volatile u16 *)0x9BDAB0,
                 holding ? ", in the menu" : netplay_on() ? ", in NETPLAY" : "", all, game, port_files_ms, gs_hd_ms, shows, before);
        if (lines == 200) port_log("no more slow frames will be written\n");
    }
    port_files_ms = gs_hd_ms = 0;
}

static void one_frame(void)
{
    static double next, second, began, ended, work, worst, showing, away;
    static int shown, seconds;
    const double tick = 1001 / 60.0 * 4 / (4 - options.speed);       /* 59.94 a second, or slower */
    double t, t0 = window_clock();
    static char title[80];

    if (port_frames <= 1 && !drawn) window_took("the game, to its first frame");
    show();
    if (gs_width && gs_height) {
        if (!drawn) port_log("the first picture: frame %u, %.0f ms after the window\n", port_frames, window_clock() - opened);
        drawn = 1;
    }
    if (proving && !--proving) remove(STARTING);
    t = window_clock();
    if (began) work += t0 - began, showing += t - t0;
    if (began && t - began > worst) worst = t - began;
    if (began) stood(ended ? began - ended : 0, t0 - began, t - t0);
    if (t - next > tick * 4 || next - t > tick * 4) next = t;
    if (!gs_width || !gs_height) next = t;                  /* the console starts and has no picture yet: nothing to wait for */
    if (t < next) SDL_DelayPrecise((Uint64)((next - t) * 1e6)), t = window_clock();
    next += tick;
    shown++;
    ended = t;
    if (t - second >= 1000) {
        int fps = (int)(shown * 1000 / (t - second) + 0.5);
        fps_now = fps;
        snprintf(title, sizeof title, options.show_fps ? TITLE " - %d fps" : TITLE, fps);
        SDL_SetWindowTitle(win, title);
        if (gs_card && !holding && graphics_second(fps, work / shown, showing / shown)) port_log("the picture is drawn %d times the console's at most\n", graphics_most());     /* too much for this card */
        if ((fps < 59 && !options.speed) || seconds++ % 10 == 0)       /* for the log: where the time goes */
            port_log("frame %u: %d fps; %.1f ms to draw, %.1f to show, the worst %.1f; %d gaps in the sound; %.0f ms with the window; %d faces being made\n", port_frames, fps, work / shown, showing / shown, worst, sound_gaps, away, portraits_making());
        if (gs_card && (fps < 59 || seconds % 10 == 1)) port_log("   each frame: %u batches, %u new textures of %u thousand dots; %d times the console's\n", card_count[0] / shown, card_count[1] / shown, card_count[2] / shown / 1000, card_times());
        memset(card_count, 0, sizeof card_count);
        away = work = showing = worst = 0;
        second = t, shown = 0;
    }
    t0 = window_clock();
    pump();
    if (closing) port_save_closes(), options_save(), exit(0);
    if (change && !u.left) u.left = window_clock();
    if (change && gs_width && port_frames > 1 && curtain < 1) {     /* first to black: the game goes on under it, with its sound. A match or a replay is not kept waiting by its menu: only the picture */
        do {
            curtain += 1 / 12.0f;
            if (curtain > 0.99f) curtain = 1;
            if (curtain == 1 || match.now || match.ready || match.replay || match.watch) show();
            if (match.now || match.ready || match.replay || match.watch) window_sound(0, SOUND_RATE / 60), SDL_Delay(16);
        } while (curtain < 1 && (match.now || match.ready || match.replay || match.watch));
    }
    if (change && (curtain >= 1 || !gs_width || port_frames <= 1)) {        /* to the other version, and back: nothing of the time between is this one's */
        const char *wrong;
        char why[160] = "";
        change = 0;
        wrong = window_arcade_go();
        u.left = 0;
        sound_effects_end();                /* the one of choosing it was cut as this one stopped: its end is not to be heard now */
        released = 0, next = second = began = ended = work = showing = worst = shown = 0;
        if (match.now || match.replay || match.watch) snprintf(why, sizeof why, "%s", wrong && *wrong ? wrong : match_said());
        if (match.now || match.ready || match.replay || match.watch) wrong = 0, match.ready = 0;        /* netplay.c says it */
        if (!wrong && *(volatile u16 *)0x9BDAB0 != 0x202) port_to_menu = 1, port_restart();         /* the main menu: black until it is ready */
        window_seen_again(wrong);
        if (match.now) match.now = 0, netplay_back(why, &match.line);
        if (match.watch) match.watch = 0, netplay_watched(why);
        if (match.replay) match.replay = 0, watch_back(why);
    }
    controls();
    if (change) port_pad[0] = port_pad[1] = 0, released = 0;
    began = window_clock();
    if (began - t0 > away) away = began - t0;
}

void window_text(const char *text) { puts(text); }
/* the only thing on the screen before the game: its files are being taken */
int window_progress(int percent)
{
    static double last;
    double now = window_clock();

    if (now - last < 40 && percent < 100) return !closing;
    last = now;
    pump();
    desk_says("TAKING THE GAME'S FILES FROM YOUR DISC IMAGE", "ONLY ONCE: AFTERWARDS THE IMAGE IS NOT NEEDED", percent);
    return !closing;
}
void window_frame(void)
{
    if (port_to_menu && *(volatile u16 *)0x9BDAB0 == 0x202 && ++port_to_menu > 30) {      /* it has come in: from here on it is seen */
        port_to_menu = 0;
        if (gs_card) card_flush();
        window_seen_again(0);
    }
    if (placing || port_to_menu || port_frames < port_fast) {                        /* on the way to the start positions: as fast as it can, and nothing is shown */
        if (gs_card) card_flush();
        port_pad[0] = port_pad[1] = 0;
        pump();
        if (closing) port_save_closes(), options_save(), exit(0);
        return;
    }
    if (change) {}                          /* it goes to black: one_frame */
    else if (curtain >= 1 && dark > 0 && (dark > DARK_MOST - 3 || hd_busy() || gs_hd_waits())) dark--;
    else if (curtain > 0 && curtain == 1 && seen_from) port_log("from the arcade version to the first picture: %.0f ms\n", window_clock() - seen_from), seen_from = 0, curtain -= 1 / 60.0f;
    else if (curtain > 0) curtain -= curtain > 0.9f ? 1 / 60.0f : 1 / 30.0f;           /* softly: some 0.6 s */
    one_frame();
    while (menu_frame()) {                  /* the game waits here: in the menu or in the pause */
        if (netplay_wakes()) menu_shut();
        static double rest;
        int n = (int)(rest += SOUND_RATE * 1001 / 60000.0);
        rest -= n, holding = 1;
        window_sound(0, n);
        one_frame();
        port_waited++;
    }
    holding = 0;
}

int window_ask(const char *text) { return win && desk_ask(text, "YES", "NO"); }
void window_error(const char *text) { if (win) desk_ask(text, "OK", 0); else fprintf(stderr, "%s\n", text); }
void window_crashed(const char *text) { fprintf(stderr, "%s\n", text); }

/* the player says which one is the disc */
int window_pick(char *path, int size)
{
    path[0] = 0;
    return win && desk_pick("CHOOSE YOUR DISC IMAGE OF THE KING OF FIGHTERS XI (PLAYSTATION 2, JAPAN). THE GAME'S FILES ARE TAKEN FROM IT, ONCE", ".iso", path, size);
}
#endif
