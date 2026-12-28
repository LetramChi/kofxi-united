/* memstate.c - what each team member is doing outside the fight proper: a state per member
 * (16 kinds, each with a function for the fighter and one for its task), the fighter's
 * per-round reset, and the pause between rounds.
 */
#include "game/kofxi.h"
#include "game/lib.h"

typedef struct TASK {
    int unk[2];
    void (*func)(struct TASK *t);   /* 8 */
    int unk12;
    void *work;                     /* 16 */
} TASK;

/* a fighter, as far as this file reads it */
typedef struct ftr {
    short x;                    /* 0 */
    short y;                    /* 2 */
    char unk4[6];
    short last_x;               /* 10 */
    short last_y;               /* 12 */
    short motion_x;             /* 14 */
    char motion_y[2];
    short cam_x;                /* 18 */
    short w20;                  /* 20 */
    char unk22[2];
    int vx;                    /* 24 */
    char vy[4];
    int l32;                   /* 32 */
    char unk36[4];
    int l40;                   /* 40: where it holds who it carries */
    int l44;                   /* 44 */
    unsigned char b48;          /* 48 */
    unsigned char b49;          /* 49 */
    char unk50[10];
    short base_x;               /* 60 */
    short base_y;               /* 62 */
    int push_x;                /* 64 */
    int push_y;                /* 68 */
    char unk72[8];
    union {
        int l;
        short w;
    } push;                     /* 80: how far it pushes */
    char unk84[56];
    unsigned char flips;        /* 140 */
    char unk141[79];
    unsigned int id;           /* 220: its id */
    char unk224[10];
    short chr;                  /* 234: its character */
    unsigned short action;      /* 236 */
    char last_action[2];
    short new_action;           /* 240: its action */
    unsigned short queued_action; /* 242: the action asked for */
    char queued_action2[2];
    unsigned char asked_state;  /* 246: a state asked for, 255 none */
    char unk247[269];
    unsigned char doing;        /* 516 */
    char unk517[99];
    char mot[8];                /* 616 */
    unsigned int l624;         /* 624 */
    char unk628[11];
    unsigned char b639;         /* 639 */
    unsigned char b640;         /* 640 */
    char unk641[247];
    unsigned char b888;         /* 888: its kind */
    char unk889[33];
    short w922;                 /* 922 */
    short w924;                 /* 924 */
    char unk926[238];
    unsigned int fl[3];        /* 1164 */
    char unk1176[34];
    short w1210;                /* 1210 */
    char unk1212[52];
    unsigned char round_flags;  /* 1264: 128 out of the round */
    char unk1265[27];
    short w1292;                /* 1292 */
    char unk1294[2];
    int l1296;                 /* 1296 */
    char unk1300[4];
    struct ftr *hit_by;         /* 1304: who hit it */
    struct ftr *opponent;       /* 1308 */
    char x1312[16];             /* 1312 */
    unsigned int throw_flags;  /* 1328 */
    unsigned short w1332;       /* 1332 */
    char unk1334[2];
    unsigned int l1336;        /* 1336 */
    short w1340;                /* 1340 */
    char unk1342[2];
    unsigned char b1344;        /* 1344 */
    char unk1345[3];
    int l1348[6];              /* 1348 */
    unsigned char b1372;        /* 1372 */
    char unk1373[3];
    int l1376[6];              /* 1376 */
    char unk1400[4];
    char b1404;                 /* 1404 */
    char b1405;                 /* 1405 */
    char b1406;                 /* 1406 */
    unsigned char b1407;                 /* 1407 */
    char unk1408[2];
    short w1410;                /* 1410 */
    char unk1412[88];
    struct {
        char unk0[28];
        TASK *t28;              /* 28 */
    } *own_task;                /* 1500 */
    char unk1504[12];
    short offset_x;             /* 1516 */
    short offset_y;             /* 1518 */
    char unk1520[8];
    char x1528[4];              /* 1528 */
} FTR;

/* a team member (team.c) */
typedef struct {
    char unk0[24];
    unsigned char b24;          /* 24 */
    unsigned char b25;          /* 25 */
    char unk26[6];
} MEMBER;

/* a player's slot (team.c) */
typedef struct {
    char unk0[5];
    unsigned char members;       /* 5 */
    char unk6[6];
    unsigned int flags;          /* 12 */
    char unk10[24];
    unsigned char order[3];      /* 40 */
    char unk2B[61];
    TASK *side_task;             /* 88 */ /* +0x68 here */
    TASK *controls[3];           /* 92 */ /* +0x6C here */
    TASK *tasks[3];              /* 104 */ /* +0x78 here */
    char unk84[36];
    TASK *helpers[6];            /* 152 */ /* +0xA8 here */
    char bullet_controls[64];
    TASK *t208[8];               /* 208 */ /* +0x100 here */
    char unk120[44];
    MEMBER team[3];              /* 252 */ /* +0x14C here */
    char unk1AC[156];
} PLAYER;                       /* 0x248 bytes; a field's name carries its place on the arcade */
extern PLAYER teams[4];

