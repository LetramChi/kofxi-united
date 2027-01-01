/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* main.c - the program: the player's disc, the console's memory, and the game */
#include <setjmp.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#elif defined WITH_SDL
#include <limits.h>
#include <unistd.h>
#endif
#if defined _WIN32 || defined WITH_SDL
#include "window.h"
#include "pads.h"
#endif
#include "port.h"
#include "release.h"
#include "update.h"
#include "options.h"
#include "shots.h"
#include "practice.h"
#include "skills.h"
void mainmenu_frame(void);
#include "netplay.h"
#include "portraits.h"
#include "training.h"
#include "keys.h"
#include "game.h"
int port_escape_backs(void);             /* mainmenu.c */
#include "dummy.h"
#include "place.h"
#include "point.h"
#include "over.h"

void game_main(int argc, char **argv);          /* the game's main */

unsigned port_last_frame;                   /* tests: stop here */

extern int port_ends_with;
void port_ends(void);
void port_fail(const char *fmt, ...)
{
    va_list a;
    char text[600];

    va_start(a, fmt);
    vsnprintf(text, sizeof text, fmt, a);
    va_end(a);
    fprintf(stderr, "%s\n", text);
    if (!port_last_frame) window_error(text);
    port_ends_with = 1;
    exit(1);
}

void port_log(const char *fmt, ...)
{
    va_list a;

    va_start(a, fmt);
    vfprintf(stderr, fmt, a);
    va_end(a);
}

unsigned port_frames;
extern unsigned port_seed;
extern u16 port_pad[2];
static int port_windowed;                  /* tests: with a window all the same */
static const char *port_memory;             /* tests: the console's memory at the end, in this file */
const char *port_shots;                     /* tests: a picture every `port_shot_every` frames, with this name */
unsigned port_shot_every = 60;

static void picture(const char *name)
{
    extern u32 gs_picture[], gs_width, gs_height;
    FILE *f = fopen(name, "wb");
    u32 i;

    if (!f) return;
    if (gs_card) card_read(gs_picture);
    fprintf(f, "P6\n%u %u\n255\n", gs_width, gs_height);
    for (i = 0; i < gs_width * gs_height; i++) fputc(gs_picture[i], f), fputc(gs_picture[i] >> 8, f), fputc(gs_picture[i] >> 16, f);
    fclose(f);
}

/* tests: "FRAME:HEX,FRAME:HEX", the first pad's buttons from each frame on, for 4 frames */
static const char *port_keys;
static int with_window;
static unsigned port_restart_at;           /* tests: RESTART GAME in this frame */
static unsigned port_point[2];              /* tests: the training point is kept at a frame, and gone back to at another */
unsigned port_fast;                         /* tests: up to this frame as fast as it can, and nothing is shown */
#ifdef _WIN32
unsigned short port_from[MAX_PATH];         /* the folder it was started from */
#elif defined WITH_SDL
char port_from[1024];                       /* the same, and the command line: window_sdl.c */
char **port_said;
#endif
int port_full = -1;                         /* the command line: 1 in full screen, 0 in a window */
/* tests: "FRAME:ADDRESS=VALUE,...", 16 bits in the console's memory, in that frame */
static const char *port_pokes;
static void pokes(void)
{
    const char *p = port_pokes;
    unsigned f, at, v;
    int n;

    while (p && sscanf(p, "%u:%x=%u%n", &f, &at, &v, &n) == 3) {
        if (port_frames == f) *(u16 *)at = v;
        p += n;
        if (*p++ != ',') break;
    }
}

/* tests: from this frame on somebody plays who does not know how, and one of the sides (1 or 2) has hardly any life */
static unsigned port_bot, port_weak, port_quiet;     /* port_quiet: the bot, only in fights */
static void bot(void)
{
    static unsigned r = 1, pad, until;
    static const u16 way[8] = { 0, 0x20, 0x20, 0x20, 0x80, 0x40, 0x60, 0x30 }, hit[8] = { 0, 0, 0x1000, 0x2000, 0x4000, 0x8000, 0x8000, 0x4000 };
    int i;

    if (port_frames >= until) {
        r = r * 1103515245 + 12345;
        pad = pad & 0xF000 ? 0 : way[r >> 16 & 7] | hit[r >> 20 & 7];
        until = port_frames + 3 + (r >> 24 & 7);
    }
    port_pad[0] = pad;
    for (i = 0; i < 3 && port_weak; i++) {
        s16 *life = (s16 *)(0x9BDB50 + (port_weak - 1) * 0x248 + 0x154 + i * 0x20);
        if (*life > 6) *life = 6;
        life = (s16 *)(0x9BDB50 + (2 - port_weak) * 0x248 + 0x154 + i * 0x20);        /* and the other, all of it */
        if (*life > 0) *life = 112;
    }
}

