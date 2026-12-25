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
    short w10;                  /* 10 */
    short w12;                  /* 12 */
    short w14;                  /* 14 */
    char unk16[2];
    short w18;                  /* 18 */
    short w20;                  /* 20 */
    char unk22[2];
    int l24;                   /* 24 */
    int l28;                   /* 28 */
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
    unsigned short w234;        /* 234: its character */
    unsigned short w236;        /* 236 */
    char unk238[2];
    short w240;                 /* 240: its action */
    unsigned short w242;        /* 242: the action asked for */
    char unk244[2];
    unsigned char b246;         /* 246: a state asked for, 255 none */
    unsigned char b247;         /* 247 */
    char unk248[268];
    unsigned char b516;         /* 516 */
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
    struct ftr *p868;           /* 868: who it throws */
    unsigned char b872;         /* 872: the throw's row */
    char unk873[3];
    unsigned char b876;         /* 876: 2 while it is thrown */
    unsigned char b877;         /* 877 */
    unsigned char b878;         /* 878 */
    unsigned char b879;         /* 879 */
    int l880;                  /* 880 */
    struct ftr *p884;           /* 884: who throws it */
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
    unsigned char b1264;        /* 1264: 128 out of the round */
    char unk1265[27];
    short w1292;                /* 1292 */
    char unk1294[2];
    short *pc;         /* 1296: the script's next word */
    char b1300;                 /* 1300 */
    char unk1301[3];
    struct ftr *p1304;          /* 1304: who hit it */
    struct ftr *p1308;          /* 1308 */
    HIT h;                      /* 1312: the hit it takes */
    unsigned int l1328;        /* 1328 */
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
    } *p1500;                   /* 1500 */
    char unk1504[12];
    short w1516;                /* 1516 */
    short w1518;                /* 1518 */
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
    unsigned char b6;            /* 6 */
    unsigned char b7;            /* 7 */
    char unk8[4];
    unsigned int flags;          /* 12 */
    char unk10[2];
    unsigned short w18;          /* 18 */
    char unk14[20];
    unsigned char order[3];      /* 40 */
    char unk2B[57];
    TASK *t84;                   /* 84 */ /* +0x64 here */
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

typedef struct {
    short top;                  /* 0 */
    short floor;                /* 2 */
    short left;                 /* 4 */
    short right;                /* 6 */
} LIMITS;
extern LIMITS D_0092F118;       /* the stage's limits */
extern LIMITS D_009BDB18;       /* the screen's */

unsigned char func_00189E50(unsigned int id);
FTR *func_0018A010(unsigned int id);
TASK *func_00189F60_2(unsigned int id);

int func_00181CD0(FTR *p);
int func_00181CE0(FTR *p);
int func_00181D10(FTR *p);
int func_00181D40(FTR *p);
extern unsigned char D_009E9780;       /* the mode; 7 is PRACTICE */
extern unsigned char D_0092F35B;
extern unsigned char D_009E9720;       /* PRACTICE: the side of the dummy */
extern unsigned char D_01DFBF14;
extern int D_01DFBEDC;

int func_00181D50(FTR *p)
{
    FTR *q;

    p->l1328 |= 0x20000;
    q = p->p1308;
    if (!q) {
        return 1;
    }
    if (q->fl2[0] & 32) {
        return 1;
    }
    return 0;
}

int func_00181D90(FTR *p)
{
    unsigned char c;

    c = 0;
    if (((p->l1336 & 0xF0000) >> 16) == 4) {
        if (p->l28 <= 0) {
            c = 1;
        }
    } else {
        if (p->l28 < 0) {
            c = 1;
        }
    }
    if (c) {
        if (p->y >= 672) {
            p->y = 672;
            p->l28 = 0;
            return 1;
        }
    }
    return 0;
}

int func_00181E10(FTR *p)
{
    FTR *q;
    unsigned char c;

    c = 0;
    p->l1328 |= 0x20000;
    q = p->p1308;
    if (!q) {
        return 1;
    }
    if (q->l28 < 0) {
        c = 1;
    }
    if (c) {
        if (!(q->fl[1] & 8192)) {
            return 1;
        }
    }
    return 0;
}