/* the members' states, one work per side */
typedef struct {
    unsigned char side;         /* 0 */
    unsigned char cnt[3];       /* 1: counts the states */
    unsigned char cur[3];       /* 4: the state */
    unsigned char prev[3];      /* 7: the state before */
    unsigned char next[3];      /* 10: the state asked for, 255 none */
    unsigned char ask1[3];      /* 13 */
    unsigned char ask2[3];      /* 16 */
    unsigned char b19;          /* 19 */
    short w20;                  /* 20 */
    unsigned char b22;          /* 22 */
    char unk23;
    short w24;                  /* 24 */
    short w26;                  /* 26 */
    short w28;                  /* 28 */
} MEMSTATE;

void object_set_function(void (*func)(TASK *t), TASK *t);
void shake_clear(void *v);
void syMemSet(void *p, int c, int n);

/* the links between fighters (one holds or carries another) */
typedef struct {
    FTR *e0;                    /* 0 */
    FTR *e1;                    /* 4 */
    FTR *e2;                    /* 8 */
    int l12;                   /* 12 */
    int l16;                   /* 16 */
    unsigned short fl;          /* 20 */
} LINK;

/* the file's variables, in the order they have in RAM (8C35A49C-8C35A79C) */
LINK g_links[32];
extern unsigned char D_0092F35A;
unsigned char practice_counter_throw(FTR *p, unsigned char a);

extern unsigned char g_game_settings;

/* the states' functions for the fighter */
void member_state_00_enter(FTR *p)
{
    p->fl[2] |= 0x08000000;
}

void member_state_01_enter(FTR *p)
{
    p->fl[2] &= ~0x08000000;
    p->l624 &= ~0x600;
    shake_clear(&p->x1528[0]);
}

void member_state_02_enter(FTR *p)
{
    p->fl[2] &= ~0x08000000;
    p->l624 &= ~0x600;
    shake_clear(&p->x1528[0]);
}

void member_state_03_enter(FTR *p)
{
    p->fl[2] &= ~0x08000000;
    p->l624 &= ~0x600;
    shake_clear(&p->x1528[0]);
}

void member_state_04_enter(FTR *p)
{
    p->fl[2] &= ~0x08000000;
    p->l624 &= ~0x600;
    shake_clear(&p->x1528[0]);
}

void member_state_05_enter(FTR *p)
{
    p->fl[2] &= ~0x08000000;
    shake_clear(&p->x1528[0]);
}

void member_state_06_enter(FTR *p)
{
    p->fl[2] &= ~0x08000000;
    p->l624 &= ~0x600;
    shake_clear(&p->x1528[0]);
}

void member_state_07_enter(FTR *p)
{
    p->fl[2] &= ~0x08000000;
    p->l624 &= ~0x600;
    shake_clear(&p->x1528[0]);
}

void member_state_08_enter(FTR *p)
{
    p->fl[2] &= ~0x08000000;
    p->l624 &= ~0x600;
    shake_clear(&p->x1528[0]);
}

void member_state_09_enter(FTR *p)
{
    p->fl[2] &= ~0x08000000;
    p->l624 &= ~0x600;
    shake_clear(&p->x1528[0]);
}

void member_state_10_enter(FTR *p)
{
    p->fl[2] &= ~0x08000000;
    p->l624 &= ~0x600;
    shake_clear(&p->x1528[0]);
}

void member_state_11_enter(FTR *p)
{
    p->fl[2] &= ~0x08000000;
    p->l624 &= ~0x600;
    shake_clear(&p->x1528[0]);
}

void member_state_12_enter(FTR *p)
{
    p->fl[2] &= ~0x08000000;
    p->l624 &= ~0x600;
    shake_clear(&p->x1528[0]);
}

void member_state_13_enter(FTR *p)
{
    p->fl[2] &= ~0x08000000;
    p->l624 &= ~0x600;
    shake_clear(&p->x1528[0]);
}

void member_state_14_enter(FTR *p)
{
    p->fl[2] &= ~0x08000000;
    shake_clear(&p->x1528[0]);
}

