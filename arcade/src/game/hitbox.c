/* hitbox.c - the fighters' boxes: the list of fighters to test each frame, the boxes' timers
 * and flags, which fighters a box may touch, ...
 * @base 8C0B17B0
 */
#include "kofxi.h"
#include <mathf.h>

typedef struct TASK {
    long unk[2];
    void (*func)(struct TASK *t);   /* 8 */
    long unk12;
    void *work;                     /* 16 */
} TASK;

/* a hit, as a fighter keeps it (16 bytes) */
typedef struct {
    unsigned char b0;           /* 0 */
    unsigned char lvl;          /* 1: the attack's level */
    char unk2;
    unsigned char b3;           /* 3 */
    unsigned long id;           /* 4: the attacker's id */
    struct ftr *att;            /* 8: the attacker */
    unsigned char kind;         /* 12: the kind of hit */
    char unk13[3];
} HIT;

/* a fighter, as far as this file reads it */
typedef struct ftr {
    short x;                    /* 0 */
    short y;                    /* 2 */
    float z;                    /* 4 */
    char b8;                    /* 8 */
    char unk9;
    short last_x;               /* 10 */
    short last_y;               /* 12 */
    short motion_x;             /* 14 */
    char motion_y[2];
    short cam_x;                /* 18 */
    short w20;                  /* 20 */
    char unk22[2];
    long vx;                    /* 24 */
    long vy;                    /* 28 */
    long l32;                   /* 32 */
    char unk36[4];
    long l40;                   /* 40: where it holds who it carries */
    long l44;                   /* 44 */
    unsigned char b48;          /* 48 */
    unsigned char b49;          /* 49 */
    char unk50[10];
    short base_x;               /* 60 */
    short base_y;               /* 62 */
    long push_x;                /* 64 */
    long push_y;                /* 68 */
    long frac_x;                /* 72 */
    long frac_y;                /* 76 */
    union {
        long l;
        short w;
    } push;                     /* 80: how far it pushes */
    char unk84[56];
    unsigned char flips;        /* 140 */
    char unk141[3];
    float scale_x;              /* 144 */
    float scale_y;              /* 148 */
    char unk152[4];
    long l156;                  /* 156 */
    long l160;                  /* 160 */
    long l164;                  /* 164 */
    long l168;                  /* 168 */
    long l172;                  /* 172 */
    char unk176[4];
    long l180[4];               /* 180 */
    long l196[4];               /* 196 */
    short w212;                 /* 212 */
    short w214;                 /* 214 */
    char b216;                  /* 216 */
    char b217;                  /* 217 */
    char unk218[2];
    unsigned long id;           /* 220: its id */
    char unk224[4];
    unsigned long l228;         /* 228 */
    char unk232[2];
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
    unsigned long l624;         /* 624 */
    char unk628[10];
    unsigned char b638;         /* 638 */
    unsigned char b639;         /* 639 */
    unsigned char b640;         /* 640 */
    char unk641[2];
    unsigned char b643;         /* 643 */
    char unk644[3];
    unsigned char b647;         /* 647 */
    char unk648[2];
    unsigned char b650;         /* 650 */
    char unk651;
    char x652[6];               /* 652 */
    unsigned short w658;        /* 658 */
    char unk660[4];
    char b664;                  /* 664 */
    char unk665[3];
    struct {
        char unk0[24];
        char x24[16];
    } x668[3];                  /* 668 */
    char x788[64];              /* 788: its boxes (HBOX) */
    unsigned char b852;         /* 852 */
    char unk853[7];
    unsigned char b860;         /* 860 */
    unsigned char b861;         /* 861 */
    unsigned char b862;         /* 862 */
    unsigned char b863;         /* 863 */
    long l864;                  /* 864 */
    struct ftr *throws_who;     /* 868: who it throws */
    unsigned char throw_row;    /* 872: the throw's row */
    unsigned char b873;         /* 873 */
    char unk874[2];
    unsigned char is_thrown;    /* 876: 2 while it is thrown */
    unsigned char b877;         /* 877 */
    unsigned char b878;         /* 878 */
    unsigned char attack_row;   /* 879 */
    long l880;                  /* 880 */
    struct ftr *thrown_by;      /* 884: who throws it */
    unsigned char b888;         /* 888: its kind */
    unsigned char b889;         /* 889 */
    char unk890[2];
    short w892;                 /* 892 */
    short w894;                 /* 894 */
    unsigned char b896;         /* 896 */
    unsigned char b897;         /* 897 */
    short w898[4][3];           /* 898 */
    short w922;                 /* 922 */
    short w924;                 /* 924 */
    unsigned char b926;         /* 926 */
    unsigned char b927;         /* 927 */
    unsigned char b928;         /* 928 */
    unsigned char b929;         /* 929 */
    unsigned char b930;         /* 930 */
    char unk931;
    short w932;                 /* 932 */
    unsigned char b934;         /* 934 */
    char unk935[229];
    unsigned long fl[3];        /* 1164 */
    unsigned long fl2[3];       /* 1176 */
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
    unsigned long throw_flags;  /* 1328 */
    unsigned short w1332;       /* 1332 */
    char unk1334[2];
    unsigned long l1336;        /* 1336 */
    short w1340;                /* 1340 */
    char unk1342[2];
    unsigned char b1344;        /* 1344 */
    char unk1345[3];
    long (*t1348[6])(struct ftr *p); /* 1348: the tests that end the step */
    unsigned char b1372;        /* 1372 */
    char unk1373[3];
    long (*t1376[6])(struct ftr *p); /* 1376: the same, for the one it holds */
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
    unsigned long l1444;        /* 1444 */
    char unk1448[52];
    struct {
        char unk0[28];
        TASK *t28;              /* 28 */
    } *own_task;                /* 1500 */
    unsigned short end_flags;   /* 1504 */
    unsigned short w1506;       /* 1506 */
    unsigned char slot;         /* 1508 */
    char unk1509[7];
    short offset_x;             /* 1516 */
    short offset_y;             /* 1518 */
    char b1520;                 /* 1520 */
    char helper_slot;           /* 1521 */
    char unk1522[2];
    struct ftr *p1524;          /* 1524 */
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
    unsigned char members;      /* 5 */
    unsigned char won;          /* 6 */
    unsigned char hits;         /* 7 */
    char unk8[4];
    unsigned long flags;        /* 12 */
    char unk16[2];
    unsigned short script_flags; /* 18 */
    char unk20[20];
    unsigned char order[3];     /* 40 */
    char unk43[41];
    TASK *floor_task;           /* 84 */
    TASK *side_task;            /* 88 */
    TASK *controls[3];          /* 92 */
    TASK *tasks[3];             /* 104 */
    char unk116[36];
    TASK *helpers[6];           /* 152 */
    TASK *bullet_controls[8];   /* 176: the partners' tasks */
    TASK *bullets[8];           /* 208 */
    char afterimages[12];
    MEMBER team[3];             /* 252 */
    char unk348[156];
} PLAYER;
extern PLAYER g_teams[4];

/* a box of a fighter (10 bytes, from its byte 788 on) */
typedef struct {
    short x;                    /* 0 */
    short y;                    /* 2 */
    unsigned char lvl;          /* 4 */
    unsigned char b5;           /* 5 */
    unsigned char b6;           /* 6 */
    unsigned char w;            /* 7: half width */
    unsigned char h;            /* 8: half height */
    char unk9;
} BOX;

/* what a contact gives one of the two fighters (16 bytes) */
typedef struct {
    unsigned char b0;           /* 0 */
    unsigned char b1;           /* 1 */
    unsigned char b2;           /* 2 */
    unsigned char b3;           /* 3 */
    long l4;                    /* 4 */
    FTR *p8;                    /* 8 */
    unsigned char b12;          /* 12 */
    unsigned char b13;          /* 13 */
    char unk14[2];
} HALF;

/* the boxes of a fighter, kept from its byte 788 on (they run past the fighter's own fields) */
typedef struct {
    BOX box[7];                 /* 0 */
    char unk70[2];
    HALF h72;                   /* 72 */
    HALF h88;                   /* 88 */
    short w104;                 /* 104: where the bodies meet, x */
    short w106;                 /* 106: and y */
    unsigned char b108;         /* 108 */
    unsigned char b109;         /* 109 */
    char unk110[24];
    short w134;                 /* 134 */
    short w136;                 /* 136 */
    unsigned char b138;         /* 138 */
    unsigned char b139;         /* 139 */
    unsigned char b140;         /* 140 */
    unsigned char b141;         /* 141 */
    char unk142[2];
    unsigned short w144;        /* 144 */
    unsigned char b146;         /* 146 */
} HBOX;

/* a fighter's motion, as far as this file reads it */
typedef struct {
    char unk0[8];
    unsigned long l8;           /* 8 */
} MOT;

/* the fighters to test this frame */
typedef struct {
    FTR *p;
    unsigned long id;
} HENTRY;
typedef struct {
    short x;
    short y;
} SXY;

