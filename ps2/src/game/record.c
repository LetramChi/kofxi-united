/* record.c - what the game keeps for each player (its record, its state for the board, its
 * counts), flags, timing and fixed-point helpers, a fighter's inputs as new, and the things
 * that run a script (helpers and projectiles): their task, where they are out of, making them,
 * angles, aiming and homing, the script's 157 commands and its waits.
 * From kofxi-atomiswave's src/game/record.c, the same game on another board. */
#include "game/kofxi.h"
#include "game/lib.h"

float njRandom(void);         /* 0 to 1 */
#define njAbs(n) ((float)game_fabsf((float)(n)))

typedef struct {
    short w0;
    short w2;
    short w4;
} PLHIT;
typedef struct {
    unsigned char b0;
    unsigned char b1;
    unsigned char b2;
    unsigned char b3;
    unsigned char b4;
    unsigned char b5;
    unsigned char b6;
    unsigned char b7;
    short w8;
    short w10;
    short w12;
    short w14;
    unsigned char b16;
    unsigned char b17;
    int l20;
    unsigned char b24;
    unsigned char b25;
    short w26;
    short w28;
} PLCHAR;                       /* 32 bytes: one of its three fighters */
typedef struct {
    unsigned char b0;
    unsigned char b1;
    unsigned char b2;
    unsigned char b3;
    unsigned char b4;
    unsigned char b5;
    unsigned char b6;
    unsigned char b7;
    unsigned char b8;
    unsigned char b9;
    unsigned char b10;
    char unkB[1];
    int l12;
    unsigned char b16;
    char unk11[1];
    unsigned short w18;          /* 18: 1, 2 flags the scripts test and set */
    short w20;
    short w22;
    short w24;
    short w26;
    unsigned short w28[4];
    unsigned short w36;
    unsigned short w38;
    unsigned char b40[3];
    unsigned char b43;
    char unk2C[12];
    int l56[2];
    unsigned char b64[2];
    char unk42[2];
    int l68;
    int l72;
    int l76;
    unsigned char b80;
    char unk51[19];
    int l84;                      /* +0x64 here */
    int l88;                      /* +0x68 here */
    int l92[3];                   /* +0x6C here */
    int l104[3];                  /* +0x78 here */
    char unk84[12];
    int l128[6];                  /* +0x90 here */
    int l152[6];                  /* +0xA8 here */
    int l176[16];                 /* +0xC0 here; 8 on the arcade */
    int l208[16];                 /* +0x100 here; 8 on the arcade */
    int l240[3];                  /* +0x140 here */
    PLCHAR c[3];                 /* 252 */ /* +0x14C here */
    PLHIT h[11];                 /* 348 */ /* +0x1AC here */
    char unk1EE[2];
    unsigned int l416;           /* 416: frames played */ /* +0x1F0 here */
    int l420;                     /* +0x1F4 here */
    int l424;                     /* +0x1F8 here */
    int l428[5];                  /* +0x1FC here */
    char unk210[4];
    short w452;                   /* +0x214 here */
    short w454;                   /* +0x216 here */
    short w456;                   /* +0x218 here */
    short w458;                   /* +0x21A here */
    short w460;                   /* +0x21C here */
    short w462;                   /* +0x21E here */
    short w464;                   /* +0x220 here */
    short w466;                   /* +0x222 here */
    short w468;                   /* +0x224 here */
    short w470;                   /* +0x226 here */
    short w472;                   /* +0x228 here */
    short w474;                   /* +0x22A here */
    short w476[2];                /* +0x22C here */
    short w480[2];                /* +0x230 here */
    short w484[4];                /* +0x234 here */
    unsigned char b492;           /* +0x23C here */
    char unk23D[5];
    unsigned char b498;           /* +0x242 here */
    char unk243[1];
    int l500;                     /* +0x244 here */
} PLAYER;                       /* 0x248 bytes; a field's name carries its place on the arcade */
extern unsigned char D_0092F35E_2;

void f_8C094B9E(unsigned char n);
unsigned int syTmrDiffCount(unsigned int a, unsigned int b);
unsigned int syTmrCountToMicro(unsigned int c);
void njPrint(int loc, const char *fmt, ...);
/* what a fighter keeps of its player's inputs */
typedef struct {
    short a;
    short b;
    short c;
} INTRY;
typedef struct {
    int l0;                    /* 0, 4: what it was made with */
    int l4;
    unsigned short *l8;         /* 8: its script */
    unsigned short *l12;
    unsigned short w16[2];      /* 16: frames it has run */
    unsigned short w20;         /* 20: frames since the script started */
    unsigned short w22[4];      /* 22: four numbers of its own */
    char pad30[2];
    int l32;
    short w36[13];
    unsigned short w62;
    short w64;
    short w66;
    short w68;
    short w70;
    unsigned char b72;
    unsigned short w74;         /* 74: where it is out of */
    INTRY t[8];                 /* 76 */
    unsigned short w124;        /* 124: which of the eight edge waits are set (low byte), and met */
    int l128[2];
    unsigned short *l136[2];    /* 136: where each kind of wait was asked */
} INPUTS;                       /* 144 bytes */

/* the motion it is playing (motion.c) */
typedef struct {
    int l0;
    int l4;
    unsigned int l8;
    char unk12[7];
    unsigned char b19;          /* 19: the frame it is on */
    char unk20[5];
    unsigned char b25;          /* 25: marks of the frame */
    char unk26[2];
} MOTST;

/* the bits of a fighter this file reads */
typedef struct {
    short x;                    /* 0 */
    short y;                    /* 2 */
    float z;                    /* 4: its depth */
    unsigned char b8;           /* 8: its row */
    char unk9[15];
    int vx;                    /* 24: its speed, 16.16 */
    int vy;
    int l32;
    int l36;
    char unk40[8];
    unsigned char b48;
    unsigned char b49;
    char unk50[10];
    short w60;                  /* 60: where it was put */
    short w62;
    char unk64[8];
    int l72;
    int l76;
    char unk80[20];
    unsigned char b100;         /* 100: 1 only across, 2 only up and down */
    unsigned char b101;
    int l104;                  /* 104: how fast it goes, 16.16 halved */
    int l108;                  /* 108: how it speeds up */
    unsigned char b112;
    int l116;
    float ang;                  /* 120: where it is heading, in degrees */
    float turn;                 /* 124: how far it may turn at once */
    float turn2;                /* 128 */
    short w132;
    short w134;
    short tx;                   /* 136: where it goes */
    short ty;
    unsigned char b140;         /* 140: 1 down, 2 right */
    char unk141[3];
    float scale;                /* 144: its size, across and up */
    float scale2;
    char unk152[68];
    unsigned int l220;         /* 220: bits 2-3 its player */
    char unk224[10];
    unsigned short w234;                 /* 234: its character */
    unsigned short w236;
    char unk238[2];
    unsigned short w240;
    unsigned short w242;
    char unk244[3];
    unsigned char b247;
    char unk248[368];
    MOTST mot;                  /* 616 */
    char unk644[204];
    short w848;                 /* 848: the middle of its body, from where it stands */
    short w850;
    char unk852[3];
    unsigned char b855;         /* 855: half its body's size */
    unsigned char b856;
    char unk857[70];
    unsigned char b927;
    char unk928[4];
    unsigned short w932;
    char unk934[66];
    unsigned char b1000;
    unsigned char b1001;
    char unk1002[2];
    unsigned char b1004;
    INPUTS in;                  /* 1008 */
    char unk1152[2];
    unsigned short w1154;
    unsigned short w1156;       /* 1156-1161: flags the scripts set on a fighter */
    unsigned short w1158;
    unsigned short w1160;
    char unk1162[2];
    unsigned int fl[3];        /* 1164: flags */
    unsigned int fl2[3];       /* 1176: more flags */
    char unk1188[4];
    short w1192;                /* 1192-1249: numbers the scripts can add to */
    char unk1194[6];
    short w1200;
    char unk1202[10];
    short w1212;
    char unk1214[6];
    short w1220;
    char unk1222[20];
    short w1242[2];
    char unk1246[2];
    short w1248[5];
    unsigned char b1258;
    char unk1259[245];
    unsigned short w1504;
    char unk1506[2];
    unsigned char b1508;
    char unk1509[11];
    unsigned char b1520;
    unsigned char b1521;
    char unk1522[2];
    int l1524;
    char x1528[4];
} FTR;
typedef struct { float x; float y; } NJS_POINT2;
typedef struct TASK {
    char unk0[16];
    FTR *l16;
    char unk20[12];
    short w32;
} TASK;
void func_0018B4F0(FTR *o);
void func_00163E80(FTR *o);
void func_001649D0(TASK *t);
short func_00149DF0(FTR *o);
void func_0016B220(FTR *o);
void func_00155A10(void);
void func_00155DA0(void (*func)(TASK *t), TASK *t);
void func_0014D1F0(void);
void sxSysStop(void);
void func_00154800(void);
void func_0019B790(void);
void func_0019D740(TASK *t);
void func_0019B800(unsigned int col);
void func_0019B810(int x, ...);
typedef struct {
    unsigned char b0;
    unsigned char b1;           /* 1: each player has its own credits */
    char unk2[18];
} SX_SETTING;
void sxCreditGetSetting(SX_SETTING *s);
void sxCreditGet(void *c);
void sxCreditSetFlag(int f, unsigned char port);
void sxSysCountStart(void);
void func_001A0B80(unsigned char n);
void func_001A0BC0(unsigned char n);
void func_001A0BE0(unsigned char n);

typedef struct {
    short top;
    short bottom;
    short left;
    short right;
} LIMITS;

/* where helpers are made at random (like stevent.c's D_01DCF350) */
typedef struct {
    short x;
    short y;
    unsigned short w4;          /* 4: how far either way, at random */
    unsigned short w6;
    char b8;
} RNDPOS;

typedef struct {
    short a;
    short b;
} SHORT2;

/* the file's variables, in the order they have in RAM (8C27CA80-8C27D3B0) */
LIMITS D_009BDB18;                      /* the screen's */
unsigned char D_009BDAE0;
unsigned char D_009BDAD8_2;
unsigned char D_009BDAF0;
short D_009BDA18;
unsigned char D_009BD9D0;
SHORT2 D_009BDB28;
short D_009BDB2C_2;                       /* what the camera shows: top, bottom, left, right */
short D_009BDB2E;
short D_009BDB30_2;
short D_009BDB32;
unsigned char D_009BDB08;
unsigned char sides_in_play;
unsigned char D_009BDB00;
unsigned char D_009BDAE8;
unsigned short scene;
short D_009BDAA8;
unsigned char D_009BDAC0[4];
unsigned char D_009BDAB8[4];
unsigned char D_009BDAA0;
unsigned char D_009BDA90[4];
short D_009BDA60[6];
unsigned int D_009BDA28;
PLAYER teams[1];
RNDPOS D_00415CC8;
extern unsigned char D_0092F35A;
extern unsigned char D_009BDAF8;

float sqrtf(float x);

float atanf(float x);

extern unsigned char D_009E9780;
extern unsigned char D_009E9720;
extern unsigned char D_009BDAD8;

void func_0019FDD0(void)
{
    switch (D_0092F35E_2) {
    case 0:
        D_009BDA18 = -1;
        break;
    case 1:
        D_009BDA18 = 10;
        break;
    case 2:
        D_009BDA18 = 20;
        break;
    case 3:
        D_009BDA18 = 30;
        break;
    case 4:
        D_009BDA18 = 1;
        break;
    }
}

void func_0019FE60(int n)
{
    int i;
    PLAYER *p;

    p = &teams[n];
    for (i = 0; i < 11; i++) {
        p->h[i].w0 = 0;
        p->h[i].w2 = 0;
        p->h[i].w4 = 0;
    }
}

void func_0019FF00(int n)
{
    int i;
    PLAYER *p;

    p = &teams[n];
    p->b492 = 255;
    p->w452 = 0;
    for (i = 0; i < 5; i++) {
        p->l428[i] = 0;
    }
    p->l416 = 0;
    p->l420 = 0;
    p->l424 = 0;
    p->l420 = 0;
    p->l424 = 0;
    for (i = 0; i < 5; i++) {
        p->l428[i] = 0;
    }
    p->w454 = 0;
    p->w456 = 0;
    p->w458 = 0;
    p->w460 = 0;
    p->w462 = 0;
    p->w464 = 0;
    p->w466 = 0;
    p->w468 = 0;
    p->w470 = 0;
    p->w472 = 0;
    p->w474 = 0;
    for (i = 0; i < 2; i++) {
        p->w476[i] = 0;
    }
    for (i = 0; i < 2; i++) {
        p->w480[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        p->w484[i] = 0;
    }
    p->b492 = 0;
}

/* a player's record, as new */
void func_0019FFC0(int n)
{
    int unused;
    int i;
    int j;
    PLAYER *p;
    PLCHAR *c;

    p = &teams[n];
    p->b0 = 0;
    p->b1 = 0;
    p->b2 = 0;
    p->b3 = 0;
    p->b4 = 255;
    p->b6 = 255;
    p->b7 = 0;
    p->b8 = 0;
    p->b9 = 0;
    p->l12 = 0;
    p->b16 = 0;
    p->w18 = 0;
    p->w20 = 0;
    p->w22 = 0;
    p->w24 = 0;
    p->w26 = 0;
    p->l68 = 0;
    p->l72 = 0;
    p->l76 = 0;
    p->b80 = 0;
    p->b5 = 3;
    p->b43 = 0;
    p->l84 = 0;
    p->l88 = 0;
    for (i = 0; i < 4; i++) {
        p->w28[i] = 0;
    }
    p->w36 = 0;
    p->w38 = 0;
    for (i = 0; i < 3; i++) {
        c = &p->c[i];
        c->b0 = 255;
        c->b1 = 255;
        c->b2 = 255;
        c->b3 = 255;
        c->b4 = 255;
        c->b5 = 255;
        c->b6 = 255;
        c->b7 = 255;
        c->w8 = 0;
        c->w10 = 0;
        c->w12 = -1;
        c->w14 = -1;
        c->b16 = 255;
        c->b17 = 255;
        c->l20 = 0;
        c->b24 = 0;
        c->b25 = 0;
        c->w26 = 0;
        c->w28 = 0;
        p->b40[i] = 255;
        p->l92[i] = 0;
        p->l104[i] = 0;
        p->l240[i] = 0;
    }
    for (j = 0; j < 6; j++) {
        p->l128[j] = 0;
        p->l152[j] = 0;
    }
    for (j = 0; j < 16; j++) {
        p->l176[j] = 0;
        p->l208[j] = 0;
    }
    for (j = 0; j < 2; j++) {
        p->l56[j] = 0;
        p->b64[j] = 0;
    }
    func_0019FE60(n);
    func_0019FF00(n);
    p->b498 = 0;
    p->l500 = 0;
    if (D_0092F35A == 1 || D_0092F35A == 3) {
        p->b5 = 1;
    }
}

void func_001A0400(int n)
{
    PLAYER *p;

    p = &teams[n];
    p->b10 = 0;
    func_0019FFC0(n);
}

/* all four, as new */
void func_001A0430(void)
{
    int i;
    int unused;
    int unused2;

    for (i = 0; i < 4; i++) {
        D_009BDAC0[i] = 0;
        D_009BDAB8[i] = 0;
        D_009BDA90[i] = 0;
        func_001A0400(i);
    }
}

/* milliseconds since the frame's mark */
double func_001A04B0(void)
{
    unsigned int now;
    unsigned int d;
    float r;

    now = syTmrGetCount();
    d = syTmrDiffCount(D_009BDA28, now);
    d = syTmrCountToMicro(d);
    r = (float)d / 1000.0f;
    return r;
}

/* go to another part of the game */
void func_001A0530(short n)
{
    D_009BDAA8 = scene;
    scene = n;
    D_009BD9D0 = 0;
}

/* something that must not happen: stop here */
void func_001A0560(void)
{
    int x;

    x = 1;
    while (x) {
    }
}

/* float to 16.16 */
int func_001A0610(float f)
{
    int r;

    r = f * 65536.0f;
    return r;
}

/* 16.16 to float */
float func_001A0630(int n)
{
    float r;
    int unused;

    r = (float)n / 65536.0f;
    return r;
}

void func_001A06C0(TASK *t);
void func_001A0760(TASK *t);

void func_001A0660(TASK *t)
{
    func_00155A10();
    func_0014D1F0();
    njSetBackColor(0, 0, 0);
    func_001A0530(5);
    func_00155DA0(func_001A06C0, t);
}

void func_001A06C0(TASK *t)
{
    sxSysStop();
    func_00154800();
    func_00155DA0(func_0019D740, t);
    return;
}

/* the coin mechanism failed */
void func_001A0700(TASK *t)
{
    func_00155A10();
    func_0014D1F0();
    njSetBackColor(0, 0, 0);
    func_001A0530(6);
    func_0019B790();
    func_00155DA0(func_001A0760, t);
}

void func_001A0760(TASK *t)
{
    func_0019B800(-1);
    func_0019B810(15, 16, "COIN ERROR");
}

void func_001A0790(void)
{
    unsigned char i;

    for (i = 0; i < D_009BDAA0; i++) {
        D_009BDAC0[i] = D_009BDAB8[i];
    }
}

void func_001A0870(unsigned char n)
{
    if (D_009BDB00 & (1 << n)) {
        D_009BDA90[n]++;
    }
}

void func_001A08B0(unsigned char n)
{
    unsigned char b;

    if ((D_009BDB00 & 3) == 3) {
        b = D_009BDB00;
        b &= ~(1 << n);
        D_009BDAF0 |= b;
    }
}

void func_001A0910(void)
{
    int i;

    if (sides_in_play) {
        D_009BDB00 = sides_in_play;
    }
    sides_in_play = 0;
    D_009BDAF8 = 0;
    D_009BDB08 = 0;
    D_009BDAE8 = 0;
    for (i = 0; i < D_009BDAA0; i++) {
        teams[i].b10 = 0;
    }
}

void func_001A0A20(void)
{
    unsigned char i;

    for (i = 0; i < D_009BDAA0; i++) {
        if (D_009BDB00 & (1 << i)) {
            D_009BDAF0 &= ~(1 << i);
            D_009BDAF0 &= ~((1 << i) << 2);
            func_001A0BC0(i);
        }
    }
}

void func_001A0AD0(void)
{
    unsigned char i;

    for (i = 0; i < D_009BDAA0; i++) {
        if (D_009BDB00 & (1 << i)) {
            D_009BDAF0 &= ~(1 << i);
            D_009BDAF0 &= ~((1 << i) << 2);
            func_001A0BE0(i);
        }
    }
}

/* a player's state for the board: 0 out, 2 and 3 playing */
void func_001A0B80(unsigned char n)
{
    D_009BDAB8[n] = 0;
    D_009BDB00 &= ~(1 << n);
}

void func_001A0BC0(unsigned char n)
{
    D_009BDAB8[n] = 2;
}

void func_001A0BE0(unsigned char n)
{
    D_009BDAB8[n] = 3;
}

void func_001A0C00(void)
{
    D_009BDAE0 &= 0xFC;
    D_009BDAD8_2 &= 0xFC;
    switch (D_009E9780) {
    case 6:
    case 7:
        D_009BDAD8_2 = 1 << (D_009E9720 ^ 1);
        break;
    }
}

void func_001A0C70(unsigned char n)
{
    unsigned char m;

    D_009BDAE0 &= 0xFC;
    m = 1 << n;
    D_009BDAD8_2 &= ~m;
}

void func_001A0CC0(void)
{
    D_009BDAE0 &= 0xFC;
    D_009BDAD8_2 |= 3;
}

void func_001A0CF0(void)
{
    D_009BDAE0 |= 2;
    D_009BDAE0 &= 0xFE;
    if ((scene & 0xFF00) == 0x300) {
        D_009BDAD8_2 |= 3;
    }
}

/* give a new record to those who asked for one */
void func_001A0D40(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        if (D_009BDB08 & (1 << i)) {
            func_0019FFC0(i);
            D_009BDB08 &= ~(1 << i);
        }
    }
}

