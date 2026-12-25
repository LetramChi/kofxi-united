/* hitreact.c - how a fighter reacts to a hit: the reaction's row in the table of reactions
 * (by the attack's level, the kind of hit and the fighter's state), the throws that may be
 * escaped, ...
 * From kofxi-atomiswave's src/game/hitreact.c, the same game on another board. */
#include "game/kofxi.h"
#include "game/lib.h"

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
    char x652[208];             /* 652 */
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
    int l1296;                 /* 1296 */
    char unk1300[4];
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
    char unk6[1];
    unsigned char b7;            /* 7 */
    char unk8[4];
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

unsigned char func_00189E50(unsigned int id);
FTR *func_0018A010(unsigned int id);
extern short *D_009BB840;               /* the table of reactions */

void func_0033AB40(void);

extern unsigned char D_0092F35B;

unsigned char func_0033A9B0(FTR *p, HIT *h, unsigned char k);

void func_001800F0(FTR *p)
{
    p->fl[2] &= ~0x7E0000;
    p->fl[2] |= 0x60000;
}

void func_00180120(FTR *p)
{
    p;
}

/* the flags of a throw that was escaped */
void func_00180130(FTR *p)
{
    FTR *q;

    q = p->p1304;
    if (p->l1328 & 1024) {
        p->fl[2] |= 5632;
    } else if (p->l1328 & 2048) {
        p->fl[2] |= 6656;
    }
}

void func_00180170(FTR *p)
{
    p->b860 = 0;
    p->b861 = 0;
    p->b863 = 0;
    p->b876 = 0;
    p->b877 = 0;
    p->b879 = 0;
}

/* a throw of the commands 28 to 30: escaped (it marks the fighter) or not (kind 2) */
short func_00180190(FTR *p, HIT *h)
{
    unsigned char c;
    short r;
    FTR *q;

    r = -1;
    q = p->p1304;
    c = h->kind;
    switch (c -= 28) {
    case 0:
        if (q->b640 & 128) {
            h->kind = 2;
        } else {
            p->l1328 |= 1024;
        }
        break;
    case 1:
        if (q->b640 & 64) {
            h->kind = 2;
        } else {
            p->l1328 |= 1024;
        }
        break;
    case 2:
        p->l1328 |= 2048;
        break;
    }
    func_0033AB40();
    return r;
}

/* 1 if a fighter may escape the throw of the commands 28 to 30 */
short func_00180230(FTR *p, FTR *q, unsigned char c)
{
    short r;

    r = 0;
    switch (c -= 28) {
    case 0:
        if (!(q->b640 & 128)) {
            r = 1;
        }
        break;
    case 1:
        if (!(q->b640 & 64)) {
            r = 1;
        }
        break;
    case 2:
        r = 1;
        break;
    }
    return r;
}

#ifdef KOFXI_PORT
int training_counter(int side, const void *who);                /* port/src/training.c */
#endif

/* the reaction to a hit: its row in the table, by level (32 to 111), kind and state */
short func_001802A0(FTR *p, HIT *h)
{
    unsigned short c;
    unsigned char k;
    unsigned char n;
    short u;
    unsigned short v;
    FTR *q;
    

    u = 0;
    v = 0;
    c = h->lvl;
    p->l1328 &= ~0x10000;
    if (c < 32) {
        return -1;
    }
    if (c >= 112) {
        goto out;           /* a jump to the next line: SHC keeps the bra */
out:
        return -1;
    }
    v = c * 60;
    c = h->kind;
    if (c >= 7 && c <= 14) {
        if (c == 10 || c == 14) {
            switch ((p->l1336 & 0xF0000) >> 16) {
            case 2:
            case 6:
                v += 9;
                break;
            case 3:
            case 7:
                v += 12;
                break;
            default:
                v += 9;
                break;
            }
            if (p->b1264 & 128) {
                v += 2;
            } else if (p->b1264 & 64) {
                v += 1;
            }
            return D_009BB840[(unsigned short)v];
        }
        if (c >= 11) {
            c = 5;
        } else {
            c = 2;
        }
    }
    k = c;
    if (k < 5) {
        func_0033AB40();
        n = func_0033A9B0(p, h, k);
        PORT_ONLY(if ((n == 1 || n == 2) && training_counter((p->l220 & 12) >> 2, p)) n += 2;)
        if (n == 3 || n == 4) {
            p->l1328 |= 0x10000;
            teams[func_00189E50(p->l220)].flags |= 4;
            q = p->p1304;
            q->fl[2] |= 0x400000;
        }
        v += (n - 1) * 15;
        if (p->b1264 & 128) {
            v += 5;
            return D_009BB840[(unsigned short)v];
        }
        if (p->b1264 & 64) {
            v += 4;
            return D_009BB840[(unsigned short)v];
        }
        if (p->p1304->fl[1] & 4096) {
            v += 2;
        }
        if (p->fl[0] & 8) {
            v += 1;
        }
        return D_009BB840[(unsigned short)v];
    } else {
        n = func_0033A9B0(p, h, k);
        PORT_ONLY(if (n == 5 && training_counter((p->l220 & 12) >> 2, p)) n = 6;)
        if (n == 6) {
            v += 30;
            p->l1328 |= 0x10000;
            teams[func_00189E50(p->l220)].flags |= 4;
            q = p->p1304;
            q->fl[2] |= 0x400000;
        }
        v += 6;
        if (p->b1264 & 128) {
            v += 2;
        } else if (p->b1264 & 64) {
            v += 1;
        }
        return D_009BB840[(unsigned short)v];
    }
    return -1;
}

