/* dbgtool.c - SNK's debug tools: the stage select, the sequence tool's settings, the
 * watched values, the action, camera and sound tools
 * @base 8C0B91D4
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
/* a box of a fighter (10 bytes, from its byte 788 on) */
typedef struct {
    short x;                    /* 0 */
    short y;                    /* 2 */
    unsigned char lvl;          /* 4 */
    unsigned char b5;           /* 5 */
    unsigned char b6;           /* 6 */
    unsigned char w;            /* 7 */
    unsigned char h;            /* 8 */
    char unk9;
} BOX;

/* the motion a fighter plays (from its byte 616 on) */
typedef struct {
    char unk0[8];
    unsigned long l8;           /* 8: 624 */
    unsigned short w12;         /* 12: 628 */
    char unk14[8];
    unsigned char x22[10];      /* 22: 638 */
} MOT;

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
    unsigned short w238;        /* 238 */
    short w240;                 /* 240: its action */
    unsigned short w242;        /* 242: the action asked for */
    char unk244[2];
    unsigned char b246;         /* 246: a state asked for, 255 none */
    unsigned char b247;         /* 247 */
    long l248;                  /* 248 */
    char unk252[224];
    short w476;                 /* 476 */
    char unk478[38];
    unsigned char b516;         /* 516 */
    char unk517[97];
    short w614;                 /* 614 */
    MOT m;                      /* 616: the motion being played */
    char unk648[2];
    unsigned char b650;         /* 650 */
    char unk651;
    char x652[6];               /* 652 */
    unsigned short w658;        /* 658 */
    char unk660[4];
    char b664;                  /* 664 */
    char unk665[3];
    struct {
        char unk0[18];
        char b18;               /* 18 */
        char unk19[5];
        char x24[4];            /* 24 */
        char b28;               /* 28: how much it shows */
        char unk29[11];
    } x668[3];                  /* 668 */
    char x788[64];              /* 788: its boxes */
    char unk852[8];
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
    unsigned char b926;         /* 926 */
    unsigned char b927;         /* 927 */
    unsigned char b928;         /* 928 */
    unsigned char b929;         /* 929 */
    unsigned char b930;         /* 930 */
    char unk931;
    unsigned short w932;        /* 932 */
    char unk934[220];
    unsigned short w1154;       /* 1154 */
    char unk1156[8];
    unsigned long fl[3];        /* 1164 */
    unsigned long fl2[3];       /* 1176 */
    unsigned char b1188;        /* 1188 */
    char unk1189;
    char x1190[4];              /* 1190 */
    short w1194;                /* 1194 */
    char unk1196[2];
    short w1198;                /* 1198 */
    char unk1200[10];
    short w1210;                /* 1210 */
    short w1212;                /* 1212 */
    short w1214;                /* 1214 */
    char unk1216[2];
    short w1218;                /* 1218 */
    short w1220;                /* 1220 */
    short w1222;                /* 1222 */
    char unk1224[2];
    short w1226;                /* 1226 */
    char unk1228[30];
    unsigned char b1258;        /* 1258 */
    unsigned char b1259;        /* 1259 */
    char unk1260[4];
    unsigned char b1264;        /* 1264: 128 out of the round */
    char b1265;                 /* 1265 */
    char b1266;                 /* 1266 */
    char b1267;                 /* 1267 */
    char b1268;                 /* 1268 */
    char b1269;                 /* 1269 */                 /* 1269 */
    char unk1270[22];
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
    TASK *p1500;                /* 1500: its own task */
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
    char unk1532[12];
    short w1544;                /* 1544 */
    char unk1546[2];
} FTR;

/* a team member (team.c) */
typedef struct {
    char unk0[4];
    unsigned char b4;           /* 4: its character */
    char unk5[3];
    unsigned short w8;          /* 8 */
    short w10;                  /* 10 */
    unsigned short stun;        /* 12: its stun gauge */
    unsigned short guard;       /* 14: its guard gauge */
    char unk16[8];
    unsigned char b24;          /* 24 */
    unsigned char b25;          /* 25 */
    char unk26[6];
} MEMBER;

/* a player's slot (team.c) */
typedef struct {
    char unk0[3];
    unsigned char b3;           /* 3: the member in play */
    char unk4;
    unsigned char members;      /* 5 */
    unsigned char b6;           /* 6 */
    unsigned char b7;           /* 7 */
    char unk8[2];
    unsigned char b10;          /* 10: 1 played by hand, 2 by the CPU */
    char unk11;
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
    TASK *t240[3];              /* 240: the members' afterimage tasks */
    MEMBER team[3];             /* 252 */
    char unk348[156];
} PLAYER;
extern PLAYER g_8C27CBA4[4];

void f_8C0825E4(short mot, MOT *m);
void f_8C082616(FTR *c, TASK *t);
void f_8C08D898(FTR *c);
unsigned short f_8C07A47E(long p, long n);
TASK *f_8C079918(long func, const char *name, long prio, long size, TASK *parent);
extern unsigned long g_8C35AB38[];
void f_8C0BA330(void);

/* one hit as the hit log keeps it (14 bytes) */
typedef struct {
    short w0;                   /* 0: the damage */
    short w2;                   /* 2 */
    short w4;                   /* 4: the combo count */
    unsigned char b6;           /* 6 */
    unsigned char b7;           /* 7 */
    unsigned char b8;           /* 8 */
    char unk9;
    short w10;                  /* 10 */
    short w12;                  /* 12 */
} HITREC;

/* a side's hit log (230 bytes) */
typedef struct {
    short n;                    /* 0: the hits kept */
    short max;                  /* 2: the longest combo */
    short sum;                  /* 4: the combo's damage */
    HITREC rec[16];             /* 6 */
} HITLOG;

