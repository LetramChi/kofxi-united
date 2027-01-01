/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* event.c - the event mode: two players, one after the other, without coins. When a match ends, in place
 * of the game over, a screen with the wins of each side asks both what to do next.
 *
 * The game takes the scenes from a function that each one leaves for when it ends (rndend.c). Two calls
 * there bring it here: event_result, when a match between two players is over, and event_next, after
 * the winner's picture. The ways back are the arcade's own: between two stages it goes to the leader
 * select with the team as it was, and there it only asks for what is not chosen yet. */
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "kofxi.h"
#include "system.h"
#include "gfx.h"
#include "over.h"
#include "curtain.h"
#include "hd.h"
#include "options.h"
#include "net.h"
#include "replay.h"

/* ---- the game's side ---- */
typedef struct {
    unsigned char b0, order_no, b2, b3, character, b5, b6, b7;
    char unk8[8];
    unsigned char place;                /* 16: when it fights */
    char unk17[15];
} MEMBER;

typedef struct {
    char unk0[10];
    unsigned char plays;                /* 10: 1 a person, 2 the computer */
    char unk11[9];
    short wins;                         /* 20: in a row, for the ranking */
    char unk22[18];
    unsigned char order[3];             /* 40 */
    char unk43[25];
    long score[3];                      /* 68 */
    unsigned char chosen;               /* 80: 1 and 8 the characters, 2 the leader */
    char unk81[171];
    MEMBER team[3];                     /* 252 */
    char unk348[156];
} SIDE;
extern SIDE g_teams[4];
extern unsigned short g_scene_number;       /* the scene */
extern unsigned char g_sides_new, g_sides_playing, g_sides_out;        /* who asks for a new record, who plays, who has lost */
extern unsigned char g_join_notices, g_sides_count, g_8C27CAA2;
extern char g_8C27CB71, g_story_step, g_stage_number, g_stage_chosen;
extern unsigned char g_player_states[4], g_name_entry_wanted[4];
extern long g_victory_step;                 /* the winner's picture: its step, */
extern short g_victory_time;                /* and the frames until a button ends it */
typedef void SCENE(void *task);
char *side_fighter(long side);              /* who fights for a side; 0: the fight is still being made */
extern unsigned short g_records_made;       /* who writes his name in the ranking */
SCENE scene_after_stage, game_over_start_after_stage, select_start, leader_select_start, round_start;
void task_set(SCENE *next, void *task);
void scene_set_next(SCENE *after);
void scene_number_set(short scene);
void join_forbid(void);
void players_all_out(void);
void players_out_state3(void);
void screen_reset(void);
void mode_reset(void);
void stage_order_pick(void);
void rival_teams_pick(long unused);
void hidden_characters_check(long check);
char sound_play(unsigned long sound, void *fighter);

/* ---- the screen ---- */
enum { REMATCH, ORDER, LEADER, CHARACTERS, EXIT, BUTTONS, CHOICES };     /* the further back, the higher. BUTTONS: only online, and it is not one: the page of buttons.h, and back here */
static const char *const choice[CHOICES] = { "REMATCH", "ORDER SELECT", "LEADER SELECT", "CHARACTER SELECT", "EXIT", "BUTTONS" };

static struct { int wins, streak, at, ready, checks; } side[2];
static int waited;                      /* frames that the clock has waited in this page, for who is in BUTTONS */
#define WAITS_FOR 3600
static struct { int won[2], sets[2], number, over, n; signed char by[24]; } set;        /* the set: the first to win so many matches, options.set */
static int winner;                      /* 0, 1, or -1: a draw */
static unsigned short scene_was;
static int won_now;                      /* the match was between two players, and this is still to be shown */
static int leaving;
static int asked;                       /* to leave the fight for the character select */
static int showing, frames;
static unsigned char orders[2][3], places[2][3];
static unsigned long behind[480][640];

static int first_to(void);

/* the picture, out of focus and with a third of its light: each dot is the mean of those within 8 of
 * it, first along its row and then along its column */