/* the reaction to a hit: the throws of the commands 27 to 31 first, then the table */
short func_00180640(FTR *p, HIT *h)
{
    unsigned char c;
    short r;

    r = -1;
    c = h->kind;
    if (c >= 27 && c <= 31) {
        r = func_00180190(p, h);
    }
    if (!(p->l1328 & 3072)) {
        r = func_001802A0(p, h);
    }
    return r;
}

/* the hit of a fighter that is let go: its member hits it, kind 5 */
void func_001806C0(FTR *p)
{
    FTR *m;
    HIT *h;

    h = &p->h;
    m = func_0018A010(p->l220);
    h->b0 = 1;
    h->lvl = 53;
    h->b3 = 0;
    h->att = m;
    h->id = m->l220;
    h->kind = 5;
    if (!p->p1304) {
        p->p1304 = m;
    }
    if (!p->p1308) {
        p->p1308 = m;
    }
}

short func_0018A250(unsigned char side);
TASK *func_00189F20(unsigned int id);
TASK *func_00189F60_2(unsigned int id);
void func_0015C870(int code, int a, ...);   /* send a message to the game */
void func_0014E3F0(int n, FTR *p);
int func_00171AB0(int id);
short func_00171B30(int port, int which);
int func_0015F070(void *mot, int on);

/* a slow-down, per side (memstate.c) */
typedef struct {
    char on;                    /* 0 */
    char unk1[15];
    int l16;                   /* 16 */
    char unk20[16];
} SLOWDOWN;
extern SLOWDOWN D_009B4078[4];
extern unsigned char D_0092F35A_2;        /* the board's setting: 1 = the round ends with the last member */
extern unsigned int D_01D4D918;

/* the reaction that ends a member (out of the round), a stun, a guard crush or a dizzy */
short func_00180740(FTR *p)
{
    int u12;
    short r;
    char c;
    unsigned short w;
    int k;

    r = -1;
    if ((p->b1264 & 128)) {
        if (!(p->fl[2] & 0x10000)) {
            if (D_0092F35A_2 == 0) {
                if (!(func_0018A250((p->l220 & 12) >> 2) + teams[(p->l220 & 12) >> 2].members)) {
                    D_01D4D918 |= 128;
                }
            } else {
                D_01D4D918 |= 128;
            }
            if (!p->h.att) {
                func_001806C0(p);
            }
            k = 271;
            D_009B4078[func_00189E50(p->l220)].l16 = k;
            func_0015C870(262, (int)func_00189F60_2(p->l220), (unsigned short)k >> 16, (unsigned short)k);
            func_0014E3F0(767, p);
            p->fl[2] |= 0x10000;
            if ((p->fl[2] & 3072) && p->y >= 672) {
                if (p->fl[0] & 28) {
                    r = 302;
                    p->w1292 = r;
                } else {
                    r = 301;
                    p->w1292 = r;
                }
                return r;
            } else if (p->h.lvl >= 111) {
                if (p->w1292 < 304) {
                    r = 322;
                    p->w1292 = r;
                }
                return r;
            }
            r = func_00180640(p, &p->h);
            p->w1292 = r;
            return r;
        }
    }
    if ((p->b1264 & 64)) {
        if (!(p->fl[2] & 256)) {
            if (!p->h.att) {
                func_001806C0(p);
            }
            teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].stun = 112;
            p->w1210 = 240;
            p->w1212 = 0;
            p->fl[2] |= 256;
            r = func_001802A0(p, &p->h);
            p->w1292 = r;
            p->w1410 = 300;
            p->w922 = 600;
            return r;
        }
    }
    if ((p->fl[2] & 384) == 384) {
        if (w = func_00171B30(func_00171AB0(p->l220), 2)) {
            func_0015F070(&p->mot[0], 1);
            p->w1410 -= 4;
        }
        if (D_01D4D918 & 0x10100) {
            p->w1410 = 0;
        }
        if (p->w1410-- < 0) {
            p->w1410 = -1;
            p->b1264 &= 191;
            p->fl[2] &= ~256;
            p->fl[2] &= ~128;
            return 0;
        }
    }
    if ((p->b1264 & 32)) {
        if (!(p->fl[2] & 32)) {
            teams[(p->l220 & 12) >> 2].flags |= 1;
            teams[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].guard = 112;
            p->w1220 = 0;
            if (p->y >= 672) {
                p->fl[2] |= 32;
                r = 292;
            } else {
                r = 322;
            }
            p->w1292 = r;
            p->b1264 &= 223;
            func_0015C870(257, (int)func_00189F20(p->l220), p->w892, p->w894, p->b897, 1);
            return r;
        }
    }
    return -1;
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