int func_00181E70(FTR *p)
{
    char c;

    c = 0;
    if (p->l24 <= 0) {
        c = -1;
    } else {
        c = 1;
    }
    if (p->b140 & 2) {
        c = -c;
    }
    if (p->b140 & 128) {
        if (p->l24) {
            c = -c;
        }
    }
    if (c < 0) {
        if (p->x >= D_009BDB18.right) {
            p->x = D_009BDB18.right;
            p->l24 = 0;
            return 1;
        }
    } else {
        if (p->x <= D_009BDB18.left) {
            p->x = D_009BDB18.left;
            p->l24 = 0;
            return 1;
        }
    }
    return 0;
}

int func_00181F40(FTR *p)
{
    FTR *q;
    char d;
    char c;

    c = 0;
    p->l1328 |= 0x20000;
    q = p->p1308;
    if (!q) {
        return 1;
    }
    if (q->l24 < 0) {
        c = -1;
    } else {
        c = 1;
    }
    if (q->b140 & 2) {
        c = -c;
    }
    if (q->b140 & 128) {
        if (q->l24) {
            c = -c;
        }
    }
    if (c < 0) {
        if (q->x >= D_009BDB18.right) {
            return 1;
        }
    } else {
        if (q->x <= D_009BDB18.left) {
            return 1;
        }
    }
    return 0;
}

int func_00182020(FTR *p)
{
    unsigned char c;

    c = 0;
    if (((p->l1336 & 0xF0000) >> 16) == 4) {
        if (p->l28 >= 0) {
            c = 1;
        }
    } else {
        if (p->l28 > 0) {
            c = 1;
        }
    }
    if (c) {
        if (p->y <= D_009BDB18.top) {
            p->y = 672;
            p->l28 = 0;
            return 1;
        }
    }
    return 0;
}

int func_001820A0(FTR *p)
{
    FTR *q;
    unsigned char c;

    c = 0;
    p->l1328 |= 0x20000;
    q = p->p1308;
    if (!q) {
        return 1;
    }
    if (q->l28 > 0) {
        c = 1;
    }
    if (c) {
        if (q->y <= D_009BDB18.top + 296) {
            return 1;
        }
    }
    return 0;
}

int func_00182110(FTR *p)
{
    char c;

    c = 0;
    if (p->l24 <= 0) {
        c = -1;
    } else {
        c = 1;
    }
    if (p->b140 & 2) {
        c = -c;
    }
    if (p->b140 & 128) {
        if (p->l24) {
            c = -c;
        }
    }
    if (c < 0) {
        if (p->x >= D_0092F118.right) {
            p->x = D_0092F118.right;
            p->l24 = 0;
            return 1;
        }
    } else {
        if (p->x <= D_0092F118.left) {
            p->x = D_0092F118.left;
            p->l24 = 0;
            return 1;
        }
    }
    return 0;
}

int func_001821E0(FTR *p)
{
    FTR *q;
    char d;
    char c;

    c = 0;
    p->l1328 |= 0x20000;
    q = p->p1308;
    if (!q) {
        return 1;
    }
    if (q->l24 < 0) {
        c = -1;
    } else {
        c = 1;
    }
    if (q->b140 & 2) {
        c = -c;
    }
    if (q->b140 & 128) {
        if (q->l24) {
            c = -c;
        }
    }
    if (c < 0) {
        if (q->x >= D_0092F118.right) {
            return 1;
        }
    } else {
        if (q->x <= D_0092F118.left) {
            return 1;
        }
    }
    return 0;
}

int func_001822C0(FTR *p)
{
    FTR *q;

    p->l1328 |= 0x20000;
    q = (FTR *)func_00189F60_2(p->l220)->work;
    if (!q) {
        return 1;
    }
    if (q->fl[2] & 1) {
        return 1;
    }
    return 0;
}

