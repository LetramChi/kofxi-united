/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* pads.c - see pads.h; through SDL, as the arcade port's (its pads_sdl.c). It knows by itself the PlayStation and Switch ones, by cable and Bluetooth,
 * and some hundreds more; the Xbox ones and those that say they are go through XInput, inside SDL too. One that
 * nobody knows gets the usual order of buttons, and the menu changes it.
 *
 * Each one has a place, 1 to 4, in the order they are plugged in. If it is unplugged and comes back it has the same one:
 * it is known by its serial number, or by where it was plugged and its model, or by its model only. Another one takes the
 * first place where there is nobody, so what replaces a broken one is of the same player. */
#if defined _WIN32 || defined WITH_SDL
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <ctype.h>
#include <SDL3/SDL.h>
#include "port.h"
#include "options.h"
#include "menu.h"
#include "pads.h"
#include "window.h"

static struct { SDL_Gamepad *is; SDL_GUID guid; int used, named; char name[40], serial[64], path[200]; } pad[PADS];
static int on, started;
static void show(const char *what, const char *name);
static void note(const char *format, ...);

static const char *const KNOWN =        /* D-pad as a hat or as the first stick; the buttons as most sticks have them */
    "a:b1,b:b2,x:b0,y:b3,leftshoulder:b4,rightshoulder:b5,lefttrigger:b6,righttrigger:b7,back:b8,start:b9,leftstick:b10,rightstick:b11,guide:b12,"
    "dpup:h0.1,dpright:h0.2,dpdown:h0.4,dpleft:h0.8,leftx:a0,lefty:a1,";

static void name_it(int n)
{
    const char *s = SDL_GetGamepadName(pad[n].is);
    int i;

    switch (SDL_GetGamepadType(pad[n].is)) {
    case SDL_GAMEPAD_TYPE_PS3: pad[n].named = NAMED_PS3; break;
    case SDL_GAMEPAD_TYPE_PS4: pad[n].named = NAMED_PS4; break;
    case SDL_GAMEPAD_TYPE_PS5: pad[n].named = NAMED_PS5; break;
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_PRO:
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_LEFT:
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_RIGHT:
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_PAIR: pad[n].named = NAMED_SWITCH; break;
    default: pad[n].named = NAMED_XBOX;
    }
    snprintf(pad[n].name, sizeof pad[n].name, "%s", s && *s ? s : "GAMEPAD");
    for (i = 0; pad[n].name[i]; i++) {          /* the letters the menu has */
        unsigned char c = (unsigned char)pad[n].name[i];
        pad[n].name[i] = c < 32 || c > 126 ? ' ' : (char)toupper(c);
    }
}

/* a stick that SDL does not know: a wheel or a throttle is not one */
static int unknown(SDL_JoystickID id)
{
    SDL_JoystickType type = SDL_GetJoystickTypeForID(id);
    SDL_Joystick *j;
    char guid[40], line[500];
    int ok;

    if (type != SDL_JOYSTICK_TYPE_UNKNOWN && type != SDL_JOYSTICK_TYPE_GAMEPAD && type != SDL_JOYSTICK_TYPE_ARCADE_STICK &&
        type != SDL_JOYSTICK_TYPE_ARCADE_PAD && type != SDL_JOYSTICK_TYPE_DANCE_PAD) return 0;
    if (!(j = SDL_OpenJoystick(id))) return 0;
    ok = SDL_GetNumJoystickButtons(j) >= 6 && (SDL_GetNumJoystickHats(j) || SDL_GetNumJoystickAxes(j) >= 2);
    if (ok) {
        SDL_GUIDToString(SDL_GetJoystickGUIDForID(id), guid, sizeof guid);
        snprintf(line, sizeof line, "%s,%s,%s", guid, "Arcade stick", KNOWN);
        ok = SDL_SetGamepadMapping(id, line);
        note("a stick with no known order of buttons: %s, %d buttons, %d hats, %d axes", SDL_GetJoystickName(j),
                    SDL_GetNumJoystickButtons(j), SDL_GetNumJoystickHats(j), SDL_GetNumJoystickAxes(j));
    }
    SDL_CloseJoystick(j);
    return ok;
}

static void whose(char *s, int size, int n)
{
    int one = options.device[0] == n + 1, two = options.device[1] == n + 1;
    snprintf(s, size, "%sGAMEPAD %d", one == two ? "" : one ? "1P, " : "2P, ", n + 1);
}

