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
    short w10;                  /* 10 */
    short w12;                  /* 12 */
    short w14;                  /* 14 */
    char unk16[2];
    short w18;                  /* 18 */
    short w20;                  /* 20 */
    char unk22[2];
    int l24;                   /* 24 */
    char unk28[4];
    int l32;                   /* 32 */
    char unk36[4];
    int l40;                   /* 40: where it holds who it carries */
    int l44;                   /* 44 */
    unsigned char b48;          /* 48 */
    unsigned char b49;          /* 49 */
    char unk50[10];
    short w60;                  /* 60 */
    short w62;                  /* 62 */
    int l64;                   /* 64 */
    int l68;                   /* 68 */
    char unk72[8];
    union {
        int l;
        short w;
    } push;                     /* 80: how far it pushes */
    char unk84[56];
    unsigned char b140;         /* 140 */
    char unk141[79];
    unsigned int l220;         /* 220: its id */
    char unk224[10];
    short w234;                 /* 234: its character */
    unsigned short w236;        /* 236 */
    char unk238[2];
    short w240;                 /* 240: its action */
    unsigned short w242;        /* 242: the action asked for */
    char unk244[2];
    unsigned char b246;         /* 246: a state asked for, 255 none */
    char unk247[269];
    unsigned char b516;         /* 516 */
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
    unsigned char b1264;        /* 1264: 128 out of the round */
    char unk1265[27];
    short w1292;                /* 1292 */
    char unk1294[2];
    int l1296;                 /* 1296 */
    char unk1300[4];
    struct ftr *p1304;          /* 1304: who hit it */
    struct ftr *p1308;          /* 1308 */
    char x1312[16];             /* 1312 */
    unsigned int l1328;        /* 1328 */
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
    } *p1500;                   /* 1500 */
    char unk1504[12];
    short w1516;                /* 1516 */
    short w1518;                /* 1518 */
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
    TASK *t88;                   /* 88 */ /* +0x68 here */
    TASK *t92[3];                /* 92 */ /* +0x6C here */
    TASK *tasks[3];              /* 104 */ /* +0x78 here */
    char unk84[36];
    TASK *t152[6];               /* 152 */ /* +0xA8 here */
    char unkC0[64];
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

void func_00155DA0(void (*func)(TASK *t), TASK *t);
void func_001619B0(void *v);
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
LINK D_009BB860[32];
extern unsigned char D_0092F35A;
unsigned char func_0033AAA0(FTR *p, unsigned char a);

extern unsigned char D_0092F35B;

/* the states' functions for the fighter */
void func_0017D4F0(FTR *p)
{
    p->fl[2] |= 0x08000000;
}

void func_0017D510(FTR *p)
{
    p->fl[2] &= ~0x08000000;
    p->l624 &= ~0x600;
    func_001619B0(&p->x1528[0]);
}

void func_0017D540(FTR *p)
{
    p->fl[2] &= ~0x08000000;
    p->l624 &= ~0x600;
    func_001619B0(&p->x1528[0]);
}

void func_0017D570(FTR *p)
{
    p->fl[2] &= ~0x08000000;
    p->l624 &= ~0x600;
    func_001619B0(&p->x1528[0]);
}

void func_0017D5A0(FTR *p)
{
    p->fl[2] &= ~0x08000000;
    p->l624 &= ~0x600;
    func_001619B0(&p->x1528[0]);
}

void func_0017D5D0(FTR *p)
{
    p->fl[2] &= ~0x08000000;
    func_001619B0(&p->x1528[0]);
}

void func_0017D5F0(FTR *p)
{
    p->fl[2] &= ~0x08000000;
    p->l624 &= ~0x600;
    func_001619B0(&p->x1528[0]);
}

void func_0017D620(FTR *p)
{
    p->fl[2] &= ~0x08000000;
    p->l624 &= ~0x600;
    func_001619B0(&p->x1528[0]);
}

void func_0017D650(FTR *p)
{
    p->fl[2] &= ~0x08000000;
    p->l624 &= ~0x600;
    func_001619B0(&p->x1528[0]);
}

void func_0017D680(FTR *p)
{
    p->fl[2] &= ~0x08000000;
    p->l624 &= ~0x600;
    func_001619B0(&p->x1528[0]);
}

void func_0017D6B0(FTR *p)
{
    p->fl[2] &= ~0x08000000;
    p->l624 &= ~0x600;
    func_001619B0(&p->x1528[0]);
}

