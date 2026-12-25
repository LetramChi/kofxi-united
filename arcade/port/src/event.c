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
#include "kofxi.h"
#include "system.h"
#include "gfx.h"
#include "letters.h"
#include "options.h"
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
extern SIDE g_8C27CBA4[4];
extern unsigned short g_8C27CB64;       /* the scene */
extern unsigned char g_8C27CB5C, g_8C27CB5D, g_8C27CB5E;        /* who asks for a new record, who plays, who has lost */
extern unsigned char g_8C27CA8C, g_8C27CB70, g_8C27CAA2;
extern char g_8C27CB71, g_8C27CA9C, g_8C27CA9D, g_8C2179A1;
extern unsigned char g_8C27CB6C[4], g_8C27D384[4];
extern long g_8C3695D5;                 /* the winner's picture: its step, */
extern short g_8C3695D2;                /* and the frames until a button ends it */
typedef void SCENE(void *task);
extern unsigned short g_8C27CA8A;       /* who writes his name in the ranking */
SCENE f_8C0CDB98, f_8C0D73F8, f_8C0669EE, f_8C0699BC, f_8C0CA038;
void f_8C079B32(SCENE *next, void *task);
void f_8C07A118(SCENE *after);
void f_8C0950CC(short scene);
void f_8C095800(void);
void f_8C095568(void);
void f_8C095668(void);
void f_8C0DB304(void);
void f_8C0DB380(void);
void f_8C085704(void);
void f_8C0666F0(long unused);
void f_8C066646(long check);
char f_8C0A2060(unsigned long sound, void *fighter);

/* ---- the screen ---- */
enum { REMATCH, ORDER, LEADER, CHARACTERS, EXIT, CHOICES };     /* the further back, the higher */
static const char *const choice[CHOICES] = { "REMATCH", "ORDER SELECT", "LEADER SELECT", "CHARACTER SELECT", "EXIT" };

static struct { int wins, streak, at, ready; } side[2];
static int winner;                      /* 0, 1, or -1: a draw */
static int over;                        /* the match was between two players, and this is still to be shown */
static int leaving;
static int asked;                       /* to leave the fight for the character select */
static int showing, frames;
static unsigned char orders[2][3], places[2][3];
static unsigned long behind[480][640];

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

/* the letters: white dots of the colour asked for, over what there is */
static void mix(int x, int y, unsigned long c, int k)           /* k: 0 to 15 */
{
    unsigned long *p, r = 0;
    int i;

    if (x < 0 || x >= 640 || y < 0 || y >= 480 || !k) return;
    p = &gfx_screen[y][x];
    for (i = 0; i < 24; i += 8) r |= ((*p >> i & 255) * (15 - k) + (c >> i & 255) * k) / 15 << i;
    *p = 0xFF000000UL | r;
}

static int width(int size, const char *s)
{
    int w = 0;
    for (; *s; s++) w += *s < '!' || *s > '_' ? letters_height[size] / 3 : letters[size][*s - '!'].w + 1;
    return w;
}

static void text(int size, int x, int y, const char *s, unsigned long colour)
{
    int i, j, pass;

    for (; *s; s++) {
        const LETTER *l;
        if (*s < '!' || *s > '_') { x += letters_height[size] / 3; continue; }
        l = &letters[size][*s - '!'];
        for (pass = 0; pass < 2; pass++)        /* its shadow first */
            for (j = 0; j < letters_height[size]; j++)
                for (i = 0; i < l->w + 2; i++) {
                    unsigned long n = l->at + j * (l->w + 2) + i;
                    int k = n & 1 ? letters_dots[n / 2] & 15 : letters_dots[n / 2] >> 4;
                    if (pass) mix(x + i - 1, y + j, colour, k);
                    else mix(x + i + 1, y + j + 2, 0, k * 3 / 4);
                }
        x += l->w + 1;
    }
}

static void box(int x, int y, int w, int h, unsigned long c, int k)
{
    int i, j;
    for (j = y; j < y + h; j++) for (i = x; i < x + w; i++) mix(i, j, c, k);
}

#define LIGHT  0xF4F4F4UL
#undef GREY
#define GREY   0xA0A4B0UL
#define GOLD   0xFFC828UL
#define P1     0xFF4060UL               /* the character select's colours */
#define P2     0x3C78FFUL

