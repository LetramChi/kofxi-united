/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* board.c - the Atomiswave board under its own library. The library (sx_*: coins and credits, the
 * bookkeeping, the operator's test menu) is the original's source, atomiswave/src/lib/sx: the
 * Makefile builds it with the addresses of the board's chips changed to the variables below. Here is
 * what it finds there: the switches, the battery-backed memory, the clock, and the game's own
 * records, which stay in files. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>
#ifdef _WIN32
#include <io.h>
#endif
#include "kofxi.h"
#include "united.h"
#include "system.h"
#include "point.h"
#include "options.h"
#include "trial.h"
#include "net.h"
#include "training.h"

/* ---- the board's memory and ports, for the library ---- */
unsigned char board_sram[0x20000] __attribute__((aligned(32)));
unsigned char board_flash[0x20000] __attribute__((aligned(32)));     /* empty: no serial number, no tournament log */
unsigned char board_port[0x300];                /* 0x280 coin switches (0: closed), 0x284 devices, 0x288 meters, 0x28C outputs */
unsigned char board_dma[4];                     /* never busy */
unsigned char board_ram[0x800000] __attribute__((aligned(32)));      /* what MEMORY TEST tries */

/* ---- what it is asked for outside this file ---- */
typedef struct { unsigned char type, mode, more[15]; } COIN_SETTING;
extern struct { unsigned char type, flag[4], unk5, mode; } sxCredit;
COIN_SETTING *sxSystemSettingGet(void);
SX_SYSTEM_CONFIG *sxConfigGetPtr(void);
unsigned long *sxSysGetTime(void);              /* frames, and how many times they went over */
void sxCreditSetType(unsigned char free_play);
long sxBackupSaveSetting(unsigned long at);
long sxBackupSaveConfig(unsigned long at);
long sxBackupSaveTime(unsigned long at, unsigned char copy);
long sxSmIsActive(void);

/* ---- the frame's interrupt ---- */
static void (*vblank)(void);

long syCallbackAddHandler(long type, void (*func)(void), long priority, void *arg) { vblank = func; return 1; }
void syCallbackDeleteHandler(long id) { vblank = 0; }
long syCallbackGetNestCount(void) { return 1; }
void pdSetIntFunction(void (*func)(void)) {}
long sxSysLock(void) { return 1; }
void sxSysUnlock(void) {}
long syVideoGetCableType(void) { return 3; }    /* the board's own mode, 640 x 480 */
void kmGetCurrentScanline(long *line) { *line = 1000; }

/* no guns */
void (*sxGunUser)(void);
void sxGunInit(long mode, unsigned long ports) {}
void sxGunRead(void) {}
void sxGunFrame(void) {}
void sxGunReadTrigger(void) {}

/* ---- controls: what is held, as Sega's library gives it ---- */
unsigned long port_pad[4];
unsigned long port_coin[2];
unsigned long port_switch;
static int test_wanted;

typedef struct {
    unsigned long id, support, on, off, press, release;
    unsigned short r, l;
    short x1, y1, x2, y2;
    char *name;
    void *extend;
    unsigned long old;
    void *info;
} PERIPHERAL;
static PERIPHERAL pads[4];

void pdInitPeripheral(long logic, void *in, void *out) {}

void pdExecPeripheralServer(void)
{
    static const struct { unsigned short maple, bit; } map[10] = {
        { 8, 0x8000 }, { 4, 0x10 }, { 2, 0x20 }, { 1, 0x40 }, { 0x400, 0x80 }, { 0x200, 0x100 },
        { 0x10, 1 }, { 0x20, 2 }, { 0x40, 4 }, { 0x80, 8 }
    };
    extern unsigned short g_scene_number;           /* what the game is showing */
    int i, k;

    port_input();
    /* the test menu, asked for in the options: the TEST switch, once the game listens to it (frame.c) */
    if (test_wanted == 4 ? !sxSmIsActive() && g_scene_number != 0 && g_scene_number != 1 && g_scene_number != 0x30E && g_scene_number != 0x30F
                         : test_wanted > 0) {
        test_wanted--;
        port_switch |= SWITCH_TEST;
    }
    for (i = 0; i < 4; i++) {
        unsigned long now = i ? 0 : port_switch, old = pads[i].on;

        for (k = 0; k < 10; k++) if (port_pad[i] & map[k].bit) now |= map[k].maple;
        pads[i].old = old;
        pads[i].on = now;
        pads[i].off = ~now;
        pads[i].press = now & ~old;
        pads[i].release = old & ~now;
    }
}

const PERIPHERAL *pdGetPeripheral(unsigned long port) { return &pads[port / 6 & 3]; }

const PERIPHERAL *pdGetPeripheralDirect(unsigned long port, PERIPHERAL *p, void *data, void *info)
{
    *p = pads[port / 6 & 3];
    return p;
}

/* pad.c reads one player more than there are, with a number taken from past its table */
SX_BUTTONS *sxInputPlayerOf(long no);
SX_BUTTONS *sxInputGetPlayer(long no) { return sxInputPlayerOf(no & 3); }

/* a coin closes the switch of its chute for a few frames */
static int left[2];
static void coins(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        if (left[i]) left[i]--;
        else if (port_coin[i]) { port_coin[i]--; left[i] = 6; }
        if (left[i] > 2) board_port[0x280] &= ~(1 << i); else board_port[0x280] |= 1 << i;
    }
}