void func_0017D6E0(FTR *p)
{
    p->fl[2] &= ~0x08000000;
    p->l624 &= ~0x600;
    func_001619B0(&p->x1528[0]);
}

void func_0017D710(FTR *p)
{
    p->fl[2] &= ~0x08000000;
    p->l624 &= ~0x600;
    func_001619B0(&p->x1528[0]);
}

void func_0017D740(FTR *p)
{
    p->fl[2] &= ~0x08000000;
    p->l624 &= ~0x600;
    func_001619B0(&p->x1528[0]);
}

void func_0017D770(FTR *p)
{
    p->fl[2] &= ~0x08000000;
    func_001619B0(&p->x1528[0]);
}

/* the state functions for the fighter and for its task, by state */
void func_00184EF0(TASK *t);
void func_00184F40(TASK *t);
void func_001860F0(TASK *t);
void func_00186220(TASK *t);
void func_00186450(TASK *t);
void func_00186570(TASK *t);
void func_00186660(TASK *t);
void func_001867A0(TASK *t);
void func_00186810(TASK *t);
void func_00186940(TASK *t);
void func_001869B0(TASK *t);
void func_00186A90(TASK *t);
void func_00186BA0(TASK *t);
void func_00186D40(TASK *t);
void func_0017DBC0(TASK *t);
void func_0017DF10(TASK *t);
void func_0017DF70(TASK *t);
void func_0017E2D0(TASK *t);
void func_0017E540(TASK *t);
void func_0017E6D0(TASK *t);
void func_0017E6E0(TASK *t);
void func_0017FA60(TASK *t);
void func_0017FC20(TASK *t);

unsigned char D_009BB830[2] = { 0, 0 };   /* per side: the pause's count, 128 while it waits */
void (*D_00363B40[32])(FTR *p) = {
    func_0017D4F0, func_0017D510, func_0017D540, func_0017D570, func_0017D5A0, func_0017D5D0, func_0017D5F0,
    func_0017D620, func_0017D650, func_0017D680, func_0017D6B0, func_0017D6E0, func_0017D710, func_0017D740,
    func_0017D770,
};
void (*D_00363BC0[32])(TASK *t) = {
    func_0017FA60, func_0017E6E0, func_001860F0, func_00186660,
    func_001867A0, func_00186BA0, func_00186220, func_00186450,
    func_00186570, func_0017FC20, func_00186810, func_00186940,
    func_001869B0, func_00186A90, func_00186D40,
};
void (*D_00363C40[8])(TASK *t) = {   /* what each side's task does after the pause, by count */
    func_0017DBC0, func_0017DF10, func_0017DF70, func_00184EF0,
    func_00184F40, func_0017E2D0, func_0017E540, func_0017E6D0,
};
int D_009BB840 = 0;                    /* three files read (freed with the links) */
int D_009BB848 = 0;
int D_009BB850 = 0;
unsigned char D_009BB858 = 0;           /* the links in use */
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
void func_0017D790(MEMSTATE *w, int side)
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
void func_0017D830(MEMSTATE *w)
{
    int i;
    TASK *t;
    FTR *p;
    char n;

    n = 0;
    for (i = 0; i < teams[w->side].members; i++) {
        t = teams[w->side].t92[i];
        if (t) {
            p = t->work;
            if (p->b246 != 255) {
                w->ask1[i] = p->b246;
                p->b246 = 255;
                n++;
            }
        }
    }
    for (i = 0; i < teams[w->side].members; i++) {
        t = teams[w->side].tasks[i];
        if (t) {
            p = t->work;
            if (p->b246 != 255) {
                w->ask2[i] = p->b246;
                p->b246 = 255;
                n++;
            }
        }
    }
}

/* puts each member in the state asked for */
void func_0017D950(MEMSTATE *w)
{
    int i;
    unsigned char c;
    TASK *t;
    FTR *p;

    for (i = 0; i < teams[w->side].members; i++) {
        c = w->next[i];
        if (c != 255) {
            t = teams[w->side].t92[i];
            if (t) {
                func_00155DA0(D_00363BC0[c], t);
                t = teams[w->side].tasks[i];
                p = t->work;
                D_00363B40[c](p);
                w->prev[i] = w->cur[i];
                w->cur[i] = c;
                w->next[i] = 255;
                w->cnt[i]++;
            }
        }
    }
}