void func_001A0DC0(int n)
{
    int unused;
    PLAYER *p;

    p = &teams[n];
    p->w28[p->b43]++;
}

void func_001A0E00(int n, int who)
{
    int unused;
    PLAYER *p;

    p = &teams[n];
    if (p->b1 == who) {
        p->w36++;
    } else {
        p->w38++;
    }
}

/* count how a round ended for the fighter's player */
void func_001A0E50(FTR *o, int win)
{
    int unused;
    PLAYER *p;
    int k;
    int port;
    int b;

    k = 0;
    port = (o->l220 & 12) >> 2;
    b = o->b1258;
    p = &teams[port];
    if (win) {
        switch (o->b1004) {
        case 0:
        case 16:
        case 32:
            k = 2;
            break;
        case 48:
            k = 4;
            break;
        case 64:
            k = 6;
            break;
        case 80:
            k = 8;
            break;
        case 96:
            k = 10;
            break;
        }
    } else {
        switch (o->b1004) {
        case 0:
        case 16:
        case 32:
            if ((b & 3) == 0) {
                k = 0;
            } else {
                k = 1;
            }
            break;
        case 48:
            k = 3;
            break;
        case 64:
            k = 5;
            break;
        case 80:
            k = 7;
            break;
        case 96:
            k = 9;
            break;
        }
    }
    p->h[k].w0++;
    p->h[k].w2 = p->b7;
}

void func_001419A0(TASK *t)
{
    FTR *o;
    short w;

    o = t->l16;
    o->fl[2] &= 0xFDFFFFFF;
    o->fl2[0] &= ~32;
    o->fl2[0] &= ~128;
    func_0018B4F0(o);
    func_00163E80(o);
    if (o->w1504 & 0x8000) {
        func_001649D0(t);
        return;
    }
    w = func_00149DF0(o);
    if (w != -1) {
        o->w240 = w;
        func_0016B220(o);
    }
    if (o->w242 != 0xFFFF) {
        o->w240 = o->w242;
        func_0016B220(o);
    }
}

/* a fighter's inputs, as new */
void func_00141A70(FTR *o)
{
    unsigned char i;
    INPUTS *q;

    q = &o->in;
    o->w242 = 0xFFFF;
    q->w74 = 0;
    for (i = 0; i < 13; i++) {
        q->w36[i] = 0;
    }
    q->l32 = 0;
    for (i = 0; i < 4; i++) {
        q->w22[i] = 0;
    }
    q->b72 = 3;
    q->l8 = 0;
    q->w64 = 0;
    q->w66 = 0;
    q->l12 = 0;
    q->l0 = 0;
    q->l4 = 0;
    q->w62 = 0;
    q->w20 = 0;
    for (i = 0; i < 2; i++) {
        q->w16[i] = 0;
    }
    q->w68 = 0;
    q->w70 = 0;
    q->w124 = 0;
    for (i = 0; i < 8; i++) {
        q->t[i].a = 0;
        q->t[i].b = 0;
        q->t[i].c = 0;
    }
    for (i = 0; i < 2; i++) {
        q->l128[i] = 0;
    }
    for (i = 0; i < 2; i++) {
        q->l136[i] = 0;
    }
}

/* the same, keeping what is being held */
void func_00141B90(FTR *o)
{
    int i;
    INPUTS *q;

    q = &o->in;
    o->w242 = 0xFFFF;
    q->b72 = 3;
    q->l8 = 0;
    q->l12 = 0;
    q->w62 = 0;
    q->w64 = 0;
    q->w66 = 0;
    q->w68 = 0;
    q->w70 = 0;
    for (i = 0; i < 13; i++) {
        q->w36[i] = 0;
    }
    q->l32 = 0;
    q->w124 = 0;
    for (i = 0; i < 8; i++) {
        q->t[i].a = 0;
        q->t[i].b = 0;
        q->t[i].c = 0;
    }
}

void func_00141C70(FTR *o)
{
    o->in.l8 = o->in.l12;
    o->in.b72 &= ~4;
    o->in.b72 |= 2;
    o->in.w20 = 0;
}

unsigned short *func_0018D890(unsigned short id, int a);

/* the n-th entry of one of a character's tables */
char *func_00141CA0(unsigned short id, unsigned int a, int n)
{
    char *q;
    unsigned short *p;
    unsigned short cnt;
    unsigned int off;

    p = func_0018D890(id, a);
    cnt = *p++;
    off = p[n];
    p += cnt;
    q = (char *)p;
    q += off;
    return q;
}

void func_0016B440(FTR *o);
void func_00164740(FTR *o, int a);
void func_0015F0A0(FTR *o, TASK *t);
int func_00144C70(unsigned short *p, FTR *o, TASK *t);
void func_0014A6E0(FTR *o);
unsigned short *func_0018D960(unsigned int fl, unsigned short id, unsigned char b);
void func_00164A20(TASK *t);
void func_00164B80(TASK *t);
FTR *func_00142270(FTR *o);
typedef struct {
    short x;
    short y;
} POINT;
/* the stage now (stage.c) */
typedef struct {
    char b0;
    char b1;
    unsigned short w;           /* 2: width */
    unsigned short h;           /* 4: height */
    short hw;
    short hh;
    POINT centre;
    short top;                  /* 14 */
    short bottom;
    short left;
    short right;
    char pad22[2];
    unsigned char *data;
    unsigned char *mdata;
} STAGE;
extern STAGE D_0092F0FE;
unsigned short func_001420D0(FTR *o);
unsigned short func_00142170(FTR *o);
unsigned short func_001421F0(FTR *o);
TASK *func_001635F0(unsigned int fl, unsigned char b);
FTR *func_00189FE0(unsigned int fl);
int (*D_0035DDB0[157])(unsigned short *p, FTR *o, TASK *t);

/* a fighter's task while the machine drives it: run its script */
void func_00141CF0(TASK *t)
{
    unsigned char i;
    MOTST *st;
    FTR *o;
    FTR *other;
    int unused;
    unsigned short *p;
    unsigned short cmd;
    unsigned short hist[32];
    unsigned short n;
    int r;
    unsigned short w30;
    char *p24;
    unsigned int cnt;
    int l16;
    int unused2;
    int unused3;
    int b;
    short w;

    w30 = 0xFFFF;
    p24 = 0;
    l16 = 0;
    o = t->l16;
    if (o->l220 & 0x01803000) {
        func_0018B4F0(o);
        w = func_00149DF0(o);
        if (w != -1) {
            o->w240 = w;
            func_0016B440(o);
        } else if (o->w242 != 0xFFFF) {
            o->w240 = o->w242;
            o->w242 = 0xFFFF;
            func_0016B440(o);
        }
    }
    if (o->l220 & 0x01E03C00) {
        if (t->w32 == 0) {
            func_00164740(o, o->l1524);
        }
    }
    func_0015F0A0(o, t);
    o->in.b72 &= 31;
    if (o->mot.l8 & 0x49200) {
        func_00144C70(0, o, t);
    } else if ((o->fl[2] & 0x08000000) && !(o->fl2[0] & 32)) {
        func_00144C70(0, o, t);
    } else {
        o->in.b72 |= 32;
        o->w242 = 0xFFFF;
        st = &o->mot;
        b = o->in.b72;
        func_0014A6E0(o);
        if (o->in.b72 & 1) {
            p24 = (char *)func_0018D960(o->l220, o->w234, o->b247);
            cnt = *(unsigned short *)p24;
            if (o->w236 < cnt) {
                p24 += 4;
                p24 += o->w236 * 4;
                p24 += 2;
                w30 = *(unsigned short *)p24;
                o->w1154 = w30;
            }
            o->in.l8 = (unsigned short *)func_00141CA0(o->w234, o->l220, o->w1154);
            o->in.l12 = o->in.l8;
            o->in.b72 &= 254;
            o->in.w20 = 0;
        }
        o->in.w16[0]++;
        o->in.l32 = 0;
        o->in.w124 = 0;
        o->in.l128[0] = 0;
        o->in.l128[1] = 0;
        for (i = 0; i < 32; i++) {
            hist[i] = 0xFFFF;
        }
        n = 0;
        p = o->in.l8;
        for (;;) {
            cmd = *p++;
            if (cmd == 0xFFFF) {
                break;
            }
            if ((cmd & 0xF000) == 0xA000) {
                cmd &= 0xFFF;
            } else {
                func_001A0560();
            }
            r = D_0035DDB0[cmd](p, o, t);
            p += r & 15;
            if ((r & 240) == 32) {
                if (o->l220 & 0x600C00) {
                    func_00164A20(t);
                } else if (o->l220 & 0x01803000) {
                    func_00164B80(t);
                }
                return;
            }
            if ((r & 240) == 16) {
                break;
            }
            hist[n] = cmd;
            n++;
            if (n >= 32) {
                n = 31;
                for (i = 1; i < 32; i++) {
                    hist[i - 1] = hist[i];
                }
            }
        }
        o->in.w20++;
    }
    if (o->l220 & 0x300) {
        o->b1001 = 0;
    } else if (o->l220 & 0x608C00) {
        other = func_00142270(o);
        other->b1001 |= o->b1001;
    }
    return;
}

/* where a fighter is out of: the screen (1-8), the stage (16-128), the stage and its size */
unsigned short func_00142040(FTR *o)
{
    unsigned short r;

    r = 0;
    r = func_00142170(o) | func_001421F0(o) | func_001420D0(o);
    if (!(r & 240)) {
        o->in.b72 |= 8;
    }
    if (!(r & 15)) {
        o->in.b72 |= 16;
    }
    return r;
}

unsigned short func_001420D0(FTR *o)
{
    unsigned short r;

    r = 0;
    if (o->y < D_0092F0FE.top - D_0092F0FE.h) {
        r |= 0x1000;
    }
    if (o->y > D_0092F0FE.bottom + D_0092F0FE.h) {
        r |= 0x2000;
    }
    if (o->x < D_0092F0FE.left - D_0092F0FE.w) {
        r |= 0x4000;
    }
    if (o->x > D_0092F0FE.right + D_0092F0FE.w) {
        r |= 0x8000;
    }
    return r;
}

unsigned short func_00142170(FTR *o)
{
    unsigned short r;

    r = 0;
    if (o->y < D_0092F0FE.top) {
        r |= 16;
    }
    if (o->y > D_0092F0FE.bottom) {
        r |= 32;
    }
    if (o->x < D_0092F0FE.left) {
        r |= 64;
    }
    if (o->x > D_0092F0FE.right) {
        r |= 128;
    }
    return r;
}

unsigned short func_001421F0(FTR *o)
{
    unsigned short r;

    r = 0;
    if (o->y < D_009BDB2C_2) {
        r |= 1;
    }
    if (o->y > D_009BDB2E) {
        r |= 2;
    }
    if (o->x < D_009BDB30_2) {
        r |= 4;
    }
    if (o->x > D_009BDB32) {
        r |= 8;
    }
    return r;
}

/* the fighter a helper belongs to */
FTR *func_00142270(FTR *o)
{
    TASK *q;
    FTR *r;

    if (o->l220 & 0x01E00000) {
        q = func_001635F0(o->l220, o->b1521);
        r = q->l16;
    } else {
        r = func_00189FE0(o->l220);
    }
    return r;
}

TASK *func_00189F20(unsigned int fl);
TASK *func_00164AA0(TASK *parent, unsigned int fl, void (*fn)(TASK *t), short a, short b, FTR *o);
float func_0012F9C0(unsigned int fl, unsigned char row);

/* make something that runs a script: a helper of a fighter's, in front of it or behind */
int func_001422C0(unsigned short act, unsigned short front, unsigned short kind, short a, short b, FTR *o)
{
    TASK *nt;
    FTR *n;
    TASK *parent;

    if (o->l220 & 0x01E08000) {
        parent = func_001635F0(o->l220, o->b1521);
        if (front) {
            nt = func_00164AA0(parent, 0x01000000, func_00141CF0, a, b, o);
        } else {
            nt = func_00164AA0(parent, 0x00800000, func_00141CF0, a, b, o);
        }
    } else {
        parent = func_00189F20(o->l220);
        if (front) {
            nt = func_00164AA0(parent, 0x2000, func_00141CF0, a, b, o);
        } else {
            nt = func_00164AA0(parent, 0x1000, func_00141CF0, a, b, o);
        }
    }
    if (nt) {
        n = nt->l16;
        n->w240 = act;
        n->in.l0 = a;
        n->in.l4 = b;
        switch (kind) {
        case 0:
            if (o->l220 & 0x300) {
                n->b8 = 1;
            } else {
                n->b8 = o->b8;
            }
            n->z = func_0012F9C0(n->l220, n->b8);
            break;
        case 1:
            if (o->l220 & 0x300) {
                n->b8 = 130;
            } else {
                n->b8 = o->b8 | 128;
            }
            n->z = func_0012F9C0(n->l220, n->b8);
            break;
        case 2:
            n->b8 = 3;
            n->z = func_0012F9C0(n->l220, n->b8);
            break;
        case 3:
            n->b8 = 4;
            n->z = func_0012F9C0(n->l220, n->b8);
            break;
        case 4:
            n->b8 = 5;
            n->z = func_0012F9C0(n->l220, n->b8);
            break;
        case 5:
            n->b8 = 6;
            n->z = func_0012F9C0(n->l220, n->b8);
            break;
        default:
            break;
        }
        func_0016B440(n);
        return 1;
    }
    return 0;
}