void event_draw(void)
{
    static const char *const names[4] = { "WIN", "LOSE", "AVERAGE", "STREAK" };
    static const unsigned long colour[2] = { P1, P2 };
    char s[32];
    int i, k, left, played = side[0].wins + side[1].wins;

    if (!showing) return;
    memcpy(gfx_screen, behind, sizeof behind);
    for (i = 0; i < 2; i++) {
        int x = 40 + i * 300, won = i == winner;

        box(x, 34, 260, 3, colour[i], 15);
        sprintf(s, "%dP", i + 1);
        text(1, x, 48, s, colour[i]);
        strcpy(s, winner < 0 ? "DRAW" : won ? "WINNER" : "LOSER");
        text(1, x + 260 - width(1, s), 48, s, won ? GOLD : GREY);
        for (k = 0; k < 4; k++) {
            int y = 110 + k * 32;
            sprintf(s, "%d", k == 0 ? side[i].wins : k == 1 ? side[!i].wins : k == 3 ? side[i].streak :
                             played ? (side[i].wins * 200 / played + 1) / 2 : 0);
            if (k == 2) strcat(s, "%");
            text(0, x + 4, y, names[k], GREY);
            text(0, x + 256 - width(0, s), y, s, LIGHT);
            box(x, y + 25, 260, 1, LIGHT, 5);
        }
        box(x, 250, 260, 166, 0x000000, 8);
        for (k = 0; k < CHOICES; k++) {
            int y = 260 + k * 30, here = k == side[i].at;
            if (here) box(x, y - 3, 260, 26, colour[i], side[i].ready ? 15 : 9);
            if (!side[i].ready || here) text(0, x + 16, y, choice[k], here ? LIGHT : GREY);
        }
        if (side[i].ready) text(0, x + 260 - 16 - width(0, "OK"), 260 + side[i].at * 30, "OK", LIGHT);
    }
    left = (options.event_time * 600 - frames + 59) / 60;
    sprintf(s, "%d", left < 0 ? 0 : left);
    text(1, 320 - width(1, s) / 2, 426, s, left <= 5 ? P1 : LIGHT);
}

/* the last frame of the winner's picture that stays still is what goes behind */
int event_shows(void) { return showing; }
int event_looks(void) { return options.event && g_8C27CB64 == 776; }

void event_frame(void)
{
    static unsigned short before;
    int i, k;

    if (g_8C27CB64 == 776 && g_8C3695D5 == 1 && g_8C3695D2 == 5) keep_picture();
    if (g_8C27CB64 == 771 && before != 771)     /* a match starts: its orders, for REMATCH */
        for (i = 0; i < 2; i++)
            for (k = 0; k < 3; k++) {
                orders[i][k] = g_8C27CBA4[i].order[k];
                places[i][k] = g_8C27CBA4[i].team[k].place;
            }
    if (g_8C27CB64 < 256) memset(side, 0, sizeof side);         /* the title: others may play now */
    before = g_8C27CB64;
}

/* ---- what follows ---- */
/* both play again; the one who had lost, as if he had just put a coin */
static void both(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        SIDE *p = &g_8C27CBA4[i];
        g_8C27CB5D |= 1 << i;
        g_8C27CB5E &= ~(1 << i);
        g_8C27CA8C &= ~(5 << i);
        g_8C27CB6C[i] = 1;
        g_8C27D384[i] = 0;                      /* no name for the ranking until they leave */
        p->plays = 1;
        if (i != winner) {
            p->wins = 0;
            memset(p->score, 0, sizeof p->score);
        }
    }
    g_8C27CAA2 = 0;
    g_8C27CA9C = g_8C27CA9D = 0;
}

/* a new game (select.c, f_8C0668E4). who: those who choose */
static void characters(int who, void *task)
{
    g_8C27CB5C |= who;
    g_8C27CB71 = 0;
    g_8C27CB70 = 2;
    g_8C2179A1 = 0;
    f_8C085704();
    f_8C0666F0(0);
    f_8C066646(1);
    f_8C079B32(f_8C0669EE, task);
}