/* a side's member task waits for the pause between rounds */
void func_0017DAC0(TASK *t)
{
    int side;
    MEMSTATE *w;

    w = t->work;
    side = w->side;
    if (!(D_009BB830[side] & 128)) {
        D_009BB830[side]++;
        D_009BB830[side] |= 128;
    }
}

/* when both sides wait, each side's task goes on with the function for its count */
void func_0017DB00(TASK *u)
{
    int i;
    int j;
    unsigned char c;
    TASK *t;
    MEMSTATE *w;

    c = 255;
    for (i = 0; i < 2; i++) {
        c &= D_009BB830[i];
    }
    if (c & 128) {
        for (i = 0; i < 2; i++) {
            t = teams[i].t88;
            D_009BB830[i] &= 127;
            t->func = D_00363C40[D_009BB830[i]];
            w = t->work;
            for (j = 0; j < 3; j++) {
                w->cnt[j] = 0;
            }
        }
    }
}

void func_0015F0A0(FTR *o, TASK *t);
void func_0015EF80(FTR *o, TASK *t);
void func_001614A0(FTR *o, void *mot, unsigned char fl);
void func_00161A40(char *x);
void func_0015EE10(FTR *o);
void func_0015EEF0(FTR *o);
void func_00173920(FTR *o);
void func_00186E10(FTR *o);
void func_00184840(FTR *o);
void func_00193DE0(FTR *o);
void func_001897F0(FTR *o);

/* a fighter's frame while it moves */
void func_0017E790(FTR *p, TASK *t)
{
    func_0015F0A0(p, t);
    func_0015EF80(p, t);
    func_001614A0(p, p->mot, p->b140);
    func_00161A40(p->x1528);
    func_0015EE10(p);
    func_0015EEF0(p);
}

void func_0017E800(FTR *p)
{
    func_00173920(p);
}

void func_0017E810(FTR *p)
{
    func_00186E10(p);
    func_00184840(p);
    func_00193DE0(p);
    func_001897F0(p);
}

void func_0017E850(void)
{
    int i;

    D_009BB858 = 0;
    for (i = 0; i < 32; i++) {
        D_009BB860[i].e0 = 0;
        D_009BB860[i].e1 = 0;
        D_009BB860[i].e2 = 0;
        D_009BB860[i].l12 = 0;
        D_009BB860[i].l16 = 0;
        D_009BB860[i].fl = 0;
    }
}

void func_0018F420(void *p);

void func_0017E940(void)
{
    D_009BB858 = 0;
    func_0018F420(&D_009BB840);
    func_0018F420(&D_009BB850);
    func_0018F420(&D_009BB848);
}

void func_0017E980(FTR *p)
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
void func_0017E9C0(FTR *p)
{
    p->w1292 = 0;
    p->l1296 = 0;
    p->p1304 = 0;
    p->p1308 = 0;
    syMemSet(&p->x1312[0], 0, 16);
    p->l1328 = 0;
    p->w1332 = 0;
    p->l1336 = 0;
    p->w1340 = 0;
    p->b1404 = -1;
    p->b1407 = 0;
    func_0017E980(p);
}

void func_00180070(FTR *p);
void func_00162030(unsigned int id);
void func_001732C0(int port, int n);
void func_0031F460(int port, int n);
void func_001681A0(FTR *p, int k);
unsigned short func_0018ADE0(unsigned int id);
void func_0018AE10(unsigned int id, unsigned short v);
TASK *func_00189F20(unsigned int id);
void func_0015C870(int code, int a, ...);   /* send a message to the game */

/* a pad's work (team.c), as far as this file reads it */
typedef struct {
    char unk0[22];
    unsigned char b22;          /* 22 */
} PADW;
PADW *func_00189EF0(int side);

/* a side's slow-down */
typedef struct {
    unsigned char on;                    /* 0 */
    char unk1[3];
    float f4;                   /* 4 */
    unsigned char col;          /* 8: the flash's colour */
    char unk9[27];
} SLOWDOWN;
extern char D_009B4070[4];
extern SLOWDOWN D_009B4078[4];

