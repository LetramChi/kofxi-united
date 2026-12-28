/* reactscr.c - the scripts a fighter follows while it reacts (thrown, bounced, knocked down):
 * the tests that end a step (on the floor, against a wall, at the screen's edge), the reader
 * of the script's words, the task that runs it and what follows its end
 * From kofxi-atomiswave's src/game/reactscr.c, the same game on another board. */
#include "game/kofxi.h"

typedef struct TASK {
    int unk[2];
    void (*func)(struct TASK *t);   /* 8 */
    int unk12;
    void *work;                     /* 16 */
} TASK;

/* a hit, as a fighter keeps it (16 bytes) */
typedef struct {
    unsigned char b0;           /* 0 */
    unsigned char lvl;          /* 1: the attack's level */
    char unk2;
    unsigned char b3;           /* 3 */
    unsigned int id;           /* 4: the attacker's id */
    struct ftr *att;            /* 8: the attacker */
    unsigned char kind;         /* 12: the kind of hit */
    char unk13[3];
} HIT;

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
    int vy;                    /* 28 */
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
    unsigned short chr;         /* 234: its character */
    unsigned short action;      /* 236 */
    char last_action[2];
    short new_action;           /* 240: its action */
    unsigned short queued_action; /* 242: the action asked for */
    char queued_action2[2];
    unsigned char asked_state;  /* 246: a state asked for, 255 none */
    unsigned char form;         /* 247 */
    char unk248[268];
    unsigned char doing;        /* 516 */
    char unk517[99];
    char mot[8];                /* 616 */
    unsigned int l624;         /* 624 */
    char unk628[10];
    unsigned char b638;         /* 638 */
    unsigned char b639;         /* 639 */
    unsigned char b640;         /* 640 */
    char unk641[6];
    unsigned char b647;         /* 647 */
    char unk648[2];
    unsigned char b650;         /* 650 */
    char unk651;
    char x652[6];               /* 652 */
    unsigned short w658;        /* 658 */
    char unk660[200];
    unsigned char b860;         /* 860 */
    unsigned char b861;         /* 861 */
    char unk862;
    unsigned char b863;         /* 863 */
    int l864;                  /* 864 */
    struct ftr *throws_who;     /* 868: who it throws */
    unsigned char throw_row;    /* 872: the throw's row */
    char unk873[3];
    unsigned char is_thrown;    /* 876: 2 while it is thrown */
    unsigned char b877;         /* 877 */
    unsigned char b878;         /* 878 */
    unsigned char attack_row;   /* 879 */
    int l880;                  /* 880 */
    struct ftr *thrown_by;      /* 884: who throws it */
    unsigned char b888;         /* 888: its kind */
    char unk889[3];
    short w892;                 /* 892 */
    short w894;                 /* 894 */
    char unk896;
    unsigned char b897;         /* 897 */
    char unk898[24];
    short w922;                 /* 922 */
    short w924;                 /* 924 */
    char unk926[6];
    unsigned short w932;        /* 932 */
    char unk934[230];
    unsigned int fl[3];        /* 1164 */
    unsigned int fl2[3];       /* 1176 */
    char unk1188[22];
    short w1210;                /* 1210 */
    short w1212;                /* 1212 */
    char unk1214[6];
    short w1220;                /* 1220 */
    char unk1222[37];
    unsigned char b1259;        /* 1259 */
    char unk1260[4];
    unsigned char round_flags;  /* 1264: 128 out of the round */
    char unk1265[27];
    short w1292;                /* 1292 */
    char unk1294[2];
    short *pc;         /* 1296: the script's next word */
    char b1300;                 /* 1300 */
    char unk1301[3];
    struct ftr *hit_by;         /* 1304: who hit it */
    struct ftr *opponent;       /* 1308 */
    HIT h;                      /* 1312: the hit it takes */
    unsigned int throw_flags;  /* 1328 */
    unsigned short w1332;       /* 1332 */
    char unk1334[2];
    unsigned int l1336;        /* 1336 */
    short w1340;                /* 1340 */
    char unk1342[2];
    unsigned char b1344;        /* 1344 */
    char unk1345[3];
    int (*t1348[6])(struct ftr *p); /* 1348: the tests that end the step */
    unsigned char b1372;        /* 1372 */
    char unk1373[3];
    int (*t1376[6])(struct ftr *p); /* 1376: the same, for the one it holds */
    char unk1400[4];
    char b1404;                 /* 1404 */
    char b1405;                 /* 1405 */
    char b1406;                 /* 1406 */
    unsigned char b1407;        /* 1407 */
    char unk1408[2];
    short w1410;                /* 1410 */
    char unk1412[2];
    char b1414;                 /* 1414 */
    char unk1415[85];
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
    char unk0[12];
    short stun;                 /* 12: its stun gauge */
    short guard;                /* 14: its guard gauge */
    char unk16[8];
    unsigned char b24;          /* 24 */
    unsigned char b25;          /* 25 */
    char unk26[6];
} MEMBER;