/* the state functions for the fighter and for its task, by state */
void side_state_draw_bit(TASK *t);
void side_state_play(TASK *t);
void fighter_next_action(TASK *t);
void fighter_task_while_tagged(TASK *t);
void member_state_play(TASK *t);
void member_state_idle_play(TASK *t);
void member_state_getting_up(TASK *t);
void member_state_bench(TASK *t);
void member_state_coming_in(TASK *t);
void member_state_waiting(TASK *t);
void member_state_leaving(TASK *t);
void member_state_out(TASK *t);
void member_state_win_pose(TASK *t);
void member_state_lose_pose(TASK *t);
void members_round_places(TASK *t);
void side_state_wait_fade(TASK *t);
void side_state_wait_button(TASK *t);
void side_state_end_pose(TASK *t);
void side_state_end_wait(TASK *t);
void side_state_nothing(TASK *t);
void member_state_pose(TASK *t);
void member_state_0(TASK *t);
void member_state_9(TASK *t);

unsigned char g_round_wait[2] = { 0, 0 };   /* per side: the pause's count, 128 while it waits */
void (*g_member_state_enters[32])(FTR *p) = {
    member_state_00_enter, member_state_01_enter, member_state_02_enter, member_state_03_enter, member_state_04_enter, member_state_05_enter, member_state_06_enter,
    member_state_07_enter, member_state_08_enter, member_state_09_enter, member_state_10_enter, member_state_11_enter, member_state_12_enter, member_state_13_enter,
    member_state_14_enter,
};
void (*g_member_state_tasks[32])(TASK *t) = {
    member_state_0, member_state_pose, fighter_next_action, member_state_getting_up,
    member_state_bench, member_state_win_pose, fighter_task_while_tagged, member_state_play,
    member_state_idle_play, member_state_9, member_state_coming_in, member_state_waiting,
    member_state_leaving, member_state_out, member_state_lose_pose,
};
void (*g_side_state_tasks[8])(TASK *t) = {   /* what each side's task does after the pause, by count */
    members_round_places, side_state_wait_fade, side_state_wait_button, side_state_draw_bit,
    side_state_play, side_state_end_pose, side_state_end_wait, side_state_nothing,
};
int g_reaction_table = 0;                    /* three files read (freed with the links) */
int g_reaction_scripts = 0;
int g_throw_scripts = 0;
unsigned char g_links_count = 0;           /* the links in use */
unsigned char D_00363C60[16][3] = {     /* by the attack's strength */
    {9, 11, 9},
    {2, 4, 2},
    {6, 8, 6},
    {15, 17, 15},
    {31, 33, 31},
    {0, 2, 0},
    {8, 13, 11},
    {5, 15, 13},
    {2, 33, 11},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
    {0, 60, 60},
};

/* a side's member states as at the start */
void member_states_start(MEMSTATE *w, int side)
{
    int i;

    w->side = side;
    for (i = 0; i < 3; i++) {
        w->cnt[i] = 0;
        if (i == teams[side].order[0]) {
            w->cur[i] = 1;
        } else {
            w->cur[i] = 5;
        }
        w->prev[i] = 0;
        w->next[i] = 255;
        w->ask1[i] = 255;
        w->ask2[i] = 255;
    }
    w->b19 = 0;
    w->w20 = 0;
    w->b22 = 0;
    w->w24 = 0;
    w->w26 = 0;
    w->w28 = 0;
}

/* takes the states the members' fighters asked for */
void members_take_asked(MEMSTATE *w)
{
    int i;
    TASK *t;
    FTR *p;
    char n;

    n = 0;
    for (i = 0; i < teams[w->side].members; i++) {
        t = teams[w->side].controls[i];
        if (t) {
            p = t->work;
            if (p->asked_state != 255) {
                w->ask1[i] = p->asked_state;
                p->asked_state = 255;
                n++;
            }
        }
    }
    for (i = 0; i < teams[w->side].members; i++) {
        t = teams[w->side].tasks[i];
        if (t) {
            p = t->work;
            if (p->asked_state != 255) {
                w->ask2[i] = p->asked_state;
                p->asked_state = 255;
                n++;
            }
        }
    }
}

/* puts each member in the state asked for */
void members_set_states(MEMSTATE *w)
{
    int i;
    unsigned char c;
    TASK *t;
    FTR *p;

    for (i = 0; i < teams[w->side].members; i++) {
        c = w->next[i];
        if (c != 255) {
            t = teams[w->side].controls[i];
            if (t) {
                object_set_function(g_member_state_tasks[c], t);
                t = teams[w->side].tasks[i];
                p = t->work;
                g_member_state_enters[c](p);
                w->prev[i] = w->cur[i];
                w->cur[i] = c;
                w->next[i] = 255;
                w->cnt[i]++;
            }
        }
    }
}