/* the state a fighter goes to after a hit (from the member's state, or the one it asked for) */
unsigned char func_00180BA0(FTR *p)
{
    MEMSTATE *q;
    unsigned char side;
    unsigned char mem;
    unsigned char c;

    side = (p->l220 & 12) >> 2;
    mem = (p->l220 & 48) >> 4;
    q = teams[side].t88->work;
    if (p->b246 == 255) {
        c = q->cur[mem];
    } else {
        c = p->b246;
        p->b246 = 255;
    }
    switch (c) {
    case 0:
    case 2:
    case 3:
    case 10:
    case 12:
        c = 2;
        break;
    case 1:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 11:
    case 13:
    default:
        break;
    }
    return c;
}

/* puts a fighter in the state 0 for a few frames after a hit (or takes it out of it) */
void func_00180C40(FTR *p, unsigned char a, unsigned char b)
{
    switch (a) {
    case 0:
        if (p->fl[2] & 0x08000000) {
            p->b246 = p->b1407;
        }
        p->l624 &= ~0x600;
        p->fl[2] &= ~0x08000000;
        break;
    default:
        if (b) {
            p->l624 &= ~0x600;
            if (b & 64) {
                p->b1406 = 0;
                p->l624 |= 1024;
            } else if (b & 12) {
                p->b1406 = 1;
            } else if (b & 3) {
                p->b1406 = 1;
            } else if (b & 48) {
                p->b1406 = 1;
            } else {
                p->b1406 = 1;
                p->l624 |= 1024;
            }
            p->fl[2] |= 0x08000000;
            p->b1407 = func_00180BA0(p);
            if (p->b1407 == 0) {
                p->b1407 = 2;
            }
            p->b246 = 0;
            if (!p->b1406) {
                p->l624 |= 512;
                p->b1406 = -1;
            }
        } else {
            p->l624 &= ~0x600;
            p->fl[2] |= 0x08000000;
            p->l624 |= 1024;
            p->b1407 = func_00180BA0(p);
            if (p->b1407 == 0) {
                p->b1407 = 2;
            }
            p->b246 = 0;
            if (!p->b1406) {
                p->l624 |= 512;
                p->b1406 = -1;
            }
        }
        break;
    }
}

/* character 38's message when it is hit in the state 1 */
void func_00180E00(FTR *p, unsigned char c)
{
    if (p->w234 == 38 && c == 1) {
        func_0015C870(224, (int)func_00189F20(p->l220), 0, 120);
    }
    p->b247 = 0;
}

void func_001899A0(FTR *p);
void func_0017EA30(FTR *p);
void func_001A0E50(FTR *p, int win);
void func_0012FE90(unsigned int id, int b);
void func_00185FC0(FTR *p);
void func_00168240(FTR *p, unsigned short m);
short func_0017FE30(FTR *p, char a, unsigned char b, unsigned short *out);
short func_0017FED0(FTR *p, char a, unsigned char b, unsigned short *out);
void func_00180070(FTR *p);
void func_001800D0(FTR *p);
void func_0017F860(FTR *p, unsigned short fl);