/* the same for one that takes hits: it gets the task that ends it too */
TASK *func_001647C0(TASK *parent, unsigned int fl, void (*end)(TASK *t), void (*fn)(TASK *t), short a, short b, FTR *o);

int func_00142520(unsigned short act, unsigned short front, unsigned short kind, short a, short b, unsigned short c, FTR *o)
{
    TASK *nt;
    FTR *n;
    FTR *pf;
    TASK *parent;

    if (o->l220 & 0x01E08000) {
        parent = func_001635F0(o->l220, o->b1521);
        if (front) {
            nt = func_001647C0(parent, 0x00400000, func_001419A0, func_00141CF0, a, b, o);
        } else {
            nt = func_001647C0(parent, 0x00200000, func_001419A0, func_00141CF0, a, b, o);
        }
    } else {
        parent = func_00189F20(o->l220);
        if (front) {
            nt = func_001647C0(parent, 0x800, func_001419A0, func_00141CF0, a, b, o);
        } else {
            nt = func_001647C0(parent, 0x400, func_001419A0, func_00141CF0, a, b, o);
        }
    }
    if (nt) {
        n = nt->l16;
        n->w240 = act;
        n->in.l0 = a;
        n->in.l4 = b;
        n->b1520 = c;
        switch (kind) {
        case 0:
            if (o->l220 & 0x300) {
                n->b8 = 1;
            } else {
                n->b8 = o->b8;
            }
            n->z = func_0012F9C0(n->l220, n->b8);
            break;
        case 1:
            if (o->l220 & 0x300) {
                n->b8 = 130;
            } else {
                n->b8 = o->b8 | 128;
            }
            n->z = func_0012F9C0(n->l220, n->b8);
            break;
        case 2:
            n->b8 = 3;
            n->z = func_0012F9C0(n->l220, n->b8);
            break;
        case 3:
            n->b8 = 4;
            n->z = func_0012F9C0(n->l220, n->b8);
            break;
        case 4:
            n->b8 = 5;
            n->z = func_0012F9C0(n->l220, n->b8);
            break;
        case 5:
            n->b8 = 6;
            n->z = func_0012F9C0(n->l220, n->b8);
            break;
        default:
            break;
        }
        n->fl2[2] |= 32;
        func_0016B220(n);
        n->b1000 = 0;
        pf = parent->l16;
        n->b1001 = pf->b1000;
        return 1;
    }
    return 0;
}

/* the angle of a direction, in degrees, by its quarter */
float func_001427D0(float x, float y)
{
    int q;
    float r;

    q = 0;
    if (x < 0.0f && y >= 0.0f) {
        q = 1;
    } else if (x < 0.0f && y < 0.0f) {
        q = 2;
    } else if (x >= 0.0f && y < 0.0f) {
        q = 3;
    }
    switch (q) {
    case 0:
        r = atanf(njAbs(y) / njAbs(x)) * 57.2957916f;
        break;
    case 1:
        r = -(atanf(njAbs(y) / njAbs(x)) * 57.2957916f) + 180.0f;
        break;
    case 2:
        r = atanf(njAbs(y) / njAbs(x)) * 57.2957916f + 180.0f;
        break;
    case 3:
        r = -(atanf(njAbs(y) / njAbs(x)) * 57.2957916f) + 360.0f;
        break;
    }
    return r;
}

/* an angle as the one in its first quarter */
float func_001429E0(float a)
{
    int q;
    float r;

    q = 0;
    if (a <= 90.0f) {
        q = 0;
        r = a;
    } else if (a <= 180.0f) {
        q = 1;
        r = 180.0f - a;
    } else if (a <= 270.0f) {
        r = a - 180.0f;
        q = 2;
    } else if (a <= 320.0f) {
        q = 3;
        r = 360.0f - a;
    }
    return r;
}

/* its quarter */
int func_00142A70(float a)
{
    int q;

    q = 0;
    if (a <= 90.0f) {
        q = 0;
    } else if (a <= 180.0f) {
        q = 1;
    } else if (a <= 270.0f) {
        q = 2;
    } else if (a <= 320.0f) {
        q = 3;
    }
    return q;
}

/* an angle brought into 0-360 */
float func_00142AF0(float a)
{
    float r;

    r = a;
    if (a >= 360.0f) {
        r = a - (float)((int)(a / 360.0f) * 360);
    }
    if (a < 0.0f) {
        r = a - (float)((int)(a / 360.0f) * 360) + 360.0f;
    }
    return r;
}

float njSqrt(float f);

/* set something going toward its target */
int func_00142BB0(FTR *o, TASK *t)
{
    int unused;
    float speed;
    float v;
    float k;
    float dist;
    int fl;
    int l20;
    short tx;
    short ty;
    float dx;
    float dy;
    float vx;
    float vy;

    tx = o->tx;
    ty = o->ty;
    l20 = o->l104 << 1;
    speed = (float)(short)(l20 >> 16) + (float)(l20 & 0xFFFF) / 65536.0f;
    dx = (float)(tx - o->x);
    dy = (float)(ty - o->y);
    if (dx == 0.0f && dy == 0.0f) {
        o->vx = 0;
        o->vy = 0;
    } else {
        dist = sqrtf(dx * dx + dy * dy);
        if (dist) {
            fl = o->b140;
            if (dist <= speed) {
                speed = dist;
            }
            k = speed / dist;
            vx = dx * k / 2.0f;
            vy = dy * k / 2.0f;
            if (fl & 2) {
                v = vx;
            } else {
                v = -vx;
            }
            o->vx = func_001A0610(v);
            if (fl & 1) {
                v = vy;
            } else {
                v = -vy;
            }
            o->vy = func_001A0610(v);
        } else {
            o->vx = 0;
            o->vy = 0x10000;
        }
    }
    o->ang = func_001427D0(dx, dy);
    o->l32 = 0;
    o->l36 = 0;
    o->b48 = 0;
    o->b49 = 0;
    switch (o->b100) {
    case 0:
        break;
    case 1:
        o->vy = 0;
        break;
    case 2:
        o->vx = 0;
        break;
    }
    return 0;
}

float njCos(int a);
float njSin(int a);

/* turn something toward its target, no more than it may turn at once */
int func_00142D80(FTR *o, TASK *t)
{
    int unused;
    float speed;
    float v;
    int fl;
    short tx;
    short ty;
    float dx;
    float dy;
    int l36;
    float dist;
    float want;
    float d[2];
    float a16;
    float hi;
    float lo;
    int unused2;
    int q;

    q = 0;
    tx = o->tx;
    ty = o->ty;
    l36 = o->l104 << 1;
    speed = (float)(short)(l36 >> 16) + (float)(l36 & 0xFFFF) / 65536.0f;
    dx = (float)(tx - o->x);
    dy = (float)(ty - o->y);
    want = func_001427D0(dx, dy);
    d[0] = o->ang - want;
    d[1] = want - o->ang;
    hi = func_00142AF0(o->ang + o->turn2);
    if (want <= hi) {
        lo = func_00142AF0(o->ang + o->turn);
        if (want <= lo) {
            dist = sqrtf(dx * dx + dy * dy);
            if (dist) {
                fl = o->b140;
                if (dist <= speed) {
                    speed = dist;
                }
                if (fl & 2) {
                    v = dx / dist * speed / 2.0f;
                } else {
                    v = -(dx / dist * speed / 2.0f);
                }
                o->vx = func_001A0610(v);
                if (fl & 1) {
                    v = dy / dist * speed / 2.0f;
                } else {
                    v = -(dy / dist * speed / 2.0f);
                }
                o->vy = func_001A0610(v);
            } else {
                o->vx = 0;
                o->vy = 0x10000;
            }
            o->ang = func_001427D0(dx, dy);
        } else {
            a16 = func_001429E0(lo);
            q = func_00142A70(lo);
            dx = speed * njCos((int)a16);
            dy = speed * njSin((int)a16);
            switch (q) {
            case 0:
                break;
            case 1:
                dx = -dx;
                break;
            case 2:
                dx = -dx;
                dy = -dy;
                break;
            case 3:
                dy = -dy;
                break;
            }
            fl = o->b140;
            if (fl & 2) {
                v = dx;
            } else {
                v = -dx;
            }
            o->vx = func_001A0610(v);
            if (fl & 1) {
                v = dy;
            } else {
                v = -dy;
            }
            o->vy = func_001A0610(v);
            o->ang = lo;
        }
    }
    hi = func_00142AF0(o->ang - o->turn2);
    if (want >= hi) {
        lo = func_00142AF0(o->ang - o->turn);
        if (want >= lo) {
            dist = sqrtf(dx * dx + dy * dy);
            if (dist) {
                fl = o->b140;
                if (dist <= speed) {
                    speed = dist;
                }
                if (fl & 2) {
                    v = dx / dist * speed / 2.0f;
                } else {
                    v = -(dx / dist * speed / 2.0f);
                }
                o->vx = func_001A0610(v);
                if (fl & 1) {
                    v = dy / dist * speed / 2.0f;
                } else {
                    v = -(dy / dist * speed / 2.0f);
                }
                o->vy = func_001A0610(v);
            } else {
                o->vx = 0;
                o->vy = 0x10000;
            }
            o->ang = func_001427D0(dx, dy);
        } else {
            a16 = func_001429E0(lo);
            q = func_00142A70(lo);
            dx = speed * njCos((int)a16);
            dy = speed * njSin((int)a16);
            switch (q) {
            case 0:
                break;
            case 1:
                dx = -dx;
                break;
            case 2:
                dx = -dx;
                dy = -dy;
                break;
            case 3:
                dy = -dy;
                break;
            }
            fl = o->b140;
            if (fl & 2) {
                v = dx;
            } else {
                v = -dx;
            }
            o->vx = func_001A0610(v);
            if (fl & 1) {
                v = dy;
            } else {
                v = -dy;
            }
            o->vy = func_001A0610(v);
            o->ang = lo;
        }
    }
    o->l32 = 0;
    o->l36 = 0;
    o->b48 = 0;
    o->b49 = 0;
    switch (o->b100) {
    case 0:
        break;
    case 1:
        o->vy = 0;
        break;
    case 2:
        o->vx = 0;
        break;
    }
    return 0;
}
extern LIMITS D_0092F118;       /* the stage's limits for these */
TASK *func_00189F60_2(unsigned int fl);
extern int (*D_0035E030[])(FTR *o);

/* going down and within m of the bottom (of the stage or of the screen) */
int func_00143280(FTR *o, unsigned short stage, unsigned short m)
{
    if (o->vy < 0) {
        if (stage) {
            if (o->y >= D_0092F118.bottom - m) {
                return 1;
            }
        } else {
            if (o->y >= D_009BDB18.bottom - m) {
                return 1;
            }
        }
    }
    return 0;
}

/* within m of the edge behind it */
int func_001432F0(FTR *o, unsigned short stage, unsigned short m)
{
    if (o->b140 & 2) {
        if (stage) {
            if (o->x <= D_0092F118.left + m) {
                return 1;
            }
        } else {
            if (o->x <= D_009BDB18.left + m) {
                return 1;
            }
        }
    } else {
        if (stage) {
            if (o->x >= D_0092F118.right - m) {
                return 1;
            }
        } else {
            if (o->x >= D_009BDB18.right - m) {
                return 1;
            }
        }
    }
    return 0;
}

/* within m of the edge ahead */
int func_001433C0(FTR *o, unsigned short stage, unsigned short m)
{
    if (o->b140 & 2) {
        if (stage) {
            if (o->x >= D_0092F118.right - m) {
                return 1;
            }
        } else {
            if (o->x >= D_009BDB18.right - m) {
                return 1;
            }
        }
    } else {
        if (stage) {
            if (o->x <= D_0092F118.left + m) {
                return 1;
            }
        } else {
            if (o->x <= D_009BDB18.left + m) {
                return 1;
            }
        }
    }
    return 0;
}

/* going up and within m of the top */
int func_00143490(FTR *o, unsigned short stage, unsigned short m)
{
    if (o->vy > 0) {
        if (stage) {
            if (o->y <= D_0092F118.top + m) {
                return 1;
            }
        } else {
            if (o->y <= D_009BDB18.top + m) {
                return 1;
            }
        }
    }
    return 0;
}

/* the other fighter is between it and a point ahead */
int func_00143500(FTR *o, unsigned short *p)
{
    short w14;
    short d;
    TASK *t;
    FTR *other;
    short unused;
    short x;

    w14 = *p++;
    d = (float)*p++ * o->scale;
    t = func_00189F60_2(o->l220);
    other = t->l16;
    if (o->b140 & 2) {
        x = o->x + d;
    } else {
        x = o->x - d;
    }
    if (x < o->x) {
        if (x <= other->x && o->x >= other->x) {
            return 1;
        }
    } else {
        if (o->x <= other->x && x >= other->x) {
            return 1;
        }
    }
    return 0;
}

/* the other fighter is that far ahead (or, with a negative distance, that near) */
int func_00143740(FTR *o, unsigned short *p)
{
    short w54;
    short d;
    TASK *t;
    FTR *other;
    short dist;
    char unused[40];

    w54 = *p++;
    d = (float)*p++ * o->scale;
    t = func_00189F60_2(o->l220);
    other = t->l16;
    if (o->b140 & 2) {
        dist = other->x - o->x;
    } else {
        dist = o->x - other->x;
    }
    if (d < 0) {
        if (dist <= d) {
            return 1;
        }
    } else {
        if (dist >= d) {
            return 1;
        }
    }
    return 0;
}

/* ask for an action, or for the script to end */
int func_00143850(FTR *o, unsigned short act)
{
    if (act != 0xFFFF) {
        o->w242 = act;
    } else {
        o->in.b72 |= 4;
    }
    return 1;
}

int func_00143880(FTR *o, int n)
{
    int r;

    r = D_0035E030[n](o);
    return 1;
}

/* compare two numbers the way a script asks */
int func_001438C0(int a, int b, int op)
{
    switch (op) {
    case 0:
        if (a == b) {
            return 1;
        }
        break;
    case 1:
        if (a != b) {
            return 1;
        }
        break;
    case 2:
        if (a > b) {
            return 1;
        }
        break;
    case 3:
        if (a < b) {
            return 1;
        }
        break;
    case 4:
        if (a >= b) {
            return 1;
        }
        break;
    case 5:
        if (a <= b) {
            return 1;
        }
        break;
    case 6:
        return 1;
    default:
        break;
    }
    return 0;
}

void func_0015EF60(unsigned short n, MOTST *st);

/* ---- the script's commands: each gets where its arguments are, the thing and its task, and
 * says how many words it used (and, from 16 up, that the script stops here) ---- */

/* the action to take next */
int func_00143970(unsigned short *p, FTR *o, TASK *t)
{
    o->w242 = *p;
    return 1;
}

int func_00143980(unsigned short *p, FTR *o, TASK *t)
{
    MOTST *st;

    if (o->in.b72 & 2) {
        st = &o->mot;
        func_0015EF60(*p, st);
    }
    return 1;
}

/* make a helper */
int func_001439C0(unsigned short *p, FTR *o, TASK *t)
{
    short act;
    short front;
    unsigned short kind;
    short a;
    short b;
    short unused;

    if (o->in.b72 & 2) {
        a = (float)p[3] * o->scale;
        b = (float)p[4] * o->scale2;
        func_001422C0(p[0], p[1], p[2], a, b, o);
    }
    return 5;
}

/* make one that takes hits */
int func_00143AA0(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    unsigned short front;
    unsigned short kind;
    short a;
    short b;
    unsigned short c;

    if (o->in.b72 & 2) {
        act = *p++;
        front = *p++;
        kind = *p++;
        a = (float)*p++ * o->scale;
        b = (float)*p++ * o->scale2;
        c = *p++;
        func_00142520(act, front, kind, a, b, c, o);
    }
    return 6;
}

