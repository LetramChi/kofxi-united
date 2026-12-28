/* rndpose.c - the members' states around a round: taking their places at its start, waiting
 * for a button, the poses for the win or the loss at its end, ...
 */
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
    unsigned short *pc;         /* 1296: the script's next word */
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
    char unk1415[21];
    unsigned char b1436;        /* 1436 */
    char unk1437[7];
    unsigned int l1444;        /* 1444 */
    char unk1448[52];
    struct {
        char unk0[28];
        TASK *t28;              /* 28 */
    } *own_task;                /* 1500 */
    unsigned short end_flags;   /* 1504 */
    short w1506;                /* 1506 */
    unsigned char slot;         /* 1508 */
    char unk1509[7];
    short offset_x;             /* 1516 */
    short offset_y;             /* 1518 */
    char b1520;                 /* 1520 */
    char unk1521[7];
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

extern unsigned int g_round_flags;
FTR *rival_of(unsigned int id);

extern unsigned char D_0092F35A;       /* 1 and 3: one against one, no teams */
extern char D_009BDA00;

void round_pose_reset(void)
{
}

void rndpose_nothing1(void)
{
}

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
extern unsigned char g_side_pressed[4];
extern int g_round_places[4][3];           /* where the members stand (player.c) */
extern unsigned char g_fade_state;
void side_mark_set(int port, int n);
unsigned char pose_from_buttons(int n, unsigned int pl, unsigned short ch);
void members_set_states(MEMSTATE *w);
void side_wait_round(TASK *t);

/* a side's members take their places for the round's start */
void members_round_places(TASK *t)
{
    int i;
    unsigned char side;
    TASK *m;
    MEMSTATE *w;
    FTR *o;
    FTR *q;

    w = t->work;
    side = w->side;
    g_side_pressed[side] = 0;
    side_mark_set(side, 3);
    for (i = 0; i < 3; i++) {
        w->next[teams[side].order[i]] = 1;
        m = teams[side].tasks[teams[side].order[i]];
        if (!m) {
            continue;
        }
        q = m->work;
        o = rival_of(q->id);
        if (D_0092F35A == 0) {
            if (i) {
                q->b1414 = 1;
                q->queued_action = 261;
            } else {
                q->b1414 = 0;
                q->queued_action = 256;
                q->queued_action += pose_from_buttons(0, q->id, (unsigned short)q->chr);
            }
            q->x = g_round_places[side][i];
            q->y = 672;
        } else if (D_0092F35A == 2) {
            if (!D_009BDA00) {
                if (i) {
                    q->b1414 = 1;
                    q->queued_action = 261;
                } else {
                    q->b1414 = 0;
                    q->queued_action = 256;
                    q->queued_action += pose_from_buttons(0, q->id, (unsigned short)q->chr);
                }
                q->x = g_round_places[side][i];
                q->y = 672;
            } else {
                if (i) {
                    q->queued_action = 87;
                    q->asked_state = 5;
                    q->x = g_round_places[side][i];
                    q->y = 672;
                } else {
                    q->b1414 = 0;
                    q->queued_action = 256;
                    q->queued_action += pose_from_buttons(0, q->id, (unsigned short)q->chr);
                    q->x = g_round_places[side][i];
                    q->y = 672;
                }
            }
        } else if (D_0092F35A == 1 || D_0092F35A == 3) {
            if (i) {
                q->queued_action = 87;
                q->asked_state = 5;
                q->x = g_round_places[side][i];
                q->y = 672;
            } else {
                q->b1414 = 0;
                q->queued_action = 256;
                q->queued_action += pose_from_buttons(0, q->id, (unsigned short)q->chr);
                q->x = g_round_places[side][i];
                q->y = 672;
            }
        }
        q->cam_x = q->x;
        q->w20 = q->y;
        switch (side) {
        case 0:
            q->flips |= 2;
            break;
        case 1:
            q->flips &= 253;
            break;
        }
    }
    members_set_states(w);
    side_wait_round(t);
}

void side_state_wait_fade(TASK *t)
{
    unsigned char side;
    MEMSTATE *w;

    if (g_fade_state & 1) {
        w = t->work;
        side = w->side;
        teams[side].script_flags |= 1;
        side_wait_round(t);
    }
}

int pad_of(int id);
unsigned short pad_read(int port, int which);
void movement_clear(FTR *p);
void members_take_asked(MEMSTATE *w);