#define BLUR 8
static void keep_picture(void)
{
    static unsigned char rgb[480][640][3];
    int x, y, i, k, sum;

    gfx_here();
    for (y = 0; y < 480; y++)
        for (i = 0; i < 3; i++) {
            for (sum = 0, k = -BLUR; k <= BLUR; k++) sum += gfx_screen[y][k < 0 ? 0 : k] >> i * 8 & 255;
            for (x = 0; x < 640; x++) {
                rgb[y][x][i] = sum / (2 * BLUR + 1);
                sum += gfx_screen[y][x + BLUR + 1 > 639 ? 639 : x + BLUR + 1] >> i * 8 & 255;
                sum -= gfx_screen[y][x < BLUR ? 0 : x - BLUR] >> i * 8 & 255;
            }
        }
    memset(behind, 0, sizeof behind);
    for (x = 0; x < 640; x++)
        for (i = 0; i < 3; i++) {
            for (sum = 0, k = -BLUR; k <= BLUR; k++) sum += rgb[k < 0 ? 0 : k][x][i];
            for (y = 0; y < 480; y++) {
                behind[y][x] |= 0xFF000000UL | (unsigned long)(sum / (3 * (2 * BLUR + 1))) << i * 8;
                sum += rgb[y + BLUR + 1 > 479 ? 479 : y + BLUR + 1][x][i];
                sum -= rgb[y < BLUR ? 0 : y - BLUR][x][i];
            }
        }
}

/* ---- what is written, at the size of the window ---- */
#define LIGHT  0xFFF4F4F4UL
#define DULL   0xFFA0A4B0UL
#define GOLD   0xFFFFC828UL
#define P1     0xFFFF4060UL             /* the character select's colours */
#define P2     0xFF3C78FFUL
static const unsigned long colour[2] = { P1, P2 };
static float dot;                       /* how many of the layer's dots each of the game's is */

static float word(LAYER *l, float x, float y, float high, const char *s, unsigned long c)      /* y: its top */
{
    return hd_write((unsigned *)l->dots, l->w, l->h, WRITE_ANTON, s, x * dot, (y + high) * dot, high * dot, c, 0xFF101216UL, high < 12 ? 1.6f * dot : dot) / dot;
}
static float wide(float high, const char *s) { return hd_write(0, 0, 0, WRITE_ANTON, s, 0, 0, high * dot, 0, 0, 0) / dot; }
static void middle(LAYER *l, float x, float y, float high, const char *s, unsigned long c) { word(l, x - wide(high, s) / 2, y, high, s, c); }
static void right(LAYER *l, float x, float y, float high, const char *s, unsigned long c) { word(l, x - wide(high, s), y, high, s, c); }

static void box(LAYER *l, float x, float y, float w, float h, unsigned long c)
{
    int x0 = (int)(x * dot + 0.5f), y0 = (int)(y * dot + 0.5f), hh = (int)((y + h) * dot + 0.5f) - y0;
    over_box(l, x0, y0, (int)((x + w) * dot + 0.5f) - x0, hh < 1 ? 1 : hh, c);
}

/* a match of the set: full if it has been won, or only its ring */
static void ball(LAYER *l, float cx, float cy, float r, unsigned long c, int full)
{
    int x, y;

    cx *= dot; cy *= dot; r *= dot;
    for (y = (int)(cy - r) - 1; y <= cy + r + 1; y++) for (x = (int)(cx - r) - 1; x <= cx + r + 1; x++) {
        float d = sqrtf((x + 0.5f - cx) * (x + 0.5f - cx) + (y + 0.5f - cy) * (y + 0.5f - cy)) - r, v = 0.5f - d;
        if (!full && -d - 1.5f * dot + 0.5f > 0) v = 0.5f + d + 1.5f * dot;
        if (v <= 0 || x < 0 || y < 0 || x >= l->w || y >= l->h) continue;
        l->dots[y * l->w + x] = (unsigned long)((v > 1 ? 1 : v) * 255) << 24 | (c & 0xFFFFFF);
    }
}