/* a throw: the one thrown takes its action from the thrower's table and is linked to it; the
 * thrower takes its own action */
short func_00180E60(FTR *p)
{
    unsigned short f;
    short r;
    FTR *q;
    unsigned char c;

    f = 0;
    r = -1;
    if (p->b876 == 2) {
        q = p->p884;
        p->fl2[0] &= ~3072;
        func_001899A0(p);
        c = p->b247;
        func_0017EA30(p);
        p->w242 = 0xFFFF;
        p->l624 &= ~0x124800;
        p->p1304 = q;
        p->p1308 = q;
        if (p->w932 & 512) {
            p->w932 |= 256;
        }
        r = func_0017FED0(p->p1308, 1, p->b877, &f);
        if (!(f & 512)) {
            if (p->b878 & 64) {
                p->b140 &= 253;
            } else {
                p->b140 |= 2;
            }
        }
        p->l1328 &= ~0x100000;
        if (p->b877 == 1) {
            p->l1328 |= 0x100000;
        }
        p->w1292 = r;
        if (r != -1) {
            func_00180120(p);
            func_00180E00(p, c);
        }
        p->l1328 |= 1;
        p->b1406 = 0;
        p->b1405 = 0;
        func_00180C40(p, p->b1405, 0);
        func_00180170(p);
        p->w1332 = f & ~0x40;
        func_0017F860(p, p->w1332);
        func_001A0E50(q, 1);
        func_0012FE90(p->l220, 1);
        p->b650 = 0;
        return r;
    } else if (p->b860 == 2) {
        q = p->p868;
        if (!(q->l220 & 768)) {
            func_00180170(p);
            return -1;
        }
        func_00185FC0(p);
        func_00180070(p);
        p->p1304 = q;
        p->p1308 = q;
        func_0012FE90(p->l220, 0);
        p->b650 = 0;
        if ((r = func_0017FE30(p, 1, p->b872, &f)) != -1) {
            func_001800D0(p);
            func_00168240(p, r);
        }
        p->b1406 = 0;
        p->b1405 = 0;
        func_00180C40(p, p->b1405, 0);
        func_00180170(p);
        return r;
    }
    return -1;
}

void syMemCopy(void *d, void *s, unsigned int n);
void func_0017E850(void);
int func_0017FDD0(FTR *p, unsigned char c);
int func_0017FBA0(FTR *p, int which, int k);
void func_0018B4F0(FTR *p);
char func_0018B570(FTR *p);
void func_0018C780(FTR *p, unsigned char kind);
void func_0012EFA0(void *a, int b, int c);
void func_001619D0(void *s, int k);