/* what the script waits for: which, and its number */
int func_00143B80(unsigned short *p, FTR *o, TASK *t)
{
    o->in.l32 |= 1;
    o->in.w36[0] = *p++;
    return 1;
}

int func_00143BA0(unsigned short *p, FTR *o, TASK *t)
{
    o->in.l32 |= 2;
    o->in.w36[1] = *p++;
    return 1;
}

int func_00143BC0(unsigned short *p, FTR *o, TASK *t)
{
    o->in.l32 |= 4;
    o->in.w36[2] = *p++;
    return 1;
}

int func_00143BE0(unsigned short *p, FTR *o, TASK *t)
{
    o->in.l32 |= 8;
    o->in.w36[3] = *p++;
    return 1;
}

int func_00143C00(unsigned short *p, FTR *o, TASK *t)
{
    return 0;
}

void func_0031F460(unsigned int port, unsigned char n);

int func_00143C10(unsigned short *p, FTR *o, TASK *t)
{
    short n;

    n = *p++;
    func_0031F460((o->l220 & 12) >> 2, n);
    return 1;
}

int func_00143C40(unsigned short *p, FTR *o, TASK *t)
{
    o->in.l32 |= 16;
    o->in.w36[4] = *p++;
    return 1;
}

extern unsigned int D_009BA208[];  /* debug switches: 0x800 draw what the scripts test */
void func_003046E0(float w, unsigned int col, int a, float *pts, float z, int n);

/* wait for the other fighter between here and a point ahead (the test is made elsewhere;
 * here only the debug drawing of the stretch) */
int func_00143C60(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    short d;
    TASK *tk;
    FTR *other;
    int unused;
    float pt[10];
    short x;

    o->in.l128[0] |= 1;
    o->in.l136[0] = p;
    act = *p++;
    d = (float)*p++ * o->scale;
    tk = func_00189F60_2(o->l220);
    other = tk->l16;
    if (o->b140 & 2) {
        x = o->x + d;
    } else {
        x = o->x - d;
    }
    if (D_009BA208[0] & 0x800) {
        pt[0] = (float)o->x;
        pt[2] = (float)o->x;
        pt[4] = (float)x;
        pt[6] = (float)x;
        pt[8] = (float)o->x;
        pt[1] = (float)D_0092F0FE.top;
        pt[3] = (float)D_0092F0FE.bottom;
        pt[5] = (float)D_0092F0FE.bottom;
        pt[7] = (float)D_0092F0FE.top;
        pt[9] = (float)D_0092F0FE.top;
        func_003046E0(1.0f, 0xFFFF00, 0, pt, o->z, 5);
    }
    return 2;
}

/* take an action once the other fighter is that far ahead */
int func_00143DE0(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    short d;
    TASK *tk;
    FTR *other;
    short dist;
    float pt[10];

    o->in.l128[0] |= 2;
    o->in.l136[1] = p;
    act = *p++;
    d = (float)*p++ * o->scale;
    tk = func_00189F60_2(o->l220);
    other = tk->l16;
    if (o->b140 & 2) {
        dist = other->x - o->x;
    } else {
        dist = o->x - other->x;
    }
    if (d < 0) {
        if (dist <= d) {
            func_00143850(o, act);
        }
    } else {
        if (dist >= d) {
            func_00143850(o, act);
        }
    }
    if (D_009BA208[0] & 0x800) {
        pt[0] = (float)o->x;
        pt[2] = (float)o->x;
        pt[4] = (float)o->x + (float)d * o->scale;
        pt[6] = (float)o->x + (float)d * o->scale;
        pt[8] = (float)o->x;
        pt[1] = (float)o->y;
        pt[3] = (float)o->y + (float)d * o->scale2;
        pt[5] = (float)o->y + (float)d * o->scale2;
        pt[7] = (float)o->y;
        pt[9] = (float)o->y;
        func_003046E0(1.0f, 0xFFFF00, 0, pt, o->z, 5);
    }
    return 2;
}

int func_00143FD0(unsigned short *p, FTR *o, TASK *t)
{
    o->in.w16[0] = 0;
    return 0;
}

FTR *func_0018A010(unsigned int fl);

/* put it at a place counted from its owner, the way the owner faces */
int func_00143FE0(unsigned short *p, FTR *o, TASK *t)
{
    short dx;
    short dy;
    FTR *own;

    dx = (float)*p++ * o->scale;
    dy = (float)*p++ * o->scale2;
    own = func_00142270(o);
    if (own->b140 & 2) {
        o->x = o->in.l0 + dx + own->x;
        o->l72 = 0;
    } else {
        o->x = own->x - (o->in.l0 + dx);
        o->l72 = 0;
    }
    if (own->b140 & 1) {
        o->y = o->in.l4 + dy + own->y;
        o->l76 = 0;
    } else {
        o->y = own->y - (o->in.l4 + dy);
        o->l76 = 0;
    }
    o->w60 = o->x;
    o->w62 = o->y;
    o->in.b72 |= 128;
    return 2;
}

/* the same from the other fighter */
int func_00144170(unsigned short *p, FTR *o, TASK *t)
{
    short dx;
    short dy;
    int unused;
    FTR *own;

    dx = (float)*p++ * o->scale;
    dy = (float)*p++ * o->scale2;
    own = func_0018A010(o->l220);
    if (own->b140 & 2) {
        o->x = o->in.l0 + dx + own->x;
        o->l72 = 0;
    } else {
        o->x = own->x - (o->in.l0 + dx);
        o->l72 = 0;
    }
    if (own->b140 & 1) {
        o->y = o->in.l4 + dy + own->y;
        o->l76 = 0;
    } else {
        o->y = own->y - (o->in.l4 + dy);
        o->l76 = 0;
    }
    o->w60 = o->x;
    o->w62 = o->y;
    o->in.b72 |= 128;
    return 2;
}

void func_00161F40(unsigned int fl, int a, int b, int c, int d, int e);
short func_001601A0(MOTST *st);

int func_00144300(unsigned short *p, FTR *o, TASK *t)
{
    if (o->in.b72 & 2) {
        o->in.b72 |= 64;
    }
    return 0;
}

int func_00144330(unsigned short *p, FTR *o, TASK *t)
{
    o->in.w62 = *p++;
    o->in.w62 |= 0xF000;
    return 1;
}

/* call one of the game's own routines, the first time through */
int func_00144350(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short n;

    if (o->in.b72 & 2) {
        n = *p++;
        func_00143880(o, n);
    }
    return 1;
}

/* the same every frame */
int func_00144390(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short n;

    n = *p++;
    func_00143880(o, n);
    return 1;
}

int func_001443C0(unsigned short *p, FTR *o, TASK *t)
{
    int a;
    int b;
    int c;
    int d;

    if (o->in.b72 & 2) {
        a = *p++;
        b = *p++;
        c = *p++;
        d = *p++;
        func_00161F40(o->l220, a, b, c, d, 0);
        o->fl2[0] |= 0x200;
    }
    return 4;
}

int func_00144420(unsigned short *p, FTR *o, TASK *t)
{
    o->fl2[0] &= ~0x200;
    return 0;
}

int func_00144440(unsigned short *p, FTR *o, TASK *t)
{
    o->w932 |= 16;
    return 0;
}

int func_00144460(unsigned short *p, FTR *o, TASK *t)
{
    o->w932 &= ~16;
    return 0;
}

int func_00144480(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short n;

    n = *p;
    if (n) {
        o->b1001 = 1 << (n - 1);
    } else {
        o->b1001 = 0;
    }
    return 1;
}

int func_001444B0(unsigned short *p, FTR *o, TASK *t)
{
    return 1;
}

/* take an action once its motion has reached a frame */
int func_001444C0(unsigned short *p, FTR *o, TASK *t)
{
    MOTST *st;
    unsigned short act;
    unsigned short n;

    act = *p++;
    n = *p++;
    if (n) {
        n--;
    }
    st = &o->mot;
    if (func_001601A0(st)) {
        if (n <= st->b19) {
            func_00143850(o, act);
        }
    }
    return 2;
}

/* take an action on a frame with one of these marks */
int func_00144550(unsigned short *p, FTR *o, TASK *t)
{
    MOTST *st;
    unsigned short act;
    unsigned short n;

    act = *p++;
    n = *p++;
    st = &o->mot;
    if (o->mot.b25 & n) {
        func_00143850(o, act);
    }
    return 2;
}

/* eight waits of one kind, each with its own slot: two numbers and a height */
int func_00144590(unsigned short *p, FTR *o, TASK *t)
{
    o->in.t[1].a = *p++;
    o->in.t[1].b = *p++;
    o->in.t[1].c = (float)*p++ * o->scale2;
    o->in.w124 |= 2;
    return 3;
}

int func_00144600(unsigned short *p, FTR *o, TASK *t)
{
    o->in.t[5].a = *p++;
    o->in.t[5].b = *p++;
    o->in.t[5].c = (float)*p++ * o->scale2;
    o->in.w124 |= 32;
    return 3;
}

int func_00144670(unsigned short *p, FTR *o, TASK *t)
{
    o->in.t[3].a = *p++;
    o->in.t[3].b = *p++;
    o->in.t[3].c = (float)*p++ * o->scale2;
    o->in.w124 |= 8;
    return 3;
}

int func_001446E0(unsigned short *p, FTR *o, TASK *t)
{
    o->in.t[7].a = *p++;
    o->in.t[7].b = *p++;
    o->in.t[7].c = (float)*p++ * o->scale2;
    o->in.w124 |= 128;
    return 3;
}

int func_00144750(unsigned short *p, FTR *o, TASK *t)
{
    o->in.t[2].a = *p++;
    o->in.t[2].b = *p++;
    o->in.t[2].c = (float)*p++ * o->scale2;
    o->in.w124 |= 4;
    return 3;
}

int func_001447C0(unsigned short *p, FTR *o, TASK *t)
{
    o->in.t[6].a = *p++;
    o->in.t[6].b = *p++;
    o->in.t[6].c = (float)*p++ * o->scale2;
    o->in.w124 |= 64;
    return 3;
}

int func_00144830(unsigned short *p, FTR *o, TASK *t)
{
    o->in.t[0].a = *p++;
    o->in.t[0].b = *p++;
    o->in.t[0].c = (float)*p++ * o->scale2;
    o->in.w124 |= 1;
    return 3;
}

int func_001448A0(unsigned short *p, FTR *o, TASK *t)
{
    o->in.t[4].a = *p++;
    o->in.t[4].b = *p++;
    o->in.t[4].c = (float)*p++ * o->scale2;
    o->in.w124 |= 16;
    return 3;
}

/* take an action once it has run that many frames */
int func_00144910(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    unsigned short n;

    act = *p++;
    n = *p++;
    if (o->in.w16[0] >= n) {
        func_00143850(o, act);
    }
    return 2;
}

/* take an action if its owner was hit */
int func_00144950(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    FTR *own;

    act = *p++;
    own = func_00142270(o);
    if (own->fl2[0] & 32) {
        func_00143850(o, act);
    }
    return 1;
}

/* take an action when two of its numbers compare as asked */
int func_001449B0(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    unsigned short w52;
    unsigned short opx;
    unsigned short opy;
    short dx;
    short dy;
    unsigned short rx;
    unsigned short ry;
    float pt[10];

    rx = 0;
    ry = 0;
    act = *p++;
    w52 = *p++;
    opx = *p++;
    dx = (float)*p++ * o->scale;
    opy = *p++;
    dy = (float)*p++ * o->scale2;
    rx = func_001438C0(o->in.w64, dx, opx);
    ry = func_001438C0(o->in.w66, dy, opy);
    if (rx && ry) {
        func_00143850(o, act);
    }
    if (D_009BA208[0] & 0x800) {
        pt[0] = (float)o->x;
        pt[2] = (float)o->x;
        pt[4] = (float)o->x + (float)dx * o->scale;
        pt[6] = (float)o->x + (float)dx * o->scale;
        pt[8] = (float)o->x;
        pt[1] = (float)o->y;
        pt[3] = (float)o->y + (float)dy * o->scale2;
        pt[5] = (float)o->y + (float)dy * o->scale2;
        pt[7] = (float)o->y;
        pt[9] = (float)o->y;
        func_003046E0(1.0f, 0xFFFF00, 0, pt, o->z, 5);
    }
    return 6;
}

/* take an action when it is out of the stage, or of the screen */
int func_00144BB0(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    unsigned short stage;
    unsigned int r;

    r = 0;
    act = *p++;
    stage = *p++;
    if (stage) {
        r = func_00142170(o);
        if (r) {
            func_00143850(o, act);
        }
    } else {
        r = func_001421F0(o);
        if (r) {
            func_00143850(o, act);
        }
    }
    return 2;
}

/* the script waits here until next frame */
int func_00144C30(unsigned short *p, FTR *o, TASK *t)
{
    o->in.l12 = p;
    if (o->in.b72 & 4) {
        func_00141C70(o);
    } else {
        o->in.b72 &= ~2;
    }
    return 16;
}

void func_0015EF80(FTR *o, TASK *t);
void func_001614A0(FTR *o, MOTST *st, unsigned char fl);
void func_00161A40(char *x);
void func_0015EE10(FTR *o);
void func_0015EEF0(FTR *o);
void func_00173920(FTR *o);
void func_00186E10(FTR *o);
void func_00193DE0(FTR *o);
void func_001897F0(FTR *o);
void func_00189A50(FTR *o);

/* a frame of something that runs a script: move it, play its motion, and unless it has
 * left, draw it and let it hit */
int func_00144C70(unsigned short *p, FTR *o, TASK *t)
{
    short dx;
    short dy;
    FTR *own;
    unsigned short w;

    if (o->l220 & 0x01402800) {
        own = func_00142270(o);
        if (own->fl[2] & 0x08000000) {
            o->mot.l8 |= 0x18000;
        } else {
            o->mot.l8 &= 0xFFFE7FFF;
        }
    }
    func_0015EF80(o, t);
    dx = o->x - o->in.w68;
    dy = o->y - o->in.w70;
    o->in.w64 += dx;
    o->in.w66 += dy;
    func_001614A0(o, &o->mot, o->b140);
    func_00161A40(&o->x1528[0]);
    if (o->l220 & 0x01E03C00) {
        o->in.w74 = func_00142040(o);
    } else {
        o->in.w74 = 0;
    }
    o->in.w62 &= 4095;
    w = o->in.w74 & ~o->in.w62;
    if (w) {
        if (o->w242 != 0xFFFF) {
            return 0;
        }
        return 32;
    } else {
        func_00142040(o);
        func_0015EE10(o);
        func_0015EEF0(o);
        func_00173920(o);
        func_00186E10(o);
        func_00193DE0(o);
        func_001897F0(o);
        func_00189A50(o);
        return 0;
    }
    return 0;
}

/* take an action when its speed passes a value: across down to it, up to it; then up and down */
int func_00144E10(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    int v;

    act = *p++;
    v = *p << 16;
    if (o->vx <= v) {
        func_00143850(o, act);
    }
    return 2;
}

int func_00144E50(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    int v;

    act = *p++;
    v = *p << 16;
    if (o->vx >= v) {
        func_00143850(o, act);
    }
    return 2;
}

int func_00144E90(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    int v;

    act = *p++;
    v = *p << 16;
    if (o->vy <= v) {
        func_00143850(o, act);
    }
    return 2;
}

int func_00144ED0(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    int v;

    act = *p++;
    v = *p << 16;
    if (o->vy >= v) {
        func_00143850(o, act);
    }
    return 2;
}

/* one of four actions, each with its chance out of 256 */
int func_00144F10(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short no[4];
    short w[4];
    unsigned short v;
    unsigned short r;
    unsigned short i;

    no[0] = *p++;
    no[1] = *p++;
    no[2] = *p++;
    no[3] = *p++;
    v = *p++;
    w[0] = (unsigned char)(v >> 8);
    w[1] = (unsigned char)v;
    v = *p++;
    w[2] = (unsigned char)(v >> 8);
    w[3] = (unsigned char)v;
    r = njRandom() * 256.0f;
    v = 0;
    for (i = 0; i < 4; i++) {
        v += w[i];
        if (r <= v) {
            break;
        }
    }
    v = i & 3;
    o->w242 = no[v];
    return 6;
}

FTR *func_00162FC0(unsigned int fl, unsigned char n);
void func_001847B0(FTR *o, unsigned int v);

