/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* main.c - starts the port: options, then the game's own main() (kof_main here).
 *
 *   --data DIR      the cartridge's files (default: data)
 *   --frames N      leave after N frames
 *   --shot N FILE   the screen of frame N as a PPM picture; it can be given more than once
 *   --hold N M P BITS   player P (0, 1) holds those buttons from frame N for M frames; 0x10000: a coin,
 *                   0x20000: the TEST switch, 0x40000: SERVICE
 *   --random SEED   both players press at random and never run out of coins (to look for crashes)
 *   --alone         with it, only player 1 does: the other one is the computer
 *   --dirt SEED     leave rubbish in the stack every frame (to find variables read before they are set)
 *   --uneven        the sound goes a little faster and slower, as each PC's card asks for
 *   --record        keep each fight in the folder replays, whatever the options say
 *   --play FILE     see one of them, say whether it was the same fight, and leave (without a window, 1 if it was not)
 *   --jumps         with it, go back and forward at random sixty times
 *   --same FILE     what there is in each frame, to compare two runs of the same fight
 *   --again N       in a fight, plays N frames, goes back and plays them again: is it the same?
 *   --no-window     run as fast as it can and show nothing
 *   --draw-all      draw every frame even without a window
 *   --compare N     every N frames, draw it with the graphics card too and say how much it differs
 *   --times N       --shot saves what the graphics card draws, at N times 640 x 480
 *   --wav FILE      record the sound
 *   --fixed-clock   the same random numbers every time, for runs that must repeat
 *   --slow-clock N  a look at the clock takes N microseconds (100 to 3000): what is loaded over
 *                   several frames is left half done in many of them, as on a slow machine */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <xmmintrin.h>
#include "system.h"
#include "united.h"
#include "gfx.h"
#include "window.h"
#include "sound.h"
#include "options.h"
#include "gpu.h"
#include "over.h"
#include "menu.h"
#include "training.h"
#include "dummy.h"
#include "place.h"
#include "report.h"
#include "point.h"
#include "same.h"
#include "replay.h"

void kof_main(void);
void board_again(void);

static unsigned long max_frames;

static struct { unsigned long frame; const char *file; } shots[64];
static int shot_count;

static struct { unsigned long from, n; int player; unsigned long bits; } holds[256];
static int hold_count;
static int window, draw_all;
int port_no_logos(void) { return window != 0; }
static int times;                       /* 0: raster.c's */
static unsigned long compare;           /* every how many frames */
static unsigned long chance;
static int alone, uneven, record;
static const char *play;
static unsigned long dirt;              /* what the rubbish begins with */

static unsigned long dice(void)
{
    chance ^= chance << 13;
    chance ^= chance >> 17;
    return chance ^= chance << 5;
}

/* what a system call may leave where the game's next functions have their variables */
static __attribute__((noinline, optimize("no-tree-dse"))) void soil(void)
{
    volatile unsigned long a[8192];
    unsigned long x = dirt;
    int i;
    for (i = 0; i < 8192; i++) {        /* small numbers and addresses that are not */
        x = x * 1664525 + 1013904223;
        a[i] = x >> 30 == 0 ? 0 : x >> 30 == 1 ? x >> 8 & 0xFF : x >> 30 == 2 ? 0x400040 : x;
    }
    dirt = x | 1;
}

/* A lever cannot go two opposite ways at once; a keyboard and a controller of only buttons can. up and down are the bits
 * 1 and 2, left and right 4 and 8 */
unsigned long window_lever(int player, unsigned long b)
{
    static unsigned long before[2], last[2];    /* last: of each pair, the one that came last */
    unsigned long pair, was = before[player], new = b & ~was;

    before[player] = b & 15;
    for (pair = 3; pair <= 12; pair <<= 2) {
        if ((new & pair) == pair) last[player] &= ~pair;        /* both in the same frame: neither */
        else if (new & pair) last[player] = (last[player] & ~pair) | (new & pair);
        if ((b & pair) != pair) continue;
        b &= ~pair;
        if (options.socd == 1 && pair == 3) b |= 1;
        if (options.socd == 2) b |= last[player] & pair;
    }
    return b;
}