static void go(int what, void *task)
{
    int i, k;

    showing = 0;
    f_8C095800();
    if (what == EXIT) {                         /* the game is over for the two: nobody goes on against the computer */
        memset(side, 0, sizeof side);
        leaving = 1;
        g_8C27CB5E |= 3;                        /* both have lost, */
        g_8C27CA8A = 0;                         /* and nobody writes his name for the ranking */
        f_8C079B32(f_8C0D73F8, task);
        f_8C095568();
        f_8C095668();
        return;
    }
    f_8C0DB380();
    both();
    if (what == CHARACTERS) characters(3, task);
    else if (what == REMATCH) {
        for (i = 0; i < 2; i++)
            for (k = 0; k < 3; k++) {
                g_8C27CBA4[i].order[k] = orders[i][k];
                g_8C27CBA4[i].team[k].place = places[i][k];
            }
        f_8C079B32(f_8C0CA038, task);
    } else {
        if (what == LEADER) for (i = 0; i < 2; i++) g_8C27CBA4[i].chosen &= ~2;
        f_8C079B32(f_8C0699BC, task);
    }
}

static void run(void *task)
{
    int i, what;

    frames++;
    for (i = 0; i < 2; i++) {
        unsigned long key = sxInputGetPlayer(i)->press;

        if (frames < 30 || side[i].ready) continue;             /* who still hits the buttons chooses nothing */
        if (key & 3) {
            side[i].at = (side[i].at + (key & 1 ? CHOICES - 1 : 1)) % CHOICES;
            f_8C0A2060(293, 0);
        } else if (key & 0x81F0) {
            side[i].ready = 1;
            f_8C0A2060(294, 0);
            if (frames > options.event_time * 600 - 60) frames = options.event_time * 600 - 60;
        }
    }
    if (frames < options.event_time * 600 && !(side[0].ready && side[1].ready)) return;
    /* one alone chooses for both; nobody, or one still on EXIT: the game is over */
    what = side[0].ready || side[1].ready ? 0 : EXIT;
    for (i = 0; i < 2; i++) if ((side[i].ready || side[i].at == EXIT) && side[i].at > what) what = side[i].at;
    if (side[0].ready && side[1].ready && frames < options.event_time * 600 - 30) {      /* let both be seen */
        frames = options.event_time * 600 - 30;
        return;
    }
    go(what, task);
}

static void start(void *task)
{
    int i;

    f_8C0950CC(774);                            /* as the game over: START does nothing */
    f_8C0DB304();
    f_8C07A118(f_8C0CDB98);
    f_8C095800();
    for (i = 0; i < 2; i++) side[i].at = side[i].ready = 0;
    frames = 0;
    showing = 1;
    f_8C079B32(run, task);
}

/* A round is over, and what is what comes after it (f_8C0CD84C): 2 one of the two players has won, 4
 * and 7 none has. 1: this file goes on */
int event_result(int what, int w, void *task)
{
    over = 0;
    leaving = 0;
    if (!options.event || (g_8C27CB5D & 3) != 3) return 0;
    if (what == 2) {
        winner = w;
        side[w].wins++;
        side[w].streak++;
        side[!w].streak = 0;
        over = 1;
    } else if (what == 4 || what == 7) {
        winner = -1;
        keep_picture();
        f_8C079B32(start, task);
        return 1;
    }
    return 0;
}

void event_restart(void)
{
    showing = over = leaving = asked = 0;
    memset(side, 0, sizeof side);
}

int event_goes_on(void) { return over; }        /* leader.c: no "thank you for playing" yet */

int event_next(void *task)
{
    if (!over || leaving || g_8C27CB64 != 776) return 0;
    over = 0;
    f_8C079B32(start, task);
    return 1;
}

/* ---- without the event mode: the fight is left, to choose the characters again ----
 * It ends as any other, without a winner: game.c darkens the screen and frees what it had. */
int select_ask(void)                    /* 0: not now */
{
    if (options.event || replay_playing() || g_8C27CB64 != 771 || !(g_8C27CB5D & 3)) return 0;
    return asked = 1;
}

int select_asked(void) { return asked; }

int select_goes(void *task)
{
    if (!asked) return 0;
    asked = 0;
    if (options.dummy && (g_8C27CB5D & 3) != 3) {       /* the dummy's team is chosen too, by the same player */
        winner = g_8C27CB5D >> 1 & 1;
        both();
    }
    f_8C095800();
    f_8C0DB380();
    g_8C27CA9C = g_8C27CA9D = 0;
    characters(g_8C27CB5D & 3, task);
    return 1;
}
