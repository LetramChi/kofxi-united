/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* desk.c - see desk.h */
#ifdef WITH_SDL
#include <dirent.h>
#include <dlfcn.h>
#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include "options.h"
#include "over.h"
#include "pads.h"
#include "window.h"
#include "desk.h"

/* ---- the keys ---- */
static const struct { short scan; short key; const char *name; } keys_of[] = {
    { SDL_SCANCODE_UP, 0x26, "UP" }, { SDL_SCANCODE_DOWN, 0x28, "DOWN" }, { SDL_SCANCODE_LEFT, 0x25, "LEFT" }, { SDL_SCANCODE_RIGHT, 0x27, "RIGHT" },
    { SDL_SCANCODE_RETURN, 0x0D, "ENTER" }, { SDL_SCANCODE_KP_ENTER, 0x0D, "ENTER" }, { SDL_SCANCODE_SPACE, 0x20, "SPACE" }, { SDL_SCANCODE_TAB, 0x09, "TAB" }, { SDL_SCANCODE_BACKSPACE, 0x08, "BACKSPACE" },
    { SDL_SCANCODE_LSHIFT, 0x10, "SHIFT" }, { SDL_SCANCODE_RSHIFT, 0x10, "SHIFT" }, { SDL_SCANCODE_LCTRL, 0x11, "CTRL" }, { SDL_SCANCODE_RCTRL, 0x11, "CTRL" }, { SDL_SCANCODE_LALT, 0x12, "ALT" }, { SDL_SCANCODE_RALT, 0x12, "ALT" },
    { SDL_SCANCODE_ESCAPE, 0x1B, "ESC" }, { SDL_SCANCODE_INSERT, 0x2D, "INSERT" }, { SDL_SCANCODE_DELETE, 0x2E, "DELETE" }, { SDL_SCANCODE_HOME, 0x24, "HOME" }, { SDL_SCANCODE_END, 0x23, "END" },
    { SDL_SCANCODE_PAGEUP, 0x21, "PAGE UP" }, { SDL_SCANCODE_PAGEDOWN, 0x22, "PAGE DOWN" }, { SDL_SCANCODE_CAPSLOCK, 0x14, "CAPS LOCK" }, { SDL_SCANCODE_KP_MULTIPLY, 0x6A, "NUM *" }, { SDL_SCANCODE_KP_PLUS, 0x6B, "NUM +" },
    { SDL_SCANCODE_KP_MINUS, 0x6D, "NUM -" }, { SDL_SCANCODE_KP_PERIOD, 0x6E, "NUM ." }, { SDL_SCANCODE_KP_DIVIDE, 0x6F, "NUM /" }, { SDL_SCANCODE_KP_0, 0x60, "NUM 0" }, { SDL_SCANCODE_PAUSE, 0x13, "PAUSE" },
    { SDL_SCANCODE_SEMICOLON, 0xBA, 0 }, { SDL_SCANCODE_EQUALS, 0xBB, 0 }, { SDL_SCANCODE_COMMA, 0xBC, 0 }, { SDL_SCANCODE_MINUS, 0xBD, 0 }, { SDL_SCANCODE_PERIOD, 0xBE, 0 }, { SDL_SCANCODE_SLASH, 0xBF, 0 },
    { SDL_SCANCODE_GRAVE, 0xC0, 0 }, { SDL_SCANCODE_LEFTBRACKET, 0xDB, 0 }, { SDL_SCANCODE_BACKSLASH, 0xDC, 0 }, { SDL_SCANCODE_RIGHTBRACKET, 0xDD, 0 }, { SDL_SCANCODE_APOSTROPHE, 0xDE, 0 }, { SDL_SCANCODE_NONUSBACKSLASH, 0xE2, 0 } };
#define KEYS (sizeof keys_of / sizeof *keys_of)