void port_input(void)
{
    int i;

    port_switch = 0;
    for (i = 0; i < 4; i++) port_pad[i] = 0;
    if (window) window_input();
    for (i = 0; i < hold_count; i++) {
        if (port_frames < holds[i].from || port_frames >= holds[i].from + holds[i].n) continue;
        if (holds[i].bits & 0x10000) {
            if (port_frames == holds[i].from) port_coin[holds[i].player & 1]++;
        } else {
            port_pad[holds[i].player & 3] |= holds[i].bits & 0xFFFF;
            if (holds[i].bits & 0x20000) port_switch |= SWITCH_TEST;
            if (holds[i].bits & 0x40000) port_switch |= SWITCH_SERVICE;
        }
    }
    if (replay_input()) {}
    else if (same_input()) {}
    else if (chance) {
        static unsigned long held[2];
        for (i = 0; i < 2 - alone; i++) {
            if (dice() % 6 == 0) held[i] = dice() % 10 | (dice() & dice() & 0x1F0) | (dice() % 40 == 0 ? 0x8000 : 0);
            if ((held[i] & 3) == 3) held[i] &= ~3UL;
            port_pad[i] = held[i];
            if (port_frames > 600 && port_frames % 300 == 0) port_coin[i] = 1;
        }
    }
    same_input_was();
    if (!replay_playing()) training_input();
    dummy_input();
    replay_input_was();
    /* without a window nothing looks at the frames that are not saved */
    gfx_skip = window ? placing != 0 || replay_skips() : !draw_all && !event_looks();
    if (compare && (port_frames + 1) % compare == 0) gfx_skip = 0;
    for (i = 0; i < shot_count; i++) if (shots[i].frame == port_frames + 1) gfx_skip = 0;
}

static void write_picture(const char *file, const unsigned long *pic, int k)
{
    FILE *f = fopen(file, "wb");
    int x, y;

    if (!f) return;
    fprintf(f, "P6 %d %d 255\n", 640 * k, 480 * k);
    for (y = 0; y < 480 * k; y++)
        for (x = 0; x < 640 * k; x++) {
            unsigned long c = *pic++;
            fputc(c >> 16, f); fputc(c >> 8, f); fputc(c, f);
        }
    fclose(f);
}

static void compare_frame(void)
{
    static unsigned long card[480][640];
    static long worst, frames, total, little;
    static int most;
    long far = 0, near = 0;
    const unsigned long *a = &card[0][0], *b = &gfx_screen[0][0];
    int i, k;

    if (!gpu_draw(card[0], 1)) { fprintf(stderr, "no graphics card\n"); exit(1); }
    for (i = 0; i < 640 * 480; i++) {
        int d = 0;
        for (k = 0; k < 24; k += 8) {
            int e = abs((int)(a[i] >> k & 255) - (int)(b[i] >> k & 255));
            if (e > d) d = e;
        }
        if (d > 8) far++; else if (d) near++;
        if (d > most) most = d;
    }
    frames++;
    total += far;
    little += near;
    if (far > 300) printf("frame %lu: %ld dots differ, %ld a little\n", port_frames, far, near);
    if (far > worst) {
        worst = far;
        write_picture("worst_card.ppm", card[0], 1);
        write_picture("worst.ppm", gfx_screen[0], 1);
    }
    if (max_frames && port_frames + compare > max_frames)
        printf("%ld frames compared: %.1f dots of each differ (%ld in the worst, by up to %d), %.0f a little\n",
               frames, (double)total / frames, worst, most, (double)little / frames);
}