/* a fighter takes the hit kept for it, or ends the throw it makes */
short func_001810E0(FTR *p)
{
    unsigned short w = 0;
    short r = -1;
    int n;
    unsigned char s2;
    unsigned char s1;
    int t;
    FTR *q;
    FTR *a;
    unsigned char lvl;
    unsigned char tbl[8] = {0, 1, 2, 0, 0, 1, 2, 0};

    p->b1259 = 0;
    if (p->b860 == 1) {
        func_00185FC0(p);
    }
    if (p->b876 == 1) {
        q = p->p884;
        p->fl2[0] &= ~0xC00;
        func_001899A0(p);
        lvl = p->b247;
        p->b877 &= 127;
        syMemCopy(&p->h, &p->b876, 16);
        p->p1304 = q;
        if (p->b878 & 32) {
            p->b1259 = 1;
        }
        if (p->b877 != 111) {
            func_0017EA30(p);
            p->w242 = 0xFFFF;
            p->l624 &= 0xFFEDB7FF;
        }
        switch (p->b878 & 3) {
        case 0:
            p->l1328 &= ~192;
            p->b140 &= 127;
            break;
        case 1:
            p->l1328 |= 64;
            break;
        case 2:
            p->l1328 |= 128;
            break;
        case 3:
            p->b140 |= 128;
            break;
        }
        if (p->b877 != 111) {
            if (p->b878 & 4) {
                p->l1328 |= 256;
            }
            s1 = p->b140 & 2;
            s2 = q->b140 & 2;
            if (s1 == s2) {
                if (p->b140 & 128) {
                    p->b140 &= 127;
                } else {
                    p->b140 |= 128;
                }
            }
            p->b1406 = 1;
        }
        if (q->b647 & 1) {
            p->fl2[1] |= 0x20000000;
        } else {
            p->fl2[1] &= ~0x20000000;
        }
        if (p->b877 >= 112) {
            a = func_0018A010(p->l220);
            if (p->b860 == 1) {
                if (p->l864 == p->l880) {
                    p->b877 = 48;
                    syMemCopy(&p->h, &p->b876, 16);
                    func_0017E850();
                }
            }
        }
        if (p->b877 >= 112) {
            p->p1308 = q;
            switch ((unsigned char)func_0017FDD0(p->p1308, p->b888)) {
            case 0:
                r = func_0017FED0(p->p1308, 0, p->b877 - 112, &w);
                if (!(w & 512)) {
                    if (p->b140 & 128) {
                        p->b140 &= 127;
                    }
                    if (p->b878 & 64) {
                        p->b140 &= 253;
                    } else {
                        p->b140 |= 2;
                    }
                }
                p->w1292 = r;
                break;
            case 1:
            case 2:
                p->l1328 |= 1024;
                break;
            case 3:
                p->l1328 |= 2048;
                break;
            default:
                break;
            }
            p->b1405 = func_0017FBA0(p, 0, 0);
            p->w922 += 2;
        } else if (p->b877 == 111) {
            r = -1;
            p->l1328 |= 4096;
            p->b1405 = 0;
        } else {
            r = func_00180640(p, (HIT *)&p->b876);
            p->w1292 = r;
            p->b1405 = func_0017FBA0(p, 0, 1);
        }
        if (p->l1328 & 1024) {
            func_0018B4F0(p);
            if (func_0018B570(p)) {
                if (p->b140 & 128) {
                    p->b140 &= 127;
                } else {
                    p->b140 |= 128;
                }
            }
            func_00180130(p);
            func_0018C780(p, 1);
            p->b1406 = 1;
            p->b1405 = func_0017FBA0(p, 0, 2);
            func_00180C40(p, p->b1405, 0);
            func_00180170(p);
            p->w1332 = 0;
            func_0017F860(p, p->w1332);
            if (!(p->b878 & 16)) {
                func_0015C870(257, (int)func_00189F20(p->l220), p->w892, p->w894, p->b897, 0);
            }
            return r;
        }
        if (p->l1328 & 2048) {
            p->b140 &= 127;
            func_00180130(p);
            func_0018C780(p, 2);
            p->b1406 = 0;
            p->b1405 = func_0017FBA0(p, 0, 0);
            func_00180C40(p, p->b1405, 0);
            func_00180170(p);
            if (!(p->b878 & 16)) {
                if (q->p1500) {
                    t = (int)q->p1500;
                } else {
                    t = (int)func_00189F60_2(p->l220);
                }
                func_0015C870(257, t, p->w892, p->w894, p->b897, 0);
            }
        } else {
            if (r != -1) {
                func_00180130(p);
                func_00180E00(p, lvl);
                teams[(q->l220 & 12) >> 2].b7++;
            }
            func_001A0E50(q, 0);
            func_0012FE90(p->l220, 1);
            p->b650 = 0;
            if (p->l1328 & 4096) {
                func_0018C780(p, 0);
                p->b1405 = 0;
                func_00180C40(p, p->b1405, 0);
                func_00180170(p);
                if (n = (unsigned char)((q->b639 & 240) >> 4)) {
                    func_0012EFA0(&p->x652[0], 1, ((q->b639 & 240) >> 4) + 1);
                    func_0015C870(258, (int)func_00189F20(p->l220), n);
                } else {
                    func_0012EFA0(&p->x652[0], 1, 0);
                }
            } else {
                func_0018C780(p, 0);
                func_00180C40(p, p->b1405, w);
                func_00180170(p);
                n = (unsigned char)((q->b639 & 240) >> 4);
                if (p->b1405) {
                    p->w1332 = w;
                } else {
                    p->w1332 = w & ~0x40;
                }
                func_0017F860(p, p->w1332);
                if (!(p->b878 & 8)) {
                    if (q->p1500) {
                        t = (int)q->p1500;
                    } else {
                        t = (int)func_00189F60_2(p->l220);
                    }
                    func_0015C870(256, t, p->w892, p->w894, p->b897, (q->b638 & 112) >> 4, (unsigned char)n);
                }
                if (n = (unsigned char)n) {
                    func_0012EFA0(&p->x652[0], 1, ((q->b639 & 240) >> 4) + 1);
                    func_0015C870(258, (int)func_00189F20(p->l220), n);
                } else {
                    func_0012EFA0(&p->x652[0], 1, 0);
                }
                if (p->b1405) {
                    func_001619D0(p->x1528, tbl[p->b897]);
                }
            }
            return r;
        }
    }
    if (p->b860 == 1) {
        q = p->p868;
        if (!(q->l220 & 768)) {
            func_00180170(p);
            return -1;
        }
        if (p->b647 & 2) {
            p->fl2[1] &= ~0x10000000;
        } else {
            p->fl2[1] |= 0x10000000;
        }
        p->l624 &= ~0x600;
        p->p1304 = q;
        func_0012FE90(p->l220, 0);
        p->b650 = 0;
        p->b1406 = 0;
        p->b872 &= 127;
        if (p->b872 != 111) {
            if (p->b872 >= 112) {
                p->p1308 = p->p868;
                switch ((unsigned char)func_0017FDD0(p, p->b861)) {
                case 0:
                    r = func_0017FE30(p, 0, p->b872 - 112, &w);
                    break;
                default:
                    break;
                }
            }
            func_001800F0(p);
            if (!func_00180230(p->p868, p, p->b861)) {
                p->fl[2] |= 0x80000;
                if (p->b872 >= 112) {
                    p->w922++;
                }
            }
            p->b1405 = func_0017FBA0(p, 1, 0);
            func_00180C40(p, p->b1405, 0);
        }
        func_00180170(p);
        return r;
    }
    return -1;
}