/* a side's member task waits for the pause between rounds */
void side_wait_round(TASK *t)
{
    int side;
    MEMSTATE *w;

    w = t->work;
    side = w->side;
    if (!(g_round_wait[side] & 128)) {
        g_round_wait[side]++;
        g_round_wait[side] |= 128;
    }
}

/* when both sides wait, each side's task goes on with the function for its count */
void sides_go_on(TASK *u)
{
    int i;
    int j;
    unsigned char c;
    TASK *t;
    MEMSTATE *w;

    c = 255;
    for (i = 0; i < 2; i++) {
        c &= g_round_wait[i];
    }
    if (c & 128) {
        for (i = 0; i < 2; i++) {
            t = teams[i].side_task;
            g_round_wait[i] &= 127;
            t->func = g_side_state_tasks[g_round_wait[i]];
            w = t->work;
            for (j = 0; j < 3; j++) {
                w->cnt[j] = 0;
            }
        }
    }
}

void motion_hold_flags(FTR *o, TASK *t);
void motion_frame(FTR *o, TASK *t);
void movement_frame(FTR *o, void *mot, unsigned char fl);
void shake_frame(char *x);
void queued_effects_start(FTR *o);
void queued_sounds_play(FTR *o);
void draw_list_add(FTR *o);
void fighter_systems_frame(FTR *o);
void effects_frame(FTR *o);
void box_list_add(FTR *o);
void fighter_voice_frame(FTR *o);

/* a fighter's frame while it moves */
void fighter_move_frame(FTR *p, TASK *t)
{
    motion_hold_flags(p, t);
    motion_frame(p, t);
    movement_frame(p, p->mot, p->flips);
    shake_frame(p->x1528);
    queued_effects_start(p);
    queued_sounds_play(p);
}

void fighter_to_draw(FTR *p)
{
    draw_list_add(p);
}

void fighter_rest_of_frame(FTR *p)
{
    fighter_systems_frame(p);
    effects_frame(p);
    box_list_add(p);
    fighter_voice_frame(p);
}

void links_clear(void)
{
    int i;

    g_links_count = 0;
    for (i = 0; i < 32; i++) {
        g_links[i].e0 = 0;
        g_links[i].e1 = 0;
        g_links[i].e2 = 0;
        g_links[i].l12 = 0;
        g_links[i].l16 = 0;
        g_links[i].fl = 0;
    }
}

void free_and_clear(void *p);

void reaction_files_free(void)
{
    g_links_count = 0;
    free_and_clear(&g_reaction_table);
    free_and_clear(&g_throw_scripts);
    free_and_clear(&g_reaction_scripts);
}

void fighter_links_clear(FTR *p)
{
    int i;

    p->b1344 = 0;
    p->b1372 = 0;
    for (i = 0; i < 6; i++) {
        p->l1348[i] = 0;
        p->l1376[i] = 0;
    }
}

/* a fighter's values for a new round */
void fighter_new_round(FTR *p)
{
    p->w1292 = 0;
    p->l1296 = 0;
    p->hit_by = 0;
    p->opponent = 0;
    syMemSet(&p->x1312[0], 0, 16);
    p->throw_flags = 0;
    p->w1332 = 0;
    p->l1336 = 0;
    p->w1340 = 0;
    p->b1404 = -1;
    p->b1407 = 0;
    fighter_links_clear(p);
}

void throw_state_clear(FTR *p);
void afterimage_off(unsigned int id);
void pad_unlock(int port, int n);
void side_mark_set(int port, int n);
void command_clear(FTR *p, int k);
unsigned short side_flags_of(unsigned int id);
void side_flags_set(unsigned int id, unsigned short v);
TASK *member_task_of(unsigned int id);
void effect_code_start(int code, int a, ...);   /* send a message to the game */

/* a pad's work (team.c), as far as this file reads it */
typedef struct {
    char unk0[22];
    unsigned char b22;          /* 22 */
} PADW;
PADW *side_work(int side);

/* a side's slow-down */
typedef struct {
    unsigned char on;                    /* 0 */
    char unk1[3];
    float f4;                   /* 4 */
    unsigned char col;          /* 8: the flash's colour */
    char unk9[27];
} SLOWDOWN;
extern char D_009B4070[4];
extern SLOWDOWN g_dark_sides[4];

