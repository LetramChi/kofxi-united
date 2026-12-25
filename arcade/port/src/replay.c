/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* replay.c - see replay.h.
 *
 * A fight is a function of a few things: the two teams, some of the game's variables, the operator's settings, where
 * the random numbers are, and the buttons of each frame. SNK's f_8C0CA038 makes everything else again, so that is what
 * a file has, and it weighs a few KB. It has no addresses, and the game's code does not change from one version of the
 * port to the next (it is the board's), so the files last.
 *
 * To see it the board starts again and, instead of its logos, goes straight to f_8C0CA038. Each second has a sum of what
 * is to be seen, so if it is not the same fight it says so. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <dirent.h>
#include <sys/stat.h>
#include "kofxi.h"
#include "system.h"
#include "options.h"
#include "report.h"
#include "training.h"
#include "same.h"
#include "menu.h"
#include "window.h"
#include "over.h"
#include "point.h"
#include "replay.h"

#define FOLDER "replays"
#define KEEP 100
#define MODE_SIZE 2336                  /* g_8C27CA80 to g_8C27D3A0: the game's own state, together in the board's RAM */
#define MARK "KOFXI RP"
#define FORMAT 2


extern unsigned char g_8C27CA80[MODE_SIZE], g_8C27CB5D;
extern unsigned char g_8C27CBA4[4][504];        /* the sides, in it */
extern unsigned char g_8C369E10[16];            /* the operator's settings, as the fight looks at them */
extern unsigned char g_8C2179A0[2], g_8C2179D8[17];     /* the stage, and the order of the arcade's */
extern unsigned char g_8C27D394;                /* who has won: 0, 1 */
extern unsigned short g_8C27CB64;               /* the scene */
void f_8C0CA038(void *task);
void f_8C07A1E4(void);
void f_8C079850(void);
void f_8C0A0906(void);
void f_8C095750(void);
void f_8C079B32(void (*func)(void *task), void *task);

/* what the file begins with. Everything is of 1, 2 or 4 bytes at multiples of its size, the same in every build */
typedef struct {
    char mark[8];
    unsigned long format, check, when[2], frames, moves, sums, kos;
    char version[16];
    signed char winner;
    unsigned char people, who[2][3], stage, ps2, unk[2];
    unsigned long seed, clock, held[2], ko[6];          /* ko: the frames in which somebody was beaten */
    unsigned char mode[MODE_SIZE], settings[16], stages[2], order[17], pad;
} HEAD;

typedef struct { unsigned short frames, pad[2]; } MOVE;         /* for how many frames those buttons are held */

static HEAD head;
static MOVE *moves;
static unsigned long *sums;
static unsigned long move_room, sum_room, at, move, left, wrong_at;
static enum { NOTHING, WRITES, WAITS, PLAYS, SEEN } state;     /* WAITS: for the board to start */
static int ended;
static int taken, waits_for;            /* TAKE OVER: whose place, 1 or 2; frames before it goes on */
static char why[80];

const char *replay_wrong(void) { return why; }
int replay_playing(void) { return state >= WAITS; }
int replay_stage(int mine) { return replay_playing() ? head.stage : mine; }
int replay_ps2(int mine) { return replay_playing() ? head.ps2 : mine; }

/* ---- the state a fight begins with ---- */
static void facts(int put)
{
    unsigned char *sides = head.mode + (g_8C27CBA4[0] - g_8C27CA80);
    int i;

#define FACT(there, here) (put ? memcpy(there, here, sizeof here) : memcpy(here, there, sizeof here))
    FACT(g_8C27CA80, head.mode);
    FACT(g_8C369E10, head.settings);
    FACT(g_8C2179A0, head.stages);
    FACT(g_8C2179D8, head.order);
    if (put) sys_random(head.seed, head.clock);
    else {
        for (i = 0; i < 4; i++) memset(sides + 504 * i + 84, 0, 168);  /* its tasks: addresses, and the fight makes them again */
        head.seed = sys_seed();
        head.clock = sys_clock();
    }
}

void replay_fight(void)
{
    if (state == WAITS) {
        facts(1);
        state = PLAYS;
        at = move = 0;
        left = moves[0].frames;
        return;
    }
    replay_drop();
    if (!options.replays || replay_playing() || training_changes()) return;
    memset(&head, 0, sizeof head);
    facts(0);
    if (!(g_8C27CB5D & 3)) return;
    memcpy(head.mark, MARK, 8);
    head.format = FORMAT;
    head.people = g_8C27CB5D & 3;
    head.stage = options.stage;
    head.ps2 = port_ps2();
    head.held[0] = port_pad[0];
    head.held[1] = port_pad[1];
    snprintf(head.version, sizeof head.version, "%s", report_version());
    at = 0;
    state = WRITES;
}

/* ---- the buttons ---- */
static void *more(void *p, unsigned long *room, unsigned long n, unsigned long size)
{
    if (n < *room) return p;
    if (!(p = realloc(p, (*room += 4096) * size))) exit(1);
    return p;
}

int replay_input(void)
{
    int i;

    if (!replay_playing()) return 0;
    for (i = 0; i < 4; i++) port_pad[i] = 0;
    port_coin[0] = port_coin[1] = 0;
    port_switch = 0;
    for (i = 0; i < 2; i++) port_pad[i] = state == WAITS ? head.held[i] : 0;
    if (state != PLAYS) return 1;
    if (at < head.frames) {             /* with TAKE OVER it can last longer: then the other side does nothing */
        while (!left && ++move < head.moves) left = moves[move].frames;
        if (left) {
            left--;
            for (i = 0; i < 2; i++) port_pad[i] = moves[move].pad[i];
        }
    }
    if (taken) port_pad[taken - 1] = (window_pressed[0] | window_pressed[1]) & 0x1FF;
    return 1;
}

void replay_input_was(void)
{
    MOVE *m;

    if (state != WRITES) return;
    m = head.moves ? &moves[head.moves - 1] : 0;
    if (!m || m->frames == 0xFFFF || m->pad[0] != port_pad[0] || m->pad[1] != port_pad[1]) {
        moves = more(moves, &move_room, head.moves, sizeof *moves);
        m = &moves[head.moves++];
        m->frames = 0;
        m->pad[0] = port_pad[0];
        m->pad[1] = port_pad[1];
    }
    m->frames++;
}

/* ---- the files ---- */
static int newest(const void *a, const void *b) { return strcmp(((const REPLAY *)b)->file, ((const REPLAY *)a)->file); }

/* These files go from one PC to another: a broken one must not get to the game. The sum is of everything after itself */
static unsigned long check(void)
{
    const unsigned char *from = (const unsigned char *)&head.when;
    return port_crc32(from, sizeof head - (from - (const unsigned char *)&head)) ^ port_crc32((unsigned char *)moves, head.moves * sizeof *moves) * 3 ^
           port_crc32((unsigned char *)sums, head.sums * sizeof *sums) * 5;
}

static int good(const HEAD *h) { return !memcmp(h->mark, MARK, 8) && h->format == FORMAT && h->frames && h->moves && h->moves <= h->frames && h->sums <= h->frames && h->kos <= 6 && h->frames < 36000; }

int replay_list(REPLAY *list, int most)
{
    static HEAD h;
    DIR *d = opendir(FOLDER);
    struct dirent *e;
    int n = 0;

    if (!d) return 0;
    while (n < most && (e = readdir(d))) {
        char path[80];
        const char *end = strrchr(e->d_name, '.');
        REPLAY *r = &list[n];
        FILE *f;
        if (!end || strcmp(end, ".kofr") || strlen(e->d_name) >= sizeof r->file) continue;
        snprintf(path, sizeof path, FOLDER "/%s", e->d_name);
        if (!(f = fopen(path, "rb"))) continue;
        if (fread(&h, sizeof h, 1, f) == 1 && good(&h)) {
            strcpy(r->file, e->d_name);
            r->when = h.when[0] | (unsigned long long)h.when[1] << 32;
            r->frames = h.frames;
            r->winner = h.winner;
            r->people = h.people;
            memcpy(r->who, h.who, sizeof r->who);
            memcpy(r->version, h.version, sizeof r->version);
            r->version[sizeof r->version - 1] = 0;
            n++;
        }
        fclose(f);
    }
    closedir(d);
    qsort(list, n, sizeof *list, newest);
    return n;
}

static void write_it(void)
{
    static REPLAY list[KEEP * 4];
    char path[80];
    time_t now = time(0);
    FILE *f;
    int i, k, n;

    for (i = 0; i < 2; i++) for (k = 0; k < 3; k++) head.who[i][k] = g_8C27CBA4[i][252 + 32 * (g_8C27CBA4[i][40 + k] % 3) + 1];
    head.winner = g_8C27D394 < 2 ? g_8C27D394 : -1;
    head.when[0] = (unsigned long)now;
    head.when[1] = (unsigned long)((unsigned long long)now >> 32);
#ifdef _WIN32
    mkdir(FOLDER);
#else
    mkdir(FOLDER, 0777);
#endif
    strftime(path, sizeof path, FOLDER "/%Y%m%d-%H%M%S.kofr", localtime(&now));
    head.check = check();
    if (!(f = fopen(path, "wb"))) { report_note("the replay cannot be written: %s", path); return; }
    n = fwrite(&head, sizeof head, 1, f) == 1 && fwrite(moves, sizeof *moves, head.moves, f) == head.moves &&
        fwrite(sums, sizeof *sums, head.sums, f) == head.sums;
    if (fclose(f) || !n) { remove(path); report_note("the replay could not be written: is the disk full?"); return; }
    report_note("replay kept: %s, %lu frames, %lu changes of buttons", path, head.frames, head.moves);
    for (n = replay_list(list, KEEP * 4); n > KEEP; ) {
        snprintf(path, sizeof path, FOLDER "/%s", list[--n].file);
        remove(path);
    }
}

int replay_open(const char *path)
{
    FILE *f = fopen(path, "rb");
    int ok;

    replay_drop();
    why[0] = 0;
    if (!f) { strcpy(why, "THE FILE IS NOT THERE"); return 0; }
    ok = fread(&head, sizeof head, 1, f) == 1 && good(&head);
    if (ok) {
        moves = more(moves, &move_room, 0, sizeof *moves);
        while (move_room < head.moves + 1) moves = more(moves, &move_room, move_room, sizeof *moves);
        while (sum_room < head.sums + 1) sums = more(sums, &sum_room, sum_room, sizeof *sums);
        ok = fread(moves, sizeof *moves, head.moves, f) == head.moves && fread(sums, sizeof *sums, head.sums, f) == head.sums &&
             head.check == check();
    }
    fclose(f);
    if (!ok) {
        strcpy(why, !memcmp(head.mark, MARK, 8) && head.format != FORMAT ? "IT IS OF ANOTHER VERSION OF THE GAME" : "THIS IS NOT A REPLAY, OR IT IS BROKEN");
        return 0;
    }
    if (head.ps2 && !port_ps2_there()) { strcpy(why, "IT NEEDS THE PS2 CHARACTERS"); return 0; }
    state = WAITS;
    wrong_at = 0;
    ended = 0;
    return 1;
}

/* ---- the fight ---- */
void replay_drop(void)
{
    if (state == WRITES) state = NOTHING;
}

static void forget(void);
void replay_stop(void) { forget(); state = NOTHING; }

int replay_begins(void *task)
{
    if (state != WAITS) return 0;
    f_8C07A1E4();
    f_8C079850();
    f_8C0A0906();
    f_8C095750();
    f_8C079B32(f_8C0CA038, task);
    return 1;
}

void replay_over(void) { ended = 1; }

/* how many of the six go on; 7: it has not begun */
static int alive(void)
{
    int i, n = 0;

    if (g_8C27CB64 != 0x303) return 7;
    for (i = 0; i < 6; i++) n += *(short *)(g_8C27CBA4[i / 3] + 252 + 32 * (i % 3) + 8) >= 0;
    return n;
}

/* ---- going back ----
 * Every few seconds there is a point (point.c) with everything as it was; from it the game goes on by itself, without
 * drawing, to the frame that is wanted. */
#define MARKS 64
static struct { MOMENT *p; unsigned long at, move, left; } marks[MARKS], took;
static int mark_count;
static unsigned long goal;              /* the frame it goes to, 0: none */
static int were;                        /* who went on in the last frame */

static void forget(void)
{
    unsigned long n = 0;
    int i;

    for (i = 0; i < mark_count; i++) n += point_bytes(marks[i].p);
    if (n) report_note("the replay had %d points to go back to, %lu MB", mark_count, n >> 20);
    point_free(took.p);
    took.p = 0;
    while (mark_count) point_free(marks[--mark_count].p);       /* the first one is the base of the others */
    goal = taken = waits_for = 0;
}

static void put_mark(void)
{
    unsigned long each = head.frames / (MARKS - 2) + 1;

    if (each < 240) each = 240;
    if (mark_count == MARKS || (mark_count && at < marks[mark_count - 1].at + each)) return;
    if (!(marks[mark_count].p = point_new(mark_count ? marks[0].p : 0))) return;
    marks[mark_count].at = at;
    marks[mark_count].move = move;
    marks[mark_count++].left = left;
}

static void go_to(unsigned long frame)
{
    int i;

    if (!mark_count) return;
    if (frame < marks[0].at) frame = marks[0].at;
    if (frame >= head.frames) return;
    for (i = mark_count - 1; i && marks[i].at > frame; i--) {}
    if (frame < at || marks[i].at > at) {               /* else it is on the way */
        if (!point_go(marks[i].p)) return;
        at = marks[i].at;
        move = marks[i].move;
        left = marks[i].left;
        over_restart();
    }
    goal = frame > at ? frame : 0;
}

static void to_ko(void)
{
    unsigned long i, frame;

    for (i = 0; i < head.kos; i++) {
        frame = head.ko[i] > 180 ? head.ko[i] - 180 : 1;                /* three seconds before */
        if (frame > at + 30) { go_to(frame); return; }
    }
    menu_notice("THERE ARE NO MORE KOS", 0);
}

/* ---- TAKE OVER: the player instead of what was recorded, from this moment; the other side goes on as it did ---- */
static void take(int side)
{
    if (!(head.people >> side & 1)) { menu_notice("TAKE OVER", "THE COMPUTER PLAYS THAT SIDE"); return; }
    if (!(took.p = point_new(marks[0].p))) { menu_notice("TAKE OVER", "ONLY IN THE FIGHT"); return; }
    took.at = at;
    took.move = move;
    took.left = left;
    taken = side + 1;
    waits_for = 60;
}

static void take_again(void)
{
    if (!point_go(took.p)) return;
    at = took.at;
    move = took.move;
    left = took.left;
    waits_for = 60;
    ended = 0;
    over_restart();
}

static void take_ends(void)
{
    if (!point_go(took.p)) return;
    at = took.at;
    move = took.move;
    left = took.left;
    point_free(took.p);
    took.p = 0;
    taken = waits_for = ended = 0;
    over_restart();
}

/* --jumps: back and forward at random, and it has to end the same */
int replay_jumps;
#define jumps replay_jumps
static void jump(void)
{
    static unsigned long x = 2463534242UL, most;

    if (goal || !mark_count) return;
    x ^= x << 13; x ^= x >> 17; x ^= x << 5;
    if (at > most) most = at;
    if (x % 90) return;
    x ^= x << 13; x ^= x >> 17; x ^= x << 5;
    if (jumps++ < 60) go_to(1 + (x >> 8) % (most + 200 < head.frames ? most + 200 : head.frames - 1));
}

/* after each frame that is seen */
static void controls(void)
{
    static unsigned long before;
    static int again, start;
    unsigned long b = window_pressed[0] | window_pressed[1], now = b & ~before;

    before = b;
    if (taken) {
        if (b & 0x8000) { if (++start == 40) take_ends(); }
        else { if (start && start < 40) take_again(); start = 0; }
        return;
    }
    if (start) { if (!(b & 0x8000)) start = 0; return; }        /* the one that ended it */
    if (goal) { if (now & 0x8000) goal = 0; return; }           /* here will do */
    again = b & 4 ? again + 1 : 0;
    if (now & 0x8000) state = SEEN;
    else if (now & 4 || (again > 30 && again % 15 == 0)) go_to(at > 301 ? at - 300 : 1);
    else if (now & 1) to_ko();
    else if (now & 2) go_to(1);
    else if (now & 0x10) take(0);
    else if (now & 0x80) take(1);
}

int replay_waits(void) { return waits_for > 0 && waits_for--; }

int replay_frame(void)
{
    unsigned long sum;
    int i;

    if (state != WRITES && state != PLAYS) { ended = 0; return state == SEEN; }        /* somebody has stopped it */
    if (!at++) { ended = 0; were = 7; return 0; }                 /* the one it began in: its buttons were from before */
    if (state == WRITES) {
        if (memcmp(head.settings, g_8C369E10, sizeof head.settings) || training_changes()) { replay_drop(); return 0; }
        head.frames++;
        if ((i = alive()) < were && head.kos < 6 && were < 7) head.ko[head.kos++] = head.frames;
        were = i;
        if (head.frames % 60 == 0) {
            sums = more(sums, &sum_room, head.sums, sizeof *sums);
            sums[head.sums++] = same_sum();
        }
        if (ended) {
            write_it();
            state = NOTHING;
        } else if (g_8C27CB64 != 0x303) replay_drop();          /* it was left */
        ended = 0;
        return 0;
    }
    if (taken) {                        /* it is another fight now */
        if (ended) take_again();
        controls();
        return 0;
    }
    if ((at - 1) % 60 == 0 && (at - 1) / 60 <= head.sums && !wrong_at && (sum = same_sum()) != sums[(at - 1) / 60 - 1]) {
        wrong_at = at - 1;
        report_note("the replay is not the same fight from second %lu", wrong_at / 60);
    }
    if (ended || at > head.frames) {
        if (!wrong_at && at - 1 != head.frames) wrong_at = at - 1;
        if (jumps) report_note("%d jumps", jumps - 1);
        report_note("replay seen: %lu frames of %lu, %s", at - 1, head.frames, wrong_at ? "NOT THE SAME FIGHT" : "the same fight");
        state = SEEN;
        ended = 0;
        forget();
        return 1;
    }
    if (goal && at >= goal) goal = 0;
    put_mark();
    if (jumps) jump();
    else controls();
    return state == SEEN;
}

int replay_was_wrong(void) { return wrong_at != 0; }

/* who looks at it: right, held, goes fast; START leaves it */
int replay_skips(void)
{
    if (!replay_playing()) return 0;
    if (state != PLAYS) return state == WAITS;
    if (goal) return at % 40 != 0;
    return !taken && (window_pressed[0] | window_pressed[1]) & 8 ? at % 5 != 0 : 0;
}

const char *replay_says(void)
{
    static char s[100];

    if (state != PLAYS) return 0;
    if (waits_for) return "GET READY";
    if (taken) {
        snprintf(s, sizeof s, "YOU ARE %dP   START: AGAIN   HOLD START: BACK", taken);
        return at < took.at + 300 ? s : 0;
    }
    if (wrong_at) return "REPLAY: THIS IS NOT THE FIGHT IT WAS   START: STOP";
    if (goal) {
        snprintf(s, sizeof s, "%lu:%02lu   GOING TO %lu:%02lu   START: STAY HERE", at / 3600, at / 60 % 60, goal / 3600, goal / 60 % 60);
        return s;
    }
    if (at < 600 || (window_pressed[0] | window_pressed[1]) & 0xF) {
        snprintf(s, sizeof s, "%lu:%02lu OF %lu:%02lu  <- 5 SEC  -> FAST  UP: KO  A/B: TAKE OVER  START: STOP", at / 3600, at / 60 % 60, head.frames / 3600, head.frames / 60 % 60);
        return s;
    }
    return 0;
}

void replay_restart(void) { forget(); if (state != WAITS) state = NOTHING; }