/* ---- the battery-backed memory: saves/board.bin ---- */
static FILE *block(long no, const char *mode);
static int fresh;                               /* there was none, or it is empty */

static int empty(void)
{
    unsigned i;
    for (i = 0; i < sizeof board_sram && !board_sram[i]; i++) {}
    return i == sizeof board_sram;
}

void board_save(void)
{
    FILE *f = block(5, "wb");
    if (f) {
        fwrite(board_sram, 1, sizeof board_sram, f);
        fclose(f);
    }
}

/* online both boards begin without coins, records or hours; then the player's are there again */
void board_alone(int on)
{
    static unsigned char kept[sizeof board_sram];

    if (on) memcpy(kept, board_sram, sizeof kept), memset(board_sram, 0, sizeof board_sram);
    else memcpy(board_sram, kept, sizeof kept);
    fresh = empty();
}

void board_open(void)
{
    FILE *f = block(5, "rb");

    memset(board_flash, 0xFF, sizeof board_flash);
    board_port[0x280] = 15;
    if (f) {
        if (fread(board_sram, 1, sizeof board_sram, f) != sizeof board_sram) memset(board_sram, 0, sizeof board_sram);
        fclose(f);
    }
    fresh = empty();
    atexit(board_save);
}

/* ---- the clock is the PC's; the menu cannot change it ---- */
typedef struct { unsigned short year; unsigned char month, day, hour, minute, second, dayofweek; } DATE;

long syRtcGetDate(DATE *d)
{
    time_t now = time(0);
    struct tm *t = localtime(&now);

    d->year = t->tm_year + 1900; d->month = t->tm_mon + 1; d->day = t->tm_mday;
    d->hour = t->tm_hour; d->minute = t->tm_min; d->second = t->tm_sec; d->dayofweek = t->tm_wday;
    return 0;
}

long syRtcSetDate(DATE *d) { return 0; }

/* ---- the board's settings and the port's options are the same ones ---- */
static void options_to_board(void)
{
    SX_SYSTEM_CONFIG *c = sxConfigGetPtr();

    int free_play = options.free_play || options.event;

    if (sxSystemSettingGet()->type != free_play) {
        sxCreditSetType(free_play);
        sxBackupSaveSetting(0x120);
    }
    if (c->advertise != !options.demo_sound || c->language != options.language) {
        c->advertise = !options.demo_sound;
        c->language = options.language;
        sxBackupSaveConfig(0x240);
    }
}