extern void (*g_8C12C214[4])(FTR *p);
extern void (*g_8C12C224[4])(FTR *p);
FTR *fighter_of(unsigned long id);
void attack_boxes_frame(void);
void body_boxes_frame(void);
void pushes_frame(void);

/* the file's variables, in the order they have in RAM (8C35A79C-8C35AB34) */
HENTRY g_box_list[64];
unsigned short g_box_list_count;
/* the two fighters' centres and half sizes, as the overlap test sees them */
short g_8C35A99E;
FTR *g_box_fighter1;
FTR *g_box_fighter2;
FTR *g_pair_fighter1;
long g_pair_id1;
unsigned char g_8C35A9B0[1];            /* nothing refers to it */
unsigned char g_8C35A9B1;
short g_pair_chr1;
float g_pair_scale_x1;
float g_pair_scale_y1;
HBOX *g_pair_boxes1;
SXY *g_pair_place1;                        /* where the fighter is */
short g_pair_left1;
short g_pair_top1;
short g_8C35A9C8;
short g_8C35A9CA;
short g_pair_right1;
short g_pair_bottom1;
float g_8C35A9D0;
float g_8C35A9D4;
FTR *g_pair_fighter2;
long g_pair_id2;
unsigned char g_8C35A9E0[1];            /* nothing refers to it */
unsigned char g_pair_flips2;
short g_pair_chr2;
float g_pair_scale_x2;
float g_pair_scale_y2;
HBOX *g_pair_boxes2;
SXY *g_pair_place2;                        /* where the fighter is */
short g_8C35A9F4;
short g_8C35A9F6;
short g_8C35A9F8;
short g_8C35A9FA;
short g_8C35A9FC;
short g_8C35A9FE;
float g_8C35AA00;
float g_8C35AA04;
unsigned char g_pair_guard_value;
unsigned char g_8C35AA09;
short g_8C35AA0A[12][12];
unsigned char g_8C35AB2A[2];            /* nothing refers to it */
char g_fog;
float g_8C35AB30;

void box_list_clear(void)
{
    unsigned short i;

    for (i = 0; i < 64; i++) {
        g_box_list[i].p = 0;
        g_box_list[i].id = 0;
    }
    g_box_list_count = 0;
}

/* puts a fighter in this frame's list */
long box_list_add(FTR *p)
{
    HBOX *h;
    FTR *q;

    q = fighter_of(p->id);
    if (!(q->round_flags & 128)) {
        h = (HBOX *)&p->x788[0];
        if (!(h->w144 & 128)) {
            if (g_box_list_count < 64) {
                g_box_list[g_box_list_count].p = p;
                g_box_list[g_box_list_count].id = p->id;
                g_box_list_count++;
                return 0;
            }
        }
    }
    return -1;
}

void box_hit_flag_clear(HBOX *h)
{
    h->w144 &= ~1;
}

void box_touch_flags_clear(HBOX *h)
{
    h->w144 &= ~6;
}

void box_touch_flags_clear2(HBOX *h)
{
    h->w144 &= ~6;
}

/* clears a fighter's throw and its boxes' state */
void fighter_boxes_clear(FTR *p)
{
    long i;
    long j;

    p->b861 = 0;
    p->b863 = 0;
    p->b860 = 0;
    p->b877 = 0;
    p->attack_row = 0;
    p->is_thrown = 0;
    p->w892 = 0;
    p->w894 = 0;
    p->b896 = 0;
    p->b897 = 0;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            p->w898[i][j] = 0;
        }
    }
    p->w922 = 0;
    p->w924 = 0;
    p->b926 = 0;
    p->b927 = 0;
    p->b928 = 0;
    p->b929 = 0;
    p->b930 = 0;
    p->w932 = 0;
    p->w932 = p->w932 | 32;
    p->b934 = 0;
}

void boxes_timers_frame(FTR *p)
{
    HBOX *h;
    MOT *m;

    h = (HBOX *)&p->x788[0];
    m = (MOT *)&p->mot[0];
    if (!h->w134) {
        return;
    }
    if (m->l8 & 0xDB600) {
        return;
    }
    h->w134--;
}

void box_timer_frame(FTR *p)
{
    HBOX *h;
    MOT *m;

    h = (HBOX *)&p->x788[0];
    m = (MOT *)&p->mot[0];
    if (!h->w136) {
        return;
    }
    if (m->l8 & 0xDB600) {
        return;
    }
    h->w136--;
}

void box_state_frame(FTR *p)
{
    unsigned short k;
    HBOX *h;

    if (p->l624 & 32) {
        h = (HBOX *)&p->x788[0];
        k = ((h->b138 & 192) >> 6) & 3;
        g_8C12C214[k](p);
    }
}

void box_state_keep(FTR *p)
{
    HBOX *h;
    MOT *m;

    h = (HBOX *)&p->x788[0];
    m = (MOT *)&p->mot[0];
}

void box_state_new(FTR *p)
{
    HBOX *h;

    h = (HBOX *)&p->x788[0];
    h->w144 &= ~6;
}

void box_state_done(FTR *p)
{
    HBOX *h;

    h = (HBOX *)&p->x788[0];
    h->w144 |= 4;
}

void box_state_again(FTR *p)
{
    HBOX *h;

    h = (HBOX *)&p->x788[0];
    h->w144 |= 4;
    h->w144 &= ~2;
}

void box_state2_frame(FTR *p)
{
    unsigned short k;
    HBOX *h;

    if (p->l624 & 32) {
        h = (HBOX *)&p->x788[0];
        k = ((h->b141 & 12) >> 2) & 3;
        g_8C12C224[k](p);
    }
}

void box_state2_keep(FTR *p)
{
    HBOX *h;
    MOT *m;

    h = (HBOX *)&p->x788[0];
    m = (MOT *)&p->mot[0];
}

void box_state2_new(FTR *p)
{
    HBOX *h;

    h = (HBOX *)&p->x788[0];
    h->w144 &= ~0x300;
}

void box_state2_done(FTR *p)
{
    HBOX *h;

    h = (HBOX *)&p->x788[0];
    h->w144 |= 512;
}

void box_state2_again(FTR *p)
{
    HBOX *h;

    h = (HBOX *)&p->x788[0];
    h->w144 |= 512;
    h->w144 &= ~256;
}

void boxes_frame(TASK *t)
{
    attack_boxes_frame();
    body_boxes_frame();
    pushes_frame();
}

/* the tests of who a box may touch */
long target_not_down(FTR *a, FTR *b)
{
    if ((!b->b852 || b->b852 == 1) && !(b->fl[2] & 24)) {
        return 1;
    }
    return 0;
}

long target_kind0(FTR *a, FTR *b)
{
    if (!b->b852) {
        return target_not_down(a, b);
    }
    return 0;
}

long target_kind1(FTR *a, FTR *b)
{
    if (b->b852 == 1) {
        return target_not_down(a, b);
    }
    return 0;
}

long target_kind2(FTR *a, FTR *b)
{
    if (b->b852 == 2) {
        return 1;
    }
    return 0;
}

long target_any(FTR *a, FTR *b)
{
    return 1;
}

long target_down(FTR *a, FTR *b)
{
    if (b->fl[2] & 24) {
        return 1;
    }
    return 0;
}

/* a contact between two boxes, as kept for each side */
typedef struct {
    unsigned char on;           /* 0 */
    unsigned char pri;          /* 1 */
    char unk2[2];
    HALF h4;                    /* 4: for the one hit */
    HALF h20;                   /* 20: for the one that hits */
    unsigned char b36;          /* 36 */
    unsigned char b37;          /* 37 */
    unsigned char b38;          /* 38 */
    unsigned char b39;          /* 39 */
} CONTACT;

/* the two fighters being tested, as kept for the box tests (48 bytes each) */
typedef struct {
    long l0;                    /* 0 */
    char b4;
    unsigned char b5;           /* 5 */
    char unk6[2];
    float f8;                   /* 8 */
    float f12;                  /* 12 */
    HBOX *h;                    /* 16 */
    FTR *p;                     /* 20 */
    char unk24[24];
} HSIDE;

extern long (*g_8C12C234[6])(FTR *a, FTR *b);
char *character_throws(short chr, long a);