/* a side's input log for the command display (80 bytes) */
typedef struct {
    long l0;                    /* 0 */
    unsigned short a[18];       /* 4 */
    unsigned short b[18];       /* 40 */
    unsigned short w76;         /* 76 */
    short w78;                  /* 78 */
} INPLOG;

/* the file's variables, in the order they have in RAM (8C35AB44-8C35B158) */
long g_8C35AB44[2];
unsigned long g_8C35AB4C;
unsigned char g_8C35AB50[32];
unsigned char g_8C35AB70[4];
long g_8C35AB74;
unsigned char g_8C35AB78[4];            /* nothing refers to it */
long g_8C35AB7C;
HITLOG g_8C35AB80[4];
INPLOG g_8C35AF18[4];
unsigned char g_8C35B058[128];
unsigned char g_8C35B0D8[128];

void f_8C0B91D4(void)
{
    long i;

    for (i = 0; i < 3; i++) {
        g_8C35AB38[i] = 0;
    }
    for (i = 0; i < 2; i++) {
        g_8C35AB44[i] = 0;
    }
    f_8C0BA330();
}

void f_8C0B94DC(void);
void f_8C0B9C2C(void);
void f_8C0BA748(void);
void f_8C0BB05C(void);

void f_8C0B9234(void)
{
    f_8C0B94DC();
    f_8C0B9C2C();
    f_8C0BA748();
    f_8C0BB05C();
}

/* a test task: the pad steps the fighter's motion and moves it */
void f_8C0B9258(TASK *t)
{
    FTR *c;
    unsigned short btn;
    unsigned short mot;

    c = t->work;
    btn = f_8C07A47E(2, 2);
    mot = c->m.w12;
    if (btn & 256) {
        mot = --mot % 1023;
        f_8C0825E4(mot, &c->m);
    }
    if (btn & 512) {
        mot = ++mot % 1023;
        f_8C0825E4(mot, &c->m);
    }
    btn = f_8C07A47E(2, 1);
    if (btn & 1) {
        c->y--;
    }
    if (btn & 2) {
        c->y++;
    }
    if (btn & 4) {
        c->x--;
    }
    if (btn & 8) {
        c->x++;
    }
    f_8C082616(c, t);
    f_8C08D898(c);
}

void njSetBackColor(unsigned long c1, unsigned long c2, unsigned long c3);
void njPrintColor(unsigned long c);
void njPrint(long loc, const char *fmt, ...);
unsigned short f_8C07A52A(long port, long which);
extern char g_8C2179A1;                 /* the stage chosen */

/* the stage select */
void f_8C0B9354(void)
{
    long port = 0;
    unsigned long btn;

    njSetBackColor(0, 0xFFFF00, 0);
    njPrint(0x30002, "STAGE SELECT");
    btn = f_8C07A52A(port, 2);
    if (btn & 4) {
        if (--g_8C2179A1 < 0) {
            g_8C2179A1 = 8;
        }
    }
    if (btn & 8) {
        if (++g_8C2179A1 > 8) {
            g_8C2179A1 = 0;
        }
    }
    switch (g_8C2179A1) {
    case 0:
        njPrint(0x50004, "00_CAMBODIA");
        break;
    case 1:
        njPrint(0x50004, "01_JAPAN");
        break;
    case 2:
        njPrint(0x50004, "02_AMERICA");
        break;
    case 3:
        njPrint(0x50004, "03_RUSSIAN");
        break;
    case 4:
        njPrint(0x50004, "04_SOUTH");
        break;
    case 5:
        njPrint(0x50004, "05_ITALY");
        break;
    case 6:
        njPrint(0x50004, "06_SPAIN");
        break;
    case 7:
        njPrint(0x50004, "07_BOSS1");
        break;
    case 8:
        njPrint(0x50004, "08_BOSS2");
        break;
    }
}

void f_8C0B9AF0(TASK *t);

/* starts the debug tools' task, once */
void f_8C0B94DC(void)
{
    TASK *t;

    if (g_8C35AB38[0] & 0x4000000) {
        if (!(g_8C35AB4C & 1)) {
            t = f_8C079918((long)f_8C0B9AF0, " ", 62, 0, 0);
            if (t) {
                g_8C35AB4C = g_8C35AB4C | 1;
            }
        }
    }
}

/* a value shown next to a fighter */
typedef struct {
    unsigned long col;
    char name[16];
    unsigned char size;         /* 20: hex digits */
    char pad21[3];
    unsigned long val;          /* 24 */
} WATCH;

/* prints the names of n watched values at x, y */
void f_8C0B9538(long x, long y, WATCH *w, long n)
{
    long i;
    WATCH *p;

    p = w;
    for (i = 0; i < n; i++) {
        njPrintColor(p->col);
        njPrint(x << 16 | (y + i), "%s", p->name);
        p++;
    }
}

/* the tools' menu */
typedef struct {
    long n;
    char *names[6];
} TOOLMENU;
TOOLMENU g_8C12C5C0 = {
    4, { "ACTION TOOL", "CAMER TOOL", "SOUND TOOL", "ACTION TOOL", "ACTION TOOL", "ACTION TOOL" }
};