static void board_to_options(void)
{
    if (!options.event) options.free_play = sxSystemSettingGet()->type == 1;
    options.demo_sound = !sxConfigGetPtr()->advertise;
    options.language = sxConfigGetPtr()->language;
}

/* The game calls this once at its start, when the library is ready. On the board it writes the day's
 * figures to the flash; here it is where what is missing is filled in. */
void sxLongBookUpdate(void)
{
    if (fresh) {
        SX_SYSTEM_CONFIG *c = sxConfigGetPtr();
        FILE *f = fopen(FOLDER_SAVES "/play_time.bin", "rb");

        c->area = 1;                            /* as sold in the USA, in English */
        c->language = 1;
        sxBackupSaveConfig(0x240);
        if (f) {                                /* where the first versions kept the time played */
            unsigned long t[2];
            if (fread(t, 4, 2, f) == 2) {
                sxSysGetTime()[0] = t[0];
                sxSysGetTime()[1] = t[1];
                sxBackupSaveTime(0xE0, 0);
                sxBackupSaveTime(0xE0, 1);
            }
            fclose(f);
        }
        fresh = 0;
        board_save();
        remove(FOLDER_SAVES "/play_time.bin");
    }
    if (!options.language_said) options.language = sxConfigGetPtr()->language, options.language_said = 1;      /* what the test menu had */
    options_to_board();
}

void board_test(void) { if (!test_wanted) test_wanted = 4; }
int board_testing(void) { return sxSmIsActive(); }

extern unsigned long g_character_switches[1];             /* select.c's own switches: bit 0 Gai, then Hayate,
                                                 * Adelheid, Silber, Jazu, Shion and Magaki */
static void characters(void)
{
    g_character_switches[0] = (g_character_switches[0] & ~0x7FUL) | (options.hidden ? 0x1F : 0) | (options.bosses ? 0x60 : 0);
}

void board_frame(void)
{
    coins();
    if (vblank) vblank();
    event_frame();
    characters();                               /* the game's start clears them */
    training_frame();
    if (sxSmIsActive()) board_to_options();
    if (port_frames % 3600 == 0) board_save();  /* a minute is all a crash can lose */
}

/* The board starts again when its menu ends, and so does the port */
void sxSysReset(void)
{
    static const char *const gone[] = { FOLDER_SAVES "/buttons.bin", FOLDER_SAVES "/ranking_score.bin", FOLDER_SAVES "/ranking_wins.bin" };
    unsigned i;

    if (empty()) {                              /* ALL SRAM DATA: the game's records too */
        for (i = 0; i < 3; i++) remove(gone[i]);
    } else {
        board_to_options();
    }
    options_save();
    board_save();
    fprintf(stderr, "the board restarts (frame %lu)\n", port_frames);
    restart();
}

void board_again(void)
{
    board_save();
    restart();
}

void board_restart(void)
{
    vblank = 0;
    test_wanted = 0;
    memset(port_coin, 0, sizeof port_coin);
    memset(pads, 0, sizeof pads);
    board_port[0x280] = 15;
    fresh = empty();
}

/* ---- the game's records: a file for each block, in saves ---- */
static FILE *block(long no, const char *mode)
{
    /* block 1, the operator's settings, comes from the options */
    static const char *const names[6] = { "", "settings", "buttons", "ranking_score", "ranking_wins", "board" };
    static const char *const before[2] = { FOLDER_SAVES "/backup%d.bin", "backup%d.bin" };
    static int ready;
    char name[60], old[60];
    int i, k;

    if (no < 1 || no > 5) return 0;
    if (!ready) {
        ready = 1;
#ifdef _WIN32
        mkdir("saves"), mkdir(FOLDER_SAVES);
#else
        mkdir("saves", 0777), mkdir(FOLDER_SAVES, 0777);
#endif
        for (i = 2; i <= 4; i++) {              /* what they were called in the first versions */
            sprintf(name, FOLDER_SAVES "/%s.bin", names[i]);
            for (k = 0; k < 2; k++) {
                FILE *f = fopen(name, "rb");
                if (f) { fclose(f); break; }
                sprintf(old, before[k], i);
                rename(old, name);
            }
        }
    }
    sprintf(name, FOLDER_SAVES "/%s.bin", names[no]);
#ifdef _WIN32
    if (net_on() && *mode == 'r') return 0;             /* the player's buttons and records are his own */
    if ((trial_on || net_on()) && *mode == 'w') return fopen("NUL", mode);  /* and a test leaves them as they were */
#else
    if (net_on() && *mode == 'r') return 0;
    if ((trial_on || net_on()) && *mode == 'w') return fopen("/dev/null", mode);
#endif
    return fopen(name, mode);
}

