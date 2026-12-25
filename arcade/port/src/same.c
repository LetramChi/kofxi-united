/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* same.c - see same.h. Only for tests, but the sum, that the replays have too. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef __linux__
#include <unistd.h>
#endif
#include "system.h"
#include "point.h"
#include "same.h"

#define SHORT(p, at) (*(const short *)((p) + (at)))
#define WORD(p, at) (*(const unsigned long *)((p) + (at)))
#define MOST 1200

extern unsigned char mark_data0[], mark_data1[], mark_bss0[], mark_bss1[];
extern unsigned short g_8C27CB64;       /* the scene; 0x303: the fight */
extern char g_8C27CBA4[4][504];         /* the sides (training.c has what is in them) */
char *f_8C0A3866(long side);            /* who fights for a side */

const char *same_file;
long same_again;

typedef struct {
    unsigned long scene, seed;
    struct { short x, y, move, who; unsigned long flags[4]; short life[3], stun[3], guard[3]; } side[2];
} SEEN;

/* what the players would see to be different; no addresses, so that two builds can be compared */
static void see(SEEN *s)
{
    int i, k;

    memset(s, 0, sizeof *s);
    s->scene = g_8C27CB64;
    s->seed = sys_seed();
    if (g_8C27CB64 != 0x303) return;
    for (i = 0; i < 2; i++) {
        const char *p = f_8C0A3866(i);
        for (k = 0; k < 3; k++) {
            s->side[i].life[k] = SHORT(g_8C27CBA4[i], 260 + 32 * k);
            s->side[i].stun[k] = SHORT(g_8C27CBA4[i], 264 + 32 * k);
            s->side[i].guard[k] = SHORT(g_8C27CBA4[i], 266 + 32 * k);
        }
        if (!p) continue;
        s->side[i].x = SHORT(p, 0); s->side[i].y = SHORT(p, 2); s->side[i].who = SHORT(p, 234); s->side[i].move = SHORT(p, 236);
        for (k = 0; k < 4; k++) s->side[i].flags[k] = WORD(p, 1164 + 4 * k);
    }
}

unsigned long same_sum(void)
{
    SEEN s;
    const unsigned char *p = (const unsigned char *)&s;
    unsigned long i, sum = 2166136261UL;

    see(&s);
    for (i = 0; i < sizeof s; i++) sum = (sum ^ p[i]) * 16777619;
    return sum;
}

static void say(FILE *f, const SEEN *s)
{
    int i, k;

    fprintf(f, "scene %04lx seed %08lx", s->scene, s->seed);
    for (i = 0; i < 2 && s->scene == 0x303; i++) {
        fprintf(f, " | who %d at %d,%d move %d life", s->side[i].who, s->side[i].x, s->side[i].y, s->side[i].move);
        for (k = 0; k < 3; k++) fprintf(f, " %d/%d/%d", s->side[i].life[k], s->side[i].stun[k], s->side[i].guard[k]);
        for (k = 0; k < 4; k++) fprintf(f, " %lx", s->side[i].flags[k]);
    }
    fputc('\n', f);
}

/* ---- back and again ---- */
static struct { unsigned long pad[4], coin[2], sw; SEEN seen; } was[MOST];
static unsigned char *memory;           /* the game's variables after the first time */
static int step, at;                    /* 0: nothing, 1: the first time, 2: again */
static unsigned long next = 1, fights, bad;

int same_input(void)
{
    if (step != 2) return 0;
    memcpy(port_pad, was[at].pad, sizeof was[at].pad);
    memcpy(port_coin, was[at].coin, sizeof was[at].coin);
    port_switch = was[at].sw;
    return 1;
}

void same_input_was(void)
{
    if (step != 1) return;
    memcpy(was[at].pad, port_pad, sizeof was[at].pad);
    memcpy(was[at].coin, port_coin, sizeof was[at].coin);
    was[at].sw = port_switch;
}

/* what is made again after going back is somewhere else in the PC's memory: an address that changes is no difference */
static int is_address(unsigned long v)
{
#ifdef __linux__
    extern char end[];
    return v >= (unsigned long)end && v < (unsigned long)sbrk(0);
#else
    return 0;
#endif
}

static unsigned long differ(const unsigned char *now, const unsigned char *then, unsigned long n)
{
    unsigned long i, words = 0;

    for (i = 0; i + 4 <= n; i += 4) if (WORD(now, i) != WORD(then, i) && !(is_address(WORD(now, i)) && is_address(WORD(then, i)))) {
        if (words++ < 12) printf("    %08lx: %08lx, and it was %08lx\n", (unsigned long)(now + i), WORD(now, i), WORD(then, i));
    }
    return words;
}

static void again(void)
{
    unsigned long data = mark_data1 - mark_data0, bss = mark_bss1 - mark_bss0, words;
    SEEN s;

    if (!step) {
        if (port_frames < next || !point_keep()) return;
        step = 1;
        at = 0;
        return;
    }
    see(&s);
    if (step == 1) {
        was[at].seen = s;
        if (++at < same_again && at < MOST) return;
        if (!memory && !(memory = malloc(data + bss))) exit(1);
        memcpy(memory, mark_data0, data);
        memcpy(memory + data, mark_bss0, bss);
        if (!point_back()) { step = 0; return; }        /* the game reads a file: another time */
        step = 2;
        same_again = at;
        at = 0;
        return;
    }
    if (memcmp(&was[at].seen, &s, sizeof s)) {
        printf("frame %lu, %d after the point: NOT THE SAME\n  ", port_frames, at + 1);
        say(stdout, &was[at].seen);
        printf("  ");
        say(stdout, &s);
        bad++;
        step = 0;
        next = port_frames + 200;
        return;
    }
    if (++at < same_again) return;
    fights++;
    words = differ(mark_data0, memory, data) + differ(mark_bss0, memory + data, bss);
    if (words) printf("frame %lu: the same to see, but %lu words of the variables are not\n", port_frames, words);
    step = 0;
    next = port_frames + 50;
}

void same_frame(void)
{
    static FILE *f;

    if (same_file) {
        SEEN s;
        if (!f && !(f = fopen(same_file, "w"))) exit(1);
        see(&s);
        fprintf(f, "%lu ", port_frames);
        say(f, &s);
    }
    if (same_again) again();
}

void same_end(void) { if (same_again) printf("%lu times back and again, %lu not the same\n", fights + bad, bad); }