/* box n of fighter a against fighter b: 1 when it touches, with the contact filled in */
long box_touches(FTR *a, FTR *b, CONTACT *c, unsigned char n)
{
    long k;
    char x;
    unsigned char lvl;
    unsigned char v;
    unsigned char u;
    unsigned char w;
    char *tab;

    lvl = ((BOX *)&a->x788[0])[n].lvl;
    if (!(b->id & 768)) {
        return 0;
    }
    if (!lvl || lvl > 16) {
        return 0;
    }
    if ((lvl = lvl - 1) >= 16) {
        return 0;
    }
    tab = character_throws(a->chr, 3);
    v = tab[lvl];
    u = (v - 1) % 4;
    v = (v - 1) / 4;
    if (c->on && u < c->pri) {
        return 0;
    }
    if (v != 5) {
        for (k = 3; k >= 0; k--) {
            if ((b->b643 & (1 << k)) && u == k) {
                return 0;
            }
        }
    }
    if (!g_8C12C234[v](a, b)) {
        return 0;
    }
    c->on = 1;
    c->pri = u;
    c->b36 = (b->id & 12) >> 2;
    c->b37 = (b->id & 48) >> 4;
    c->b38 = (a->id & 12) >> 2;
    c->b39 = (a->id & 48) >> 4;
    u = ((BOX *)&a->x788[0])[n].b6;
    w = ((BOX *)&a->x788[0])[n].b5;
    if (a->flips & 2) {
        w |= 64;
    } else {
        w &= 191;
    }
    c->h20.b0 = 2;
    c->h20.b2 = w;
    c->h20.b1 = lvl;
    c->h20.b3 = u;
    c->h20.l4 = g_pair_id1;
    c->h20.p8 = a;
    c->h20.b12 = lvl;
    c->h20.b13 = w;
    c->h4.b0 = 2;
    c->h4.b2 = w;
    c->h4.b1 = lvl;
    c->h4.b3 = u;
    c->h4.l4 = g_pair_id2;
    c->h4.p8 = b;
    c->h4.b12 = lvl;
    c->h4.b13 = w;
    return 1;
}

/* two contacts between the same fighters: the stronger one stays */
long contacts_keep_stronger(CONTACT *a, CONTACT *b, CONTACT *c)
{
    if (a->b36 == b->b38 && a->b37 == b->b39) {
        if (a->pri > b->pri) {
            a->on = 0;
            return 1;
        } else if (a->pri < b->pri) {
            b->on = 0;
            return 0;
        } else if (a->pri == b->pri) {
            a->on = 0;
            b->on = 0;
            return 1;
        }
    } else {
        c->on = 0;
        return 0;
    }
    return 0;
}

short boxes_overlap(BOX *a, BOX *b, short k);

/* the frame's box tests: every fighter's attack boxes against the others', then the
 * contacts kept are handed to the two fighters */
void attack_boxes_frame(void)
{
    long i;
    long j;
    CONTACT c[2][3];
    CONTACT *cc;
    FTR *a;
    FTR *b;
    HALF *pa;
    HALF *pb;
    unsigned char s2;
    unsigned char m2;
    unsigned char s1;
    unsigned char m1;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            c[i][j].on = 0;
            c[i][j].b38 = 0;
            c[i][j].b39 = 0;
        }
    }
    for (i = 0; i < g_box_list_count; i++) {
        b = g_box_list[i].p;
        s1 = (b->id & 12) >> 2;
        m1 = (b->id & 48) >> 4;
        g_pair_boxes2 = (HBOX *)b->x788;
    l1:                         /* labels: SHC forgets what its registers hold */
        g_pair_place2 = (SXY *)&b->x;
        g_pair_flips2 = b->flips;
        g_pair_scale_x2 = b->scale_x;
        g_pair_scale_y2 = b->scale_y;
        for (j = 0; j < g_box_list_count; j++) {
            a = g_box_list[j].p;
            s2 = (a->id & 12) >> 2;
            if (s2 != s1) {
                m2 = (a->id & 48) >> 4;
                g_pair_boxes1 = (HBOX *)a->x788;
            l2:
                g_pair_place1 = (SXY *)&a->x;
                g_8C35A9B1 = a->flips;
                g_pair_scale_x1 = a->scale_x;
                g_pair_scale_y1 = a->scale_y;
                if (g_pair_boxes1->b139 & g_pair_boxes1->b138 & 16) {
                    if (!boxes_overlap(&((BOX *)&a->x788[0])[4], &((BOX *)&b->x788[0])[6], g_pair_boxes2->w136)) {
                        box_touches(a, b, &c[s1][m1], 4);
                    }
                }
                if (g_pair_boxes1->b139 & g_pair_boxes1->b138 & 32) {
                    if (!boxes_overlap(&((BOX *)&a->x788[0])[5], &((BOX *)&b->x788[0])[6], g_pair_boxes2->w136)) {
                        box_touches(a, b, &c[s1][m1], 5);
                    }
                }
            }
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            if (c[i][j].on) {
                cc = &c[c[i][j].b38][c[i][j].b39];
                if (cc->on) {
                    if (contacts_keep_stronger(&c[i][j], cc, &c[cc->b38][cc->b39])) {
                        break;
                    }
                }
                a = g_teams[i].tasks[j]->work;
                b = g_teams[c[i][j].b38].tasks[c[i][j].b39]->work;
                pa = &c[i][j].h4;
                pb = &c[i][j].h20;
                a->is_thrown = pb->b0;
                a->b877 = pb->b1;
                a->b878 = pb->b2;
                a->attack_row = pb->b3;
                a->l880 = pb->l4;
                a->thrown_by = b;
                a->b888 = pb->b12;
                a->b889 = pb->b13;
                b->b860 = pa->b0;
                b->b861 = pa->b1;
                b->b862 = pa->b2;
                b->b863 = pa->b3;
                b->l864 = pa->l4;
                b->throws_who = a;
                b->throw_row = pa->b12;
                b->b873 = pa->b13;
                g_box_list_count = 0;
            }
        }
    }
}

extern long (*g_box_pairs_first[])(unsigned char a, unsigned char b, unsigned char c);
extern unsigned char g_box_kinds[256];
short pair_set_first(void);
short pair_set_second(void);
short second_is_touching(void);
short bodies_push(BOX *a, BOX *b);
void body_contacts_swap(void);
short body_boxes_pair(void);
short box_against_box(unsigned short i, unsigned short j);
short box_pair_first(unsigned char a, unsigned char b, unsigned char c);
short box_pair_second(unsigned char a, unsigned char b, unsigned char c);

/* the frame's body tests: every pair of fighters of different sides */
void body_boxes_frame(void)
{
    short r1;
    short r2;
    short r3;
    unsigned short i;
    unsigned short j;
    short n;
    short m;

    i = 0;
    j = 0;
    if (g_box_list_count) {
        for (n = g_box_list_count; n > 0; n--) {
            g_pair_fighter1 = g_box_list[i].p;
            g_pair_id1 = g_box_list[i].id;
            i++;
            r1 = pair_set_first();
            if (r1 != -1) {
                for (m = g_box_list_count; m > 0; m--) {
                    g_pair_fighter2 = g_box_list[j].p;
                    g_pair_id2 = g_box_list[j].id;
                    j++;
                    r2 = pair_set_second();
                    if (r2 != -1) {
                        if ((g_pair_id1 & 12) != (g_pair_id2 & 12)) {
                            r3 = body_boxes_pair();
                            if (r3 == -1) {
                                break;
                            }
                        }
                    }
                }
                j = 0;
            }
        }
        g_box_list_count = 0;
    }
    body_contacts_swap();
}

/* the body boxes of the two fighters against each other */
short body_boxes_pair(void)
{
    short r;
    short s;
    unsigned short i;
    unsigned short j;
    unsigned char k;
    unsigned char l;

    k = g_pair_boxes1->b139 & g_pair_boxes1->b138;
    l = g_pair_boxes2->b139 & g_pair_boxes2->b138;
    for (i = 0; i < 4; i++) {
        if ((1 << i) & k) {
            if (g_pair_boxes1->w144 & 3) {
                return -1;
            }
            for (j = 0; j < 4; j++) {
                if ((1 << j) & l) {
                    r = second_is_touching();
                    if (r != -1) {
                        s = box_against_box(i, j);
                        if (s != -1) {
                        }
                    }
                }
            }
        }
    }
    return 0;
}

/* box i of the first fighter against box j of the second */
short box_against_box(unsigned short i, unsigned short j)
{
    short r;
    BOX *pa;
    BOX *pb;
    unsigned char la;
    unsigned char t;
    unsigned char lb;

    pa = &g_pair_boxes1->box[i];
    la = pa->lvl;
    pb = &g_pair_boxes2->box[j];
    lb = pb->lvl;
    t = g_box_kinds[la];
    r = box_pair_first(t, la, pa->b6);
    if (r == -1) {
        return -1;
    }
    r = box_pair_second(t, la, lb);
    if (r == -1) {
        return -1;
    }
    bodies_push(pa, pb);
    return -1;
}

short box_pair_first(unsigned char a, unsigned char b, unsigned char c)
{
    short r;

    return r = g_box_pairs_first[a](a, b, c);
}

extern long (*g_box_pairs[])(unsigned char a, unsigned char b, unsigned char c);
unsigned char guard_value_of(unsigned char c);

