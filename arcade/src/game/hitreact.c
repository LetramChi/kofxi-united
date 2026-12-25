/* hitreact.c - how a fighter reacts to a hit: the reaction's row in the table of reactions
 * (by the attack's level, the kind of hit and the fighter's state), the throws that may be
 * escaped, ...
 * @base 8C0AC80C */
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
    unsigned long l624;         /* 624 */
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
    long l864;                  /* 864 */
    struct ftr *p868;           /* 868: who it throws */
    unsigned char b872;         /* 872: the throw's row */
    char unk873[3];
    unsigned char b876;         /* 876: 2 while it is thrown */
    unsigned char b877;         /* 877 */
    unsigned char b878;         /* 878 */
    unsigned char b879;         /* 879 */
    long l880;                  /* 880 */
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
    unsigned char b1264;        /* 1264: 128 out of the round */
    char unk1265[27];
    short w1292;                /* 1292 */
    char unk1294[2];
    long l1296;                 /* 1296 */
    char unk1300[4];
    struct ftr *p1304;          /* 1304: who hit it */
    struct ftr *p1308;          /* 1308 */
    HIT h;                      /* 1312: the hit it takes */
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
    char unk6;
    unsigned char b7;           /* 7 */
    char unk8[4];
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

unsigned char f_8C0A3644(unsigned long id);
FTR *f_8C0A3836(unsigned long id);
extern short *g_8C12C06C;               /* the table of reactions */

void f_8C0AC80C(FTR *p)
{
    p->fl[2] &= ~0x7E0000;
    p->fl[2] |= 0x60000;
}

void f_8C0AC834(FTR *p)
{
    p;
}

/* the flags of a throw that was escaped */
void f_8C0AC848(FTR *p)
{
    FTR *q;

    q = p->p1304;
    if (p->l1328 & 1024) {
        p->fl[2] |= 5632;
    } else if (p->l1328 & 2048) {
        p->fl[2] |= 6656;
    }
}

void f_8C0AC8A4(FTR *p)
{
    p->b860 = 0;
    p->b861 = 0;
    p->b863 = 0;
    p->b876 = 0;
    p->b877 = 0;
    p->b879 = 0;
}

/* a throw of the commands 28 to 30: escaped (it marks the fighter) or not (kind 2) */
short f_8C0AC8EA(FTR *p, HIT *h)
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
    return r;
}

/* 1 if a fighter may escape the throw of the commands 28 to 30 */
short f_8C0AC994(FTR *p, FTR *q, unsigned char c)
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
int training_counter(long side, const void *who);               /* port/src/training.c */
#endif

/* the reaction to a hit: its row in the table, by level (32 to 111), kind and state */
short f_8C0AC9FC(FTR *p, HIT *h)
{
    unsigned char c;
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
            return g_8C12C06C[(unsigned short)v];
        }
        if (c >= 11) {
            c = 5;
        } else {
            c = 2;
        }
    }
#ifdef KOFXI_PORT
    if ((c == 1 || c == 2 || c == 5) && training_counter((p->l220 & 12) >> 2, p)) {
        c = c == 5 ? 6 : c + 2;
    }
#endif
    if (c <= 4) {
        if (c == 3 || c == 4) {
            p->l1328 |= 0x10000;
            g_8C27CBA4[f_8C0A3644(p->l220)].flags |= 4;
            q = p->p1304;
            q->fl[2] |= 0x400000;
        }
        v += (unsigned short)(c - 1) * 15;
        if (p->b1264 & 128) {
            v += 5;
            return g_8C12C06C[(unsigned short)v];
        }
        if (p->b1264 & 64) {
            v += 4;
            return g_8C12C06C[(unsigned short)v];
        }
        if (p->p1304->fl[1] & 4096) {
            v += 2;
        }
        if (p->fl[0] & 8) {
            v += 1;
        }
        return g_8C12C06C[(unsigned short)v];
    } else {
        if (c == 6) {
            v += 30;
            p->l1328 |= 0x10000;
            g_8C27CBA4[f_8C0A3644(p->l220)].flags |= 4;
            q = p->p1304;
            q->fl[2] |= 0x400000;
        }
        v += 6;
        if (p->b1264 & 128) {
            v += 2;
        } else if (p->b1264 & 64) {
            v += 1;
        }
        return g_8C12C06C[(unsigned short)v];
    }
    return -1;
}

