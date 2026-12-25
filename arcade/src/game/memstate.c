/* memstate.c - what each team member is doing outside the fight proper: a state per member
 * (16 kinds, each with a function for the fighter and one for its task), the fighter's
 * per-round reset, and the pause between rounds.
 * @base 8C0AA4A8
 */
#include "kofxi.h"
#include <mathf.h>

typedef struct TASK {
    long unk[2];
    void (*func)(struct TASK *t);   /* 8 */
    long unk12;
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
    long l24;                   /* 24 */
    char unk28[4];
    long l32;                   /* 32 */
    char unk36[4];
    long l40;                   /* 40: where it holds who it carries */
    long l44;                   /* 44 */
    unsigned char b48;          /* 48 */
    unsigned char b49;          /* 49 */
    char unk50[10];
    short w60;                  /* 60 */
    short w62;                  /* 62 */
    long l64;                   /* 64 */
    long l68;                   /* 68 */
    char unk72[8];
    union {
        long l;
        short w;
    } push;                     /* 80: how far it pushes */
    char unk84[56];
    unsigned char b140;         /* 140 */
    char unk141[79];
    unsigned long l220;         /* 220: its id */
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
    unsigned long l624;         /* 624 */
    char unk628[11];
    unsigned char b639;         /* 639 */
    unsigned char b640;         /* 640 */
    char unk641[247];
    unsigned char b888;         /* 888: its kind */
    char unk889[33];
    short w922;                 /* 922 */
    short w924;                 /* 924 */
    char unk926[238];
    unsigned long fl[3];        /* 1164 */
    char unk1176[34];
    short w1210;                /* 1210 */
    char unk1212[52];
    unsigned char b1264;        /* 1264: 128 out of the round */
    char unk1265[27];
    short w1292;                /* 1292 */
    char unk1294[2];
    long l1296;                 /* 1296 */
    char unk1300[4];
    struct ftr *p1304;          /* 1304: who hit it */
    struct ftr *p1308;          /* 1308 */
    char x1312[16];             /* 1312 */
    unsigned long l1328;        /* 1328 */
    unsigned short w1332;       /* 1332 */
    char unk1334[2];
    unsigned long l1336;        /* 1336 */
    short w1340;                /* 1340 */
    char unk1342[2];
    unsigned char b1344;        /* 1344 */
    char unk1345[3];
    long l1348[6];              /* 1348 */
    unsigned char b1372;        /* 1372 */
    char unk1373[3];
    long l1376[6];              /* 1376 */
    char unk1400[4];
    char b1404;                 /* 1404 */
    char b1405;                 /* 1405 */
    char b1406;                 /* 1406 */
    char b1407;                 /* 1407 */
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
    unsigned char members;      /* 5 */
    char unk6[6];
    unsigned long flags;        /* 12 */
    char unk16[24];
    unsigned char order[3];     /* 40 */
    char unk43[45];
    TASK *t88;                  /* 88 */
    TASK *t92[3];               /* 92 */
    TASK *tasks[3];             /* 104 */
    char unk116[36];
    TASK *t152[6];              /* 152 */
    char unk176[32];
    TASK *t208[8];              /* 208 */
    char unk240[12];
    MEMBER team[3];             /* 252 */
    char unk348[156];
} PLAYER;
extern PLAYER g_8C27CBA4[4];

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

void f_8C079B32(void (*func)(TASK *t), TASK *t);
void f_8C0849A0(void *v);
void syMemSet(void *p, long c, long n);

/* the links between fighters (one holds or carries another) */
typedef struct {
    FTR *e0;                    /* 0 */
    FTR *e1;                    /* 4 */
    FTR *e2;                    /* 8 */
    long l12;                   /* 12 */
    long l16;                   /* 16 */
    unsigned short fl;          /* 20 */
} LINK;

/* the file's variables, in the order they have in RAM (8C35A49C-8C35A79C) */
LINK g_8C35A49C[32];