static void save(const char *file)
{
    unsigned long *p;

    if (times && (p = malloc(640 * 480 * 4 * times * times))) {
        if (gpu_draw(p, times)) write_picture(file, p, times);
        free(p);
    } else {
        gfx_here();
        write_picture(file, gfx_screen[0], 1);
    }
}

void port_frame_end(void)
{
    const short *sound;
    static int more;
    static double done;
    double from;
    int i, n;

    if (done) report_spent(SPENT_GAME, done);

    port_frames++;
    over_tick();
    if (dirt) soil();
    board_frame();
    from = report_clock();
    if (uneven) more = port_frames / 700 % 2 ? 2 : -2;
    n = sound_frame(&sound, more);
    if (window && placing) place_frame();       /* as fast as it goes */
    else if (window && replay_skips()) {}
    else if (window) {
        static const short silence[2][1024];
        more = window_sound(options.speed ? silence[0] : sound, n);
        report_spent(SPENT_SOUND, from);
        window_show();
        report_frame();
        for (i = options.speed == 1 ? port_frames % 3 == 0 : options.speed ? 2 * options.speed - 3 : 0; i > 0; i--) {   /* slower: 75% is one of each three, twice; then all of them, 2 or 4 times */
            more = window_sound(silence[0], 735);
            window_show();
        }
        while (menu_frame() || replay_waits()) {        /* the menu is open, or the pause: the game waits */
            window_paused = menu_is_open();
            more = window_sound(silence[0], 735);
            window_show();
            window_input();
            report_rest();
        }
        window_paused = 0;
        point_frame();
        dummy_frame();
        place_frame();
    }
    if (replay_frame()) {
        if (play) { same_end(); exit(replay_was_wrong()); }
        replay_stop();
        menu_replays();
        board_again();
    }
    if (same_file || same_again) same_frame();
    if (compare && port_frames % compare == 0 && port_frames > 60) compare_frame();
    for (i = 0; i < shot_count; i++) if (shots[i].frame == port_frames) save(shots[i].file);
    if (max_frames && port_frames >= max_frames) {
        same_end();
        fprintf(stderr, "%lu frames\n", port_frames);
        exit(0);
    }
    done = report_clock();
}

void port_guest_commands(void);         /* actcmd.c */

#ifdef KOFXI_UNITED
UNITED *united;

/* The PS2 version waits in the middle of whatever it was doing while this one is played, and this one while the other is: so it has a
 * stack of its own, a fiber of Windows. All of it goes on being one thread. */
#define API(type) __declspec(dllimport) type __stdcall
API(void *) ConvertThreadToFiber(void *);
API(void *) CreateFiberEx(unsigned long commit, unsigned long reserve, unsigned long flags, void (__stdcall *run)(void *), void *);
API(void) SwitchToFiber(void *);
static void *theirs, *ours;
static const char *answer;

void united_leave(void)
{
    unsigned long csr = _mm_getcsr();

    replay_stop();
    board_save();
    options_save();
    window_hide();
    answer = 0;
    SwitchToFiber(theirs);
    _mm_setcsr(csr);                    /* and here the player comes back */
    options_load();
    window_again();
    report_rest();
    board_again();                      /* from its intro, as it says it will */
}

static const char *begin(void)
{
    const char *wrong;

    options_load();
    if (window) window_again();
    else if (!(window = window_open())) return "The window of the arcade version cannot be made.";
    if ((wrong = cart_prepare()) != 0) {
        window_hide();
        return wrong;
    }
    _mm_setcsr(_mm_getcsr() | 0x8040);
    if (cart_new || (united->people && !port_ps2_there())) guest_offer();
    if (port_ps2_there()) guest_mend();
    files_keep();
    atexit(report_end);
    board_open();
    port_guest_commands();
    _mm_setcsr(_mm_getcsr() | 0x8040);
    restart_run(kof_main);
    window_hide();
    return 0;
}

static void __stdcall own(void *unused)
{
    for (;;) {                          /* again only if it could not start */
        answer = begin();
        SwitchToFiber(theirs);
    }
}