static void plug(SDL_JoystickID id)
{
    SDL_GUID guid = SDL_GetJoystickGUIDForID(id);
    const char *path = SDL_GetJoystickPathForID(id), *serial;
    SDL_Gamepad *g;
    char what[20];
    int n, i, best = 0, same;

    for (i = 0; i < PADS; i++) if (pad[i].is && SDL_GetGamepadID(pad[i].is) == id) return;
    if (!SDL_IsGamepad(id) && !unknown(id)) return;
    if (!(g = SDL_OpenGamepad(id))) return;
    serial = SDL_GetGamepadSerial(g);
    for (n = -1, i = 0; i < PADS; i++) {
        if (pad[i].is) continue;
        same = 1;                       /* a place with nobody */
        if (pad[i].used && !memcmp(&pad[i].guid, &guid, sizeof guid)) same = path && !strcmp(path, pad[i].path) ? 3 : 2;
        if (serial && *serial && !strcmp(serial, pad[i].serial)) same = 4;
        if (same > best) best = same, n = i;
    }
    if (n < 0) { SDL_CloseGamepad(g); return; }
    pad[n].is = g;
    pad[n].used = 1;
    pad[n].guid = guid;
    snprintf(pad[n].serial, sizeof pad[n].serial, "%s", serial ? serial : "");
    snprintf(pad[n].path, sizeof pad[n].path, "%s", path ? path : "");
    name_it(n);
    note("gamepad %d: %s (%04x:%04x)", n + 1, pad[n].name, SDL_GetGamepadVendor(pad[n].is), SDL_GetGamepadProduct(pad[n].is));
    whose(what, sizeof what, n);
    if (started) show(what, pad[n].name);
}

static SDL_JoystickID seen;             /* each one plugged in has a higher number than those before */

static void look(void)
{
    int i, n = 0;
    SDL_JoystickID *all = SDL_GetJoysticks(&n), most = seen;

    for (i = 0; all && i < n; i++) {
        if (all[i] <= seen) continue;
        plug(all[i]);
        if (all[i] > most) most = all[i];
    }
    seen = most;
    SDL_free(all);
}

static unsigned long held(int n)
{
    static const struct { SDL_GamepadButton is; unsigned long bit; } map[] = {
        { SDL_GAMEPAD_BUTTON_SOUTH, PAD_A }, { SDL_GAMEPAD_BUTTON_EAST, PAD_B }, { SDL_GAMEPAD_BUTTON_WEST, PAD_X }, { SDL_GAMEPAD_BUTTON_NORTH, PAD_Y },
        { SDL_GAMEPAD_BUTTON_BACK, PAD_BACK }, { SDL_GAMEPAD_BUTTON_GUIDE, PAD_GUIDE }, { SDL_GAMEPAD_BUTTON_START, PAD_START },
        { SDL_GAMEPAD_BUTTON_LEFT_STICK, PAD_L3 }, { SDL_GAMEPAD_BUTTON_RIGHT_STICK, PAD_R3 },
        { SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, PAD_LB }, { SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, PAD_RB },
        { SDL_GAMEPAD_BUTTON_DPAD_UP, PAD_UP }, { SDL_GAMEPAD_BUTTON_DPAD_DOWN, PAD_DOWN },
        { SDL_GAMEPAD_BUTTON_DPAD_LEFT, PAD_LEFT }, { SDL_GAMEPAD_BUTTON_DPAD_RIGHT, PAD_RIGHT } };
    unsigned long b = 0;
    SDL_Gamepad *g;
    int i, x, y;

    if (n < 0 || n >= PADS || !(g = pad[n].is)) return 0;
    for (i = 0; i < (int)(sizeof map / sizeof map[0]); i++) if (SDL_GetGamepadButton(g, map[i].is)) b |= map[i].bit;
    x = SDL_GetGamepadAxis(g, SDL_GAMEPAD_AXIS_LEFTX);
    y = SDL_GetGamepadAxis(g, SDL_GAMEPAD_AXIS_LEFTY);
    if (y < -STICK_GOES) b |= PAD_UP;
    if (y > STICK_GOES) b |= PAD_DOWN;
    if (x < -STICK_GOES) b |= PAD_LEFT;
    if (x > STICK_GOES) b |= PAD_RIGHT;
    if (SDL_GetGamepadAxis(g, SDL_GAMEPAD_AXIS_LEFT_TRIGGER) > 12800) b |= PAD_LT;
    if (SDL_GetGamepadAxis(g, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) > 12800) b |= PAD_RT;
    return b;
}