/* the values watched for a fighter */
WATCH g_8C12C5DC[36] = {
    { 0xFFFFFFFF, "CTRL TYPE  ", 2, { 0 }, 0 },
    { 0xFFFFFFFF, "CHAR TYPE  ", 4, { 0 }, 0 },
    { 0xFFFFFFFF, "ACT  CODE  ", 4, { 0 }, 0 },
    { 0xFFFFFFFF, "CONDITION  ", 4, { 0 }, 0 },
    { 0xFFFFFFFF, " OLD COND  ", 4, { 0 }, 0 },
    { 0xFFFFFFFF, "    STYLE  ", 4, { 0 }, 0 },
    { 0xFFFFFFFF, "     MODE  ", 4, { 0 }, 0 },
    { 0xFFFF0000, "RED  LIFE  ", 4, { 0 }, 0 },
    { 0xFF11FD43, "     LIFE  ", 4, { 0 }, 0 },
    { 0xFF11FD43, "REC  LIFE  ", 4, { 0 }, 0 },
    { 0xFF11FD43, "REC  TIME  ", 4, { 0 }, 0 },
    { 0xFF0000FF, "GRD  LIFE  ", 4, { 0 }, 0 },
    { 0xFF0000FF, "GREC LIFE  ", 4, { 0 }, 0 },
    { 0xFF0000FF, "GREC TIME  ", 4, { 0 }, 0 },
    { 0xFF00FF00, "PIYO LIFE  ", 4, { 0 }, 0 },
    { 0xFF00FF00, "PREC LIFE  ", 4, { 0 }, 0 },
    { 0xFF00FF00, "PREC TIME  ", 4, { 0 }, 0 },
    { 0xFFFFFFFF, "  CTRLFLG  ", 4, { 0 }, 0 },
    { 0xFFFFFFFF, "STATUS0 H  ", 4, { 0 }, 0 },
    { 0xFFFFFFFF, "STATUS0 L  ", 4, { 0 }, 0 },
    { 0xFFFFFFFF, "STATUS1 H  ", 4, { 0 }, 0 },
    { 0xFFFFFFFF, "STATUS1 L  ", 4, { 0 }, 0 },
    { 0xFFFFFFFF, "STATUS2 H  ", 4, { 0 }, 0 },
    { 0xFFFFFFFF, "STATUS2 L  ", 4, { 0 }, 0 },
    { 0xFFFFFFFF, "CHKFLG0 H  ", 4, { 0 }, 0 },
    { 0xFFFFFFFF, "CHKFLG0 L  ", 4, { 0 }, 0 },
    { 0xFFFFFFFF, "CHKFLG1 H  ", 4, { 0 }, 0 },
    { 0xFFFFFFFF, "CHKFLG1 L  ", 4, { 0 }, 0 },
    { 0xFFFFFFFF, " ACT FLG3  ", 2, { 0 }, 0 },
    { 0xFFFFFFFF, "  SPSKILL  ", 2, { 0 }, 0 },
    { 0xFFFFFFFF, "SKILL NO   ", 4, { 0 }, 0 },
    { 0xFFFF0000, "JDG SPECIAL", 2, { 0 }, 0 },
    { 0xFFFF0000, "JDG FIT DIS", 2, { 0 }, 0 },
    { 0xFFFF0000, "DOKO MODE  ", 4, { 0 }, 0 },
    { 0xFFFF0000, "HIT MUTE   ", 2, { 0 }, 0 },
    { 0xFFFF0000, "THROW MUTE ", 2, { 0 }, 0 },
};

/* a pad's work (team.c), as far as this file reads it */
typedef struct {
    char unk0[4];
    unsigned char x4[4];        /* 4: each member's controller */
} PADW;
PADW *f_8C0A374A(long side);

/* shows a fighter's watched values at x, y */
void f_8C0B95A4(FTR *a, long x, long y)
{
    long i;
    long s;
    long m;
    long unused;
    PADW *pv;
    PLAYER *pl;
    MEMBER *mem;
    char *q;

    s = (a->l220 & 12) >> 2;
    m = (a->l220 & 48) >> 4;
    pl = &g_8C27CBA4[s];
    mem = &pl->team[m];
    q = a->x1190;
    i = 0;
    if ((pv = f_8C0A374A((a->l220 & 12) >> 2)) != 0) {
        g_8C12C5DC[i++].val = pv->x4[(a->l220 & 48) >> 4];
    } else {
        g_8C12C5DC[i++].val = 85;
    }
    g_8C12C5DC[i++].val = a->w234;
    g_8C12C5DC[i++].val = a->m.w12;
    g_8C12C5DC[i++].val = a->w236;
    g_8C12C5DC[i++].val = a->w238;
    g_8C12C5DC[i++].val = a->b247;
    g_8C12C5DC[i++].val = a->l248;
    g_8C12C5DC[i++].val = mem->w10;
    g_8C12C5DC[i++].val = mem->w8;
    g_8C12C5DC[i++].val = a->w1198;
    g_8C12C5DC[i++].val = a->w1194;
    g_8C12C5DC[i++].val = mem->guard;
    g_8C12C5DC[i++].val = a->w1226;
    g_8C12C5DC[i++].val = a->w1222;
    g_8C12C5DC[i++].val = mem->stun;
    g_8C12C5DC[i++].val = a->w1218;
    g_8C12C5DC[i++].val = a->w1214;
    g_8C12C5DC[i++].val = a->b140;
    g_8C12C5DC[i++].val = (unsigned short)(a->fl[0] >> 16);
    g_8C12C5DC[i++].val = (unsigned short)a->fl[0];
    g_8C12C5DC[i++].val = (unsigned short)(a->fl[1] >> 16);
    g_8C12C5DC[i++].val = (unsigned short)a->fl[1];
    g_8C12C5DC[i++].val = (unsigned short)(a->fl[2] >> 16);
    g_8C12C5DC[i++].val = (unsigned short)a->fl[2];
    g_8C12C5DC[i++].val = (unsigned short)(a->fl2[0] >> 16);
    g_8C12C5DC[i++].val = (unsigned short)a->fl2[0];
    g_8C12C5DC[i++].val = (unsigned short)(a->fl2[1] >> 16);
    g_8C12C5DC[i++].val = (unsigned short)a->fl2[1];
    g_8C12C5DC[i++].val = a->m.x22[3];
    g_8C12C5DC[i++].val = a->b1188;
    g_8C12C5DC[i++].val = a->w1154;
    g_8C12C5DC[i++].val = a->b928;
    g_8C12C5DC[i++].val = a->b930;
    g_8C12C5DC[i++].val = a->w476;
    g_8C12C5DC[i++].val = a->w922;
    g_8C12C5DC[i++].val = a->w924;
    for (i = 0; i < sizeof(g_8C12C5DC) / sizeof(g_8C12C5DC[0]); i++) {
        njPrintColor(g_8C12C5DC[i].col);
        switch (g_8C12C5DC[i].size) {
        case 2:
            njPrint(x << 16 | (y + i), "%02XH", g_8C12C5DC[i].val);
            break;
        case 4:
            njPrint(x << 16 | (y + i), "%04XH", g_8C12C5DC[i].val);
            break;
        case 8:
            njPrint(x << 16 | (y + i), "%08XH", g_8C12C5DC[i].val);
            break;
        }
    }
}

