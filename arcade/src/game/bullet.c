/* bullet.c - the fighters' bullets and effects: copies of a fighter with tasks of their own,
 * the slots each side keeps for them, and what a bullet does when it is thrown or hit
 * @base 8C0B08A0 */
#include "kofxi.h"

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
    float f4;                   /* 4 */
    char b8;                    /* 8 */
    char unk9;
    short w10;                  /* 10 */
    short w12;                  /* 12 */
    short w14;                  /* 14 */
    char unk16[2];
    short w18;                  /* 18 */
    short w20;                  /* 20 */
    char unk22[2];
    long l24;                   /* 24 */
    long l28;                   /* 28 */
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
    long l72;                   /* 72 */
    long l76;                   /* 76 */
    union {
        long l;
        short w;
    } push;                     /* 80: how far it pushes */
    char unk84[56];
    unsigned char b140;         /* 140 */
    char unk141[3];
    float f144;                 /* 144 */
    float f148;                 /* 148 */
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
    unsigned long l220;         /* 220: its id */
    char unk224[4];
    unsigned long l228;         /* 228 */
    char unk232[2];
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
    char x652[6];               /* 652 */
    unsigned short w658;        /* 658 */
    char unk660[4];
    char b664;                  /* 664 */
    char unk665[3];
    struct {
        char unk0[24];
        char x24[16];
    } x668[3];                  /* 668 */
    char unk788[72];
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
    unsigned short *pc;         /* 1296: the script's next word */
    char b1300;                 /* 1300 */
    char unk1301[3];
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
    } *p1500;                   /* 1500 */
    unsigned short w1504;       /* 1504 */
    unsigned short w1506;       /* 1506 */
    unsigned char b1508;        /* 1508 */
    char unk1509[7];
    short w1516;                /* 1516 */
    short w1518;                /* 1518 */
    char b1520;                 /* 1520 */
    char b1521;                 /* 1521 */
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
    unsigned char b6;           /* 6 */
    unsigned char b7;           /* 7 */
    char unk8[4];
    unsigned long flags;        /* 12 */
    char unk16[2];
    unsigned short w18;         /* 18 */
    char unk20[20];
    unsigned char order[3];     /* 40 */
    char unk43[41];
    TASK *t84;                  /* 84 */
    TASK *t88;                  /* 88 */
    TASK *t92[3];               /* 92 */
    TASK *tasks[3];             /* 104 */
    char unk116[36];
    TASK *t152[6];              /* 152 */
    TASK *t176[8];              /* 176: the partners' tasks */
    TASK *t208[8];              /* 208 */
    char unk240[12];
    MEMBER team[3];             /* 252 */
    char unk348[156];
} PLAYER;
extern PLAYER g_8C27CBA4[4];

extern unsigned long g_8C35BF24;
FTR *f_8C0A3836(unsigned long id);


extern unsigned long g_8C35BF24;
TASK *f_8C0A377A(unsigned long id);
void f_8C06E3A8(FTR *p);
void f_8C08D528(unsigned long id, long b);

void f_8C075974(FTR *p);
void f_8C0AC774(FTR *p);
void f_8C0AC848(FTR *p);
void f_8C0AC8A4(FTR *p);
void f_8C0AC80C(FTR *p);
long f_8C0AC4C2(FTR *p, long c);
short f_8C0AC53C(FTR *p, long a, long b, unsigned short *out);
#ifdef KOFXI_PORT             /* what it is; SHC gives the ROM's code with the other */
short f_8C0AC994(FTR *p, FTR *q, long c);
#else
long f_8C0AC994(FTR *p, FTR *q, long c);
#endif
void f_8C06EAE4(FTR *p);
void f_8C06E788(FTR *p);
void f_8C0A2060(long n, FTR *p);
void f_8C0B11FE(unsigned long id, unsigned short k, unsigned long id2);
void f_8C0B15DC(TASK *t);

