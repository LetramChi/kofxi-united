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
    struct ftr *p868;           /* 868: who it throws */
    unsigned char b872;         /* 872: the throw's row */
    unsigned char b873;         /* 873 */
    char unk874[2];
    unsigned char b876;         /* 876: 2 while it is thrown */
    unsigned char b877;         /* 877 */
    unsigned char b878;         /* 878 */
    unsigned char b879;         /* 879 */
    long l880;                  /* 880 */
    struct ftr *p884;           /* 884: who throws it */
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
FTR *f_8C0A3806(unsigned long id);
void f_8C0B20F2(void);
void f_8C0B26E6(void);
void f_8C0B5434(void);

/* the file's variables, in the order they have in RAM (8C35A79C-8C35AB34) */
HENTRY g_8C35A79C[64];
unsigned short g_8C35A99C;
/* the two fighters' centres and half sizes, as the overlap test sees them */
short g_8C35A99E;
FTR *g_8C35A9A0;
FTR *g_8C35A9A4;
FTR *g_8C35A9A8;
long g_8C35A9AC;
unsigned char g_8C35A9B0[1];            /* nothing refers to it */
unsigned char g_8C35A9B1;
short g_8C35A9B2;
float g_8C35A9B4;
float g_8C35A9B8;
HBOX *g_8C35A9BC;
SXY *g_8C35A9C0;                        /* where the fighter is */
short g_8C35A9C4;
short g_8C35A9C6;
short g_8C35A9C8;
short g_8C35A9CA;
short g_8C35A9CC;
short g_8C35A9CE;
float g_8C35A9D0;
float g_8C35A9D4;
FTR *g_8C35A9D8;
long g_8C35A9DC;
unsigned char g_8C35A9E0[1];            /* nothing refers to it */
unsigned char g_8C35A9E1;
short g_8C35A9E2;
float g_8C35A9E4;
float g_8C35A9E8;
HBOX *g_8C35A9EC;
SXY *g_8C35A9F0;                        /* where the fighter is */
short g_8C35A9F4;
short g_8C35A9F6;
short g_8C35A9F8;
short g_8C35A9FA;
short g_8C35A9FC;
short g_8C35A9FE;
float g_8C35AA00;
float g_8C35AA04;
unsigned char g_8C35AA08;
unsigned char g_8C35AA09;
short g_8C35AA0A[12][12];
unsigned char g_8C35AB2A[2];            /* nothing refers to it */
char g_8C35AB2C;
float g_8C35AB30;

void f_8C0B17B0(void)
{
    unsigned short i;

    for (i = 0; i < 64; i++) {
        g_8C35A79C[i].p = 0;
        g_8C35A79C[i].id = 0;
    }
    g_8C35A99C = 0;
}

/* puts a fighter in this frame's list */
long f_8C0B1804(FTR *p)
{
    HBOX *h;
    FTR *q;

    q = f_8C0A3806(p->l220);
    if (!(q->b1264 & 128)) {
        h = (HBOX *)&p->x788[0];
        if (!(h->w144 & 128)) {
            if (g_8C35A99C < 64) {
                g_8C35A79C[g_8C35A99C].p = p;
                g_8C35A79C[g_8C35A99C].id = p->l220;
                g_8C35A99C++;
                return 0;
            }
        }
    }
    return -1;
}

void f_8C0B18A4(HBOX *h)
{
    h->w144 &= ~1;
}

void f_8C0B18C0(HBOX *h)
{
    h->w144 &= ~6;
}

void f_8C0B18D6(HBOX *h)
{
    h->w144 &= ~6;
}