/* the states' functions for the fighter */
void f_8C0AA4A8(FTR *p)
{
    p->fl[2] |= 0x08000000;
}

void f_8C0AA4C8(FTR *p)
{
    p->fl[2] &= ~0x08000000;
    p->l624 &= ~0x600;
    f_8C0849A0(&p->x1528[0]);
}

void f_8C0AA50C(FTR *p)
{
    p->fl[2] &= ~0x08000000;
    p->l624 &= ~0x600;
    f_8C0849A0(&p->x1528[0]);
}

void f_8C0AA550(FTR *p)
{
    p->fl[2] &= ~0x08000000;
    p->l624 &= ~0x600;
    f_8C0849A0(&p->x1528[0]);
}

void f_8C0AA594(FTR *p)
{
    p->fl[2] &= ~0x08000000;
    p->l624 &= ~0x600;
    f_8C0849A0(&p->x1528[0]);
}

void f_8C0AA5D8(FTR *p)
{
    p->fl[2] &= ~0x08000000;
    f_8C0849A0(&p->x1528[0]);
}

void f_8C0AA60C(FTR *p)
{
    p->fl[2] &= ~0x08000000;
    p->l624 &= ~0x600;
    f_8C0849A0(&p->x1528[0]);
}

void f_8C0AA650(FTR *p)
{
    p->fl[2] &= ~0x08000000;
    p->l624 &= ~0x600;
    f_8C0849A0(&p->x1528[0]);
}

void f_8C0AA694(FTR *p)
{
    p->fl[2] &= ~0x08000000;
    p->l624 &= ~0x600;
    f_8C0849A0(&p->x1528[0]);
}

void f_8C0AA6D8(FTR *p)
{
    p->fl[2] &= ~0x08000000;
    p->l624 &= ~0x600;
    f_8C0849A0(&p->x1528[0]);
}

void f_8C0AA71C(FTR *p)
{
    p->fl[2] &= ~0x08000000;
    p->l624 &= ~0x600;
    f_8C0849A0(&p->x1528[0]);
}

void f_8C0AA760(FTR *p)
{
    p->fl[2] &= ~0x08000000;
    p->l624 &= ~0x600;
    f_8C0849A0(&p->x1528[0]);
}

void f_8C0AA7A4(FTR *p)
{
    p->fl[2] &= ~0x08000000;
    p->l624 &= ~0x600;
    f_8C0849A0(&p->x1528[0]);
}

void f_8C0AA7E8(FTR *p)
{
    p->fl[2] &= ~0x08000000;
    p->l624 &= ~0x600;
    f_8C0849A0(&p->x1528[0]);
}

void f_8C0AA82C(FTR *p)
{
    p->fl[2] &= ~0x08000000;
    f_8C0849A0(&p->x1528[0]);
}

/* the state functions for the fighter and for its task, by state */
void f_8C074710(TASK *t);
void f_8C074768(TASK *t);
void f_8C075A2C(TASK *t);
void f_8C075B82(TASK *t);
void f_8C075DC8(TASK *t);
void f_8C075F0C(TASK *t);
void f_8C076004(TASK *t);
void f_8C076154(TASK *t);
void f_8C0761C0(TASK *t);
void f_8C076304(TASK *t);
void f_8C07636C(TASK *t);
void f_8C076450(TASK *t);
void f_8C07655C(TASK *t);
void f_8C076728(TASK *t);
void f_8C0AFDB0(TASK *t);
void f_8C0AFF80(TASK *t);
void f_8C0AFFD0(TASK *t);
void f_8C0B03F0(TASK *t);
void f_8C0B0680(TASK *t);
void f_8C0B07D0(TASK *t);
void f_8C0B07DA(TASK *t);
void f_8C0AC13C(TASK *t);
void f_8C0AC334(TASK *t);