/* a partner's frame of throws: the one it takes, the one it makes */
void f_8C0B08A0(FTR *p)
{
    unsigned short w = 0;
    short r = -1;
    FTR *q;
    FTR *o;
    unsigned short k;

    if (p->b860 == 1) {
        f_8C075974(p);
    }
    if (p->b876 == 1) {
        f_8C0AC774(p);
        p->p1304 = p->p884;
        k = p->b877 & 127;
        f_8C0AC848(p);
        o = p->p1304;
        p->b1520--;
        p->fl[2] |= 1;
        p->l1328 |= 1;
        f_8C0AC8A4(p);
        p->w1332 = w;
        return;
    }
    if (p->b860 == 1) {
        f_8C0AC774(p);
        p->p1304 = p->p868;
        f_8C08D528(p->l220, 0);
        p->b650 = 0;
        o = p->p1304;
        k = p->b861 & 127;
        if (p->b872 >= 112) {
            p->p1308 = p->p868;
            switch (f_8C0AC4C2(p, p->b861)) {
            case 0:
                r = f_8C0AC53C(p, 0, p->b872 - 112, &w);
                if (r != -1) {
                    switch ((w & 0xC000) >> 14) {
                    case 0:
                        q = g_8C27CBA4[(p->l220 & 12) >> 2].tasks[(p->l220 & 48) >> 4]->work;
                        q->w240 = r;
                        f_8C06E3A8(q);
                        break;
                    case 1:
                        p->w240 = r;
                        f_8C06EAE4(p);
                        break;
                    case 2:
                        p->w240 = r;
                        f_8C06EAE4(p);
                        break;
                    case 3:
                        p->w240 = r;
                        f_8C06E788(p);
                        break;
                    }
                }
                break;
            default:
                break;
            }
        } else if (k >= 24 && k <= 27) {
            if (p->b140 & 2) {
                p->b140 &= 253;
            } else {
                p->b140 |= 2;
            }
            if (!p->w1506) {
                p->w1506 = p->l220 & 63;
                p->w1506 |= 0x8000;
            }
            if (o->b1436 & 2) {
                f_8C0A2060(o->l1444, o);
                o->b1436 &= 231;
            }
            f_8C0B11FE(p->l220, p->b1508, o->l220);
            f_8C0AC80C(p);
            p->fl[2] |= 0x200000;
            f_8C0AC8A4(p);
            return;
        }
        p->b1520--;
        f_8C0AC80C(p);
        if ((o->l220 & 0x8300) && (p->b861 < 15 || p->b861 >= 28)) {
            if (!f_8C0AC994(p->p868, p, p->b861)) {
                p->fl[2] |= 0x80000;
            }
        } else {
            p->fl[2] |= 0x100000;
        }
        f_8C0AC8A4(p);
        return;
    }
}

void f_8C0B0C98(TASK *t)
{
    FTR *p;

    p = t->work;
    f_8C0B08A0(p);
    if (p->w1504 & 0x8000) {
        f_8C0B15DC(t);
    }
}

extern char g_8C12F154[];               /* the common texture list */
void f_8C07961E(long id, short ch, FTR *o);
float f_8C08D170(unsigned long id, unsigned char row);
long f_8C0CF0D8(unsigned long id);
void f_8C0CF110(void *v, long n);
void f_8C08DAAE(void *d, void *s);
void f_8C084E28(long a, long b, long c, long d, void *e);
long f_8C08DA18(void *p);
FTR *f_8C0A3806(unsigned long id);

