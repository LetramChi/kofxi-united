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
    unsigned short *pc;         /* 1296: the script's next word */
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
    char unk1415[21];
    unsigned char b1436;        /* 1436 */
    char unk1437[7];
    unsigned int l1444;        /* 1444 */
    char unk1448[52];
    struct {
        char unk0[28];
        TASK *t28;              /* 28 */
    } *p1500;                   /* 1500 */
    unsigned short w1504;       /* 1504 */
    short w1506;                /* 1506 */
    unsigned char b1508;        /* 1508 */
    char unk1509[7];
    short w1516;                /* 1516 */
    short w1518;                /* 1518 */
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

extern unsigned int D_01D4D918;
FTR *func_0018A010(unsigned int id);

extern unsigned char D_0092F35A;       /* 1 and 3: one against one, no teams */
extern char D_009BDA00;

void func_0017DBA0(void)
{
}

void func_0017DBB0(void)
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
extern unsigned char D_009BB838[4];
extern int D_00363E60[4][3];           /* where the members stand (player.c) */
extern unsigned char D_009B4820;
void func_0031F460(int port, int n);
unsigned char func_0018E400(int n, unsigned int pl, unsigned short ch);
void func_0017D950(MEMSTATE *w);
void func_0017DAC0(TASK *t);

/* a side's members take their places for the round's start */
void func_0017DBC0(TASK *t)
{
    int i;
    unsigned char side;
    TASK *m;
    MEMSTATE *w;
    FTR *o;
    FTR *q;

    w = t->work;
    side = w->side;
    D_009BB838[side] = 0;
    func_0031F460(side, 3);
    for (i = 0; i < 3; i++) {
        w->next[teams[side].order[i]] = 1;
        m = teams[side].tasks[teams[side].order[i]];
        if (!m) {
            continue;
        }
        q = m->work;
        o = func_0018A010(q->l220);
        if (D_0092F35A == 0) {
            if (i) {
                q->b1414 = 1;
                q->w242 = 261;
            } else {
                q->b1414 = 0;
                q->w242 = 256;
                q->w242 += func_0018E400(0, q->l220, (unsigned short)q->w234);
            }
            q->x = D_00363E60[side][i];
            q->y = 672;
        } else if (D_0092F35A == 2) {
            if (!D_009BDA00) {
                if (i) {
                    q->b1414 = 1;
                    q->w242 = 261;
                } else {
                    q->b1414 = 0;
                    q->w242 = 256;
                    q->w242 += func_0018E400(0, q->l220, (unsigned short)q->w234);
                }
                q->x = D_00363E60[side][i];
                q->y = 672;
            } else {
                if (i) {
                    q->w242 = 87;
                    q->b246 = 5;
                    q->x = D_00363E60[side][i];
                    q->y = 672;
                } else {
                    q->b1414 = 0;
                    q->w242 = 256;
                    q->w242 += func_0018E400(0, q->l220, (unsigned short)q->w234);
                    q->x = D_00363E60[side][i];
                    q->y = 672;
                }
            }
        } else if (D_0092F35A == 1 || D_0092F35A == 3) {
            if (i) {
                q->w242 = 87;
                q->b246 = 5;
                q->x = D_00363E60[side][i];
                q->y = 672;
            } else {
                q->b1414 = 0;
                q->w242 = 256;
                q->w242 += func_0018E400(0, q->l220, (unsigned short)q->w234);
                q->x = D_00363E60[side][i];
                q->y = 672;
            }
        }
        q->w18 = q->x;
        q->w20 = q->y;
        switch (side) {
        case 0:
            q->b140 |= 2;
            break;
        case 1:
            q->b140 &= 253;
            break;
        }
    }
    func_0017D950(w);
    func_0017DAC0(t);
}

void func_0017DF10(TASK *t)
{
    unsigned char side;
    MEMSTATE *w;

    if (D_009B4820 & 1) {
        w = t->work;
        side = w->side;
        teams[side].w18 |= 1;
        func_0017DAC0(t);
    }
}

int func_00171AB0(int id);
unsigned short func_00171B30(int port, int which);
void func_00160FD0(FTR *p);
void func_0017D830(MEMSTATE *w);

