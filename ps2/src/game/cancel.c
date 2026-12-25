/* cancel.c - which motions a fighter may go to from the one it is in: the motion table's
 * links from the current motion, the states a link asks for, and the state of a motion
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
    short w932;                 /* 932 */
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
char *func_0018DA50(unsigned short ch);

extern unsigned char D_0092F35B;

/* the character's state for a motion: the high nibble of a byte in its motion table,
 * turned into the flags the box tests read */
unsigned char func_00164B90(int ch, unsigned char a, unsigned short b)
{
    unsigned char v = 0;
    char *base;
    unsigned short *p;
    char *q;
    int off;
    int idx;
    unsigned char tab[16] = {
        0x00, 0x10, 0x20, 0x30, 0x40, 0x50, 0x60, 0x10, 0x10, 0x00, 0x10, 0x10, 0x00, 0x00, 0x00, 0x00
    };

    idx = (unsigned short)b + 80;
    if ((base = func_0018DA50(ch)) != 0) {
        p = (unsigned short *)base;
        off = p[a];
        if (off == 0xFFFF) {
            off = p[0];
        }
        q = base;
        q += off;
        p = (unsigned short *)q;
        off = *p;
        q += off;
        v = q[idx];
    }
    return tab[(v & 240) >> 4];
}

unsigned short func_001651B0(FTR *a, unsigned int m);
unsigned short func_00164EA0(FTR *a, unsigned int m);

/* may the fighter go from its motion to motion b?  The motion table's links
 * from the current motion are walked, and each allowed one is tested */
int func_00164C60(FTR *a, unsigned short b, int c)
{
    unsigned short *q2;
    char *base;
    char *q;
    unsigned short *p;
    unsigned char *st;
    unsigned short *tb;
    int ia;
    int ib;
    int lim[3];
    int off2;
    int m1;
    int m2;
    int ok;
    unsigned short r;
    unsigned int off;
    unsigned int off_st;
    unsigned int off_tb;
    int n;
    int v;
    int i;

    ia = a->w236 + 80;
    ib = b + 80;
    base = func_0018DA50(a->w234);
    p = (unsigned short *)base;
    off = p[a->b247];
    if (off == 0xFFFF) {
        off = *p;
    }
    q = base;
    q = q + off;
    p = (unsigned short *)q;
l1:                         /* a label: SHC forgets what its registers hold */
    off_st = *p;
    st = (unsigned char *)q;
    st += off_st;
    off_tb = p[1];
    tb = (unsigned short *)(q + off_tb);
    n = off_tb - off_st;
    if (n <= ia) {
        return 0;
    }
    v = st[ia];
    lim[0] = ((v >> 4) & 15) + 64;
    lim[1] = ((v >> 4) & 15) << 2;
    if (v & 1) {
    }
    if (v & 2) {
        lim[1] = lim[1] + 1;
    }
    if (v & 4) {
        lim[1] = lim[1] + 2;
    }
    if (v & 8) {
        lim[1] = lim[1] + 3;
    }
    lim[2] = ia;
    for (i = 0; i < 3; i++) {
        if (lim[i] >= n) {
            return 0x8000;
        }
        off2 = tb[lim[i]];
        q = (char *)p;
        q2 = (unsigned short *)(q + off2);
        while (1) {
            if (*q2 == 0xFFFF) {
                break;
            }
            m1 = *q2++;
            m2 = *q2++;
            ok = 0;
            if (m1 <= 80) {
                if ((st[m1] & 240) == (st[ib] & 240)) {
                    if (15 & st[m1] & st[ib]) {
                        if (ia != ib) {
                            ok = 1;
                        }
                    }
                }
            }
            if (m1 == ib) {
                ok = 1;
            }
            if (ok) {
                r = 0;
                if (c) {
                    r = func_001651B0(a, m2);
                } else {
                    r = func_00164EA0(a, m2);
                }
                if (r) {
                    return r;
                }
            }
        }
    }
    return 0;
}

unsigned int func_001654D0(FTR *a);