/* BUTTON ICONS. AUTO: as 1P's gamepad, or 2P's if there is not that one; the last one that there was, if there is none now, and at first those of the game.
 * One without a name is read by XInput alone: it is there when something is held. Switch's letters are in other places: with it, the game's own */
int port_xbox(void)
{
    static int was;

    if (options.icons) return options.icons == 2;
#if defined _WIN32 || defined WITH_SDL
    for (int i = 0; i < 2; i++) {
        int n = options.device[i] - 1;
        if (n >= 0 && (pads_name(n) || window_pad(n))) { was = pads_named(n) == NAMED_XBOX; break; }
    }
#endif
    return was;
}

/* CONFIRM BUTTON: cross and circle change places in the menus, and only there. From the choice of the characters on (scene 300) they are the
 * buttons B and D: the colour, the leader, the order of the team, the kicks; and after the fight, what CONTINUE SERVICE gives (305) and the
 * winner's phrase (308). CONTINUE and the names take any button. But for what is over a fight that has stopped, the menu of START. While one
 * of the two is held they stay as they were: it is one press, not two */
unsigned port_confirm(int player, unsigned pad)
{
    static char now[2];
    u16 scene = *(volatile u16 *)0x9BDAB0;
    int stopped = *(volatile u8 *)0x9E9738 != 0;

    if (!(pad & 0x6000)) now[player] = options.confirm && (scene < 0x300 || stopped);
    return now[player] ? (pad & ~0x6000u) | (pad & 0x4000) >> 1 | (pad & 0x2000) << 1 : pad;
}

/* ENTER and ESC in the game's own screens. ENTER goes on being START, for the title and the fight's pause; in the menus it is also yes, where START does
 * nothing, and while the characters are chosen, a blow. In PRACTICE's menu it is only yes: START closes it. ESC is no in the screens of the menu and in
 * PRACTICE's; in the main menu itself it is EXIT GAME (port_exit_escape), and in the rest nothing. cross and circle are here as the game has them: circle, yes */
unsigned port_keyboard(unsigned pad, int enter, int esc)
{
    u16 scene = *(volatile u16 *)0x9BDAB0;
    int stopped = *(volatile u8 *)0x9E9738 != 0, practice = stopped && game_practice();

    if (enter) pad |= practice ? 0x2000 : enter_picks(0) ? 0x8000 : scene >= 0x200 && scene < 0x300 && !stopped ? 0x2008 : 8;
    if (esc && (practice || port_escape_backs())) pad |= 0x4000;
    return pad;
}

/* ---- BUTTON LAYOUT ----
 * What square, cross, triangle, circle and R1 do in the fight is the game's own KEY SETTING: a number for each button, 9 bytes for each player.
 * TYPE A is as it comes (A C E over B D), TYPE B has the light kick in triangle and the strong punch in cross; any other is CUSTOM. The menus do
 * not look at it. It is all in kofxi.ini, for the two versions: shots.h */
#define KEY_SETTING(p) ((u8 *)0x9CB250 + 9 * (p))      /* the ninth is the vibration */

static void setting_puts(int p) { int k; for (k = 0; k < SLOTS; k++) KEY_SETTING(p)[k] = options.does[p][k]; options.layout[p] = shot_type(p); }
void buttons_set(int p, int type) { shot_set_type(p, type), setting_puts(p); }
void port_buttons_put(void) { setting_puts(0), setting_puts(1); }        /* options.does has been changed */
void buttons_changed(void)              /* it may have been: in the menu, by hand */
{
    int p;
    for (p = 0; p < 2; p++) if (memcmp(KEY_SETTING(p), "\0\0\0\0\0\0\0", SLOTS)) setting_puts(p);     /* the game has its own there already */
}
/* the game has just put its own there (as it starts, or from the save), or the options are read again */
void port_buttons_loaded(void)
{
    int p;
    for (p = 0; p < 2; p++) {
        if (!options_buttons) options_buttons_first(p, KEY_SETTING(p));
        setting_puts(p);
    }
}
static void buttons_look(void)          /* in KEY SETTING it may change */
{
    int p, k;
    u16 scene = *(volatile u16 *)0x9BDAB0;

    if (scene >= 0x200 && scene < 0x400) options_buttons = 1;                   /* the save has been read, if there is one */
    for (p = 0; p < 2; p++) if (memcmp(KEY_SETTING(p), "\0\0\0\0\0\0\0", SLOTS)) {
        for (k = 0; k < SLOTS; k++) if (KEY_SETTING(p)[k] < DOES_COUNT) options.does[p][k] = KEY_SETTING(p)[k];
        options.layout[p] = shot_type(p);
    }
}