void sxSramUtlCommit(void) {}
long sxSramUtlInit(unsigned long id, long *size) { return 0; }

/* block 1 is the operator's GAME SETTINGS (settings.c); here they come from the options */
static void game_settings(unsigned char *s)
{
    s[0] = 0;                                   /* the page of its menu */
    s[1] = options.play_time;
    s[2] = options.how_to_play;
    s[3] = options.difficulty - 1;
    s[4] = options.versus_limit;
    s[5] = options.cont;
    s[6] = options.cont_service;
    s[7] = options.blood;
    s[8] = options.flash;
    s[9] = options.vs_mode || options.event;
    s[10] = options.board_music;
    s[11] = options.board_effects;
}

void game_settings_load(void);
extern BACKUP g_backup;
extern char g_sound_volumes[4];                      /* sndmem.c's volumes; 3: the demos are silent */

void board_apply(void)
{
    options_to_board();
    if (sxSmIsActive()) {                       /* its page may be open: only the values */
        unsigned char *s = (unsigned char *)&g_backup.set, page = s[0];
        game_settings(s);
        s[0] = page;
        return;
    }
    game_settings((unsigned char *)&g_backup.set);
    game_settings_load();
    g_sound_volumes[3] = !options.demo_sound;
}

long sxSramUtlLoad(long no, void *buf, long size)       /* not 0: the game writes its defaults */
{
    FILE *f;
    size_t got = 0;

    if (no == 1 && size == 12) {
        game_settings(buf);
        return 0;
    }
    if ((f = block(no, "rb"))) {
        got = fread(buf, 1, size, f);
        fclose(f);
    }
    return got == (size_t)size ? 0 : -1;
}

long sxSramUtlSave(long no, void *buf, long size)
{
    FILE *f;

    if (no == 1 && size == 12) {
        const unsigned char *s = buf;
        options.play_time = s[1];
        options.how_to_play = s[2];
        options.difficulty = s[3] + 1;
        options.versus_limit = s[4];
        options.cont = s[5];
        options.cont_service = s[6];
        if (sxConfigGetPtr()->area != 1) options.blood = s[7];  /* for the USA the page always says OFF */
        options.flash = s[8];
        if (!options.event) options.vs_mode = s[9];
        options.board_music = s[10];
        options.board_effects = s[11];
        options_save();
        return 0;
    }
    if (!(f = block(no, "wb"))) return -1;
    fwrite(buf, 1, size, f);
    fclose(f);
    return 0;
}

/* ---- the debug keyboard and mouse ---- */
void pdKbdInit(void) {}
void pdKbdExit(void) {}
void pdMouseInit(void) {}
void pdMouseExit(void) {}
void pdMouseExecServer(void) {}
void *pdKbdGetData(unsigned long port) { return 0; }
const void *pdMouseGetAxis(unsigned long port) { static const long none[8]; return none; }
const void *pdMouseGetButton(unsigned long port) { static const long none[8]; return none; }

/* ---- the training point ---- */
void board_state(PART *part)
{
    part(&vblank, sizeof vblank);
    part(pads, sizeof pads);
    part(left, sizeof left);
    part(board_port, sizeof board_port);
}