/* a fighter's state when its member leaves: lets go of links, tasks and the slow-down */
void func_0017EA30(FTR *p)
{
    unsigned short v;
    PADW *q;

    func_00180070(p);
    p->b140 &= 63;
    func_00162030(p->l220);
    func_001732C0((p->l220 & 12) >> 2, 16);
    func_0031F460((p->l220 & 12) >> 2, 0);
    if (!(p->fl[2] & 1)) {
        func_001681A0(p, 0);
        func_001681A0(p, 1);
    }
    v = func_0018ADE0(p->l220);
    v |= 16;
    v &= 0xDFDF;
    func_0018AE10(p->l220, v);
    if (D_009B4070[(p->l220 & 12) >> 2] || D_009B4078[(p->l220 & 12) >> 2].on) {
        D_009B4070[(p->l220 & 12) >> 2] = 0;
        D_009B4078[(p->l220 & 12) >> 2].on = 0;
        D_009B4078[(p->l220 & 12) >> 2].f4 = 0.0f;
        func_0015C870(52, (int)func_00189F20(p->l220), 0, 0);
    }
    if ((q = func_00189EF0((p->l220 & 12) >> 2)) != 0) {
        q->b22 &= 252;
    }
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    p->w922 = 0;
    p->w924 = 0;
}

void func_0017EC50(FTR *p)
{
    func_0017E980(p);
    func_00180070(p);
    p->b140 &= 63;
}

void func_00181A20(FTR *p);
short func_001601B0(void *mot);

