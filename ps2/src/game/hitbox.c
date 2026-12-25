/* hitbox.c - the fighters' boxes: the list of fighters to test each frame, the boxes' timers
 * and flags, which fighters a box may touch, ...
 */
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
    int l72;                   /* 72 */
    int l76;                   /* 76 */
    union {
        int l;
        short w;
    } push;                     /* 80: how far it pushes */
    char unk84[56];
    unsigned char b140;         /* 140 */
    char unk141[3];
    float f144;                 /* 144 */
    float f148;                 /* 148 */
    char unk152[4];
    int l156;                  /* 156 */
    int l160;                  /* 160 */
    int l164;                  /* 164 */
    int l168;                  /* 168 */
    int l172;                  /* 172 */
    char unk176[4];
    int l180[4];               /* 180 */
    int l196[4];               /* 196 */
    short w212;                 /* 212 */
    short w214;                 /* 214 */
    char b216;                  /* 216 */
    char b217;                  /* 217 */
    char unk218[2];
    unsigned int l220;         /* 220: its id */
    char unk224[4];
    unsigned int l228;         /* 228 */
    char unk232[2];
    unsigned short w234;        /* 234: its character */
    short w236;        /* 236 */
    char unk238[2];
    short w240;                 /* 240: its action */
    unsigned short w242;        /* 242: the action asked for */
    char unk244[2];
    unsigned char b246;         /* 246: a state asked for, 255 none */
    char b247;         /* 247 */
    char unk248[268];
    unsigned char b516;         /* 516 */
    char unk517[99];
    char mot[8];                /* 616 */
    unsigned int l624;         /* 624 */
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
    int l864;                  /* 864 */
    struct ftr *p868;           /* 868: who it throws */
    unsigned char b872;         /* 872: the throw's row */
    unsigned char b873;         /* 873 */
    char unk874[2];
    unsigned char b876;         /* 876: 2 while it is thrown */
    unsigned char b877;         /* 877 */
    unsigned char b878;         /* 878 */
    unsigned char b879;         /* 879 */
    int l880;                  /* 880 */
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
    unsigned short w932;                 /* 932 */
    unsigned char b934;         /* 934 */
    char unk935[229];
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
    TASK *t176[8];               /* 176: the partners' tasks */ /* +0xC0 here */
    char unkE0[32];
    TASK *t208[8];               /* 208 */ /* +0x100 here */
    char unk120[44];
    MEMBER team[3];              /* 252 */ /* +0x14C here */
    char unk1AC[156];
} PLAYER;                       /* 0x248 bytes; a field's name carries its place on the arcade */
extern PLAYER teams[4];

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

/* a fighter's boxes, by the place they have on the PS2 */
typedef struct {
    char unk0[788];
    BOX box[14];                /* 788 */
} FBOX;

/* what a contact gives one of the two fighters (16 bytes) */
typedef struct {
    unsigned char b0;           /* 0 */
    unsigned char b1;           /* 1 */
    unsigned char b2;           /* 2 */
    unsigned char b3;           /* 3 */
    int l4;                    /* 4 */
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
    unsigned int l8;           /* 8 */
} MOT;

/* the fighters to test this frame */
typedef struct {
    FTR *p;
    unsigned int id;
} HENTRY;
typedef struct {
    short x;
    short y;
} SXY;

extern void (*D_00365CC0[4])(FTR *p);
extern void (*D_00365CD0[4])(FTR *p);
FTR *func_00189FE0(unsigned int id);
void func_00194560(void);
void func_00194950(void);
void func_00197290(void);

/* the file's variables, in the order they have in RAM (8C35A79C-8C35AB34) */
HENTRY D_009BD1A0[64];
unsigned short D_009BD198;
/* the two fighters' centres and half sizes, as the overlap test sees them */
short D_009BD190;
FTR *D_009BD188;
FTR *D_009BD180;
FTR *D_009BD178_2;
int D_009BD170;
unsigned char D_009BD168;
unsigned short D_009BD160;
float D_009BD158;
float D_009BD150;
HBOX *D_009BD148;
SXY *D_009BD140;                        /* where the fighter is */
short D_009BD138;
short D_009BD130;
short D_009BD128;
short D_009BD120;
short D_009BD118;
short D_009BD110;
float D_009BD108;
float D_009BD100;
FTR *D_009BD0F8;
int D_009BD0F0;
unsigned char D_009BD0E8;
short D_009BD0E0;
float D_009BD0D8;
float D_009BD0D0;
HBOX *D_009BD0C8;
SXY *D_009BD0C0;                        /* where the fighter is */
short D_009BD0B8;
short D_009BD0B0;
short D_009BD0A8;
short D_009BD0A0;
short D_009BD098;
short D_009BD090;
float D_009BD088;
float D_009BD080;
unsigned char D_009BD078;
unsigned char D_009BD070;
short D_009BCF50[12][12];
extern TASK *D_009BDBC8[][146];     /* in the players' block: each member's task */

extern unsigned char D_009E9780;       /* the mode */
extern unsigned int D_01DFBEE4;
extern unsigned int D_01DFBEDC;

extern unsigned char D_009E9720;       /* PRACTICE: the side of the dummy */
FTR *func_0018A040(int side);

extern unsigned char D_0092F35B;
extern FTR *D_009BD178;

void func_00193D60(void)
{
    unsigned short i;

    for (i = 0; i < 64; i++) {
        D_009BD1A0[i].p = 0;
        D_009BD1A0[i].id = 0;
    }
    D_009BD198 = 0;
}

/* puts a fighter in this frame's list */
int func_00193DE0(FTR *p)
{
    HBOX *h;
    FTR *q;

    q = func_00189FE0(p->l220);
    if (!(q->b1264 & 128)) {
        h = (HBOX *)&p->x788[0];
        if (!(h->w144 & 128)) {
            if (D_009BD198 < 64) {
                D_009BD1A0[D_009BD198].p = p;
                D_009BD1A0[D_009BD198].id = p->l220;
                D_009BD198++;
                return 0;
            }
        }
    }
    return -1;
}

void func_00193E80(HBOX *h)
{
    h->w144 &= ~1;
}

void func_00193E90(HBOX *h)
{
    h->w144 &= ~6;
}