void f_8C079A54(TASK *t);               /* end a task */

/* the debug tools' task: the watched values of every member in play */
void f_8C0B9AF0(TASK *t)
{
    long i;
    unsigned char k;
    TASK *tk;
    FTR *a;
    long pad[7];
    long x;
    long y;

    if (!(g_8C35AB38[0] & 0x4000000)) {
        f_8C079A54(t);
        g_8C35AB4C = g_8C35AB4C & -2;
        return;
    }
    x = 0;
    y = 14;
    f_8C0B9538(x, y, g_8C12C5DC, 36);
    x += 12;
    for (i = 0; i < 3; i++) {
        k = g_8C27CBA4[0].order[i];
        tk = g_8C27CBA4[0].tasks[k];
        if (tk) {
            a = tk->work;
            f_8C0B95A4(a, x, y);
        }
        x += 6;
    }
    x = 69;
    y = 14;
    f_8C0B9538(x, y, g_8C12C5DC, 36);
    x -= 6;
    for (i = 0; i < 3; i++) {
        k = g_8C27CBA4[1].order[i];
        tk = g_8C27CBA4[1].tasks[k];
        if (tk) {
            a = tk->work;
            f_8C0B95A4(a, x, y);
        }
        x -= 6;
    }
}

/* one setting of the sequence tool: its value and its bounds */
typedef struct {
    short v;
    short min;
    short max;
} SEQSET;

char g_8C12C9CC = 0;                    /* the setting chosen */
SEQSET g_8C12C9CE[12] = {
    { 0, 0, 7 },
    { 0, 0, 7 },
    { 0, 0, 6 },
    { 0, 0, 1 },
    { 0, 0, 1 },
    { 0, 0, 1 },
    { 0, 0, 1 },
    { 0, 0, 1 },
    { 0, 0, 255 },
    { 0, 0, 1 },
    { 0, 0, 1 },
    { 0, 0, 1 },
};
char g_8C12CA16 = 0;                    /* the work byte chosen */

extern unsigned char g_8C131E29;
extern unsigned char g_8C131E2A;
extern unsigned short g_8C131E2C;
extern long g_8C131E30;
extern short g_8C131E34;
extern long g_8C131E38;
extern long g_8C131E40;
extern unsigned char g_8C27CB5D;

/* the sequence tool: the stage and game levels, the timer, who plays each side, the test
 * modes and 32 work bytes */