static int first_to(void) { static const int n[4] = { 0, 3, 5, 10 }; return n[options.set & 3]; }
int event_set(int won[2], int *number) { won[0] = set.won[0]; won[1] = set.won[1]; *number = set.number + 1; return first_to(); }
/* between the matches of a set, all of them; when it ends, only a new one, that begins with the characters, or EXIT */
int event_won(void) { return winner; }
static int choices(void) { return (set.over ? 2 : 5) + (net_on() != 0); }
static int choice_of(int at) { int n = choices(); return at == n - 1 ? EXIT : net_on() && at == n - 2 ? BUTTONS : set.over ? CHARACTERS : at; }
int event_checks(int i) { return showing && side[i & 1].checks; }
/* the tests: who presses by chance goes to BUTTONS once in each page, and comes back. -1: as he likes */
long event_random(int i, long at)
{
    static int been[2];
    if (!showing) been[i] = 0;
    if (!showing || been[i] || side[i].ready) return -1;
    if (side[i].checks) return at % 90 == 0 ? been[i] = 1, 0x8000 : 0;
    return at & 4 ? 0 : choice_of(side[i].at) == BUTTONS ? 0x10 : 1;
}
int event_checks_left(void) { return (WAITS_FOR - waited + 59) / 60; }
static const char *name_of(int i) { return net_name(i) ? net_name(i) : i ? "2P" : "1P"; }

/* over the game, that is at gx, gy */
/* online EXIT goes to the main menu: the last moment of the choice is to go to black. Only what is seen: the match is not told */
#define DARKER 24
static int exits(void)
{
    return choice_of(side[0].at) == EXIT || choice_of(side[1].at) == EXIT || !(side[0].ready || side[1].ready);
}
static void to_black(void)
{
    int left = options.event_time * 600 - frames;
    if (!net_on()) return;
    curtain = leaving ? 1 : showing && left < DARKER && exits() ? 1 - left / (float)DARKER : 0;
}