int func_00182310(FTR *p)
{
    if (1) {
        return 1;
    }
    return 0;
}

int func_00182320(FTR *p)
{
    return 1;
}

/* the tests a script's step may end on, by the bits of its words */
int (*D_00363CA0[18])(FTR *p) = {
    func_00181CE0, func_00181D10, func_00181D90, func_00181E10, func_00181E70, func_00181F40,
    func_00181D40, func_00181D50, func_001822C0,
    func_00182020, func_001820A0, func_00181D90, func_00181E10, func_00182110, func_001821E0, func_00182020,
    func_001820A0, func_00182310
};

void func_0015EF60(unsigned short m, void *a);
void func_0017E980(FTR *p);
void func_0017F860(FTR *p, unsigned short fl);

/* reads the next step of a fighter's script: its flags, its motion and the tests that end it */
void func_00182330(FTR *p, char b)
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
        if (p->l1328 & 256) {
            p->fl2[0] &= ~8192;
        } else if (p->b1264 & 192) {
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
        func_0015EF60(p->w1340, &p->mot[0]);
        func_0017E980(p);
        for (i = 0; i < 6; i++) {
            if ((w0 >> i) & 1) {
                switch (i) {
                case 0:
                    p->t1348[n1++] = D_00363CA0[i];
                    p->b1344 = n1;
                    p->l1328 &= ~0x20000;
                    break;
                case 1:
                    p->t1376[n2++] = D_00363CA0[i];
                    p->b1372 = n2;
                    p->l1328 |= 0x20000;
                case 2:
                    p->t1348[n1++] = D_00363CA0[i];
                    p->b1344 = n1;
                    p->l1328 &= ~0x20000;
                    break;
                case 3:
                    p->t1376[n2++] = D_00363CA0[i];
                    p->b1372 = n2;
                    p->l1328 |= 0x20000;
                case 4:
                    p->t1348[n1++] = D_00363CA0[i];
                    p->b1344 = n1;
                    p->l1328 &= ~0x20000;
                    break;
                case 5:
                    p->t1376[n2++] = D_00363CA0[i];
                    p->b1372 = n2;
                    p->l1328 |= 0x20000;
                    break;
                }
            }
        }
        for (i = 10; i < 13; i++) {
            if ((w0 >> i) & 1) {
                switch (i - 10) {
                case 0:
                    p->t1348[n1++] = D_00363CA0[i - 4];
                    p->b1344 = n1;
                    p->l1328 &= ~0x20000;
                    break;
                case 1:
                    p->t1348[n1++] = D_00363CA0[i - 4];
                    p->b1344 = n1;
                    p->l1328 &= ~0x20000;
                    break;
                case 2:
                    p->t1376[n2++] = D_00363CA0[i - 4];
                    p->b1372 = n2;
                    p->l1328 |= 0x20000;
                    break;
                }
            }
        }
        for (i = 4; i < 12; i++) {
            if ((w1 >> i) & 1) {
                if (i % 2) {
                    p->t1376[n2++] = (D_00363CA0 + 5)[i];
                    p->b1372 = n2;
                    p->l1328 |= 0x20000;
                } else {
                    p->t1348[n1++] = (D_00363CA0 + 5)[i];
                    p->b1344 = n1;
                    p->l1328 &= ~0x20000;
                }
            }
        }
        if (!n1) {
            if (!n2) {
                p->t1348[0] = func_00181CD0;
                p->b1344 = 1;
            }
        }
        if (p->l1336 & 192) {
            p->b1344 = n1;
            if (b) {
                w0 = (p->l1336 >> 6) << 2;
                func_0017F860(p, w0 & 12);
            }
        }
        if (p->l1336 & 256) {
            p->y = 672;
        }
        if (p->l1336 & 512) {
            q = p->p1304;
            if (q) {
                q->y = 672;
            }
        }
    } else {
        p->l1336 = (p->l1336 & 0xF0000) | w0;
    }
}