static void keys(void)
{
    const char *p = port_keys;
    static unsigned last;                   /* after them, who is at the keyboard */
    int enter = 0, esc = 0;

    if (last && port_frames > last + 10) return;
    port_pad[0] = 0;
    while (p && *p) {
        unsigned f = strtoul(p, (char **)&p, 10), k = *p == ':' ? strtoul(p + 1, (char **)&p, 16) : 0;
        if (port_frames >= f && port_frames < f + 4) port_pad[0] = k, enter = k >> 16 & 1, esc = k >> 17 & 1;       /* 10000 is ENTER, 20000 ESC */
        if (f > last) last = f;
        if (*p == ',') p++; else break;
    }
    port_pad[0] = port_keyboard(port_confirm(0, port_pad[0]), enter, esc);
}

/* the training, between two frames: what the last one was, and what is pressed for the next, in the board's buttons (arcade.h) */
unsigned long board_pad[2];
static void training(void)
{
    static const struct { u16 here, there; } same[9] = { { 0x10, 1 }, { 0x40, 2 }, { 0x80, 4 }, { 0x20, 8 }, { 0x8000, 0x10 }, { 0x4000, 0x80 }, { 0x1000, 0x20 }, { 0x2000, 0x100 }, { 0x800, 0x40 } };
    static const u16 rest = 0x070F;         /* START, SELECT, L1... go on being who presses them */
    int i, k;

    practice_frame();
    skills_frame();
    mainmenu_frame();
    netplay_behind();
    buttons_look();
    training_look();
    place_frame();
    dummy_frame();
    for (i = 0; i < 2; i++) for (board_pad[i] = k = 0; k < 9; k++) if (port_pad[i] & same[k].here) board_pad[i] |= same[k].there;
    training_input();
    dummy_input();
    for (i = 0; i < 2; i++) inputs_now[i] = ((board_pad[i] | dummy_pressed[i]) & 0x1FF) | (port_pad[i] & 8 ? 0x8000 : 0);
    over_tick();
    for (i = 0; i < 2; i++) for (port_pad[i] &= rest, k = 0; k < 9; k++) if (board_pad[i] & same[k].there) port_pad[i] |= same[k].here;
    language_frame(), port_graphic_setting(), port_sound_setting(), port_save_frame();
    *(u8 *)0x9CB280 = 0;                    /* GRAPHIC SETTING's SCREEN: TYPE A. All the lines are seen (gs.c), there is nothing to squeeze */
    training_frame();
}

/* The x87's stack has to be empty here. A float that nobody takes stays in it, and when it is full what every function gives is not a
 * number: so it was with the fades of the volume (tools/portprep.py, sound_pan_set). If it happens again, it is said and put right */
static void x87_empty(void)
{
    static int said;
    unsigned env[7];
    u16 control;

    __asm__ __volatile__("fnstenv %0; fldenv %0; fnstcw %1" : "=m"(env), "=m"(control));
    if ((env[2] & 0xFFFF) == 0xFFFF) return;
    if (said++ < 5) port_log("the x87 was not empty (%04x) at frame %u\n", env[2] & 0xFFFF, port_frames);
    __asm__ __volatile__("fninit; fldcw %0" : : "m"(control));
}

void port_frame(void)
{
    x87_empty();
    port_frames++;
    if (with_window) window_frame();
    if (port_restart_at && port_frames == port_restart_at) port_restart();
    if (port_keys) keys();
    if (port_bot && port_frames >= port_bot && (!port_quiet || *(volatile u16 *)0x9BDAB0 == 0x303)) bot();
    training();
    pokes();
    cri_frame();
    if (port_point[0] && port_frames == port_point[0]) point_asked = POINT_KEEP;
    if (port_point[1] && port_frames == port_point[1]) point_asked = POINT_BACK;
    point_frame();
    if (port_shots && port_frames % port_shot_every == 0) {
        char name[300];
        snprintf(name, sizeof name, "%s%05u.ppm", port_shots, port_frames);
        picture(name);
    }
    if (port_last_frame && port_frames >= port_last_frame) {
        FILE *f = port_memory ? fopen(port_memory, "wb") : 0;
        if (f) fwrite((void *)0x358400, 1, 0x2000000 - 0x358400, f), fclose(f);
        exit(0);
    }
}