unsigned char g_8C12BF48[2] = { 0, 0 };   /* per side: the pause's count, 128 while it waits */
void (*g_8C12BF4C[32])(FTR *p) = {
    f_8C0AA4A8, f_8C0AA4C8, f_8C0AA50C, f_8C0AA550, f_8C0AA594, f_8C0AA5D8, f_8C0AA60C,
    f_8C0AA650, f_8C0AA694, f_8C0AA6D8, f_8C0AA71C, f_8C0AA760, f_8C0AA7A4, f_8C0AA7E8,
    f_8C0AA82C,
};
void (*g_8C12BFCC[32])(TASK *t) = {
    f_8C0AC13C, f_8C0B07DA, f_8C075A2C, f_8C076004,
    f_8C076154, f_8C07655C, f_8C075B82, f_8C075DC8,
    f_8C075F0C, f_8C0AC334, f_8C0761C0, f_8C076304,
    f_8C07636C, f_8C076450, f_8C076728,
};
void (*g_8C12C04C[8])(TASK *t) = {   /* what each side's task does after the pause, by count */
    f_8C0AFDB0, f_8C0AFF80, f_8C0AFFD0, f_8C074710,
    f_8C074768, f_8C0B03F0, f_8C0B0680, f_8C0B07D0,
};
long g_8C12C06C = 0;                    /* three files read (freed with the links) */
long g_8C12C070 = 0;
long g_8C12C074 = 0;
unsigned char g_8C12C078 = 0;           /* the links in use */
unsigned char g_8C12C079[16][3] = {     /* by the attack's strength */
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
void f_8C0AA854(MEMSTATE *w, long side)
{
    long i;

    w->side = side;
    for (i = 0; i < 3; i++) {
        w->cnt[i] = 0;
        if (i == g_8C27CBA4[side].order[0]) {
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
void f_8C0AA934(MEMSTATE *w)
{
    long i;
    TASK *t;
    FTR *p;
    char n;

    n = 0;
    for (i = 0; i < g_8C27CBA4[w->side].members; i++) {
        t = g_8C27CBA4[w->side].t92[i];
        if (t) {
            p = t->work;
            if (p->b246 != 255) {
                w->ask1[i] = p->b246;
                p->b246 = 255;
                n++;
            }
        }
    }
    for (i = 0; i < g_8C27CBA4[w->side].members; i++) {
        t = g_8C27CBA4[w->side].tasks[i];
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
void f_8C0AAA50(MEMSTATE *w)
{
    long i;
    unsigned char c;
    TASK *t;
    FTR *p;

    for (i = 0; i < g_8C27CBA4[w->side].members; i++) {
        c = w->next[i];
        if (c != 255) {
            t = g_8C27CBA4[w->side].t92[i];
            if (t) {
                f_8C079B32(g_8C12BFCC[c], t);
                t = g_8C27CBA4[w->side].tasks[i];
                p = t->work;
                g_8C12BF4C[c](p);
                w->prev[i] = w->cur[i];
                w->cur[i] = c;
                w->next[i] = 255;
                w->cnt[i]++;
            }
        }
    }
}

/* a side's member task waits for the pause between rounds */
void f_8C0AAB68(TASK *t)
{
    long side;
    MEMSTATE *w;

    w = t->work;
    side = w->side;
    if (!(g_8C12BF48[side] & 128)) {
        g_8C12BF48[side]++;
        g_8C12BF48[side] |= 128;
    }
}

void f_8C0AABA4(TASK *t)
{
    long side;
    MEMSTATE *w;

    w = t->work;
    side = w->side;
    if (!(g_8C12BF48[side] & 128)) {
        g_8C12BF48[side]++;
        g_8C12BF48[side] |= 128;
    }
}

/* when both sides wait, each side's task goes on with the function for its count */
void f_8C0AABE0(TASK *u)
{
    long i;
    long j;
    unsigned char c;
    TASK *t;
    MEMSTATE *w;

    c = 255;
    for (i = 0; i < 2; i++) {
        c &= g_8C12BF48[i];
    }
    if (c & 128) {
        for (i = 0; i < 2; i++) {
            t = g_8C27CBA4[i].t88;
            g_8C12BF48[i] &= 127;
            t->func = g_8C12C04C[g_8C12BF48[i]];
            w = t->work;
            for (j = 0; j < 3; j++) {
                w->cnt[j] = 0;
            }
        }
    }
}

void f_8C082712(FTR *o, TASK *t);
void f_8C082616(FTR *o, TASK *t);
void f_8C0844FC(FTR *o, void *mot, unsigned char fl);
void f_8C084A34(char *x);
void f_8C0824B8(FTR *o);
void f_8C08258C(FTR *o);
void f_8C08D898(FTR *o);
void f_8C076808(FTR *o);
void f_8C0DC6B4(FTR *o);
void f_8C0B1804(FTR *o);
void f_8C078F80(FTR *o);

/* a fighter's frame while it moves */
void f_8C0AAC9C(FTR *p, TASK *t)
{
    f_8C082712(p, t);
    f_8C082616(p, t);
    f_8C0844FC(p, p->mot, p->b140);
    f_8C084A34(p->x1528);
    f_8C0824B8(p);
    f_8C08258C(p);
}

void f_8C0AAD10(FTR *p)
{
    f_8C08D898(p);
}

void f_8C0AAD2C(FTR *p)
{
    f_8C076808(p);
    f_8C0DC6B4(p);
    f_8C0B1804(p);
    f_8C078F80(p);
}

void f_8C0AAD5A(void)
{
    long i;

    g_8C12C078 = 0;
    for (i = 0; i < 32; i++) {
        g_8C35A49C[i].e0 = 0;
        g_8C35A49C[i].e1 = 0;
        g_8C35A49C[i].e2 = 0;
        g_8C35A49C[i].l12 = 0;
        g_8C35A49C[i].l16 = 0;
        g_8C35A49C[i].fl = 0;
    }
}

void f_8C0BEB70(void *p);

void f_8C0AAE18(void)
{
    g_8C12C078 = 0;
    f_8C0BEB70(&g_8C12C06C);
    f_8C0BEB70(&g_8C12C074);
    f_8C0BEB70(&g_8C12C070);
}

void f_8C0AAE3E(FTR *p)
{
    long i;

    p->b1344 = 0;
    p->b1372 = 0;
    for (i = 0; i < 6; i++) {
        p->l1348[i] = 0;
        p->l1376[i] = 0;
    }
}

/* a fighter's values for a new round */
void f_8C0AAEAC(FTR *p)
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
    f_8C0AAE3E(p);
}

void f_8C0AC774(FTR *p);
void f_8C0B6E26(unsigned long id);
void f_8C07BBE0(long port, long n);
void f_8C0DB530(long port, long n);
void f_8C07F26A(FTR *p, long k);
unsigned short f_8C0A42C8(unsigned long id);
void f_8C0A42F0(unsigned long id, unsigned short v);
TASK *f_8C0A377A(unsigned long id);
void f_8C0C6338(long code, long a, ...);   /* send a message to the game */

/* a pad's work (team.c), as far as this file reads it */
typedef struct {
    char unk0[22];
    unsigned char b22;          /* 22 */
} PADW;
PADW *f_8C0A374A(long side);

/* a side's slow-down */
typedef struct {
    char on;                    /* 0 */
    char unk1[3];
    float f4;                   /* 4 */
    unsigned char col;          /* 8: the flash's colour */
    char unk9[27];
} SLOWDOWN;
extern char g_8C35BDE4[4];
extern SLOWDOWN g_8C35BDEC[4];

/* a fighter's state when its member leaves: lets go of links, tasks and the slow-down */
void f_8C0AAF3C(FTR *p)
{
    unsigned short v;
    PADW *q;

    f_8C0AC774(p);
    p->b140 &= 63;
    f_8C0B6E26(p->l220);
    f_8C07BBE0((p->l220 & 12) >> 2, 16);
    f_8C0DB530((p->l220 & 12) >> 2, 0);
    if (!(p->fl[2] & 1)) {
        f_8C07F26A(p, 0);
        f_8C07F26A(p, 1);
    }
    v = f_8C0A42C8(p->l220);
    v |= 16;
    v &= 0xDFDF;
    f_8C0A42F0(p->l220, v);
    if (g_8C35BDE4[(p->l220 & 12) >> 2] || g_8C35BDEC[(p->l220 & 12) >> 2].on) {
        g_8C35BDE4[(p->l220 & 12) >> 2] = 0;
        g_8C35BDEC[(p->l220 & 12) >> 2].on = 0;
        g_8C35BDEC[(p->l220 & 12) >> 2].f4 = 0.0f;
        f_8C0C6338(52, (long)f_8C0A377A(p->l220), 0, 0);
    }
    if ((q = f_8C0A374A((p->l220 & 12) >> 2)) != 0) {
        q->b22 &= 252;
    }
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b24 = 0;
    g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].b25 = 0;
    p->w922 = 0;
    p->w924 = 0;
}

void f_8C0AB14E(FTR *p)
{
    f_8C0AAE3E(p);
    f_8C0AC774(p);
    p->b140 &= 63;
}

void f_8C0AE41E(FTR *p);
short f_8C08392A(void *mot);

/* moves the linked fighters with each other, and lets go when one of them is down */
void f_8C0AB180(long u)
{
    long i;
    long j;
    long u24;
    TASK *t;
    FTR *e0;
    FTR *e1;
    FTR *e2;
    long l4;
    long l0;

    for (i = 0; i < g_8C12C078; i++) {
        e0 = g_8C35A49C[i].e0;
        e1 = g_8C35A49C[i].e1;
        e2 = g_8C35A49C[i].e2;
        l4 = g_8C35A49C[g_8C12C078].l12;
        l0 = g_8C35A49C[g_8C12C078].l16;
        if (g_8C35A49C[i].fl & 1) {
            if (e2) {
                e2->w62 = 672;
                e2->y = 672;
            }
        }
        if (g_8C35A49C[i].fl & 2) {
            if (e1) {
                e1->w62 = 672;
                e1->y = 672;
            }
        }
        if (!(g_8C35A49C[i].fl & 64)) {
            if ((g_8C35A49C[i].fl & 16) && (!(g_8C35A49C[i].fl & 4) || (g_8C35A49C[i].fl & 1024))) {
                if (e1 && e0) {
                    e1->w60 = e0->x + e1->l40;
                    e1->w62 = e0->y + e1->l44;
                    e1->x = e0->x + e1->l40;
                    e1->y = e0->y + e1->l44;
                    e1->w18 = e0->x + e1->l40;
                    e1->w20 = e0->y + e1->l44;
                    e1->w10 = e0->x + e1->l40;
                    e1->w12 = e0->y + e1->l44;
                    g_8C35A49C[i].fl &= 0xFFEF;
                }
            }
            if ((g_8C35A49C[i].fl & 32) && !(g_8C35A49C[i].fl & 8)) {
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
                    g_8C35A49C[i].fl &= 0xFFDF;
                }
            }
            if (g_8C35A49C[i].fl & 4) {
                if (e1 && e2) {
                    if (!(e1->l624 & 0x92400) || (g_8C35A49C[i].fl & 1024)) {
                        if (e2->fl[2] & 1) {
                            e1->w242 = 322;
                            e1->w1292 = 322;
                            if (e1->w236 == 322) {
                                e1->w1332 &= 0xFFF3;
                            }
                            f_8C0AAD5A();
                            f_8C0AC774(e1);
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
            if (g_8C35A49C[i].fl & 8) {
                if (e1 && e2) {
                    if (!(e2->l624 & 0x92400) || (g_8C35A49C[i].fl & 1024)) {
                        if (e2->fl[2] & 1) {
                            e1->w242 = 322;
                            e1->w1292 = 322;
                            if (e1->w236 == 322) {
                                e1->w1332 &= 0xFFF3;
                            }
                            f_8C0AAD5A();
                            f_8C0AC774(e1);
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
                            if (f_8C08392A(e1->mot)) {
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
            if (g_8C27CBA4[i].tasks[j]) {
                t = g_8C27CBA4[i].tasks[j];
                f_8C0AE41E(t->work);
            }
        }
    }
}

long f_8C0B851E(FTR *p);
void njSetBackColor(unsigned long c1, unsigned long c2, unsigned long c3);
extern unsigned char g_8C35BD60;        /* the fighters that follow another */
extern FTR *g_8C35BD64[];

/* the links' pushes, then the links packed to the front; the fighters that follow another; and
 * the screen's flash while a side's slow-down is on */
void f_8C0AB8CC(long u)
{
    long i;
    long j;
    TASK *t;
    FTR *c24;
    FTR *c20;
    FTR *e0;
    FTR *e1;
    unsigned long f8;
    FTR *last;
    char n;
    char flash;
    char col;

    last = 0;
    n = 0;
    flash = 0;
    col = -2;
    for (i = 0; i < g_8C12C078; i++) {
        e0 = g_8C35A49C[i].e0;
        e1 = g_8C35A49C[i].e1;
        f8 = g_8C35A49C[i].l12;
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
        if (!(g_8C35A49C[i].l12 & 3072)) {
            if (((e1->l1336 & 0xF0000) >> 16) == 4) {
                if (fabsf((float)e0->push.l) < fabsf((float)e1->push.l)) {
                    e0->x += e1->push.w - e0->push.w;
                    e0->w14 = e0->x;
                    e0->w60 = e0->x;
                    e0->w18 = e0->x;
                    e0->w10 = e0->x;
                } else if (fabsf((float)e1->push.l) < fabsf((float)e0->push.l)) {
                    e1->x += e0->push.w - e1->push.w;
                    e1->w14 = e1->x;
                    e1->w60 = e1->x;
                    e1->w18 = e1->x;
                    e1->w10 = e1->x;
                }
                e0->push.l = 0;
                e1->push.l = 0;
            } else if (!(e0->fl[1] & 8192)) {
                if (!((e1->l1336 & 0xF0000) >> 16) || f_8C0B851E(e1) == 2) {
                    e0->x += e1->push.l;
                    e1->push.l = 0;
                }
            }
        }
        if (!(g_8C35A49C[i].fl & 8256)) {
            g_8C35A49C[i].fl = 0;
        } else {
            for (j = 0; j < i; j++) {
                if (g_8C35A49C[j].fl) {
                    g_8C35A49C[j].e0 = g_8C35A49C[i].e0;
                    g_8C35A49C[j].e1 = g_8C35A49C[i].e1;
                    g_8C35A49C[j].e2 = g_8C35A49C[i].e2;
                    g_8C35A49C[j].l12 = g_8C35A49C[i].l12;
                    g_8C35A49C[j].l16 = g_8C35A49C[i].l16;
                    g_8C35A49C[j].fl = g_8C35A49C[i].fl;
                    g_8C35A49C[i].fl = 0;
                    break;
                }
            }
            n = j + 1;
            if (g_8C35A49C[j].fl & 8192) {
                g_8C35A49C[j].fl &= 0xDFFF;
                g_8C35A49C[j].fl &= 0xFFBF;
            }
        }
    }
    for (i = 0; i < g_8C35BD60; i++) {
        c20 = g_8C35BD64[i];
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
        if (g_8C35BDE4[i] > 0) {
            flash = 1;
            if (col == -2) {
                col = g_8C35BDEC[i].col;
            } else if (col != g_8C35BDEC[i].col) {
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
    g_8C35BD60 = 0;
    g_8C12C078 = n;
}

/* 1 if a fighter is in none of the tasks of its side (gone) */
unsigned char f_8C0ABDD4(FTR *p)
{
    long i;
    unsigned char side;
    TASK *t;
    long found;

    found = 0;
    if (!p) {
        return 1;
    }
    side = (p->l220 & 12) >> 2;
    for (i = 0; i < 3; i++) {
        t = g_8C27CBA4[side].tasks[i];
        if (t) {
            if (t->work == p) {
                found = 1;
                break;
            }
        }
    }
    if (!found) {
        for (i = 0; i < 6; i++) {
            t = g_8C27CBA4[side].t152[i];
            if (t) {
                if (t->work == p) {
                    found = 1;
                    break;
                }
            }
        }
    }
    if (!found) {
        for (i = 0; i < 8; i++) {
            t = g_8C27CBA4[side].t208[i];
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

FTR *f_8C0A3806(unsigned long id);

/* links a fighter to who hit it and to the one at 1308, or adds flags to the link it has */
void f_8C0ABF18(FTR *p, unsigned short fl)
{
    long i;
    long u20;
    long u16;
    char k;
    long u8;
    FTR *a;
    FTR *b;

    u16 = 0;
    k = -1;
    if (g_8C12C078 < 32) {
        a = p->p1304;
        if (a) {
            if (a->l220 & 0x100000) {
                a = f_8C0A3806(a->l220);
                p->p1304 = a;
            }
            if (f_8C0ABDD4(a)) {
                p->p1304 = 0;
            }
        }
        if (p->p1308) {
            b = p->p1308;
        } else {
            b = 0;
        }
        for (i = 0; i < g_8C12C078; i++) {
            if (g_8C35A49C[i].e1 == p && g_8C35A49C[i].e0 == a && g_8C35A49C[i].e2 == b) {
                k = i;
                break;
            }
        }
        if (k == -1) {
            g_8C35A49C[g_8C12C078].e0 = a;
            g_8C35A49C[g_8C12C078].e1 = p;
            g_8C35A49C[g_8C12C078].e2 = b;
            if (a) {
                g_8C35A49C[g_8C12C078].l12 = a->l220;
            }
            if (b) {
                g_8C35A49C[g_8C12C078].l16 = b->l220;
            }
            g_8C35A49C[g_8C12C078].fl = fl;
            g_8C12C078++;
        } else if (fl & 8192) {
            g_8C35A49C[k].fl = fl;
        } else {
            g_8C35A49C[k].fl |= fl;
        }
    } else {
    }
}

void f_8C076870(FTR *p);
short f_8C0A4390(FTR *p);
void f_8C06E3A8(FTR *p);
void f_8C075952(FTR *p);

/* state 0's task: the fighter's counts at 1405 and 1406, then its action */
void f_8C0AC13C(TASK *t)
{
    TASK *tt;
    short act;
    FTR *q;
    FTR *p;

    q = t->work;
    tt = f_8C0A377A(q->l220);
    p = tt->work;
    if (p->b1406 > 0) {
        p->b1406--;
        if (!p->b1406) {
            p->l624 |= 1536;
            p->b1406 = -1;
            p->w1332 |= 1024;
        }
    }
    f_8C076870(p);
    p->b1405--;
    if (!p->b1405) {
        if (p->w1332 & 64) {
            p->w1332 &= 0xFFBF;
            p->w1332 |= 8192;
            f_8C0ABF18(p, p->w1332);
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
    if ((act = f_8C0A4390(p)) != -1) {
        p->w240 = act;
        f_8C06E3A8(p);
    }
    f_8C075952(p);
    return;
}

/* a value from the table at 8C12C079 for the strength of the attack that hit (0) or of the
 * fighter's own (1); 3 for a projectile */
long f_8C0AC298(FTR *p, long which, long k)
{
    long n;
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
    return g_8C12C079[n][k];
}

void f_8C0A2060(long a, long b);
short f_8C0A3A60(unsigned char side);
FTR *f_8C0D0514(unsigned long id, short n);
extern unsigned long g_8C35BF24;

/* state 9's task: the fighter's action, and when the side has members left the slow-down */
void f_8C0AC334(TASK *t)
{
    long i;
    TASK *tt;
    FTR *p;
    FTR *f;

    p = t->work;
    tt = f_8C0A377A(p->l220);
    p = tt->work;
    if (p->w242 != 0xFFFF) {
        p->w240 = p->w242;
        f_8C06E3A8(p);
        p->w242 = 0xFFFF;
        if (f_8C0A3A60((p->l220 & 12) >> 2) + g_8C27CBA4[(p->l220 & 12) >> 2].members) {
            if (!(p->l1336 & 16384)) {
                f_8C0A2060(3, 0);
                g_8C27CBA4[(p->l220 & 12) >> 2].flags |= 2;
                p->b1404 = 60;
                for (i = 0; i < 2; i++) {
                    if ((f = f_8C0D0514(p->l220, i)) != 0) {
                        f->b1404 = 60;
                    }
                }
                p->l1336 |= 16384;
            }
        } else if (!(g_8C35BF24 & 0x20000)) {
            g_8C35BF24 |= 0x20000;
        }
    }
}

/* 1 if the fighter is out of the round */
long f_8C0AC490(FTR *p)
{
    if (p->b1264 & 128) {
        return 1;
    }
    return 0;
}

void f_8C0AC4B8(FTR *p)
{
    p;
}

/* for the commands 28 to 30: what the fighter may do (0 none) */
long f_8C0AC4C2(FTR *p, unsigned char c)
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

short *f_8C0BC7F0(short chr, char a);
FTR *f_8C0A3836(unsigned long id);
unsigned short f_8C0A4324(unsigned long id);
void f_8C0A4354(unsigned long id, unsigned short v);

/* a throw's row from the character's table: its flags go to *out; -1 if it cannot be done */
short f_8C0AC53C(FTR *p, char a, unsigned char b, unsigned short *out)
{
    unsigned short f;
    unsigned short v;
    short *tbl;

    tbl = f_8C0BC7F0(p->w234, a);
    tbl += b * 3;
    v = *tbl;
    *out = v;
    f = f_8C0A42C8(p->l220);
    f |= 16;
    f &= 0xDFDF;
    f_8C0A42F0(p->l220, f);
    if (v & 128) {
        return -1;
    } else {
        return tbl[1];
    }
}

/* the same for the one thrown; a throw on the ground of the kinds 3, 4 and 6 marks it */
short f_8C0AC5E8(FTR *p, char a, unsigned char b, unsigned short *out)
{
    unsigned short f;
    unsigned short v;
    short *tbl;
    FTR *m;
    unsigned char kind;

    m = f_8C0A3836(p->l220);
    kind = m->b888;
    tbl = f_8C0BC7F0(p->w234, a);
    tbl += b * 3;
    v = *tbl;
    *out = v;
    f = f_8C0A4324(p->l220);
    f |= 16;
    f_8C0A4354(p->l220, f);
    f = f_8C0A42C8(p->l220);
    f &= 0xFFFB;
    f_8C0A42F0(p->l220, f);
    f = f_8C0A4324(p->l220);
    f &= 0xFFE7;
    f_8C0A4354(p->l220, f);
    if (v & 256) {
        return -1;
    } else if (!a && (kind == 3 || kind == 4 || kind == 6)) {
        m->l1328 |= 0x10000;
        g_8C27CBA4[(p->l220 & 12) >> 2].flags |= 4;
        p->fl[2] |= 0x400000;
    }
    return tbl[2];
}

/* clears a fighter's throw state */
void f_8C0AC774(FTR *p)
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

void f_8C0AC7EC(FTR *p)
{
    p->fl[2] |= 0x01800000;
}