/* a letter is the one that is written on it: with another keyboard A and Q are in other places */
int desk_key(int scan)
{
    SDL_Keycode c = SDL_GetKeyFromScancode(scan, SDL_KMOD_NONE, false);
    unsigned i;

    if (scan >= SDL_SCANCODE_F1 && scan <= SDL_SCANCODE_F12) return 0x70 + scan - SDL_SCANCODE_F1;
    if (scan >= SDL_SCANCODE_KP_1 && scan <= SDL_SCANCODE_KP_9) return 0x61 + scan - SDL_SCANCODE_KP_1;
    if (scan >= SDL_SCANCODE_1 && scan <= SDL_SCANCODE_9) return '1' + scan - SDL_SCANCODE_1;      /* by the place: with some, the numbers are with SHIFT */
    if (scan == SDL_SCANCODE_0) return '0';
    if (c >= 'a' && c <= 'z') return c - 32;
    for (i = 0; i < KEYS; i++) if (keys_of[i].scan == scan) return keys_of[i].key;
    if (scan >= SDL_SCANCODE_A && scan <= SDL_SCANCODE_Z) return 'A' + scan - SDL_SCANCODE_A;
    return 0;
}

int desk_held(int key)
{
    const bool *now = SDL_GetKeyboardState(0);
    unsigned i;

    if (key <= 0) return 0;
    if (key >= 0x70 && key <= 0x7B) return now[SDL_SCANCODE_F1 + key - 0x70];
    if (key >= 0x61 && key <= 0x69) return now[SDL_SCANCODE_KP_1 + key - 0x61];
    if (key >= '1' && key <= '9') return now[SDL_SCANCODE_1 + key - '1'];
    if (key == '0') return now[SDL_SCANCODE_0];
    if (key >= 'A' && key <= 'Z') {
        SDL_Scancode s = SDL_GetScancodeFromKey(key + 32, 0);
        return s ? now[s] : now[SDL_SCANCODE_A + key - 'A'];
    }
    for (i = 0; i < KEYS; i++) if (keys_of[i].key == key && now[keys_of[i].scan]) return 1;
    return 0;
}

void desk_key_name(int key, char *s, int size)
{
    unsigned i;

    snprintf(s, size, "KEY %d", key);
    if ((key >= 'A' && key <= 'Z') || (key >= '0' && key <= '9')) snprintf(s, size, "%c", key);
    if (key >= 0x60 && key <= 0x69) snprintf(s, size, "NUM %d", key - 0x60);
    if (key >= 0x70 && key <= 0x7B) snprintf(s, size, "F%d", key - 0x6F);
    for (i = 0; i < KEYS; i++) if (keys_of[i].key == key && keys_of[i].name) { snprintf(s, size, "%s", keys_of[i].name); break; }
}

/* ---- the sound ---- */
static SDL_AudioStream *sound;

int desk_sound_open(int rate)
{
    SDL_AudioSpec is = { SDL_AUDIO_S16, 2, rate };

    SDL_SetHint(SDL_HINT_AUDIO_DEVICE_SAMPLE_FRAMES, "512");       /* it takes 11 ms each time, and not 21 */
    if (!SDL_InitSubSystem(SDL_INIT_AUDIO) || !(sound = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &is, 0, 0))) { fprintf(stderr, "no sound: %s\n", SDL_GetError()); return 0; }
    SDL_ResumeAudioStreamDevice(sound);
    fprintf(stderr, "sound: %s\n", SDL_GetCurrentAudioDriver());
    return 1;
}
int desk_sound_waiting(int n)
{
    int bytes = sound && n > 0 ? SDL_GetAudioStreamQueued(sound) : 0;
    return bytes > 0 ? (bytes + n * 2) / (n * 4) : 0;
}
void desk_sound_put(const short *data, int n)
{
    static const short none[2048];
    if (sound && n <= 1024) SDL_PutAudioStreamData(sound, data ? data : none, n * 4);
}