void event_over(int gx, int gy, int gw, int gh)
{
    static struct { __typeof__(side) side; __typeof__(set) set; int winner, left, w, h; } before, now;
    static struct { int w, h, won[2], first; } was, is;
    static const char *const names[4] = { "WIN", "LOSE", "AVERAGE", "STREAK" };
    LAYER *l = &over[OVER_EVENT];
    char s[40];
    int i, k, times = gh > 1200 ? 2 : 1, n = first_to(), top, played = side[0].wins + side[1].wins;

    to_black();
    /* in the fight: the set's score, under the clock */
    memset(&is, 0, sizeof is);
    if (options.event && n && g_scene_number == 771 && side_fighter(0) && side_fighter(1) && (g_sides_playing & 3) == 3 && !replay_playing()) is.w = gw, is.h = gh, is.won[0] = set.won[0], is.won[1] = set.won[1], is.first = n;
    {
        static const int firsts[4] = { 0, 3, 5, 10 };
        HALL_IS seen;                   /* a fight that others play */
        if (replay_live_is(&seen) && (n = firsts[seen.set & 3]) && g_scene_number == 771 && side_fighter(0) && side_fighter(1)) is.w = gw, is.h = gh, is.won[0] = seen.won[0], is.won[1] = seen.won[1], is.first = n;
    }
    if (memcmp(&is, &was, sizeof is)) {
        LAYER *b = &over[OVER_SCORE];
        was = is;
        dot = gh / 480.0f;
        if (!is.w) over_none(b);
        else if (over_size(b, (int)(120 * dot), (int)(18 * dot))) {
            sprintf(s, "FT%d", n);
            middle(b, 60, 4, 9, s, LIGHT);
            sprintf(s, "%d", is.won[0]);
            right(b, 42, 3, 11, s, P1);
            sprintf(s, "%d", is.won[1]);
            word(b, 78, 3, 11, s, P2);
        }
    }
    over[OVER_SCORE].times = 1;
    over[OVER_SCORE].x = gx + gw / 2 - over[OVER_SCORE].w / 2;
    over[OVER_SCORE].y = gy + gh * 105 / 480;

    if (!showing) {
        if (before.w) over_none(l), before.w = 0;
        return;
    }
    memset(&now, 0, sizeof now);
    memcpy(now.side, side, sizeof side);
    now.set = set;
    now.winner = winner;
    now.left = (options.event_time * 600 - frames + 59) / 60;
    now.w = gw; now.h = gh;
    l->x = gx; l->y = gy; l->times = times;
    if (!memcmp(&now, &before, sizeof now)) return;
    if (!over_size(l, gw / times, gh / times)) { before.w = 0; return; }
    before = now;
    dot = l->h / 480.0f;
    if (n) {                            /* the set */
        sprintf(s, set.over ? "SET %d OVER  -  FT%d" : "SET %d  -  FT%d", set.number + 1, n);
        middle(l, 320, 20, 14, s, GOLD);
        sprintf(s, "%d", set.won[0]);
        right(l, 304, 42, 38, s, P1);
        middle(l, 320, 42, 38, "-", DULL);
        sprintf(s, "%d", set.won[1]);
        word(l, 336, 42, 38, s, P2);
        for (k = 0, i = 2 * n - 1; k < i; k++) ball(l, 320 + (k - (i - 1) / 2.0f) * 15, 96, 5, k < set.n ? colour[(int)set.by[k]] : DULL, k < set.n);
    }
    top = n ? 114 : 34;
    for (i = 0; i < 2; i++) {
        int x = 40 + i * 300, won = i == winner, y = top + 54, rows = 0;

        box(l, x, top, 260, 3, colour[i]);
        {                               /* a long name is written smaller */
            const char *how = winner < 0 ? "DRAW" : won ? set.over ? "WINS THE SET" : "WINNER" : "LOSER";
            float room = 260 - 12 - wide(22, how), w = wide(22, name_of(i)), high = w > room ? 22 * room / w : 22;
            word(l, x, top + 13 + (22 - high) / 2, high, name_of(i), colour[i]);
            right(l, x + 260, top + 13, 22, how, won ? GOLD : DULL);
        }
        for (k = 0; k < 4; k++) {
            const char *is_named = names[k];
            if (n && k == 1) continue;                  /* the score says it */
            if (n && k == 2) continue;
            if (n && k == 0) is_named = "SETS";
            sprintf(s, "%d", n && k == 0 ? set.sets[i] : k == 0 ? side[i].wins : k == 1 ? side[!i].wins : k == 3 ? side[i].streak :
                             played ? (side[i].wins * 200 / played + 1) / 2 : 0);
            if (k == 2) strcat(s, "%");
            word(l, x + 4, y + 26 * rows, 13, is_named, DULL);
            right(l, x + 256, y + 26 * rows, 13, s, LIGHT);
            box(l, x, y + 19 + 26 * rows, 260, 1, 0x50F4F4F4UL);
            rows++;
        }
        y += 26 * rows + 8;
        box(l, x, y, 260, choices() * 30 + 12, 0x88000000UL);
        for (k = 0; k < choices(); k++) {
            int here = k == side[i].at, at = y + 6 + k * 30;
            if (here) box(l, x, at + 2, 260, 26, side[i].ready ? colour[i] : (colour[i] & 0xFFFFFF) | 0x98000000UL);
            if (!side[i].ready || here) word(l, x + 16, at + 9, 13, set.over && !k ? "NEW SET" : choice[choice_of(k)], here ? LIGHT : DULL);
        }
        if (side[i].ready || side[i].checks) right(l, x + 244, y + 15 + side[i].at * 30, 13, side[i].ready ? "OK" : "CHECKING", LIGHT);
    }
    sprintf(s, "%d", now.left < 0 ? 0 : now.left);
    middle(l, 320, 434, 30, s, now.left <= 5 ? P1 : LIGHT);
}

/* behind it, the picture of the winner */
void event_draw(void) { if (showing) memcpy(gfx_screen, behind, sizeof behind); }

/* the last frame of the winner's picture that stays still is what goes behind */
int event_shows(void) { return showing; }
int event_looks(void) { return options.event && g_scene_number == 776; }