/* clears a fighter's throw and its boxes' state */
void func_00193EA0(FTR *p)
{
    int i;
    int j;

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

void func_00193F30(FTR *p)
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

void func_00193F70(FTR *p)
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

void func_00193FB0(FTR *p)
{
    unsigned short k;
    HBOX *h;

    if (p->l624 & 32) {
        h = (HBOX *)&p->x788[0];
        k = ((h->b138 & 192) >> 6) & 3;
        D_00365CC0[k](p);
    }
}

void func_00194000(FTR *p)
{
    HBOX *h;
    MOT *m;

    h = (HBOX *)&p->x788[0];
    m = (MOT *)&p->mot[0];
}

void func_00194010(FTR *p)
{
    HBOX *h;

    h = (HBOX *)&p->x788[0];
    h->w144 &= ~6;
}

void func_00194020(FTR *p)
{
    HBOX *h;

    h = (HBOX *)&p->x788[0];
    h->w144 |= 4;
}

void func_00194030(FTR *p)
{
    HBOX *h;

    h = (HBOX *)&p->x788[0];
    h->w144 |= 4;
    h->w144 &= ~2;
}

void func_00194050(FTR *p)
{
    unsigned short k;
    HBOX *h;

    if (p->l624 & 32) {
        h = (HBOX *)&p->x788[0];
        k = ((h->b141 & 12) >> 2) & 3;
        D_00365CD0[k](p);
    }
}

void func_001940A0(FTR *p)
{
    HBOX *h;
    MOT *m;

    h = (HBOX *)&p->x788[0];
    m = (MOT *)&p->mot[0];
}

void func_001940B0(FTR *p)
{
    HBOX *h;

    h = (HBOX *)&p->x788[0];
    h->w144 &= ~0x300;
}

void func_001940C0(FTR *p)
{
    HBOX *h;

    h = (HBOX *)&p->x788[0];
    h->w144 |= 512;
}

void func_001940D0(FTR *p)
{
    HBOX *h;

    h = (HBOX *)&p->x788[0];
    h->w144 |= 512;
    h->w144 &= ~256;
}

/* the tests of who a box may touch */
int func_00194120(FTR *a, FTR *b)
{
    if (((unsigned int)b->b852 < 2) && !(b->fl[2] & 24)) {
        return 1;
    }
    return 0;
}

int func_00194160(FTR *a, FTR *b)
{
    int r;

    if (b->b852 == 0) {
        r = func_00194120(a, b);
    } else {
        r = 0;
    }
    return r;
}

int func_00194190(FTR *a, FTR *b)
{
    if (b->b852 == 1) {
        return func_00194120(a, b);
    }
    return 0;
}

int func_001941C0(FTR *a, FTR *b)
{
    if (b->b852 == 2) {
        return 1;
    }
    return 0;
}

int func_001941D0(FTR *a, FTR *b)
{
    return 1;
}

int func_001941E0(FTR *a, FTR *b)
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
    int l0;                    /* 0 */
    char b4;
    unsigned char b5;           /* 5 */
    char unk6[2];
    float f8;                   /* 8 */
    float f12;                  /* 12 */
    HBOX *h;                    /* 16 */
    FTR *p;                     /* 20 */
    char unk24[24];
} HSIDE;

extern int (*g_8C12C234[6])(FTR *a, FTR *b);
char *func_0018D800(unsigned short chr, int a);

/* box n of fighter a against fighter b: 1 when it touches, with the contact filled in */
extern int (*D_00365CE0[6])(FTR *a, FTR *b);
/* box n of fighter a against fighter b: 1 when it touches, with the contact filled in */
int func_001941F0(FTR *a, FTR *b, CONTACT *c, unsigned char n)
{
    int k;
    unsigned char lvl; int o = n * 10;
    unsigned char w1639;
    unsigned char u;
    FTR *q;
    lvl = ((FBOX *)(o + (int)a))->box[0].lvl;
    if (!(b->l220 & 768)) {
        return 0;
    }
    if ((lvl == 0) || (lvl > 16)) {
        return 0;
    }
    if ((lvl = lvl - 1) >= 16) {
        return 0;
    }
    w1639 = func_0018D800(a->w234, 3)[lvl];
    u = (w1639 - 1) % 4;
    w1639 = (w1639 - 1) / 4;
    if (c->on && (u < c->pri)) {
        return 0;
    }
    if (w1639 != 5) {
        for (k = 3; k >= 0; k--) {
            if ((b->b643 & (1 << k)) && (u == k)) {
                return 0;
            }
        }
    }
    if (!D_00365CE0[w1639](a, b)) {
        return 0;
    }
    if ((D_009E9780 == 7) && (!teams[D_009E9720].b7)) {
        q = func_0018A040(D_009E9720);
        if ((q == a) && (q->fl2[1] & 128)) {
            return 0;
        }
    }
    c->on = 1;
    c->pri = u;
    c->b36 = (b->l220 & 12) >> 2;
    c->b37 = (b->l220 & 48) >> 4;
    c->b38 = (a->l220 & 12) >> 2;
    c->b39 = (a->l220 & 48) >> 4;
    u = ((FBOX *)&((unsigned char *)(n * 10))[(int)a])->box[0].b6;
    w1639 = ((FBOX *)&((unsigned char *)(n * 10))[(int)a])->box[0].b5;
    if (a->b140 & 2) {
        w1639 |= 64;
    } else {
        w1639 &= 191;
    }
    c->h20.b0 = 2;
    c->h20.b2 = w1639;
    c->h20.b1 = lvl;
    c->h20.b3 = u;
    c->h20.l4 = D_009BD170;
    c->h20.p8 = a;
    c->h20.b12 = lvl;
    c->h20.b13 = w1639;
    c->h4.b0 = 2;
    c->h4.b2 = w1639;
    c->h4.b1 = lvl;
    c->h4.b3 = u;
    c->h4.l4 = D_009BD0F0;
    c->h4.p8 = b;
    c->h4.b12 = lvl;
    c->h4.b13 = w1639;
    return 1;
}

/* two contacts between the same fighters: the stronger one stays */
int func_001944E0(CONTACT *a, CONTACT *b, CONTACT *c)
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

short func_00196AE0(BOX *a, BOX *b, short n);

int func_001941F0(FTR *a, FTR *b, CONTACT *c, unsigned char n);

/* the frame's box tests: every fighter's attack boxes against the others', then the
 * contacts kept are handed to the two fighters */