/* the game's files: the folder that has them or, the first time, the disc image: the one the command line says, the one the settings had,
 * kofxi.iso, or the one the player chooses */
static struct { int software, gpu, resolution, arcade; const char *data; } cli = { -1, -1, -1, 0 };    /* the command line */
static const char *data_once;               /* the command line's folder */
static void find_files(const char *disc)
{
    const char *data = data_once ? data_once : options.data;
    char path[1024];
    const char *wrong;
    int beside;

    if (disc_folder(data)) { options_save(); return; }      /* with the settings that are new, to be seen there */
    if (disc && !disc_open(disc)) port_fail("%s: it is not there, or it is not the disc of The King of Fighters XI (PlayStation 2, Japan) as an .iso file.", disc);
    /* it is asked for only if it is not next to the program, or if what there is will not do */
    if (!disc && !disc_good(options.disc) && (beside = disc_near(path, sizeof path)) != 1) {
        if (beside < 0 && !cli.arcade) window_error("The .iso file next to the program is not the disc that is needed, or it has been modified.\n"
                                                  "The original one is: The King of Fighters XI, PlayStation 2, Japan, SLPS-25660.\n\nChoose it now.");
        for (;;) {
            if (cli.arcade || !window_pick(path, sizeof path)) {
                if (!cli.arcade && !window_ask("The PlayStation 2 version needs your disc image.\n\nPlay the arcade version (Atomiswave) instead? It needs your kofxi.zip.")) exit(1);
                cli.arcade = 0;
                if (!window_arcade_first()) exit(1);
                continue;
            }
            if (disc_good(path)) break;
            window_error("That is not the disc that is needed, or it has been modified: The King of Fighters XI, PlayStation 2, Japan, SLPS-25660.\nThe disc image must be an .iso file.");
        }
    }
    port_log("taking the game's files from the disc image to %s\n", data);
    if ((wrong = disc_take(data, window_progress))) { if (*wrong) port_fail("%s", wrong); port_log("not finished: it goes on the next time\n"); exit(1); }
    port_log("done: the disc image is not needed any more\n");
    options.disc[0] = 0;
    options_save();
}

/* ---- the command line ---- */
static const char usage[] =
    "kofxi [options] [DISC.iso]\n\n"
    "  --disc FILE             the disc image to take the game's files from,\n"
    "                          the first time (or just its name)\n"
    "  --data FOLDER           where the game's files are (data/ps2)\n"
    "  --fullscreen            start in full screen\n"
    "  --windowed              start in a window\n"
    "  --renderer auto|vulkan|d3d12|opengl|software\n"
    "  --gpu auto|dedicated|integrated\n"
    "  --resolution auto|1-6   times the original size\n"
    "  --arcade                the arcade version alone, without the main menu\n"
    "  --help                  this text\n\n"
    "They count for this time only: kofxi.ini stays as it is.";

/* which of these words, "a|b|c"; -1: none */
static int which(const char *word, const char *words)
{
    int n = 0, len = strlen(word);

    for (;; n++) {
        if (len && !strncmp(words, word, len) && (words[len] == '|' || !words[len])) return n;
        if (!(words = strchr(words, '|'))) return -1;
        words++;
    }
}