/* a fighter's state when its member leaves: lets go of links, tasks and the slow-down */
void fighter_leave(FTR *p)
{
    unsigned short v;
    PADW *q;

    throw_state_clear(p);
    p->flips &= 63;
    afterimage_off(p->id);
    pad_unlock((p->id & 12) >> 2, 16);
    side_mark_set((p->id & 12) >> 2, 0);
    if (!(p->fl[2] & 1)) {
        command_clear(p, 0);
        command_clear(p, 1);
    }
    v = side_flags_of(p->id);
    v |= 16;
    v &= 0xDFDF;
    side_flags_set(p->id, v);
    if (D_009B4070[(p->id & 12) >> 2] || g_dark_sides[(p->id & 12) >> 2].on) {
        D_009B4070[(p->id & 12) >> 2] = 0;
        g_dark_sides[(p->id & 12) >> 2].on = 0;
        g_dark_sides[(p->id & 12) >> 2].f4 = 0.0f;
        effect_code_start(52, (int)member_task_of(p->id), 0, 0);
    }
    if ((q = side_work((p->id & 12) >> 2)) != 0) {
        q->b22 &= 252;
    }
    teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b24 = 0;
    teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].b25 = 0;
    p->w922 = 0;
    p->w924 = 0;
}

void fighter_let_go(FTR *p)
{
    fighter_links_clear(p);
    throw_state_clear(p);
    p->flips &= 63;
}

void held_turn_once(FTR *p);
short motion_has_stepped(void *mot);