/* a player's slot (team.c) */
typedef struct {
    char unk0[5];
    unsigned char members;       /* 5 */
    unsigned char won;           /* 6 */
    unsigned char hits;          /* 7 */
    char unk8[4];
    unsigned int flags;          /* 12 */
    char unk10[2];
    unsigned short script_flags; /* 18 */
    char unk14[20];
    unsigned char order[3];      /* 40 */
    char unk2B[57];
    TASK *floor_task;            /* 84 */ /* +0x64 here */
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

typedef struct {
    short top;                  /* 0 */
    short floor;                /* 2 */
    short left;                 /* 4 */
    short right;                /* 6 */
} LIMITS;
extern LIMITS g_stage_limits;       /* the stage's limits */
extern LIMITS g_screen_limits;       /* the screen's */

unsigned char rival_side_of(unsigned int id);
FTR *rival_of(unsigned int id);
TASK *rival_task_of_as2(unsigned int id);

int reaction_zero(FTR *p);
int step_ends_motion(FTR *p);
int step_ends_motion_rival(FTR *p);
int step_ends_hit(FTR *p);
extern unsigned char game_mode;       /* the mode; 7 is PRACTICE */
extern unsigned char g_game_settings;
extern unsigned char g_player_side;       /* PRACTICE: the side of the dummy */
extern unsigned char D_01DFBF14;
extern int g_challenge_events;

int step_ends_hit_rival(FTR *p)
{
    FTR *q;

    p->throw_flags |= 0x20000;
    q = p->opponent;
    if (!q) {
        return 1;
    }
    if (q->fl2[0] & 32) {
        return 1;
    }
    return 0;
}

int step_ends_floor(FTR *p)
{
    unsigned char c;

    c = 0;
    if (((p->l1336 & 0xF0000) >> 16) == 4) {
        if (p->vy <= 0) {
            c = 1;
        }
    } else {
        if (p->vy < 0) {
            c = 1;
        }
    }
    if (c) {
        if (p->y >= 672) {
            p->y = 672;
            p->vy = 0;
            return 1;
        }
    }
    return 0;
}

int step_ends_floor_rival(FTR *p)
{
    FTR *q;
    unsigned char c;

    c = 0;
    p->throw_flags |= 0x20000;
    q = p->opponent;
    if (!q) {
        return 1;
    }
    if (q->vy < 0) {
        c = 1;
    }
    if (c) {
        if (!(q->fl[1] & 8192)) {
            return 1;
        }
    }
    return 0;
}

int step_ends_screen_edge(FTR *p)
{
    char c;

    c = 0;
    if (p->vx <= 0) {
        c = -1;
    } else {
        c = 1;
    }
    if (p->flips & 2) {
        c = -c;
    }
    if (p->flips & 128) {
        if (p->vx) {
            c = -c;
        }
    }
    if (c < 0) {
        if (p->x >= g_screen_limits.right) {
            p->x = g_screen_limits.right;
            p->vx = 0;
            return 1;
        }
    } else {
        if (p->x <= g_screen_limits.left) {
            p->x = g_screen_limits.left;
            p->vx = 0;
            return 1;
        }
    }
    return 0;
}

int step_ends_screen_edge_rival(FTR *p)
{
    FTR *q;
    char d;
    char c;

    c = 0;
    p->throw_flags |= 0x20000;
    q = p->opponent;
    if (!q) {
        return 1;
    }
    if (q->vx < 0) {
        c = -1;
    } else {
        c = 1;
    }
    if (q->flips & 2) {
        c = -c;
    }
    if (q->flips & 128) {
        if (q->vx) {
            c = -c;
        }
    }
    if (c < 0) {
        if (q->x >= g_screen_limits.right) {
            return 1;
        }
    } else {
        if (q->x <= g_screen_limits.left) {
            return 1;
        }
    }
    return 0;
}

int step_ends_top(FTR *p)
{
    unsigned char c;

    c = 0;
    if (((p->l1336 & 0xF0000) >> 16) == 4) {
        if (p->vy >= 0) {
            c = 1;
        }
    } else {
        if (p->vy > 0) {
            c = 1;
        }
    }
    if (c) {
        if (p->y <= g_screen_limits.top) {
            p->y = 672;
            p->vy = 0;
            return 1;
        }
    }
    return 0;
}

int step_ends_top_rival(FTR *p)
{
    FTR *q;
    unsigned char c;

    c = 0;
    p->throw_flags |= 0x20000;
    q = p->opponent;
    if (!q) {
        return 1;
    }
    if (q->vy > 0) {
        c = 1;
    }
    if (c) {
        if (q->y <= g_screen_limits.top + 296) {
            return 1;
        }
    }
    return 0;
}

int step_ends_stage_edge(FTR *p)
{
    char c;

    c = 0;
    if (p->vx <= 0) {
        c = -1;
    } else {
        c = 1;
    }
    if (p->flips & 2) {
        c = -c;
    }
    if (p->flips & 128) {
        if (p->vx) {
            c = -c;
        }
    }
    if (c < 0) {
        if (p->x >= g_stage_limits.right) {
            p->x = g_stage_limits.right;
            p->vx = 0;
            return 1;
        }
    } else {
        if (p->x <= g_stage_limits.left) {
            p->x = g_stage_limits.left;
            p->vx = 0;
            return 1;
        }
    }
    return 0;
}

int step_ends_stage_edge_rival(FTR *p)
{
    FTR *q;
    char d;
    char c;

    c = 0;
    p->throw_flags |= 0x20000;
    q = p->opponent;
    if (!q) {
        return 1;
    }
    if (q->vx < 0) {
        c = -1;
    } else {
        c = 1;
    }
    if (q->flips & 2) {
        c = -c;
    }
    if (q->flips & 128) {
        if (q->vx) {
            c = -c;
        }
    }
    if (c < 0) {
        if (q->x >= g_stage_limits.right) {
            return 1;
        }
    } else {
        if (q->x <= g_stage_limits.left) {
            return 1;
        }
    }
    return 0;
}

int step_ends_rival_air(FTR *p)
{
    FTR *q;

    p->throw_flags |= 0x20000;
    q = (FTR *)rival_task_of_as2(p->id)->work;
    if (!q) {
        return 1;
    }
    if (q->fl[2] & 1) {
        return 1;
    }
    return 0;
}

int step_ends_now(FTR *p)
{
    if (1) {
        return 1;
    }
    return 0;
}

int step_always(FTR *p)
{
    return 1;
}

/* the tests a script's step may end on, by the bits of its words */
int (*g_step_tests[18])(FTR *p) = {
    step_ends_motion, step_ends_motion_rival, step_ends_floor, step_ends_floor_rival, step_ends_screen_edge, step_ends_screen_edge_rival,
    step_ends_hit, step_ends_hit_rival, step_ends_rival_air,
    step_ends_top, step_ends_top_rival, step_ends_floor, step_ends_floor_rival, step_ends_stage_edge, step_ends_stage_edge_rival, step_ends_top,
    step_ends_top_rival, step_ends_now
};

void motion_set(unsigned short m, void *a);
void fighter_links_clear(FTR *p);
void fighter_link(FTR *p, unsigned short fl);

/* reads the next step of a fighter's script: its flags, its motion and the tests that end it */
void reaction_script_read(FTR *p, char b)
{
    int i;
    int n1;
    int n2;
    FTR *q;
    unsigned short w1;
    unsigned short w0;

    n1 = 0;
    n2 = 0;
    w0 = *p->pc++ | (p->l1336 & 0x4000);
    if (!(w0 & 0x8000)) {
        w1 = *p->pc++;
        p->l1336 = (w1 << 16) | w0;
        if (p->throw_flags & 256) {
            p->fl2[0] &= ~8192;
        } else if (p->round_flags & 192) {
            p->fl2[0] &= ~8192;
        } else if (p->l1336 & 8192) {
            p->fl2[0] |= 8192;
        } else {
            p->fl2[0] &= ~8192;
        }
        switch ((p->l1336 & 0x30000000) >> 28) {
        case 1:
            p->fl[0] &= ~28;
            break;
        case 2:
            p->fl[0] &= ~28;
            p->fl[0] |= 8;
            break;
        case 0:
        default:
            break;
        }
        p->w1340 = *p->pc++;
        motion_set(p->w1340, &p->mot[0]);
        fighter_links_clear(p);
        for (i = 0; i < 6; i++) {
            if ((w0 >> i) & 1) {
                switch (i) {
                case 0:
                    p->t1348[n1++] = g_step_tests[i];
                    p->b1344 = n1;
                    p->throw_flags &= ~0x20000;
                    break;
                case 1:
                    p->t1376[n2++] = g_step_tests[i];
                    p->b1372 = n2;
                    p->throw_flags |= 0x20000;
                case 2:
                    p->t1348[n1++] = g_step_tests[i];
                    p->b1344 = n1;
                    p->throw_flags &= ~0x20000;
                    break;
                case 3:
                    p->t1376[n2++] = g_step_tests[i];
                    p->b1372 = n2;
                    p->throw_flags |= 0x20000;
                case 4:
                    p->t1348[n1++] = g_step_tests[i];
                    p->b1344 = n1;
                    p->throw_flags &= ~0x20000;
                    break;
                case 5:
                    p->t1376[n2++] = g_step_tests[i];
                    p->b1372 = n2;
                    p->throw_flags |= 0x20000;
                    break;
                }
            }
        }
        for (i = 10; i < 13; i++) {
            if ((w0 >> i) & 1) {
                switch (i - 10) {
                case 0:
                    p->t1348[n1++] = g_step_tests[i - 4];
                    p->b1344 = n1;
                    p->throw_flags &= ~0x20000;
                    break;
                case 1:
                    p->t1348[n1++] = g_step_tests[i - 4];
                    p->b1344 = n1;
                    p->throw_flags &= ~0x20000;
                    break;
                case 2:
                    p->t1376[n2++] = g_step_tests[i - 4];
                    p->b1372 = n2;
                    p->throw_flags |= 0x20000;
                    break;
                }
            }
        }
        for (i = 4; i < 12; i++) {
            if ((w1 >> i) & 1) {
                if (i % 2) {
                    p->t1376[n2++] = (g_step_tests + 5)[i];
                    p->b1372 = n2;
                    p->throw_flags |= 0x20000;
                } else {
                    p->t1348[n1++] = (g_step_tests + 5)[i];
                    p->b1344 = n1;
                    p->throw_flags &= ~0x20000;
                }
            }
        }
        if (!n1) {
            if (!n2) {
                p->t1348[0] = reaction_zero;
                p->b1344 = 1;
            }
        }
        if (p->l1336 & 192) {
            p->b1344 = n1;
            if (b) {
                w0 = (p->l1336 >> 6) << 2;
                fighter_link(p, w0 & 12);
            }
        }
        if (p->l1336 & 256) {
            p->y = 672;
        }
        if (p->l1336 & 512) {
            q = p->hit_by;
            if (q) {
                q->y = 672;
            }
        }
    } else {
        p->l1336 = (p->l1336 & 0xF0000) | w0;
    }
}

extern unsigned short *g_reaction_scripts;      /* the scripts of the reactions (memstate.c reads them) */
extern unsigned short *g_throw_scripts;      /* the scripts of the throws */
char fighter_turn_to_rival(FTR *p);
void script_state_clear(FTR *p);

/* starts a fighter's reaction script, by the row of its reaction */
void reaction_script_start(TASK *t)
{
    int u;
    unsigned short j;
    short k;
    FTR *p;

    p = (FTR *)t->work;
    j = p->w1292 - 288;
    if (j < 16) {
        k = g_reaction_scripts[j + 1] / 2;
        p->pc = g_reaction_scripts + k;
        if (p->w1292 == 293 || p->w1292 == 294) {
            teams[rival_side_of(p->id)].hits = 0;
            fighter_turn_to_rival(p);
        }
    } else {
        j -= 16;
        k = g_throw_scripts[j + 1] / 2;
        p->pc = g_throw_scripts + k;
    }
    fighter_links_clear(p);
    p->t1348[0] = step_always;
    p->b1344 = 1;
    p->fl[0] &= 28;
    p->fl[1] &= 12288;
    p->fl[2] &= 0x101A0;
    p->l624 &= 1536;
    if (!(p->round_flags & 128)) {
        p->flips &= 195;
    }
    p->fl[2] |= 1;
    script_state_clear(p);
    reaction_script_read(p, 1);
    p->throw_flags |= 0x80000000;
    p->b1300 = 0;
}

void fighter_move_frame(FTR *p, TASK *t);
void fighter_to_draw(FTR *p);
void fighter_rest_of_frame(FTR *p);
char reaction_step_tests(FTR *p, unsigned char who);
void reaction_script_next(FTR *p, unsigned char on);

/* a fighter's task while it follows a reaction script */
void fighter_pass_reaction(TASK *t)
{
    FTR *p;
    FTR *q;
    int w;
    int u = 0;
    unsigned char c;
    int i;
    TASK *m;
    FTR *o;
    int x;

    p = (FTR *)t->work;
    fighter_move_frame(p, t);
    if (p->throw_flags & 192) {
        if (p->throw_flags & 64) {
            if (!p->vy) {
                p->vx = 0;
                p->l32 = 0;
            } else {
                p->throw_flags &= ~192;
            }
        } else {
            p->vx = 0;
            p->l32 = 0;
        }
    }
    if (p->l1336 & 16384) {
        if (p->b1404 > -1) {
            if (!p->b1404--) {
                p->asked_state = 14;
                p->queued_action = 173;
                p->round_flags |= 16;
            } else if (p->b1404 & 2) {
                fighter_to_draw(p);
                if (p->b1404 == 30) {
                    for (i = 0; i < teams[(p->id & 12) >> 2].members; i++) {
                        c = teams[(p->id & 12) >> 2].order[i];
                        m = teams[(p->id & 12) >> 2].tasks[c];
                        if (m) {
                            o = (FTR *)m->work;
                            if (!(o->round_flags & 128)) {
                                switch (i) {
                                case 1:
                                    p->fl2[0] |= 0x200000;
                                    break;
                                case 2:
                                    p->fl2[0] |= 0x400000;
                                    break;
                                }
                                break;
                            }
                        }
                    }
                }
            }
        } else {
            return;
        }
    } else {
        fighter_to_draw(p);
    }
    if (p->l1336 & 192) {
        w = (p->l1336 >> 6) << 2;
        fighter_link(p, w & 12);
    } else {
        fighter_link(p, 0);
    }
    if (p->l1336 & 256) {
        p->y = 672;
        p->l1336 &= ~256;
    }
    if (p->l1336 & 512) {
        q = p->hit_by;
        if (q) {
            q->y = 672;
            q->l1336 &= ~512;
        }
    }
    if (!(p->fl[2] & 0x08000000)) {
        reaction_script_next(p, 0);
    }
    fighter_rest_of_frame(p);
}

/* runs the tests that end the step: 1 when one of them is met */
char reaction_step_tests(FTR *p, unsigned char who)
{
    int i;

    switch (who) {
    case 1:
        for (i = 0; i < p->b1372; i++) {
            if (p->t1376[i](p)) {
                return 1;
            }
        }
        break;
    default:
        for (i = 0; i < p->b1344; i++) {
            if (p->t1348[i](p)) {
                return 1;
            }
        }
        break;
    }
    return 0;
}

extern unsigned int g_round_flags;
void fighter_leave(FTR *p);
void throw_state_clear(FTR *p);
void palette_request(void *a, int b, int c);
TASK *member_task_of(unsigned int id);
void effect_code_start(int code, int a, ...);   /* send a message to the game */

/* ends a step when its tests are met and reads the next; at the script's end, the action
 * that follows */
void reaction_script_next(FTR *p, unsigned char on)
{
    int x;
    int u = 0;

    if (p->l1336 & 0x8000) {
        return;
    }
    if (p->throw_flags & 0x80000000) {
        if (on == 0) {
            p->throw_flags &= 0x7FFFFFFF;
        }
        return;
    }
    if (p->b1300 == 1) {
        p->l1336 &= ~0x8000;
    } else if (reaction_step_tests(p, on)) {
        if (!(p->round_flags & 128) && p->y >= 672) {
            if (p->fl2[0] & 1024) {
                p->queued_action = 293;
                p->w1292 = p->queued_action;
                fighter_leave(p);
                palette_request(&p->x652[0], 1, 0);
                p->fl2[0] &= ~0xC00;
                if (game_mode == 7 && (p->id & 12) >> 2 == g_player_side) {
                    g_challenge_events |= 0x04000000;
                }
                return;
            } else if (p->fl2[0] & 2048) {
                p->queued_action = 294;
                p->w1292 = p->queued_action;
                fighter_leave(p);
                palette_request(&p->x652[0], 1, 0);
                p->fl2[0] &= ~0xC00;
                if (game_mode == 7 && (p->id & 12) >> 2 == g_player_side) {
                    g_challenge_events |= 0x04000000;
                }
                return;
            }
        }
        reaction_script_read(p, 0);
        if (((p->l1336 & 0xF0000) >> 16) == 6 || ((p->l1336 & 0xF0000) >> 16) == 7) {
            if (p->w658 == 5) {
                effect_code_start(49, (int)member_task_of(p->id), 0, 0);
            }
            palette_request(&p->x652[0], 1, 0);
        }
    }
    if (p->l1336 & 0x8000) {
        p->b1300 = 1;
        if (p->round_flags & 128) {
            teams[rival_side_of(p->id)].hits = 0;
            p->queued_action = p->pc[1];
            p->fl2[1] &= ~0x20000;
            p->hit_by = 0;
            p->opponent = 0;
            p->w1292 = p->queued_action;
            if (p->queued_action >= 299 && p->queued_action <= 301) {
                if (p->b1407 != 255) {
                    p->asked_state = 9;
                    p->b1407 = 255;
                } else {
                    p->queued_action = 0xFFFF;
                }
                palette_request(&p->x652[0], 1, 0);
            }
            if (p->l1336 & 2) {
                p->throw_flags |= 0x40000;
            }
            if (p->l1336 & 8) {
                p->throw_flags |= 0x80000;
            }
        } else {
            p->queued_action = *p->pc;
            p->w1292 = p->queued_action;
            if (p->l1336 & 1) {
                p->throw_flags |= 0x40000;
            }
            if (p->l1336 & 4) {
                p->throw_flags |= 0x80000;
            }
        }
        if (p->queued_action == 297 || p->queued_action == 298) {
            palette_request(&p->x652[0], 1, 0);
            teams[rival_side_of(p->id)].hits = 0;
            p->flips &= 127;
            if (p->fl[1] & 8192) {
                p->queued_action = 322;
                p->w1292 = p->queued_action;
            }
        } else if (!p->queued_action || p->queued_action == 5) {
            palette_request(&p->x652[0], 1, 0);
            p->flips &= 127;
            throw_state_clear(p);
            if (teams[(p->id & 12) >> 2].order[0] != (p->id & 48) >> 4) {
                p->asked_state = 4;
                p->queued_action = 66;
                p->w1292 = p->queued_action;
                if (p->round_flags & 64) {
                    teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].stun = 1;
                    p->w1210 = 0;
                    p->w1212 = 0;
                    p->w1410 = 0;
                    p->round_flags &= 191;
                    p->fl[2] &= ~384;
                }
            } else if (g_round_flags & 0x10100) {
                teams[(p->id & 12) >> 2].team[(p->id & 48) >> 4].stun = 1;
                p->w1210 = 0;
                p->w1212 = 0;
                p->w1410 = 0;
                p->round_flags &= 191;
                p->fl[2] &= ~384;
            } else if (p->fl[2] & 256) {
                p->queued_action = 296;
                p->w1292 = p->queued_action;
                p->fl[2] |= 128;
                p->w922 = 0;
            } else if (p->fl[2] & 128) {
                p->fl[2] &= ~128;
            }
        }
    }
}