/* give an action to one of its owner's other helpers */
int func_00145040(unsigned short *p, FTR *o, TASK *t)
{
    short n;
    unsigned short act;
    FTR *q;

    if (o->in.b72 & 2) {
        n = *p++;
        act = *p++;
        q = func_00162FC0(o->l220, n);
        q->w242 = act;
    }
    return 2;
}

int func_00145090(unsigned short *p, FTR *o, TASK *t)
{
    if (o->l220 & 0x01E73C00) {
        return 32;
    }
    return 0;
}

int func_001450C0(unsigned short *p, FTR *o, TASK *t)
{
    FTR *own;

    if (o->l220 & 0x01E03C00) {
        own = func_00142270(o);
        own->b247 = *p++;
        own->fl2[0] |= 64;
    } else {
        o->b247 = *p++;
        o->fl2[0] |= 64;
    }
    return 1;
}

int func_00145130(unsigned short *p, FTR *o, TASK *t)
{
    FTR *own;
    FTR *who;
    unsigned int v;
    unsigned short k;

    v = *p++;
    v |= *p++ << 16;
    k = *p++;
    if (o->in.b72 & 2) {
        who = o;
        switch (k) {
        case 0:
            who = o;
            break;
        case 1:
            who = func_0018A010(o->l220);
            break;
        }
        if (o->l220 & 0x01E03C00) {
            own = func_00142270(who);
            func_001847B0(own, v);
        } else {
            func_001847B0(who, v);
        }
    }
    return 3;
}

/* put it at a height counted from the bottom of the stage, or of the screen */
int func_001451F0(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short y;
    unsigned short stage;
    int l0;

    stage = *p++;
    y = *p++ * o->scale2;
    if (stage) {
        o->y = D_0092F118.bottom + y;
    } else {
        o->y = D_009BDB18.bottom + y;
    }
    o->l76 = 0;
    return 2;
}

/* its four numbers: set, add, take away, and take an action on a comparison */
int func_001452B0(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short i;
    short v;

    i = *p++;
    v = *p++;
    o->in.w22[i] = v;
    return 2;
}

int func_001452D0(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short i;
    unsigned short v;

    i = *p++;
    v = *p++;
    o->in.w22[i] = o->in.w22[i] + v;
    return 2;
}

int func_00145300(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short i;
    short v;

    i = *p++;
    v = *p++;
    o->in.w22[i] -= v;
    return 2;
}

int func_00145330(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short no;
    unsigned short i;
    unsigned short a;
    unsigned short b;
    unsigned short r;

    r = 0;
    no = *p++;
    i = *p++;
    a = *p++;
    b = *p++;
    if (r = func_001438C0(o->in.w22[i], a, b)) {
        func_00143850(o, no);
    }
    return 4;
}

/* take an action on a mark of its owner's motion */
int func_001453A0(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    FTR *own;

    act = *p++;
    own = func_00142270(o);
    if (own->mot.l8 & 16) {
        func_00143850(o, act);
    }
    return 1;
}

int func_00145400(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    FTR *own;

    act = *p++;
    own = func_00142270(o);
    if (own->mot.l8 & 32) {
        func_00143850(o, act);
    }
    return 1;
}

/* the same on its owner's numbers */
int func_00145460(unsigned short *p, FTR *o, TASK *t)
{
    FTR *own;
    unsigned short i;
    unsigned short v;

    i = *p++;
    v = *p++;
    own = func_00142270(o);
    own->in.w22[i] = v;
    return 2;
}

int func_001454B0(unsigned short *p, FTR *o, TASK *t)
{
    FTR *own;
    unsigned short i;
    unsigned short v;

    i = *p++;
    v = *p++;
    own = func_00142270(o);
    own->in.w22[i] += v;
    return 2;
}

int func_00145500(unsigned short *p, FTR *o, TASK *t)
{
    FTR *own;
    unsigned short i;
    unsigned short v;

    i = *p++;
    v = *p++;
    own = func_00142270(o);
    own->in.w22[i] -= v;
    return 2;
}

int func_00145550(unsigned short *p, FTR *o, TASK *t)
{
    FTR *own;
    unsigned short no;
    unsigned short i;
    unsigned short a;
    unsigned short b;
    unsigned short r;

    r = 0;
    no = *p++;
    i = *p++;
    a = *p++;
    b = *p++;
    own = func_00142270(o);
    if (r = func_001438C0(own->in.w22[i], a, b)) {
        func_00143850(o, no);
    }
    return 4;
}

void func_0018B580(FTR *o);

/* put it at a place: from the corner of the stage or of the screen, from where it is, and
 * both again the way it faces */
int func_001455E0(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short stage;
    unsigned short k;
    short dx;
    short dy;

    stage = *p++;
    k = *p++;
    dx = *p++ * 2;
    dy = *p++ * 2;
    if (o->in.b72 & 2) {
        switch (k) {
        case 0:
            if (stage) {
                o->x = D_0092F118.left + dx;
                o->y = D_0092F118.bottom - dy;
                o->l72 = 0;
                o->l76 = 0;
            } else {
                o->x = D_009BDB18.left + dx;
                o->y = D_009BDB18.bottom - dy;
                o->l72 = 0;
                o->l76 = 0;
            }
            break;
        case 1:
            o->x += dx;
            o->y -= dy;
            break;
        case 2:
            if (stage) {
                if (o->b140 & 2) {
                    o->x = D_0092F118.left + dx;
                } else {
                    o->x = D_0092F118.right - dx;
                }
                if (o->b140 & 1) {
                    o->y = D_0092F118.top + dy;
                } else {
                    o->y = D_0092F118.bottom - dy;
                }
                o->l72 = 0;
                o->l76 = 0;
            } else {
                if (o->b140 & 2) {
                    o->x = D_009BDB18.left + dx;
                } else {
                    o->x = D_009BDB18.right - dx;
                }
                if (o->b140 & 1) {
                    o->y = D_009BDB18.top + dy;
                } else {
                    o->y = D_009BDB18.bottom - dy;
                }
                o->l72 = 0;
                o->l76 = 0;
            }
            break;
        case 3:
            if (o->b140 & 2) {
                o->x += dx;
            } else {
                o->x -= dx;
            }
            if (o->b140 & 1) {
                o->y += dy;
            } else {
                o->y -= dy;
            }
            break;
        }
    }
    return 4;
}

int func_00145860(unsigned short *p, FTR *o, TASK *t)
{
    if (o->in.b72 & 2) {
        func_0018B580(o);
    }
    return 0;
}

/* take an action on a frame of its owner's motion with one of these marks */
int func_00145890(unsigned short *p, FTR *o, TASK *t)
{
    FTR *own;
    int unused;
    unsigned short act;
    unsigned short n;

    act = *p++;
    n = *p++;
    own = func_00142270(o);
    if (own->mot.b25 & n) {
        func_00143850(o, act);
    }
    return 2;
}

/* put it where its owner or the other fighter is, across and up, each its own way */
int func_00145900(unsigned short *p, FTR *o, TASK *t)
{
    short w34;
    short w32;
    int unused;
    short kx;
    short ky;
    short d;
    short mid;
    short midy;
    short unused2;
    int unused3;
    int unused4;
    FTR *own;
    FTR *other;

    w34 = *p++;
    w32 = *p++;
    kx = *p++;
    ky = *p++;
    if (o->in.b72 & 2) {
        switch (kx) {
        case 0:
            break;
        case 1:
            own = func_00142270(o);
            o->x = own->x;
            o->l72 = 0;
            break;
        case 2:
            other = func_0018A010(o->l220);
            o->x = other->x;
            o->l72 = 0;
            break;
        case 3:
            own = func_00142270(o);
            if (o->b140 & 2) {
                o->x += -own->y + 672;
            } else {
                o->x -= -own->y + 672;
            }
            o->l72 = 0;
            break;
        case 4:
            mid = (D_0092F118.right - D_0092F118.left) / 2;
            d = mid - o->x;
            o->x = mid + d;
            o->l72 = 0;
            break;
        }
        switch (ky) {
        case 0:
            break;
        case 1:
            own = func_00142270(o);
            o->y = own->y;
            o->l76 = 0;
            break;
        case 2:
            other = func_0018A010(o->l220);
            o->y = other->y;
            o->l76 = 0;
            break;
        case 3:
            own = func_00142270(o);
            if (own->b140 & 2) {
                o->y += own->x - D_009BDB30_2;
            } else {
                o->y += D_009BDB32 - own->x;
            }
            o->l76 = 0;
            break;
        case 4:
            midy = (D_0092F118.bottom - D_0092F118.top) / 2;
            d = midy - o->y;
            o->y = midy + d;
            o->l76 = 0;
            break;
        }
    }
    return 4;
}

/* end the script */
int func_00145B90(unsigned short *p, FTR *o, TASK *t)
{
    o->in.b72 |= 4;
    return 0;
}

/* how it moves toward its target: its speed; with how it speeds up; with a limit */
int func_00145BB0(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short a;
    unsigned short b;

    if (o->in.b72 & 2) {
        a = *p++;
        b = *p++;
        o->b100 = a;
        o->b101 = 0;
        o->l104 = b << 8;
        o->l108 = 0;
        o->l116 = 0;
        o->b112 = 0;
        o->turn = 0.0f;
        o->turn2 = 0.0f;
        o->w132 = 0;
        o->w134 = 0;
        if (o->b140 & 2) {
            o->ang = 0.0f;
        } else {
            o->ang = 180.0f;
        }
    }
    return 2;
}

int func_00145C20(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short a;
    short unused;
    unsigned short c;
    unsigned short b;

    if (o->in.b72 & 2) {
        a = *p++;
        b = *p++;
        c = *p++;
        o->b100 = a;
        o->b101 = 0;
        o->l104 = b << 8;
        o->l108 = c << 4;
        o->l116 = 0;
        o->b112 = 0;
        o->turn = 0.0f;
        o->turn2 = 0.0f;
        o->w132 = 0;
        o->w134 = 0;
        if (o->b140 & 2) {
            o->ang = 0.0f;
        } else {
            o->ang = 180.0f;
        }
    }
    return 3;
}

int func_00145CA0(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short a;
    short unused;
    unsigned short c;
    unsigned short b;

    if (o->in.b72 & 2) {
        a = *p++;
        b = *p++;
        c = *p++;
        o->b100 = a;
        o->b101 = 0;
        o->l104 = b << 8;
        o->l108 = 0;
        o->l116 = c << 1;
        o->b112 = 1;
        o->turn = 0.0f;
        o->turn2 = 0.0f;
        o->w132 = 0;
        o->w134 = 0;
        if (o->b140 & 2) {
            o->ang = 0.0f;
        } else {
            o->ang = 180.0f;
        }
    }
    return 3;
}

/* where it heads and how far it may turn */
int func_00145D20(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short a;

    a = *p++;
    if (o->b140 & 2) {
        o->ang = (float)a;
    } else if (a > 180) {
        o->ang = (float)(360 - a % 180);
    } else {
        o->ang = (float)(180 - a % 180);
    }
    o->turn = (float)*p++;
    o->turn2 = (float)*p++;
    return 3;
}

int func_00145E30(unsigned short *p, FTR *o, TASK *t)
{
    o->w132 = *p++;
    o->w134 = *p++;
    return 2;
}

/* go toward a point counted from its owner, or from the other fighter; then the same
 * turning toward it */
int func_00145E50(unsigned short *p, FTR *o, TASK *t)
{
    FTR *who;
    int unused1[4];
    int fl;
    int unused2;
    short x;
    short y;
    int unused3[2];

    who = func_00142270(o);
    fl = who->b140;
    x = who->x;
    y = who->y;
    if (fl & 2) {
        x += (float)o->w132 * o->scale;
    } else {
        x -= (float)o->w132 * o->scale;
    }
    if (fl & 1) {
        y += (float)o->w134 * o->scale2;
    } else {
        y -= (float)o->w134 * o->scale2;
    }
    o->tx = x;
    o->ty = y;
    func_00142BB0(o, t);
    return 0;
}

int func_00145FC0(unsigned short *p, FTR *o, TASK *t)
{
    FTR *who;
    int unused1[3];
    int fl;
    int unused2;
    short x;
    short y;
    int unused3[2];

    who = func_0018A010(o->l220);
    fl = who->b140;
    x = who->x;
    y = who->y;
    if (fl & 2) {
        x += (float)o->w132 * o->scale;
    } else {
        x -= (float)o->w132 * o->scale;
    }
    if (fl & 1) {
        y += (float)o->w134 * o->scale2;
    } else {
        y -= (float)o->w134 * o->scale2;
    }
    o->tx = x;
    o->ty = y;
    func_00142BB0(o, t);
    return 0;
}

int func_00146130(unsigned short *p, FTR *o, TASK *t)
{
    FTR *who;
    int unused1[5];
    int fl;
    short x;
    short y;
    int unused3[4];

    who = func_00142270(o);
    fl = who->b140;
    x = who->x;
    y = who->y;
    if (fl & 2) {
        x += (float)o->w132 * o->scale;
    } else {
        x -= (float)o->w132 * o->scale;
    }
    if (fl & 1) {
        y += (float)o->w134 * o->scale2;
    } else {
        y -= (float)o->w134 * o->scale2;
    }
    o->tx = x;
    o->ty = y;
    func_00142D80(o, t);
    return 0;
}

int func_001462A0(unsigned short *p, FTR *o, TASK *t)
{
    FTR *who;
    int unused1[5];
    int fl;
    short x;
    short y;
    int unused3[4];

    who = func_0018A010(o->l220);
    fl = who->b140;
    x = who->x;
    y = who->y;
    if (fl & 2) {
        x += (float)o->w132 * o->scale;
    } else {
        x -= (float)o->w132 * o->scale;
    }
    if (fl & 1) {
        y += (float)o->w134 * o->scale2;
    } else {
        y -= (float)o->w134 * o->scale2;
    }
    o->tx = x;
    o->ty = y;
    func_00142D80(o, t);
    return 0;
}

void func_001645E0(unsigned int fl, int n, unsigned int fl2);

int func_00146410(unsigned short *p, FTR *o, TASK *t)
{
    short n;

    n = *p++;
    o->b927 |= (unsigned char)n;
    return 1;
}

int func_00146430(unsigned char *p, FTR *o, TASK *t)
{
    short n;

    n = *p++;
    o->b927 &= ~n;
    return 1;
}

/* take an action if it was made with a number that small */
int func_00146450(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    unsigned short n;

    act = *p++;
    n = *p++;
    if (o->b1520 <= n) {
        func_00143850(o, act);
    }
    return 2;
}

/* change sides: it is now the other player's */
int func_00146490(unsigned short *p, FTR *o, TASK *t)
{
    TASK *tk;
    FTR *other;
    int unused[4];

    tk = func_00189F60_2(o->l220);
    other = tk->l16;
    if (o->l220 & 0x600C00) {
        func_001645E0(o->l220, o->b1508, other->l220);
    } else {
        o->l220 = (o->l220 & ~12) | (other->l220 & 12);
    }
    return 0;
}

/* take an action when its owner's body is within a box around a point ahead (or is not) */
int func_00146500(unsigned short *p, FTR *o, TASK *t)
{
    int unused;
    FTR *own;
    short cx;
    short cy;
    short ox;
    short oy;
    float pt[10];
    short r;
    unsigned short act;
    short dx;
    short dy;
    short ddx;
    short ddy;
    short w;
    short h;
    short ow;
    short oh;
    short k;
    short unused2;

    r = 0;
    act = *p++;
    dx = (float)*p++ * o->scale;
    dy = (float)*p++ * o->scale;
    w = (float)*p++ * o->scale;
    h = (float)*p++ * o->scale2;
    k = *p++;
    own = func_00142270(o);
    ow = (float)own->b855 * own->scale;
    oh = (float)own->b856 * own->scale2;
    if (o->b140 & 2) {
        cx = (float)o->x + (float)dx * o->scale;
    } else {
        cx = (float)o->x - (float)dx * o->scale;
    }
    if (o->b140 & 1) {
        cy = (float)o->y + (float)dy * o->scale2;
    } else {
        cy = (float)o->y - (float)dy * o->scale2;
    }
    if (own->b140 & 2) {
        ox = (float)own->x + (float)own->w848 * own->scale;
    } else {
        ox = (float)own->x - (float)own->w848 * own->scale;
    }
    if (own->b140 & 1) {
        oy = (float)own->y + (float)own->w850 * own->scale2;
    } else {
        oy = (float)own->y - (float)own->w850 * own->scale2;
    }
    ddx = njAbs(ox - cx);
    ddy = njAbs(oy - cy);
    if (ddx <= ow + w && ddy <= oh + h) {
        r = 1;
    }
    if (k == 0 && r == 1) {
        func_00143850(o, act);
    } else if (k == 1 && r == 0) {
        func_00143850(o, act);
    }
    if (D_009BA208[0] & 0x800) {
        pt[0] = (float)(cx - w);
        pt[2] = (float)(cx - w);
        pt[4] = (float)(cx + w);
        pt[6] = (float)(cx + w);
        pt[8] = (float)(cx - w);
        pt[1] = (float)(cy - h);
        pt[3] = (float)(cy + h);
        pt[5] = (float)(cy + h);
        pt[7] = (float)(cy - h);
        pt[9] = (float)(cy - h);
        func_003046E0(1.0f, 0xFFFF00, 0, pt, o->z, 5);
    }
    return 6;
}