/* clears a fighter's throw and its boxes' state */
void f_8C0B18F4(FTR *p)
{
    long i;
    long j;

    p->b861 = 0;
    p->b863 = 0;
    p->b860 = 0;
    p->b877 = 0;
    p->b879 = 0;
    p->b876 = 0;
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

void f_8C0B1A16(FTR *p)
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

void f_8C0B1A64(FTR *p)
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

void f_8C0B1AB4(FTR *p)
{
    unsigned short k;
    HBOX *h;

    if (p->l624 & 32) {
        h = (HBOX *)&p->x788[0];
        k = ((h->b138 & 192) >> 6) & 3;
        g_8C12C214[k](p);
    }
}

void f_8C0B1B00(FTR *p)
{
    HBOX *h;
    MOT *m;

    h = (HBOX *)&p->x788[0];
    m = (MOT *)&p->mot[0];
}

void f_8C0B1B1E(FTR *p)
{
    HBOX *h;

    h = (HBOX *)&p->x788[0];
    h->w144 &= ~6;
}

void f_8C0B1B44(FTR *p)
{
    HBOX *h;

    h = (HBOX *)&p->x788[0];
    h->w144 |= 4;
}

void f_8C0B1B64(FTR *p)
{
    HBOX *h;

    h = (HBOX *)&p->x788[0];
    h->w144 |= 4;
    h->w144 &= ~2;
}

void f_8C0B1B94(FTR *p)
{
    unsigned short k;
    HBOX *h;

    if (p->l624 & 32) {
        h = (HBOX *)&p->x788[0];
        k = ((h->b141 & 12) >> 2) & 3;
        g_8C12C224[k](p);
    }
}

void f_8C0B1BE0(FTR *p)
{
    HBOX *h;
    MOT *m;

    h = (HBOX *)&p->x788[0];
    m = (MOT *)&p->mot[0];
}

void f_8C0B1BFE(FTR *p)
{
    HBOX *h;

    h = (HBOX *)&p->x788[0];
    h->w144 &= ~0x300;
}

void f_8C0B1C24(FTR *p)
{
    HBOX *h;

    h = (HBOX *)&p->x788[0];
    h->w144 |= 512;
}

void f_8C0B1C46(FTR *p)
{
    HBOX *h;

    h = (HBOX *)&p->x788[0];
    h->w144 |= 512;
    h->w144 &= ~256;
}

void f_8C0B1C78(TASK *t)
{
    f_8C0B20F2();
    f_8C0B26E6();
    f_8C0B5434();
}

/* the tests of who a box may touch */
long f_8C0B1C98(FTR *a, FTR *b)
{
    if ((!b->b852 || b->b852 == 1) && !(b->fl[2] & 24)) {
        return 1;
    }
    return 0;
}

long f_8C0B1CD8(FTR *a, FTR *b)
{
    if (!b->b852) {
        return f_8C0B1C98(a, b);
    }
    return 0;
}

long f_8C0B1D0E(FTR *a, FTR *b)
{
    if (b->b852 == 1) {
        return f_8C0B1C98(a, b);
    }
    return 0;
}

long f_8C0B1D46(FTR *a, FTR *b)
{
    if (b->b852 == 2) {
        return 1;
    }
    return 0;
}

long f_8C0B1D6E(FTR *a, FTR *b)
{
    return 1;
}

long f_8C0B1D84(FTR *a, FTR *b)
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
char *f_8C0BC7F0(short chr, long a);

/* box n of fighter a against fighter b: 1 when it touches, with the contact filled in */
long f_8C0B1DAC(FTR *a, FTR *b, CONTACT *c, unsigned char n)
{
    long k;
    char x;
    unsigned char lvl;
    unsigned char v;
    unsigned char u;
    unsigned char w;
    char *tab;

    lvl = ((BOX *)&a->x788[0])[n].lvl;
    if (!(b->l220 & 768)) {
        return 0;
    }
    if (!lvl || lvl > 16) {
        return 0;
    }
    if ((lvl = lvl - 1) >= 16) {
        return 0;
    }
    tab = f_8C0BC7F0(a->w234, 3);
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
    c->b36 = (b->l220 & 12) >> 2;
    c->b37 = (b->l220 & 48) >> 4;
    c->b38 = (a->l220 & 12) >> 2;
    c->b39 = (a->l220 & 48) >> 4;
    u = ((BOX *)&a->x788[0])[n].b6;
    w = ((BOX *)&a->x788[0])[n].b5;
    if (a->b140 & 2) {
        w |= 64;
    } else {
        w &= 191;
    }
    c->h20.b0 = 2;
    c->h20.b2 = w;
    c->h20.b1 = lvl;
    c->h20.b3 = u;
    c->h20.l4 = g_8C35A9AC;
    c->h20.p8 = a;
    c->h20.b12 = lvl;
    c->h20.b13 = w;
    c->h4.b0 = 2;
    c->h4.b2 = w;
    c->h4.b1 = lvl;
    c->h4.b3 = u;
    c->h4.l4 = g_8C35A9DC;
    c->h4.p8 = b;
    c->h4.b12 = lvl;
    c->h4.b13 = w;
    return 1;
}

/* two contacts between the same fighters: the stronger one stays */
long f_8C0B2050(CONTACT *a, CONTACT *b, CONTACT *c)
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

short f_8C0B4DC0(BOX *a, BOX *b, short k);

/* the frame's box tests: every fighter's attack boxes against the others', then the
 * contacts kept are handed to the two fighters */
void f_8C0B20F2(void)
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
    for (i = 0; i < g_8C35A99C; i++) {
        b = g_8C35A79C[i].p;
        s1 = (b->l220 & 12) >> 2;
        m1 = (b->l220 & 48) >> 4;
        g_8C35A9EC = (HBOX *)b->x788;
    l1:                         /* labels: SHC forgets what its registers hold */
        g_8C35A9F0 = (SXY *)&b->x;
        g_8C35A9E1 = b->b140;
        g_8C35A9E4 = b->f144;
        g_8C35A9E8 = b->f148;
        for (j = 0; j < g_8C35A99C; j++) {
            a = g_8C35A79C[j].p;
            s2 = (a->l220 & 12) >> 2;
            if (s2 != s1) {
                m2 = (a->l220 & 48) >> 4;
                g_8C35A9BC = (HBOX *)a->x788;
            l2:
                g_8C35A9C0 = (SXY *)&a->x;
                g_8C35A9B1 = a->b140;
                g_8C35A9B4 = a->f144;
                g_8C35A9B8 = a->f148;
                if (g_8C35A9BC->b139 & g_8C35A9BC->b138 & 16) {
                    if (!f_8C0B4DC0(&((BOX *)&a->x788[0])[4], &((BOX *)&b->x788[0])[6], g_8C35A9EC->w136)) {
                        f_8C0B1DAC(a, b, &c[s1][m1], 4);
                    }
                }
                if (g_8C35A9BC->b139 & g_8C35A9BC->b138 & 32) {
                    if (!f_8C0B4DC0(&((BOX *)&a->x788[0])[5], &((BOX *)&b->x788[0])[6], g_8C35A9EC->w136)) {
                        f_8C0B1DAC(a, b, &c[s1][m1], 5);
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
                    if (f_8C0B2050(&c[i][j], cc, &c[cc->b38][cc->b39])) {
                        break;
                    }
                }
                a = g_8C27CBA4[i].tasks[j]->work;
                b = g_8C27CBA4[c[i][j].b38].tasks[c[i][j].b39]->work;
                pa = &c[i][j].h4;
                pb = &c[i][j].h20;
                a->b876 = pb->b0;
                a->b877 = pb->b1;
                a->b878 = pb->b2;
                a->b879 = pb->b3;
                a->l880 = pb->l4;
                a->p884 = b;
                a->b888 = pb->b12;
                a->b889 = pb->b13;
                b->b860 = pa->b0;
                b->b861 = pa->b1;
                b->b862 = pa->b2;
                b->b863 = pa->b3;
                b->l864 = pa->l4;
                b->p868 = a;
                b->b872 = pa->b12;
                b->b873 = pa->b13;
                g_8C35A99C = 0;
            }
        }
    }
}

extern long (*g_8C12C24C[])(unsigned char a, unsigned char b, unsigned char c);
extern unsigned char g_8C12C114[256];
short f_8C0B523C(void);
short f_8C0B530E(void);
short f_8C0B5218(void);
short f_8C0B4768(BOX *a, BOX *b);
void f_8C0B5F1C(void);
short f_8C0B27F4(void);
short f_8C0B28DC(unsigned short i, unsigned short j);
short f_8C0B299C(unsigned char a, unsigned char b, unsigned char c);
short f_8C0B2AF8(unsigned char a, unsigned char b, unsigned char c);

/* the frame's body tests: every pair of fighters of different sides */
void f_8C0B26E6(void)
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
    if (g_8C35A99C) {
        for (n = g_8C35A99C; n > 0; n--) {
            g_8C35A9A8 = g_8C35A79C[i].p;
            g_8C35A9AC = g_8C35A79C[i].id;
            i++;
            r1 = f_8C0B523C();
            if (r1 != -1) {
                for (m = g_8C35A99C; m > 0; m--) {
                    g_8C35A9D8 = g_8C35A79C[j].p;
                    g_8C35A9DC = g_8C35A79C[j].id;
                    j++;
                    r2 = f_8C0B530E();
                    if (r2 != -1) {
                        if ((g_8C35A9AC & 12) != (g_8C35A9DC & 12)) {
                            r3 = f_8C0B27F4();
                            if (r3 == -1) {
                                break;
                            }
                        }
                    }
                }
                j = 0;
            }
        }
        g_8C35A99C = 0;
    }
    f_8C0B5F1C();
}