/* sets a shadow fighter up as a copy of another, or as an empty one */
void f_8C0B0CCC(TASK *t, FTR *s, long fl)
{
    long i;
    FTR *o;
    FTR *x;
    long id;
    short ch;

    o = t->work;
    if (s) {
        id = (s->l220 & 63) | fl;
        ch = s->w234;
        f_8C07961E(id, ch, o);
        o->l228 = s->l228 & 63;
        o->l228 |= fl;
        o->b1521 = s->b1521;
        o->f144 = s->f144;
        o->f148 = s->f148;
        o->b140 = s->b140;
        o->b140 |= 60;
        o->x = s->x;
        o->y = s->y;
        o->l72 = 0;
        o->l76 = 0;
        o->f4 = s->f4 + 0.0010000001f;
        o->b8 = 1;
        o->f4 = f_8C08D170(o->l220, o->b8);
        o->w1506 = s->w1506;
        o->l156 = s->l156;
        o->l160 = s->l160;
        o->l164 = 0;
        o->l168 = s->l168;
        for (i = 0; i < 4; i++) {
            o->l180[i] = s->l180[i];
            o->l196[i] = s->l196[i];
        }
        o->l172 = s->l172;
        o->w212 = s->w212;
        o->w214 = s->w214;
        o->b216 = s->b216;
        o->b217 = s->b217;
        f_8C0CF110(&o->x652[0], f_8C0CF0D8(s->l220));
        for (i = 0; i < 3; i++) {
            f_8C08DAAE(&o->x668[i], &s->x668[i]);
            f_8C084E28(1, 0, 0, 0, &o->x668[i].x24[0]);
        }
        o->p1524 = s;
        if ((o->l220 & 0x1E03C00) && (o->w1506 & 0x8000)) {
            id = o->w1506 & 63;
        } else if (o->l220 & 0x1E08000) {
            x = f_8C0A3806(o->l220);
            id = x->l220;
        } else {
            id = o->l220;
        }
        f_8C0CF110(&o->x652[0], f_8C0CF0D8(id));
    } else {
        id = 0x10000;
        ch = 48;
        f_8C07961E(id, ch, o);
        o->b1521 = 0;
        o->f144 = 2.0f;
        o->f148 = 2.0f;
        o->b140 = 0;
        o->x = 320;
        o->y = 240;
        o->l72 = 0;
        o->l76 = 0;
        o->b8 = 9;
        o->f4 = f_8C08D170(o->l220, o->b8);
        o->b664 = 38;
        o->l164 = 0;
        o->l160 = (long)g_8C12F154;
        o->l156 = 0;
        for (i = 0; i < 4; i++) {
            o->l180[i] = 0xFFFFFF;
            o->l196[i] = 0;
        }
        o->l172 = 0;
        o->b217 = 0;
        o->l168 = 1;
        f_8C08DA18(&o->x668[0]);
        f_8C08DA18(&o->x668[1]);
        f_8C08DA18(&o->x668[2]);
        o->p1524 = 0;
    }
}

/* how many partners' slots a side has free */
short f_8C0B114C(unsigned long id)
{
    long i;
    short n;
    unsigned char side;

    side = (id & 12) >> 2;
    n = 0;
    for (i = 0; i < 8; i++) {
        if (!g_8C27CBA4[side].t176[i]) {
            n++;
        }
    }
    return n;
}

/* the first free partner's slot of a side, -1 if none */
short f_8C0B11A6(unsigned long id)
{
    long i;
    unsigned char side;

    side = (id & 12) >> 2;
    for (i = 0; i < 8; i++) {
        if (!g_8C27CBA4[side].t176[i]) {
            return i;
        }
    }
    return -1;
}

/* hands a partner over to the other side, or drops it when that side has no room */
void f_8C0B11FE(unsigned long id, unsigned short k, unsigned long id2)
{
    unsigned short s;
    FTR *o;

    s = f_8C0B11A6(id2);
    if (s != -1) {
        g_8C27CBA4[(id2 & 12) >> 2].t176[s] = g_8C27CBA4[(id & 12) >> 2].t176[k];
        g_8C27CBA4[(id & 12) >> 2].t176[k] = 0;
        g_8C27CBA4[(id2 & 12) >> 2].t208[s] = g_8C27CBA4[(id & 12) >> 2].t208[k];
        g_8C27CBA4[(id & 12) >> 2].t208[k] = 0;
        o = g_8C27CBA4[(id2 & 12) >> 2].t208[s]->work;
        o->b1508 = s;
        o->l220 &= -64;
        o->l220 |= id2 & 63;
    } else {
        o = g_8C27CBA4[(id & 12) >> 2].t208[k]->work;
        o->b1508 = 255;
        g_8C27CBA4[(id & 12) >> 2].t176[k] = 0;
        g_8C27CBA4[(id & 12) >> 2].t208[k] = 0;
    }
}

/* puts a partner beside the fighter it follows */
void f_8C0B1370(FTR *o, FTR *p)
{
    short dx;
    short dy;

    if (o && p) {
        if (p->b140 & 2) {
            dx = o->w1516;
        } else {
            dx = -o->w1516;
        }
        if (p->b140 & 1) {
            dy = o->w1518;
        } else {
            dy = -o->w1518;
        }
        o->x = p->x + dx;
        o->y = p->y + dy;
        o->l72 = 0;
        o->l76 = 0;
    }
}