/* the same with the other fighter's body */
int func_00146B50(unsigned short *p, FTR *o, TASK *t)
{
    TASK *tk;
    FTR *other;
    short cx;
    short cy;
    float pt[10];
    short r;
    unsigned short act;
    short dx;
    short dy;
    short ddx;
    short ddy;
    short w;
    short h;
    short ow;
    short oh;
    short k;
    short unused2;

    r = 0;
    act = *p++;
    dx = (float)*p++ * o->scale;
    dy = (float)*p++ * o->scale;
    w = (float)*p++ * o->scale;
    h = (float)*p++ * o->scale;
    k = *p++;
    tk = func_00189F60_2(o->l220);
    other = tk->l16;
    ow = (float)other->b855 * other->scale;
    oh = (float)other->b856 * other->scale2;
    if (o->b140 & 2) {
        cx = o->x + dx;
    } else {
        cx = o->x - dx;
    }
    if (o->b140 & 1) {
        cy = o->y + dy;
    } else {
        cy = o->y - dy;
    }
    ddx = njAbs(other->x - cx);
    ddy = njAbs(other->y - cy);
    if (ddx <= ow + w && ddy <= oh + h) {
        r = 1;
    }
    if (k == 0 && r == 1) {
        func_00143850(o, act);
    } else if (k == 1 && r == 0) {
        func_00143850(o, act);
    }
    if (D_009BA208[0] & 0x800) {
        pt[0] = (float)(cx - w);
        pt[2] = (float)(cx - w);
        pt[4] = (float)(cx + w);
        pt[6] = (float)(cx + w);
        pt[8] = (float)(cx - w);
        pt[1] = (float)(cy - h);
        pt[3] = (float)(cy + h);
        pt[5] = (float)(cy + h);
        pt[7] = (float)(cy - h);
        pt[9] = (float)(cy - h);
        func_003046E0(1.0f, 0xFFFF00, 0, pt, o->z, 5);
    }
    return 6;
}

int func_00146FE0(unsigned short *p, FTR *o, TASK *t)
{
    o->in.l32 |= 32;
    o->in.w36[5] = *p++;
    return 1;
}

int func_00147000(unsigned short *p, FTR *o, TASK *t)
{
    o->in.l32 |= 64;
    o->in.w36[6] = *p++;
    return 1;
}

int func_00147020(unsigned short *p, FTR *o, TASK *t)
{
    o->in.l32 |= 128;
    o->in.w36[7] = *p++;
    return 1;
}

/* take an action when its owner is between it and a point ahead */
int func_00147040(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    short d;
    FTR *own;
    int unused;
    float pt[10];
    short x;

    act = *p++;
    d = (float)*p++ * o->scale;
    own = func_00142270(o);
    if (o->b140 & 2) {
        x = o->x + d;
    } else {
        x = o->x - d;
    }
    if (x < o->x) {
        if (x <= own->x && o->x >= own->x) {
            func_00143850(o, act);
        }
    } else {
        if (o->x <= own->x && x >= own->x) {
            func_00143850(o, act);
        }
    }
    if (D_009BA208[0] & 0x800) {
        pt[0] = (float)o->x;
        pt[2] = (float)o->x;
        pt[4] = (float)x;
        pt[6] = (float)x;
        pt[8] = (float)o->x;
        pt[1] = (float)D_0092F0FE.top;
        pt[3] = (float)D_0092F0FE.bottom;
        pt[5] = (float)D_0092F0FE.bottom;
        pt[7] = (float)D_0092F0FE.top;
        pt[9] = (float)D_0092F0FE.top;
        func_003046E0(1.0f, 0xFFFF00, 0, pt, o->z, 5);
    }
    return 2;
}

/* take an action when its owner is that far ahead (or, with a negative distance, that near) */
int func_00147220(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    short d;
    FTR *own;
    short dist;
    float pt[10];

    act = *p++;
    d = (float)*p++ * o->scale;
    own = func_00142270(o);
    if (o->b140 & 2) {
        dist = own->x - o->x;
    } else {
        dist = o->x - own->x;
    }
    if (d < 0) {
        if (dist <= d) {
            func_00143850(o, act);
        }
    } else {
        if (dist >= d) {
            func_00143850(o, act);
        }
    }
    if (D_009BA208[0] & 0x800) {
        pt[0] = (float)o->x;
        pt[2] = (float)o->x;
        pt[4] = (float)(o->x + d);
        pt[6] = (float)(o->x + d);
        pt[8] = (float)o->x;
        pt[1] = (float)o->y;
        pt[3] = (float)(o->y + d);
        pt[5] = (float)(o->y + d);
        pt[7] = (float)o->y;
        pt[9] = (float)o->y;
        func_003046E0(1.0f, 0xFFFF00, 0, pt, o->z, 5);
    }
    return 2;
}

/* what its player's side keeps (the gauges and the like) */
typedef struct {
    char unk0[30];
    unsigned short w30;
    unsigned short w32;
    unsigned short w34;
} SIDE;
SIDE *func_00189EC0(unsigned int fl);

int func_001473E0(unsigned short *p, FTR *o, TASK *t)
{
    SIDE *s;

    s = func_00189EC0(o->l220);
    s->w32 |= *p++;
    return 1;
}

int func_00147420(unsigned short *p, FTR *o, TASK *t)
{
    SIDE *s;

    s = func_00189EC0(o->l220);
    s->w34 |= *p++;
    return 1;
}

int func_00147460(unsigned short *p, FTR *o, TASK *t)
{
    SIDE *s;
    unsigned short act;
    unsigned short n;

    act = *p++;
    n = *p++;
    s = func_00189EC0(o->l220);
    if (s->w30 & n) {
        func_00143850(o, act);
    }
    return 2;
}

int func_001474D0(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short n;

    if (o->in.b72 & 2) {
        n = *p++;
        func_00143880(o, n);
    }
    return 1;
}

int func_00147510(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short n;

    n = *p++;
    func_00143880(o, n);
    return 1;
}

/* go on here next frame, or start again from the top */
int func_00147540(unsigned short *p, FTR *o, TASK *t)
{
    if (o->in.b72 & 4) {
        o->in.l8 = p;
        o->in.b72 &= ~4;
        o->in.b72 |= 2;
    } else {
        o->in.b72 &= ~2;
    }
    return 16;
}

int func_00147580(unsigned short *p, FTR *o, TASK *t)
{
    o->in.w64 = 0;
    o->in.w66 = 0;
    o->in.w68 = 0;
    o->in.w70 = 0;
    return 0;
}

int func_001475A0(unsigned short *p, FTR *o, TASK *t)
{
    o->fl[1] &= ~1;
    return 0;
}

/* take an action when a number of its player's fighter compares as asked */
int func_001475C0(unsigned short *p, FTR *o, TASK *t)
{
    int port;
    int ch;
    unsigned short r;
    unsigned short act;
    short a;
    unsigned short b;

    r = 0;
    port = (o->l220 & 12) >> 2;
    ch = (o->l220 & 48) >> 4;
    act = *p++;
    a = *p++;
    b = *p++;
    if (r = func_001438C0(teams[port].c[ch].w8, a, b)) {
        func_00143850(o, act);
    }
    return 3;
}

int func_00147660(unsigned short *p, FTR *o, TASK *t)
{
    o->mot.l8 |= 0x80000;
    return 0;
}

int func_00147680(unsigned short *p, FTR *o, TASK *t)
{
    o->mot.l8 &= ~0x80000;
    return 0;
}

void func_00162030(unsigned int fl);

int func_001476A0(unsigned short *p, FTR *o, TASK *t)
{
    func_00162030(o->l220);
    return 0;
}

int func_001476C0(unsigned short *p, FTR *o, TASK *t)
{
    D_00415CC8.x = ((short *)p)[0];
    D_00415CC8.y = ((short *)p)[1];
    p += 2;
    D_00415CC8.w4 = *p++;
    D_00415CC8.w6 = *p++;
    D_00415CC8.b8 = *(unsigned short *)p++;
    return 5;
}

#ifdef NON_MATCHING
/* 0x147710, not matching yet */
int func_00147710(unsigned short *p, FTR *o, TASK *t)
{
    D_00415CC8.x = *p++;
    D_00415CC8.y = *p++;
    D_00415CC8.w4 = *p++;
    D_00415CC8.w6 = *p++;
    D_00415CC8.b8 = *(char *)p++;
    return 5;
}
#endif

/* make one of two helpers, at random, somewhere at random in the area set above */
int func_00147760(unsigned short *p, FTR *o, TASK *t)
{
    int i;
    int dx;
    int dy;
    unsigned short no[2];
    unsigned short a[2];
    unsigned short kind[2];
    short x;
    short y;

    if (o->in.b72 & 2) {
        no[0] = *p++;
        a[0] = *p++;
        kind[0] = *p++;
        no[1] = *p++;
        a[1] = *p++;
        kind[1] = *p++;
        i = njRandom() * 2.0f;
        dx = (int)(njRandom() * D_00415CC8.w4 * 2.0f) - D_00415CC8.w4;
        dy = (int)(njRandom() * D_00415CC8.w6 * 2.0f) - D_00415CC8.w6;
        x = D_00415CC8.x + dx;
        y = D_00415CC8.y + dy;
        func_001422C0(no[i], a[i], kind[i], x, y, o);
    }
    return 6;
}

/* the same for helpers that take hits */
int func_001478F0(unsigned short *p, FTR *o, TASK *t)
{
    int i;
    int dx;
    int dy;
    unsigned short no[2];
    unsigned short a[2];
    unsigned short kind[2];
    unsigned short c[2];
    short x;
    short y;

    if (o->in.b72 & 2) {
        no[0] = *p++;
        a[0] = *p++;
        kind[0] = *p++;
        c[0] = *p++;
        no[1] = *p++;
        a[1] = *p++;
        kind[1] = *p++;
        c[1] = *p++;
        i = njRandom() * 2.0f;
        dx = (int)(njRandom() * D_00415CC8.w4 * 2.0f) - D_00415CC8.w4;
        dy = (int)(njRandom() * D_00415CC8.w6 * 2.0f) - D_00415CC8.w6;
        x = D_00415CC8.x + dx;
        y = D_00415CC8.y + dy;
        func_00142520(no[i], a[i], kind[i], x, y, c[i], o);
    }
    return 8;
}

int func_0018A520(unsigned char port);
unsigned char func_00189E50(unsigned int fl);

/* take an action when a number of its player (or of the other player) compares as asked */
int func_00147AA0(unsigned short *p, FTR *o, TASK *t)
{
    int port;
    unsigned short act;
    unsigned short a;
    unsigned short b;
    int v;
    unsigned short r;

    r = 0;
    port = (o->l220 & 12) >> 2;
    v = func_0018A520(port);
    act = *p++;
    a = *p++;
    b = *p++;
    if (r = func_001438C0(v, a, b)) {
        func_00143850(o, act);
    }
    return 3;
}

int func_00147B20(unsigned short *p, FTR *o, TASK *t)
{
    int port;
    unsigned short act;
    unsigned short a;
    unsigned short b;
    int v;
    unsigned short r;

    r = 0;
    port = func_00189E50(o->l220);
    v = func_0018A520(port);
    act = *p++;
    a = *p++;
    b = *p++;
    if (r = func_001438C0(v, a, b)) {
        func_00143850(o, act);
    }
    return 3;
}

unsigned char func_00164B90(int id, short b, unsigned short c);
void func_00173260(int port, unsigned short n);
void func_001732C0(int port, int n);
char func_0018B570(FTR *o);
short func_0018A250(unsigned char port);

int func_00147BA0(unsigned short *p, FTR *o, TASK *t)
{
    D_009BDB28.a = (short)*p++ << 1;
    D_009BDB28.b = (short)*p++ << 1;
    return 2;
}

/* take an action on a flag of its player's record; set it */
int func_00147BD0(unsigned short *p, FTR *o, TASK *t)
{
    int port;
    unsigned short act;

    act = *p++;
    port = (o->l220 & 12) >> 2;
    if (teams[port].w18 & 1) {
        func_00143850(o, act);
    }
    return 1;
}

int func_00147C40(unsigned short *p, FTR *o, TASK *t)
{
    int port;

    port = (o->l220 & 12) >> 2;
    teams[port].w18 |= 2;
    return 0;
}

/* one of three actions for its owner by what the owner is doing (in the air, crouching,
 * standing), if the owner is in one of the states asked for */
int func_00147C80(unsigned short *p, FTR *o, TASK *t)
{
    short unused;
    FTR *own;
    unsigned short mask;
    unsigned char k;
    unsigned char hit;
    unsigned char all;
    unsigned short got;
    unsigned short act2;
    unsigned short act1;
    unsigned short act0;

    hit = 0;
    all = 0;
    got = 0;
    act0 = *p++;
    act1 = *p++;
    act2 = *p++;
    mask = *p++;
    own = func_00142270(o);
    if (mask == 0 || mask == 1) {
        hit = 1;
    } else {
        if (mask & 1) {
            all = 1;
        }
        if ((mask & 2)) {
            if (!(own->fl[2] & 1)) {
                k = func_00164B90((unsigned short)own->w234, own->b247, own->w236);
                if (k == 0) {
                    got |= 2;
                }
            }
        }
        if ((mask & 4)) {
            if ((own->fl[2] & 1)) {
                got |= 4;
                hit = 1;
            }
        }
        if ((mask & 8)) {
            if (!(own->fl[2] & 1)) {
                k = func_00164B90((unsigned short)own->w234, own->b247, own->w236);
                if (k == 80) {
                    got |= 8;
                }
            }
        }
        if ((mask & 16) && !(own->fl[2] & 1)) {
            k = func_00164B90((unsigned short)own->w234, own->b247, own->w236);
            if (k == 48) {
                got |= 16;
            }
        }
        if ((mask & 32) && !(own->fl[2] & 1)) {
            k = func_00164B90((unsigned short)own->w234, own->b247, own->w236);
            if (k == 64) {
                got |= 32;
            }
        }
        if (all) {
            got |= 1;
            if (got == mask) {
                hit = 1;
            }
        } else if (got & mask) {
            hit = 1;
        }
    }
    if (hit) {
        if (own->fl[1] & 0x2000) {
            func_00143850(own, act2);
        } else if (own->fl[0] & 8) {
            func_00143850(own, act1);
        } else {
            func_00143850(own, act0);
        }
    }
    return 4;
}

int func_00147EE0(unsigned short *p, FTR *o, TASK *t)
{
    int port;

    port = (o->l220 & 12) >> 2;
    func_00173260(port, 16);
    return 0;
}

int func_00147F10(unsigned short *p, FTR *o, TASK *t)
{
    int port;

    port = (o->l220 & 12) >> 2;
    func_001732C0(port, 16);
    return 0;
}

int func_00147F40(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act = *(p++);
    if (func_0018B570(o)) {
        func_00143850(o, act);
    }
    return 1;
}

/* the same tests on the other fighter's numbers */
int func_00147F90(unsigned short *p, FTR *o, TASK *t)
{
    int port;
    int ch;
    unsigned short r;
    FTR *other;
    unsigned short act;
    short a;
    unsigned short b;

    r = 0;
    other = func_0018A010(o->l220);
    port = (other->l220 & 12) >> 2;
    ch = (other->l220 & 48) >> 4;
    act = *p++;
    a = *p++;
    b = *p++;
    if (r = func_001438C0(teams[port].c[ch].w8, a, b)) {
        func_00143850(o, act);
    }
    return 3;
}