void f_8C0B9C2C(void)
{
    unsigned short btn;
    long i;
    long j;
    FTR *a;
    TASK *t;
    long k;
    char *side[2] = { "HUMAN", "CPU" };
    char onoff[2][4] = { "OFF", "ON" };

    if (g_8C35AB38[1] & 64) {
        g_8C35AB70[0] = 255;
        btn = f_8C07A52A(2, 2);
        if (!g_8C35AB7C) {
            if (btn & 1) {
                g_8C12C9CC--;
            }
            if (btn & 2) {
                g_8C12C9CC++;
            }
            if (g_8C12C9CC < 0) {
                g_8C12C9CC = 11;
            }
            if (g_8C12C9CC >= 12u) {
                g_8C12C9CC = 0;
            }
            if (btn & 256) {
                g_8C12C9CE[g_8C12C9CC].v--;
            }
            if (btn & 2048) {
                g_8C12C9CE[g_8C12C9CC].v -= 16;
            }
            if (btn & 512) {
                g_8C12C9CE[g_8C12C9CC].v++;
            }
            if (btn & 4096) {
                g_8C12C9CE[g_8C12C9CC].v += 16;
            }
            if (g_8C12C9CE[g_8C12C9CC].v < g_8C12C9CE[g_8C12C9CC].min) {
                g_8C12C9CE[g_8C12C9CC].v = g_8C12C9CE[g_8C12C9CC].max;
            }
            if (g_8C12C9CE[g_8C12C9CC].v > g_8C12C9CE[g_8C12C9CC].max) {
                g_8C12C9CE[g_8C12C9CC].v = g_8C12C9CE[g_8C12C9CC].min;
            }
            if (btn & 8192) {
                if (g_8C12C9CC == 11) {
                    g_8C35AB7C = 1;
                }
            }
        } else {
            if (btn & 1) {
                g_8C12CA16 -= 8;
            }
            if (btn & 2) {
                g_8C12CA16 += 8;
            }
            if (btn & 4) {
                g_8C12CA16--;
            }
            if (btn & 8) {
                g_8C12CA16++;
            }
            g_8C12CA16 &= 31;
            if (btn & 256) {
                g_8C35AB50[g_8C12CA16]--;
            }
            if (btn & 512) {
                g_8C35AB50[g_8C12CA16]++;
            }
            if (btn & 2048) {
                g_8C35AB50[g_8C12CA16] -= 16;
            }
            if (btn & 4096) {
                g_8C35AB50[g_8C12CA16] += 16;
            }
            if (btn & 8192) {
                g_8C35AB7C = 0;
            }
        }
        g_8C131E29 = g_8C12C9CE[0].v;
        g_8C131E2A = g_8C12C9CE[1].v;
        g_8C131E2C = g_8C12C9CE[2].v * 10;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 3; j++) {
                t = g_8C27CBA4[i].tasks[j];
                if (t) {
                    a = t->work;
                    a->l220 &= -769;
                    if ((&g_8C12C9CE[3])[i].v) {
                        a->l220 |= 512;
                        g_8C27CBA4[i].b10 = 2;
                        g_8C27CB5D &= ~(1 << i);
                    } else {
                        a->l220 |= 256;
                        g_8C27CBA4[i].b10 = 1;
                        g_8C27CB5D |= 1 << i;
                    }
                }
            }
        }
        g_8C131E30 = g_8C12C9CE[7].v;
        g_8C131E34 = g_8C12C9CE[8].v;
        g_8C131E38 = g_8C12C9CE[9].v;
        g_8C35AB74 = g_8C12C9CE[11].v;
        g_8C131E40 = g_8C12C9CE[10].v;
        njPrintColor(-1);
        njPrint(0x150018, "SEQUENCE TOOL");
        njPrint(g_8C12C9CC + 26 | 0x140000, ">");
        njPrint(0x15001A, "Stage Level   : %d", g_8C131E29);
        njPrint(0x15001B, "Game Level    : %d", g_8C131E2A);
        njPrint(0x15001C, "GameTimer     : %d", g_8C131E2C);
        for (i = 0; i < 4; i++) {
            njPrint(i + 29 | 0x150000, "%dP Side Mode  : %s", i + 1, side[(&g_8C12C9CE[3])[i].v]);
        }
        njPrintColor(0xFFFF0000);
        njPrint(0x150021, "TestPlayMode  : %s", onoff[g_8C131E30]);
        njPrint(0x150022, "TestPlayNo    : %X", (unsigned short)g_8C131E34);
        njPrint(0x150023, "AutoGuardMode : %s", onoff[g_8C131E38]);
        njPrint(0x150024, "FirstGuardMode: %s", onoff[g_8C131E40]);
        njPrint(0x150025, "WorkPlaydMode : %s", onoff[g_8C35AB74]);
        for (i = 0; i < 4; i++) {
            njPrintColor(0xFFFF0000);
            njPrint(i + 38 | 0x150000, "Work:");
            for (j = 0; j < 8; j++) {
                k = i * 8 + j;
                if (k == g_8C12CA16) {
                    njPrintColor(0xFF00FF00);
                } else {
                    njPrintColor(0xFFFF0000);
                }
                njPrint((j * 3 + 26) << 16 | (i + 38), " %02X", g_8C35AB50[k]);
            }
        }
    } else {
        g_8C35AB7C = 0;
        g_8C12CA16 = 0;
    }
    return;
}

/* clears the four hit logs */
void f_8C0BA330(void)
{
    long j;
    long i;

    for (i = 0; i < 4; i++) {
        g_8C35AB80[i].n = 0;
        g_8C35AB80[i].max = 0;
        g_8C35AB80[i].sum = 0;
        for (j = 0; j < 16; j++) {
            g_8C35AB80[i].rec[j].w0 = 0;
            g_8C35AB80[i].rec[j].w2 = 0;
            g_8C35AB80[i].rec[j].b6 = 0;
            g_8C35AB80[i].rec[j].b7 = 0;
            g_8C35AB80[i].rec[j].w4 = 0;
        }
    }
}

/* clears one */
void f_8C0BA42C(long i)
{
    long j;
    long unused;

    g_8C35AB80[i].n = 0;
    g_8C35AB80[i].max = 0;
    g_8C35AB80[i].sum = 0;
    for (j = 0; j < 16; j++) {
        g_8C35AB80[i].rec[j].w0 = 0;
        g_8C35AB80[i].rec[j].w2 = 0;
        g_8C35AB80[i].rec[j].b6 = 0;
        g_8C35AB80[i].rec[j].b7 = 0;
        g_8C35AB80[i].rec[j].w4 = 0;
    }
}

/* adds a hit to side i's log, dropping the oldest when it is full */
void f_8C0BA50C(long i, HITREC *h)
{
    long j;
    long n;
    HITLOG *p;

    p = &g_8C35AB80[i];
    n = p->n;
    if (n >= 16) {
        n = 15;
        p->n = 15;
        for (j = 1; j < 16; j++) {
            p->rec[j - 1].w0 = p->rec[j].w0;
            p->rec[j - 1].w2 = p->rec[j].w2;
            p->rec[j - 1].b6 = p->rec[j].b6;
            p->rec[j - 1].b7 = p->rec[j].b7;
            p->rec[j - 1].w4 = p->rec[j].w4;
            p->rec[j - 1].b8 = p->rec[j].b8;
            p->rec[j - 1].w10 = p->rec[j].w10;
            p->rec[j - 1].w12 = p->rec[j].w12;
        }
    }
    p->rec[n].w0 = (*h).w0;
    p->rec[n].w2 = (*h).w2;
    p->rec[n].b6 = (*h).b6;
    p->rec[n].b7 = (*h).b7;
    p->rec[n].w4 = (*h).w4;
    p->rec[n].b8 = (*h).b8;
    p->rec[n].w10 = (*h).w10;
    p->rec[n].w12 = (*h).w12;
    p->n++;
    if (p->max < h->w4) {
        p->max = h->w4;
    }
    if (h->w4 <= 1) {
        p->sum = h->w0;
    } else {
        p->sum += h->w0;
    }
}