/* moves the linked fighters with each other, and lets go when one of them is down */
void func_0017EC90(int u)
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

    for (i = 0; i < D_009BB858; i++) {
        e0 = D_009BB860[i].e0;
        e1 = D_009BB860[i].e1;
        e2 = D_009BB860[i].e2;
        l4 = D_009BB860[D_009BB858].l12;
        l0 = D_009BB860[D_009BB858].l16;
        if (D_009BB860[i].fl & 1) {
            if (e2) {
                e2->w62 = 672;
                e2->y = 672;
            }
        }
        if (D_009BB860[i].fl & 2) {
            if (e1) {
                e1->w62 = 672;
                e1->y = 672;
            }
        }
        if (!(D_009BB860[i].fl & 64)) {
            if ((D_009BB860[i].fl & 16) && (!(D_009BB860[i].fl & 4) || (D_009BB860[i].fl & 1024))) {
                if (e1 && e0) {
                    e1->w60 = e0->x + e1->l40;
                    e1->w62 = e0->y + e1->l44;
                    e1->x = e0->x + e1->l40;
                    e1->y = e0->y + e1->l44;
                    e1->w18 = e0->x + e1->l40;
                    e1->w20 = e0->y + e1->l44;
                    e1->w10 = e0->x + e1->l40;
                    e1->w12 = e0->y + e1->l44;
                    D_009BB860[i].fl &= 0xFFEF;
                }
            }
            if ((D_009BB860[i].fl & 32) && !(D_009BB860[i].fl & 8)) {
                if (e1 && e0) {
                    e0->w60 = e1->x + e1->l40;
                    e0->w62 = e1->y + e1->l44;
                    e0->x = e1->x + e1->l40;
                    e0->y = e1->y + e1->l44;
                    e0->w18 = e1->x + e1->l40;
                    e0->w20 = e1->y + e1->l44;
                    e0->w10 = e1->x + e1->l40;
                    e0->w12 = e1->y + e1->l44;
                    e0->b48 |= e1->b48 & 12;
                    e0->b48 |= e1->b48 & 12;
                    D_009BB860[i].fl &= 0xFFDF;
                }
            }
            if (D_009BB860[i].fl & 4) {
                if (e1 && e2) {
                    if (!(e1->l624 & 0x92400) || (D_009BB860[i].fl & 1024)) {
                        if (e2->fl[2] & 1) {
                            e1->w242 = 322;
                            e1->w1292 = 322;
                            if (e1->w236 == 322) {
                                e1->w1332 &= 0xFFF3;
                            }
                            func_0017E850();
                            func_00180070(e1);
                        } else {
                            e1->w60 = e2->x;
                            e1->w62 = e2->y;
                            e1->x = e2->x;
                            e1->y = e2->y;
                            e1->w18 = e2->x;
                            e1->w20 = e2->y;
                            e1->w10 = e2->x;
                            e1->w12 = e2->y;
                            e1->l624 &= ~0x92400;
                        }
                    }
                }
            }
            if (D_009BB860[i].fl & 8) {
                if (e1 && e2) {
                    if (!(e2->l624 & 0x92400) || (D_009BB860[i].fl & 1024)) {
                        if (e2->fl[2] & 1) {
                            e1->w242 = 322;
                            e1->w1292 = 322;
                            if (e1->w236 == 322) {
                                e1->w1332 &= 0xFFF3;
                            }
                            func_0017E850();
                            func_00180070(e1);
                        } else {
                            e2->w60 = e1->x;
                            e2->w62 = e1->y;
                            e2->x = e1->x;
                            e2->y = e1->y;
                            e2->w18 = e1->x;
                            e2->w20 = e1->y;
                            e2->w10 = e1->x;
                            e2->w12 = e1->y;
                            e2->b48 |= e1->b48 & 12;
                            e2->b49 |= e1->b49 & 12;
                            if (func_001601B0(e1->mot)) {
                                e2->l64 = e1->l64;
                                e2->l68 = -e1->l68;
                                e1->l64 = 0;
                                e1->l68 = 0;
                            }
                        }
                    }
                }
            }
        }
        if (e1) {
            if (e1->l1328 & 192) {
                e1->l24 = 0;
                e1->l32 = 0;
            }
            if (e1->fl[2] & 256) {
                e1->b516 = 10;
            } else if (e1->fl[2] & 32) {
                e1->b516 = 26;
            } else {
                switch ((e1->l1336 & 0xF0000) >> 16) {
                case 0:
                    e1->b516 = 160;
                    break;
                case 1:
                    e1->b516 = 161;
                    break;
                case 2:
                    e1->b516 = 162;
                    e1->fl[2] |= 8;
                    break;
                case 3:
                    e1->b516 = 163;
                    e1->fl[2] |= 8;
                    break;
                case 4:
                    e1->b516 = 164;
                    break;
                case 5:
                    e1->b516 = 165;
                    break;
                case 6:
                    e1->b516 = 166;
                    e1->fl[2] |= 16;
                    break;
                case 7:
                    e1->b516 = 167;
                    e1->fl[2] |= 16;
                    break;
                case 8:
                    e1->b516 = 161;
                    break;
                default:
                    e1->b516 = 169;
                    break;
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            if (teams[i].tasks[j]) {
                t = teams[i].tasks[j];
                func_00181A20(t->work);
            }
        }
    }
}

int func_00183AD0(FTR *p);
void njSetBackColor(unsigned int c1, unsigned int c2, unsigned int c3);
extern unsigned char D_009B4060;        /* the fighters that follow another */
extern FTR *D_009B3FE0[];

/* the links' pushes, then the links packed to the front; the fighters that follow another; and
 * the screen's flash while a side's slow-down is on */
void func_0017F2D0(unsigned int u)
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
    for (i = 0; i < D_009BB858; i++) {
        e0 = D_009BB860[i].e0;
        e1 = D_009BB860[i].e1;
        f8 = D_009BB860[i].l12;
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
        if (!(D_009BB860[i].l12 & 3072)) {
            if (((e1->l1336 & 0xF0000) >> 16) == 4) {
                if (game_fabsf((float)e0->push.l) < game_fabsf((float)e1->push.l)) {
                    e0->x += e1->push.l - e0->push.l;
                    e0->w14 = e0->x;
                    e0->w60 = e0->x;
                    e0->w18 = e0->x;
                    e0->w10 = e0->x;
                } else if (game_fabsf((float)e1->push.l) < game_fabsf((float)e0->push.l)) {
                    e1->x += e0->push.l - e1->push.l;
                    e1->w14 = e1->x;
                    e1->w60 = e1->x;
                    e1->w18 = e1->x;
                    e1->w10 = e1->x;
                }
                e0->push.l = 0;
                e1->push.l = 0;
            } else if (!(e0->fl[1] & 8192)) {
                if (!((e1->l1336 & 0xF0000) >> 16) || func_00183AD0(e1) == 2) {
                    e0->x += e1->push.l;
                    e1->push.l = 0;
                }
            }
        }
        if (!(D_009BB860[i].fl & 8256)) {
            D_009BB860[i].fl = 0;
        } else {
            for (j = 0; j < i; j++) {
                if (D_009BB860[j].fl) {
                    D_009BB860[j].e0 = D_009BB860[i].e0;
                    D_009BB860[j].e1 = D_009BB860[i].e1;
                    D_009BB860[j].e2 = D_009BB860[i].e2;
                    D_009BB860[j].l12 = D_009BB860[i].l12;
                    D_009BB860[j].l16 = D_009BB860[i].l16;
                    D_009BB860[j].fl = D_009BB860[i].fl;
                    D_009BB860[i].fl = 0;
                    break;
                }
            }
            n = j + 1;
            if (D_009BB860[j].fl & 8192) {
                D_009BB860[j].fl &= 0xDFFF;
                D_009BB860[j].fl &= 0xFFBF;
            }
        }
    }
    for (i = 0; i < D_009B4060; i++) {
        c20 = D_009B3FE0[i];
        t = c20->p1500->t28;
        c24 = t->work;
        if (c24->b140 & 2) {
            c20->x = c24->x + c20->w1516;
            c20->y = c24->y - c20->w1518;
        } else {
            c20->x = c24->x - c20->w1516;
            c20->y = c24->y - c20->w1518;
        }
    }
    for (i = 0; i < 4; i++) {
        if (D_009B4070[i] > 0) {
            flash = 1;
            if (col == -2) {
                col = D_009B4078[i].col;
            } else if (col != D_009B4078[i].col) {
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
    D_009B4060 = 0;
    D_009BB858 = n;
}

/* 1 if a fighter is in none of the tasks of its side (gone) */
unsigned char func_0017F730(FTR *p)
{
    int i;
    unsigned char side;
    TASK *t;
    int found;

    found = 0;
    if (!p) {
        return 1;
    }
    side = (p->l220 & 12) >> 2;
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
            t = teams[side].t152[i];
            if (t) {
                if (t->work == p) {
                    found = 1;
                    break;
                }
            }
        }
    }
    if (!found) {
        for (i = 0; i < (D_0092F35B == 1 ? 8 : 16); i++) {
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

FTR *func_00189FE0(unsigned int id);

/* links a fighter to who hit it and to the one at 1308, or adds flags to the link it has */
void func_0017F860(FTR *p, unsigned short fl)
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
    if (D_009BB858 < 32) {
        a = p->p1304;
        if (a) {
            if (a->l220 & 0x100000) {
                a = func_00189FE0(a->l220);
                p->p1304 = a;
            }
            if (func_0017F730(a)) {
                p->p1304 = 0;
            }
        }
        if (p->p1308) {
            b = p->p1308;
        } else {
            b = 0;
        }
        for (i = 0; i < D_009BB858; i++) {
            if (D_009BB860[i].e1 == p && D_009BB860[i].e0 == a && D_009BB860[i].e2 == b) {
                k = i;
                break;
            }
        }
        if (k == -1) {
            D_009BB860[D_009BB858].e0 = a;
            D_009BB860[D_009BB858].e1 = p;
            D_009BB860[D_009BB858].e2 = b;
            if (a) {
                D_009BB860[D_009BB858].l12 = a->l220;
            }
            if (b) {
                D_009BB860[D_009BB858].l16 = b->l220;
            }
            D_009BB860[D_009BB858].fl = fl;
            D_009BB858++;
        } else if (fl & 8192) {
            D_009BB860[k].fl = fl;
        } else {
            D_009BB860[k].fl |= fl;
        }
    } else {
    }
}

void func_00186E70(FTR *p);
short func_0018AEF0(FTR *p);
void func_0016ABF0(FTR *p);
void func_00185FB0(FTR *p);

/* state 0's task: the fighter's counts at 1405 and 1406, then its action */
void func_0017FA60(TASK *t)
{
    TASK *tt;
    short act;
    FTR *q;
    FTR *p;

    q = t->work;
    tt = func_00189F20(q->l220);
    p = tt->work;
    if (p->b1406 > 0) {
        p->b1406--;
        if (!p->b1406) {
            p->l624 |= 1536;
            p->b1406 = -1;
            p->w1332 |= 1024;
        }
    }
    func_00186E70(p);
    p->b1405--;
    if (!p->b1405) {
        if (p->w1332 & 64) {
            p->w1332 &= 0xFFBF;
            p->w1332 |= 8192;
            func_0017F860(p, p->w1332);
        }
        if (p->fl[2] & 1) {
            p->l1328 |= 0x80000000;
        }
        if (p->fl[2] & 512) {
            p->b246 = 2;
        } else {
            p->b246 = p->b1407;
        }
    }
    if ((act = func_0018AEF0(p)) != -1) {
        p->w240 = act;
        func_0016ABF0(p);
    }
    func_00185FB0(p);
    return;
}

/* a value from the table at 8C12C079 for the strength of the attack that hit (0) or of the
 * fighter's own (1); 3 for a projectile */
int func_0017FBA0(FTR *p, int which, int k)
{
    int n;
    FTR *a;

    switch (which) {
    case 0:
        a = p->p1304;
        if (a->l220 & 0x100000) {
            return 3;
        }
        n = a->b639 & 15;
        break;
    case 1:
        if (p->l220 & 0x100000) {
            return 3;
        }
        n = p->b639 & 15;
        break;
    }
    return D_00363C60[n][k];
}

void func_0014E3F0(int a, int b);
short func_0018A250(unsigned char side);
FTR *func_00162FC0(unsigned int id, unsigned char n);
extern unsigned int D_01D4D918;

/* state 9's task: the fighter's action, and when the side has members left the slow-down */
void func_0017FC20(TASK *t)
{
    int i;
    TASK *tt;
    FTR *p;
    FTR *f;

    p = t->work;
    tt = func_00189F20(p->l220);
    p = tt->work;
    if (p->w242 != 0xFFFF) {
        p->w240 = p->w242;
        func_0016ABF0(p);
        p->w242 = 0xFFFF;
        if (!D_0092F35A) {
            if (func_0018A250((p->l220 & 12) >> 2) + teams[(p->l220 & 12) >> 2].members) {
            if (!(p->l1336 & 16384)) {
                func_0014E3F0(3, 0);
                teams[(p->l220 & 12) >> 2].flags |= 2;
                p->b1404 = 60;
                for (i = 0; i < 2; i++) {
                    if ((f = func_00162FC0(p->l220, i)) != 0) {
                        f->b1404 = 60;
                    }
                }
                p->l1336 |= 16384;
            }
        } else if (!(D_01D4D918 & 0x20000)) {
            D_01D4D918 |= 0x20000;
        }
        } else if (!(D_01D4D918 & 0x20000)) {
            D_01D4D918 |= 0x20000;
        }
    }
}

/* for the commands 28 to 30: what the fighter may do (0 none) */
unsigned char func_0017FDD0(FTR *p, unsigned char c)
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

short *func_0018D800(unsigned short chr, unsigned char a);
FTR *func_0018A010(unsigned int id);
unsigned short func_0018AE50(unsigned int id);
void func_0018AEA0(unsigned int id, unsigned short v);

/* a throw's row from the character's table: its flags go to *out; -1 if it cannot be done */
short func_0017FE30(FTR *p, unsigned char a, unsigned char b, unsigned short *out)
{
    unsigned short f;
    unsigned short v;
    short *tbl;

    tbl = func_0018D800(p->w234, a);
    tbl += b * 3;
    v = *tbl;
    *out = v;
    f = func_0018ADE0(p->l220);
    f |= 16;
    f &= 0xDFDF;
    func_0018AE10(p->l220, f);
    if (v & 128) {
        return -1;
    } else {
        return tbl[1];
    }
}

/* the same for the one thrown; a throw on the ground of the kinds 3, 4 and 6 marks it */
short func_0017FED0(FTR *p, unsigned char a, unsigned char b, unsigned short *out)
{
    unsigned short f;
    unsigned short v;
    short *tbl;
    FTR *m;
    int kind;

    m = func_0018A010(p->l220);
    kind = m->b888;
    tbl = func_0018D800(p->w234, a);
    tbl += b * 3;
    v = *tbl;
    *out = v;
    f = func_0018AE50(p->l220);
    f |= 16;
    func_0018AEA0(p->l220, f);
    f = func_0018ADE0(p->l220);
    f &= 0xFFFB;
    func_0018AE10(p->l220, f);
    f = func_0018AE50(p->l220);
    f &= 0xFFE7;
    func_0018AEA0(p->l220, f);
    if (v & 256) {
        return -1;
    }
    if (a == 0) {
        kind = func_0033AAA0(p, kind);
        if (kind == 3 || kind == 4 || kind == 6) {
        m->l1328 |= 0x10000;
        teams[(p->l220 & 12) >> 2].flags |= 4;
        p->fl[2] |= 0x400000;
        }
    }
    return tbl[2];
}

/* clears a fighter's throw state */
void func_00180070(FTR *p)
{
    p->l1328 = 0;
    p->l1336 &= 0xF0000;
    p->w1332 = 0;
    if (p->fl[2] & 128) {
        p->w1410 = 0;
        p->b1264 &= 191;
        p->fl[2] &= ~256;
        p->w1210 = 240;
    }
}

void func_001800D0(FTR *p)
{
    p->fl[2] |= 0x01800000;
}