/* ---- the thread ----
 * When something is plugged in or out Windows takes up to a second to say what there is, and SDL waits for it. So
 * all of SDL's gamepads live in a thread of their own; the game takes the last thing it knows, and asks for it anew
 * each frame, to be as fresh as if it read them itself. */
typedef struct { unsigned long held; int here, named, slot; char name[40]; } VIEW;     /* slot: XInput's, or -1 */
static VIEW views[PADS], view[PADS];    /* the thread's, and the game's copy */
static struct { char what[20], name[40]; } news[8];     /* for the screen */
static int news_n;
static char notes[8][120];              /* for the log */
static int notes_n;
static SDL_Thread *thread;
static SDL_Mutex *lock;                 /* of all of the above */
static SDL_Semaphore *asked, *told;
static SDL_AtomicInt quit, failed;
static int late;                        /* it has not answered: it is waiting for Windows */

static void show(const char *what, const char *name)
{
    SDL_LockMutex(lock);
    if (news_n < 8) {
        snprintf(news[news_n].what, sizeof news[0].what, "%s", what);
        snprintf(news[news_n++].name, sizeof news[0].name, "%s", name);
    }
    SDL_UnlockMutex(lock);
}

static void note(const char *format, ...)
{
    va_list a;

    SDL_LockMutex(lock);
    if (notes_n < 8) {
        va_start(a, format);
        vsnprintf(notes[notes_n++], sizeof notes[0], format, a);
        va_end(a);
    }
    SDL_UnlockMutex(lock);
}

static void tell(void)
{
    VIEW v[PADS];
    const char *path;
    int i;

    memset(v, 0, sizeof v);
    for (i = 0; i < PADS; i++) {
        v[i].named = pad[i].named;
        v[i].slot = -1;
        if (!pad[i].is) continue;
        v[i].here = 1;
        v[i].held = held(i);
        memcpy(v[i].name, pad[i].name, sizeof v[i].name);
        if ((path = SDL_GetGamepadPath(pad[i].is)) && !strncmp(path, "XInput#", 7)) v[i].slot = path[7] - '0';
    }
    SDL_LockMutex(lock);
    memcpy(views, v, sizeof views);
    SDL_UnlockMutex(lock);
}

static void read_all(void)
{
    int i;

    SDL_UpdateGamepads();
    for (i = 0; i < PADS; i++) if (pad[i].is && !SDL_GamepadConnected(pad[i].is)) {
        char what[20];
        SDL_CloseGamepad(pad[i].is);
        pad[i].is = 0;
        seen = 0;                       /* there is a place for one that had none */
        note("gamepad %d: unplugged", i + 1);
        whose(what, sizeof what, i);
        show(what, "UNPLUGGED");
    }
}

static int run(void *nothing)
{
    double from = window_clock(), took;
    FILE *f;
    int i;

    (void)nothing;
    if (!SDL_Init(SDL_INIT_GAMEPAD)) {
        note("the gamepads, only through XInput: %s", SDL_GetError());
        SDL_SetAtomicInt(&failed, 1);
        return 0;
    }
    if ((f = fopen("gamecontrollerdb.txt", "r")) != 0) {                /* the player's own list, or a newer one */
        fclose(f);
        note("gamecontrollerdb.txt: %d gamepads", SDL_AddGamepadMappingsFromFile("gamecontrollerdb.txt"));
    }
    SDL_SetJoystickEventsEnabled(false);        /* they are asked for */
    SDL_SetGamepadEventsEnabled(false);
    SDL_UpdateGamepads();
    look();
    tell();
    SDL_SignalSemaphore(told);
    started = 1;
    if ((took = window_clock() - from) > 1000) note("looking for gamepads took %.0f ms", took);
    for (i = 1; !SDL_GetAtomicInt(&quit); i++) {
        int answer = SDL_WaitSemaphoreTimeout(asked, 50);       /* the game waits too, in its menu or while its window is moved */

        from = window_clock();
        read_all();
        if (i % 15 == 0) look();
        tell();
        if (answer) SDL_SignalSemaphore(told);
        if ((took = window_clock() - from) > 100) note("Windows took %.0f ms to say which gamepads there are", took);
    }
    for (i = 0; i < PADS; i++) if (pad[i].is) SDL_CloseGamepad(pad[i].is);
    SDL_QuitSubSystem(SDL_INIT_GAMEPAD);
    return 0;
}