/* the hit logs of the two sides */
void f_8C0BA748(void)
{
    long j = 0;
    long i = 0;
    long xs[2] = { 5, 42 };

    if (g_8C35AB38[2] & 256) {
        njPrintColor(-1);
        for (i = 0; i < 2; i++) {
            njPrint(xs[i] << 16 | 14, "%3dHIT %3d ", g_8C35AB80[i].max, g_8C35AB80[i].sum);
            for (j = 0; j < g_8C35AB80[i].n; j++) {
                switch (g_8C35AB80[i].rec[j].b8) {
                case 0:
                    njPrintColor(-1);
                    break;
                case 1:
                    njPrintColor(0xFFFF0000);
                    break;
                case 2:
                    njPrintColor(0xFF0000FF);
                    break;
                case 3:
                    njPrintColor(0xFF00FFFF);
                    break;
                default:
                    njPrintColor(-1);
                    break;
                }
                njPrint(xs[i] << 16 | (j + 15), "DM %2d %3d(%3d%%) %3d %3d", g_8C35AB80[i].rec[j].w4,
                        g_8C35AB80[i].rec[j].w0, g_8C35AB80[i].rec[j].w2, g_8C35AB80[i].rec[j].w10,
                        g_8C35AB80[i].rec[j].w12);
            }
        }
    }
}

unsigned short *f_8C0BC664(void);
unsigned char f_8C0B6388(long ch, unsigned char a, short b);
void f_8C0C8758(unsigned long col);
void f_8C0C88E4(long x, ...);

/* draws command k of the command list as button icons from x, y; returns its length */
long f_8C0BA950(short x, short y, long k, long colmode)
{
    long n;
    unsigned short *p;
    unsigned short *base;
    unsigned short h;
    short u24;
    short u22;
    short u20;
    unsigned short cnt;
    short u16;
    short u14;
    short u12;
    unsigned short r;
    unsigned short w8;
    unsigned short btn;
    unsigned short w4;
    short fl;

    base = f_8C0BC664();
    if (!base) {
        return 0;
    }
    cnt = *base;
    if (!(cnt > k)) {
        return 0;
    }
    h = (base + k)[1] / 2;
    p = base + h;
    r = *p++;
    for (n = r - 1; n >= 0; n--) {
        w4 = *p++;
        fl = (w4 & 4064) >> 5;
        w8 = *p++;
        btn = *p++;
        if (fl) {
            f_8C0C8758(0xFFFF0000);
        } else {
            switch (colmode) {
            case 0:
                f_8C0C8758(-1);
                break;
            case 1:
                f_8C0C8758(0xFFFCB212);
                break;
            case 2:
                f_8C0C8758(0xFF11FD43);
                break;
            }
        }
        switch (btn) {
        case 0:
            f_8C0C88E4(x + n, y, 15.5f, 16, "N");
            break;
        case 1:
            f_8C0C88E4(x + n, y, 15.5f, 16, "r");
            break;
        case 2:
            f_8C0C88E4(x + n, y, 15.5f, 16, "v");
            break;
        case 4:
            f_8C0C88E4(x + n, y, 15.5f, 16, "t");
            break;
        case 8:
            f_8C0C88E4(x + n, y, 15.5f, 16, "p");
            break;
        case 16:
            f_8C0C88E4(x + n, y, 15.5f, 16, "s");
            break;
        case 32:
            f_8C0C88E4(x + n, y, 15.5f, 16, "q");
            break;
        case 64:
            f_8C0C88E4(x + n, y, 15.5f, 16, "u");
            break;
        case 128:
            f_8C0C88E4(x + n, y, 15.5f, 16, "w");
            break;
        case 49:
            f_8C0C88E4(x + n, y, 15.5f, 16, "r");
            break;
        case 194:
            f_8C0C88E4(x + n, y, 15.5f, 16, "v");
            break;
        case 84:
            f_8C0C88E4(x + n, y, 15.5f, 16, "t");
            break;
        case 168:
            f_8C0C88E4(x + n, y, 15.5f, 16, "p");
            break;
        case 21:
            f_8C0C88E4(x + n, y, 15.5f, 16, "s");
            break;
        case 41:
            f_8C0C88E4(x + n, y, 15.5f, 16, "q");
            break;
        case 70:
            f_8C0C88E4(x + n, y, 15.5f, 16, "u");
            break;
        case 138:
            f_8C0C88E4(x + n, y, 15.5f, 16, "w");
            break;
        case 256:
            f_8C0C88E4(x + n, y, 15.5f, 12, "A");
            break;
        case 512:
            f_8C0C88E4(x + n, y, 15.5f, 12, "B");
            break;
        case 1024:
            f_8C0C88E4(x + n, y, 15.5f, 12, "C");
            break;
        case 2048:
            f_8C0C88E4(x + n, y, 15.5f, 12, "D");
            break;
        case 4096:
            f_8C0C88E4(x + n, y, 15.5f, 12, "E");
            break;
        case 8192:
            f_8C0C88E4(x + n, y, 15.5f, 12, "S");
            break;
        }
    }
    return r;
}

/* clears side i's input log */
void f_8C0BAFBC(long i)
{
    long j;
    long unused;

    for (j = 0; j < 18; j++) {
        g_8C35AF18[i].a[j] = 0;
        g_8C35AF18[i].b[j] = 0;
    }
    g_8C35AF18[i].l0 = 0;
    g_8C35AF18[i].w76 = 0;
    g_8C35AF18[i].w78 = 0;
}