/* a side's members wait in their places until a button is pressed */
void func_0017DF70(TASK *t)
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
        k = func_00171AB0(i);
        keys |= func_00171B30(k, 2);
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
            p->b140 |= 60;
        } else {
            p->b140 &= 195;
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
                p->w242 = 87;
                p->b246 = 5;
            } else {
                p->w242 = 0;
                p->b246 = 2;
            }
            func_00160FD0(p);
            p->x = D_00363E60[side][i];
            p->y = 672;
            switch (side) {
            case 0:
                p->b140 |= 2;
                break;
            case 1:
                p->b140 &= 253;
                break;
            }
        }
        teams[side].w18 |= 2;
    }
    func_0017D830(w);
    if (teams[side].w18 & 2) {
        if (D_009BB838[side]) {
            if (*(unsigned short *)D_009BB838 == 0xFFFF) {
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
                func_0017D950(w);
                func_0017DAC0(t);
                teams[side].w18 = 0;
                func_0031F460(side, 0);
                D_01D4D918 |= 2;
            }
        } else {
            D_009BB838[side] = 255;
        }
    }
}

extern short D_009BDA30;
extern unsigned char sides_in_play;
void func_0012FE90(unsigned int id, int b);

/* the round's end for the side's member on the floor: its pose for the win or the loss */
/* the round's end for the side's member on the floor: its pose for the win or the loss */
void func_0017E2D0(TASK *t)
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
    D_009BB838[side] = 0;
    m = teams[side].t84;
    p = m->work;
    p->fl[2] &= ~0x08000000;
    p->l624 &= ~0x2600;
    func_0017D830(w);
    for (i = 0; i < teams[w->side].members; i++) {
        w->next[i] = w->ask2[i];
        w->ask2[i] = 255;
    }
    func_0017D950(w);
    if (!(D_01D4D918 & 32)) {
        return;
    }
    if (p->b1264 & 128) {
        if (0) {            /* a bra over nothing: some code left out */
        }
        if (p->w236 >= 299 && p->w236 <= 301) {
            D_009BB838[side] = 255;
            func_0017D950(w);
            func_0017DAC0(t);
        }
    } else {
        if (p->w236 == 0 || D_009BDA30 < 0) {
            o = func_0018A010(p->l220);
            if (teams[side].b6) {
                c = 1;
            } else {
                c = 0;
            }
            if (c) {
                p->b1414 = 2;
                p->w242 = 262;
                p->w242 += func_0018E400(2, (int)p->l220, (unsigned short)p->w234);
                func_0012FE90(p->l220, 0);
            } else {
                p->b1414 = 3;
                p->w242 = 266;
                p->w242 += func_0018E400(3, p->l220, (unsigned short)p->w234);
            }
            p->b246 = 255;
            w->next[(p->l220 & 48) >> 4] = 1;
            func_0017D950(w);
            func_0017DAC0(t);
        }
    }
}

/* the side's member waits for a button after its pose */
void func_0017E540(TASK *t)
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
    m = teams[side].t84;
    p = m->work;
    if (n > 1) {
        if (!(p->b1264 & 128)) {
            k = func_00171AB0(side);
            keys = func_00171B30(k, 2);
        }
    } else {
        k = func_00171AB0(side);
        keys = func_00171B30(k, 2);
    }
    func_0017D830(w);
    if (keys & 7936) {
        D_01D4D918 |= 64;
    }
    if ((teams[side].w18 & 1) || (teams[side].w18 & 2)) {
        D_009BB838[side] = 255;
    }
    if (*(unsigned short *)D_009BB838 == 0xFFFF) {
        D_01D4D918 |= 64;
    }
}

void func_0017E6D0(TASK *t)
{
}

TASK *func_00189F20(unsigned int id);
void func_00186E70(FTR *p);
short func_00149DF0(FTR *p);
void func_0016ABF0(FTR *p);
void func_00185FB0(FTR *p);

/* the fighter of a member's task: the action asked for, then its frame */
void func_0017E6E0(TASK *t)
{
    TASK *m;
    FTR *q;
    FTR *p;
    short r;

    q = t->work;
    m = func_00189F20(q->l220);
    p = m->work;
    func_00186E70(p);
    r = func_00149DF0(p);
    if (r != -1) {
        p->w240 = r;
        func_0016ABF0(p);
    }
    if (r == -1) {
        if (p->w242 != 0xFFFF) {
            p->w240 = p->w242;
            func_0016ABF0(p);
            p->w242 = 0xFFFF;
        }
    }
    func_00185FB0(p);
}

void func_0017E780(TASK *t)
{
}