/* turns a fighter and the one it holds round, once */
short func_00181A20(FTR *p)
{
    FTR *q;

    if (p->l1328 & 0x100000) {
        q = p->p1308;
        if (q) {
            if (q->fl2[1] & 0x20000) {
                if (p->b140 & 2) {
                    p->b140 &= 253;
                } else {
                    p->b140 |= 2;
                }
                if (q->b140 & 2) {
                    q->b140 &= 253;
                } else {
                    q->b140 |= 2;
                }
                q->fl2[1] &= ~0x20000;
            }
        }
    }
    return -1;
}

unsigned char func_0017F730(FTR *p);
void func_00187060(FTR *p);
void func_00182D40(FTR *p, int on);

/* a fighter's frame of reactions: drops who left, turns it round, the throws, the hits */
short func_00181AC0(FTR *p)
{
    FTR *o;
    short r = -1;
    short k;

    o = p;
    if (func_0017F730(o->p1304)) {
        o->p1304 = 0;
    }
    if (func_0017F730(o->p1308)) {
        o->p1308 = 0;
    }
    if (o->l1328 & 0x40000) {
        if (o->b140 & 128) {
            o->b140 &= 127;
        } else {
            o->b140 |= 128;
        }
        o->l1328 &= ~0x40000;
    }
    if (o->l1328 & 0x80000) {
        if (o->b140 & 2) {
            o->b140 &= 253;
        } else {
            o->b140 |= 2;
        }
        o->l1328 &= ~0x80000;
    }
    if (!(o->fl[2] & 0x08000000)) {
        func_00182D40(o, 1);
    }
    if ((k = func_00180E60(o)) != -1) {
        r = k;
        o->fl2[1] &= ~0x40000000;
        if (!D_0092F35B) {
            if (o->fl[0] & 0x1000000) {
                o->fl2[1] |= 0x40000000;
            } else if (o->fl[0] & 0x2000000) {
                o->fl2[1] |= 0x40000000;
            } else if (o->w236 == 293) {
                o->fl2[1] |= 0x40000000;
            }
        }
    }
    if ((k = func_001810E0(o)) != -1) {
        r = k;
    }
    func_00187060(o);
    if ((k = func_00180740(o)) != -1) {
        r = k;
    }
    return r;
}

short func_001601A0(void *x);

int func_00181CD0(FTR *p)
{
    return 0;
}

int func_00181CE0(FTR *p)
{
    return func_001601A0(&p->mot[0]);
}

int func_00181D10(FTR *p)
{
    FTR *q;

    q = p->p1308;
    if (!q) {
        return 1;
    }
    return func_001601A0(&q->mot[0]);
}

int func_00181D40(FTR *p)
{
    if (p->fl2[0] & 32) {
        return 1;
    }
    return 0;
}