/* a command as read from the character data */
typedef struct {
    short w0;                   /* 0: the move */
    unsigned short w2;          /* 2 */
    unsigned short w4;          /* 4: its command in the list */
    short w6;                   /* 6 */
    unsigned short w8;          /* 8: its buttons */
    char unk10[23];
    unsigned char b33;          /* 33: 1 hidden */
    char unk34[10];
} CMD;
int f_8C07D114(long ch, long idx, CMD *c);

/* the command list of each side's member and the input log */
void f_8C0BB05C(void)
{
    long i;
    long j;
    long cnt;
    unsigned short btn;
    CMD c;
    long n;
    PLAYER *pl;
    unsigned short ch;
    long p;
    long k;
    long st;
    long m;
    long w;

    if (g_8C35AB38[2] & 0x10000) {
        for (i = 0; i < 2; i++) {
            pl = &g_8C27CBA4[i];
            ch = pl->team[pl->b3].b4;
            n = f_8C07D114(ch, 0, &c);
            btn = f_8C07A47E(i, 1);
            if (btn & 8192) {
                btn = f_8C07A47E(i, 7);
                if (btn & 1) {
                    g_8C35AF18[i].w78--;
                }
                if (btn & 2) {
                    g_8C35AF18[i].w78++;
                }
                if (g_8C35AF18[i].w78 < 0) {
                    g_8C35AF18[i].w78 = 0;
                }
                if (g_8C35AF18[i].w78 >= n - 1) {
                    g_8C35AF18[i].w78 = n - 1;
                }
            }
            k = 0;
            m = 0;
            for (j = 0; j < n; j++) {
                f_8C07D114(ch, j, &c);
                if (c.b33 == 0) {
                    if (c.w4 >= 35) {
                        if (m >= g_8C35AF18[i].w78) {
                            p = i * 20 + 1;
                            st = f_8C0B6388(ch, 0, c.w0) & 240;
                            switch (st) {
                            case 0:
                            case 16:
                            case 32:
                            case 48:
                            case 64:
                                w = f_8C0BA950(p, k + 7, c.w4 - 35, 0);
                                f_8C0C8758(-1);
                                break;
                            case 80:
                                w = f_8C0BA950(p, k + 7, c.w4 - 35, 1);
                                f_8C0C8758(0xFFFCB212);
                                break;
                            case 96:
                                w = f_8C0BA950(p, k + 7, c.w4 - 35, 2);
                                f_8C0C8758(0xFF11FD43);
                                break;
                            default:
                                w = f_8C0BA950(p, k + 7, c.w4 - 35, 0);
                                f_8C0C8758(-1);
                                break;
                            }
                            p += w;
                            f_8C0C88E4(p, k + 7, 15.5f, 16, "+");
                            cnt = 0;
                            p++;
                            if (c.w8 & 256) {
                                f_8C0C88E4(p + cnt, k + 7, 15.5f, 12, "A");
                                cnt++;
                            }
                            if (c.w8 & 512) {
                                f_8C0C88E4(p + cnt, k + 7, 15.5f, 12, "B");
                                cnt++;
                            }
                            if (c.w8 & 1024) {
                                f_8C0C88E4(p + cnt, k + 7, 15.5f, 12, "C");
                                cnt++;
                            }
                            if (c.w8 & 2048) {
                                f_8C0C88E4(p + cnt, k + 7, 15.5f, 12, "D");
                                cnt++;
                            }
                            if (c.w8 & 4096) {
                                f_8C0C88E4(p + cnt, k + 7, 15.5f, 12, "E");
                                cnt++;
                            }
                            if (c.w8 & 8192) {
                                f_8C0C88E4(p + cnt, k + 7, 15.5f, 12, "S");
                                cnt++;
                            }
                            if (++k >= 17) {
                                break;
                            }
                        } else {
                            m++;
                        }
                    }
                }
            }
        }
    }
    if (g_8C35AB38[2] & 0x8000) {
        for (i = 0; i < 2; i++) {
            btn = f_8C07A47E(i, 2);
            if (btn & 8192) {
                f_8C0BAFBC(i);
            }
            btn = f_8C07A47E(i, 1);
            if (g_8C35AF18[i].w76 != btn) {
                if (g_8C35AF18[i].l0 == 18) {
                    for (j = 1; j < 18; j++) {
                        g_8C35AF18[i].a[j - 1] = g_8C35AF18[i].a[j];
                        g_8C35AF18[i].b[j - 1] = g_8C35AF18[i].b[j];
                    }
                    g_8C35AF18[i].l0 = 17;
                }
                g_8C35AF18[i].a[g_8C35AF18[i].l0] = btn;
                g_8C35AF18[i].b[g_8C35AF18[i].l0] = 0;
                if ((g_8C35AF18[i].w76 & 255) == (btn & 255)) {
                    g_8C35AF18[i].b[g_8C35AF18[i].l0] = 1;
                }
                if ((g_8C35AF18[i].w76 & 16128) == (btn & 16128)) {
                    g_8C35AF18[i].b[g_8C35AF18[i].l0] = 2;
                }
                g_8C35AF18[i].w76 = btn;
                g_8C35AF18[i].l0++;
            }
        }
        i = 0;
        for (i = 0; i < 2; i++) {
            for (j = 0; j < g_8C35AF18[i].l0; j++) {
                if (g_8C35AF18[i].b[j] & 1) {
                    f_8C0C8758(0xFFFF0000);
                } else {
                    f_8C0C8758(-1);
                }
                switch (g_8C35AF18[i].a[j] & 255) {
                case 0:
                    f_8C0C88E4(i * 20 + j + 1, 26, 15.5f, 16, "N");
                    break;
                case 1:
                    f_8C0C88E4(i * 20 + j + 1, 26, 15.5f, 16, "r");
                    break;
                case 2:
                    f_8C0C88E4(i * 20 + j + 1, 26, 15.5f, 16, "v");
                    break;
                case 4:
                    f_8C0C88E4(i * 20 + j + 1, 26, 15.5f, 16, "t");
                    break;
                case 8:
                    f_8C0C88E4(i * 20 + j + 1, 26, 15.5f, 16, "p");
                    break;
                case 5:
                    f_8C0C88E4(i * 20 + j + 1, 26, 15.5f, 16, "s");
                    break;
                case 9:
                    f_8C0C88E4(i * 20 + j + 1, 26, 15.5f, 16, "q");
                    break;
                case 6:
                    f_8C0C88E4(i * 20 + j + 1, 26, 15.5f, 16, "u");
                    break;
                case 10:
                    f_8C0C88E4(i * 20 + j + 1, 26, 15.5f, 16, "w");
                    break;
                }
                cnt = 0;
                if (g_8C35AF18[i].b[j] & 2) {
                    f_8C0C8758(0xFFFF0000);
                } else {
                    f_8C0C8758(-1);
                }
                if (g_8C35AF18[i].a[j] & 256) {
                    f_8C0C88E4(i * 20 + j + 1, 25 - cnt, 15.5f, 12, "A");
                    cnt++;
                }
                if (g_8C35AF18[i].a[j] & 512) {
                    f_8C0C88E4(i * 20 + j + 1, 25 - cnt, 15.5f, 12, "B");
                    cnt++;
                }
                if (g_8C35AF18[i].a[j] & 1024) {
                    f_8C0C88E4(i * 20 + j + 1, 25 - cnt, 15.5f, 12, "C");
                    cnt++;
                }
                if (g_8C35AF18[i].a[j] & 2048) {
                    f_8C0C88E4(i * 20 + j + 1, 25 - cnt, 15.5f, 12, "D");
                    cnt++;
                }
                if (g_8C35AF18[i].a[j] & 4096) {
                    f_8C0C88E4(i * 20 + j + 1, 25 - cnt, 15.5f, 12, "E");
                    cnt++;
                }
                if (g_8C35AF18[i].a[j] & 8192) {
                    f_8C0C88E4(i * 20 + j + 1, 25 - cnt, 15.5f, 12, "S");
                    cnt++;
                }
            }
        }
    }
}