/* ---- the picture, by the processor ---- */
static void put(SDL_Surface *to, const void *dots, int w, int h, SDL_PixelFormat f, const SDL_Rect *part, SDL_Rect at, int smooth, int over)
{
    SDL_Surface *s = SDL_CreateSurfaceFrom(w, h, f, (void *)dots, w * 4);

    if (!s) return;
    SDL_SetSurfaceBlendMode(s, over ? SDL_BLENDMODE_BLEND : SDL_BLENDMODE_NONE);
    SDL_BlitSurfaceScaled(s, part, to, &at, smooth ? SDL_SCALEMODE_LINEAR : SDL_SCALEMODE_NEAREST);
    SDL_DestroySurface(s);
}
void desk_mix(unsigned long *dots, int w, int h, const void *picture, int wide, int high, const int part[4], int red_first, int smooth, int x, int y, int gw, int gh)
{
    SDL_Surface *to = SDL_CreateSurfaceFrom(w, h, SDL_PIXELFORMAT_XRGB8888, dots, w * 4);
    int i;

    if (!to) return;
    SDL_FillSurfaceRect(to, 0, 0);
    for (i = 0; i < OVERS; i++) {
        LAYER *l = &over[i];
        if (l->dots) put(to, l->dots, l->w, l->h, i == OVER_ART ? SDL_PIXELFORMAT_XRGB8888 : SDL_PIXELFORMAT_ARGB8888, 0, (SDL_Rect){ l->x, l->y, l->w * l->times, l->h * l->times }, 0, i != OVER_ART);
        l->fresh = 0;
        if (i == OVER_ART && picture) {
            SDL_Rect p = { part[0], part[1], part[2], part[3] };
            put(to, picture, wide, high, red_first ? SDL_PIXELFORMAT_XBGR8888 : SDL_PIXELFORMAT_XRGB8888, &p, (SDL_Rect){ x, y, gw, gh }, smooth, 0);
        }
    }
    SDL_DestroySurface(to);
}

/* overlays/kofxi.png or, without it, the first .png there is. It covers all of it */
int desk_png(unsigned long *dots, int w, int h)
{
    char name[400] = "overlays/kofxi.png";
    SDL_Surface *from, *to;
    struct dirent *e;
    DIR *d;
    FILE *f;
    int ok = 0, dw = w, dh;

    if ((f = fopen(name, "rb"))) fclose(f);
    else {
        if (!(d = opendir("overlays"))) return 0;
        while (!ok && (e = readdir(d))) { int n = strlen(e->d_name); if (n > 4 && !strcasecmp(e->d_name + n - 4, ".png")) snprintf(name, sizeof name, "overlays/%s", e->d_name), ok = 1; }
        closedir(d);
        if (!ok) return 0;
        ok = 0;
    }
    if ((from = SDL_LoadPNG(name)) && from->w && from->h && (to = SDL_CreateSurfaceFrom(w, h, SDL_PIXELFORMAT_XRGB8888, dots, w * 4))) {
        dh = (int)((long long)w * from->h / from->w);
        if (dh < h) dh = h, dw = (int)((long long)h * from->w / from->h);
        SDL_FillSurfaceRect(to, 0, 0);
        ok = SDL_BlitSurfaceScaled(from, 0, to, &(SDL_Rect){ (w - dw) / 2, (h - dh) / 2, dw, dh }, SDL_SCALEMODE_LINEAR);
        SDL_DestroySurface(to);
    }
    if (from) SDL_DestroySurface(from);
    if (!ok) fprintf(stderr, "the picture in overlays cannot be read: %s\n", SDL_GetError());
    return ok;
}

/* ---- what comes with the program (tools/appimage.sh) ---- */
static const char *inside(const char *what)
{
    static char s[1200];
    const char *at = getenv("APPDIR");
    if (!at || !*at) return 0;
    snprintf(s, sizeof s, "%s/%s", at, what);
    return s;
}
int desk_console(void)
{
    const char *there = getenv("XDG_CURRENT_DESKTOP"), *deck = getenv("SteamDeck");
    return (deck && *deck == '1') || getenv("GAMESCOPE_WAYLAND_DISPLAY") || (there && !strcasecmp(there, "gamescope"));
}
void desk_icon(void *window)
{
    const char *file = inside("kofxi-united.png");
    SDL_Surface *s = file ? SDL_LoadPNG(file) : 0;
    if (s) SDL_SetWindowIcon(window, s), SDL_DestroySurface(s);
}
/* The system's own go first: they are the ones that go with its drivers. Each line: one that SDL opens, and all that it needs, the first one first, up to itself.
 * A library that is open already is found by its name, whoever opened it */