const char *atomiswave_run(UNITED *with)
{
    unsigned long csr = _mm_getcsr();

    united = with;
    if (!theirs) theirs = ConvertThreadToFiber(0);
    if (!ours) ours = CreateFiberEx(65536, 8 << 20, 1, own, 0);         /* 1: with the floating point's registers */
    if (!theirs || !ours) return "There is no memory for the arcade version.";
    SwitchToFiber(ours);
    _mm_setcsr(csr);
    return answer;
}
#else
int main(int argc, char **argv)
{
    const char *wrong;
    int i, want = 1;

    for (i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--data") && i + 1 < argc) port_data = argv[++i];
        else if (!strcmp(argv[i], "--frames") && i + 1 < argc) max_frames = atol(argv[++i]);
        else if (!strcmp(argv[i], "--shot") && i + 2 < argc && shot_count < 64) {
            shots[shot_count].frame = atol(argv[++i]);
            shots[shot_count++].file = argv[++i];
        }
        else if (!strcmp(argv[i], "--hold") && i + 4 < argc && hold_count < 256) {
            holds[hold_count].from = atol(argv[++i]);
            holds[hold_count].n = atol(argv[++i]);
            holds[hold_count].player = atoi(argv[++i]);
            holds[hold_count++].bits = strtoul(argv[++i], 0, 0);
        }
        else if (!strcmp(argv[i], "--random") && i + 1 < argc) chance = strtoul(argv[++i], 0, 0) | 1;
        else if (!strcmp(argv[i], "--wav") && i + 1 < argc) sound_record(argv[++i]);
        else if (!strcmp(argv[i], "--compare") && i + 1 < argc) compare = atol(argv[++i]);
        else if (!strcmp(argv[i], "--times") && i + 1 < argc) times = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--same") && i + 1 < argc) same_file = argv[++i];
        else if (!strcmp(argv[i], "--again") && i + 1 < argc) same_again = atol(argv[++i]);
        else if (!strcmp(argv[i], "--no-window")) want = 0;
        else if (!strcmp(argv[i], "--alone")) alone = 1;
        else if (!strcmp(argv[i], "--record")) record = 1;
        else if (!strcmp(argv[i], "--jumps")) replay_jumps = 1;
        else if (!strcmp(argv[i], "--play") && i + 1 < argc) play = argv[++i];
        else if (!strcmp(argv[i], "--uneven")) uneven = 1;
        else if (!strcmp(argv[i], "--dirt") && i + 1 < argc) dirt = strtoul(argv[++i], 0, 0) | 1;
        else if (!strcmp(argv[i], "--draw-all")) draw_all = 1;
        else if (!strcmp(argv[i], "--fixed-clock")) port_same_seed = 1;
        else if (!strcmp(argv[i], "--slow-clock") && i + 1 < argc) port_same_seed = 1, port_clock_step = atoi(argv[++i]);
        else {
            fprintf(stderr, "unknown option: %s\n", argv[i]);
            return 2;
        }
    }
    options_load();
    if (record) options.replays = 1;
    if (want) window = window_open();
    if (!window && !max_frames && !play) {
        fprintf(stderr, "no window in this build: use --frames\n");
        return 2;
    }
    if ((wrong = cart_prepare()) != 0) {
        fprintf(stderr, "%s\n", wrong);
        window_error(wrong);
        return 1;
    }
    _mm_setcsr(_mm_getcsr() | 0x8040);  /* FPSCR's DN: denormals are zero, as the game sets it */
    if (cart_new) guest_offer();
    if (port_ps2_there()) guest_mend();
    files_keep();
    if (window) atexit(report_end);
    board_open();
    port_guest_commands();
    if (play && !replay_open(play)) { fprintf(stderr, "%s: %s\n", play, replay_wrong()); return 2; }
    restart_run(kof_main);
    return 0;
}
#endif