/* 0: all well; -1: nothing more to do; otherwise, the one that is wrong */
static int command_line(int argc, char **argv, const char **disc)
{
    int i, n;

    for (i = 1; i < argc; i++) {
        const char *o = argv[i], *v = i + 1 < argc ? argv[i + 1] : 0;
        if (!strcmp(o, "--fullscreen")) port_full = 1;
        else if (!strcmp(o, "--windowed")) port_full = 0;
        else if (!strcmp(o, "--arcade")) cli.arcade = window_alone = 1;
#ifndef _WIN32
#define _putenv(s) putenv(strdup(s))
#endif
#if defined KOFXI_DEV && (defined _WIN32 || defined WITH_SDL)
        else if (!strcmp(o, "--net-host")) cli.arcade = 1, _putenv("KOFXI_NET=host");                  /* arcade/port/src/net.c */
        else if (!strcmp(o, "--net-join") && v) {
            static char to[80];
            snprintf(to, sizeof to, "KOFXI_NET=%s", v);
            cli.arcade = 1, _putenv(to), i++;
        }
        else if (!strcmp(o, "--rollback-test")) cli.arcade = 1, _putenv("KOFXI_ROLLBACK_TEST=1");       /* arcade/port/src/trial.c */
#endif
        else if (!strcmp(o, "--software")) cli.software = BY_SOFTWARE;
        else if (!strcmp(o, "--window")) port_windowed = 1;
        else if (!strcmp(o, "--help") || !strcmp(o, "-h") || !strcmp(o, "/?")) return window_text(usage), -1;
        else if (o[0] != '-') *disc = o;
        else if (!v) return i;
        else {
            if (!strcmp(o, "--disc") || !strcmp(o, "--iso")) *disc = v;
            else if (!strcmp(o, "--data")) cli.data = v;
            else if (!strcmp(o, "--renderer")) { if ((cli.software = which(v, "auto|vulkan|d3d12|opengl|software")) < 0) return i; }
            else if (!strcmp(o, "--gpu")) { if ((cli.gpu = which(v, "auto|integrated|dedicated")) < 0) return i; }
            else if (!strcmp(o, "--resolution")) { if ((cli.resolution = which(v, "auto|1|2|3|4|5|6")) < 0) return i; }
            /* the tests' */
            else if (!strcmp(o, "--frames")) port_last_frame = atoi(v);
            else if (!strcmp(o, "--point")) sscanf(v, "%u,%u", &port_point[0], &port_point[1]);
            else if (!strcmp(o, "--restart")) port_restart_at = atoi(v);
            else if (!strcmp(o, "--fast")) port_fast = atoi(v);
            else if (!strcmp(o, "--sound")) sound_record(v);
            else if (!strcmp(o, "--bot")) port_bot = atoi(v);
            else if (!strcmp(o, "--quiet")) port_quiet = atoi(v);
            else if (!strcmp(o, "--weak")) port_weak = atoi(v);
            else if (!strcmp(o, "--poke")) port_pokes = v;
            else if (!strcmp(o, "--threads")) gs_threads = atoi(v);
            else if (!strcmp(o, "--memory")) port_memory = v;
            else if (!strcmp(o, "--keys")) port_keys = v;
            else if (!strcmp(o, "--seed")) port_seed = atoi(v);
            else if (!strcmp(o, "--shots") && i + 2 < argc) port_shots = v, port_shot_every = atoi(argv[++i + 1]);
            else return i;
            i++;
        }
    }
#ifdef _WIN32
    /* they were said from another folder, and the program goes to its own */
    if (*disc) {
        static char whole[1024];
        n = GetFullPathNameA(*disc, sizeof whole, whole, 0);
        if (n > 0 && n < sizeof whole && GetFileAttributesA(whole) != INVALID_FILE_ATTRIBUTES) *disc = whole;
    }
    if (cli.data) {
        static char whole[600];
        n = GetFullPathNameA(cli.data, sizeof whole, whole, 0);
        if (n > 0 && n < sizeof whole) cli.data = whole;
    }
#elif defined WITH_SDL
    {
        static char whole[2][PATH_MAX];
        if (*disc && realpath(*disc, whole[0])) *disc = whole[0];
        if (cli.data && realpath(cli.data, whole[1])) cli.data = whole[1];
    }
#endif
    (void)n;
    return 0;
}

/* A frontend that started this program must not see it end, so the same one goes on (as restart.c in the arcade's port) */
static jmp_buf again;
int port_to_menu;
int port_playing(void) { return (*(volatile u16 *)0x9BDAB0 & 0xFF00) == 0x300; }
void port_restart(void) { longjmp(again, 1); }

#ifdef WITH_SDL
/* The program's files are beside it, as in Windows: next to the AppImage, that is not where the program runs. If that folder cannot be written, in the
 * one that is for it in the player's */