/* playing online a fight goes back (back.c), and it may have ended in what goes back: its wins cannot be counted twice */
void event_state(void (*part)(void *p, unsigned long n))
{
    part(side, sizeof side);
    part(&set, sizeof set);
    part(&winner, sizeof winner);
    part(&won_now, sizeof won_now);
    part(&leaving, sizeof leaving);
    part(&asked, sizeof asked);
    part(&showing, sizeof showing);
    part(&frames, sizeof frames);
    part(&waited, sizeof waited);
    part(orders, sizeof orders);
    part(places, sizeof places);
    part(&scene_was, sizeof scene_was);
}

void event_frame(void)
{
    int i, k;

    if (g_scene_number == 776 && g_victory_step == 1 && g_victory_time == 5) keep_picture();
    if (g_scene_number == 771 && scene_was != 771)     /* a match starts: its orders, for REMATCH */
        for (i = 0; i < 2; i++)
            for (k = 0; k < 3; k++) {
                orders[i][k] = g_teams[i].order[k];
                places[i][k] = g_teams[i].team[k].place;
            }
    if (g_scene_number < 256) memset(side, 0, sizeof side), memset(&set, 0, sizeof set);         /* the title: others may play now */
    scene_was = g_scene_number;
}

/* ---- what follows ---- */
/* both play again; the one who had lost, as if he had just put a coin */
static void both(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        SIDE *p = &g_teams[i];
        g_sides_playing |= 1 << i;
        g_sides_out &= ~(1 << i);
        g_join_notices &= ~(5 << i);
        g_player_states[i] = 1;
        g_name_entry_wanted[i] = 0;                      /* no name for the ranking until they leave */
        p->plays = 1;
        if (i != winner) {
            p->wins = 0;
            memset(p->score, 0, sizeof p->score);
        }
    }
    g_8C27CAA2 = 0;
    g_story_step = g_stage_number = 0;
}

/* a new game (select.c, new_game). who: those who choose */
static void characters(int who, void *task)
{
    g_sides_new |= who;
    g_8C27CB71 = 0;
    g_sides_count = 2;
    g_stage_chosen = 0;
    stage_order_pick();
    rival_teams_pick(0);
    hidden_characters_check(1);
    task_set(select_start, task);
}

/* online: from the character select, the two of them */
void event_restart(void);

void event_opens(void *task)
{
    event_restart();
    winner = -1;
    g_sides_playing = 3;
    join_forbid();
    mode_reset();
    both();
    characters(3, task);
}

static void go(int what, void *task)
{
    int i, k;

    showing = 0;
    if (set.over) {
        memset(set.won, 0, sizeof set.won);
        set.over = set.n = 0;
        set.number++;
    }
    join_forbid();
    if (what == EXIT) {                         /* the game is over for the two: nobody goes on against the computer */
        memset(side, 0, sizeof side);
        memset(&set, 0, sizeof set);
        leaving = 1;
        net_leaves();
        g_sides_out |= 3;                        /* both have lost, */
        g_records_made = 0;                         /* and nobody writes his name for the ranking */
        task_set(game_over_start_after_stage, task);
        players_all_out();
        players_out_state3();
        return;
    }
    mode_reset();
    both();
    if (what == CHARACTERS) characters(3, task);
    else if (what == REMATCH) {
        for (i = 0; i < 2; i++)
            for (k = 0; k < 3; k++) {
                g_teams[i].order[k] = orders[i][k];
                g_teams[i].team[k].place = places[i][k];
            }
        task_set(round_start, task);
    } else {
        if (what == LEADER) for (i = 0; i < 2; i++) g_teams[i].chosen &= ~2;
        task_set(leader_select_start, task);
    }
}

int event_asks(void) { return showing && g_scene_number == 774 && (set.over || !first_to()) ? frames : 0; }