int pads_open(void)
{
    if (on) return 1;
    SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");        /* the window is not SDL's: to it we are always behind */
    SDL_SetHint(SDL_HINT_JOYSTICK_HIDAPI_XBOX, "0");                    /* those, through XInput, as Windows gives them */
    SDL_SetHint(SDL_HINT_JOYSTICK_RAWINPUT, "0");
    SDL_SetHint(SDL_HINT_JOYSTICK_WGI, "0");
    SDL_SetHint(SDL_HINT_NO_SIGNAL_HANDLERS, "1");
    if (!lock) { lock = SDL_CreateMutex(); asked = SDL_CreateSemaphore(0); told = SDL_CreateSemaphore(0); }
    SDL_SetAtomicInt(&quit, 0);
    SDL_SetAtomicInt(&failed, 0);
    late = 1;
    if (!lock || !asked || !told || !(thread = SDL_CreateThread(run, "gamepads", 0))) return 0;
    return on = 1;
}

void pads_close(void)
{
    if (!on) return;
    SDL_SetAtomicInt(&quit, 1);
    SDL_SignalSemaphore(asked);
    SDL_WaitThread(thread, 0);
    while (SDL_TryWaitSemaphore(asked)) {}
    while (SDL_TryWaitSemaphore(told)) {}
    memset(pad, 0, sizeof pad);
    memset(view, 0, sizeof view);
    memset(views, 0, sizeof views);
    on = started = 0;
    seen = 0;
}

int pads_read(void)
{
    int i;

    if (!on) return 0;
    if (SDL_GetAtomicInt(&failed)) {
        for (i = 0; i < notes_n; i++) port_log("%s\n", notes[i]);
        notes_n = 0;
        pads_close();
        return 0;
    }
    if (late && SDL_TryWaitSemaphore(told)) late = 0;
    if (!late) {
        SDL_SignalSemaphore(asked);
        late = !SDL_WaitSemaphoreTimeout(told, 4);      /* it takes much less than 1 ms, if Windows is not busy */
    }
    SDL_LockMutex(lock);
    memcpy(view, views, sizeof view);
    for (i = 0; i < news_n; i++) menu_notice(news[i].what, news[i].name);
    for (i = 0; i < notes_n; i++) port_log("%s\n", notes[i]);
    news_n = notes_n = 0;
    SDL_UnlockMutex(lock);
    return 1;
}

unsigned long pads_held(int n) { return n >= 0 && n < PADS ? view[n].held : 0; }

int pads_slot(int n) { return late && n >= 0 && n < PADS && view[n].here ? view[n].slot : -1; }

const char *pads_name(int n) { return n >= 0 && n < PADS && view[n].here ? view[n].name : 0; }

int pads_named(int n) { return n >= 0 && n < PADS ? view[n].named : NAMED_XBOX; }

const char *pads_button(int n, int bit, const char *name)
{
    static const struct { int bit; const char *ps, *nintendo; } names[] = {
        { PAD_A, "CROSS", "B" }, { PAD_B, "CIRCLE", "A" }, { PAD_X, "SQUARE", "Y" }, { PAD_Y, "TRIANGLE", "X" },
        { PAD_LB, "L1", "L" }, { PAD_RB, "R1", "R" }, { PAD_LT, "L2", "ZL" }, { PAD_RT, "R2", "ZR" }, { PAD_L3, "L3", "L STICK" }, { PAD_R3, "R3", "R STICK" } };
    int is = pads_named(n), i;

    if (is == NAMED_XBOX) return name;
    if (bit == PAD_START) return is == NAMED_SWITCH ? "+" : is == NAMED_PS3 ? "START" : "OPTIONS";
    if (bit == PAD_BACK) return is == NAMED_SWITCH ? "-" : is == NAMED_PS3 ? "SELECT" : is == NAMED_PS4 ? "SHARE" : "CREATE";
    for (i = 0; i < (int)(sizeof names / sizeof names[0]); i++) if (names[i].bit == bit) return is == NAMED_SWITCH ? names[i].nintendo : names[i].ps;
    return name;
}
#endif