void desk_libraries(void)
{
    char *list, *line, *name, *more, *rest;
    const char *file = inside("usr/lib32/order.txt");
    FILE *f = file ? fopen(file, "r") : 0;
    int n, taken = 0;

    if (!f) return;
    if (!(list = calloc(1, 16384))) { fclose(f); return; }
    n = fread(list, 1, 16383, f), list[n] = 0, fclose(f);
    for (line = strtok_r(list, "\n", &more); line; line = strtok_r(0, "\n", &more)) {
        void *it;
        if (!(name = strtok_r(line, " ", &rest))) continue;
        if ((it = dlopen(name, RTLD_LAZY))) { dlclose(it); continue; }
        while ((name = strtok_r(0, " ", &rest))) {
            char path[80];
            if (dlopen(name, RTLD_LAZY)) continue;
            snprintf(path, sizeof path, "usr/lib32/%s", name);
            if (dlopen(inside(path), RTLD_LAZY)) fprintf(stderr, "%s%s", taken++ ? ", " : "not in this system, and taken from the program: ", name);
            else fprintf(stderr, "%s%s", taken ? "\n" : "", dlerror()), taken = 0;
        }
    }
    if (taken) fprintf(stderr, "\n");
    free(list);
}

/* ---- what is said and asked for ---- */
#define ACROSS 56                               /* letters */
static LAYER page;
static int ready(void)                          /* the page, empty, as large as the window in dots of the letters' */
{
    int w, h, k;

    desk_size(&w, &h);
    if (w < 1 || h < 1) return 0;
    k = w / (ACROSS * 6 + 40) < h / 270 ? w / (ACROSS * 6 + 40) : h / 270;
    page.times = k < 1 ? 1 : k;
    if (!over_size(&page, (w + page.times - 1) / page.times, (h + page.times - 1) / page.times)) return 0;
    over_box(&page, 0, 0, page.w, page.h, 0xFF0A0A10UL);
    return 1;
}
static void shown(void)
{
    int w, h, x, y;
    unsigned long *all;

    desk_size(&w, &h);
    if (w < 1 || h < 1 || !page.dots || (w + page.times - 1) / page.times != page.w || (h + page.times - 1) / page.times != page.h || !(all = malloc(w * h * sizeof *all))) return;
    for (y = 0; y < h; y++) for (x = 0; x < w; x++) all[y * w + x] = page.dots[y / page.times * page.w + x / page.times];
    desk_show(all, w, h);
    free(all);
}
/* in lines; how many. draws: or it only counts them */
static int words(const char *s, int x, int y, unsigned long c, int draws)
{
    int lines = 0;

    while (*s) {
        char line[ACROSS + 1];
        int n = strcspn(s, "\n"), most = n;
        if (n > ACROSS) for (most = ACROSS; most > 1 && s[most] != ' '; most--) {}
        if (n > ACROSS && most < 2) most = ACROSS;
        memcpy(line, s, most), line[most] = 0;
        if (draws) over_write(&page, x, y + lines * 11, 1, line, c);
        lines++;
        s += most;
        while (*s == ' ') s++;
        if (most == n && *s == '\n') s++;
    }
    return lines;
}
static unsigned long pressed(void)              /* of any gamepad */
{
    unsigned long b = 0;
    int i;
    for (i = 0; i < PADS; i++) b |= window_pad(i);
    return b;
}
enum { NOTHING, UP, DOWN, LEFT, RIGHT, YES, NO, CLOSED };
static int asked(int first)                     /* what is pressed now, once each time; the directions repeat */
{
    static unsigned long was;
    static double since;
    unsigned long now, fresh;
    int key = 0, k;

    SDL_Delay(12);
    if (!desk_look()) return CLOSED;
    now = pressed();
    if (first) { while (window_key()) {} was = now | 0x80000000UL; return NOTHING; }
    while ((k = window_key())) key = k;
    fresh = now & ~was;
    if (fresh) since = SDL_GetTicks() + 350;
    else if (now & 15 && SDL_GetTicks() > since) fresh = now & 15, since = SDL_GetTicks() + 70;
    was = now;
    if (key == KEY_UP || fresh & PAD_UP) return UP;
    if (key == KEY_DOWN || fresh & PAD_DOWN) return DOWN;
    if (key == KEY_LEFT || fresh & PAD_LEFT || fresh & PAD_LB) return LEFT;
    if (key == KEY_RIGHT || fresh & PAD_RIGHT || fresh & PAD_RB) return RIGHT;
    if (key == KEY_ENTER || fresh & (PAD_A | PAD_START)) return YES;
    if (key == KEY_ESC || fresh & PAD_B) return NO;
    return NOTHING;
}
static void frame(int x, int y, int w, int h)
{
    over_box(&page, x, y, w, h, 0xFF14161CUL);
    over_box(&page, x, y, w, 2, C_ORANGE);
}