static void here_it_is(void)
{
    const char *image = getenv("APPIMAGE"), *home = getenv("HOME"), *data = getenv("XDG_DATA_HOME");
    char here[PATH_MAX] = "", *c;
    ssize_t n;

    if (!getcwd(port_from, sizeof port_from)) *port_from = 0;
    if (image && *image) snprintf(here, sizeof here, "%s", image);
    else if ((n = readlink("/proc/self/exe", here, sizeof here - 1)) > 0) here[n] = 0;
    if ((c = strrchr(here, '/'))) *c = 0;
    if (!*here || access(here, W_OK) || chdir(here)) {
        if (data && *data == '/') snprintf(here, sizeof here, "%s", data);
        else snprintf(here, sizeof here, "%s/.local/share", home ? home : ".");
        port_folder(here), snprintf(here + strlen(here), sizeof here - strlen(here), "/kofxi-united"), port_folder(here);
        if (chdir(here)) fprintf(stderr, "%s cannot be written\n", here);
    }
    if (getenv("KOFXI_SAME_LOG")) {                     /* the program has started itself again: it goes on in the same one */
        unsetenv("KOFXI_SAME_LOG");
        if (!freopen(PROGRAM ".log", "a", stderr)) return;
    } else {                                            /* the one of the last time stays: who tells of a fault has often opened the game again */
        remove(PROGRAM "-before.log");
        rename(PROGRAM ".log", PROGRAM "-before.log");
        if (!freopen(PROGRAM ".log", "w", stderr)) return;
    }
    setvbuf(stderr, 0, _IONBF, 0);
}
#endif

int main(int argc, char **argv)
{
    static char *args[] = { "cdrom0:\\SLPS_256.60;1", 0 };
    const char *disc = 0;
    u32 lsn, size;
    static void *elf;
    int i;

#ifdef WITH_SDL
    port_said = argv;
#endif
    port_ends();
    i = command_line(argc, argv, &disc);
    if (i < 0) return 0;
    if (i) port_fail("%s: not an option, or what goes after it is missing.\n\n%s", argv[i], usage);
#ifdef _WIN32
    {                                       /* its files are next to it, and what it has to say too */
        char here[1024], *p;
        GetCurrentDirectoryW(MAX_PATH, port_from);
        GetModuleFileNameA(0, here, sizeof here);
        if ((p = strrchr(here, '\\'))) *p = 0, SetCurrentDirectoryA(here);
        if (GetEnvironmentVariableA("KOFXI_SAME_LOG", 0, 0)) {              /* the program has started itself again: it goes on in the same one */
            SetEnvironmentVariableA("KOFXI_SAME_LOG", 0);
            freopen(PROGRAM ".log", "a", stderr);
        } else {                            /* the one of the last time stays: who tells of a fault has often opened the game again */
            remove(PROGRAM "-before.log");
            rename(PROGRAM ".log", PROGRAM "-before.log");
            freopen(PROGRAM ".log", "w", stderr);
        }
        setvbuf(stderr, 0, _IONBF, 0);
    }
#elif defined WITH_SDL
    if (!port_last_frame || port_windowed) here_it_is();
#endif
    folders_open();
    options_load();
    if (cli.software >= 0) options_once(&options.renderer, cli.software);       /* what the command line says is for this time only */
    if (cli.gpu >= 0) options_once(&options.card, cli.gpu);
    if (cli.resolution >= 0) options_once(&options.resolution, cli.resolution);
    if (cli.data) data_once = cli.data;
    if (!port_last_frame || port_windowed) with_window = window_open();
#if defined _WIN32 || defined WITH_SDL
    if (with_window && !port_last_frame) update_begin();        /* before the files: the answer is there when the game is seen */
#endif
    if (disc && port_last_frame) { if (!disc_open(disc)) port_fail("%s: not the disc", disc); }     /* tests: the image itself */
    else find_files(disc);
    window_took("the game's files");
    language_open();
    window_took("the languages");
    {
        char all[1100];
        snprintf(all, sizeof all, "%s/DATA/PACK/PS.GRC", data_once ? data_once : options.data);
        portraits_from(all);                /* only the first time: they are kept */
    }
    if (!disc_find("\\SLPS_256.60;1", &lsn, &size)) port_fail("the game's program is missing");
    elf = malloc(size + 2048);
    disc_read(lsn, (size + 2047) / 2048, elf);
    image_load(elf, size);
    point_first();
    if (setjmp(again)) {                    /* RESTART GAME: everything is as at the start but the program, its window and the options */
        port_log("the game starts again\n");
        if (with_window) window_restart();
        point_restart();
        image_fill(elf);
    }
    window_took("the console's memory");
    language_files();
    window_took("the languages' files");
    if (cli.arcade) cli.arcade = 0, window_arcade();
    game_main(1, args);
    return 0;
}