long g_8C12C0F4[4] = {31, 32, 33, 34};  /* the bullets' controllers' priorities, by side */
long g_8C12C104[4] = {41, 42, 43, 44};  /* the bullets' */
TASK *f_8C079918(long func, const char *name, long prio, long size, TASK *parent);
void f_8C079A54(TASK *t);                  /* end a task */

/* starts a bullet: its controller and its task, a fighter copied from the one that fires it */
TASK *f_8C0B13FC(TASK *a1, long a2, long a3, long a4, short dx, short dy, FTR *p)
{
    TASK *tc;
    TASK *tb;
    FTR *w;
    FTR *o;
    long slot;
    unsigned char side;
    short n;
    long id[2];

    if (p) {
        side = (p->l220 & 12) >> 2;
        n = f_8C0B114C(p->l220);
        if (!n) {
            return 0;
        }
    } else {
        side = 0;
    }
    tc = f_8C079918(a3, "BUL_CTL", g_8C12C0F4[side], 1548, a1);
    tb = f_8C079918(a4, "BULLET", g_8C12C104[side], 0, a1);
    if (!tc || !tb) {
        if (tc) {
            f_8C079A54(tc);
        }
        if (tb) {
            f_8C079A54(tb);
        }
        return 0;
    }
    if (p) {
        slot = f_8C0B11A6(p->l220);
        g_8C27CBA4[side].t176[slot] = tc;
        g_8C27CBA4[side].t208[slot] = tb;
    } else {
        slot = -1;
    }
    tb->work = tc->work;
    o = tb->work;
    o->p1500 = (void *)tb;
    o->b1508 = slot;
    o->w1504 = 0;
    f_8C0B0CCC(tb, p, a2);
    if (p) {
        o->w1516 = dx;
        o->w1518 = dy;
        f_8C0B1370(o, p);
        if (a1) {
            w = a1->work;
            id[0] = p->l220 & 63;
            id[1] = w->l220 & 63;
            if (id[0] != id[1]) {
                o->w1506 = id[0];
                o->w1506 |= 0x8000;
            }
        }
    }
    return tb;
}

/* a bullet's controller ends: its slot is freed */
void f_8C0B15DC(TASK *t)
{
    FTR *o;

    o = t->work;
    g_8C27CBA4[(o->l220 & 12) >> 2].t176[o->b1508] = 0;
    f_8C079A54(t);
}

/* a bullet ends */
void f_8C0B162C(TASK *t)
{
    FTR *o;

    o = t->work;
    if (!o) {
        return;
    }
    o->w1504 |= 0x8000;
    if (o->b1508 > -1) {
        g_8C27CBA4[(o->l220 & 12) >> 2].t208[o->b1508] = 0;
    }
    t->work = 0;
    f_8C079A54(t);
}

void f_8C0B16B0(void)
{
}

void f_8C0B16B4(void)
{
}

void f_8C0B16B8(void)
{
}

void f_8C0B16BC(void)
{
}

void f_8C0B16C0(void)
{
}

void f_8C0B16C4(void)
{
}

void f_8C0B16C8(void)
{
}

void f_8C0B16CC(void)
{
}

void f_8C0B16D0(void)
{
}

/* starts an effect: a fighter copied from the one it belongs to */
TASK *f_8C0B16D4(TASK *a1, long a2, long a3, short dx, short dy, FTR *p)
{
    TASK *t;
    FTR *o;
    unsigned char side;

    if (p) {
        side = (p->l220 & 12) >> 2;
    } else {
        side = 0;
    }
    t = f_8C079918(a3, "EFFECT", side + 45, 1548, a1);
    if (!t) {
        return 0;
    }
    o = t->work;
    o->p1500 = (void *)t;
    f_8C0B0CCC(t, p, a2);
    if (p) {
        o->w1516 = dx;
        o->w1518 = dy;
        f_8C0B1370(o, p);
    }
    return t;
}

void f_8C0B1788(TASK *t)
{
    FTR *o;

    o = t->work;
    f_8C079A54(t);
}

void f_8C0B17A8(void)
{
}

void f_8C0B17AC(void)
{
}