int func_00148040(unsigned short *p, FTR *o, TASK *t)
{
    int port;
    int ch;
    unsigned short r;
    int v;
    unsigned short act;
    short a;
    unsigned short b;

    r = 0;
    port = (o->l220 & 12) >> 2;
    ch = (o->l220 & 48) >> 4;
    act = *p++;
    a = *p++;
    b = *p++;
    v = func_0018A250(port);
    if (r = func_001438C0(v, a, b)) {
        func_00143850(o, act);
    }
    return 3;
}

int func_001480D0(unsigned short *p, FTR *o, TASK *t)
{
    int port;
    int ch;
    unsigned short r;
    FTR *other;
    int v;
    unsigned short act;
    short a;
    unsigned short b;

    r = 0;
    act = *p++;
    a = *p++;
    b = *p++;
    other = func_0018A010(o->l220);
    port = (other->l220 & 12) >> 2;
    ch = (other->l220 & 48) >> 4;
    v = func_0018A250(port);
    if (r = func_001438C0(v, a, b)) {
        func_00143850(o, act);
    }
    return 3;
}

/* the same on a number of one of its player's fighters: 0 the other two together, 1 or 2 the
 * one in that place of the team */
int func_00148170(unsigned short *p, FTR *o, TASK *t)
{
    int port;
    int ch;
    unsigned short r;
    int v;
    unsigned short k;
    int i;
    unsigned short act;
    short a;
    unsigned short b;

    r = 0;
    port = (o->l220 & 12) >> 2;
    ch = (o->l220 & 48) >> 4;
    act = *p++;
    a = *p++;
    b = *p++;
    k = *p++;
    switch (k) {
    case 0:
        v = 0;
        for (i = 1; i < 3; i++) {
            ch = teams[port].b40[i];
            v += teams[port].c[ch].w8;
        }
        break;
    case 1:
        ch = teams[port].b40[1];
        v = teams[port].c[ch].w8;
        break;
    case 2:
        ch = teams[port].b40[2];
        v = teams[port].c[ch].w8;
        break;
    }
    if (r = func_001438C0(v, a, b)) {
        func_00143850(o, act);
    }
    return 4;
}

/* the same on the other player's fighters */
int func_001482E0(unsigned short *p, FTR *o, TASK *t)
{
    int port;
    int ch;
    unsigned short r;
    FTR *other;
    int v;
    unsigned short act;
    short a;
    unsigned short b;
    unsigned short k;

    r = 0;
    other = func_0018A010(o->l220);
    port = (other->l220 & 12) >> 2;
    ch = (other->l220 & 48) >> 4;
    act = *p++;
    a = *p++;
    b = *p++;
    k = *p++;
    switch (k) {
    case 0:
        ch = teams[port].b40[1];
        v = teams[port].c[ch].w8;
        ch = teams[port].b40[2];
        v += teams[port].c[ch].w8;
        break;
    case 1:
        ch = teams[port].b40[1];
        v = teams[port].c[ch].w8;
        break;
    case 2:
        ch = teams[port].b40[2];
        v = teams[port].c[ch].w8;
        break;
    }
    if (r = func_001438C0(v, a, b)) {
        func_00143850(o, act);
    }
    return 4;
}

int func_00148470(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    unsigned short a;
    unsigned short b;
    unsigned short r;

    r = 0;
    act = *p++;
    a = *p++;
    b = *p++;
    if (r = func_001438C0(D_009BDA60[0], a, b)) {
        func_00143850(o, act);
    }
    return 3;
}

/* take an action when where it stands, from the corner of the stage or of the screen,
 * compares as asked across and up */
int func_001484D0(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    unsigned short stage;
    short unused1;
    unsigned short opx;
    unsigned short opy;
    short dx;
    short dy;
    short x;
    short y;
    short unused2;
    short unused3;
    unsigned short rx;
    unsigned short ry;

    rx = 0;
    ry = 0;
    act = *p++;
    stage = *p++;
    opx = *p++;
    dx = *p++ << 1;
    opy = *p++;
    dy = *p++ << 1;
    if (stage) {
        x = o->x - D_0092F118.left;
        y = D_0092F118.bottom - o->y;
    } else {
        x = o->x - D_009BDB18.left;
        y = D_009BDB18.bottom - o->y;
    }
    rx = func_001438C0(x, dx, opx);
    ry = func_001438C0(y, dy, opy);
    if (rx && ry) {
        func_00143850(o, act);
    }
    return 6;
}

/* take an action once it has run a number of frames chosen at random between two */
int func_00148600(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short no;
    short w4;
    unsigned short hi;
    unsigned short lo;

    no = *p++;
    lo = *p++;
    hi = *p++;
    if (o->in.b72 & 2) {
        o->in.w16[1] = lo + (int)(njRandom() * (hi - lo));
    }
    if (o->in.w16[0] >= o->in.w16[1]) {
        func_00143850(o, no);
    }
    return 3;
}

int func_001486B0(unsigned short *p, FTR *o, TASK *t)
{
    o->in.l32 |= 256;
    o->in.w36[8] = *p++;
    return 1;
}

/* its numbers at random: set, add, take away; then its owner's */
int func_001486D0(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short i;
    unsigned short m;

    i = *p++;
    m = *p++;
    o->in.w22[i] = njRandom() * m;
    return 2;
}

int func_00148790(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short i;
    unsigned short m;

    i = *p++;
    m = *p++;
    o->in.w22[i] += njRandom() * m;
    return 2;
}

int func_00148890(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short i;
    unsigned short m;

    i = *p++;
    m = *p++;
    o->in.w22[i] -= njRandom() * m;
    return 2;
}

FTR *func_001559F0(TASK *t);

int func_00148990(unsigned short *p, FTR *o, TASK *t)
{
    int unused;
    FTR *po;
    unsigned short i;
    unsigned short m;

    i = *p++;
    m = *p++;
    po = func_001559F0(t);
    po->in.w22[i] = njRandom() * m;
    return 2;
}

int func_00148A60(unsigned short *p, FTR *o, TASK *t)
{
    FTR *po;
    unsigned short i;
    unsigned short m;

    i = *p++;
    m = *p++;
    po = func_001559F0(t);
    po->in.w22[i] += njRandom() * m;
    return 2;
}

int func_00148B60(unsigned short *p, FTR *o, TASK *t)
{
    FTR *po;
    unsigned short i;
    unsigned short m;

    i = *p++;
    m = *p++;
    po = func_001559F0(t);
    po->in.w22[i] -= njRandom() * m;
    return 2;
}

/* turn it round, or back */
int func_00148C60(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short k;

    k = *p++;
    switch (k) {
    case 0:
        o->b140 |= 2;
        break;
    case 1:
        o->b140 &= ~2;
        break;
    }
    return 1;
}

/* take an action when its owner was hit by a given move */
int func_00148CA0(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    unsigned short n;
    FTR *own;

    act = *p++;
    n = *p++;
    own = func_00142270(o);
    if ((own->fl2[0] & 32) && own->w236 == n) {
        func_00143850(o, act);
    }
    return 2;
}

/* take an action once it has reached its target (across, up, or both) */
int func_00148D10(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;

    act = *p++;
    switch (o->b100) {
    case 0:
        if (o->tx == o->x && o->ty == o->y) {
            func_00143850(o, act);
        }
        break;
    case 1:
        if (o->tx == o->x) {
            func_00143850(o, act);
        }
        break;
    case 2:
        if (o->ty == o->y) {
            func_00143850(o, act);
        }
        break;
    }
    return 1;
}

/* take an action while its owner (or the other fighter) is guarding */
int func_00148DC0(unsigned short *p, FTR *o, TASK *t)
{
    FTR *who;
    unsigned short act;
    unsigned short k;

    act = *p++;
    k = *p++;
    if (k) {
        who = func_0018A010(o->l220);
    } else {
        who = func_00189FE0(o->l220);
    }
    if (who->fl[0] & 0x6000) {
        func_00143850(o, act);
    }
    return 2;
}

int func_00148E30(unsigned short *p, FTR *o, TASK *t)
{
    func_00142BB0(o, t);
    return 0;
}

int func_00148E60(unsigned short *p, FTR *o, TASK *t)
{
    func_00142D80(o, t);
    return 0;
}

/* add to one of the numbers of its owner (or of the other fighter): always, the first time
 * through, or every m frames */
int func_00148E90(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short kind;
    short v;
    short k;
    short m;
    short hit;
    short sel;
    FTR *who;

    hit = 0;
    kind = *p++;
    v = *p++;
    k = *p++;
    m = *p++;
    sel = *p++;
    if (sel) {
        who = func_0018A010(o->l220);
    } else {
        who = func_00189FE0(o->l220);
    }
    if (o->in.b72 & 2) {
    }
    switch (k) {
    case 0:
        if (o->in.b72 & 2) {
            hit = 1;
        }
        break;
    case 1:
        hit = 1;
        break;
    case 2:
        if (o->in.w20 % m == 0) {
            hit = 1;
        }
        break;
    }
    if (hit) {
        switch (kind) {
        case 0:
            who->w1192 += v;
            break;
        case 1:
            who->w1200 += v;
            break;
        case 2:
            who->w1242[0] += v;
            break;
        case 3:
            who->w1220 += v;
            break;
        case 4:
            who->w1248[0] += v;
            break;
        case 5:
            who->w1212 += v;
            break;
        }
    }
    return 5;
}

/* put one of its owner's other helpers at a place counted from the owner */
int func_00149020(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short n;
    short dx;
    short dy;
    FTR *q;
    FTR *own;

    if (o->in.b72 & 2) {
        n = *p++;
        dx = *p++;
        dy = *p++;
        own = func_00142270(o);
        q = func_00162FC0(o->l220, n);
        if (own->b140 & 2) {
            q->x = (float)own->x + (float)dx * own->scale;
        } else {
            q->x = (float)own->x - (float)dx * own->scale;
        }
        if (own->b140 & 1) {
            q->y = (float)own->y + (float)dy * own->scale2;
        } else {
            q->y = (float)own->y - (float)dy * own->scale2;
        }
        q->l72 = 0;
        q->l76 = 0;
    }
    return 3;
}

int func_001491A0(unsigned short *p, FTR *o, TASK *t)
{
    o->in.l32 |= 1024;
    o->in.w36[10] = *p++;
    return 1;
}

int func_001491C0(unsigned short *p, FTR *o, TASK *t)
{
    o->in.l32 |= 512;
    o->in.w36[9] = *p++;
    return 1;
}

void func_00184BB0(FTR *o, unsigned int v);

int func_001491E0(unsigned short *p, FTR *o, TASK *t)
{
    FTR *own;
    FTR *who;
    unsigned int v;
    unsigned short k;

    v = *p++;
    v |= *p++ << 16;
    k = *p++;
    if (o->in.b72 & 2) {
        switch (k) {
        case 0:
            who = o;
            break;
        case 1:
            who = func_0018A010(o->l220);
            break;
        }
        if (o->l220 & 0x01E03C00) {
            own = func_00142270(who);
            func_00184BB0(own, v);
        } else {
            func_00184BB0(who, v);
        }
    }
    return 3;
}

/* stop moving toward its target */
int func_00149290(unsigned short *p, FTR *o, TASK *t)
{
    if (o->in.b72 & 2) {
        o->b101 = 0;
        o->l104 = 0;
        o->l108 = 0;
        o->l116 = 0;
        o->b112 = 0;
        o->ang = 0.0f;
        o->turn = 0.0f;
        o->turn2 = 0.0f;
        o->w132 = 0;
        o->w134 = 0;
    }
    return 0;
}

/* the motion's colour effects (motion.c): which, toward which player, and their numbers */
void func_00160F80(int a, int b, unsigned short c, unsigned short d, FTR *o);

int func_001492E0(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short k;

    if (o->in.b72 & 2) {
        k = *p++;
        if (k) {
            func_00160F80(2, 1, 0, 0, o);
        } else {
            func_00160F80(1, 1, 0, 0, o);
        }
    }
    return 1;
}

int func_00149340(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short k;
    unsigned short n;

    if (o->in.b72 & 2) {
        k = *p++;
        n = *p++;
        if (k) {
            func_00160F80(2, 3, n, 0, o);
        } else {
            func_00160F80(1, 3, n, 0, o);
        }
    }
    return 2;
}

int func_001493A0(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short k;
    short unused;
    unsigned short m;
    unsigned short n;

    if (o->in.b72 & 2) {
        k = *p++;
        n = *p++;
        m = *p++;
        if (k) {
            func_00160F80(2, 4, n, m, o);
        } else {
            func_00160F80(1, 4, n, m, o);
        }
    }
    return 3;
}

int func_00149400(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short k;
    short unused;
    unsigned short m;
    unsigned short n;

    if (o->in.b72 & 2) {
        k = *p++;
        n = *p++;
        m = *p++;
        if (k) {
            func_00160F80(2, 6, n, m, o);
        } else {
            func_00160F80(1, 6, n, m, o);
        }
    }
    return 3;
}

/* set its target: from the corner of the stage or of the screen, from where it is, and both
 * again the way it faces */
int func_00149460(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short stage;
    unsigned short k;
    short dx;
    short dy;

    stage = *p++;
    k = *p++;
    dx = *p++ << 1;
    dy = *p++ << 1;
    switch (k) {
    case 0:
        if (stage) {
            o->tx = D_0092F118.left + dx;
            o->ty = D_0092F118.bottom - dy;
        } else {
            o->tx = D_009BDB18.left + dx;
            o->ty = D_009BDB18.bottom - dy;
        }
        break;
    case 1:
        o->tx = o->x + dx;
        o->ty = o->y - dy;
        break;
    case 2:
        if (stage) {
            if (o->b140 & 2) {
                o->tx = D_0092F118.left + dx;
            } else {
                o->tx = D_0092F118.right - dx;
            }
            if (o->b140 & 1) {
                o->ty = D_0092F118.top + dy;
            } else {
                o->ty = D_0092F118.bottom - dy;
            }
        } else {
            if (o->b140 & 2) {
                o->tx = D_009BDB18.left + dx;
            } else {
                o->tx = D_009BDB18.right - dx;
            }
            if (o->b140 & 1) {
                o->ty = D_009BDB18.top + dy;
            } else {
                o->ty = D_009BDB18.bottom - dy;
            }
        }
        break;
    case 3:
        if (o->b140 & 2) {
            o->tx = o->x + dx;
        } else {
            o->tx = o->x - dx;
        }
        if (o->b140 & 1) {
            o->ty = o->y + dy;
        } else {
            o->ty = o->y - dy;
        }
        break;
    }
    return 4;
}

/* take an action while its owner (or the other fighter) is in the air */
int func_001496E0(unsigned short *p, FTR *o, TASK *t)
{
    FTR *who;
    unsigned short act;
    unsigned short k;

    act = *p++;
    k = *p++;
    if (k) {
        who = func_0018A010(o->l220);
    } else {
        who = func_00189FE0(o->l220);
    }
    if (who->fl[0] & 0x20000) {
        func_00143850(o, act);
    }
    return 2;
}

/* which way it faces across and up: leave, clear or set */
int func_00149750(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short a;
    unsigned short b;

    a = *p++;
    b = *p++;
    switch (a) {
    case 0:
        break;
    case 1:
        o->b140 &= ~8;
        break;
    case 2:
        o->b140 |= 8;
        break;
    }
    switch (b) {
    case 0:
        break;
    case 1:
        o->b140 &= ~4;
        break;
    case 2:
        o->b140 |= 4;
        break;
    }
    return 2;
}

int func_001497E0(unsigned short *p, FTR *o, TASK *t)
{
    FTR *who;

    who = func_00189FE0(o->l220);
    who->w1158 |= *p++;
    return 1;
}

int func_00149820(unsigned short *p, FTR *o, TASK *t)
{
    FTR *who;

    who = func_00189FE0(o->l220);
    who->w1160 |= *p++;
    return 1;
}

int func_00149860(unsigned short *p, FTR *o, TASK *t)
{
    FTR *who;
    unsigned short act;
    unsigned short m;

    act = *p++;
    m = *p++;
    who = func_00189FE0(o->l220);
    if (who->w1156 & m) {
        func_00143850(o, act);
    }
    return 2;
}

/* put it at an edge: behind it, then ahead of it (of the stage or of the screen) */
int func_001498D0(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short stage;
    unsigned short d;

    stage = *p++;
    d = *p++;
    if (o->b140 & 2) {
        if (stage) {
            o->x = D_0092F118.right - d;
        } else {
            o->x = D_009BDB18.right - d;
        }
    } else {
        if (stage) {
            o->x = D_0092F118.left + d;
        } else {
            o->x = D_009BDB18.left + d;
        }
    }
    o->l72 = 0;
    return 2;
}