/* a side's members wait in their places until a button is pressed */
void side_state_wait_button(TASK *t)
{
    int i;
    unsigned char side;
    char c;
    int u;
    TASK *m;
    MEMSTATE *w;
    FTR *p;
    int k;
    unsigned short keys;
    short v;

    c = 1;
    keys = 0;
    for (i = 0; i < 4; i++) {
        k = pad_of(i);
        keys |= pad_read(k, 2);
    }
    w = t->work;
    side = w->side;
    for (i = 0; i < 3; i++) {
        m = teams[side].tasks[teams[side].order[i]];
        if (!m) {
            continue;
        }
        p = m->work;
        if (i) {
            p->flips |= 60;
        } else {
            p->flips &= 195;
        }
    }
    if (keys & 7936) {
        for (i = 0; i < 3; i++) {
            m = teams[side].tasks[teams[side].order[i]];
            if (!m) {
                continue;
            }
            p = m->work;
            if (i) {
                p->queued_action = 87;
                p->asked_state = 5;
            } else {
                p->queued_action = 0;
                p->asked_state = 2;
            }
            movement_clear(p);
            p->x = g_round_places[side][i];
            p->y = 672;
            switch (side) {
            case 0:
                p->flips |= 2;
                break;
            case 1:
                p->flips &= 253;
                break;
            }
        }
        teams[side].script_flags |= 2;
    }
    members_take_asked(w);
    if (teams[side].script_flags & 2) {
        if (g_side_pressed[side]) {
            if (*(unsigned short *)g_side_pressed == 0xFFFF) {
                for (i = 0; i < 3; i++) {
                    m = teams[side].tasks[teams[side].order[i]];
                    if (!m) {
                        continue;
                    }
                    p = m->work;
                    if (i) {
                        w->next[teams[side].order[i]] = 5;
                        w->ask2[teams[side].order[i]] = 255;
                    } else {
                        w->next[teams[side].order[i]] = 2;
                        w->ask2[teams[side].order[i]] = 255;
                    }
                    teams[side].team[i].b24 = 0;
                    teams[side].team[i].b25 = 0;
                }
                members_set_states(w);
                side_wait_round(t);
                teams[side].script_flags = 0;
                side_mark_set(side, 0);
                g_round_flags |= 2;
            }
        } else {
            g_side_pressed[side] = 255;
        }
    }
}

extern short D_009BDA30;
extern unsigned char sides_in_play;
void depth_set_row(unsigned int id, int b);

/* the round's end for the side's member on the floor: its pose for the win or the loss */
/* the round's end for the side's member on the floor: its pose for the win or the loss */
void side_state_end_pose(TASK *t)
{
    int i;
    unsigned char side;
    TASK *m;
    MEMSTATE *w;
    FTR *o;
    FTR *p;
    int c;
    int x;

    c = 1;
    w = t->work;
    side = w->side;
    g_side_pressed[side] = 0;
    m = teams[side].floor_task;
    p = m->work;
    p->fl[2] &= ~0x08000000;
    p->l624 &= ~0x2600;
    members_take_asked(w);
    for (i = 0; i < teams[w->side].members; i++) {
        w->next[i] = w->ask2[i];
        w->ask2[i] = 255;
    }
    members_set_states(w);
    if (!(g_round_flags & 32)) {
        return;
    }
    if (p->round_flags & 128) {
        if (0) {            /* a bra over nothing: some code left out */
        }
        if (p->action >= 299 && p->action <= 301) {
            g_side_pressed[side] = 255;
            members_set_states(w);
            side_wait_round(t);
        }
    } else {
        if (p->action == 0 || D_009BDA30 < 0) {
            o = rival_of(p->id);
            if (teams[side].won) {
                c = 1;
            } else {
                c = 0;
            }
            if (c) {
                p->b1414 = 2;
                p->queued_action = 262;
                p->queued_action += pose_from_buttons(2, (int)p->id, (unsigned short)p->chr);
                depth_set_row(p->id, 0);
            } else {
                p->b1414 = 3;
                p->queued_action = 266;
                p->queued_action += pose_from_buttons(3, p->id, (unsigned short)p->chr);
            }
            p->asked_state = 255;
            w->next[(p->id & 48) >> 4] = 1;
            members_set_states(w);
            side_wait_round(t);
        }
    }
}

/* the side's member waits for a button after its pose */
void side_state_end_wait(TASK *t)
{
    int i;
    unsigned char side;
    TASK *m;
    MEMSTATE *w;
    FTR *p;
    int k;
    unsigned char n;
    unsigned short keys;

    n = 0;
    keys = 0;
    for (i = 0; i < 4; i++) {
        if (sides_in_play & (1 << i)) {
            n++;
        }
    }
    w = t->work;
    side = w->side;
    m = teams[side].floor_task;
    p = m->work;
    if (n > 1) {
        if (!(p->round_flags & 128)) {
            k = pad_of(side);
            keys = pad_read(k, 2);
        }
    } else {
        k = pad_of(side);
        keys = pad_read(k, 2);
    }
    members_take_asked(w);
    if (keys & 7936) {
        g_round_flags |= 64;
    }
    if ((teams[side].script_flags & 1) || (teams[side].script_flags & 2)) {
        g_side_pressed[side] = 255;
    }
    if (*(unsigned short *)g_side_pressed == 0xFFFF) {
        g_round_flags |= 64;
    }
}

void side_state_nothing(TASK *t)
{
}

TASK *member_task_of(unsigned int id);
void fighter_frame_begin(FTR *p);
short script_wait_action(FTR *p);
void action_start(FTR *p);
void fighter_effects_frame(FTR *p);

/* the fighter of a member's task: the action asked for, then its frame */
void member_state_pose(TASK *t)
{
    TASK *m;
    FTR *q;
    FTR *p;
    short r;

    q = t->work;
    m = member_task_of(q->id);
    p = m->work;
    fighter_frame_begin(p);
    r = script_wait_action(p);
    if (r != -1) {
        p->new_action = r;
        action_start(p);
    }
    if (r == -1) {
        if (p->queued_action != 0xFFFF) {
            p->new_action = p->queued_action;
            action_start(p);
            p->queued_action = 0xFFFF;
        }
    }
    fighter_effects_frame(p);
}

void fighter_pass_nothing(TASK *t)
{
}