int desk_ask(const char *text, const char *yes, const char *no)
{
    int at = 0, is = asked(1), i;

    for (;;) {
        if (ready()) {
            const char *say[2] = { yes, no };
            int lines = words(text, 0, 0, 0, 0), w = ACROSS * 6 + 32, h = lines * 11 + 34 + (no ? 2 : 1) * 14, x = (page.w - w) / 2, y = (page.h - h) / 2;
            if (y < 0) y = 0;
            frame(x, y, w, h);
            words(text, x + 16, y + 14, C_WHITE, 1);
            for (i = 0; i < (no ? 2 : 1); i++) {
                int to = y + 20 + lines * 11 + i * 14;
                if (i == at) over_box(&page, x + 10, to, w - 20, 13, C_ORANGE);
                over_write(&page, x + 16, to + 3, 1, say[i], i == at ? 0xFF101010UL : C_GREY);
            }
            shown();
        }
        is = asked(0);
        if (is == CLOSED) return 0;
        if ((is == UP || is == DOWN) && no) at = !at;
        if (is == YES) return !at;
        if (is == NO) return 0;
    }
}

void desk_says(const char *text, const char *small, int percent)
{
    int w = ACROSS * 6 + 32, x, y;
    char s[12];

    if (!ready()) return;
    x = (page.w - w) / 2, y = (page.h - 90) / 2;
    frame(x, y, w, 90);
    words(text, x + 16, y + 16, C_WHITE, 1);
    if (small) words(small, x + 16, y + 70, C_GREY, 1);
    if (percent >= 0) {
        over_box(&page, x + 16, y + 44, w - 72, 6, 0xFF34363EUL);
        over_box(&page, x + 16, y + 44, (w - 72) * percent / 100, 6, C_ORANGE);
        snprintf(s, sizeof s, "%d%%", percent);
        over_write(&page, x + w - 46, y + 43, 1, s, C_WHITE);
    }
    shown();
}

/* ---- a file ---- */
typedef struct { char name[256]; int folder; } ENTRY;
static int order(const void *a, const void *b)
{
    const ENTRY *x = a, *y = b;
    if (x->folder != y->folder) return y->folder - x->folder;
    return strcasecmp(x->name, y->name);
}
static int is_folder(const char *at, const char *name)
{
    char s[1400];
    DIR *d;
    snprintf(s, sizeof s, "%s/%s", at, name);
    if ((d = opendir(s))) closedir(d);
    return d != 0;
}
static ENTRY *list(const char *at, const char *end, int *n)
{
    DIR *d = opendir(*at ? at : "/");
    ENTRY *all = 0, *more;
    struct dirent *e;

    *n = 0;
    while (d && (e = readdir(d))) {
        int size = strlen(e->d_name), folder;
        if (*e->d_name == '.' || size > 255) continue;
        folder = e->d_type == DT_DIR || ((e->d_type == DT_LNK || e->d_type == DT_UNKNOWN) && is_folder(at, e->d_name));
        if (!folder && (size < (int)strlen(end) || strcasecmp(e->d_name + size - strlen(end), end))) continue;
        if (!(more = realloc(all, (*n + 1) * sizeof *all))) break;
        all = more;
        strcpy(all[*n].name, e->d_name), all[(*n)++].folder = folder;
    }
    if (d) closedir(d);
    if (*n) qsort(all, *n, sizeof *all, order);
    return all;
}
static void clean(char *to, const char *from, int room)         /* what there are letters for; the end of it, if it is long */
{
    int n = strlen(from), i = 0;
    if (n >= room) from += n - room + 1;
    for (; *from && i < room - 1; from++) if ((*from & 0xC0) != 0x80) to[i++] = *from & 0x80 ? '?' : *from;
    to[i] = 0;
}

