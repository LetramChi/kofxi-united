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
#include "gfx.h"
#include "sound.h"
#include "back.h"
#include "report.h"

#define SHORT(p, at) (*(const short *)((p) + (at)))
#define WORD(p, at) (*(const unsigned long *)((p) + (at)))
#define MOST 1200

extern unsigned char mark_data0[], mark_data1[], mark_bss0[], mark_bss1[];
extern unsigned short g_scene_number;       /* the scene; 0x303: the fight */
extern char g_teams[4][504];         /* the sides (training.c has what is in them) */
char *side_fighter(long side);            /* who fights for a side */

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
    s->scene = g_scene_number;
    s->seed = sys_seed();
    if (g_scene_number != 0x303) return;
    for (i = 0; i < 2; i++) {
        const char *p = side_fighter(i);
        for (k = 0; k < 3; k++) {
            s->side[i].life[k] = SHORT(g_teams[i], 260 + 32 * k);
            s->side[i].stun[k] = SHORT(g_teams[i], 264 + 32 * k);
            s->side[i].guard[k] = SHORT(g_teams[i], 266 + 32 * k);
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

/* ---- back and again ----
 * Each stretch is played three times from the same moment: as it comes; with other buttons, as when what the other player does is guessed
 * wrong, and a frame more, or what goes back and forth each frame would be as it was by chance; and with those of the first time */
void sys_state(PART *part, int keep);
static struct { unsigned long pad[4], coin[2], sw; SEEN seen; } was[MOST];
static unsigned char *memory;           /* the game's variables after the first time */
static int step, at;                    /* 0: nothing, 1: the first time, 2: again, 3: with the wrong buttons */
static unsigned long guess = 88172645, mattered;    /* stretches where the wrong buttons changed what is seen */
static unsigned long next = 1, fights, bad;

/* ---- every frame goes back ----
 * --rollback N: after each frame of a fight, N frames back (back.c), those N with other buttons, back again, and with the right ones. All
 * has to be as it was: the game's memory, what is in the textures and where the sounds go */
long same_back;
static struct { unsigned long pad[4], coin[2], sw; } held[32];
static unsigned long played;
static int going;                       /* 0: a frame that is new; 1: with the wrong buttons, 2: the right ones */
static long left_to_go;
long same_every = 1;
int same_looked;
static int looks;                       /* this one is compared */
static unsigned long rolls, same_ends;
static double since, whole, whole_worst;        /* a rollback, all of it */

static void wrong_buttons(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        guess ^= guess << 13; guess ^= guess >> 17; guess ^= guess << 5;
        port_pad[i] ^= guess >> 8 & 0x1FF;
        if ((port_pad[i] & 3) == 3) port_pad[i] &= ~3UL;
        if ((port_pad[i] & 12) == 12) port_pad[i] &= ~12UL;
    }
}

static int back_buttons(void);

int same_input(void)
{
    if (same_back) return back_buttons();
    if (step == 3) {
        memcpy(port_pad, was[at < same_again ? at : at - 1].pad, sizeof was[0].pad);
        wrong_buttons();
        return 1;
    }
    if (step != 2) return 0;
    memcpy(port_pad, was[at].pad, sizeof was[at].pad);
    memcpy(port_coin, was[at].coin, sizeof was[at].coin);
    port_switch = was[at].sw;
    return 1;
}

void same_input_was(void)
{
    if (same_back && !going) {
        memcpy(held[played % 32].pad, port_pad, sizeof port_pad);
        memcpy(held[played % 32].coin, port_coin, sizeof port_coin);
        held[played++ % 32].sw = port_switch;
    }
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

/* and for a rollback, only the textures' are: one that is loaded again is another */
static struct { TEX *t; unsigned long gix, size; } had[4096];
static int had_n;
static void textures_had(void)
{
    TEX *t;
    for (had_n = 0, t = tex_all(); t && had_n < 4096; t = t->next) had[had_n].t = t, had[had_n].gix = t->gix, had[had_n++].size = t->size;
}

static int same_texture(unsigned long now, unsigned long then)
{
    TEX *t;
    int i;

    for (i = 0; i < had_n && had[i].t != (TEX *)then; i++) {}
    for (t = tex_all(); t && t != (TEX *)now; t = t->next) {}
    return i < had_n && t && t->gix == had[i].gix && t->size == had[i].size;
}

static unsigned long differ(const unsigned char *now, const unsigned char *then, unsigned long n)
{
    unsigned long i, words = 0;

    for (i = 0; i + 4 <= n; i += 4) if (WORD(now, i) != WORD(then, i) && !(same_back ? same_texture(WORD(now, i), WORD(then, i)) : is_address(WORD(now, i)) && is_address(WORD(then, i)))) {
        if (words++ < 12) printf("    %08lx: %08lx, and it was %08lx\n", (unsigned long)(now + i), WORD(now, i), WORD(then, i));
    }
    return words;
}

/* and the memory it asked for */
static unsigned char *asked;
static unsigned long asked_n, asked_at, asked_words;
static void ask_keep(void *p, unsigned long n)
{
    if (asked_at + n > asked_n && !(asked = realloc(asked, asked_n = asked_at + n + (1 << 20)))) exit(1);
    memcpy(asked + asked_at, p, n);
    asked_at += n;
}
static void ask_differ(void *p, unsigned long n)
{
    if (asked_at + n <= asked_n) asked_words += differ(p, asked + asked_at, n); else asked_words++;
    asked_at += n;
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
        asked_at = 0;
        sys_state(ask_keep, 1);
        if (!point_back()) { step = 0; return; }        /* the game reads a file: another time */
        step = 3;
        same_again = at;
        at = 0;
        return;
    }
    if (step == 3) {
        if (at == same_again - 1 && memcmp(&was[at].seen, &s, sizeof s)) mattered++;
        if (++at <= same_again) return;
        if (!point_back()) { step = 0; return; }
        step = 2;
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
    asked_at = asked_words = 0;
    sys_state(ask_differ, 1);
    words += asked_words;
    if (words) printf("frame %lu: the same to see, but %lu words of its memory are not\n", port_frames, words);
    step = 0;
    next = port_frames + 50;
}

void same_result(char *s, unsigned long n)
{
    unsigned long at = strlen(s);

    snprintf(s + at, n - at, "; %lu compared, %lu not the same; a rollback %.1f ms, %.1f the worst", fights, bad, rolls ? whole / rolls : 0, whole_worst);
    fights = bad = rolls = 0;
    whole = whole_worst = 0;
}

static int back_buttons(void)
{
    if (!going) return 0;
    memcpy(port_pad, held[(played - left_to_go) % 32].pad, sizeof held[0].pad);
    memcpy(port_coin, held[(played - left_to_go) % 32].coin, sizeof held[0].coin);
    port_switch = held[(played - left_to_go) % 32].sw;
    if (going == 1) wrong_buttons();
    return 1;
}

static unsigned long textures_sum(void)
{
    unsigned long sum = 2166136261UL, i;
    TEX *t;

    for (t = tex_all(); t; t = t->next) for (sum = (sum ^ t->gix ^ t->refs ^ t->bank) * 16777619UL, i = 0; i + 4 <= t->size; i += 4) sum = (sum ^ WORD(t->raw, i)) * 16777619UL;
    return sum;
}

static void back_and_again(void)
{
    static unsigned long tex_was, sound_was;
    static SEEN seen;
    static int kept, edge;              /* frames kept since it went back; the last one cannot be kept, for the fight ends in it */
    unsigned long n, words;
    unsigned char *p;
    int can = back_keep();
    SEEN s;

    if (going) {
        kept += can;
        left_to_go--;
        if (going == 1) {
            if (can && left_to_go) return;      /* with other buttons the fight may end before */
            see(&s);
            if (memcmp(&s, &seen, sizeof s)) mattered++;
            since = report_clock();
            if (!back_to(kept)) { printf("frame %lu: it cannot go back\n", port_frames); exit(1); }
            going = 2, left_to_go = same_back, kept = 0;
            return;
        }
        if (!can && !(edge && !left_to_go)) { printf("frame %lu: it could not be kept in the middle\n", port_frames); bad++, going = back_quiet = 0; return; }
        if (left_to_go) return;
        going = back_quiet = 0;
        since = report_clock() - since;
        whole += since;
        if (since > whole_worst) whole_worst = since;
        rolls++;
        if (!looks) return;
        same_looked = 1;
        fights++;
        same_ends += edge;
        see(&s);
        asked_at = asked_words = 0;
        back_parts(ask_differ);
        p = sys_heap(&n), ask_differ(p, n);
        words = asked_words;
        if (memcmp(&s, &seen, sizeof s) || words || textures_sum() != tex_was || sound_sum() != sound_was) {
            if (bad++ < 20) printf("frame %lu%s: NOT THE SAME. to see %d, %lu words, textures %d, sounds %d\n", port_frames, edge ? ", the end of a fight" : "", memcmp(&s, &seen, sizeof s) != 0, words, textures_sum() != tex_was, sound_sum() != sound_was);
        }
        return;
    }
    edge = !can && back_beyond() == 1;
    if ((!can && !edge) || back_held() < same_back - edge) return;
    if (edge && port_nested) { printf("frame %lu: the fight ends inside a wait\n", port_frames); bad++; return; }
    if (!same_every && !edge) return;
    looks = edge || played % same_every == 0;
    kept = 0;
    if (!looks) {
        since = report_clock();
        if (!back_to(same_back - edge)) exit(1);
        going = 2, back_quiet = 1, left_to_go = same_back;
        return;
    }
    see(&seen);
    asked_at = 0;
    back_parts(ask_keep);
    p = sys_heap(&n), ask_keep(p, n);
    textures_had();
    tex_was = textures_sum(), sound_was = sound_sum();
    if (!back_to(same_back - edge)) exit(1);
    going = back_quiet = 1, left_to_go = same_back;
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
    if (same_back) back_and_again();
}

void same_end(void)
{
    BACK_COST *k = &back_kept, *g = &back_gone;

    if (same_back && k->frames && g->frames)
        printf("%lu frames back and again, %lu of them the end of a fight, %ld each, %lu not the same; the wrong buttons changed something in %lu\n"
               "kept %lu times: %.3f ms, %.2f the worst; %lu pages, %lu the most; %.0f KB, and %.0f of textures\n"
               "gone back %lu times: %.3f ms, %.2f the worst; with the frames after it, %.2f ms, %.2f the worst\n", fights, same_ends, same_back, bad, mattered, k->frames, k->ms / k->frames, k->worst, k->pages / k->frames, k->most,
               k->bytes / k->frames / 1024, k->textures / k->frames / 1024, g->frames, g->ms / g->frames, g->worst, rolls ? whole / rolls : 0, whole_worst);
    if (same_again) printf("%lu times back and again, %lu not the same; the wrong buttons changed something in %lu\n", fights + bad, bad, mattered);
}