long box_pair_none(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_guard_value(unsigned char a, unsigned char b, unsigned char c)
{
    g_pair_guard_value = guard_value_of(c);
    return 0;
}

long box_pair_zero(unsigned char a, unsigned char b, unsigned char c)
{
    return 0;
}

long box_pair_by_throw(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char k;
    unsigned char v;
    unsigned short idx;
    short r;
    char *tab;

    k = b + 144;
    tab = character_throws(g_pair_chr1, 2);
    v = tab[k];
    v = v + 128;
    idx = g_box_kinds[v];
    r = g_box_pairs_first[idx](idx, b, c);
    return r;
}

short box_pair_second(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned short idx;
    short r;

    idx = g_box_kinds[c];
    r = g_box_pairs[idx](a, b, c);
    return r;
}

long box_pair_none2(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_001(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;

    v = b;
    v = v - 15;
    if (v > 12 && !(g_pair_boxes1->b140 & 16)) {
        return 0;
    }
    return -1;
}

long box_pair_002(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;

    v = b;
    v = v - 15;
    if (v > 12 && !(g_pair_boxes1->b140 & 8)) {
        return 0;
    }
    return -1;
}

long box_pair_003(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;

    v = b;
    v = v - 15;
    if (v > 12 && !(g_pair_boxes1->b140 & 4)) {
        return 0;
    }
    return -1;
}

long box_pair_004(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;

    v = b;
    v = v - 15;
    if (v > 12 && !(g_pair_boxes1->b140 & 2)) {
        return 0;
    }
    return -1;
}

long box_pair_005(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;

    v = b;
    v = v - 15;
    if (v > 12 && !(g_pair_boxes1->b140 & 1)) {
        return 0;
    }
    return -1;
}

long box_pair_007(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;

    v = b;
    if (v == 111) {
        return 0;
    }
    return -1;
}

long box_pair_006(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;

    v = b;
    v = v - 15;
    if (v > 12) {
        return 0;
    }
    return -1;
}

long box_pair_009(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char k;
    unsigned char v;
    unsigned short idx;
    short r;
    char *tab;

    k = c + 144;
    tab = character_throws(g_pair_chr2, 2);
    v = tab[k];
    v = v + 128;
    idx = g_box_kinds[v];
    r = g_box_pairs[idx](a, b, c);
    return r;
}

long box_pair_011(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;

    v = b;
    v = v - 15;
    if (v < 13 && (g_pair_id2 & 0x600C00)) {
        return 0;
    }
    return -1;
}

long box_pair_012(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;

    v = b;
    v = v - 15;
    if (v < 13) {
        return 0;
    }
    return -1;
}

long box_pair_014(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;

    v = b;
    v = v - 15;
    if (v < 13) {
        return 0;
    }
    return -1;
}

/* the pairs of kinds of boxes that never touch */
long box_pair_019(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_020(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_021(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_022(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_023(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_024(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_025(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_026(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_027(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_028(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_029(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_030(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_031(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_unused1(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_033(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_034(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_035(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_036(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_037(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_038(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_032(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_040(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_041(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_042(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_043(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_044(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_045(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_046(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_047(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_048(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_049(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_050(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_051(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_052(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_unused2(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_054(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_055(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_056(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_057(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_058(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_059(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_053(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_061(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_062(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_063(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_064(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_065(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_066(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_067(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_068(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_069(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_070(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_071(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_072(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_073(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_unused3(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_075(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_076(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_077(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_078(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_079(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_080(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long box_pair_074(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

unsigned char motion_state_flags(long ch, unsigned char a, short b);

/* the kinds of boxes that touch only in some states */
long box_pair_082(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;
    char ok;

    ok = 0;
    v = b;
    if (g_pair_id1 & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if (!(g_box_fighter1->fl[1] & 8192)) {
            if (!(g_pair_boxes1->b140 & 128)) {
                k = motion_state_flags(g_box_fighter1->chr, g_box_fighter1->form, g_box_fighter1->action);
                switch (k & 240) {
                case 32:
                    ok = 1;
                    break;
                default:
                    break;
                }
                if (ok) {
                    return 0;
                }
            }
        }
    }
    return -1;
}

long box_pair_083(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;
    char ok;

    ok = 0;
    v = b;
    if (g_pair_id1 & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if (!(g_box_fighter1->fl[1] & 8192)) {
            if (g_pair_boxes1->b140 & 128) {
                k = motion_state_flags(g_box_fighter1->chr, g_box_fighter1->form, g_box_fighter1->action);
                switch (k & 240) {
                case 32:
                    ok = 1;
                    break;
                default:
                    break;
                }
                if (ok) {
                    return 0;
                }
            }
        }
    }
    return -1;
}

long box_pair_084(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;
    char ok;

    ok = 0;
    v = b;
    if (g_pair_id1 & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if (!(g_box_fighter1->fl[1] & 8192)) {
            k = motion_state_flags(g_box_fighter1->chr, g_box_fighter1->form, g_box_fighter1->action);
            switch (k & 240) {
            case 32:
                ok = 1;
                break;
            default:
                break;
            }
            if (ok) {
                return 0;
            }
        }
    }
    return -1;
}

long box_pair_085(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;
    char ok;

    ok = 0;
    v = b;
    if (g_pair_id1 & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if (g_box_fighter1->fl[1] & 8192) {
            return 0;
        }
        if (!(g_pair_boxes1->b140 & 128)) {
            k = motion_state_flags(g_box_fighter1->chr, g_box_fighter1->form, g_box_fighter1->action);
            switch (k & 240) {
            case 48:
            case 64:
            case 80:
            case 96:
                ok = 1;
                break;
            default:
                break;
            }
            if (ok) {
                return 0;
            }
        }
    }
    return -1;
}

long box_pair_086(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;
    char ok;

    ok = 0;
    v = b;
    if (g_pair_id1 & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if (!(g_box_fighter1->fl[1] & 8192)) {
            if (g_pair_boxes1->b140 & 128) {
                k = motion_state_flags(g_box_fighter1->chr, g_box_fighter1->form, g_box_fighter1->action);
                switch (k & 240) {
                case 48:
                case 64:
                case 80:
                case 96:
                    ok = 1;
                    break;
                default:
                    break;
                }
                if (ok) {
                    return 0;
                }
            }
        }
    }
    return -1;
}

long box_pair_087(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;
    char ok;

    ok = 0;
    v = b;
    if (g_pair_id1 & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if (!(g_box_fighter1->fl[1] & 8192)) {
            return 0;
        }
        k = motion_state_flags(g_box_fighter1->chr, g_box_fighter1->form, g_box_fighter1->action);
        switch (k & 240) {
        case 48:
        case 64:
        case 80:
        case 96:
            ok = 1;
            break;
        default:
            break;
        }
        if (ok) {
            return 0;
        }
    }
    return -1;
}

long box_pair_088(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;

    v = b;
    if (g_pair_id1 & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        return 0;
    }
    return -1;
}

long box_pair_089(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;

    v = b;
    if (g_pair_id1 & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if (!(g_pair_guard_value & 4) && !(g_box_fighter1->fl[1] & 8192) && !(g_pair_boxes1->b140 & 128)) {
            k = motion_state_flags(g_box_fighter1->chr, g_box_fighter1->form, g_box_fighter1->action);
            k = k & 240;
            if (k & 32) {
                return 0;
            }
        }
    }
    return -1;
}

long box_pair_090(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;

    v = b;
    if (g_pair_id1 & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if (!(g_pair_guard_value & 4) && !(g_box_fighter1->fl[1] & 8192) && !(g_pair_boxes1->b140 & 128)) {
            k = motion_state_flags(g_box_fighter1->chr, g_box_fighter1->form, g_box_fighter1->action);
            k = k & 240;
            if (k & 32) {
                return 0;
            }
        }
    }
    return -1;
}

long box_pair_091(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;

    v = b;
    if (g_pair_id1 & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if (!(g_pair_guard_value & 4) && !(g_box_fighter1->fl[1] & 8192)) {
            k = motion_state_flags(g_box_fighter1->chr, g_box_fighter1->form, g_box_fighter1->action);
            k = k & 240;
            if (k & 32) {
                return 0;
            }
        }
    }
    return -1;
}

long box_pair_092(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;

    v = b;
    if (g_pair_id1 & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if (!(g_pair_guard_value & 4)) {
            if (!(g_box_fighter1->fl[1] & 8192)) {
                return 0;
            }
            if (!(g_pair_boxes1->b140 & 128)) {
                k = motion_state_flags(g_box_fighter1->chr, g_box_fighter1->form, g_box_fighter1->action);
                k = k & 240;
                if (k & 112) {
                    return 0;
                }
            }
        }
    }
    return -1;
}

long box_pair_093(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;

    v = b;
    if (g_pair_id1 & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if (!(g_pair_guard_value & 4) && !(g_box_fighter1->fl[1] & 8192) && !(g_pair_boxes1->b140 & 128)) {
            k = motion_state_flags(g_box_fighter1->chr, g_box_fighter1->form, g_box_fighter1->action);
            k = k & 240;
            if (k & 112) {
                return 0;
            }
        }
    }
    return -1;
}

long box_pair_094(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;

    v = b;
    if (g_pair_id1 & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if (!(g_pair_guard_value & 4)) {
            if (!(g_box_fighter1->fl[1] & 8192)) {
                return 0;
            }
            k = motion_state_flags(g_box_fighter1->chr, g_box_fighter1->form, g_box_fighter1->action);
            k = k & 240;
            if (k & 112) {
                return 0;
            }
        }
    }
    return -1;
}

long box_pair_095(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;

    v = b;
    if (g_pair_id1 & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13 && !(g_pair_guard_value & 4)) {
        return 0;
    }
    return -1;
}

long box_pair_096(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;

    v = b;
    if (g_pair_id1 & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if ((g_pair_guard_value & 4) && !(g_box_fighter1->fl[1] & 8192) && !(g_pair_boxes1->b140 & 128)) {
            k = motion_state_flags(g_box_fighter1->chr, g_box_fighter1->form, g_box_fighter1->action);
            k = k & 240;
            if (k & 32) {
                return 0;
            }
        }
    }
    return -1;
}

long box_pair_097(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;

    v = b;
    if (g_pair_id1 & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if ((g_pair_guard_value & 4) && !(g_box_fighter1->fl[1] & 8192) && !(g_pair_boxes1->b140 & 128)) {
            k = motion_state_flags(g_box_fighter1->chr, g_box_fighter1->form, g_box_fighter1->action);
            k = k & 240;
            if (k & 32) {
                return 0;
            }
        }
    }
    return -1;
}

long box_pair_098(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;

    v = b;
    if (g_pair_id1 & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if ((g_pair_guard_value & 4) && !(g_box_fighter1->fl[1] & 8192)) {
            k = motion_state_flags(g_box_fighter1->chr, g_box_fighter1->form, g_box_fighter1->action);
            k = k & 240;
            if (k & 32) {
                return 0;
            }
        }
    }
    return -1;
}

long box_pair_099(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;

    v = b;
    if (g_pair_id1 & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if (g_pair_guard_value & 4) {
            if (!(g_box_fighter1->fl[1] & 8192)) {
                return 0;
            }
            if (!(g_pair_boxes1->b140 & 128)) {
                k = motion_state_flags(g_box_fighter1->chr, g_box_fighter1->form, g_box_fighter1->action);
                k = k & 240;
                if (k & 112) {
                    return 0;
                }
            }
        }
    }
    return -1;
}

long box_pair_100(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;

    v = b;
    if (g_pair_id1 & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if ((g_pair_guard_value & 4) && !(g_box_fighter1->fl[1] & 8192) && !(g_pair_boxes1->b140 & 128)) {
            k = motion_state_flags(g_box_fighter1->chr, g_box_fighter1->form, g_box_fighter1->action);
            k = k & 240;
            if (k & 112) {
                return 0;
            }
        }
    }
    return -1;
}

long box_pair_101(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;

    v = b;
    if (g_pair_id1 & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if (g_pair_guard_value & 4) {
            if (!(g_box_fighter1->fl[1] & 8192)) {
                return 0;
            }
            k = motion_state_flags(g_box_fighter1->chr, g_box_fighter1->form, g_box_fighter1->action);
            k = k & 240;
            if (k & 112) {
                return 0;
            }
        }
    }
    return -1;
}

long box_pair_102(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;

    v = b;
    if (g_pair_id1 & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13 && (g_pair_guard_value & 4)) {
        return 0;
    }
    return -1;
}

extern short (*g_body_pairs[])(BOX *a, BOX *b);
void bodies_touch(BOX *a, BOX *b);
void bodies_meet_at(void);
void guard_value_first(HALF *p);

/* a body box of the first fighter against one of the second: who pushes whom */
short bodies_push(BOX *a, BOX *b)
{
    short r1;
    short r2;
    unsigned char la;
    unsigned char lb;
    unsigned short wa;
    unsigned short wb;
    HALF *p;

    p = &g_pair_boxes2->h88;
    r1 = boxes_overlap(a, b, g_pair_boxes2->w134);
    if (r1 == -1) {
        return -1;
    }
    la = a->lvl;
    wa = la;
    lb = b->lvl;
    wb = lb;
    wa = wa - 15;
    wb = wb - 15;
    if (wa < 13 && wb < 13) {
        r2 = g_body_pairs[wb](a, b);
        if (r2 < 0) {
            return -1;
        }
        bodies_touch(a, b);
        if (g_pair_id1 & 0x600C00) {
            if (!(g_pair_id2 & 0x600C00) && g_pair_boxes2->h88.b1 < 32) {
                g_pair_boxes2->h88.b0 = 0;
                g_pair_boxes2->h88.b1 = 0;
                g_pair_boxes2->h88.b3 = 0;
            }
            if (wa >= 9) {
                if (g_pair_boxes1->w144 & 4) {
                    g_pair_boxes1->w144 |= 2;
                }
            } else if (wb < 9) {
            }
        } else {
            if (g_pair_boxes1->w144 & 4) {
                g_pair_boxes1->w144 |= 2;
            }
        }
        return -1;
    }
    if (g_pair_id2 & 0x600C00) {
        bodies_touch(a, b);
        if (g_pair_boxes1->w144 & 4) {
            g_pair_boxes1->w144 = g_pair_boxes1->w144 | 2;
        }
        if (g_pair_id2 & 768) {
            bodies_meet_at();
            guard_value_first(p);
        }
        return -1;
    } else {
        bodies_touch(a, b);
        if (g_pair_boxes1->w144 & 4) {
            g_pair_boxes1->w144 = g_pair_boxes1->w144 | 2;
        }
        if (g_pair_id2 & 768) {
            bodies_meet_at();
            guard_value_first(p);
        }
        return -1;
    }
}

extern unsigned char g_8C12C5B8[8];
long body_against_body(BOX *a, BOX *b);
long body_against_wall(BOX *a, BOX *b);

long body_pair_00(BOX *a, BOX *b)
{
    return body_against_body(a, b);
}

long body_pair_01(BOX *a, BOX *b)
{
    return body_against_body(a, b);
}

long body_pair_02(BOX *a, BOX *b)
{
    return body_against_body(a, b);
}

long body_pair_03(BOX *a, BOX *b)
{
    return body_against_body(a, b);
}

long body_pair_04(BOX *a, BOX *b)
{
    return body_against_body(a, b);
}

long body_pair_05(BOX *a, BOX *b)
{
    return body_against_body(a, b);
}

long body_pair_06(BOX *a, BOX *b)
{
    return body_against_body(a, b);
}

long body_pair_07(BOX *a, BOX *b)
{
    return body_against_body(a, b);
}

long body_pair_08(BOX *a, BOX *b)
{
    return body_against_body(a, b);
}

long wall_pair_09(BOX *a, BOX *b)
{
    return body_against_wall(a, b);
}

long wall_pair_10(BOX *a, BOX *b)
{
    return body_against_wall(a, b);
}

long wall_pair_11(BOX *a, BOX *b)
{
    return body_against_wall(a, b);
}

long wall_pair_12(BOX *a, BOX *b)
{
    return body_against_wall(a, b);
}

/* body box against body box: the second may be pushed */
long body_against_body(BOX *a, BOX *b)
{
    unsigned char la;
    unsigned short wa;
    unsigned char lb;
    unsigned short wb;

    la = a->lvl;
    wa = la;
    lb = b->lvl;
    wb = lb;
    wa = wa - 15;
    wb = wb - 15;
    if (wa > 8) {
        return -1;
    }
    g_box_fighter1->fl[2] &= ~0x02000000;
    wa = wa & 15;
    wb = wb & 15;
    if (g_8C12C5B8[wa] < g_8C12C5B8[wb]) {
        return -1;
    }
    if (wa == 8 && wb == 8) {
        return -1;
    }
    if (!(g_pair_id1 & 0x600C00)) {
        if (g_pair_id2 & 0x600C00) {
            g_box_fighter1->fl[2] |= 0x02000000;
        }
        if (!(g_pair_id2 & 0x600C00)) {
            return -1;
        }
    }
    return 0;
}

long body_against_wall(BOX *a, BOX *b)
{
    unsigned char la;
    unsigned short wa;
    unsigned char lb;
    unsigned short wb;

    la = a->lvl;
    wa = la;
    lb = b->lvl;
    wb = lb;
    wa = wa - 15;
    wb = wb - 24;
    if (wa > 3) {
        return -1;
    }
    if (g_pair_id2 & 0x108300) {
        return -1;
    }
    if (g_8C12C5B8[wa] > wb) {
        return -1;
    }
    return 0;
}

/* two body boxes touch: each fighter keeps who it touched */
void bodies_touch(BOX *a, BOX *b)
{
    HALF *pa72;
    HALF *pa88;
    HALF *pb72;
    HALF *pb88;

    if (g_pair_fighter1->flips & 2) {
        a->b5 |= 64;
    } else {
        a->b5 &= 191;
    }
    if (g_pair_fighter2->flips & 2) {
        b->b5 |= 64;
    } else {
        b->b5 &= 191;
    }
    pa72 = &g_pair_boxes1->h72;
    pa88 = &g_pair_boxes1->h88;
    pb72 = &g_pair_boxes2->h72;
    pb88 = &g_pair_boxes2->h88;
    pb88->b0 = 1;
    pb88->b1 = a->lvl;
    pb88->b2 = a->b5;
    pb88->b3 = a->b6;
    pb88->l4 = g_pair_id1;
    pb88->p8 = g_pair_fighter1;
    pb88->b12 = b->lvl;
    pb88->b13 = b->b5;
    if (!(pa72->b0 & 1)) {
        pa72->b0 = 1;
        pa72->b1 = b->lvl;
        pa72->b2 = b->b5;
        pa72->b3 = b->b6;
        pa72->l4 = g_pair_id2;
        pa72->p8 = g_pair_fighter2;
        pa72->b12 = a->lvl;
        pa72->b13 = a->b5;
    }
    g_pair_boxes1->w144 = g_pair_boxes1->w144 | 1;
}

/* do box a of the first fighter and box b of the second overlap? */
short boxes_overlap(BOX *a, BOX *b, short n)
{
    short dx;
    short sx;
    short dy;
    short sy;

    if (n > 0) {
        return -1;
    }
    g_8C35A9F4 = g_pair_place2->x;
    g_8C35A9F8 = b->x;
    if (!(g_pair_flips2 & 2)) {
        g_8C35A9F8 = -g_8C35A9F8;
    }
    g_8C35AA00 = g_8C35A9F8 * g_pair_scale_x2;
    g_8C35A9F4 = (short)g_8C35AA00 + g_8C35A9F4;
    g_pair_left1 = g_pair_place1->x;
    g_8C35A9C8 = a->x;
    if (!(g_8C35A9B1 & 2)) {
        g_8C35A9C8 = -g_8C35A9C8;
    }
    g_8C35A9D0 = g_8C35A9C8 * g_pair_scale_x1;
    g_pair_left1 = (short)g_8C35A9D0 + g_pair_left1;
    dx = fabsf(g_8C35A9F4 - g_pair_left1);
    if (dx < 0) {
        dx = -dx;
    }
    g_8C35A9FC = b->w;
    g_8C35AA00 = g_8C35A9FC * g_pair_scale_x2;
    g_8C35A9FC = g_8C35AA00;
    g_pair_right1 = a->w;
    g_8C35A9D0 = g_pair_right1 * g_pair_scale_x1;
    g_pair_right1 = g_8C35A9D0;
    sx = g_8C35A9FC + g_pair_right1;
    if (sx <= dx) {
        return -1;
    }
    g_8C35A99E = sx - dx;
    g_8C35A9F6 = g_pair_place2->y;
    g_8C35A9FA = b->y;
    if (!(g_pair_flips2 & 1)) {
        g_8C35A9FA = -g_8C35A9FA;
    }
    g_8C35AA04 = g_8C35A9FA * g_pair_scale_y2;
    g_8C35A9F6 = (short)g_8C35AA04 + g_8C35A9F6;
    g_pair_top1 = g_pair_place1->y;
    g_8C35A9CA = a->y;
    if (!(g_8C35A9B1 & 1)) {
        g_8C35A9CA = -g_8C35A9CA;
    }
    g_8C35A9D4 = g_8C35A9CA * g_pair_scale_y1;
    g_pair_top1 = (short)g_8C35A9D4 + g_pair_top1;
    dy = g_8C35A9F6 - g_pair_top1;
    if (dy < 0) {
        dy = -dy;
    }
    g_8C35A9FE = b->h;
    g_8C35AA04 = g_8C35A9FE * g_pair_scale_y2;
    g_8C35A9FE = g_8C35AA04;
    g_pair_bottom1 = a->h;
    g_8C35A9D4 = g_pair_bottom1 * g_pair_scale_y1;
    g_pair_bottom1 = g_8C35A9D4;
    sy = g_8C35A9FE + g_pair_bottom1;
    if (sy <= dy) {
        return -1;
    }
    return 0;
}

/* where the two bodies meet: the middle of the overlap of the two boxes */
void bodies_meet_at(void)
{
    short l;
    short r;
    short t;
    short b;
    short l2;
    short r2;
    short t2;
    short b2;

    l = g_pair_left1 - g_pair_right1;
    if ((l2 = g_8C35A9F4 - g_8C35A9FC) > l) {
        l = l2;
    }
    r = g_pair_left1 + g_pair_right1;
    if ((r2 = g_8C35A9F4 + g_8C35A9FC) < r) {
        r = r2;
    }
    l = (l + r) >> 1;
    t = g_pair_top1 - g_pair_bottom1;
    if ((t2 = g_8C35A9F6 - g_8C35A9FE) > t) {
        t = t2;
    }
    b = g_pair_top1 + g_pair_bottom1;
    if ((b2 = g_8C35A9F6 + g_8C35A9FE) < b) {
        b = b2;
    }
    t = (t + b) >> 1;
    g_pair_boxes2->b108 = g_pair_flips2;
    g_pair_boxes2->w104 = l;
    g_pair_boxes2->w106 = t;
    g_pair_boxes2->b109 = g_pair_guard_value;
}

unsigned char attack_value(short chr, long a, long b);

void guard_value_first(HALF *p)
{
    g_8C35AA09 = attack_value(g_pair_chr1, p->b3, 0);
}

unsigned char guard_value_of(unsigned char c)
{
    return attack_value(g_pair_chr1, c, 0);
}

/* is the second fighter already touching a body? */
short second_is_touching(void)
{
    HALF *p;

    p = &g_pair_boxes2->h88;
    if (p->b1) {
        return -1;
    }
    PORT_ONLY(return 0;)
}

/* the first fighter of the pair: kept for the box tests; may its body touch? */
short pair_set_first(void)
{
    unsigned char m;

    if (g_pair_id1 & 0x708F00) {
        g_box_fighter1 = g_pair_fighter1;
        g_pair_boxes1 = (HBOX *)&g_box_fighter1->x788[0];
        g_pair_place1 = (SXY *)&g_box_fighter1->x;
        g_8C35A9B1 = g_box_fighter1->flips;
        g_pair_scale_x1 = g_box_fighter1->scale_x;
        g_pair_scale_y1 = g_box_fighter1->scale_y;
        g_pair_chr1 = g_box_fighter1->chr;
        m = g_pair_boxes1->b139 & g_pair_boxes1->b138;
        if (m & 15) {
            return 0;
        }
        return -1;
    } else if (g_pair_id1 & 0xF3000) {
        return -1;
    }
    return -1;
}

/* the second fighter of the pair: kept for the box tests; may its body touch? */
short pair_set_second(void)
{
    unsigned char m;

    if (g_pair_id2 & 0x608F00) {
        g_box_fighter2 = g_pair_fighter2;
        g_pair_boxes2 = (HBOX *)&g_box_fighter2->x788[0];
        g_pair_place2 = (SXY *)&g_box_fighter2->x;
        g_pair_flips2 = g_box_fighter2->flips;
        g_pair_scale_x2 = g_box_fighter2->scale_x;
        g_pair_scale_y2 = g_box_fighter2->scale_y;
        g_pair_chr2 = g_box_fighter2->chr;
        m = g_pair_boxes2->b139 & g_pair_boxes2->b138;
        if (m & 15) {
            return 0;
        }
        return -1;
    } else if (g_pair_id2 & 0x1F3000) {
        return -1;
    }
    return -1;
}

void pushes_clear(void)
{
    long i;
    long j;

    for (i = 0; i < 12; i++) {
        for (j = 0; j < 12; j++) {
            g_8C35AA0A[i][j] = 0;
        }
    }
}

extern TASK *g_team_member_tasks[][126];     /* in the player slots: each member's task */
void push_pair(FTR *a, FTR *b, long i, long k);
short push_way(FTR *a, FTR *b, short d);
void pushes_at_edges(void);

/* the frame's body tests: every fighter on the field against every other one */
void pushes_frame(void)
{
    long i;
    long j;
    long k;
    long l;
    TASK *t1;
    TASK *t2;
    FTR *a;
    FTR *b;

    pushes_clear();
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            t1 = g_team_member_tasks[i][j];
            if (t1) {
                a = t1->work;
                if (!((unsigned short)a->w932 & 56)) {
                    g_pair_boxes1 = (HBOX *)&a->x788[0];
                l1:                     /* a label: SHC forgets what its registers hold */
                    g_pair_place1 = (SXY *)&a->x;
                    g_8C35A9B1 = a->flips;
                    g_pair_scale_x1 = a->scale_x;
                    g_pair_scale_y1 = a->scale_y;
                    for (k = 0; k < 4; k++) {
                        for (l = 0; l < 3; l++) {
                            t2 = g_team_member_tasks[k][l];
                            if (t2) {
                                b = t2->work;
                                if (t1 != t2) {
                                    if (!((unsigned short)b->w932 & 56)) {
                                        g_pair_boxes2 = (HBOX *)&b->x788[0];
                l2:
                                        g_pair_place2 = (SXY *)&b->x;
                                        g_pair_flips2 = b->flips;
                                        g_pair_scale_x2 = b->scale_x;
                                        g_pair_scale_y2 = b->scale_y;
                                        push_pair(a, b, i, k);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    pushes_at_edges();
}

/* two fighters' bodies against each other: how far each is pushed back */
void push_pair(FTR *a, FTR *b, long i, long k)
{
    short r;
    BOX *ba;
    BOX *bb;
    short push;
    long s1;
    long m1;
    long s2;
    long m2;
    long x;
    long y;

    s1 = (a->id & 12) >> 2;
    m1 = (a->id & 48) >> 4;
    s2 = (b->id & 12) >> 2;
    m2 = (b->id & 48) >> 4;
    g_pair_place1 = (SXY *)&a->x;
    ba = &((BOX *)&a->x788[0])[6];
    g_pair_scale_x1 = a->scale_x;
    g_pair_scale_y1 = a->scale_y;
    g_pair_place2 = (SXY *)&b->x;
    bb = &((BOX *)&b->x788[0])[6];
    g_pair_scale_x2 = b->scale_x;
    g_pair_scale_y2 = b->scale_y;
    if (a->w898[s2][m2]) {
        return;
    }
    if (b->w898[s1][m1]) {
        return;
    }
    r = boxes_overlap(ba, bb, 0);
    if (r == -1) {
        return;
    }
    push = push_way(a, b, fabsf(g_8C35A99E));
    a->w898[s2][m2] = push / 2;
    b->w898[s1][m1] = -(push / 2);
    x = s1 * 4 + m1;
    y = s2 * 4 + m2;
    g_8C35AA0A[x][y] = push / 2;
    g_8C35AA0A[y][x] = -(push / 2);
}

/* who is at the stage's edges */
typedef struct {
    unsigned long left;
    unsigned long right;
} ATEDGE;
extern ATEDGE g_at_edges;
extern short g_view_left;
extern short g_view_right;
void push_apply(FTR *a, long i);

/* which way the push between two bodies goes, for the first one */
short push_way(FTR *a, FTR *b, short d)
{
    unsigned char fa;
    unsigned char fb;
    short xa;
    short xb;
    long dir;
    short r;
    FTR *p;
    unsigned long q;

    r = 0;
    if (a->flips & 2) {
        xa = ((BOX *)&a->x788[0])[6].x * a->scale_x + a->x;
    } else {
        xa = a->x - ((BOX *)&a->x788[0])[6].x * a->scale_x;
    }
    if (b->flips & 2) {
        xb = ((BOX *)&b->x788[0])[6].x * b->scale_x + b->x;
    } else {
        xb = b->x - ((BOX *)&b->x788[0])[6].x * b->scale_x;
    }
    if (xa < xb) {
        return -d;
    }
    if (xa > xb) {
        return d;
    }
    fa = a->flips & 2;
    fb = b->flips & 2;
    if (fa ^ fb) {
        if (fa & 2) {
            return -d;
        }
        return d;
    }
    if (!((a->id & 12) >> 2)) {
        p = a;
    } else {
        p = b;
    }
    dir = 2;
    r = d;
    q = g_at_edges.right;
    if (p->x < (g_view_right - g_view_left) / 2) {
        dir = 0;
        r = -d;
        q = g_at_edges.left;
    }
    if ((p->flips ^ dir) & 2) {
        r = -r;
    }
    if (((a->id & 12) >> 2) == ((q & 12) >> 2)) {
        d = r;
    } else {
        d = -r;
    }
    return d;
}

/* the frame's body tests against the stage's edges */
void pushes_at_edges(void)
{
    long i;
    long j;
    TASK *t;
    FTR *a;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            t = g_team_member_tasks[i][j];
            if (t) {
                a = t->work;
                if (!((unsigned short)a->w932 & 56)) {
                    push_apply(a, i);
                }
            }
        }
    }
}

/* the stage's edges */
typedef struct {
    short left;
    short right;
} EDGES;
extern EDGES g_screen_limits_x;

/* a fighter is pushed by the bodies it touches: by the strongest push, kept
 * on the field; if it is pushed both ways, the pushes go back to the others */
void push_apply(FTR *a, long i)
{
    long j;
    long k;
    short v;
    short mx;
    long unused;
    TASK *t;
    FTR *b;
    unsigned char fl;
    long s;
    long m;
    long dx;
    short ox;

    v = 0;
    mx = 0;
    fl = 0;
    s = (a->id & 12) >> 2;
    m = (a->id & 48) >> 4;
    if ((unsigned short)a->w932 & 64) {
        fl |= 3;
    } else {
        for (j = 0; j < 4; j++) {
            for (k = 0; k < 3; k++) {
                if ((v = a->w898[j][k]) < 0) {
                    fl |= 2;
                }
                if (v > 0) {
                    fl |= 1;
                }
                if (fabsf(v) >= mx) {
                    mx = fabsf(v);
                }
            }
        }
    }
    if (fl == 3) {
        for (j = 0; j < 4; j++) {
            for (k = 0; k < 3; k++) {
                v = a->w898[j][k];
                t = g_team_member_tasks[j][k];
                if (t) {
                    b = t->work;
                    b->w898[s][m] -= v;
                }
                a->w898[j][k] = 0;
            }
        }
    } else if (mx) {
        if (fl & 1) {
            a->x += mx;
        } else {
            a->x -= mx;
        }
        ox = a->x;
        if (a->x < g_screen_limits_x.left) {
            a->x = g_screen_limits_x.left;
        }
        if (a->x > g_screen_limits_x.right) {
            a->x = g_screen_limits_x.right;
        }
        dx = a->x - ox;
        for (j = 0; j < 4; j++) {
            for (k = 0; k < 3; k++) {
                v = a->w898[j][k];
                t = g_team_member_tasks[j][k];
                if (t) {
                    b = t->work;
                }
                a->w898[j][k] = 0;
            }
        }
    }
}

TASK *side_floor_task(long i)
{
    return g_teams[i].floor_task;
}

void keep_between(FTR *a, FTR *b, short l, short r);

/* two fighters pushed apart by d, kept between the stage's edges */
void push_apart(FTR *a, FTR *b, short d, short e)
{
    long dir;
    unsigned char f;
    short l;
    short r;
    short xa;
    short xb;

    l = g_screen_limits_x.left;
    r = g_screen_limits_x.right;
    xa = a->x;
    xb = b->x;
    if (xa < l) {
        xa = l;
    }
    if (xa > r) {
        xa = r;
    }
    if (xb < l) {
        xb = l;
    }
    if (xb > r) {
        xb = r;
    }
    if (xa < xb) {
        a->x = a->x - d;
        b->x = b->x + d;
        keep_between(a, b, l, r);
        return;
    }
    if (xa > xb) {
        a->x = a->x + d;
        b->x = b->x - d;
        keep_between(a, b, l, r);
        return;
    }
    dir = 1;
    f = a->flips & 2;
    if (xa > r) {
        if (f ^ dir) {
            a->x = a->x + d;
            b->x = b->x - d;
            keep_between(a, b, l, r);
            return;
        }
        a->x = a->x - d;
        b->x = b->x + d;
        keep_between(a, b, l, r);
        return;
    }
    d = -d;
    dir = 0;
    if (f ^ dir) {
        a->x = a->x + d;
        b->x = b->x - d;
        keep_between(a, b, l, r);
        return;
    }
    a->x = a->x - d;
    b->x = b->x + d;
    keep_between(a, b, l, r);
}

/* both fighters kept between the stage's edges */
void keep_between(FTR *a, FTR *b, short l, short r)
{
    if (a->x < l) {
        a->x = l;
    }
    if (a->x > r) {
        a->x = r;
    }
    if (b->x < l) {
        b->x = l;
    }
    if (b->x > r) {
        b->x = r;
    }
}

void hitbox_nothing(void)
{
}

void body_contacts_swap_all(void);

void body_contacts_swap(void)
{
    body_contacts_swap_all();
}

short body_contact_may_pass(long i, long j);
short body_contact_swap(long i, long j);

void body_contacts_swap_all(void)
{
    long i;
    long j;
    short r1;
    short r2;
    TASK *t;
    FTR *a;
    HBOX *hb;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            t = g_team_member_tasks[i][j];
            if (t) {
                a = t->work;
                hb = (HBOX *)&a->x788[0];
                hb->b146 = 0;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            if (!(r1 = body_contact_may_pass(i, j))) {
                r2 = body_contact_swap(i, j);
            }
        }
    }
}

/* may the member's body push be passed on?  (both partners there, the push not
 * handled yet, and the move that touched allows it) */
short body_contact_may_pass(long i, long j)
{
    unsigned char k;
    unsigned char v;
    unsigned char lvl;
    char *q;
    TASK *t1;
    TASK *t2;
    TASK *t;
    long unused;
    FTR *a;
    HBOX *hb;
    HALF *h72;
    HALF *h88;
    short ch;

    t1 = g_teams[i].side_task;
    t2 = g_teams[i].controls[j];
    t = g_team_member_tasks[i][j];
    if (!t1 || !t2 || !t) {
        return -1;
    }
    a = t->work;
    hb = (HBOX *)&a->x788[0];
    if (hb->b146) {
        return -1;
    }
    h72 = &hb->h72;
    h88 = &hb->h88;
    lvl = h72->b1;
    if ((k = lvl + 144) > 15) {
        return -1;
    }
    ch = h72->p8->chr;
    q = character_throws(ch, 2);
    v = q[k];
    v = v + 128;
    lvl = g_box_kinds[v];
    lvl = lvl + 237;
    if (lvl > 83) {
        return -1;
    }
    return 0;
}

/* the member and the partner it touched swap what each body contact kept */
short body_contact_swap(long i, long j)
{
    TASK *t;
    FTR *a;
    HBOX *hb;
    HALF *h72;
    HALF *h88;
    long unused;
    FTR *pb;
    HBOX *hb2;
    HALF *h72b;
    HALF *h88b;
    unsigned char b0;
    unsigned char b1;
    unsigned char b2;
    unsigned char b3;
    long l4;
    FTR *p8;
    unsigned char b12;
    unsigned char b13;
    short w;
    unsigned char c;

    t = g_team_member_tasks[i][j];
    a = t->work;
    hb = (HBOX *)&a->x788[0];
    hb->b146 = 255;
    h72 = &hb->h72;
    h88 = &hb->h88;
    pb = h72->p8;
    hb2 = (HBOX *)&pb->x788[0];
    hb2->b146 = 255;
    h72b = &hb2->h72;
    h88b = &hb2->h88;
    b0 = h72b->b0;
    b1 = h72b->b1;
    b2 = h72b->b2;
    b3 = h72b->b3;
    l4 = h72b->l4;
    p8 = h72b->p8;
    b12 = h72b->b12;
    b13 = h72b->b13;
    h72b->b0 = h88b->b0;
    h72b->b1 = h88b->b1;
    h72b->b2 = h88b->b2;
    h72b->b3 = h88b->b3;
    h72b->l4 = h88b->l4;
    h72b->p8 = h88b->p8;
    h72b->b12 = h88b->b12;
    h72b->b13 = h88b->b13;
    h88b->b0 = b0;
    h88b->b1 = b1;
    h88b->b2 = b2;
    h88b->b3 = b3;
    h88b->l4 = l4;
    h88b->p8 = p8;
    h88b->b12 = b12;
    h88b->b13 = b13;
    b0 = h72->b0;
    b1 = h72->b1;
    b2 = h72->b2;
    b3 = h72->b3;
    l4 = h72->l4;
    p8 = h72->p8;
    b12 = h72->b12;
    b13 = h72->b13;
    h72->b0 = h88->b0;
    h72->b1 = h88->b1;
    h72->b2 = h88->b2;
    h72->b3 = h88->b3;
    h72->l4 = h88->l4;
    h72->p8 = h88->p8;
    h72->b12 = h88->b12;
    h72->b13 = h88->b13;
    h88->b0 = b0;
    h88->b1 = b1;
    h88->b2 = b2;
    h88->b3 = b3;
    h88->l4 = l4;
    h88->p8 = p8;
    h88->b12 = b12;
    h88->b13 = b13;
    w = hb->w104;
    hb->w104 = hb2->w104;
    hb2->w104 = w;
    w = hb->w106;
    hb->w106 = hb2->w106;
    hb2->w106 = w;
    c = hb->b109;
    hb->b109 = hb2->b109;
    hb2->b109 = c;
    return 0;
}

/* ---- data ---- */

/* the kind of box for each byte value: 0 none, ... */
unsigned char g_box_kinds[256] = {
    0, 1, 1, 1, 1, 1, 1, 2, 3, 4, 5, 2, 3, 4, 5, 11,
    11, 11, 11, 12, 12, 12, 12, 13, 14, 14, 14, 14, 6, 6, 6, 6,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 7, 10,
    9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9,
    15, 16, 17, 18, 0, 0, 0, 0, 19, 20, 21, 22, 23, 24, 25, 26,
    27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42,
    43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58,
    59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74,
    75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90,
    91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 102, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
void (*g_8C12C214[4])(FTR *p) = {
    box_state_keep, box_state_new, box_state_done, box_state_again
};
void (*g_8C12C224[4])(FTR *p) = {
    box_state2_keep, box_state2_new, box_state2_done, box_state2_again
};
long (*g_8C12C234[6])(FTR *a, FTR *b) = {
    target_kind0, target_kind1, target_not_down, target_kind2,
    target_any, target_down
};
long (*g_box_pairs_first[103])(unsigned char a, unsigned char b, unsigned char c) = {
    box_pair_none, box_pair_none, box_pair_none, box_pair_none,
    box_pair_none, box_pair_none, box_pair_none, box_pair_none,
    box_pair_guard_value, box_pair_by_throw, box_pair_guard_value, box_pair_zero,
    box_pair_zero, box_pair_zero, box_pair_zero, box_pair_guard_value,
    box_pair_guard_value, box_pair_guard_value, box_pair_guard_value, box_pair_none,
    box_pair_none, box_pair_none, box_pair_none, box_pair_none,
    box_pair_none, box_pair_none, box_pair_none, box_pair_none,
    box_pair_none, box_pair_none, box_pair_none, box_pair_none,
    box_pair_none, box_pair_none, box_pair_none, box_pair_none,
    box_pair_none, box_pair_none, box_pair_none, box_pair_none,
    box_pair_none, box_pair_none, box_pair_none, box_pair_none,
    box_pair_none, box_pair_none, box_pair_none, box_pair_none,
    box_pair_none, box_pair_none, box_pair_none, box_pair_none,
    box_pair_none, box_pair_none, box_pair_none, box_pair_none,
    box_pair_none, box_pair_none, box_pair_none, box_pair_none,
    box_pair_none, box_pair_none, box_pair_none, box_pair_none,
    box_pair_none, box_pair_none, box_pair_none, box_pair_none,
    box_pair_none, box_pair_none, box_pair_none, box_pair_none,
    box_pair_none, box_pair_none, box_pair_none, box_pair_none,
    box_pair_none, box_pair_none, box_pair_none, box_pair_none,
    box_pair_none, box_pair_none, box_pair_none, box_pair_none,
    box_pair_none, box_pair_none, box_pair_none, box_pair_none,
    box_pair_none, box_pair_none, box_pair_none, box_pair_none,
    box_pair_none, box_pair_none, box_pair_none, box_pair_none,
    box_pair_none, box_pair_none, box_pair_none, box_pair_none,
    box_pair_none, box_pair_none, box_pair_none
};
long (*g_box_pairs[103])(unsigned char a, unsigned char b, unsigned char c) = {
    box_pair_none2, box_pair_001, box_pair_002, box_pair_003,
    box_pair_004, box_pair_005, box_pair_006, box_pair_007,
    box_pair_none2, box_pair_009, box_pair_none2, box_pair_011,
    box_pair_012, box_pair_012, box_pair_014, box_pair_none2,
    box_pair_none2, box_pair_none2, box_pair_none2, box_pair_019,
    box_pair_020, box_pair_021, box_pair_022, box_pair_023,
    box_pair_024, box_pair_025, box_pair_026, box_pair_027,
    box_pair_028, box_pair_029, box_pair_030, box_pair_031,
    box_pair_032, box_pair_033, box_pair_034, box_pair_035,
    box_pair_036, box_pair_037, box_pair_038, box_pair_032,
    box_pair_040, box_pair_041, box_pair_042, box_pair_043,
    box_pair_044, box_pair_045, box_pair_046, box_pair_047,
    box_pair_048, box_pair_049, box_pair_050, box_pair_051,
    box_pair_052, box_pair_053, box_pair_054, box_pair_055,
    box_pair_056, box_pair_057, box_pair_058, box_pair_059,
    box_pair_053, box_pair_061, box_pair_062, box_pair_063,
    box_pair_064, box_pair_065, box_pair_066, box_pair_067,
    box_pair_068, box_pair_069, box_pair_070, box_pair_071,
    box_pair_072, box_pair_073, box_pair_074, box_pair_075,
    box_pair_076, box_pair_077, box_pair_078, box_pair_079,
    box_pair_080, box_pair_074, box_pair_082, box_pair_083,
    box_pair_084, box_pair_085, box_pair_086, box_pair_087,
    box_pair_088, box_pair_089, box_pair_090, box_pair_091,
    box_pair_092, box_pair_093, box_pair_094, box_pair_095,
    box_pair_096, box_pair_097, box_pair_098, box_pair_099,
    box_pair_100, box_pair_101, box_pair_102
};
short (*g_body_pairs[13])(BOX *a, BOX *b) = {
    body_pair_00, body_pair_01, body_pair_02, body_pair_03,
    body_pair_04, body_pair_05, body_pair_06, body_pair_07,
    body_pair_08, wall_pair_09, wall_pair_10, wall_pair_11,
    wall_pair_12
};
unsigned char g_8C12C5B8[8] = {
    0, 1, 2, 3, 0, 1, 2, 3
};