/* the reaction to a hit: the throws of the commands 27 to 31 first, then the table */
short f_8C0ACD14(FTR *p, HIT *h)
{
    unsigned char c;
    short r;

    r = -1;
    c = h->kind;
    if (c >= 27 && c <= 31) {
        r = f_8C0AC8EA(p, h);
    }
    if (!(p->l1328 & 3072)) {
        r = f_8C0AC9FC(p, h);
    }
    return r;
}

/* the hit of a fighter that is let go: its member hits it, kind 5 */
void f_8C0ACD70(FTR *p)
{
    FTR *m;
    HIT *h;

    h = &p->h;
    m = f_8C0A3836(p->l220);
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

short f_8C0A3A60(unsigned char side);
TASK *f_8C0A377A(unsigned long id);
TASK *f_8C0A37B8(unsigned long id);
void f_8C0C6338(long code, long a, ...);   /* send a message to the game */
void f_8C0A2060(long n, FTR *p);
long f_8C07A3E2(long id);
unsigned short f_8C07A47E(long port, long which);
long f_8C0826E4(void *mot, long on);

/* a slow-down, per side (memstate.c) */
typedef struct {
    char on;                    /* 0 */
    char unk1[15];
    long l16;                   /* 16 */
    char unk20[16];
} SLOWDOWN;
extern SLOWDOWN g_8C35BDEC[4];
extern unsigned char g_8C369E12;        /* the board's setting: 1 = the round ends with the last member */
extern unsigned long g_8C35BF24;

/* the reaction that ends a member (out of the round), a stun, a guard crush or a dizzy */
short f_8C0ACDEC(FTR *p)
{
    long u12;
    short r;
    char c;
    unsigned short w;
    long k;

    r = -1;
    if ((p->b1264 & 128)) {
        if (!(p->fl[2] & 0x10000)) {
            if (g_8C369E12 == 1) {
                if (!(f_8C0A3A60((p->l220 & 12) >> 2) + g_8C27CBA4[(p->l220 & 12) >> 2].members)) {
                    g_8C35BF24 |= 128;
                }
            } else {
                g_8C35BF24 |= 128;
            }
            if (!p->h.att) {
                f_8C0ACD70(p);
            }
            k = 271;
            g_8C35BDEC[f_8C0A3644(p->l220)].l16 = k;
            f_8C0C6338(262, (long)f_8C0A37B8(p->l220), (unsigned short)k >> 16, (unsigned short)k);
            f_8C0A2060(767, p);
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
            r = f_8C0ACD14(p, &p->h);
            p->w1292 = r;
            return r;
        }
    }
    if ((p->b1264 & 64)) {
        if (!(p->fl[2] & 256)) {
            if (!p->h.att) {
                f_8C0ACD70(p);
            }
            g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].stun = 112;
            p->w1210 = 240;
            p->w1212 = 0;
            p->fl[2] |= 256;
            r = f_8C0AC9FC(p, &p->h);
            p->w1292 = r;
            p->w1410 = 300;
            p->w922 = 600;
            return r;
        }
    }
    if ((p->fl[2] & 384) == 384) {
        if (w = f_8C07A47E(f_8C07A3E2(p->l220), 2)) {
            f_8C0826E4(&p->mot[0], 1);
            p->w1410 -= 4;
        }
        if (g_8C35BF24 & 0x10100) {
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
            g_8C27CBA4[(p->l220 & 12) >> 2].flags |= 1;
            g_8C27CBA4[(p->l220 & 12) >> 2].team[(p->l220 & 48) >> 4].guard = 112;
            p->w1220 = 0;
            if (p->y >= 672) {
                p->fl[2] |= 32;
                r = 292;
            } else {
                r = 322;
            }
            p->w1292 = r;
            p->b1264 &= 223;
            f_8C0C6338(257, (long)f_8C0A377A(p->l220), p->w892, p->w894, p->b897, 1);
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
unsigned char f_8C0AD29C(FTR *p)
{
    MEMSTATE *q;
    unsigned char side;
    unsigned char mem;
    unsigned char c;

    side = (p->l220 & 12) >> 2;
    mem = (p->l220 & 48) >> 4;
    q = g_8C27CBA4[side].t88->work;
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
void f_8C0AD356(FTR *p, unsigned char a, unsigned char b)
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
            p->b1407 = f_8C0AD29C(p);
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
            p->b1407 = f_8C0AD29C(p);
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
void f_8C0AD548(FTR *p, unsigned char c)
{
    if (p->w234 == 38 && c == 1) {
        f_8C0C6338(224, (long)f_8C0A377A(p->l220), 0, 120);
    }
    p->b247 = 0;
}

void f_8C079130(FTR *p);
void f_8C0AAF3C(FTR *p);
void f_8C095918(FTR *p, long win);
void f_8C08D528(unsigned long id, long b);
void f_8C075974(FTR *p);
void f_8C07F47E(FTR *p, unsigned short m);
short f_8C0AC53C(FTR *p, char a, unsigned char b, unsigned short *out);
short f_8C0AC5E8(FTR *p, char a, unsigned char b, unsigned short *out);
void f_8C0AC774(FTR *p);
void f_8C0AC7EC(FTR *p);
void f_8C0ABF18(FTR *p, unsigned short fl);

/* a throw: the one thrown takes its action from the thrower's table and is linked to it; the
 * thrower takes its own action */
short f_8C0AD5A8(FTR *p)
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
        f_8C079130(p);
        c = p->b247;
        f_8C0AAF3C(p);
        p->w242 = 0xFFFF;
        p->l624 &= ~0x124800;
        p->p1304 = q;
        p->p1308 = q;
        if (p->w932 & 512) {
            p->w932 |= 256;
        }
        r = f_8C0AC5E8(p->p1308, 1, p->b877, &f);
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
            f_8C0AC834(p);
            f_8C0AD548(p, c);
        }
        p->l1328 |= 1;
        p->b1406 = 0;
        p->b1405 = 0;
        f_8C0AD356(p, p->b1405, 0);
        f_8C0AC8A4(p);
        p->w1332 = f & 0xFFBF;
        f_8C0ABF18(p, p->w1332);
        f_8C095918(q, 1);
        f_8C08D528(p->l220, 1);
        p->b650 = 0;
        return r;
    } else if (p->b860 == 2) {
        q = p->p868;
        if (!(q->l220 & 768)) {
            f_8C0AC8A4(p);
            return -1;
        }
        f_8C075974(p);
        f_8C0AC774(p);
        p->p1304 = q;
        p->p1308 = q;
        f_8C08D528(p->l220, 0);
        p->b650 = 0;
        if ((r = f_8C0AC53C(p, 1, p->b872, &f)) != -1) {
            f_8C0AC7EC(p);
            f_8C07F47E(p, r);
        }
        p->b1406 = 0;
        p->b1405 = 0;
        f_8C0AD356(p, p->b1405, 0);
        f_8C0AC8A4(p);
        return r;
    }
    return -1;
}

void syMemCopy(void *d, void *s, unsigned long n);
void f_8C0AAD5A(void);
long f_8C0AC4C2(FTR *p, unsigned char c);
long f_8C0AC298(FTR *p, long which, long k);
void f_8C0A4A78(FTR *p);
char f_8C0A4B16(FTR *p);
void f_8C0A55A4(FTR *p, unsigned char kind);
void f_8C0CF610(void *a, long b, long c);
void f_8C0849C8(void *s, long k);

/* a fighter takes the hit kept for it, or ends the throw it makes */
short f_8C0AD8AE(FTR *p)
{
    unsigned short w = 0;
    short r = -1;
    unsigned char n;
    unsigned char s2;
    unsigned char s1;
    long t;
    FTR *q;
    FTR *a;
    unsigned char lvl;
    unsigned char tbl[8] = {0, 1, 2, 0, 0, 1, 2, 0};

    p->b1259 = 0;
    if (p->b860 == 1) {
        f_8C075974(p);
    }
    if (p->b876 == 1) {
        q = p->p884;
        p->fl2[0] &= ~0xC00;
        f_8C079130(p);
        lvl = p->b247;
        p->b877 &= 127;
        syMemCopy(&p->h, &p->b876, 16);
        p->p1304 = q;
        if (p->b878 & 32) {
            p->b1259 = 1;
        }
        if (p->b877 != 111) {
            f_8C0AAF3C(p);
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
            a = f_8C0A3836(p->l220);
            if (p->b860 == 1) {
                if (p->l864 == p->l880) {
                    p->b877 = 48;
                    syMemCopy(&p->h, &p->b876, 16);
                    f_8C0AAD5A();
                }
            }
        }
        if (p->b877 >= 112) {
            p->p1308 = q;
            switch ((unsigned char)f_8C0AC4C2(p->p1308, p->b888)) {
            case 0:
                r = f_8C0AC5E8(p->p1308, 0, p->b877 + 144, &w);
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
            p->b1405 = f_8C0AC298(p, 0, 0);
            p->w922 += 2;
        } else if (p->b877 == 111) {
            r = -1;
            p->l1328 |= 4096;
            p->b1405 = 0;
        } else {
            r = f_8C0ACD14(p, (HIT *)&p->b876);
            p->w1292 = r;
            p->b1405 = f_8C0AC298(p, 0, 1);
        }
        if (p->l1328 & 1024) {
            f_8C0A4A78(p);
            if (f_8C0A4B16(p)) {
                if (p->b140 & 128) {
                    p->b140 &= 127;
                } else {
                    p->b140 |= 128;
                }
            }
            f_8C0AC848(p);
            f_8C0A55A4(p, 1);
            p->b1406 = 1;
            p->b1405 = f_8C0AC298(p, 0, 2);
            f_8C0AD356(p, p->b1405, 0);
            f_8C0AC8A4(p);
            p->w1332 = 0;
            f_8C0ABF18(p, p->w1332);
            if (!(p->b878 & 16)) {
                f_8C0C6338(257, (long)f_8C0A377A(p->l220), p->w892, p->w894, p->b897, 0);
            }
            return r;
        }
        if (p->l1328 & 2048) {
            p->b140 &= 127;
            f_8C0AC848(p);
            f_8C0A55A4(p, 2);
            p->b1406 = 0;
            p->b1405 = f_8C0AC298(p, 0, 0);
            f_8C0AD356(p, p->b1405, 0);
            f_8C0AC8A4(p);
            if (!(p->b878 & 16)) {
                if (q->p1500) {
                    t = (long)q->p1500;
                } else {
                    t = (long)f_8C0A37B8(p->l220);
                }
                f_8C0C6338(257, t, p->w892, p->w894, p->b897, 0);
            }
        } else {
            if (r != -1) {
                f_8C0AC848(p);
                f_8C0AD548(p, lvl);
                g_8C27CBA4[(q->l220 & 12) >> 2].b7++;
            }
            f_8C095918(q, 0);
            f_8C08D528(p->l220, 1);
            p->b650 = 0;
            if (p->l1328 & 4096) {
                f_8C0A55A4(p, 0);
                p->b1405 = 0;
                f_8C0AD356(p, p->b1405, 0);
                f_8C0AC8A4(p);
                if (n = (q->b639 & 240) >> 4) {
                    f_8C0CF610(&p->x652[0], 1, ((q->b639 & 240) >> 4) + 1);
                    f_8C0C6338(258, (long)f_8C0A377A(p->l220), n);
                } else {
                    f_8C0CF610(&p->x652[0], 1, 0);
                }
            } else {
                f_8C0A55A4(p, 0);
                f_8C0AD356(p, p->b1405, w);
                f_8C0AC8A4(p);
                n = (q->b639 & 240) >> 4;
                if (p->b1405) {
                    p->w1332 = w;
                } else {
                    p->w1332 = w & 0xFFBF;
                }
                f_8C0ABF18(p, p->w1332);
                if (!(p->b878 & 8)) {
                    if (q->p1500) {
                        t = (long)q->p1500;
                    } else {
                        t = (long)f_8C0A37B8(p->l220);
                    }
                    f_8C0C6338(256, t, p->w892, p->w894, p->b897, (q->b638 & 112) >> 4, n);
                }
                if (n) {
                    f_8C0CF610(&p->x652[0], 1, ((q->b639 & 240) >> 4) + 1);
                    f_8C0C6338(258, (long)f_8C0A377A(p->l220), n);
                } else {
                    f_8C0CF610(&p->x652[0], 1, 0);
                }
                if (p->b1405) {
                    f_8C0849C8(p->x1528, tbl[p->b897]);
                }
            }
            return r;
        }
    }
    if (p->b860 == 1) {
        q = p->p868;
        if (!(q->l220 & 768)) {
            f_8C0AC8A4(p);
            return -1;
        }
        if (p->b647 & 2) {
            p->fl2[1] &= ~0x10000000;
        } else {
            p->fl2[1] |= 0x10000000;
        }
        p->l624 &= ~0x600;
        p->p1304 = q;
        f_8C08D528(p->l220, 0);
        p->b650 = 0;
        p->b1406 = 0;
        p->b872 &= 127;
        if (p->b872 != 111) {
            if (p->b872 >= 112) {
                p->p1308 = p->p868;
                switch ((unsigned char)f_8C0AC4C2(p, p->b861)) {
                case 0:
                    r = f_8C0AC53C(p, 0, p->b872 + 144, &w);
                    break;
                default:
                    break;
                }
            }
            f_8C0AC80C(p);
            if (!f_8C0AC994(p->p868, p, p->b861)) {
                p->fl[2] |= 0x80000;
                if (p->b872 >= 112) {
                    p->w922++;
                }
            }
            p->b1405 = f_8C0AC298(p, 1, 0);
            f_8C0AD356(p, p->b1405, 0);
        }
        f_8C0AC8A4(p);
        return r;
    }
    return -1;
}

/* turns a fighter and the one it holds round, once */
short f_8C0AE41E(FTR *p)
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

short f_8C0AE4C8(FTR *p)
{
    short r;

    r = -1;
    goto out;
out:
    return -1;
}

unsigned char f_8C0ABDD4(FTR *p);
void f_8C076F10(FTR *p);
void f_8C0AF75A(FTR *p, long on);

/* a fighter's frame of reactions: drops who left, turns it round, the throws, the hits */
short f_8C0AE4EE(FTR *p)
{
    FTR *o;
    short r = -1;
    short k;

    o = p;
    if (f_8C0ABDD4(o->p1304)) {
        o->p1304 = 0;
    }
    if (f_8C0ABDD4(o->p1308)) {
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
        f_8C0AF75A(o, 1);
    }
    if ((k = f_8C0AD5A8(o)) != -1) {
        r = k;
    }
    if ((k = f_8C0AD8AE(o)) != -1) {
        r = k;
    }
    f_8C076F10(o);
    if ((k = f_8C0ACDEC(o)) != -1) {
        r = k;
    }
    return r;
}

short f_8C083904(void *x);

long f_8C0AE658(FTR *p)
{
    return 0;
}

long f_8C0AE66A(FTR *p)
{
    return f_8C083904(&p->mot[0]);
}

long f_8C0AE68E(FTR *p)
{
    FTR *q;

    q = p->p1308;
    if (!q) {
        return 1;
    }
    return f_8C083904(&q->mot[0]);
}

long f_8C0AE6D2(FTR *p)
{
    if (p->fl2[0] & 32) {
        return 1;
    }
    return 0;
}