/* a sound tool slot (152 bytes) */
typedef struct {
    long l0[5];                 /* 0 */
    long x20[22];               /* 20 */
    short w108;                 /* 108 */
    short w110;                 /* 110 */
    short w112;                 /* 112 */
    short w114;                 /* 114 */
    short w116;                 /* 116 */
    char unk118[2];
    long l120;                  /* 120 */
    long l124[6];               /* 124 */
    unsigned char b148;         /* 148 */
    char unk149[3];
} SNDSLOT;
extern SNDSLOT g_8C35B1D8[19];
extern char g_8C35BD20;
void f_8C0BBE64(SNDSLOT *p);

void f_8C0BBDE4(void)
{
    long i;
    long unused;
    SNDSLOT *p;

    for (i = 0; i < 128; i++) {
        g_8C35B058[i] = 255;
        g_8C35B0D8[i] = 255;
    }
    for (i = 0; i < 19; i++) {
        p = &g_8C35B1D8[i];
        f_8C0BBE64(p);
    }
    g_8C35BD20 = 0;
    return;
}

void f_8C0BBE64(SNDSLOT *p)
{
    long i;

    p->w108 = 0;
    p->b148 = 0;
    p->w110 = 0;
    p->w116 = 0;
    p->w112 = 0;
    p->w114 = 0;
    p->l120 = 0;
    for (i = 0; i < 6; i++) {
        p->l124[i] = 0;
    }
    p->x20[0] = 0;
    p->x20[1] = 0;
    p->x20[2] = 0;
    p->x20[3] = 0;
    p->x20[4] = 0;
    p->x20[5] = 0;
    p->x20[6] = 0;
    p->x20[7] = 0;
    p->x20[8] = 0;
    p->x20[9] = 0;
    p->x20[10] = 0;
    p->x20[11] = 0;
    p->x20[12] = 0;
    p->x20[13] = 0;
    p->x20[14] = 0;
    p->x20[15] = 0;
    p->x20[16] = 0;
    p->x20[17] = 0;
    p->x20[18] = 0;
    p->x20[19] = 0;
    p->x20[20] = 0;
    p->x20[21] = 0;
    p->l0[0] = 0;
    p->l0[1] = 0;
    p->l0[2] = 0;
    p->l0[3] = 0;
    p->l0[4] = 0;
    return;
}

extern long g_8C35BD24;
extern long g_8C35BD28;
extern long g_8C35BD2C;
extern long g_8C35BD30;
extern long g_8C35BD34;
extern long g_8C35BD38;
extern long g_8C35BD3C;
extern long g_8C35BD40;
extern long g_8C35BD44;
extern long g_8C35BD48;
extern long g_8C35BD4C;
extern long g_8C35BD50;

void f_8C0BBF92(long k)
{
    switch (k) {
    case 0:
        g_8C35BD24 = 0;
        g_8C35BD28 = 0;
        g_8C35BD2C = 0;
        g_8C35BD30 = 0;
        break;
    case 1:
        g_8C35BD34 = 0;
        g_8C35BD38 = 0;
        g_8C35BD3C = 0;
        g_8C35BD40 = 0;
        break;
    case 2:
        g_8C35BD44 = 0;
        g_8C35BD48 = 0;
        g_8C35BD4C = 0;
        g_8C35BD50 = 0;
        break;
    }
}
