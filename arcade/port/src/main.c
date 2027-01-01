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
 *   --rollback N    in a fight, after each frame goes N back and plays them twice, with other buttons and with the same ones
 *   --ends          with --rollback: only from the frame a fight ends in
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
#ifndef _WIN32
#include <unistd.h>
#endif
#include <stdlib.h>
#include <string.h>
#include <xmmintrin.h>
#include "system.h"
#include "united.h"
#include "later.h"
#include "gfx.h"
#include "window.h"
#include "sound.h"
#include "options.h"
#include "gpu.h"
#include "over.h"
#include "curtain.h"
#include "menu.h"
#include "training.h"
#include "dummy.h"
#include "place.h"
#include "report.h"
#include "point.h"
#include "same.h"
#include "back.h"
#include "trial.h"
#include "net.h"
#include "portraits.h"
#include "lever.h"
#include "talk.h"
#include "buttons.h"
#include "room.h"
#include "meet.h"
#include "link.h"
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
    static LEVER levers[2];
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
    return lever_passes(&levers[player], b, 2, 4, 8);
}

int port_nested;
static int asked;                       /* the controls, since the last frame: the main loop does it once in each */

void port_input(void)
{
    int i;

    asked = 1;

    if (net_plays()) { net_input(); goto looked; }
    port_switch = 0;
    for (i = 0; i < 4; i++) port_pad[i] = 0;
    if (window) window_input();
    if (net_on()) return;               /* the board starts: nobody touches it */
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
looked:
    /* without a window nothing looks at the frames that are not saved */
    gfx_skip = back_quiet ? 1 : window ? placing != 0 || replay_skips() || trial_skips() : !draw_all && !event_looks();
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

/* --over N: --shot, N times larger, with what the port draws over the game */
static int over_shot;
static void save_over(const char *file, int k)
{
    int wide = options.wide ? 856 * k : 640 * k, high = 480 * k, gx = (wide - 640 * k) / 2, x, y, i, c;
    unsigned long *p = calloc(wide * high, 4);
    FILE *f;

    if (!p) return;
    gfx_here();
    for (y = 0; y < high; y++) for (x = 0; x < 640 * k; x++) p[y * wide + gx + x] = gfx_screen[y / k][x / k];
    over_frame(wide, high);
    for (i = 1; i < OVERS; i++) {
        const LAYER *l = &over[i];
        if (!l->dots) continue;
        for (y = 0; y < l->h * l->times; y++) for (x = 0; x < l->w * l->times; x++) {
            unsigned long d = l->dots[y / l->times * l->w + x / l->times], a = d >> 24, *t, r = 0;
            if (!a || l->x + x < 0 || l->x + x >= wide || l->y + y < 0 || l->y + y >= high) continue;
            t = &p[(l->y + y) * wide + l->x + x];
            for (c = 0; c < 24; c += 8) r |= ((d >> c & 255) * a + (*t >> c & 255) * (255 - a)) / 255 << c;
            *t = r;
        }
    }
    if ((f = fopen(file, "wb"))) {
        fprintf(f, "P6\n%d %d\n255\n", wide, high);
        for (i = 0; i < wide * high; i++) fputc(p[i] >> 16, f), fputc(p[i] >> 8, f), fputc(p[i], f);
        fclose(f);
    }
    free(p);
}

static void save(const char *file)
{
    unsigned long *p;

    if (over_shot) { save_over(file, over_shot); return; }

    if (times && (p = malloc(640 * 480 * 4 * times * times))) {
        if (gpu_draw(p, times)) write_picture(file, p, times);
        free(p);
    } else {
        gfx_here();
        write_picture(file, gfx_screen[0], 1);
    }
}

/* the intro goes on while the other player comes; then both boards start again */
static int meets;
static const char *in_room;             /* --net-room host, or a code: to try the room without the menu */

static void to_log(const char *line) { fprintf(stderr, "%s\n", line); }
static int room_here(void)
{
    static NETLINE line;
    static char shown, shown_to[200];
    const char *name = net_my_name ? net_my_name : "PLAYER";
    int host = !strcmp(in_room, "host"), is;

    room_note = hall_note = to_log;
    if (!(host ? room_create(name, net_set >= 0 ? net_set : 0) : room_look() && room_call(in_room, name))) { fprintf(stderr, "room: %s\n", room_wrong()); return 0; }
    while ((is = room_frame()) != ROOM_STARTS) {
        if (is == ROOM_FAILED) { fprintf(stderr, "room: %s\n", room_wrong()); return 0; }
        if (host && !shown && *room_mine()->code) shown = 1, *meet_token() ? hall_host(meet_code(), meet_token(), room_version()), net_hall = &hall_here : 0, fprintf(stderr, "room: %s, %s\n", room_mine()->code, room_reach() == ROOM_ANYWHERE ? "for anyone" : "this network");
        if (is == ROOM_FOUND && shown < 2) shown = 2, room_is(1, 0), fprintf(stderr, "room: with %s\n", room_rival());
        if (net_hall && host && getenv("KOFXI_OPEN_ROOM")) hall_opens(1, room_mine()->set, room_state() != ROOM_WAITS, name);        /* tests: it is in the list */
        if (net_hall) net_hall->frame(), hall_next(0, shown_to, sizeof shown_to);
#ifndef _WIN32
        usleep(1000);
#endif
        window_rest();
    }
    if (host && getenv("KOFXI_OPEN_ROOM")) hall_plays(1);
    fprintf(stderr, "room: starts, %d ms\n", room_ping());
    return room_line(&line) && (net_line = &line);
}

/* --net-watch CODE: to see the first fight that they play, without the menu */
static const char *watched;
static int watch_here(void)
{
    static unsigned char p[HALL_LONG];
    static HALL_IS who;
    int n, is, was = -1;

    hall_note = to_log;
    hall_watch(watched, "THE JUDGE", room_version()), net_hall = &hall_here;
    while ((is = hall_frame()) <= HALL_LOST) {
        if (is != was) fprintf(stderr, "hall: %d\n", was = is);
        while ((n = hall_next(0, p, sizeof p)) >= 0) {
            if (*p == 'S') memcpy(&who, p, sizeof who), fprintf(stderr, "hall: %s and %s, set %d, %d - %d, how %d, %d watch\n", who.name[0], who.name[1], who.set, who.won[0], who.won[1], who.state, who.people);
            else if (*p == 'T') fprintf(stderr, "hall: %d %s says %s\n", p[1], p + 2, ((HALL_SAYS *)p)->text);
            else if (*p == 'F') return replay_live(p, n, &who);
        }
        window_rest();
#ifndef _WIN32
        usleep(1000);
#endif
    }
    fprintf(stderr, "hall: %d\n", is);
    return 0;
}

static void meet(void)
{
    int is;

    while (!(is = net_meet()) && net_greets()) window_rest();
    if (!is) return;
    meets = 0;
    if (is < 0) {
        char why[160];
        snprintf(why, sizeof why, "%s", net_says());
        net_end();
        if (!window_can_pick) { fprintf(stderr, "%s\n", why); exit(3); }
        window_error(why);
    } else board_again();
}

void port_frame_end(void)
{
    const short *sound;
    static int more;
    static double done;
    double from;
    int i, n;

    if (done) report_spent(SPENT_GAME, done);

    port_nested = !asked;
    asked = 0;
    port_frames++;
    over_tick();
    if (dirt) soil();
    board_frame();
    if (back_quiet) {                   /* it is played again: nobody sees it */
        sound_frame(0, 0);
        if (same_back) same_frame();
        net_frame();
        done = report_clock();
        return;
    }
    from = report_clock();
    if (uneven) more = port_frames / 700 % 2 ? 2 : -2;
    n = sound_frame(&sound, more);
    if (window && placing) place_frame();       /* as fast as it goes */
    else if (window && replay_skips()) {}
    else if (window && trial_on && gfx_skip) {}
    else if (window) {
        static const short silence[2][1024];
        if (curtain > 0 && n <= 1024) {         /* and the sound goes with the picture */
            static short lower[1024][2];
            for (i = 0; i < n * 2; i++) lower[0][i] = sound[i] * (1 - curtain);
            sound = lower[0];
        }
        more = window_sound(options.speed ? silence[0] : sound, n);
        report_spent(SPENT_SOUND, from);
        trial_shown();
        window_show();
        trial_frame();
        report_frame();
        for (i = options.speed == 1 ? port_frames % 3 == 0 : options.speed ? 2 * options.speed - 3 : 0; i > 0; i--) {   /* slower: 75% is one of each three, twice; then all of them, 2 or 4 times */
            more = window_sound(silence[0], 735);
            window_show();
        }
        while (!net_on() && (menu_frame() || replay_waits())) {        /* the menu is open, or the pause: the game waits */
            window_paused = menu_is_open();
            more = window_sound(silence[0], 735);
            window_show();
            window_input();
            report_rest();
        }
        window_paused = 0;
        if (!net_on()) {
            point_frame();
            dummy_frame();
            place_frame();
        }
    }
#ifndef _WIN32
    else if (watched) while (replay_waits()) usleep(1000);
#endif
    if (meets) meet();
    if (replay_frame()) {
        if (play || watched) { same_end(); exit(replay_was_wrong()); }
        replay_stop();
#ifdef KOFXI_UNITED
        united_leave();                 /* to REPLAYS, in the main menu */
#else
        board_again();
#endif
    }
    if (same_file || same_again || same_back) same_frame();
    buttons_frame();
    talk_frame();
    net_frame();
    if (net_gone() && window_can_pick) {
        char why[160];
        snprintf(why, sizeof why, "%s", net_says());
        net_end();
        back_quiet = 0;
#ifdef KOFXI_UNITED
        if (united->net) {              /* to NETPLAY, that says it */
            snprintf(united->said, sizeof united->said, "%s", strcmp(why, "the end") ? why : "");
            united_leave();
        }
#endif
        curtain = 0;
        if (strcmp(why, "the end")) window_error(why);
        board_again();                  /* from its intro */
    }
    if (net_gone()) { fprintf(stderr, "%s\n", net_says()); exit(0); }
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
#ifdef _WIN32
#define API(type) __declspec(dllimport) type __stdcall
API(void *) ConvertThreadToFiber(void *);
API(void *) CreateFiberEx(unsigned long commit, unsigned long reserve, unsigned long flags, void (__stdcall *run)(void *), void *);
API(void) SwitchToFiber(void *);
static void *theirs, *ours;
#else                                   /* and in Linux a context, with its stack */
#include <sys/mman.h>
#include <ucontext.h>
#define STACK (8 << 20)
static ucontext_t contexts[2], *theirs, *ours, *runs;
static void SwitchToFiber(ucontext_t *to) { ucontext_t *from = runs; runs = to; swapcontext(from, to); }
#endif
static const char *answer;

/* the greeting, once they have found each other in the menu. 0: well */
static const char *greet(void)
{
    double from = report_clock();
    int is;

    net_line = united->net;
    net_my_name = united->name;
    net_set = united->set;
    if (getenv("KOFXI_NET_RANDOM")) net_random = strtoul(getenv("KOFXI_NET_RANDOM"), 0, 0);       /* tests */
    while (!(is = net_meet())) {
        window_input();
        window_rest();
        if (report_clock() - from > 20000) { net_end(); return "THE OTHER PLAYER DOES NOT ANSWER"; }
    }
    if (is > 0) return 0;
    snprintf(united->said, sizeof united->said, "%s", net_says());
    net_end();
    return united->said;
}

/* what the player comes for: a match, or a fight that is kept. 0: well */
static const char *comes_for(void)
{
    net_hall = united->hall;
    if (united->net) return greet();
    if (united->begins) return replay_live(united->begins, united->begins_n, united->room) ? 0 : replay_wrong();
    return !united->replay || replay_open(united->replay) ? 0 : replay_wrong();
}

static void to_the_other(void)
{
    unsigned long csr = _mm_getcsr();

    replay_stop();
    board_save();
    options_save();
    later_wait();                       /* the other version reads some of it */
    window_hide();
    answer = 0;
    portraits_rest = 1;                 /* nothing of this version's works behind the other */
    SwitchToFiber(theirs);
    portraits_rest = 0;
    _mm_setcsr(csr);                    /* and here the player comes back */
    report_comes(united->left), report_step("black");
    options_load();
    window_again();
    report_step("the window");
    report_rest();
}

void united_new(void)
{
    replay_stop();
    board_save();
    options_save();
    united->start_new();
    menu_notice("THE NEW VERSION", "IT STARTS THE NEXT TIME");
}

void united_leave(void)
{
    static const short silence[2][1024];
    const char *wrong;

    int still;

    for (still = 0; still < 3; still += curtain >= 1) {             /* what was seen, to black, and black in all the pictures Windows may keep. With EXIT, online, it is already */
        curtain = curtain < 1 ? curtain + 1 / 16.0f : 1;
        window_sound(silence[0], 735);
        window_show();
        window_input();
        report_rest();
    }
    to_the_other();
    while ((wrong = comes_for())) {
        if (wrong != united->said) snprintf(united->said, sizeof united->said, "%s", wrong);
        to_the_other();
    }
    report_step("the other player");
    curtain = 0;
    board_again();                      /* from its intro, as it says it will; or to the match */
}

static const char *begin(void)
{
    const char *wrong;

    report_comes(united->left), report_step("black");
    options_load();
    if (window) window_again();
    else if (!(window = window_open())) return "The window of the arcade version cannot be made.";
    report_step("the window");
    if ((wrong = cart_prepare()) != 0) {
        window_hide();
        return wrong;
    }
    _mm_setcsr(_mm_getcsr() | 0x8040);
    if (cart_new || (united->people && !port_ps2_there())) guest_offer();
    if (port_ps2_there()) guest_mend();
    if (united->only_ready) { window_hide(); return ""; }
    files_keep();
    atexit(report_end);
    board_open();
    port_guest_commands();
    report_step("the board");
    while ((wrong = comes_for())) {
        if (wrong != united->said) snprintf(united->said, sizeof united->said, "%s", wrong);
        to_the_other();
    }
    report_step("the other player");
#ifdef KOFXI_DEV
    if ((wrong = getenv("KOFXI_NET")) != 0 && *wrong) {
        net.peer = strcmp(wrong, "host") ? wrong : 0;
        meets = 1;
    }
    if (getenv("KOFXI_ROLLBACK_TEST")) chance = 3, port_same_seed = 1, trial_start();
#endif
    _mm_setcsr(_mm_getcsr() | 0x8040);
    restart_run(kof_main);
    window_hide();
    return 0;
}

#ifdef _WIN32
static void __stdcall own(void *unused)
#else
static void own(void)
#endif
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
#ifdef _WIN32
    if (!theirs) theirs = ConvertThreadToFiber(0);
    if (!ours) ours = CreateFiberEx(65536, 8 << 20, 1, own, 0);         /* 1: with the floating point's registers */
#else
    if (!ours) {
        void *stack = mmap(0, STACK, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_STACK, -1, 0);
        if (stack != MAP_FAILED && !getcontext(&contexts[1])) {
            mprotect(stack, 4096, PROT_NONE);       /* past its end there is nothing: it is seen */
            contexts[1].uc_stack.ss_sp = stack, contexts[1].uc_stack.ss_size = STACK, contexts[1].uc_link = 0;
            makecontext(&contexts[1], own, 0);
            theirs = runs = &contexts[0], ours = &contexts[1];
        }
    }
#endif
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
        else if (!strcmp(argv[i], "--rollback") && i + 1 < argc) {
            same_back = atol(argv[++i]);
            if (same_back < 1 || same_back > 16) same_back = 7;
            back_start(same_back + 1);
        }
        else if (!strcmp(argv[i], "--ends")) same_every = 0;
        else if (!strcmp(argv[i], "--check-buttons")) buttons_test = 1;
        else if (!strcmp(argv[i], "--net-host")) meets = 1;
        else if (!strcmp(argv[i], "--net-join") && i + 1 < argc) meets = 1, net.peer = argv[++i];
        else if (!strcmp(argv[i], "--net-room") && i + 1 < argc) in_room = argv[++i];
        else if (!strcmp(argv[i], "--net-watch") && i + 1 < argc) watched = argv[++i];
        else if (!strcmp(argv[i], "--net-say") && i + 1 < argc) talk_test = argv[++i];
        else if (!strcmp(argv[i], "--net-port") && i + 1 < argc) net.port = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--net-delay") && i + 1 < argc) net.delay = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--net-window") && i + 1 < argc) net.window = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--net-bad") && i + 3 < argc) i += 3, link_bad(atoi(argv[i - 2]), atoi(argv[i - 1]), atoi(argv[i]));
        else if (!strcmp(argv[i], "--net-random") && i + 1 < argc) net_random = strtoul(argv[++i], 0, 0);
        else if (!strcmp(argv[i], "--net-fault") && i + 1 < argc) net_fault = strtoul(argv[++i], 0, 0);
        else if (!strcmp(argv[i], "--net-name") && i + 1 < argc) net_my_name = argv[++i];
        else if (!strcmp(argv[i], "--net-set") && i + 1 < argc) net_set = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--over") && i + 1 < argc) over_shot = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--net-frames") && i + 1 < argc) net_frames = max_frames = strtoul(argv[++i], 0, 0), max_frames = ~0UL;
        else if (!strcmp(argv[i], "--net-sums") && i + 1 < argc) net_file = argv[++i];
        else if (!strcmp(argv[i], "--net-fast") && i + 1 < argc) net_fast = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--rollback-test")) chance = 3, port_same_seed = 1, trial_on = 1;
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
    if (trial_on) trial_start();
    if (watched && !watch_here()) { fprintf(stderr, "nothing to be seen: %s\n", replay_wrong()); return 2; }
    if (play && !replay_open(play)) { fprintf(stderr, "%s: %s\n", play, replay_wrong()); return 2; }
    if (in_room) {                      /* once all is open: the other one does not wait for it */
        if (!room_here()) return 1;
        meets = 1;
    }
    restart_run(kof_main);
    return 0;
}
#endif