extern unsigned short *D_009BB848;      /* the scripts of the reactions (memstate.c reads them) */
extern unsigned short *D_009BB850;      /* the scripts of the throws */
char func_0018B5A0(FTR *p);
void func_00141A70(FTR *p);

/* starts a fighter's reaction script, by the row of its reaction */
void func_00182840(TASK *t)
{
    int u;
    unsigned short j;
    short k;
    FTR *p;

    p = (FTR *)t->work;
    j = p->w1292 - 288;
    if (j < 16) {
        k = D_009BB848[j + 1] / 2;
        p->pc = D_009BB848 + k;
        if (p->w1292 == 293 || p->w1292 == 294) {
            teams[func_00189E50(p->l220)].b7 = 0;
            func_0018B5A0(p);
        }
    } else {
        j -= 16;
        k = D_009BB850[j + 1] / 2;
        p->pc = D_009BB850 + k;
    }
    func_0017E980(p);
    p->t1348[0] = func_00182320;
    p->b1344 = 1;
    p->fl[0] &= 28;
    p->fl[1] &= 12288;
    p->fl[2] &= 0x101A0;
    p->l624 &= 1536;
    if (!(p->b1264 & 128)) {
        p->b140 &= 195;
    }
    p->fl[2] |= 1;
    func_00141A70(p);
    func_00182330(p, 1);
    p->l1328 |= 0x80000000;
    p->b1300 = 0;
}

void func_0017E790(FTR *p, TASK *t);
void func_0017E800(FTR *p);
void func_0017E810(FTR *p);
char func_00182C60(FTR *p, unsigned char who);
void func_00182D40(FTR *p, unsigned char on);