static void run(void *task)
{
    int i, what;

    if ((port_pad[0] | port_pad[1]) & EVENT_TURN && frames >= 30) { go(EXIT, task); return; }
    if ((side[0].checks || side[1].checks) && frames >= 30) {
        if (++waited >= WAITS_FOR) side[0].checks = side[1].checks = 0;
    } else frames++;
    for (i = 0; i < 2; i++) {
        unsigned long key = sxInputGetPlayer(i)->press;

        if (side[i].checks) {                                   /* all that is his is in his PC, but that he has finished */
            if (key & 0x8000) side[i].checks = side[i].at = 0;
            continue;
        }

        if (frames < 30 || side[i].ready) continue;             /* who still hits the buttons chooses nothing */
        if (key & 3) {
            side[i].at = (side[i].at + (key & 1 ? choices() - 1 : 1)) % choices();
            sound_play(293, 0);
        } else if (key & 0x81F0 && choice_of(side[i].at) == BUTTONS) {
            if (waited < WAITS_FOR) side[i].checks = 1;
            sound_play(294, 0);
        } else if (key & 0x81F0) {
            side[i].ready = 1;
            sound_play(294, 0);
            if (frames > options.event_time * 600 - 60) frames = options.event_time * 600 - 60;
        }
    }
    if (frames < options.event_time * 600) {
        if (side[0].ready && side[1].ready && frames < options.event_time * 600 - 30) frames = options.event_time * 600 - 30;     /* half a second, for both to be seen */
        return;
    }
    /* one alone chooses for both; nobody, or one still on EXIT: the game is over */
    what = side[0].ready || side[1].ready ? 0 : EXIT;
    if (side[0].checks || side[1].checks) return;               /* not yet: one of them comes back */
    for (i = 0; i < 2; i++) if ((side[i].ready || choice_of(side[i].at) == EXIT) && choice_of(side[i].at) > what) what = choice_of(side[i].at);
    if (what == EXIT && net_random) what = set.over ? CHARACTERS : set.n % EXIT;            /* a test goes on; by what is the same in the two */
    go(what, task);
}

static void start(void *task)
{
    int i;

    scene_number_set(774);                            /* as the game over: START does nothing */
    screen_reset();
    scene_set_next(scene_after_stage);
    join_forbid();
    for (i = 0; i < 2; i++) side[i].at = side[i].ready = side[i].checks = 0;
    frames = waited = 0;
    showing = 1;
    task_set(run, task);
}

/* A round is over, and what is what comes after it (round_what_next): 2 one of the two players has won, 4
 * and 7 none has. 1: this file goes on */
int event_result(int what, int w, void *task)
{
    won_now = 0;
    leaving = 0;
    if (!options.event || (g_sides_playing & 3) != 3) return 0;
    if (what == 2) {
        winner = w;
        side[w].wins++;
        side[w].streak++;
        side[!w].streak = 0;
        if (first_to() && !set.over && set.n < (int)sizeof set.by) {
            set.by[set.n++] = w;
            if (++set.won[w] >= first_to()) set.over = 1, set.sets[w]++;
        }
        won_now = 1;
    } else if (what == 4 || what == 7) {
        winner = -1;
        keep_picture();
        task_set(start, task);
        return 1;
    }
    return 0;
}

void event_restart(void)
{
    showing = won_now = leaving = asked = 0;
    memset(side, 0, sizeof side);
    memset(&set, 0, sizeof set);
}

int event_goes_on(void) { return won_now; }        /* leader.c: no "thank you for playing" yet */

int event_next(void *task)
{
    if (!won_now || leaving || g_scene_number != 776) return 0;
    won_now = 0;
    task_set(start, task);
    return 1;
}

/* ---- without the event mode: the fight is left, to choose the characters again ----
 * It ends as any other, without a winner: game.c darkens the screen and frees what it had. */
int select_ask(void)                    /* 0: not now */
{
    if (options.event || replay_playing() || g_scene_number != 771 || !(g_sides_playing & 3)) return 0;
    return asked = 1;
}

int select_asked(void) { return asked; }

int select_goes(void *task)
{
    if (!asked) return 0;
    asked = 0;
    if (options.dummy && (g_sides_playing & 3) != 3) {       /* the dummy's team is chosen too, by the same player */
        winner = g_sides_playing >> 1 & 1;
        both();
    }
    join_forbid();
    mode_reset();
    g_story_step = g_stage_number = 0;
    characters(g_sides_playing & 3, task);
    return 1;
}