int desk_pick(const char *text, const char *end, char *path, int size)
{
    static char at[1024];                       /* where it was, for the next time */
    enum { ROWS = 14 };
    ENTRY *all = 0;
    int n = 0, here = 0, top = 0, is = asked(1), i, fresh = 1, got = 0;

    if (!*at) {
        const char *home = getenv("HOME");
        char *s = SDL_GetCurrentDirectory();
        snprintf(at, sizeof at, "%s", s ? s : home ? home : "/");
        SDL_free(s);
        for (i = strlen(at); i && at[i - 1] == '/'; ) at[--i] = 0;
    }
    for (;;) {
        if (fresh) free(all), all = list(at, end, &n), here = top = fresh = 0;
        if (here < top) top = here;
        if (here >= top + ROWS) top = here - ROWS + 1;
        if (ready()) {
            int w = ACROSS * 6 + 32, lines = words(text, 0, 0, 0, 0), h = lines * 11 + ROWS * 11 + 56, x = (page.w - w) / 2, y = (page.h - h) / 2, to;
            char s[ACROSS + 1];
            if (y < 0) y = 0;
            frame(x, y, w, h);
            words(text, x + 16, y + 10, C_WHITE, 1);
            to = y + 14 + lines * 11;
            clean(s, *at ? at : "/", sizeof s);
            over_write(&page, x + 16, to, 1, s, C_ORANGE);
            for (i = top; i < top + ROWS && i <= n; i++) {              /* the first one: the folder it is in */
                int line = to + 14 + (i - top) * 11, folder = !i || all[i - 1].folder;
                if (i == here) over_box(&page, x + 10, line - 2, w - 20, 11, C_ORANGE);
                clean(s, i ? all[i - 1].name : "..", sizeof s - 3);
                if (folder && i) strcat(s, " /");
                over_write(&page, x + 16, line, 1, s, i == here ? 0xFF101010UL : folder ? C_GREY : C_WHITE);
            }
            if (!n) over_write(&page, x + 16, to + 36, 1, "NOTHING OF THAT KIND HERE", C_DIM);
            over_write(&page, x + 16, y + h - 14, 1, "ENTER OR A: OPEN   ESC OR B: BACK   LEFT, RIGHT: A PAGE", C_DIM);
            shown();
        }
        is = asked(0);
        if (is == CLOSED || is == NO) break;
        if (is == UP) here = here ? here - 1 : n;
        if (is == DOWN) here = here < n ? here + 1 : 0;
        if (is == LEFT) here = here > ROWS ? here - ROWS : 0;
        if (is == RIGHT) here = here + ROWS < n ? here + ROWS : n;
        if (is != YES) continue;
        if (!here) { char *c = strrchr(at, '/'); if (c) *c = 0; fresh = 1; continue; }
        if (all[here - 1].folder) { if (strlen(at) + strlen(all[here - 1].name) + 2 < sizeof at) strcat(at, "/"), strcat(at, all[here - 1].name); fresh = 1; continue; }
        got = snprintf(path, size, "%s/%s", at, all[here - 1].name) < size;
        break;
    }
    free(all);
    return got;
}
#endif