/* a fighter's task while it follows a reaction script */
void func_001829D0(TASK *t)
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
    func_0017E790(p, t);
    if (p->l1328 & 192) {
        if (p->l1328 & 64) {
            if (!p->l28) {
                p->l24 = 0;
                p->l32 = 0;
            } else {
                p->l1328 &= ~192;
            }
        } else {
            p->l24 = 0;
            p->l32 = 0;
        }
    }
    if (p->l1336 & 16384) {
        if (p->b1404 > -1) {
            if (!p->b1404--) {
                p->b246 = 14;
                p->w242 = 173;
                p->b1264 |= 16;
            } else if (p->b1404 & 2) {
                func_0017E800(p);
                if (p->b1404 == 30) {
                    for (i = 0; i < teams[(p->l220 & 12) >> 2].members; i++) {
                        c = teams[(p->l220 & 12) >> 2].order[i];
                        m = teams[(p->l220 & 12) >> 2].tasks[c];
                        if (m) {
                            o = (FTR *)m->work;
                            if (!(o->b1264 & 128)) {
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
        func_0017E800(p);
    }
    if (p->l1336 & 192) {
        w = (p->l1336 >> 6) << 2;
        func_0017F860(p, w & 12);
    } else {
        func_0017F860(p, 0);
    }
    if (p->l1336 & 256) {
        p->y = 672;
        p->l1336 &= ~256;
    }
    if (p->l1336 & 512) {
        q = p->p1304;
        if (q) {
            q->y = 672;
            q->l1336 &= ~512;
        }
    }
    if (!(p->fl[2] & 0x08000000)) {
        func_00182D40(p, 0);
    }
    func_0017E810(p);
}

/* runs the tests that end the step: 1 when one of them is met */
char func_00182C60(FTR *p, unsigned char who)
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

extern unsigned int D_01D4D918;
void func_0017EA30(FTR *p);
void func_00180070(FTR *p);
void func_0012EFA0(void *a, int b, int c);
TASK *func_00189F20(unsigned int id);
void func_0015C870(int code, int a, ...);   /* send a message to the game */

/* ends a step when its tests are met and reads the next; at the script's end, the action
 * that follows */
void func_00182D40(FTR *p, unsigned char on)
{
    int x;
    int u = 0;

    if (p->l1336 & 0x8000) {
        return;
    }
    if (p->l1328 & 0x80000000) {
        if (on == 0) {
            p->l1328 &= 0x7FFFFFFF;
        }
        return;
    }
    if (p->b1300 == 1) {
        p->l1336 &= ~0x8000;
    } else if (func_00182C60(p, on)) {
        if (!(p->b1264 & 128) && p->y >= 672) {
            if (p->fl2[0] & 1024) {
                p->w242 = 293;
                p->w1292 = p->w242;
                func_0017EA30(p);
                func_0012EFA0(&p->x652[0], 1, 0);
                p->fl2[0] &= ~0xC00;
                if (D_009E9780 == 7 && (p->l220 & 12) >> 2 == D_009E9720) {
                    D_01DFBEDC |= 0x04000000;
                }
                return;
            } else if (p->fl2[0] & 2048) {
                p->w242 = 294;
                p->w1292 = p->w242;
                func_0017EA30(p);
                func_0012EFA0(&p->x652[0], 1, 0);
                p->fl2[0] &= ~0xC00;
                if (D_009E9780 == 7 && (p->l220 & 12) >> 2 == D_009E9720) {
                    D_01DFBEDC |= 0x04000000;
                }
                return;
            }
        }
        func_00182330(p, 0);
        if (((p->l1336 & 0xF0000) >> 16) == 6 || ((p->l1336 & 0xF0000) >> 16) == 7) {
            if (p->w658 == 5) {
                func_0015C870(49, (int)func_00189F20(p->l220), 0, 0);
            }
            func_0012EFA0(&p->x652[0], 1, 0);
        }
    }
    if (p->l1336 & 0x8000) {
        p->b1300 = 1;
        if (p->b1264 & 128) {
            teams[func_00189E50(p->l220)].b7 = 0;
            p->w242 = p->pc[1];
            p->fl2[1] &= ~0x20000;
            p->p1304 = 0;
            p->p1308 = 0;
            p->w1292 = p->w242;
            if (p->w242 >= 299 && p->w242 <= 301) {
                if (p->b1407 != 255) {
                    p->b246 = 9;
                    p->b1407 = 255;
                } else {
                    p->w242 = 0xFFFF;
                }
                func_0012EFA0(&p->x652[0], 1, 0);
            }
            if (p->l1336 & 2) {
                p->l1328 |= 0x40000;
            }
            if (p->l1336 & 8) {
                p->l1328 |= 0x80000;
            }
        } else {
            p->w242 = *p->pc;
            p->w1292 = p->w242;
            if (p->l1336 & 1) {
                p->l1328 |= 0x40000;
            }
            if (p->l1336 & 4) {
                p->l1328 |= 0x80000;
            }
        }
        if (p->w242 == 297 || p->w242 == 298) {
            func_0012EFA0(&p->x652[0], 1, 0);
            teams[func_00189E50(p->l220)].b7 = 0;
            p->b140 &= 127;
            if (p->fl[1] & 8192) {
                p->w242 = 322;
                p->w1292 = p->w242;
            }
        } else if (!p->w242 || p->w242 == 5) {
            func_0012EFA0(&p->x652[0], 1, 0);
            p->b140 &= 127;
            func_00180070(p);
            if (teams[(p->l220 & 12) >> 2].order[0] != (p->l220 & 48) >> 4) {
                p->b246 = 4;
                p->w242 = 66;
                p->w1292 = p->w242;
                if (p->b1264 & 64) {
                    teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].stun = 1;
                    p->w1210 = 0;
                    p->w1212 = 0;
                    p->w1410 = 0;
                    p->b1264 &= 191;
                    p->fl[2] &= ~384;
                }
            } else if (D_01D4D918 & 0x10100) {
                teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].stun = 1;
                p->w1210 = 0;
                p->w1212 = 0;
                p->w1410 = 0;
                p->b1264 &= 191;
                p->fl[2] &= ~384;
            } else if (p->fl[2] & 256) {
                p->w242 = 296;
                p->w1292 = p->w242;
                p->fl[2] |= 128;
                p->w922 = 0;
            } else if (p->fl[2] & 128) {
                p->fl[2] &= ~128;
            }
        }
    }
}