int func_00149960(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short stage;
    unsigned short d;

    stage = *p++;
    d = *p++;
    if (o->b140 & 2) {
        if (stage) {
            o->x = D_0092F118.left + d;
        } else {
            o->x = D_009BDB18.left + d;
        }
    } else {
        if (stage) {
            o->x = D_0092F118.right - d;
        } else {
            o->x = D_009BDB18.right - d;
        }
    }
    o->l72 = 0;
    return 2;
}

/* going up: put it at the top */
int func_001499F0(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short stage;
    unsigned short d;

    stage = *p++;
    d = *p++;
    if (o->vy > 0) {
        if (stage) {
            o->y = D_0092F118.top + d;
        } else {
            o->y = D_009BDB18.top + d;
        }
    }
    o->l76 = 0;
    return 2;
}

/* face the way its fighter faces */
int func_00149A40(unsigned short *p, FTR *o, TASK *t)
{
    FTR *who;

    who = func_00189FE0(o->l220);
    o->b140 &= 0xFC;
    o->b140 |= who->b140 & 3;
    return 0;
}

/* numbers of its player's fighter */
int func_00149A90(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short a;
    unsigned short b;
    int port;
    int ch;
    PLCHAR *c;

    a = *p++;
    b = *p++;
    port = (o->l220 & 12) >> 2;
    ch = (o->l220 & 48) >> 4;
    c = &teams[port].c[ch];
    if (a) {
        c->b24 = a - 1;
    }
    if (b) {
        c->b25 = b - 1;
    }
    c->w26 = *p++;
    c->w28 = *p;
    return 4;
}

/* the same, every frame */
int func_00149B20(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short stage;
    unsigned short k;
    short dx;
    short dy;

    stage = *p++;
    k = *p++;
    dx = *p++ * 2;
    dy = *p++ * 2;
    switch (k) {
    case 0:
        if (stage) {
            o->x = D_0092F118.left + dx;
            o->y = D_0092F118.bottom - dy;
            o->l72 = 0;
            o->l76 = 0;
        } else {
            o->x = D_009BDB18.left + dx;
            o->y = D_009BDB18.bottom - dy;
            o->l72 = 0;
            o->l76 = 0;
        }
        break;
    case 1:
        o->x += dx;
        o->y -= dy;
        break;
    case 2:
        if (stage) {
            if (o->b140 & 2) {
                o->x = D_0092F118.left + dx;
            } else {
                o->x = D_0092F118.right - dx;
            }
            if (o->b140 & 1) {
                o->y = D_0092F118.top + dy;
            } else {
                o->y = D_0092F118.bottom - dy;
            }
            o->l72 = 0;
            o->l76 = 0;
        } else {
            if (o->b140 & 2) {
                o->x = D_009BDB18.left + dx;
            } else {
                o->x = D_009BDB18.right - dx;
            }
            if (o->b140 & 1) {
                o->y = D_009BDB18.top + dy;
            } else {
                o->y = D_009BDB18.bottom - dy;
            }
            o->l72 = 0;
            o->l76 = 0;
        }
        break;
    case 3:
        if (o->b140 & 2) {
            o->x += dx;
        } else {
            o->x -= dx;
        }
        if (o->b140 & 1) {
            o->y += dy;
        } else {
            o->y -= dy;
        }
        break;
    }
    return 4;
}

int func_00149D90(unsigned short *p, FTR *o, TASK *t)
{
    short n;

    n = *p;
    if (p) {
        o->b140 |= 32;
    } else {
        o->b140 &= ~32;
    }
    return 1;
}

int func_00149DC0(unsigned short *p, FTR *o, TASK *t)
{
    short n;

    n = *p;
    if (p) {
        o->b140 |= 16;
    } else {
        o->b140 &= ~16;
    }
    return 1;
}

/* a command that does nothing; it is not in the table */
int func_00161CE0(unsigned short *p, FTR *o, TASK *t) { return 0; }

/* the action a script's waits ask for now, if any of them is met: -1 if none */
short func_00149DF0(FTR *o)
{
    FTR *f;
    FTR *own;
    FTR *other;
    unsigned short r;
    unsigned short a;
    unsigned short b;
    short unused;
    unsigned short *q;

    f = o;
    f->in.l32 &= 2047;
    f->in.w124 &= 255;
    f->in.l128[1] = 0;
    own = func_00142270(f);
    if (f->l220 & 0x01E0BC00) {
        if ((f->in.l32 & 16)) {
            if ((own->fl[2] & 1)) {
                r = f->in.w36[4];
                if (r == 0xFFFF) {
                    f->in.l32 |= 0x200000;
                } else {
                    f->in.l32 &= ~0x200000;
                }
                return r;
            }
        }
        if ((f->in.l32 & 32)) {
            if ((own->fl[2] & 512)) {
                r = f->in.w36[5];
                if (r == 0xFFFF) {
                    f->in.l32 |= 0x400000;
                } else {
                    f->in.l32 &= ~0x400000;
                }
                return r;
            }
        }
        if ((f->in.l32 & 64)) {
            if ((own->fl[2] & 0x20000) && (own->fl[2] & 0x80000)) {
                r = f->in.w36[6];
                if (r == 0xFFFF) {
                    f->in.l32 |= 0x800000;
                } else {
                    f->in.l32 &= ~0x800000;
                }
                return r;
            }
        }
        if ((f->in.l32 & 128)) {
            if ((own->fl[2] & 0x20000) && !(own->fl[2] & 0x80000) && !(own->fl[2] & 0x100000) && !(own->fl[2] & 0x200000)) {
                r = f->in.w36[7];
                if (r == 0xFFFF) {
                    f->in.l32 |= 0x1000000;
                } else {
                    f->in.l32 &= ~0x1000000;
                }
                return r;
            }
        }
    }
    if (f->fl[2] & 0x08000000) {
        return -1;
    }
    if ((f->in.l32 & 1)) {
        if ((f->fl[2] & 1)) {
            r = f->in.w36[0];
            if (r == 0xFFFF) {
                f->in.l32 |= 0x20000;
            } else {
                f->in.l32 &= ~0x20000;
            }
            return r;
        }
    }
    if ((f->in.l32 & 2)) {
        if ((f->fl[2] & 512)) {
            r = f->in.w36[1];
            if (r == 0xFFFF) {
                f->in.l32 |= 0x40000;
            } else {
                f->in.l32 &= ~0x40000;
            }
            return r;
        }
    }
    if ((f->in.l32 & 4)) {
        if ((f->fl[2] & 0x20000) && (f->fl[2] & 0x80000)) {
            r = f->in.w36[2];
            if (r == 0xFFFF) {
                f->in.l32 |= 0x80000;
            } else {
                f->in.l32 &= ~0x80000;
            }
            return r;
        }
    }
    if ((f->in.l32 & 8)) {
        if ((f->fl[2] & 0x20000) && !(f->fl[2] & 0x80000) && !(f->fl[2] & 0x100000) && !(f->fl[2] & 0x200000) && !(f->fl[2] & 0x08000000)) {
            r = f->in.w36[3];
            if (r == 0xFFFF) {
                f->in.l32 |= 0x100000;
            } else {
                f->in.l32 &= ~0x100000;
            }
            return r;
        }
    }
    if ((f->in.l32 & 256)) {
        if ((f->fl[2] & 0x02000000)) {
            r = f->in.w36[8];
            if (r == 0xFFFF) {
                f->in.l32 |= 0x2000000;
            } else {
                f->in.l32 &= ~0x2000000;
            }
            return r;
        }
    }
    if ((f->in.l32 & 1024)) {
        if ((f->fl[2] & 0x200000)) {
            r = f->in.w36[10];
            if (r == 0xFFFF) {
                f->in.l32 |= 0x8000000;
            } else {
                f->in.l32 &= ~0x8000000;
            }
            return r;
        }
    }
    if ((f->in.l32 & 512)) {
        if ((f->fl[2] & 0x100000)) {
            r = f->in.w36[9];
            if (r == 0xFFFF) {
                f->in.l32 |= 0x4000000;
            } else {
                f->in.l32 &= ~0x4000000;
            }
            return r;
        }
    }
    if (f->in.l128[0] & 1) {
        q = f->in.l136[0];
        if (func_00143500(f, q)) {
            r = *q;
            if (r == 0xFFFF) {
                f->in.l128[1] |= 1;
            } else {
                f->in.l128[1] &= ~1;
            }
            return r;
        }
    }
    if (f->in.l128[0] & 2) {
        q = f->in.l136[1];
        if (func_00143740(f, q)) {
            r = *q;
            if (r == 0xFFFF) {
                f->in.l128[1] |= 2;
            } else {
                f->in.l128[1] &= ~2;
            }
            return r;
        }
    }
    if (f->in.w124 & 1) {
        r = f->in.t[0].a;
        a = f->in.t[0].b;
        b = f->in.t[0].c;
        if (func_00143490(f, a, b)) {
            if (r == 0xFFFF) {
                f->in.w124 |= 256;
            } else {
                f->in.w124 &= ~256;
            }
            return r;
        }
    }
    if (f->in.w124 & 2) {
        r = f->in.t[1].a;
        a = f->in.t[1].b;
        b = f->in.t[1].c;
        if (func_00143280(f, a, b)) {
            if (r == 0xFFFF) {
                f->in.w124 |= 512;
            } else {
                f->in.w124 &= ~512;
            }
            return r;
        }
    }
    if (f->in.w124 & 4) {
        r = f->in.t[2].a;
        a = f->in.t[2].b;
        b = f->in.t[2].c;
        if (func_001432F0(f, a, b)) {
            if (r == 0xFFFF) {
                f->in.w124 |= 1024;
            } else {
                f->in.w124 &= ~1024;
            }
            return r;
        }
    }
    if (f->in.w124 & 8) {
        r = f->in.t[3].a;
        a = f->in.t[3].b;
        b = f->in.t[3].c;
        if (func_001433C0(f, a, b)) {
            if (r == 0xFFFF) {
                f->in.w124 |= 2048;
            } else {
                f->in.w124 &= ~2048;
            }
            return r;
        }
    }
    if (f->in.w124 & 16) {
        r = f->in.t[4].a;
        a = f->in.t[4].b;
        b = f->in.t[4].c;
        other = func_0018A010(f->l220);
        if (func_00143490(other, a, b)) {
            if (r == 0xFFFF) {
                f->in.w124 |= 4096;
            } else {
                f->in.w124 &= ~4096;
            }
            return r;
        }
    }
    if (f->in.w124 & 32) {
        r = f->in.t[5].a;
        a = f->in.t[5].b;
        b = f->in.t[5].c;
        other = func_0018A010(f->l220);
        if (func_00143280(other, a, b)) {
            if (r == 0xFFFF) {
                f->in.w124 |= 8192;
            } else {
                f->in.w124 &= ~8192;
            }
            return r;
        }
    }
    if (f->in.w124 & 64) {
        r = f->in.t[6].a;
        a = f->in.t[6].b;
        b = f->in.t[6].c;
        other = func_0018A010(f->l220);
        if (func_001432F0(other, a, b)) {
            if (r == 0xFFFF) {
                f->in.w124 |= 16384;
            } else {
                f->in.w124 &= ~16384;
            }
            return r;
        }
    }
    if (f->in.w124 & 128) {
        r = f->in.t[7].a;
        a = f->in.t[7].b;
        b = f->in.t[7].c;
        other = func_0018A010(f->l220);
        if (func_001433C0(other, a, b)) {
            if (r == 0xFFFF) {
                f->in.w124 |= 32768;
            } else {
                f->in.w124 &= ~32768;
            }
            return r;
        }
    }
    return -1;
}

/* a wait that was met with no action ends the script's wait: start it again from there */
void func_0014A6E0(FTR *o)
{
    if (o->in.l32 & 0x200000) {
        func_00141C70(o);
    }
    if (o->in.l32 & 0x400000) {
        func_00141C70(o);
    }
    if (o->in.l32 & 0x800000) {
        func_00141C70(o);
    }
    if (o->in.l32 & 0x1000000) {
        func_00141C70(o);
    }
    if (o->in.l32 & 0x20000) {
        func_00141C70(o);
    }
    if (o->in.l32 & 0x40000) {
        func_00141C70(o);
    }
    if (o->in.l32 & 0x80000) {
        func_00141C70(o);
    }
    if (o->in.l32 & 0x100000) {
        func_00141C70(o);
    }
    if (o->in.l32 & 0x2000000) {
        func_00141C70(o);
    }
    if (o->in.w124 & 256) {
        func_00141C70(o);
    }
    if (o->in.w124 & 512) {
        func_00141C70(o);
    }
    if (o->in.w124 & 1024) {
        func_00141C70(o);
    }
    if (o->in.w124 & 2048) {
        func_00141C70(o);
    }
    if (o->in.w124 & 4096) {
        func_00141C70(o);
    }
    if (o->in.w124 & 8192) {
        func_00141C70(o);
    }
    if (o->in.w124 & 16384) {
        func_00141C70(o);
    }
    if (o->in.w124 & 32768) {
        func_00141C70(o);
    }
    if (o->in.l128[1] & 1) {
        func_00141C70(o);
    }
    if (o->in.l128[1] & 2) {
        func_00141C70(o);
    }
}

int func_001476C0(unsigned short *p, FTR *o, TASK *t);
int func_00147710(unsigned short *p, FTR *o, TASK *t);
int func_00147F40(unsigned short *p, FTR *o, TASK *t);

/* the script's commands, by number */
int (*D_0035DDB0[157])(unsigned short *p, FTR *o, TASK *t) = {
    func_00143970, func_00143980, func_001439C0, func_00143AA0,
    func_00143B80, func_00143BA0, func_00143BC0, func_00143BE0,
    func_00143C00, func_00143C10, func_00143C40, func_00143C60,
    func_00143DE0, func_00143FD0, func_00143FE0, func_00144170,
    func_00144300, func_00144330, func_00144350, func_00144390,
    func_001443C0, func_00144420, func_00144440, func_00144460,
    func_00144480, func_001444B0, func_001444C0, func_00144550,
    func_00144590, func_00144600, func_00144670, func_00144750,
    func_001446E0, func_001447C0, func_00144830, func_001448A0,
    func_00144910, func_00144950, func_001449B0, func_00144BB0,
    func_00144C30, func_00144C70, func_00144E10, func_00144E50,
    func_00144E90, func_00144ED0, func_00144F10, func_00145040,
    func_00145090, func_001450C0, func_00145130, func_001451F0,
    func_001452B0, func_001452D0, func_00145300, func_00145330,
    func_001453A0, func_00145400, func_00145460, func_001454B0,
    func_00145500, func_00145550, func_001455E0, func_00145860,
    func_00145890, func_00145900, func_00145B90, func_00145BB0,
    func_00145C20, func_00145CA0, func_00145D20, func_00145E30,
    func_00145E50, func_00145FC0, func_00146130, func_001462A0,
    func_00146410, func_00146430, func_00146450, func_00146490,
    func_00146500, func_00146B50, func_00146FE0, func_00147000,
    func_00147020, func_00147040, func_00147220, func_001473E0,
    func_00147420, func_00147460, func_001474D0, func_00147510,
    func_00147540, func_00147580, func_001475A0, func_001475C0,
    func_00147660, func_00147680, func_001476A0, func_001476C0,
    func_00147710, func_00147760, func_001478F0, func_00147AA0,
    func_00147B20, func_00147BA0, func_00147BD0, func_00147C40,
    func_00147C80, func_00147EE0, func_00147F10, func_00147F40,
    func_00147F90, func_00148040, func_001480D0, func_00148170,
    func_001482E0, func_00148470, func_001484D0, func_00148600,
    func_001486B0, func_001486D0, func_00148790, func_00148890,
    func_00148990, func_00148A60, func_00148B60, func_00148C60,
    func_00148CA0, func_00148D10, func_00148DC0, func_00148E30,
    func_00148E60, func_00148E90, func_00149020, func_001491A0,
    func_001491C0, func_001491E0, func_00149290, func_001492E0,
    func_00149340, func_001493A0, func_00149400, func_00149460,
    func_001496E0, func_00149750, func_001497E0, func_00149820,
    func_00149860, func_001498D0, func_00149960, func_001499F0,
    func_00149A40, func_00149A90, func_00149B20, func_00149D90,
    func_00149DC0,
};