/* the cancel a link asks for: is the fighter in a state that allows it? */
unsigned short func_00164EA0(FTR *a, unsigned int m)
{
    if (m & 0x8000) {
        return 0x8000;
    }
    if (m & 16384) {
        if (a->fl[1] & 2) {
            return 16384;
        }
    }
    if (m & 8192) {
        if ((a->fl[2] & 0x80000) && (a->fl[2] & 0x20000) && (a->fl[1] & 2)) {
            return 8192;
        }
    }
    if (m & 4096) {
        if (!(a->fl[2] & 0x80000) && (a->fl[2] & 0x20000) && (a->fl[1] & 2)) {
            return 4096;
        }
    }
    if (m & 2048) {
        if (!(a->fl[2] & 0x80000) && (a->fl[2] & 2048) && (a->fl[1] & 2)) {
            return 2048;
        }
    }
    if (m & 1024) {
        if ((a->fl[2] & 0x08000000) && (a->fl[1] & 2) && (a->fl[2] & 0x20000)) {
            return 1024;
        }
    }
    if (m & 512) {
        if ((a->fl[2] & 0x20000) && !(a->fl2[1] & 0x80000) && (a->fl[2] & 0x08000000) && (a->fl[1] & 2)) {
            return 512;
        }
    }
    if (m & 128) {
        if (a->fl[2] & 16384) {
            return 128;
        }
    }
    if (m & 256) {
        if (a->fl[2] & 8192) {
            return 256;
        }
    }
    if (m & 64) {
        if (func_001654D0(a) & 2) {
            return 64;
        }
    }
    if (m & 32) {
        if (func_001654D0(a) & 1) {
            return 32;
        }
    }
    if (m & 16) {
        return 16;
    }
    if (m & 8) {
        if ((a->fl[2] & 0x08000000) && (a->fl[2] & 1024)) {
            return 8;
        }
    }
    if (m & 4) {
        if (a->fl[2] & 0x8000) {
            return 4;
        }
    }
    if (m & 2) {
        if (a->fl2[0] & 0x40000000) {
            return 2;
        }
    }
    return 0;
}

/* the same, for the other kind of link */
unsigned short func_001651B0(FTR *a, unsigned int m)
{
    if (m & 0x8000) {
        return 0x8000;
    }
    if (m & 16384) {
        if (a->fl[1] & 2) {
            return 16384;
        }
    }
    if (m & 8192) {
        if ((a->fl[2] & 0x80000) && (a->fl[2] & 0x20000) && (a->fl[1] & 2)) {
            return 8192;
        }
    }
    if (m & 4096) {
        if (!(a->fl[2] & 0x80000) && (a->fl[2] & 0x20000) && (a->fl[1] & 2)) {
            return 4096;
        }
    }
    if (m & 2048) {
        if (!(a->fl[2] & 0x80000) && (a->fl[2] & 2048) && (a->fl[1] & 2)) {
            return 2048;
        }
    }
    if (m & 1024) {
        if ((a->fl[2] & 0x20000) && (a->fl[1] & 2)) {
            return 1024;
        }
    }
    if (m & 512) {
        if ((a->fl[2] & 0x20000) && (a->fl[1] & 2) && !(a->fl2[1] & 0x80000)) {
            return 512;
        }
    }
    if (m & 128) {
        if (a->fl[2] & 16384) {
            return 128;
        }
    }
    if (m & 256) {
        if (a->fl[2] & 8192) {
            return 256;
        }
    }
    if (m & 64) {
        if (func_001654D0(a) & 2) {
            return 64;
        }
    }
    if (m & 32) {
        if (func_001654D0(a) & 1) {
            return 32;
        }
    }
    if (m & 16) {
        if ((a->fl[2] & 0x80000) && (a->fl[2] & 0x20000) && (a->fl[1] & 2)) {
            return 16;
        }
    }
    if (m & 8) {
        if (!(a->fl[2] & 0x08000000) && (a->fl[2] & 1024)) {
            return 8;
        }
    }
    if (m & 4) {
        if (a->fl[2] & 0x8000) {
            return 4;
        }
    }
    if (m & 2) {
        if (a->fl2[0] & 0x40000000) {
            return 2;
        }
    }
    return 0;
}

/* what the fighter's partners on the field are doing: 2 if one is ..., 1 if one is ... */
unsigned int func_001654D0(FTR *a)
{
    int i;
    TASK *t;
    FTR *b;
    int s;
    int m;
    int s2;
    int m2;
    unsigned int r;

    r = 0;
    s = (a->l220 & 12) >> 2;
    m = (a->l220 & 48) >> 4;
    for (i = 0; i < (D_0092F35B == 1 ? 8 : 16); i++) {
        t = teams[s].t208[i];
        if (t) {
            b = t->work;
            s2 = (a->l220 & 12) >> 2;
            m2 = (a->l220 & 48) >> 4;
            if (s == s2 && m == m2) {
                if ((b->fl[2] & 0x80000) && (b->fl[2] & 0x20000)) {
                    r |= 2;
                }
                if (!(b->fl[2] & 0x80000) && (b->fl[2] & 0x20000)) {
                    r |= 1;
                }
            }
        }
    }
    return r;
}