void func_00194560(void)
{
    int i;
    int j;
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
    for (i = 0; i < D_009BD198; i++) {
        b = D_009BD1A0[i].p;
        s1 = (b->l220 & 12) >> 2;
        m1 = (b->l220 & 48) >> 4;
        D_009BD0C8 = (HBOX *)b->x788;
    l1:                         /* labels: SHC forgets what its registers hold */
        D_009BD0C0 = (SXY *)&b->x;
        D_009BD0E8 = b->b140;
        D_009BD0D8 = b->f144;
        D_009BD0D0 = b->f148;
        for (j = 0; j < D_009BD198; j++) {
            a = D_009BD1A0[j].p;
            s2 = (a->l220 & 12) >> 2;
            if (s2 != s1) {
                m2 = (a->l220 & 48) >> 4;
                D_009BD148 = (HBOX *)a->x788;
            l2:
                D_009BD140 = (SXY *)&a->x;
                D_009BD168 = a->b140;
                D_009BD158 = a->f144;
                D_009BD150 = a->f148;
                if (D_009BD148->b139 & D_009BD148->b138 & 16) {
                    if (!func_00196AE0(&((BOX *)&a->x788[0])[4], (BOX *)&b->x788[60], D_009BD0C8->w136)) {
                        func_001941F0(a, b, &c[s1][m1], 4);
                    }
                }
                if (D_009BD148->b139 & D_009BD148->b138 & 32) {
                    if (!func_00196AE0(&((BOX *)&a->x788[0])[5], (BOX *)&b->x788[60], D_009BD0C8->w136)) {
                        func_001941F0(a, b, &c[s1][m1], 5);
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
                    if (func_001944E0(&c[i][j], cc, &c[cc->b38][cc->b39])) {
                        break;
                    }
                }
                a = teams[i].tasks[j]->work;
                b = teams[c[i][j].b38].tasks[c[i][j].b39]->work;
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
                D_009BD198 = 0;
            }
        }
    }
}

extern int (*D_00365D00[])(unsigned char a, unsigned char b, unsigned char c);
extern unsigned char box_class_table[256];
short func_001970F0(void);
short func_00197190(void);
short func_001970D0(void);
short func_00196410(BOX *a, BOX *b);
void func_00197BD0(void);
short func_00194AE0(void);
short func_00194C00(unsigned short i, unsigned short j);
short func_00194CF0(unsigned char a, unsigned char b, unsigned char c);
short func_00194E10(unsigned char a, unsigned char b, unsigned char c);

/* the frame's body tests: every pair of fighters of different sides */
void func_00194950(void)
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
    if (D_009BD198) {
        for (n = D_009BD198; n > 0; n--) {
            D_009BD178_2 = D_009BD1A0[i].p;
            D_009BD170 = D_009BD1A0[i].id;
            i++;
            r1 = func_001970F0();
            if (r1 != -1) {
                for (m = D_009BD198; m > 0; m--) {
                    D_009BD0F8 = D_009BD1A0[j].p;
                    D_009BD0F0 = D_009BD1A0[j].id;
                    j++;
                    r2 = func_00197190();
                    if (r2 != -1) {
                        if ((D_009BD170 & 12) != (D_009BD0F0 & 12)) {
                            r3 = func_00194AE0();
                            if (r3 == -1) {
                                break;
                            }
                        }
                    }
                }
                j = 0;
            }
        }
        D_009BD198 = 0;
    }
    func_00197BD0();
}