/* moves the linked fighters with each other, and lets go when one of them is down */
void links_move(int u)
{
    int i;
    int j;
    int u24;
    TASK *t;
    FTR *e0;
    FTR *e1;
    FTR *e2;
    int l4;
    int l0;

    for (i = 0; i < g_links_count; i++) {
        e0 = g_links[i].e0;
        e1 = g_links[i].e1;
        e2 = g_links[i].e2;
        l4 = g_links[g_links_count].l12;
        l0 = g_links[g_links_count].l16;
        if (g_links[i].fl & 1) {
            if (e2) {
                e2->base_y = 672;
                e2->y = 672;
            }
        }
        if (g_links[i].fl & 2) {
            if (e1) {
                e1->base_y = 672;
                e1->y = 672;
            }
        }
        if (!(g_links[i].fl & 64)) {
            if ((g_links[i].fl & 16) && (!(g_links[i].fl & 4) || (g_links[i].fl & 1024))) {
                if (e1 && e0) {
                    e1->base_x = e0->x + e1->l40;
                    e1->base_y = e0->y + e1->l44;
                    e1->x = e0->x + e1->l40;
                    e1->y = e0->y + e1->l44;
                    e1->cam_x = e0->x + e1->l40;
                    e1->w20 = e0->y + e1->l44;
                    e1->last_x = e0->x + e1->l40;
                    e1->last_y = e0->y + e1->l44;
                    g_links[i].fl &= 0xFFEF;
                }
            }
            if ((g_links[i].fl & 32) && !(g_links[i].fl & 8)) {
                if (e1 && e0) {
                    e0->base_x = e1->x + e1->l40;
                    e0->base_y = e1->y + e1->l44;
                    e0->x = e1->x + e1->l40;
                    e0->y = e1->y + e1->l44;
                    e0->cam_x = e1->x + e1->l40;
                    e0->w20 = e1->y + e1->l44;
                    e0->last_x = e1->x + e1->l40;
                    e0->last_y = e1->y + e1->l44;
                    e0->b48 |= e1->b48 & 12;
                    e0->b48 |= e1->b48 & 12;
                    g_links[i].fl &= 0xFFDF;
                }
            }
            if (g_links[i].fl & 4) {
                if (e1 && e2) {
                    if (!(e1->l624 & 0x92400) || (g_links[i].fl & 1024)) {
                        if (e2->fl[2] & 1) {
                            e1->queued_action = 322;
                            e1->w1292 = 322;
                            if (e1->action == 322) {
                                e1->w1332 &= 0xFFF3;
                            }
                            links_clear();
                            throw_state_clear(e1);
                        } else {
                            e1->base_x = e2->x;
                            e1->base_y = e2->y;
                            e1->x = e2->x;
                            e1->y = e2->y;
                            e1->cam_x = e2->x;
                            e1->w20 = e2->y;
                            e1->last_x = e2->x;
                            e1->last_y = e2->y;
                            e1->l624 &= ~0x92400;
                        }
                    }
                }
            }
            if (g_links[i].fl & 8) {
                if (e1 && e2) {
                    if (!(e2->l624 & 0x92400) || (g_links[i].fl & 1024)) {
                        if (e2->fl[2] & 1) {
                            e1->queued_action = 322;
                            e1->w1292 = 322;
                            if (e1->action == 322) {
                                e1->w1332 &= 0xFFF3;
                            }
                            links_clear();
                            throw_state_clear(e1);
                        } else {
                            e2->base_x = e1->x;
                            e2->base_y = e1->y;
                            e2->x = e1->x;
                            e2->y = e1->y;
                            e2->cam_x = e1->x;
                            e2->w20 = e1->y;
                            e2->last_x = e1->x;
                            e2->last_y = e1->y;
                            e2->b48 |= e1->b48 & 12;
                            e2->b49 |= e1->b49 & 12;
                            if (motion_has_stepped(e1->mot)) {
                                e2->push_x = e1->push_x;
                                e2->push_y = -e1->push_y;
                                e1->push_x = 0;
                                e1->push_y = 0;
                            }
                        }
                    }
                }
            }
        }
        if (e1) {
            if (e1->throw_flags & 192) {
                e1->vx = 0;
                e1->l32 = 0;
            }
            if (e1->fl[2] & 256) {
                e1->doing = 10;
            } else if (e1->fl[2] & 32) {
                e1->doing = 26;
            } else {
                switch ((e1->l1336 & 0xF0000) >> 16) {
                case 0:
                    e1->doing = 160;
                    break;
                case 1:
                    e1->doing = 161;
                    break;
                case 2:
                    e1->doing = 162;
                    e1->fl[2] |= 8;
                    break;
                case 3:
                    e1->doing = 163;
                    e1->fl[2] |= 8;
                    break;
                case 4:
                    e1->doing = 164;
                    break;
                case 5:
                    e1->doing = 165;
                    break;
                case 6:
                    e1->doing = 166;
                    e1->fl[2] |= 16;
                    break;
                case 7:
                    e1->doing = 167;
                    e1->fl[2] |= 16;
                    break;
                case 8:
                    e1->doing = 161;
                    break;
                default:
                    e1->doing = 169;
                    break;
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            if (teams[i].tasks[j]) {
                t = teams[i].tasks[j];
                held_turn_once(t->work);
            }
        }
    }
}

int action_direction(FTR *p);
void njSetBackColor(unsigned int c1, unsigned int c2, unsigned int c3);
extern unsigned char g_followers_count;        /* the fighters that follow another */
extern FTR *g_followers[];

/* the links' pushes, then the links packed to the front; the fighters that follow another; and
 * the screen's flash while a side's slow-down is on */
void links_push(unsigned int u)
{
    int i;
    int j;
    TASK *t;
    FTR *c24;
    FTR *c20;
    FTR *e0;
    FTR *e1;
    unsigned int f8;
    FTR *last;
    unsigned char n;
    char flash;
    char col;

    last = 0;
    n = 0;
    flash = 0;
    col = -2;
    for (i = 0; i < g_links_count; i++) {
        e0 = g_links[i].e0;
        e1 = g_links[i].e1;
        f8 = g_links[i].l12;
        if (!e0 || !e1) {
            break;
        }
        if (!(f8 & 768)) {
            break;
        }
        if (e0 == last) {
            break;
        }
        last = e0;
        if (!(g_links[i].l12 & 3072)) {
            if (((e1->l1336 & 0xF0000) >> 16) == 4) {
                if (game_fabsf((float)e0->push.l) < game_fabsf((float)e1->push.l)) {
                    e0->x += e1->push.l - e0->push.l;
                    e0->motion_x = e0->x;
                    e0->base_x = e0->x;
                    e0->cam_x = e0->x;
                    e0->last_x = e0->x;
                } else if (game_fabsf((float)e1->push.l) < game_fabsf((float)e0->push.l)) {
                    e1->x += e0->push.l - e1->push.l;
                    e1->motion_x = e1->x;
                    e1->base_x = e1->x;
                    e1->cam_x = e1->x;
                    e1->last_x = e1->x;
                }
                e0->push.l = 0;
                e1->push.l = 0;
            } else if (!(e0->fl[1] & 8192)) {
                if (!((e1->l1336 & 0xF0000) >> 16) || action_direction(e1) == 2) {
                    e0->x += e1->push.l;
                    e1->push.l = 0;
                }
            }
        }
        if (!(g_links[i].fl & 8256)) {
            g_links[i].fl = 0;
        } else {
            for (j = 0; j < i; j++) {
                if (g_links[j].fl) {
                    g_links[j].e0 = g_links[i].e0;
                    g_links[j].e1 = g_links[i].e1;
                    g_links[j].e2 = g_links[i].e2;
                    g_links[j].l12 = g_links[i].l12;
                    g_links[j].l16 = g_links[i].l16;
                    g_links[j].fl = g_links[i].fl;
                    g_links[i].fl = 0;
                    break;
                }
            }
            n = j + 1;
            if (g_links[j].fl & 8192) {
                g_links[j].fl &= 0xDFFF;
                g_links[j].fl &= 0xFFBF;
            }
        }
    }
    for (i = 0; i < g_followers_count; i++) {
        c20 = g_followers[i];
        t = c20->own_task->t28;
        c24 = t->work;
        if (c24->flips & 2) {
            c20->x = c24->x + c20->offset_x;
            c20->y = c24->y - c20->offset_y;
        } else {
            c20->x = c24->x - c20->offset_x;
            c20->y = c24->y - c20->offset_y;
        }
    }
    for (i = 0; i < 4; i++) {
        if (D_009B4070[i] > 0) {
            flash = 1;
            if (col == -2) {
                col = g_dark_sides[i].col;
            } else if (col != g_dark_sides[i].col) {
                col = -1;
            }
            break;
        }
    }
    if (flash) {
        switch (col) {
        case 2:
            njSetBackColor(0xFFFF0000, 0xFFFF0000, 0xFFFF0000);
            break;
        case 1:
            njSetBackColor(-1, -1, -1);
            break;
        case 0:
            njSetBackColor(0xFF000000, 0xFF000000, 0xFF000000);
            break;
        default:
            break;
        }
    }
    g_followers_count = 0;
    g_links_count = n;
}

/* 1 if a fighter is in none of the tasks of its side (gone) */
unsigned char fighter_is_gone(FTR *p)
{
    int i;
    unsigned char side;
    TASK *t;
    int found;

    found = 0;
    if (!p) {
        return 1;
    }
    side = (p->id & 12) >> 2;
    for (i = 0; i < 3; i++) {
        t = teams[side].tasks[i];
        if (t) {
            if (t->work == p) {
                found = 1;
                break;
            }
        }
    }
    if (!found) {
        for (i = 0; i < 6; i++) {
            t = teams[side].helpers[i];
            if (t) {
                if (t->work == p) {
                    found = 1;
                    break;
                }
            }
        }
    }
    if (!found) {
        for (i = 0; i < (g_game_settings == 1 ? 8 : 16); i++) {
            t = teams[side].t208[i];
            if (t) {
                if (t->work == p) {
                    found = 1;
                    break;
                }
            }
        }
    }
    if (!found) {
        return 1;
    }
    return 0;
}

FTR *fighter_of(unsigned int id);

/* links a fighter to who hit it and to the one at 1308, or adds flags to the link it has */
void fighter_link(FTR *p, unsigned short fl)
{
    int i;
    int u20;
    int u16;
    char k;
    int u8;
    FTR *a;
    FTR *b;

    u16 = 0;
    k = -1;
    if (g_links_count < 32) {
        a = p->hit_by;
        if (a) {
            if (a->id & 0x100000) {
                a = fighter_of(a->id);
                p->hit_by = a;
            }
            if (fighter_is_gone(a)) {
                p->hit_by = 0;
            }
        }
        if (p->opponent) {
            b = p->opponent;
        } else {
            b = 0;
        }
        for (i = 0; i < g_links_count; i++) {
            if (g_links[i].e1 == p && g_links[i].e0 == a && g_links[i].e2 == b) {
                k = i;
                break;
            }
        }
        if (k == -1) {
            g_links[g_links_count].e0 = a;
            g_links[g_links_count].e1 = p;
            g_links[g_links_count].e2 = b;
            if (a) {
                g_links[g_links_count].l12 = a->id;
            }
            if (b) {
                g_links[g_links_count].l16 = b->id;
            }
            g_links[g_links_count].fl = fl;
            g_links_count++;
        } else if (fl & 8192) {
            g_links[k].fl = fl;
        } else {
            g_links[k].fl |= fl;
        }
    } else {
    }
}

void fighter_frame_begin(FTR *p);
short actions_after_hit(FTR *p);
void action_start(FTR *p);
void fighter_effects_frame(FTR *p);

/* state 0's task: the fighter's counts at 1405 and 1406, then its action */
void member_state_0(TASK *t)
{
    TASK *tt;
    short act;
    FTR *q;
    FTR *p;

    q = t->work;
    tt = member_task_of(q->id);
    p = tt->work;
    if (p->b1406 > 0) {
        p->b1406--;
        if (!p->b1406) {
            p->l624 |= 1536;
            p->b1406 = -1;
            p->w1332 |= 1024;
        }
    }
    fighter_frame_begin(p);
    p->b1405--;
    if (!p->b1405) {
        if (p->w1332 & 64) {
            p->w1332 &= 0xFFBF;
            p->w1332 |= 8192;
            fighter_link(p, p->w1332);
        }
        if (p->fl[2] & 1) {
            p->throw_flags |= 0x80000000;
        }
        if (p->fl[2] & 512) {
            p->asked_state = 2;
        } else {
            p->asked_state = p->b1407;
        }
    }
    if ((act = actions_after_hit(p)) != -1) {
        p->new_action = act;
        action_start(p);
    }
    fighter_effects_frame(p);
    return;
}

/* a value from the table at 8C12C079 for the strength of the attack that hit (0) or of the
 * fighter's own (1); 3 for a projectile */
int attack_strength_value(FTR *p, int which, int k)
{
    int n;
    FTR *a;

    switch (which) {
    case 0:
        a = p->hit_by;
        if (a->id & 0x100000) {
            return 3;
        }
        n = a->b639 & 15;
        break;
    case 1:
        if (p->id & 0x100000) {
            return 3;
        }
        n = p->b639 & 15;
        break;
    }
    return D_00363C60[n][k];
}

void sound_play(int a, int b);
short team_life(unsigned char side);
FTR *helper_work(unsigned int id, unsigned char n);
extern unsigned int g_round_flags;

/* state 9's task: the fighter's action, and when the side has members left the slow-down */
void member_state_9(TASK *t)
{
    int i;
    TASK *tt;
    FTR *p;
    FTR *f;

    p = t->work;
    tt = member_task_of(p->id);
    p = tt->work;
    if (p->queued_action != 0xFFFF) {
        p->new_action = p->queued_action;
        action_start(p);
        p->queued_action = 0xFFFF;
        if (!D_0092F35A) {
            if (team_life((p->id & 12) >> 2) + teams[(p->id & 12) >> 2].members) {
            if (!(p->l1336 & 16384)) {
                sound_play(3, 0);
                teams[(p->id & 12) >> 2].flags |= 2;
                p->b1404 = 60;
                for (i = 0; i < 2; i++) {
                    if ((f = helper_work(p->id, i)) != 0) {
                        f->b1404 = 60;
                    }
                }
                p->l1336 |= 16384;
            }
        } else if (!(g_round_flags & 0x20000)) {
            g_round_flags |= 0x20000;
        }
        } else if (!(g_round_flags & 0x20000)) {
            g_round_flags |= 0x20000;
        }
    }
}

/* for the commands 28 to 30: what the fighter may do (0 none) */
unsigned char throw_command_kind(FTR *p, unsigned char c)
{
    switch (c -= 28) {
    case 0:
        if (p->b640 & 128) {
            return 0;
        } else {
            return 1;
        }
        break;
    case 1:
        if (p->b640 & 64) {
            return 0;
        } else {
            return 2;
        }
        break;
    case 2:
        return 3;
    }
    return 0;
}

short *character_throws(unsigned short chr, unsigned char a);
FTR *rival_of(unsigned int id);
unsigned short rival_flags_of(unsigned int id);
void rival_flags_set(unsigned int id, unsigned short v);

/* a throw's row from the character's table: its flags go to *out; -1 if it cannot be done */
short throw_row(FTR *p, unsigned char a, unsigned char b, unsigned short *out)
{
    unsigned short f;
    unsigned short v;
    short *tbl;

    tbl = character_throws(p->chr, a);
    tbl += b * 3;
    v = *tbl;
    *out = v;
    f = side_flags_of(p->id);
    f |= 16;
    f &= 0xDFDF;
    side_flags_set(p->id, f);
    if (v & 128) {
        return -1;
    } else {
        return tbl[1];
    }
}

/* the same for the one thrown; a throw on the ground of the kinds 3, 4 and 6 marks it */
short throw_row_of_thrown(FTR *p, unsigned char a, unsigned char b, unsigned short *out)
{
    unsigned short f;
    unsigned short v;
    short *tbl;
    FTR *m;
    int kind;

    m = rival_of(p->id);
    kind = m->b888;
    tbl = character_throws(p->chr, a);
    tbl += b * 3;
    v = *tbl;
    *out = v;
    f = rival_flags_of(p->id);
    f |= 16;
    rival_flags_set(p->id, f);
    f = side_flags_of(p->id);
    f &= 0xFFFB;
    side_flags_set(p->id, f);
    f = rival_flags_of(p->id);
    f &= 0xFFE7;
    rival_flags_set(p->id, f);
    if (v & 256) {
        return -1;
    }
    if (a == 0) {
        kind = practice_counter_throw(p, kind);
        if (kind == 3 || kind == 4 || kind == 6) {
        m->throw_flags |= 0x10000;
        teams[(p->id & 12) >> 2].flags |= 4;
        p->fl[2] |= 0x400000;
        }
    }
    return tbl[2];
}

/* clears a fighter's throw state */
void throw_state_clear(FTR *p)
{
    p->throw_flags = 0;
    p->l1336 &= 0xF0000;
    p->w1332 = 0;
    if (p->fl[2] & 128) {
        p->w1410 = 0;
        p->round_flags &= 191;
        p->fl[2] &= ~256;
        p->w1210 = 240;
    }
}

void fighter_mark_flags(FTR *p)
{
    p->fl[2] |= 0x01800000;
}