/* the body boxes of the two fighters against each other */
short f_8C0B27F4(void)
{
    short r;
    short s;
    unsigned short i;
    unsigned short j;
    unsigned char k;
    unsigned char l;

    k = g_8C35A9BC->b139 & g_8C35A9BC->b138;
    l = g_8C35A9EC->b139 & g_8C35A9EC->b138;
    for (i = 0; i < 4; i++) {
        if ((1 << i) & k) {
            if (g_8C35A9BC->w144 & 3) {
                return -1;
            }
            for (j = 0; j < 4; j++) {
                if ((1 << j) & l) {
                    r = f_8C0B5218();
                    if (r != -1) {
                        s = f_8C0B28DC(i, j);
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
short f_8C0B28DC(unsigned short i, unsigned short j)
{
    short r;
    BOX *pa;
    BOX *pb;
    unsigned char la;
    unsigned char t;
    unsigned char lb;

    pa = &g_8C35A9BC->box[i];
    la = pa->lvl;
    pb = &g_8C35A9EC->box[j];
    lb = pb->lvl;
    t = g_8C12C114[la];
    r = f_8C0B299C(t, la, pa->b6);
    if (r == -1) {
        return -1;
    }
    r = f_8C0B2AF8(t, la, lb);
    if (r == -1) {
        return -1;
    }
    f_8C0B4768(pa, pb);
    return -1;
}

short f_8C0B299C(unsigned char a, unsigned char b, unsigned char c)
{
    short r;

    return r = g_8C12C24C[a](a, b, c);
}

extern long (*g_8C12C3E8[])(unsigned char a, unsigned char b, unsigned char c);
unsigned char f_8C0B51DE(unsigned char c);

long f_8C0B29E8(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B2A0A(unsigned char a, unsigned char b, unsigned char c)
{
    g_8C35AA08 = f_8C0B51DE(c);
    return 0;
}

long f_8C0B2A48(unsigned char a, unsigned char b, unsigned char c)
{
    return 0;
}

long f_8C0B2A6A(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char k;
    unsigned char v;
    unsigned short idx;
    short r;
    char *tab;

    k = b + 144;
    tab = f_8C0BC7F0(g_8C35A9B2, 2);
    v = tab[k];
    v = v + 128;
    idx = g_8C12C114[v];
    r = g_8C12C24C[idx](idx, b, c);
    return r;
}

short f_8C0B2AF8(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned short idx;
    short r;

    idx = g_8C12C114[c];
    r = g_8C12C3E8[idx](a, b, c);
    return r;
}

long f_8C0B2B50(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B2B72(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;

    v = b;
    v = v - 15;
    if (v > 12 && !(g_8C35A9BC->b140 & 16)) {
        return 0;
    }
    return -1;
}

long f_8C0B2BC8(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;

    v = b;
    v = v - 15;
    if (v > 12 && !(g_8C35A9BC->b140 & 8)) {
        return 0;
    }
    return -1;
}

long f_8C0B2C1C(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;

    v = b;
    v = v - 15;
    if (v > 12 && !(g_8C35A9BC->b140 & 4)) {
        return 0;
    }
    return -1;
}

long f_8C0B2C70(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;

    v = b;
    v = v - 15;
    if (v > 12 && !(g_8C35A9BC->b140 & 2)) {
        return 0;
    }
    return -1;
}

long f_8C0B2CC4(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;

    v = b;
    v = v - 15;
    if (v > 12 && !(g_8C35A9BC->b140 & 1)) {
        return 0;
    }
    return -1;
}

long f_8C0B2D18(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;

    v = b;
    if (v == 111) {
        return 0;
    }
    return -1;
}

long f_8C0B2D4E(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;

    v = b;
    v = v - 15;
    if (v > 12) {
        return 0;
    }
    return -1;
}

long f_8C0B2D8E(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char k;
    unsigned char v;
    unsigned short idx;
    short r;
    char *tab;

    k = c + 144;
    tab = f_8C0BC7F0(g_8C35A9E2, 2);
    v = tab[k];
    v = v + 128;
    idx = g_8C12C114[v];
    r = g_8C12C3E8[idx](a, b, c);
    return r;
}

long f_8C0B2E1C(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;

    v = b;
    v = v - 15;
    if (v < 13 && (g_8C35A9DC & 0x600C00)) {
        return 0;
    }
    return -1;
}

long f_8C0B2E6E(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;

    v = b;
    v = v - 15;
    if (v < 13) {
        return 0;
    }
    return -1;
}

long f_8C0B2EAE(unsigned char a, unsigned char b, unsigned char c)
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
long f_8C0B2EEE(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B2F10(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B2F32(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B2F54(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B2F76(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B2F98(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B2FBA(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B2FDC(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B2FFE(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B3020(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B3042(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B3064(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B3086(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B30A8(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B30CA(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B30EC(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B310E(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B3130(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B3152(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B3174(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B3196(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B31B8(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B31DA(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B31FC(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B321E(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B3240(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B3262(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B3284(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B32A6(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B32C8(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B32EA(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B330C(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B332E(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B3350(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B3372(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B3394(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B33B6(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B33D8(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B33FA(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B341C(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B343E(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B3460(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B3482(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B34A4(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B34C6(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B34E8(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B350A(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B352C(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B354E(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B3570(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B3592(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B35B4(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B35D6(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B35F8(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B361A(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B363C(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B365E(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B3680(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B36A2(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B36C4(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B36E6(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B3708(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

long f_8C0B372A(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

unsigned char f_8C0B6388(long ch, unsigned char a, short b);

/* the kinds of boxes that touch only in some states */
long f_8C0B374C(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;
    char ok;

    ok = 0;
    v = b;
    if (g_8C35A9AC & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if (!(g_8C35A9A0->fl[1] & 8192)) {
            if (!(g_8C35A9BC->b140 & 128)) {
                k = f_8C0B6388(g_8C35A9A0->w234, g_8C35A9A0->b247, g_8C35A9A0->w236);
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

long f_8C0B3826(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;
    char ok;

    ok = 0;
    v = b;
    if (g_8C35A9AC & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if (!(g_8C35A9A0->fl[1] & 8192)) {
            if (g_8C35A9BC->b140 & 128) {
                k = f_8C0B6388(g_8C35A9A0->w234, g_8C35A9A0->b247, g_8C35A9A0->w236);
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

long f_8C0B3900(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;
    char ok;

    ok = 0;
    v = b;
    if (g_8C35A9AC & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if (!(g_8C35A9A0->fl[1] & 8192)) {
            k = f_8C0B6388(g_8C35A9A0->w234, g_8C35A9A0->b247, g_8C35A9A0->w236);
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

long f_8C0B39C2(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;
    char ok;

    ok = 0;
    v = b;
    if (g_8C35A9AC & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if (g_8C35A9A0->fl[1] & 8192) {
            return 0;
        }
        if (!(g_8C35A9BC->b140 & 128)) {
            k = f_8C0B6388(g_8C35A9A0->w234, g_8C35A9A0->b247, g_8C35A9A0->w236);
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

long f_8C0B3AB4(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;
    char ok;

    ok = 0;
    v = b;
    if (g_8C35A9AC & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if (!(g_8C35A9A0->fl[1] & 8192)) {
            if (g_8C35A9BC->b140 & 128) {
                k = f_8C0B6388(g_8C35A9A0->w234, g_8C35A9A0->b247, g_8C35A9A0->w236);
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

long f_8C0B3B98(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;
    char ok;

    ok = 0;
    v = b;
    if (g_8C35A9AC & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if (!(g_8C35A9A0->fl[1] & 8192)) {
            return 0;
        }
        k = f_8C0B6388(g_8C35A9A0->w234, g_8C35A9A0->b247, g_8C35A9A0->w236);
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

long f_8C0B3C78(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;

    v = b;
    if (g_8C35A9AC & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        return 0;
    }
    return -1;
}

long f_8C0B3CD0(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;

    v = b;
    if (g_8C35A9AC & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if (!(g_8C35AA08 & 4) && !(g_8C35A9A0->fl[1] & 8192) && !(g_8C35A9BC->b140 & 128)) {
            k = f_8C0B6388(g_8C35A9A0->w234, g_8C35A9A0->b247, g_8C35A9A0->w236);
            k = k & 240;
            if (k & 32) {
                return 0;
            }
        }
    }
    return -1;
}

long f_8C0B3DA4(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;

    v = b;
    if (g_8C35A9AC & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if (!(g_8C35AA08 & 4) && !(g_8C35A9A0->fl[1] & 8192) && !(g_8C35A9BC->b140 & 128)) {
            k = f_8C0B6388(g_8C35A9A0->w234, g_8C35A9A0->b247, g_8C35A9A0->w236);
            k = k & 240;
            if (k & 32) {
                return 0;
            }
        }
    }
    return -1;
}

long f_8C0B3E78(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;

    v = b;
    if (g_8C35A9AC & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if (!(g_8C35AA08 & 4) && !(g_8C35A9A0->fl[1] & 8192)) {
            k = f_8C0B6388(g_8C35A9A0->w234, g_8C35A9A0->b247, g_8C35A9A0->w236);
            k = k & 240;
            if (k & 32) {
                return 0;
            }
        }
    }
    return -1;
}

long f_8C0B3F36(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;

    v = b;
    if (g_8C35A9AC & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if (!(g_8C35AA08 & 4)) {
            if (!(g_8C35A9A0->fl[1] & 8192)) {
                return 0;
            }
            if (!(g_8C35A9BC->b140 & 128)) {
                k = f_8C0B6388(g_8C35A9A0->w234, g_8C35A9A0->b247, g_8C35A9A0->w236);
                k = k & 240;
                if (k & 112) {
                    return 0;
                }
            }
        }
    }
    return -1;
}

long f_8C0B4014(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;

    v = b;
    if (g_8C35A9AC & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if (!(g_8C35AA08 & 4) && !(g_8C35A9A0->fl[1] & 8192) && !(g_8C35A9BC->b140 & 128)) {
            k = f_8C0B6388(g_8C35A9A0->w234, g_8C35A9A0->b247, g_8C35A9A0->w236);
            k = k & 240;
            if (k & 112) {
                return 0;
            }
        }
    }
    return -1;
}

long f_8C0B40E8(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;

    v = b;
    if (g_8C35A9AC & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if (!(g_8C35AA08 & 4)) {
            if (!(g_8C35A9A0->fl[1] & 8192)) {
                return 0;
            }
            k = f_8C0B6388(g_8C35A9A0->w234, g_8C35A9A0->b247, g_8C35A9A0->w236);
            k = k & 240;
            if (k & 112) {
                return 0;
            }
        }
    }
    return -1;
}

long f_8C0B41B4(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;

    v = b;
    if (g_8C35A9AC & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13 && !(g_8C35AA08 & 4)) {
        return 0;
    }
    return -1;
}

long f_8C0B421C(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;

    v = b;
    if (g_8C35A9AC & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if ((g_8C35AA08 & 4) && !(g_8C35A9A0->fl[1] & 8192) && !(g_8C35A9BC->b140 & 128)) {
            k = f_8C0B6388(g_8C35A9A0->w234, g_8C35A9A0->b247, g_8C35A9A0->w236);
            k = k & 240;
            if (k & 32) {
                return 0;
            }
        }
    }
    return -1;
}

long f_8C0B42F0(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;

    v = b;
    if (g_8C35A9AC & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if ((g_8C35AA08 & 4) && !(g_8C35A9A0->fl[1] & 8192) && !(g_8C35A9BC->b140 & 128)) {
            k = f_8C0B6388(g_8C35A9A0->w234, g_8C35A9A0->b247, g_8C35A9A0->w236);
            k = k & 240;
            if (k & 32) {
                return 0;
            }
        }
    }
    return -1;
}

long f_8C0B43C4(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;

    v = b;
    if (g_8C35A9AC & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if ((g_8C35AA08 & 4) && !(g_8C35A9A0->fl[1] & 8192)) {
            k = f_8C0B6388(g_8C35A9A0->w234, g_8C35A9A0->b247, g_8C35A9A0->w236);
            k = k & 240;
            if (k & 32) {
                return 0;
            }
        }
    }
    return -1;
}

long f_8C0B4482(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;

    v = b;
    if (g_8C35A9AC & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if (g_8C35AA08 & 4) {
            if (!(g_8C35A9A0->fl[1] & 8192)) {
                return 0;
            }
            if (!(g_8C35A9BC->b140 & 128)) {
                k = f_8C0B6388(g_8C35A9A0->w234, g_8C35A9A0->b247, g_8C35A9A0->w236);
                k = k & 240;
                if (k & 112) {
                    return 0;
                }
            }
        }
    }
    return -1;
}

long f_8C0B4560(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;

    v = b;
    if (g_8C35A9AC & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if ((g_8C35AA08 & 4) && !(g_8C35A9A0->fl[1] & 8192) && !(g_8C35A9BC->b140 & 128)) {
            k = f_8C0B6388(g_8C35A9A0->w234, g_8C35A9A0->b247, g_8C35A9A0->w236);
            k = k & 240;
            if (k & 112) {
                return 0;
            }
        }
    }
    return -1;
}

long f_8C0B4634(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;

    v = b;
    if (g_8C35A9AC & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if (g_8C35AA08 & 4) {
            if (!(g_8C35A9A0->fl[1] & 8192)) {
                return 0;
            }
            k = f_8C0B6388(g_8C35A9A0->w234, g_8C35A9A0->b247, g_8C35A9A0->w236);
            k = k & 240;
            if (k & 112) {
                return 0;
            }
        }
    }
    return -1;
}

long f_8C0B4700(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;

    v = b;
    if (g_8C35A9AC & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13 && (g_8C35AA08 & 4)) {
        return 0;
    }
    return -1;
}

extern short (*g_8C12C584[])(BOX *a, BOX *b);
void f_8C0B4C86(BOX *a, BOX *b);
void f_8C0B5096(void);
void f_8C0B51B8(HALF *p);

/* a body box of the first fighter against one of the second: who pushes whom */
short f_8C0B4768(BOX *a, BOX *b)
{
    short r1;
    short r2;
    unsigned char la;
    unsigned char lb;
    unsigned short wa;
    unsigned short wb;
    HALF *p;

    p = &g_8C35A9EC->h88;
    r1 = f_8C0B4DC0(a, b, g_8C35A9EC->w134);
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
        r2 = g_8C12C584[wb](a, b);
        if (r2 < 0) {
            return -1;
        }
        f_8C0B4C86(a, b);
        if (g_8C35A9AC & 0x600C00) {
            if (!(g_8C35A9DC & 0x600C00) && g_8C35A9EC->h88.b1 < 32) {
                g_8C35A9EC->h88.b0 = 0;
                g_8C35A9EC->h88.b1 = 0;
                g_8C35A9EC->h88.b3 = 0;
            }
            if (wa >= 9) {
                if (g_8C35A9BC->w144 & 4) {
                    g_8C35A9BC->w144 |= 2;
                }
            } else if (wb < 9) {
            }
        } else {
            if (g_8C35A9BC->w144 & 4) {
                g_8C35A9BC->w144 |= 2;
            }
        }
        return -1;
    }
    if (g_8C35A9DC & 0x600C00) {
        f_8C0B4C86(a, b);
        if (g_8C35A9BC->w144 & 4) {
            g_8C35A9BC->w144 = g_8C35A9BC->w144 | 2;
        }
        if (g_8C35A9DC & 768) {
            f_8C0B5096();
            f_8C0B51B8(p);
        }
        return -1;
    } else {
        f_8C0B4C86(a, b);
        if (g_8C35A9BC->w144 & 4) {
            g_8C35A9BC->w144 = g_8C35A9BC->w144 | 2;
        }
        if (g_8C35A9DC & 768) {
            f_8C0B5096();
            f_8C0B51B8(p);
        }
        return -1;
    }
}

extern unsigned char g_8C12C5B8[8];
long f_8C0B4B04(BOX *a, BOX *b);
long f_8C0B4C02(BOX *a, BOX *b);

long f_8C0B4964(BOX *a, BOX *b)
{
    return f_8C0B4B04(a, b);
}

long f_8C0B4984(BOX *a, BOX *b)
{
    return f_8C0B4B04(a, b);
}

long f_8C0B49A4(BOX *a, BOX *b)
{
    return f_8C0B4B04(a, b);
}

long f_8C0B49C4(BOX *a, BOX *b)
{
    return f_8C0B4B04(a, b);
}

long f_8C0B49E4(BOX *a, BOX *b)
{
    return f_8C0B4B04(a, b);
}

long f_8C0B4A04(BOX *a, BOX *b)
{
    return f_8C0B4B04(a, b);
}

long f_8C0B4A24(BOX *a, BOX *b)
{
    return f_8C0B4B04(a, b);
}

long f_8C0B4A44(BOX *a, BOX *b)
{
    return f_8C0B4B04(a, b);
}

long f_8C0B4A64(BOX *a, BOX *b)
{
    return f_8C0B4B04(a, b);
}

long f_8C0B4A84(BOX *a, BOX *b)
{
    return f_8C0B4C02(a, b);
}

long f_8C0B4AA4(BOX *a, BOX *b)
{
    return f_8C0B4C02(a, b);
}

long f_8C0B4AC4(BOX *a, BOX *b)
{
    return f_8C0B4C02(a, b);
}

long f_8C0B4AE4(BOX *a, BOX *b)
{
    return f_8C0B4C02(a, b);
}

/* body box against body box: the second may be pushed */
long f_8C0B4B04(BOX *a, BOX *b)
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
    g_8C35A9A0->fl[2] &= ~0x02000000;
    wa = wa & 15;
    wb = wb & 15;
    if (g_8C12C5B8[wa] < g_8C12C5B8[wb]) {
        return -1;
    }
    if (wa == 8 && wb == 8) {
        return -1;
    }
    if (!(g_8C35A9AC & 0x600C00)) {
        if (g_8C35A9DC & 0x600C00) {
            g_8C35A9A0->fl[2] |= 0x02000000;
        }
        if (!(g_8C35A9DC & 0x600C00)) {
            return -1;
        }
    }
    return 0;
}

long f_8C0B4C02(BOX *a, BOX *b)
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
    if (g_8C35A9DC & 0x108300) {
        return -1;
    }
    if (g_8C12C5B8[wa] > wb) {
        return -1;
    }
    return 0;
}

/* two body boxes touch: each fighter keeps who it touched */
void f_8C0B4C86(BOX *a, BOX *b)
{
    HALF *pa72;
    HALF *pa88;
    HALF *pb72;
    HALF *pb88;

    if (g_8C35A9A8->b140 & 2) {
        a->b5 |= 64;
    } else {
        a->b5 &= 191;
    }
    if (g_8C35A9D8->b140 & 2) {
        b->b5 |= 64;
    } else {
        b->b5 &= 191;
    }
    pa72 = &g_8C35A9BC->h72;
    pa88 = &g_8C35A9BC->h88;
    pb72 = &g_8C35A9EC->h72;
    pb88 = &g_8C35A9EC->h88;
    pb88->b0 = 1;
    pb88->b1 = a->lvl;
    pb88->b2 = a->b5;
    pb88->b3 = a->b6;
    pb88->l4 = g_8C35A9AC;
    pb88->p8 = g_8C35A9A8;
    pb88->b12 = b->lvl;
    pb88->b13 = b->b5;
    if (!(pa72->b0 & 1)) {
        pa72->b0 = 1;
        pa72->b1 = b->lvl;
        pa72->b2 = b->b5;
        pa72->b3 = b->b6;
        pa72->l4 = g_8C35A9DC;
        pa72->p8 = g_8C35A9D8;
        pa72->b12 = a->lvl;
        pa72->b13 = a->b5;
    }
    g_8C35A9BC->w144 = g_8C35A9BC->w144 | 1;
}

/* do box a of the first fighter and box b of the second overlap? */
short f_8C0B4DC0(BOX *a, BOX *b, short n)
{
    short dx;
    short sx;
    short dy;
    short sy;

    if (n > 0) {
        return -1;
    }
    g_8C35A9F4 = g_8C35A9F0->x;
    g_8C35A9F8 = b->x;
    if (!(g_8C35A9E1 & 2)) {
        g_8C35A9F8 = -g_8C35A9F8;
    }
    g_8C35AA00 = g_8C35A9F8 * g_8C35A9E4;
    g_8C35A9F4 = (short)g_8C35AA00 + g_8C35A9F4;
    g_8C35A9C4 = g_8C35A9C0->x;
    g_8C35A9C8 = a->x;
    if (!(g_8C35A9B1 & 2)) {
        g_8C35A9C8 = -g_8C35A9C8;
    }
    g_8C35A9D0 = g_8C35A9C8 * g_8C35A9B4;
    g_8C35A9C4 = (short)g_8C35A9D0 + g_8C35A9C4;
    dx = fabsf(g_8C35A9F4 - g_8C35A9C4);
    if (dx < 0) {
        dx = -dx;
    }
    g_8C35A9FC = b->w;
    g_8C35AA00 = g_8C35A9FC * g_8C35A9E4;
    g_8C35A9FC = g_8C35AA00;
    g_8C35A9CC = a->w;
    g_8C35A9D0 = g_8C35A9CC * g_8C35A9B4;
    g_8C35A9CC = g_8C35A9D0;
    sx = g_8C35A9FC + g_8C35A9CC;
    if (sx <= dx) {
        return -1;
    }
    g_8C35A99E = sx - dx;
    g_8C35A9F6 = g_8C35A9F0->y;
    g_8C35A9FA = b->y;
    if (!(g_8C35A9E1 & 1)) {
        g_8C35A9FA = -g_8C35A9FA;
    }
    g_8C35AA04 = g_8C35A9FA * g_8C35A9E8;
    g_8C35A9F6 = (short)g_8C35AA04 + g_8C35A9F6;
    g_8C35A9C6 = g_8C35A9C0->y;
    g_8C35A9CA = a->y;
    if (!(g_8C35A9B1 & 1)) {
        g_8C35A9CA = -g_8C35A9CA;
    }
    g_8C35A9D4 = g_8C35A9CA * g_8C35A9B8;
    g_8C35A9C6 = (short)g_8C35A9D4 + g_8C35A9C6;
    dy = g_8C35A9F6 - g_8C35A9C6;
    if (dy < 0) {
        dy = -dy;
    }
    g_8C35A9FE = b->h;
    g_8C35AA04 = g_8C35A9FE * g_8C35A9E8;
    g_8C35A9FE = g_8C35AA04;
    g_8C35A9CE = a->h;
    g_8C35A9D4 = g_8C35A9CE * g_8C35A9B8;
    g_8C35A9CE = g_8C35A9D4;
    sy = g_8C35A9FE + g_8C35A9CE;
    if (sy <= dy) {
        return -1;
    }
    return 0;
}

/* where the two bodies meet: the middle of the overlap of the two boxes */
void f_8C0B5096(void)
{
    short l;
    short r;
    short t;
    short b;
    short l2;
    short r2;
    short t2;
    short b2;

    l = g_8C35A9C4 - g_8C35A9CC;
    if ((l2 = g_8C35A9F4 - g_8C35A9FC) > l) {
        l = l2;
    }
    r = g_8C35A9C4 + g_8C35A9CC;
    if ((r2 = g_8C35A9F4 + g_8C35A9FC) < r) {
        r = r2;
    }
    l = (l + r) >> 1;
    t = g_8C35A9C6 - g_8C35A9CE;
    if ((t2 = g_8C35A9F6 - g_8C35A9FE) > t) {
        t = t2;
    }
    b = g_8C35A9C6 + g_8C35A9CE;
    if ((b2 = g_8C35A9F6 + g_8C35A9FE) < b) {
        b = b2;
    }
    t = (t + b) >> 1;
    g_8C35A9EC->b108 = g_8C35A9E1;
    g_8C35A9EC->w104 = l;
    g_8C35A9EC->w106 = t;
    g_8C35A9EC->b109 = g_8C35AA08;
}

unsigned char f_8C0BCFEE(short chr, long a, long b);

void f_8C0B51B8(HALF *p)
{
    g_8C35AA09 = f_8C0BCFEE(g_8C35A9B2, p->b3, 0);
}

unsigned char f_8C0B51DE(unsigned char c)
{
    return f_8C0BCFEE(g_8C35A9B2, c, 0);
}

/* is the second fighter already touching a body? */
short f_8C0B5218(void)
{
    HALF *p;

    p = &g_8C35A9EC->h88;
    if (p->b1) {
        return -1;
    }
    PORT_ONLY(return 0;)
}

/* the first fighter of the pair: kept for the box tests; may its body touch? */
short f_8C0B523C(void)
{
    unsigned char m;

    if (g_8C35A9AC & 0x708F00) {
        g_8C35A9A0 = g_8C35A9A8;
        g_8C35A9BC = (HBOX *)&g_8C35A9A0->x788[0];
        g_8C35A9C0 = (SXY *)&g_8C35A9A0->x;
        g_8C35A9B1 = g_8C35A9A0->b140;
        g_8C35A9B4 = g_8C35A9A0->f144;
        g_8C35A9B8 = g_8C35A9A0->f148;
        g_8C35A9B2 = g_8C35A9A0->w234;
        m = g_8C35A9BC->b139 & g_8C35A9BC->b138;
        if (m & 15) {
            return 0;
        }
        return -1;
    } else if (g_8C35A9AC & 0xF3000) {
        return -1;
    }
    return -1;
}

/* the second fighter of the pair: kept for the box tests; may its body touch? */
short f_8C0B530E(void)
{
    unsigned char m;

    if (g_8C35A9DC & 0x608F00) {
        g_8C35A9A4 = g_8C35A9D8;
        g_8C35A9EC = (HBOX *)&g_8C35A9A4->x788[0];
        g_8C35A9F0 = (SXY *)&g_8C35A9A4->x;
        g_8C35A9E1 = g_8C35A9A4->b140;
        g_8C35A9E4 = g_8C35A9A4->f144;
        g_8C35A9E8 = g_8C35A9A4->f148;
        g_8C35A9E2 = g_8C35A9A4->w234;
        m = g_8C35A9EC->b139 & g_8C35A9EC->b138;
        if (m & 15) {
            return 0;
        }
        return -1;
    } else if (g_8C35A9DC & 0x1F3000) {
        return -1;
    }
    return -1;
}

void f_8C0B53DC(void)
{
    long i;
    long j;

    for (i = 0; i < 12; i++) {
        for (j = 0; j < 12; j++) {
            g_8C35AA0A[i][j] = 0;
        }
    }
}

extern TASK *g_8C27CC0C[][126];     /* in the player slots: each member's task */
void f_8C0B55CE(FTR *a, FTR *b, long i, long k);
short f_8C0B57B8(FTR *a, FTR *b, short d);
void f_8C0B599A(void);

/* the frame's body tests: every fighter on the field against every other one */
void f_8C0B5434(void)
{
    long i;
    long j;
    long k;
    long l;
    TASK *t1;
    TASK *t2;
    FTR *a;
    FTR *b;

    f_8C0B53DC();
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            t1 = g_8C27CC0C[i][j];
            if (t1) {
                a = t1->work;
                if (!((unsigned short)a->w932 & 56)) {
                    g_8C35A9BC = (HBOX *)&a->x788[0];
                l1:                     /* a label: SHC forgets what its registers hold */
                    g_8C35A9C0 = (SXY *)&a->x;
                    g_8C35A9B1 = a->b140;
                    g_8C35A9B4 = a->f144;
                    g_8C35A9B8 = a->f148;
                    for (k = 0; k < 4; k++) {
                        for (l = 0; l < 3; l++) {
                            t2 = g_8C27CC0C[k][l];
                            if (t2) {
                                b = t2->work;
                                if (t1 != t2) {
                                    if (!((unsigned short)b->w932 & 56)) {
                                        g_8C35A9EC = (HBOX *)&b->x788[0];
                l2:
                                        g_8C35A9F0 = (SXY *)&b->x;
                                        g_8C35A9E1 = b->b140;
                                        g_8C35A9E4 = b->f144;
                                        g_8C35A9E8 = b->f148;
                                        f_8C0B55CE(a, b, i, k);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    f_8C0B599A();
}

/* two fighters' bodies against each other: how far each is pushed back */
void f_8C0B55CE(FTR *a, FTR *b, long i, long k)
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

    s1 = (a->l220 & 12) >> 2;
    m1 = (a->l220 & 48) >> 4;
    s2 = (b->l220 & 12) >> 2;
    m2 = (b->l220 & 48) >> 4;
    g_8C35A9C0 = (SXY *)&a->x;
    ba = &((BOX *)&a->x788[0])[6];
    g_8C35A9B4 = a->f144;
    g_8C35A9B8 = a->f148;
    g_8C35A9F0 = (SXY *)&b->x;
    bb = &((BOX *)&b->x788[0])[6];
    g_8C35A9E4 = b->f144;
    g_8C35A9E8 = b->f148;
    if (a->w898[s2][m2]) {
        return;
    }
    if (b->w898[s1][m1]) {
        return;
    }
    r = f_8C0B4DC0(ba, bb, 0);
    if (r == -1) {
        return;
    }
    push = f_8C0B57B8(a, b, fabsf(g_8C35A99E));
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
extern ATEDGE g_8C217988;
extern short g_8C27CAB8;
extern short g_8C27CABA;
void f_8C0B5A10(FTR *a, long i);

/* which way the push between two bodies goes, for the first one */
short f_8C0B57B8(FTR *a, FTR *b, short d)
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
    if (a->b140 & 2) {
        xa = ((BOX *)&a->x788[0])[6].x * a->f144 + a->x;
    } else {
        xa = a->x - ((BOX *)&a->x788[0])[6].x * a->f144;
    }
    if (b->b140 & 2) {
        xb = ((BOX *)&b->x788[0])[6].x * b->f144 + b->x;
    } else {
        xb = b->x - ((BOX *)&b->x788[0])[6].x * b->f144;
    }
    if (xa < xb) {
        return -d;
    }
    if (xa > xb) {
        return d;
    }
    fa = a->b140 & 2;
    fb = b->b140 & 2;
    if (fa ^ fb) {
        if (fa & 2) {
            return -d;
        }
        return d;
    }
    if (!((a->l220 & 12) >> 2)) {
        p = a;
    } else {
        p = b;
    }
    dir = 2;
    r = d;
    q = g_8C217988.right;
    if (p->x < (g_8C27CABA - g_8C27CAB8) / 2) {
        dir = 0;
        r = -d;
        q = g_8C217988.left;
    }
    if ((p->b140 ^ dir) & 2) {
        r = -r;
    }
    if (((a->l220 & 12) >> 2) == ((q & 12) >> 2)) {
        d = r;
    } else {
        d = -r;
    }
    return d;
}

/* the frame's body tests against the stage's edges */
void f_8C0B599A(void)
{
    long i;
    long j;
    TASK *t;
    FTR *a;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            t = g_8C27CC0C[i][j];
            if (t) {
                a = t->work;
                if (!((unsigned short)a->w932 & 56)) {
                    f_8C0B5A10(a, i);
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
extern EDGES g_8C27CA84;

/* a fighter is pushed by the bodies it touches: by the strongest push, kept
 * on the field; if it is pushed both ways, the pushes go back to the others */
void f_8C0B5A10(FTR *a, long i)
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
    s = (a->l220 & 12) >> 2;
    m = (a->l220 & 48) >> 4;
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
                t = g_8C27CC0C[j][k];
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
        if (a->x < g_8C27CA84.left) {
            a->x = g_8C27CA84.left;
        }
        if (a->x > g_8C27CA84.right) {
            a->x = g_8C27CA84.right;
        }
        dx = a->x - ox;
        for (j = 0; j < 4; j++) {
            for (k = 0; k < 3; k++) {
                v = a->w898[j][k];
                t = g_8C27CC0C[j][k];
                if (t) {
                    b = t->work;
                }
                a->w898[j][k] = 0;
            }
        }
    }
}

TASK *f_8C0B5CC0(long i)
{
    return g_8C27CBA4[i].t84;
}

void f_8C0B5EC4(FTR *a, FTR *b, short l, short r);

/* two fighters pushed apart by d, kept between the stage's edges */
void f_8C0B5CE4(FTR *a, FTR *b, short d, short e)
{
    long dir;
    unsigned char f;
    short l;
    short r;
    short xa;
    short xb;

    l = g_8C27CA84.left;
    r = g_8C27CA84.right;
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
        f_8C0B5EC4(a, b, l, r);
        return;
    }
    if (xa > xb) {
        a->x = a->x + d;
        b->x = b->x - d;
        f_8C0B5EC4(a, b, l, r);
        return;
    }
    dir = 1;
    f = a->b140 & 2;
    if (xa > r) {
        if (f ^ dir) {
            a->x = a->x + d;
            b->x = b->x - d;
            f_8C0B5EC4(a, b, l, r);
            return;
        }
        a->x = a->x - d;
        b->x = b->x + d;
        f_8C0B5EC4(a, b, l, r);
        return;
    }
    d = -d;
    dir = 0;
    if (f ^ dir) {
        a->x = a->x + d;
        b->x = b->x - d;
        f_8C0B5EC4(a, b, l, r);
        return;
    }
    a->x = a->x - d;
    b->x = b->x + d;
    f_8C0B5EC4(a, b, l, r);
}

/* both fighters kept between the stage's edges */
void f_8C0B5EC4(FTR *a, FTR *b, short l, short r)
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

void f_8C0B5F18(void)
{
}

void f_8C0B5F28(void);

void f_8C0B5F1C(void)
{
    f_8C0B5F28();
}

short f_8C0B5FE2(long i, long j);
short f_8C0B6124(long i, long j);

void f_8C0B5F28(void)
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
            t = g_8C27CC0C[i][j];
            if (t) {
                a = t->work;
                hb = (HBOX *)&a->x788[0];
                hb->b146 = 0;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            if (!(r1 = f_8C0B5FE2(i, j))) {
                r2 = f_8C0B6124(i, j);
            }
        }
    }
}

/* may the member's body push be passed on?  (both partners there, the push not
 * handled yet, and the move that touched allows it) */
short f_8C0B5FE2(long i, long j)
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

    t1 = g_8C27CBA4[i].t88;
    t2 = g_8C27CBA4[i].t92[j];
    t = g_8C27CC0C[i][j];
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
    ch = h72->p8->w234;
    q = f_8C0BC7F0(ch, 2);
    v = q[k];
    v = v + 128;
    lvl = g_8C12C114[v];
    lvl = lvl + 237;
    if (lvl > 83) {
        return -1;
    }
    return 0;
}

/* the member and the partner it touched swap what each body contact kept */
short f_8C0B6124(long i, long j)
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

    t = g_8C27CC0C[i][j];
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
unsigned char g_8C12C114[256] = {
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
    f_8C0B1B00, f_8C0B1B1E, f_8C0B1B44, f_8C0B1B64
};
void (*g_8C12C224[4])(FTR *p) = {
    f_8C0B1BE0, f_8C0B1BFE, f_8C0B1C24, f_8C0B1C46
};
long (*g_8C12C234[6])(FTR *a, FTR *b) = {
    f_8C0B1CD8, f_8C0B1D0E, f_8C0B1C98, f_8C0B1D46,
    f_8C0B1D6E, f_8C0B1D84
};
long (*g_8C12C24C[103])(unsigned char a, unsigned char b, unsigned char c) = {
    f_8C0B29E8, f_8C0B29E8, f_8C0B29E8, f_8C0B29E8,
    f_8C0B29E8, f_8C0B29E8, f_8C0B29E8, f_8C0B29E8,
    f_8C0B2A0A, f_8C0B2A6A, f_8C0B2A0A, f_8C0B2A48,
    f_8C0B2A48, f_8C0B2A48, f_8C0B2A48, f_8C0B2A0A,
    f_8C0B2A0A, f_8C0B2A0A, f_8C0B2A0A, f_8C0B29E8,
    f_8C0B29E8, f_8C0B29E8, f_8C0B29E8, f_8C0B29E8,
    f_8C0B29E8, f_8C0B29E8, f_8C0B29E8, f_8C0B29E8,
    f_8C0B29E8, f_8C0B29E8, f_8C0B29E8, f_8C0B29E8,
    f_8C0B29E8, f_8C0B29E8, f_8C0B29E8, f_8C0B29E8,
    f_8C0B29E8, f_8C0B29E8, f_8C0B29E8, f_8C0B29E8,
    f_8C0B29E8, f_8C0B29E8, f_8C0B29E8, f_8C0B29E8,
    f_8C0B29E8, f_8C0B29E8, f_8C0B29E8, f_8C0B29E8,
    f_8C0B29E8, f_8C0B29E8, f_8C0B29E8, f_8C0B29E8,
    f_8C0B29E8, f_8C0B29E8, f_8C0B29E8, f_8C0B29E8,
    f_8C0B29E8, f_8C0B29E8, f_8C0B29E8, f_8C0B29E8,
    f_8C0B29E8, f_8C0B29E8, f_8C0B29E8, f_8C0B29E8,
    f_8C0B29E8, f_8C0B29E8, f_8C0B29E8, f_8C0B29E8,
    f_8C0B29E8, f_8C0B29E8, f_8C0B29E8, f_8C0B29E8,
    f_8C0B29E8, f_8C0B29E8, f_8C0B29E8, f_8C0B29E8,
    f_8C0B29E8, f_8C0B29E8, f_8C0B29E8, f_8C0B29E8,
    f_8C0B29E8, f_8C0B29E8, f_8C0B29E8, f_8C0B29E8,
    f_8C0B29E8, f_8C0B29E8, f_8C0B29E8, f_8C0B29E8,
    f_8C0B29E8, f_8C0B29E8, f_8C0B29E8, f_8C0B29E8,
    f_8C0B29E8, f_8C0B29E8, f_8C0B29E8, f_8C0B29E8,
    f_8C0B29E8, f_8C0B29E8, f_8C0B29E8, f_8C0B29E8,
    f_8C0B29E8, f_8C0B29E8, f_8C0B29E8
};
long (*g_8C12C3E8[103])(unsigned char a, unsigned char b, unsigned char c) = {
    f_8C0B2B50, f_8C0B2B72, f_8C0B2BC8, f_8C0B2C1C,
    f_8C0B2C70, f_8C0B2CC4, f_8C0B2D4E, f_8C0B2D18,
    f_8C0B2B50, f_8C0B2D8E, f_8C0B2B50, f_8C0B2E1C,
    f_8C0B2E6E, f_8C0B2E6E, f_8C0B2EAE, f_8C0B2B50,
    f_8C0B2B50, f_8C0B2B50, f_8C0B2B50, f_8C0B2EEE,
    f_8C0B2F10, f_8C0B2F32, f_8C0B2F54, f_8C0B2F76,
    f_8C0B2F98, f_8C0B2FBA, f_8C0B2FDC, f_8C0B2FFE,
    f_8C0B3020, f_8C0B3042, f_8C0B3064, f_8C0B3086,
    f_8C0B3196, f_8C0B30CA, f_8C0B30EC, f_8C0B310E,
    f_8C0B3130, f_8C0B3152, f_8C0B3174, f_8C0B3196,
    f_8C0B31B8, f_8C0B31DA, f_8C0B31FC, f_8C0B321E,
    f_8C0B3240, f_8C0B3262, f_8C0B3284, f_8C0B32A6,
    f_8C0B32C8, f_8C0B32EA, f_8C0B330C, f_8C0B332E,
    f_8C0B3350, f_8C0B3460, f_8C0B3394, f_8C0B33B6,
    f_8C0B33D8, f_8C0B33FA, f_8C0B341C, f_8C0B343E,
    f_8C0B3460, f_8C0B3482, f_8C0B34A4, f_8C0B34C6,
    f_8C0B34E8, f_8C0B350A, f_8C0B352C, f_8C0B354E,
    f_8C0B3570, f_8C0B3592, f_8C0B35B4, f_8C0B35D6,
    f_8C0B35F8, f_8C0B361A, f_8C0B372A, f_8C0B365E,
    f_8C0B3680, f_8C0B36A2, f_8C0B36C4, f_8C0B36E6,
    f_8C0B3708, f_8C0B372A, f_8C0B374C, f_8C0B3826,
    f_8C0B3900, f_8C0B39C2, f_8C0B3AB4, f_8C0B3B98,
    f_8C0B3C78, f_8C0B3CD0, f_8C0B3DA4, f_8C0B3E78,
    f_8C0B3F36, f_8C0B4014, f_8C0B40E8, f_8C0B41B4,
    f_8C0B421C, f_8C0B42F0, f_8C0B43C4, f_8C0B4482,
    f_8C0B4560, f_8C0B4634, f_8C0B4700
};
short (*g_8C12C584[13])(BOX *a, BOX *b) = {
    f_8C0B4964, f_8C0B4984, f_8C0B49A4, f_8C0B49C4,
    f_8C0B49E4, f_8C0B4A04, f_8C0B4A24, f_8C0B4A44,
    f_8C0B4A64, f_8C0B4A84, f_8C0B4AA4, f_8C0B4AC4,
    f_8C0B4AE4
};
unsigned char g_8C12C5B8[8] = {
    0, 1, 2, 3, 0, 1, 2, 3
};