/* the body boxes of the two fighters against each other */
short func_00194AE0(void)
{
    short r;
    short s;
    unsigned short i;
    unsigned short j;
    unsigned char k;
    unsigned char l;

    k = D_009BD148->b139 & D_009BD148->b138;
    l = D_009BD0C8->b139 & D_009BD0C8->b138;
    for (i = 0; i < 4; i++) {
        if (k & (1 << i)) {
            if (D_009BD148->w144 & 3) {
                return -1;
            }
            for (j = 0; j < 4; j++) {
                if (l & (1 << j)) {
                    r = func_001970D0();
                    if (r != -1) {
                        s = func_00194C00(i, j);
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
short func_00194C00(unsigned short i, unsigned short j)
{
    short r;
    BOX *pa;
    BOX *pb;
    unsigned char la;
    unsigned char t;
    unsigned char lb;

    pa = &D_009BD148->box[i];
    la = pa->lvl;
    pb = &D_009BD0C8->box[j];
    lb = pb->lvl;
    t = box_class_table[la];
    r = func_00194CF0(t, la, pa->b6);
    if (r == -1) {
        return -1;
    }
    r = func_00194E10(t, la, lb);
    if (r == -1) {
        return -1;
    }
    func_00196410(pa, pb);
    return -1;
}

short func_00194CF0(unsigned char a, unsigned char b, unsigned char c)
{
    short r;

    return r = D_00365D00[a](a, b, c);
}

extern int (*D_00365EA0[])(unsigned char a, unsigned char b, unsigned char c);
unsigned char func_001970A0(unsigned char c);

int func_00194D30(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_00194D40(unsigned char a, unsigned char b, unsigned char c)
{
    D_009BD078 = func_001970A0(c);
    return 0;
}

int func_00194D70(unsigned char a, unsigned char b, unsigned char c)
{
    return 0;
}

int func_00194D80(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char k;
    unsigned char v;
    unsigned short idx;
    short r;
    char *tab;

    k = b - 112;
    tab = func_0018D800(D_009BD160, 2);
    v = tab[k];
    v = v + 128;
    idx = box_class_table[v];
    r = D_00365D00[idx](idx, b, c);
    return r;
}

short func_00194E10(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned short idx;
    short r;

    idx = box_class_table[c];
    r = D_00365EA0[idx](a, b, c);
    return r;
}

int func_00194E60(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_00194E70(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;

    v = b;
    v = v - 15;
    if (v > 12 && !(D_009BD148->b140 & 16)) {
        return 0;
    }
    return -1;
}

int func_00194EC0(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;

    v = b;
    v = v - 15;
    if (v > 12 && !(D_009BD148->b140 & 8)) {
        return 0;
    }
    return -1;
}

int func_00194F10(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;

    v = b;
    v = v - 15;
    if (v > 12 && !(D_009BD148->b140 & 4)) {
        return 0;
    }
    return -1;
}

int func_00194F60(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;

    v = b;
    v = v - 15;
    if (v > 12 && !(D_009BD148->b140 & 2)) {
        return 0;
    }
    return -1;
}

int func_00194FB0(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;

    v = b;
    v = v - 15;
    if (v > 12 && !(D_009BD148->b140 & 1)) {
        return 0;
    }
    return -1;
}

int func_00195000(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;

    v = b;
    if (v == 111) {
        return 0;
    }
    return -1;
}

int func_00195020(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;

    v = b;
    v = v - 15;
    if (v > 12) {
        return 0;
    }
    return -1;
}

int func_00195040(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char k;
    unsigned char v;
    unsigned short idx;
    short r;
    char *tab;

    k = c - 112;
    tab = func_0018D800(D_009BD0E0, 2);
    v = tab[k];
    v = v + 128;
    idx = box_class_table[v];
    r = D_00365EA0[idx](a, b, c);
    return r;
}

int func_001950E0(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;

    v = b;
    v = v - 15;
    if (v < 13 && (D_009BD0F0 & 0x600C00)) {
        return 0;
    }
    return -1;
}

short func_00195130(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;

    v = b;
    v = v - 15;
    if (v < 13) {
        return 0;
    }
    return -1;
}

short func_00195160(unsigned char a, unsigned char b, unsigned char c)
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
int func_00195190(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_001951A0(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_001951B0(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_001951C0(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_001951D0(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_001951E0(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_001951F0(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_00195200(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_00195210(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_00195220(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_00195230(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_00195240(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_00195250(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_00195260(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_00195270(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_00195280(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_00195290(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_001952A0(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_001952B0(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_001952C0(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_001952D0(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_001952E0(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_001952F0(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_00195300(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_00195310(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_00195320(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_00195330(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_00195340(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_00195350(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_00195360(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_00195370(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_00195380(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_00195390(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_001953A0(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_001953B0(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_001953C0(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_001953D0(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_001953E0(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_001953F0(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_00195400(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_00195410(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_00195420(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_00195430(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_00195440(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_00195450(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_00195460(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_00195470(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_00195480(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_00195490(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_001954A0(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_001954B0(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_001954C0(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_001954D0(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_001954E0(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_001954F0(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_00195500(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_00195510(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_00195520(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_00195530(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

int func_00195540(unsigned char a, unsigned char b, unsigned char c)
{
    return -1;
}

unsigned char func_00164B90(int ch, unsigned char a, unsigned short b);

/* the kinds of boxes that touch only in some states */
int func_00195550(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;
    unsigned char ok;

    ok = 0;
    v = b;
    if (D_009BD170 & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if (!(D_009BD188->fl[1] & 8192)) {
            if (!(D_009BD148->b140 & 128)) {
                k = func_00164B90(D_009BD188->w234, D_009BD188->b247, D_009BD188->w236);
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

int func_00195610(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;
    unsigned char ok;

    ok = 0;
    v = b;
    if (D_009BD170 & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if (!(D_009BD188->fl[1] & 8192)) {
            if (D_009BD148->b140 & 128) {
                k = func_00164B90(D_009BD188->w234, D_009BD188->b247, D_009BD188->w236);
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

int func_001956D0(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;
    unsigned char ok;

    ok = 0;
    v = b;
    if (D_009BD170 & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if (!(D_009BD188->fl[1] & 8192)) {
            k = func_00164B90(D_009BD188->w234, D_009BD188->b247, D_009BD188->w236);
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

int func_00195770(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;
    unsigned char ok;

    ok = 0;
    v = b;
    if (D_009BD170 & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if (D_009BD188->fl[1] & 8192) {
            return 0;
        }
        if (!(D_009BD148->b140 & 128)) {
            k = func_00164B90(D_009BD188->w234, D_009BD188->b247, D_009BD188->w236);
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

int func_00195860(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;
    unsigned char ok;

    ok = 0;
    v = b;
    if (D_009BD170 & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if (!(D_009BD188->fl[1] & 8192)) {
            if (D_009BD148->b140 & 128) {
                k = func_00164B90(D_009BD188->w234, D_009BD188->b247, D_009BD188->w236);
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

int func_00195950(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;
    unsigned char ok;

    ok = 0;
    v = b;
    if (D_009BD170 & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if (!(D_009BD188->fl[1] & 8192)) {
            return 0;
        }
        k = func_00164B90(D_009BD188->w234, D_009BD188->b247, D_009BD188->w236);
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

int func_00195A30(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;

    v = b;
    if (D_009BD170 & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        return 0;
    }
    return -1;
}

int func_00195A70(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;

    v = b;
    if (D_009BD170 & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if (!(D_009BD078 & 4) && !(D_009BD188->fl[1] & 8192) && !(D_009BD148->b140 & 128)) {
            k = func_00164B90(D_009BD188->w234, D_009BD188->b247, D_009BD188->w236);
            k = k & 240;
            if (k & 32) {
                return 0;
            }
        }
    }
    return -1;
}

int func_00195B30(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;

    v = b;
    if (D_009BD170 & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if (!(D_009BD078 & 4) && !(D_009BD188->fl[1] & 8192) && !(D_009BD148->b140 & 128)) {
            k = func_00164B90(D_009BD188->w234, D_009BD188->b247, D_009BD188->w236);
            k = k & 240;
            if (k & 32) {
                return 0;
            }
        }
    }
    return -1;
}

int func_00195BF0(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;

    v = b;
    if (D_009BD170 & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if (!(D_009BD078 & 4) && !(D_009BD188->fl[1] & 8192)) {
            k = func_00164B90(D_009BD188->w234, D_009BD188->b247, D_009BD188->w236);
            k = k & 240;
            if (k & 32) {
                return 0;
            }
        }
    }
    return -1;
}

int func_00195CA0(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;

    v = b;
    if (D_009BD170 & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if (!(D_009BD078 & 4)) {
            if (!(D_009BD188->fl[1] & 8192)) {
                return 0;
            }
            if (!(D_009BD148->b140 & 128)) {
                k = func_00164B90(D_009BD188->w234, D_009BD188->b247, D_009BD188->w236);
                k = k & 240;
                if (k & 112) {
                    return 0;
                }
            }
        }
    }
    return -1;
}

int func_00195D70(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;

    v = b;
    if (D_009BD170 & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if (!(D_009BD078 & 4) && !(D_009BD188->fl[1] & 8192) && !(D_009BD148->b140 & 128)) {
            k = func_00164B90(D_009BD188->w234, D_009BD188->b247, D_009BD188->w236);
            k = k & 240;
            if (k & 112) {
                return 0;
            }
        }
    }
    return -1;
}

int func_00195E30(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;

    v = b;
    if (D_009BD170 & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if (!(D_009BD078 & 4)) {
            if (!(D_009BD188->fl[1] & 8192)) {
                return 0;
            }
            k = func_00164B90(D_009BD188->w234, D_009BD188->b247, D_009BD188->w236);
            k = k & 240;
            if (k & 112) {
                return 0;
            }
        }
    }
    return -1;
}

int func_00195EE0(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;

    v = b;
    if (D_009BD170 & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13 && !(D_009BD078 & 4)) {
        return 0;
    }
    return -1;
}

int func_00195F40(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;

    v = b;
    if (D_009BD170 & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if ((D_009BD078 & 4) && !(D_009BD188->fl[1] & 8192) && !(D_009BD148->b140 & 128)) {
            k = func_00164B90(D_009BD188->w234, D_009BD188->b247, D_009BD188->w236);
            k = k & 240;
            if (k & 32) {
                return 0;
            }
        }
    }
    return -1;
}

int func_00196000(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;

    v = b;
    if (D_009BD170 & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if ((D_009BD078 & 4) && !(D_009BD188->fl[1] & 8192) && !(D_009BD148->b140 & 128)) {
            k = func_00164B90(D_009BD188->w234, D_009BD188->b247, D_009BD188->w236);
            k = k & 240;
            if (k & 32) {
                return 0;
            }
        }
    }
    return -1;
}

int func_001960C0(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;

    v = b;
    if (D_009BD170 & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if ((D_009BD078 & 4) && !(D_009BD188->fl[1] & 8192)) {
            k = func_00164B90(D_009BD188->w234, D_009BD188->b247, D_009BD188->w236);
            k = k & 240;
            if (k & 32) {
                return 0;
            }
        }
    }
    return -1;
}

int func_00196170(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;

    v = b;
    if (D_009BD170 & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if (D_009BD078 & 4) {
            if (!(D_009BD188->fl[1] & 8192)) {
                return 0;
            }
            if (!(D_009BD148->b140 & 128)) {
                k = func_00164B90(D_009BD188->w234, D_009BD188->b247, D_009BD188->w236);
                k = k & 240;
                if (k & 112) {
                    return 0;
                }
            }
        }
    }
    return -1;
}

int func_00196240(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;

    v = b;
    if (D_009BD170 & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if ((D_009BD078 & 4) && !(D_009BD188->fl[1] & 8192) && !(D_009BD148->b140 & 128)) {
            k = func_00164B90(D_009BD188->w234, D_009BD188->b247, D_009BD188->w236);
            k = k & 240;
            if (k & 112) {
                return 0;
            }
        }
    }
    return -1;
}

int func_00196300(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;

    v = b;
    if (D_009BD170 & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13) {
        if (D_009BD078 & 4) {
            if (!(D_009BD188->fl[1] & 8192)) {
                return 0;
            }
            k = func_00164B90(D_009BD188->w234, D_009BD188->b247, D_009BD188->w236);
            k = k & 240;
            if (k & 112) {
                return 0;
            }
        }
    }
    return -1;
}

int func_001963B0(unsigned char a, unsigned char b, unsigned char c)
{
    unsigned char v;
    unsigned char k;

    v = b;
    if (D_009BD170 & 3072) {
        return -1;
    }
    v = v - 15;
    if (v > 13 && (D_009BD078 & 4)) {
        return 0;
    }
    return -1;
}

extern short (*D_00366040[])(BOX *a, BOX *b);
void func_001969B0(BOX *a, BOX *b);
void func_00196F10(void);
void func_00197070(HALF *p);

/* a body box of the first fighter against one of the second: who pushes whom */
short func_00196410(BOX *a, BOX *b)
{
    short r1;
    short r2;
    unsigned char la;
    unsigned char lb;
    unsigned short wa;
    unsigned short wb;
    HALF *p;

    p = &D_009BD0C8->h88;
    r1 = func_00196AE0(a, b, D_009BD0C8->w134);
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
        r2 = D_00366040[wb](a, b);
        if (r2 < 0) {
            return -1;
        }
        func_001969B0(a, b);
        if (D_009BD170 & 0x600C00) {
            if (!(D_009BD0F0 & 0x600C00) && D_009BD0C8->h88.b1 < 32) {
                D_009BD0C8->h88.b0 = 0;
                D_009BD0C8->h88.b1 = 0;
                D_009BD0C8->h88.b3 = 0;
            }
            if (wa >= 9) {
                if (D_009BD148->w144 & 4) {
                    D_009BD148->w144 |= 2;
                }
            } else if (wb < 9) {
            }
        } else {
            if (D_009BD148->w144 & 4) {
                D_009BD148->w144 |= 2;
            }
        }
        return -1;
    }
    if (D_009BD0F0 & 0x600C00) {
        func_001969B0(a, b);
        if (D_009BD148->w144 & 4) {
            D_009BD148->w144 = D_009BD148->w144 | 2;
        }
        if (D_009BD0F0 & 768) {
            func_00196F10();
            func_00197070(p);
        }
        return -1;
    } else {
        func_001969B0(a, b);
        if (D_009BD148->w144 & 4) {
            D_009BD148->w144 = D_009BD148->w144 | 2;
        }
        if (D_009BD0F0 & 768) {
            func_00196F10();
            func_00197070(p);
        }
        return -1;
    }
}

extern unsigned char D_00366078[8];
int func_00196750(BOX *a, BOX *b);
unsigned int func_00196860(BOX *a, BOX *b);

int func_00196680(BOX *a, BOX *b)
{
    return func_00196750(a, b);
}

int func_00196690(BOX *a, BOX *b)
{
    return func_00196750(a, b);
}

int func_001966A0(BOX *a, BOX *b)
{
    return func_00196750(a, b);
}

int func_001966B0(BOX *a, BOX *b)
{
    return func_00196750(a, b);
}

int func_001966C0(BOX *a, BOX *b)
{
    return func_00196750(a, b);
}

int func_001966D0(BOX *a, BOX *b)
{
    return func_00196750(a, b);
}

int func_001966E0(BOX *a, BOX *b)
{
    return func_00196750(a, b);
}

int func_001966F0(BOX *a, BOX *b)
{
    return func_00196750(a, b);
}

int func_00196700(BOX *a, BOX *b)
{
    return func_00196750(a, b);
}

int func_00196710(BOX *a, BOX *b)
{
    return func_00196860(a, b);
}

int func_00196720(BOX *a, BOX *b)
{
    return func_00196860(a, b);
}

int func_00196730(BOX *a, BOX *b)
{
    return func_00196860(a, b);
}

int func_00196740(BOX *a, BOX *b)
{
    return func_00196860(a, b);
}

/* body box against body box: the second may be pushed */
int func_00196750(BOX *a, BOX *b)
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
    D_009BD188->fl[2] &= ~0x02000000;
    wa = wa & 15;
    wb = wb & 15;
    if (D_00366078[wa] < D_00366078[wb]) {
        return -1;
    }
    if (wa == 8 && wb == 8) {
        return -1;
    }
    if (!(D_009BD170 & 0x600C00)) {
        if (D_009BD0F0 & 0x600C00) {
            D_009BD188->fl[2] |= 0x02000000;
        }
        if (!(D_009BD0F0 & 0x600C00)) {
            return -1;
        }
    }
    return 0;
}

unsigned int func_00196860(BOX *a, BOX *b)
{
    unsigned char la;
    unsigned short wa;
    unsigned char lb;
    unsigned short wb;
    unsigned char i;

    la = a->lvl;
    wa = la;
    lb = b->lvl;
    wb = lb;
    wa = wa - 15;
    wb = wb - 24;
    if (wa > 3) {
        return -1;
    }
    if (D_009BD0F0 & 0x108300) {
        return -1;
    }
    if (D_00366078[wa] > wb) {
        return -1;
    }
    if (D_009E9780 == 7) {
        for (i = 0; i < (D_0092F35B == 1 ? 8 : 16); i++) {
            if (!teams[D_009E9720 ^ 1].t176[i]) {
                break;
            }
            if (D_009BD178 == teams[D_009E9720 ^ 1].t208[i]->work) {
                D_01DFBEDC |= 0x10000;
            }
        }
    }
    return 0;
}

/* two body boxes touch: each fighter keeps who it touched */
void func_001969B0(BOX *a, BOX *b)
{
    HALF *pa72;
    HALF *pa88;
    HALF *pb72;
    HALF *pb88;

    if (D_009BD178_2->b140 & 2) {
        a->b5 |= 64;
    } else {
        a->b5 &= 191;
    }
    if (D_009BD0F8->b140 & 2) {
        b->b5 |= 64;
    } else {
        b->b5 &= 191;
    }
    pa72 = &D_009BD148->h72;
    pa88 = &D_009BD148->h88;
    pb72 = &D_009BD0C8->h72;
    pb88 = &D_009BD0C8->h88;
    pb88->b0 = 1;
    pb88->b1 = a->lvl;
    pb88->b2 = a->b5;
    pb88->b3 = a->b6;
    pb88->l4 = D_009BD170;
    pb88->p8 = D_009BD178_2;
    pb88->b12 = b->lvl;
    pb88->b13 = b->b5;
    if (!(pa72->b0 & 1)) {
        pa72->b0 = 1;
        pa72->b1 = b->lvl;
        pa72->b2 = b->b5;
        pa72->b3 = b->b6;
        pa72->l4 = D_009BD0F0;
        pa72->p8 = D_009BD0F8;
        pa72->b12 = a->lvl;
        pa72->b13 = a->b5;
    }
    D_009BD148->w144 = D_009BD148->w144 | 1;
}

/* do box a of the first fighter and box b of the second overlap? */
short func_00196AE0(BOX *a, BOX *b, short n)
{
    short dx;
    short sx;
    short dy;
    short sy;

    if (n > 0) {
        return -1;
    }
    D_009BD0B8 = D_009BD0C0->x;
    D_009BD0A8 = b->x;
    if (!(D_009BD0E8 & 2)) {
        D_009BD0A8 = -D_009BD0A8;
    }
    D_009BD088 = D_009BD0A8 * D_009BD0D8;
    D_009BD0B8 = D_009BD0B8 + (short)D_009BD088;
    D_009BD138 = D_009BD140->x;
    D_009BD128 = a->x;
    if (!(D_009BD168 & 2)) {
        D_009BD128 = -D_009BD128;
    }
    D_009BD108 = D_009BD128 * D_009BD158;
    D_009BD138 = D_009BD138 + (short)D_009BD108;
    dx = game_fabsf(D_009BD0B8 - D_009BD138);
    if (dx < 0) {
        dx = -dx;
    }
    D_009BD098 = (unsigned char)b->w;
    D_009BD088 = D_009BD098 * D_009BD0D8;
    D_009BD098 = D_009BD088;
    D_009BD118 = a->w;
    D_009BD108 = D_009BD118 * D_009BD158;
    D_009BD118 = D_009BD108;
    sx = D_009BD098 + D_009BD118;
    if (sx <= dx) {
        return -1;
    }
    D_009BD190 = sx - dx;
    D_009BD0B0 = D_009BD0C0->y;
    D_009BD0A0 = b->y;
    if (!(D_009BD0E8 & 1)) {
        D_009BD0A0 = -D_009BD0A0;
    }
    D_009BD080 = D_009BD0A0 * D_009BD0D0;
    D_009BD0B0 = D_009BD0B0 + (short)D_009BD080;
    D_009BD130 = D_009BD140->y;
    D_009BD120 = a->y;
    if (!(D_009BD168 & 1)) {
        D_009BD120 = -D_009BD120;
    }
    D_009BD100 = D_009BD120 * D_009BD150;
    D_009BD130 = D_009BD130 + (short)D_009BD100;
    dy = D_009BD0B0 - D_009BD130;
    if (dy < 0) {
        dy = -dy;
    }
    D_009BD090 = b->h;
    D_009BD080 = D_009BD090 * D_009BD0D0;
    D_009BD090 = D_009BD080;
    D_009BD110 = a->h;
    D_009BD100 = D_009BD110 * D_009BD150;
    D_009BD110 = D_009BD100;
    sy = D_009BD090 + D_009BD110;
    if (sy <= dy) {
        return -1;
    }
    return 0;
}

/* where the two bodies meet: the middle of the overlap of the two boxes */
void func_00196F10(void)
{
    short l;
    short r;
    short t;
    short b;
    short l2;
    short r2;
    short t2;
    short b2;

    l = D_009BD138 - D_009BD118;
    if ((l2 = D_009BD0B8 - D_009BD098) > l) {
        l = l2;
    }
    r = D_009BD138 + D_009BD118;
    if ((r2 = D_009BD0B8 + D_009BD098) < r) {
        r = r2;
    }
    l = (l + r) >> 1;
    t = D_009BD130 - D_009BD110;
    if ((t2 = D_009BD0B0 - D_009BD090) > t) {
        t = t2;
    }
    b = D_009BD130 + D_009BD110;
    if ((b2 = D_009BD0B0 + D_009BD090) < b) {
        b = b2;
    }
    t = (t + b) >> 1;
    D_009BD0C8->b108 = D_009BD0E8;
    D_009BD0C8->w104 = l;
    D_009BD0C8->w106 = t;
    D_009BD0C8->b109 = D_009BD078;
}

char func_0018E020(unsigned short chr, unsigned char a, int b);

void func_00197070(HALF *p)
{
    D_009BD070 = func_0018E020(D_009BD160, p->b3, 0);
}

unsigned char func_001970A0(unsigned char c)
{
    return func_0018E020(D_009BD160, (unsigned short)c, 0);
}

/* is the second fighter already touching a body? */
short func_001970D0(void)
{
    HALF *p;

    p = &D_009BD0C8->h88;
    if (p->b1) {
        return -1;
    }
    PORT_ONLY(return 0;)        /* anything but -1 */
}

/* the first fighter of the pair: kept for the box tests; may its body touch? */
short func_001970F0(void)
{
    unsigned char m;

    if (D_009BD170 & 0x708F00) {
        D_009BD188 = D_009BD178_2;
        D_009BD148 = (HBOX *)&D_009BD188->x788[0];
        D_009BD140 = (SXY *)&D_009BD188->x;
        D_009BD168 = D_009BD188->b140;
        D_009BD158 = D_009BD188->f144;
        D_009BD150 = D_009BD188->f148;
        D_009BD160 = D_009BD188->w234;
        m = D_009BD148->b139 & D_009BD148->b138;
        if (m & 15) {
            return 0;
        }
        return -1;
    } else if (D_009BD170 & 0xF3000) {
        return -1;
    }
    return -1;
}

/* the second fighter of the pair: kept for the box tests; may its body touch? */
short func_00197190(void)
{
    unsigned char m;

    if (D_009BD0F0 & 0x608F00) {
        D_009BD180 = D_009BD0F8;
        D_009BD0C8 = (HBOX *)&D_009BD180->x788[0];
        D_009BD0C0 = (SXY *)&D_009BD180->x;
        D_009BD0E8 = D_009BD180->b140;
        D_009BD0D8 = D_009BD180->f144;
        D_009BD0D0 = D_009BD180->f148;
        D_009BD0E0 = D_009BD180->w234;
        m = D_009BD0C8->b139 & D_009BD0C8->b138;
        if (m & 15) {
            return 0;
        }
        return -1;
    } else if (D_009BD0F0 & 0x1F3000) {
        return -1;
    }
    return -1;
}

void func_00197230(void)
{
    int i;
    int j;

    for (i = 0; i < 12; i++) {
        for (j = 0; j < 12; j++) {
            D_009BCF50[i][j] = 0;
        }
    }
}

typedef struct {
    char p0[0x78];
    TASK *t[3];                  /* each member's task */
    char p1[0x248 - 0x84];
} PTASK;

void func_00197440(FTR *a, FTR *b, int i, int k);
short func_00197620(FTR *a, FTR *b, short d);
void func_001978B0(void);

/* the frame's body tests: every fighter on the field against every other one */
void func_00197290(void)
{
    unsigned int i;
    int j;
    int k;
    int l;
    TASK *t1;
    TASK *t2;
    FTR *a;
    FTR *b;

    func_00197230();
    for (i = 0; (int)i < 4; i++) {
        for (j = 0; j < 3; j++) {
            t1 = ((PTASK *)teams)[i].t[j];
            if (t1) {
                a = t1->work;
                if (!((unsigned short)a->w932 & 56)) {
                    D_009BD148 = (HBOX *)&a->x788[0];
                l1:                     /* a label: SHC forgets what its registers hold */
                    D_009BD140 = (SXY *)&a->x;
                    D_009BD168 = a->b140;
                    D_009BD158 = a->f144;
                    D_009BD150 = a->f148;
                    for (k = 0; k < 4; k++) {
                        for (l = 0; l < 3; l++) {
                            t2 = ((PTASK *)teams)[k].t[l];
                            if (t2) {
                                b = t2->work;
                                if (t1 != t2) {
                                    if (!((unsigned short)b->w932 & 56)) {
                                        D_009BD0C8 = (HBOX *)&b->x788[0];
                l2:
                                        D_009BD0C0 = (SXY *)&b->x;
                                        D_009BD0E8 = b->b140;
                                        D_009BD0D8 = b->f144;
                                        D_009BD0D0 = b->f148;
                                        func_00197440(a, b, i, k);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    func_001978B0();
}

/* two fighters' bodies against each other: how far each is pushed back */
void func_00197440(FTR *a, FTR *b, int i, int k)
{
    short r;
    BOX *ba;
    BOX *bb;
    short push;
    int s1;
    int m1;
    int s2;
    int m2;
    int x;
    int y;

    s1 = (a->l220 & 12) >> 2;
    m1 = (a->l220 & 48) >> 4;
    s2 = (b->l220 & 12) >> 2;
    m2 = (b->l220 & 48) >> 4;
    D_009BD140 = (SXY *)&a->x;
    ba = &((BOX *)&a->x788[0])[6];
    D_009BD158 = a->f144;
    D_009BD150 = a->f148;
    D_009BD0C0 = (SXY *)&b->x;
    bb = &((BOX *)&b->x788[0])[6];
    D_009BD0D8 = b->f144;
    D_009BD0D0 = b->f148;
    if (a->w898[s2][m2]) {
        return;
    }
    if (b->w898[s1][m1]) {
        return;
    }
    r = func_00196AE0(ba, bb, 0);
    if (r == -1) {
        return;
    }
    push = func_00197620(a, b, game_fabsf(D_009BD190));
    a->w898[s2][m2] = push / 2;
    b->w898[s1][m1] = -(push / 2);
    x = s1 * 4 + m1;
    y = s2 * 4 + m2;
    D_009BCF50[x][y] = push / 2;
    D_009BCF50[y][x] = -(push / 2);
}

/* who is at the stage's edges */
typedef struct {
    unsigned int left;
    unsigned int right;
} ATEDGE;
extern ATEDGE D_009B4528;
extern short D_009BDB30_2;
extern short D_009BDB32;
void func_00197950(FTR *a, int i);

/* which way the push between two bodies goes, for the first one */
short func_00197620(FTR *a, FTR *b, short d)
{
    unsigned char fa;
    unsigned char fb;
    short xa;
    short xb;
    int dir;
    short r;
    FTR *p;
    unsigned int q;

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
    if (((a->l220 & 12) >> 2) == 0) {
        p = a;
    } else {
        p = b;
    }
    dir = 2;
    r = d;
    q = D_009B4528.right;
    if (p->x < (D_009BDB32 - D_009BDB30_2) / 2) {
        dir = 0;
        r = -d;
        q = D_009B4528.left;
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
void func_001978B0(void)
{
    int i;
    int j;
    TASK *t;
    FTR *a;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            t = ((PTASK *)teams)[i].t[j];
            if (t) {
                a = t->work;
                if (!((unsigned short)a->w932 & 56)) {
                    func_00197950(a, i);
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
extern EDGES D_009BDB1C;

/* a fighter is pushed by the bodies it touches: by the strongest push, kept
 * on the field; if it is pushed both ways, the pushes go back to the others */
void func_00197950(FTR *a, int i)
{
    int j;
    int k;
    short v;
    short mx;
    int unused;
    TASK *t;
    FTR *b;
    unsigned char fl;
    int s;
    int m;
    int dx;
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
                v = a->w898[j][k];
                if (v < 0) {
                    fl |= 2;
                }
                if (v > 0) {
                    fl |= 1;
                }
                if (game_fabsf(v) >= mx) {
                    mx = game_fabsf(v);
                }
            }
        }
    }
    if (fl == 3) {
        for (j = 0; j < 4; j++) {
            for (k = 0; k < 3; k++) {
                v = a->w898[j][k];
                t = ((PTASK *)teams)[j].t[k];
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
            a->x += (short)-mx;
        }
        ox = a->x;
        if (a->x < D_009BDB1C.left) {
            a->x = D_009BDB1C.left;
        }
        if (a->x > D_009BDB1C.right) {
            a->x = D_009BDB1C.right;
        }
        dx = a->x - ox;
        for (j = 0; j < 4; j++) {
            for (k = 0; k < 3; k++) {
                v = a->w898[j][k];
                t = ((PTASK *)teams)[j].t[k];
                if (t) {
                    b = t->work;
                }
                a->w898[j][k] = 0;
            }
        }
    }
}

TASK *func_00189FB0(int i)
{
    return teams[i].t84;
}

void f_8C0B5EC4(FTR *a, FTR *b, short l, short r);

void func_00197BE0(void);

void func_00197BD0(void)
{
    func_00197BE0();
}

short func_00197CF0(int i, int j);
short func_00197E00(int i, int j);

void func_00197BE0(void)
{
    int i;
    int j;
    short r1;
    short r2;
    TASK *t;
    FTR *a;
    HBOX *hb;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            t = ((PTASK *)teams)[i].t[j];
            if (t) {
                a = t->work;
                hb = (HBOX *)&a->x788[0];
                hb->b146 = 0;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            r1 = func_00197CF0(i, j);
            if (!r1) {
                r2 = func_00197E00(i, j);
                if (D_009E9780 == 7 && (D_01DFBEE4 & 0x8000000)) {
                    D_01DFBEDC |= 0x8000000;
                }
            }
        }
    }
}

/* may the member's body push be passed on?  (both partners there, the push not
 * handled yet, and the move that touched allows it) */
short func_00197CF0(int i, int j)
{
    unsigned char k;
    unsigned char v;
    unsigned char lvl;
    char *q;
    TASK *t1;
    TASK *t2;
    TASK *t;
    int unused;
    FTR *a;
    HBOX *hb;
    HALF *h72;
    HALF *h88;
    short ch;

    t1 = teams[i].t88;
    t2 = teams[i].t92[j];
    t = D_009BDBC8[i][j];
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
    if ((k = lvl + -112) > 15) {
        return -1;
    }
    ch = h72->p8->w234;
    q = func_0018D800(ch, 2);
    v = q[k];
    v = v + 128;
    lvl = box_class_table[v];
    lvl = lvl + -19;
    if (lvl > 83) {
        return -1;
    }
    return 0;
}

/* the member and the partner it touched swap what each body contact kept */
short func_00197E00(int i, int j)
{
    TASK *t;
    FTR *a;
    HBOX *hb;
    HALF *h72;
    HALF *h88;
    int unused;
    FTR *pb;
    HBOX *hb2;
    HALF *h72b;
    HALF *h88b;
    unsigned char b0;
    unsigned char b1;
    unsigned char b2;
    unsigned char b3;
    int l4;
    FTR *p8;
    unsigned char b12;
    unsigned char b13;
    short w;
    unsigned char c;

    t = D_009BDBC8[i][j];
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
unsigned char box_class_table[256] = {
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
void (*D_00365CC0[4])(FTR *p) = {
    func_00194000, func_00194010, func_00194020, func_00194030
};
void (*D_00365CD0[4])(FTR *p) = {
    func_001940A0, func_001940B0, func_001940C0, func_001940D0
};
extern int (*g_8C12C234[6])(FTR *a, FTR *b);
int (*D_00365D00[103])(unsigned char a, unsigned char b, unsigned char c) = {
    func_00194D30, func_00194D30, func_00194D30, func_00194D30,
    func_00194D30, func_00194D30, func_00194D30, func_00194D30,
    func_00194D40, func_00194D80, func_00194D40, func_00194D70,
    func_00194D70, func_00194D70, func_00194D70, func_00194D40,
    func_00194D40, func_00194D40, func_00194D40, func_00194D30,
    func_00194D30, func_00194D30, func_00194D30, func_00194D30,
    func_00194D30, func_00194D30, func_00194D30, func_00194D30,
    func_00194D30, func_00194D30, func_00194D30, func_00194D30,
    func_00194D30, func_00194D30, func_00194D30, func_00194D30,
    func_00194D30, func_00194D30, func_00194D30, func_00194D30,
    func_00194D30, func_00194D30, func_00194D30, func_00194D30,
    func_00194D30, func_00194D30, func_00194D30, func_00194D30,
    func_00194D30, func_00194D30, func_00194D30, func_00194D30,
    func_00194D30, func_00194D30, func_00194D30, func_00194D30,
    func_00194D30, func_00194D30, func_00194D30, func_00194D30,
    func_00194D30, func_00194D30, func_00194D30, func_00194D30,
    func_00194D30, func_00194D30, func_00194D30, func_00194D30,
    func_00194D30, func_00194D30, func_00194D30, func_00194D30,
    func_00194D30, func_00194D30, func_00194D30, func_00194D30,
    func_00194D30, func_00194D30, func_00194D30, func_00194D30,
    func_00194D30, func_00194D30, func_00194D30, func_00194D30,
    func_00194D30, func_00194D30, func_00194D30, func_00194D30,
    func_00194D30, func_00194D30, func_00194D30, func_00194D30,
    func_00194D30, func_00194D30, func_00194D30, func_00194D30,
    func_00194D30, func_00194D30, func_00194D30, func_00194D30,
    func_00194D30, func_00194D30, func_00194D30
};
int (*D_00365EA0[103])(unsigned char a, unsigned char b, unsigned char c) = {
    func_00194E60, func_00194E70, func_00194EC0, func_00194F10,
    func_00194F60, func_00194FB0, func_00195020, func_00195000,
    func_00194E60, func_00195040, func_00194E60, func_001950E0,
    func_00195130, func_00195130, func_00195160, func_00194E60,
    func_00194E60, func_00194E60, func_00194E60, func_00195190,
    func_001951A0, func_001951B0, func_001951C0, func_001951D0,
    func_001951E0, func_001951F0, func_00195200, func_00195210,
    func_00195220, func_00195230, func_00195240, func_00195250,
    func_001952C0, func_00195260, func_00195270, func_00195280,
    func_00195290, func_001952A0, func_001952B0, func_001952C0,
    func_001952D0, func_001952E0, func_001952F0, func_00195300,
    func_00195310, func_00195320, func_00195330, func_00195340,
    func_00195350, func_00195360, func_00195370, func_00195380,
    func_00195390, func_00195400, func_001953A0, func_001953B0,
    func_001953C0, func_001953D0, func_001953E0, func_001953F0,
    func_00195400, func_00195410, func_00195420, func_00195430,
    func_00195440, func_00195450, func_00195460, func_00195470,
    func_00195480, func_00195490, func_001954A0, func_001954B0,
    func_001954C0, func_001954D0, func_00195540, func_001954E0,
    func_001954F0, func_00195500, func_00195510, func_00195520,
    func_00195530, func_00195540, func_00195550, func_00195610,
    func_001956D0, func_00195770, func_00195860, func_00195950,
    func_00195A30, func_00195A70, func_00195B30, func_00195BF0,
    func_00195CA0, func_00195D70, func_00195E30, func_00195EE0,
    func_00195F40, func_00196000, func_001960C0, func_00196170,
    func_00196240, func_00196300, func_001963B0
};
short (*D_00366040[13])(BOX *a, BOX *b) = {
    func_00196680, func_00196690, func_001966A0, func_001966B0,
    func_001966C0, func_001966D0, func_001966E0, func_001966F0,
    func_00196700, func_00196710, func_00196720, func_00196730,
    func_00196740
};
unsigned char D_00366078[8] = {
    0, 1, 2, 3, 0, 1, 2, 3
};
