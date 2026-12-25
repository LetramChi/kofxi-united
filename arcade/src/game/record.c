/* record.c - what the game keeps for each player (its record, its state for the board, its
 * counts), flags, timing and fixed-point helpers, a fighter's inputs as new, and the things
 * that run a script (helpers and projectiles): their task, where they are out of, making them,
 * angles, aiming and homing, the script's 157 commands and its waits.
 * @base 8C0948FC */
#include "kofxi.h"
#include <mathf.h>
#include <math.h>
#include <stdlib.h>
#define njAbs(n) ((float)fabsf((float)(n)))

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
    long l20;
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
    long l12;
    unsigned char b16;
    unsigned short w18;         /* 18: 1, 2 flags the scripts test and set */
    short w20;
    short w22;
    short w24;
    short w26;
    short w28[4];
    short w36;
    short w38;
    unsigned char b40[3];
    unsigned char b43;
    char unk44[12];
    long l56[2];
    unsigned char b64[2];
    long l68;
    long l72;
    long l76;
    unsigned char b80;
    long l84;
    long l88;
    long l92[3];
    long l104[3];
    char unk116[12];
    long l128[6];
    long l152[6];
    long l176[8];
    long l208[8];
    long l240[3];
    PLCHAR c[3];                /* 252 */
    PLHIT h[11];                /* 348 */
    char pad414[2];
    unsigned long l416;         /* 416: frames played */
    long l420;
    long l424;
    long l428[5];
    char unk448[4];
    short w452;
    short w454;
    short w456;
    short w458;
    short w460;
    short w462;
    short w464;
    short w466;
    short w468;
    short w470;
    short w472;
    short w474;
    short w476[2];
    short w480[2];
    short w484[4];
    unsigned char b492;
    char unk493[5];
    unsigned char b498;
    long l500;
} PLAYER;                       /* 504 bytes */
extern unsigned char g_8C369E13;

void f_8C094B9E(unsigned char n);
unsigned long syTmrDiffCount(unsigned long a, unsigned long b);
unsigned long syTmrCountToMicro(unsigned long c);
void njPrint(long loc, const char *fmt, ...);
/* what a fighter keeps of its player's inputs */
typedef struct {
    short a;
    short b;
    short c;
} INTRY;
typedef struct {
    long l0;                    /* 0, 4: what it was made with */
    long l4;
    unsigned short *l8;         /* 8: its script */
    unsigned short *l12;
    unsigned short w16[2];      /* 16: frames it has run */
    unsigned short w20;         /* 20: frames since the script started */
    unsigned short w22[4];      /* 22: four numbers of its own */
    char pad30[2];
    long l32;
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
    long l128[2];
    unsigned short *l136[2];    /* 136: where each kind of wait was asked */
} INPUTS;                       /* 144 bytes */

/* the motion it is playing (motion.c) */
typedef struct {
    long l0;
    long l4;
    unsigned long l8;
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
    long vx;                    /* 24: its speed, 16.16 */
    long vy;
    long l32;
    long l36;
    char unk40[8];
    unsigned char b48;
    unsigned char b49;
    char unk50[10];
    short w60;                  /* 60: where it was put */
    short w62;
    char unk64[8];
    long l72;
    long l76;
    char unk80[20];
    unsigned char b100;         /* 100: 1 only across, 2 only up and down */
    unsigned char b101;
    long l104;                  /* 104: how fast it goes, 16.16 halved */
    long l108;                  /* 108: how it speeds up */
    unsigned char b112;
    long l116;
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
    unsigned long l220;         /* 220: bits 2-3 its player */
    char unk224[10];
    short w234;                 /* 234: its character */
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
    unsigned long fl[3];        /* 1164: flags */
    unsigned long fl2[3];       /* 1176: more flags */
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
    long l1524;
    char x1528[4];
} FTR;
typedef struct { float x; float y; } NJS_POINT2;
typedef struct TASK {
    char unk0[16];
    FTR *l16;
    char unk20[12];
    short w32;
} TASK;
void f_8C0A4A78(FTR *o);
void f_8C0B08A0(FTR *o);
void f_8C0B15DC(TASK *t);
short f_8C09DF02(FTR *o);
void f_8C06EAE4(FTR *o);
void f_8C079850(void);
void f_8C079B32(void (*func)(TASK *t), TASK *t);
void f_8C0A0906(void);
void sxSysStop(void);
void f_8C0D9D60(void);
void f_8C0C86E4(void);
void f_8C0CDB98(TASK *t);
void f_8C0C8758(unsigned long col);
void f_8C0C8774(long x, ...);
typedef struct {
    unsigned char b0;
    unsigned char b1;           /* 1: each player has its own credits */
    char unk2[18];
} SX_SETTING;
void sxCreditGetSetting(SX_SETTING *s);
void sxCreditGet(void *c);
void sxCreditSetFlag(long f, unsigned char port);
void sxSysCountStart(void);
void f_8C0956E4(unsigned char n);
void f_8C095718(unsigned char n);
void f_8C095732(unsigned char n);

typedef struct {
    short top;
    short bottom;
    short left;
    short right;
} LIMITS;

/* where helpers are made at random (like stevent.c's g_8C217F20) */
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
LIMITS g_8C27CA80;                      /* the screen's */
unsigned char g_8C27CA88;
unsigned char g_8C27CA89;
unsigned short g_8C27CA8A;
unsigned char g_8C27CA8C;
short g_8C27CA8E[2];
short g_8C27CA92[2];
short g_8C27CA96;
long g_8C27CA98;
char g_8C27CA9C;
char g_8C27CA9D;
unsigned char g_8C27CA9E;
unsigned char g_8C27CA9F;
unsigned char g_8C27CAA0[1];            /* nothing refers to it */
unsigned char g_8C27CAA1;
unsigned char g_8C27CAA2;
unsigned char g_8C27CAA3[1];            /* nothing refers to it */
unsigned char g_8C27CAA4;
unsigned long g_8C27CAA8[1];
unsigned char g_8C27CAAC[4];            /* nothing refers to it */
SHORT2 g_8C27CAB0;
short g_8C27CAB4;                       /* what the camera shows: top, bottom, left, right */
short g_8C27CAB6;
short g_8C27CAB8;
short g_8C27CABA;
unsigned char g_8C27CABC[8];            /* nothing refers to it */
unsigned long g_8C27CAC4[1];
short g_8C27CAC8;
unsigned char g_8C27CACA[6];            /* nothing refers to it */
short g_8C27CAD0;
short g_8C27CAD2;
unsigned char g_8C27CAD4[2];            /* nothing refers to it */
char g_8C27CAD6;
unsigned char g_8C27CAD7[133];          /* nothing refers to it */
unsigned char g_8C27CB5C;
unsigned char g_8C27CB5D;
unsigned char g_8C27CB5E;
unsigned char g_8C27CB5F;
unsigned char g_8C27CB60[1];            /* nothing refers to it */
unsigned char g_8C27CB61;
unsigned char g_8C27CB62;
unsigned char g_8C27CB63;
unsigned short g_8C27CB64;
short g_8C27CB66;
unsigned char g_8C27CB68[4];
unsigned char g_8C27CB6C[4];
unsigned char g_8C27CB70;
char g_8C27CB71;
unsigned char g_8C27CB72[4];
unsigned char g_8C27CB76[2];            /* nothing refers to it */
short g_8C27CB78[6];
long g_8C27CB84;
unsigned char g_8C27CB88[4];            /* nothing refers to it */
long g_8C27CB8C;
long g_8C27CB90;
unsigned long g_8C27CB94;
long g_8C27CB98;
short g_8C27CB9C;
unsigned char g_8C27CB9E[6];            /* nothing refers to it */
PLAYER g_8C27CBA4[1];
unsigned char g_8C27CD9C[1512];
unsigned char g_8C27D384[4];
unsigned char g_8C27D388;
float g_8C27D38C;
unsigned char g_8C27D390;
short g_8C27D392;
unsigned char g_8C27D394;
unsigned long g_8C27D398;
unsigned long g_8C27D39C;
unsigned char g_8C27D3A0[4];            /* nothing refers to it */
RNDPOS g_8C27D3A4;

void f_8C0948FC(void)
{
    switch (g_8C369E13) {
    case 0:
        g_8C27CA96 = -1;
        break;
    case 1:
        g_8C27CA96 = 10;
        break;
    case 2:
        g_8C27CA96 = 20;
        break;
    case 3:
        g_8C27CA96 = 30;
        break;
    case 4:
        g_8C27CA96 = 1;
        break;
    }
}

void f_8C094958(long n)
{
    long i;
    PLAYER *p;

    p = &g_8C27CBA4[n];
    for (i = 0; i < 11; i++) {
        p->h[i].w0 = 0;
        p->h[i].w2 = 0;
        p->h[i].w4 = 0;
    }
}

void f_8C0949D0(long n)
{
    long i;
    PLAYER *p;

    p = &g_8C27CBA4[n];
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

void f_8C094B72(void)
{
    unsigned char i;

    for (i = 0; i < 4; i++) {
        f_8C094B9E(i);
    }
}

void f_8C094B9E(unsigned char n)
{
}

void f_8C094BAC(long a, unsigned char b)
{
}

void f_8C094BBC(unsigned char n)
{
}

/* a player's record, as new */
void f_8C094BCA(long n)
{
    long unused;
    long i;
    long j;
    PLAYER *p;
    PLCHAR *c;

    p = &g_8C27CBA4[n];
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
    for (j = 0; j < 8; j++) {
        p->l176[j] = 0;
        p->l208[j] = 0;
    }
    for (j = 0; j < 2; j++) {
        p->l56[j] = 0;
        p->b64[j] = 0;
    }
    f_8C094958(n);
    f_8C0949D0(n);
    p->b498 = 0;
    p->l500 = 0;
}

void f_8C094E78(long n)
{
    PLAYER *p;

    p = &g_8C27CBA4[n];
    p->b10 = 0;
    f_8C094BCA(n);
}

/* all four, as new */
void f_8C094E9E(void)
{
    long i;
    long unused;
    long unused2;

    for (i = 0; i < 4; i++) {
        g_8C27CB68[i] = 0;
        g_8C27CB6C[i] = 0;
        g_8C27CB72[i] = 0;
        f_8C094E78(i);
    }
}

/* a set of numbered flags, 32 to a long */
long f_8C094EE4(unsigned long *bits, unsigned short n)
{
    long bit;
    unsigned long word;

    bit = n % 32;
    word = n >> 5;
    if (bits[word] & (1 << bit)) {
        return 1;
    } else {
        return 0;
    }
}

void f_8C094F46(unsigned long *bits, unsigned short n)
{
    long bit;
    unsigned long word;

    bit = n % 32;
    word = n >> 5;
    bits[word] |= 1 << bit;
}

void f_8C094F8E(unsigned long *bits, unsigned short n)
{
    long bit;
    unsigned long word;

    bit = n % 32;
    word = n >> 5;
    bits[word] &= ~(1 << bit);
}

/* timing a stretch of code */
void f_8C094FD8(void)
{
    g_8C27D398 = syTmrGetCount();
}

void f_8C094FF4(void)
{
    g_8C27D39C = syTmrGetCount();
}

void f_8C095010(void)
{
    unsigned long t;

    t = syTmrDiffCount(g_8C27D398, g_8C27D39C);
    t = syTmrCountToMicro(t);
    njPrint(0x10001, "TIME : %dus", t);
}

/* milliseconds since the frame's mark */
float f_8C095064(void)
{
    unsigned long now;
    unsigned long d;
    float r;

    now = syTmrGetCount();
    d = syTmrDiffCount(g_8C27CB94, now);
    d = syTmrCountToMicro(d);
    r = (float)d / 1000.0f;
    return r;
}

/* go to another part of the game */
void f_8C0950CC(short n)
{
    g_8C27CB66 = g_8C27CB64;
    g_8C27CB64 = n;
    g_8C27CAA4 = 0;
}

/* something that must not happen: stop here */
void f_8C0950EE(void)
{
    long x;

    x = 1;
    while (x) {
    }
}

/* 8.8 fixed point to float */
float f_8C095110(unsigned short n)
{
    float r;
    unsigned char b[2];

    b[0] = n >> 8;
    b[1] = n;
    r = (float)b[1] / 256.0f + (float)b[0];
    return r;
}

/* float to 16.16 */
long f_8C095156(float f)
{
    long r;

    r = f * 65536.0f;
    return r;
}

/* 16.16 to float */
float f_8C095180(long n)
{
    float r;
    long unused;

    r = (float)n / 65536.0f;
    return r;
}

/* a signed 8.8 number as a signed 16.8 one */
long f_8C0951A8(short n)
{
    long r;

    r = n << 8;
    if (n < 0) {
        r |= 0xFF000000;
    }
    return r;
}

void f_8C09520E(TASK *t);
void f_8C0952B0(TASK *t);

void f_8C0951D8(TASK *t)
{
    f_8C079850();
    f_8C0A0906();
    njSetBackColor(0, 0, 0);
    f_8C0950CC(5);
    f_8C079B32(f_8C09520E, t);
}

void f_8C09520E(TASK *t)
{
    sxSysStop();
    f_8C0D9D60();
    f_8C079B32(f_8C0CDB98, t);
    return;
}

/* the coin mechanism failed */
void f_8C09525C(TASK *t)
{
    f_8C079850();
    f_8C0A0906();
    njSetBackColor(0, 0, 0);
    f_8C0950CC(6);
    f_8C0C86E4();
    f_8C079B32(f_8C0952B0, t);
}

void f_8C0952B0(TASK *t)
{
    f_8C0C8758(-1);
    f_8C0C8774(15, 16, "COIN ERROR");
}

void f_8C0952DA(void)
{
    unsigned char i;

    for (i = 0; i < g_8C27CB70; i++) {
        g_8C27CB68[i] = g_8C27CB6C[i];
    }
}

void f_8C095324(unsigned char n)
{
    if ((1 << n) & g_8C27CB5E) {
        g_8C27CB72[n]++;
    }
}

void f_8C09535C(unsigned char n)
{
    unsigned char b;

    if ((g_8C27CB5E & 3) == 3) {
        b = g_8C27CB5E;
        b &= ~(1 << n);
        g_8C27CA8C |= b;
    }
}

/* once a frame: count the time of those playing and tell the board who is playing */
void f_8C095398(void)
{
    SX_SETTING set;
    char cr[48];
    unsigned char i;
    unsigned char j;
    unsigned char st;
    PLAYER *p;

    sxCreditGetSetting(&set);
    sxCreditGet(cr);
    for (j = 0; j < 4; j++) {
        if ((1 << j) & g_8C27CB5D) {
            p = &g_8C27CBA4[j];
            if (p->l416 < 0xFFFFFFFF) {
                p->l416++;
            } else {
                p->l416 = 0xFFFFFFFF;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        st = g_8C27CB6C[i];
        if (set.b1 == 0) {
            if (g_8C27CB6C[i] != g_8C27CB68[i]) {
                switch (st) {
                case 0:
                    break;
                case 1:
                    sxSysCountStart();
                    sxCreditSetFlag(0, 4);
                    break;
                case 2:
                    sxCreditSetFlag(1, 4);
                    break;
                case 3:
                    sxCreditSetFlag(0, 4);
                    break;
                case 4:
                    sxCreditSetFlag(0, 4);
                    break;
                }
            }
        } else {
            if (g_8C27CB6C[i] != g_8C27CB68[i]) {
                switch (st) {
                case 0:
                    break;
                case 1:
                    sxSysCountStart();
                    sxCreditSetFlag(0, i);
                    break;
                case 2:
                    sxCreditSetFlag(1, i);
                    break;
                case 3:
                    sxCreditSetFlag(0, i);
                    break;
                case 4:
                    sxCreditSetFlag(0, i);
                    break;
                }
            }
        }
    }
}

void f_8C095568(void)
{
    long i;

    if (g_8C27CB5D) {
        g_8C27CB5E = g_8C27CB5D;
    }
    g_8C27CB5D = 0;
    g_8C27CB5C = 0;
    g_8C27CB61 = 0;
    for (i = 0; i < g_8C27CB70; i++) {
        g_8C27CBA4[i].b10 = 0;
    }
}

void f_8C0955CA(void)
{
    unsigned char i;

    for (i = 0; i < g_8C27CB70; i++) {
        f_8C0956E4(i);
    }
}

void f_8C095600(void)
{
    unsigned char i;

    for (i = 0; i < g_8C27CB70; i++) {
        if ((1 << i) & g_8C27CB5E) {
            g_8C27CA8C &= ~(1 << i);
            g_8C27CA8C &= ~(1 << (i + 2));
            f_8C095718(i);
        }
    }
}

void f_8C095668(void)
{
    unsigned char i;

    for (i = 0; i < g_8C27CB70; i++) {
        if ((1 << i) & g_8C27CB5E) {
            g_8C27CA8C &= ~(1 << i);
            g_8C27CA8C &= ~(1 << (i + 2));
            f_8C095732(i);
        }
    }
}

/* a player's state for the board: 0 out, 2 and 3 playing */
void f_8C0956E4(unsigned char n)
{
    g_8C27CB6C[n] = 0;
    g_8C27CB5E &= ~(1 << n);
}

void f_8C095718(unsigned char n)
{
    g_8C27CB6C[n] = 2;
}

void f_8C095732(unsigned char n)
{
    g_8C27CB6C[n] = 3;
}

void f_8C095750(void)
{
    g_8C27CA88 &= 0xFC;
    g_8C27CA89 &= 0xFC;
}

void f_8C09576C(unsigned char n)
{
    unsigned char m;

    g_8C27CA88 &= 0xFC;
    m = 1 << n;
    g_8C27CA89 &= ~m;
}

void f_8C0957A0(void)
{
    g_8C27CA88 |= 2;
    g_8C27CA88 &= 0xFE;
    g_8C27CA89 &= 0xFC;
}

void f_8C0957C4(unsigned char n)
{
    unsigned char m;

    g_8C27CA88 |= 2;
    g_8C27CA88 &= 0xFE;
    m = 1 << n;
    g_8C27CA89 &= ~m;
}

void f_8C095800(void)
{
    g_8C27CA88 &= 0xFC;
    g_8C27CA89 |= 3;
}

void f_8C095814(void)
{
    g_8C27CA88 |= 2;
    g_8C27CA88 &= 0xFE;
    if ((g_8C27CB64 & 0xFF00) == 0x300) {
        g_8C27CA89 |= 3;
    }
}

/* give a new record to those who asked for one */
void f_8C095854(void)
{
    long i;

    for (i = 0; i < 4; i++) {
        if ((1 << i) & g_8C27CB5C) {
            f_8C094BCA(i);
            g_8C27CB5C &= ~(1 << i);
        }
    }
}

void f_8C0958A0(long n)
{
    long unused;
    PLAYER *p;

    p = &g_8C27CBA4[n];
    p->w28[p->b43]++;
}

void f_8C0958D4(long n, long who)
{
    long unused;
    PLAYER *p;

    p = &g_8C27CBA4[n];
    if (p->b1 == who) {
        p->w36++;
    } else {
        p->w38++;
    }
}

/* count how a round ended for the fighter's player */
void f_8C095918(FTR *o, long win)
{
    long unused;
    PLAYER *p;
    long k;
    long port;
    long b;

    k = 0;
    port = (o->l220 & 12) >> 2;
    b = o->b1258;
    p = &g_8C27CBA4[port];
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

/* compare n bytes */
char f_8C095A46(char *a, char *b, unsigned char n)
{
    char *pa;
    char *pb;

    pa = a;
    pb = b;
    while (*pa == *pb) {
        pa++;
        pb++;
        if (--n <= 0) {
            return 0;
        }
    }
    return *pa - *pb;
    return 0;
}

void f_8C095AA0(TASK *t)
{
    FTR *o;
    short w;

    o = t->l16;
    o->fl[2] &= 0xFDFFFFFF;
    o->fl2[0] &= ~32;
    o->fl2[0] &= ~128;
    f_8C0A4A78(o);
    f_8C0B08A0(o);
    if (o->w1504 & 0x8000) {
        f_8C0B15DC(t);
        return;
    }
    w = f_8C09DF02(o);
    if (w != -1) {
        o->w240 = w;
        f_8C06EAE4(o);
    }
    if (o->w242 != 0xFFFF) {
        o->w240 = o->w242;
        f_8C06EAE4(o);
    }
}

/* a fighter's inputs, as new */
void f_8C095B80(FTR *o)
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
void f_8C095D36(FTR *o)
{
    long i;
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

void f_8C095E1C(FTR *o)
{
    unsigned char i;
    INPUTS *q;
    FTR *o2;

    o2 = o;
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

void f_8C095FD6(FTR *o)
{
    o->in.l8 = o->in.l12;
    o->in.b72 &= ~4;
    o->in.b72 |= 2;
    o->in.w20 = 0;
}

unsigned short *f_8C0BC8E8(short id, long a);

/* the n-th entry of one of a character's tables */
char *f_8C096016(short id, long a, long n)
{
    char *q;
    unsigned short *p;
    unsigned short cnt;
    unsigned long off;

    p = f_8C0BC8E8(id, a);
    cnt = *p++;
    off = p[n];
    p += cnt;
    q = (char *)p;
    q += off;
    return q;
}

void f_8C06EDDC(FTR *o);
void f_8C0B1370(FTR *o, long a);
void f_8C082712(FTR *o, TASK *t);
long f_8C0991BE(unsigned short *p, FTR *o, TASK *t);
void f_8C09E974(FTR *o);
unsigned short *f_8C0BC976(unsigned long fl, short id, unsigned char b);
void f_8C0B162C(TASK *t);
void f_8C0B1788(TASK *t);
FTR *f_8C096792(FTR *o);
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
extern STAGE g_8C2179A0;
unsigned short f_8C09660A(FTR *o);
unsigned short f_8C0966B2(FTR *o);
unsigned short f_8C096722(FTR *o);
TASK *f_8C0D0C60(unsigned long fl, unsigned char b);
FTR *f_8C0A3806(unsigned long fl);
long (*g_8C12B0B0[157])(unsigned short *p, FTR *o, TASK *t);

/* a fighter's task while the machine drives it: run its script */
void f_8C096074(TASK *t)
{
    unsigned char i;
    MOTST *st;
    FTR *o;
    FTR *other;
    long unused;
    unsigned short *p;
    unsigned short cmd;
    unsigned short hist[32];
    unsigned short n;
    long r;
    unsigned short w30;
    char *p24;
    unsigned long cnt;
    long l16;
    long unused2;
    long unused3;
    long b;
    short w;

    w30 = 0xFFFF;
    p24 = 0;
    l16 = 0;
    o = t->l16;
    if (o->l220 & 0x01803000) {
        f_8C0A4A78(o);
        w = f_8C09DF02(o);
        if (w != -1) {
            o->w240 = w;
            f_8C06EDDC(o);
        } else if (o->w242 != 0xFFFF) {
            o->w240 = o->w242;
            o->w242 = 0xFFFF;
            f_8C06EDDC(o);
        }
    }
    if (o->l220 & 0x01E03C00) {
        if (t->w32 == 0) {
            f_8C0B1370(o, o->l1524);
        }
    }
    f_8C082712(o, t);
    o->in.b72 &= 31;
    if (o->mot.l8 & 0x49200) {
        f_8C0991BE(0, o, t);
    } else if ((o->fl[2] & 0x08000000) && !(o->fl2[0] & 32)) {
        f_8C0991BE(0, o, t);
    } else {
        o->in.b72 |= 32;
        o->w242 = 0xFFFF;
        st = &o->mot;
        b = o->in.b72;
        f_8C09E974(o);
        if (o->in.b72 & 1) {
            p24 = (char *)f_8C0BC976(o->l220, o->w234, o->b247);
            cnt = *(unsigned short *)p24;
            if (o->w236 < cnt) {
                p24 += 4;
                p24 += o->w236 * 4;
                p24 += 2;
                w30 = *(unsigned short *)p24;
                o->w1154 = w30;
            }
            o->in.l8 = (unsigned short *)f_8C096016(o->w234, o->l220, o->w1154);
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
                f_8C0950EE();
            }
            r = g_8C12B0B0[cmd](p, o, t);
            p += r & 15;
            if ((r & 240) == 32) {
                if (o->l220 & 0x600C00) {
                    f_8C0B162C(t);
                } else if (o->l220 & 0x01803000) {
                    f_8C0B1788(t);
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
        other = f_8C096792(o);
        other->b1001 |= o->b1001;
    }
    return;
}

/* where a fighter is out of: the screen (1-8), the stage (16-128), the stage and its size */
unsigned short f_8C0965A4(FTR *o)
{
    unsigned short r;

    r = 0;
    r = f_8C0966B2(o) | f_8C096722(o) | f_8C09660A(o);
    if (!(r & 240)) {
        o->in.b72 |= 8;
    }
    if (!(r & 15)) {
        o->in.b72 |= 16;
    }
    return r;
}

unsigned short f_8C09660A(FTR *o)
{
    unsigned short r;

    r = 0;
    if (o->y < g_8C2179A0.top - g_8C2179A0.h) {
        r |= 0x1000;
    }
    if (o->y > g_8C2179A0.bottom + g_8C2179A0.h) {
        r |= 0x2000;
    }
    if (o->x < g_8C2179A0.left - g_8C2179A0.w) {
        r |= 0x4000;
    }
    if (o->x > g_8C2179A0.right + g_8C2179A0.w) {
        r |= 0x8000;
    }
    return r;
}

unsigned short f_8C0966B2(FTR *o)
{
    unsigned short r;

    r = 0;
    if (o->y < g_8C2179A0.top) {
        r |= 16;
    }
    if (o->y > g_8C2179A0.bottom) {
        r |= 32;
    }
    if (o->x < g_8C2179A0.left) {
        r |= 64;
    }
    if (o->x > g_8C2179A0.right) {
        r |= 128;
    }
    return r;
}

unsigned short f_8C096722(FTR *o)
{
    unsigned short r;

    r = 0;
    if (o->y < g_8C27CAB4) {
        r |= 1;
    }
    if (o->y > g_8C27CAB6) {
        r |= 2;
    }
    if (o->x < g_8C27CAB8) {
        r |= 4;
    }
    if (o->x > g_8C27CABA) {
        r |= 8;
    }
    return r;
}

/* the fighter a helper belongs to */
FTR *f_8C096792(FTR *o)
{
    TASK *q;
    FTR *r;

    if (o->l220 & 0x01E00000) {
        q = f_8C0D0C60(o->l220, o->b1521);
        r = q->l16;
    } else {
        r = f_8C0A3806(o->l220);
    }
    return r;
}

TASK *f_8C0A377A(unsigned long fl);
TASK *f_8C0B16D4(TASK *parent, unsigned long fl, void (*fn)(TASK *t), short a, short b, FTR *o);
float f_8C08D170(unsigned long fl, unsigned char row);

/* make something that runs a script: a helper of a fighter's, in front of it or behind */
long f_8C0967F0(short act, short front, unsigned short kind, short a, short b, FTR *o)
{
    TASK *nt;
    FTR *n;
    TASK *parent;

    if (o->l220 & 0x01E08000) {
        parent = f_8C0D0C60(o->l220, o->b1521);
        if (front) {
            nt = f_8C0B16D4(parent, 0x01000000, f_8C096074, a, b, o);
        } else {
            nt = f_8C0B16D4(parent, 0x00800000, f_8C096074, a, b, o);
        }
    } else {
        parent = f_8C0A377A(o->l220);
        if (front) {
            nt = f_8C0B16D4(parent, 0x2000, f_8C096074, a, b, o);
        } else {
            nt = f_8C0B16D4(parent, 0x1000, f_8C096074, a, b, o);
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
            n->z = f_8C08D170(n->l220, n->b8);
            break;
        case 1:
            if (o->l220 & 0x300) {
                n->b8 = 130;
            } else {
                n->b8 = o->b8 | 128;
            }
            n->z = f_8C08D170(n->l220, n->b8);
            break;
        case 2:
            n->b8 = 3;
            n->z = f_8C08D170(n->l220, n->b8);
            break;
        case 3:
            n->b8 = 4;
            n->z = f_8C08D170(n->l220, n->b8);
            break;
        case 4:
            n->b8 = 5;
            n->z = f_8C08D170(n->l220, n->b8);
            break;
        case 5:
            n->b8 = 6;
            n->z = f_8C08D170(n->l220, n->b8);
            break;
        default:
            break;
        }
        f_8C06EDDC(n);
        return 1;
    }
    return 0;
}

/* the same for one that takes hits: it gets the task that ends it too */
TASK *f_8C0B13FC(TASK *parent, unsigned long fl, void (*end)(TASK *t), void (*fn)(TASK *t), short a, short b, FTR *o);

long f_8C096AB0(short act, short front, unsigned short kind, short a, short b, short c, FTR *o)
{
    TASK *nt;
    FTR *n;
    FTR *pf;
    TASK *parent;

    if (o->l220 & 0x01E08000) {
        parent = f_8C0D0C60(o->l220, o->b1521);
        if (front) {
            nt = f_8C0B13FC(parent, 0x00400000, f_8C095AA0, f_8C096074, a, b, o);
        } else {
            nt = f_8C0B13FC(parent, 0x00200000, f_8C095AA0, f_8C096074, a, b, o);
        }
    } else {
        parent = f_8C0A377A(o->l220);
        if (front) {
            nt = f_8C0B13FC(parent, 0x800, f_8C095AA0, f_8C096074, a, b, o);
        } else {
            nt = f_8C0B13FC(parent, 0x400, f_8C095AA0, f_8C096074, a, b, o);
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
            n->z = f_8C08D170(n->l220, n->b8);
            break;
        case 1:
            if (o->l220 & 0x300) {
                n->b8 = 130;
            } else {
                n->b8 = o->b8 | 128;
            }
            n->z = f_8C08D170(n->l220, n->b8);
            break;
        case 2:
            n->b8 = 3;
            n->z = f_8C08D170(n->l220, n->b8);
            break;
        case 3:
            n->b8 = 4;
            n->z = f_8C08D170(n->l220, n->b8);
            break;
        case 4:
            n->b8 = 5;
            n->z = f_8C08D170(n->l220, n->b8);
            break;
        case 5:
            n->b8 = 6;
            n->z = f_8C08D170(n->l220, n->b8);
            break;
        default:
            break;
        }
        n->fl2[2] |= 32;
        f_8C06EAE4(n);
        n->b1000 = 0;
        pf = parent->l16;
        n->b1001 = pf->b1000;
        return 1;
    }
    return 0;
}

/* the angle of a direction, in degrees, by its quarter */
float f_8C096DC2(float x, float y)
{
    long q;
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
        r = (float)(long)(atan(njAbs(y) / njAbs(x)) * 10430.3809f) * 0.0054931640625f;
        break;
    case 1:
        r = -((float)(long)(atan(njAbs(y) / njAbs(x)) * 10430.3809f) * 0.0054931640625f) + 180.0f;
        break;
    case 2:
        r = (float)(long)(atan(njAbs(y) / njAbs(x)) * 10430.3809f) * 0.0054931640625f + 180.0f;
        break;
    case 3:
        r = -((float)(long)(atan(njAbs(y) / njAbs(x)) * 10430.3809f) * 0.0054931640625f) + 360.0f;
        break;
    }
    return r;
}

/* an angle as the one in its first quarter */
float f_8C096F44(float a)
{
    long q;
    float r;

    q = 0;
    if (a <= 90.0f) {
        q = 0;
        r = a;
    } else if (a <= 180.0f) {
        q = 1;
        r = 180.0f - a;
    } else if (a <= 270.0f) {
        r = a + -180.0f;
        q = 2;
    } else if (a <= 320.0f) {
        q = 3;
        r = 360.0f - a;
    }
    return r;
}

/* its quarter */
long f_8C096FD6(float a)
{
    long q;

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
float f_8C097050(float a)
{
    float r;

    r = a;
    if (a >= 360.0f) {
        r = a - (float)((long)(a / 360.0f) * 360);
    }
    if (a < 0.0f) {
        r = a - (float)((long)(a / 360.0f) * 360) + 360.0f;
    }
    return r;
}

float njSqrt(float f);

/* set something going toward its target */
long f_8C0970C0(FTR *o, TASK *t)
{
    long unused;
    float speed;
    float v;
    float k;
    float dist;
    long fl;
    long l20;
    short tx;
    short ty;
    float dx;
    float dy;
    float vx;
    float vy;

    tx = o->tx;
    ty = o->ty;
    l20 = o->l104 << 1;
    speed = (float)(short)(l20 >> 16);
    speed += (float)(unsigned short)l20 / 65536.0f;
    dx = (float)(tx - o->x);
    dy = (float)(ty - o->y);
    if (dx == 0.0f && dy == 0.0f) {
        o->vx = 0;
        o->vy = 0;
    } else {
        dist = njSqrt(dx * dx + dy * dy);
        if (dist != 0.0f) {
            fl = o->b140;
            if (dist <= speed) {
                speed = dist;
            }
            k = speed / dist;
            vx = k * dx / 2.0f;
            vy = dy * k / 2.0f;
            if (fl & 2) {
                v = vx;
            } else {
                v = -vx;
            }
            o->vx = f_8C095156(v);
            if (fl & 1) {
                v = vy;
            } else {
                v = -vy;
            }
            o->vy = f_8C095156(v);
        } else {
            o->vx = 0;
            o->vy = 0x10000;
        }
    }
    o->ang = f_8C096DC2(dx, dy);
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

float njCos(long a);
float njSin(long a);

/* turn something toward its target, no more than it may turn at once */
long f_8C0972BC(FTR *o, TASK *t)
{
    long unused;
    float speed;
    float v;
    long fl;
    short tx;
    short ty;
    float dx;
    float dy;
    long l36;
    float dist;
    float want;
    float d[2];
    float a16;
    float hi;
    float lo;
    long unused2;
    long q;

    q = 0;
    tx = o->tx;
    ty = o->ty;
    l36 = o->l104 << 1;
    speed = (float)(short)(l36 >> 16);
    speed += (float)(unsigned short)l36 / 65536.0f;
    dx = (float)(tx - o->x);
    dy = (float)(ty - o->y);
    want = f_8C096DC2(dx, dy);
    d[0] = o->ang - want;
    d[1] = want - o->ang;
    hi = f_8C097050(o->ang + o->turn2);
    if (want <= hi) {
        lo = f_8C097050(o->ang + o->turn);
        if (want <= lo) {
            dist = njSqrt(dx * dx + dy * dy);
            if (dist != 0.0f) {
                fl = o->b140;
                if (dist <= speed) {
                    speed = dist;
                }
                if (fl & 2) {
                    v = dx / dist * speed / 2.0f;
                } else {
                    v = -(dx / dist * speed / 2.0f);
                }
                o->vx = f_8C095156(v);
                if (fl & 1) {
                    v = dy / dist * speed / 2.0f;
                } else {
                    v = -(dy / dist * speed / 2.0f);
                }
                o->vy = f_8C095156(v);
            } else {
                o->vx = 0;
                o->vy = 0x10000;
            }
            o->ang = f_8C096DC2(dx, dy);
        } else {
            a16 = f_8C096F44(lo);
            q = f_8C096FD6(lo);
            dx = speed * njCos((long)a16);
            dy = speed * njSin((long)a16);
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
            o->vx = f_8C095156(v);
            if (fl & 1) {
                v = dy;
            } else {
                v = -dy;
            }
            o->vy = f_8C095156(v);
            o->ang = lo;
        }
    }
    hi = f_8C097050(o->ang - o->turn2);
    if (hi <= want) {
        lo = f_8C097050(o->ang - o->turn);
        if (lo <= want) {
            dist = njSqrt(dx * dx + dy * dy);
            if (dist != 0.0f) {
                fl = o->b140;
                if (dist <= speed) {
                    speed = dist;
                }
                if (fl & 2) {
                    v = dx / dist * speed / 2.0f;
                } else {
                    v = -(dx / dist * speed / 2.0f);
                }
                o->vx = f_8C095156(v);
                if (fl & 1) {
                    v = dy / dist * speed / 2.0f;
                } else {
                    v = -(dy / dist * speed / 2.0f);
                }
                o->vy = f_8C095156(v);
            } else {
                o->vx = 0;
                o->vy = 0x10000;
            }
            o->ang = f_8C096DC2(dx, dy);
        } else {
            a16 = f_8C096F44(lo);
            q = f_8C096FD6(lo);
            dx = speed * njCos((long)a16);
            dy = speed * njSin((long)a16);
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
            o->vx = f_8C095156(v);
            if (fl & 1) {
                v = dy;
            } else {
                v = -dy;
            }
            o->vy = f_8C095156(v);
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
extern LIMITS g_8C217998;       /* the stage's limits for these */
TASK *f_8C0A37B8(unsigned long fl);
extern long (*g_8C131A70[])(FTR *o);

/* going down and within m of the bottom (of the stage or of the screen) */
long f_8C097924(FTR *o, short stage, unsigned short m)
{
    if (o->vy < 0) {
        if (stage) {
            if (o->y >= g_8C217998.bottom - m) {
                return 1;
            }
        } else {
            if (o->y >= g_8C27CA80.bottom - m) {
                return 1;
            }
        }
    }
    return 0;
}

/* within m of the edge behind it */
long f_8C09798E(FTR *o, short stage, unsigned short m)
{
    if (o->b140 & 2) {
        if (stage) {
            if (o->x <= g_8C217998.left + m) {
                return 1;
            }
        } else {
            if (o->x <= g_8C27CA80.left + m) {
                return 1;
            }
        }
    } else {
        if (stage) {
            if (o->x >= g_8C217998.right - m) {
                return 1;
            }
        } else {
            if (o->x >= g_8C27CA80.right - m) {
                return 1;
            }
        }
    }
    return 0;
}

/* within m of the edge ahead */
long f_8C097A48(FTR *o, short stage, unsigned short m)
{
    if (o->b140 & 2) {
        if (stage) {
            if (o->x >= g_8C217998.right - m) {
                return 1;
            }
        } else {
            if (o->x >= g_8C27CA80.right - m) {
                return 1;
            }
        }
    } else {
        if (stage) {
            if (o->x <= g_8C217998.left + m) {
                return 1;
            }
        } else {
            if (o->x <= g_8C27CA80.left + m) {
                return 1;
            }
        }
    }
    return 0;
}

/* going up and within m of the top */
long f_8C097B00(FTR *o, short stage, unsigned short m)
{
    if (o->vy > 0) {
        if (stage) {
            if (o->y <= g_8C217998.top + m) {
                return 1;
            }
        } else {
            if (o->y <= g_8C27CA80.top + m) {
                return 1;
            }
        }
    }
    return 0;
}

/* the other fighter is between it and a point ahead */
long f_8C097B6A(FTR *o, unsigned short *p)
{
    short w14;
    short d;
    TASK *t;
    FTR *other;
    short unused;
    short x;

    w14 = *p++;
    d = (float)*p++ * o->scale;
    t = f_8C0A37B8(o->l220);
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
long f_8C097C3E(FTR *o, unsigned short *p)
{
    short w54;
    short d;
    TASK *t;
    FTR *other;
    short dist;
    char unused[40];

    w54 = *p++;
    d = (float)*p++ * o->scale;
    t = f_8C0A37B8(o->l220);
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
long f_8C097D08(FTR *o, unsigned short act)
{
    if (act != 0xFFFF) {
        o->w242 = act;
    } else {
        o->in.b72 |= 4;
    }
    return 1;
}

long f_8C097D4C(FTR *o, long n)
{
    long r;

    r = g_8C131A70[n](o);
    return 1;
}

/* compare two numbers the way a script asks */
long f_8C097D7C(long a, long b, long op)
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

void f_8C0825E4(unsigned short n, MOTST *st);

/* ---- the script's commands: each gets where its arguments are, the thing and its task, and
 * says how many words it used (and, from 16 up, that the script stops here) ---- */

/* the action to take next */
long f_8C097E38(unsigned short *p, FTR *o, TASK *t)
{
    o->w242 = *p;
    return 1;
}

long f_8C097E5A(unsigned short *p, FTR *o, TASK *t)
{
    MOTST *st;

    if (o->in.b72 & 2) {
        st = &o->mot;
        f_8C0825E4(*p, st);
    }
    return 1;
}

/* make a helper */
long f_8C097EA0(unsigned short *p, FTR *o, TASK *t)
{
    short act;
    short front;
    unsigned short kind;
    short a;
    short b;
    short unused;

    if (o->in.b72 & 2) {
        act = *p++;
        front = *p++;
        kind = *p++;
        a = (float)*p++ * o->scale;
        b = (float)*p++ * o->scale2;
        f_8C0967F0(act, front, kind, a, b, o);
    }
    return 5;
}

/* make one that takes hits */
long f_8C097F58(unsigned short *p, FTR *o, TASK *t)
{
    short act;
    short front;
    unsigned short kind;
    short a;
    short b;
    short c;

    if (o->in.b72 & 2) {
        act = *p++;
        front = *p++;
        kind = *p++;
        a = (float)*p++ * o->scale;
        b = (float)*p++ * o->scale2;
        c = *p++;
        f_8C096AB0(act, front, kind, a, b, c, o);
    }
    return 6;
}

/* what the script waits for: which, and its number */
long f_8C098024(unsigned short *p, FTR *o, TASK *t)
{
    o->in.l32 |= 1;
    o->in.w36[0] = *p++;
    return 1;
}

long f_8C09805A(unsigned short *p, FTR *o, TASK *t)
{
    o->in.l32 |= 2;
    o->in.w36[1] = *p++;
    return 1;
}

long f_8C098094(unsigned short *p, FTR *o, TASK *t)
{
    o->in.l32 |= 4;
    o->in.w36[2] = *p++;
    return 1;
}

long f_8C0980CE(unsigned short *p, FTR *o, TASK *t)
{
    o->in.l32 |= 8;
    o->in.w36[3] = *p++;
    return 1;
}

long f_8C098104(unsigned short *p, FTR *o, TASK *t)
{
    return 0;
}

void f_8C0DB530(unsigned long port, short n);

long f_8C09811A(unsigned short *p, FTR *o, TASK *t)
{
    short n;

    n = *p++;
    f_8C0DB530((o->l220 & 12) >> 2, n);
    return 1;
}

long f_8C098160(unsigned short *p, FTR *o, TASK *t)
{
    o->in.l32 |= 16;
    o->in.w36[4] = *p++;
    return 1;
}

extern unsigned long g_8C35AB38[];  /* debug switches: 0x800 draw what the scripts test */
void f_8C093654(float w, unsigned long col, long a, float *pts, float z, long n);

/* wait for the other fighter between here and a point ahead (the test is made elsewhere;
 * here only the debug drawing of the stretch) */
long f_8C098196(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    short d;
    TASK *tk;
    FTR *other;
    long unused;
    float pt[10];
    short x;

    o->in.l128[0] |= 1;
    o->in.l136[0] = p;
    act = *p++;
    d = (float)*p++ * o->scale;
    tk = f_8C0A37B8(o->l220);
    other = tk->l16;
    if (o->b140 & 2) {
        x = o->x + d;
    } else {
        x = o->x - d;
    }
    if (g_8C35AB38[0] & 0x800) {
        pt[0] = (float)o->x;
        pt[2] = (float)o->x;
        pt[4] = (float)x;
        pt[6] = (float)x;
        pt[8] = (float)o->x;
        pt[1] = (float)g_8C2179A0.top;
        pt[3] = (float)g_8C2179A0.bottom;
        pt[5] = (float)g_8C2179A0.bottom;
        pt[7] = (float)g_8C2179A0.top;
        pt[9] = (float)g_8C2179A0.top;
        f_8C093654(1.0f, 0xFFFF00, 0, pt, o->z, 5);
    }
    return 2;
}

/* take an action once the other fighter is that far ahead */
long f_8C098320(unsigned short *p, FTR *o, TASK *t)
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
    tk = f_8C0A37B8(o->l220);
    other = tk->l16;
    if (o->b140 & 2) {
        dist = other->x - o->x;
    } else {
        dist = o->x - other->x;
    }
    if (d < 0) {
        if (dist <= d) {
            f_8C097D08(o, act);
        }
    } else {
        if (dist >= d) {
            f_8C097D08(o, act);
        }
    }
    if (g_8C35AB38[0] & 0x800) {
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
        f_8C093654(1.0f, 0xFFFF00, 0, pt, o->z, 5);
    }
    return 2;
}

long f_8C098510(unsigned short *p, FTR *o, TASK *t)
{
    o->in.w16[0] = 0;
    return 0;
}

FTR *f_8C0A3836(unsigned long fl);

/* put it at a place counted from its owner, the way the owner faces */
long f_8C098530(unsigned short *p, FTR *o, TASK *t)
{
    short dx;
    short dy;
    FTR *own;

    dx = (float)*p++ * o->scale;
    dy = (float)*p++ * o->scale2;
    own = f_8C096792(o);
    if (own->b140 & 2) {
        o->x = own->x + o->in.l0 + dx;
        o->l72 = 0;
    } else {
        o->x = own->x - o->in.l0 - dx;
        o->l72 = 0;
    }
    if (own->b140 & 1) {
        o->y = own->y + o->in.l4 + dy;
        o->l76 = 0;
    } else {
        o->y = own->y - o->in.l4 - dy;
        o->l76 = 0;
    }
    o->w60 = o->x;
    o->w62 = o->y;
    o->in.b72 |= 128;
    return 2;
}

/* the same from the other fighter */
long f_8C098664(unsigned short *p, FTR *o, TASK *t)
{
    short dx;
    short dy;
    long unused;
    FTR *own;

    dx = (float)*p++ * o->scale;
    dy = (float)*p++ * o->scale2;
    own = f_8C0A3836(o->l220);
    if (own->b140 & 2) {
        o->x = own->x + o->in.l0 + dx;
        o->l72 = 0;
    } else {
        o->x = own->x - o->in.l0 - dx;
        o->l72 = 0;
    }
    if (own->b140 & 1) {
        o->y = own->y + o->in.l4 + dy;
        o->l76 = 0;
    } else {
        o->y = own->y - o->in.l4 - dy;
        o->l76 = 0;
    }
    o->w60 = o->x;
    o->w62 = o->y;
    o->in.b72 |= 128;
    return 2;
}

void f_8C0B6DB0(unsigned long fl, long a, long b, long c, long d, long e);
short f_8C083904(MOTST *st);

long f_8C09879C(unsigned short *p, FTR *o, TASK *t)
{
    if (o->in.b72 & 2) {
        o->in.b72 |= 64;
    }
    return 0;
}

long f_8C0987CC(unsigned short *p, FTR *o, TASK *t)
{
    o->in.w62 = *p++;
    o->in.w62 |= 0xF000;
    return 1;
}

/* call one of the game's own routines, the first time through */
long f_8C098804(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short n;

    if (o->in.b72 & 2) {
        n = *p++;
        f_8C097D4C(o, n);
    }
    return 1;
}

/* the same every frame */
long f_8C098846(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short n;

    n = *p++;
    f_8C097D4C(o, n);
    return 1;
}

long f_8C09887A(unsigned short *p, FTR *o, TASK *t)
{
    long a;
    long b;
    long c;
    long d;

    if (o->in.b72 & 2) {
        a = *p++;
        b = *p++;
        c = *p++;
        d = *p++;
        f_8C0B6DB0(o->l220, a, b, c, d, 0);
        o->fl2[0] |= 0x200;
    }
    return 4;
}

long f_8C098912(unsigned short *p, FTR *o, TASK *t)
{
    o->fl2[0] &= ~0x200;
    return 0;
}

long f_8C09893C(unsigned short *p, FTR *o, TASK *t)
{
    o->w932 |= 16;
    return 0;
}

long f_8C098960(unsigned short *p, FTR *o, TASK *t)
{
    o->w932 &= ~16;
    return 0;
}

long f_8C098988(unsigned short *p, FTR *o, TASK *t)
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

long f_8C0989C8(unsigned short *p, FTR *o, TASK *t)
{
    return 1;
}

/* take an action once its motion has reached a frame */
long f_8C0989DE(unsigned short *p, FTR *o, TASK *t)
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
    if (f_8C083904(st)) {
        if (n <= st->b19) {
            f_8C097D08(o, act);
        }
    }
    return 2;
}

/* take an action on a frame with one of these marks */
long f_8C098A54(unsigned short *p, FTR *o, TASK *t)
{
    MOTST *st;
    unsigned short act;
    unsigned short n;

    act = *p++;
    n = *p++;
    st = &o->mot;
    if (o->mot.b25 & n) {
        f_8C097D08(o, act);
    }
    return 2;
}

/* eight waits of one kind, each with its own slot: two numbers and a height */
long f_8C098AAE(unsigned short *p, FTR *o, TASK *t)
{
    o->in.t[1].a = *p++;
    o->in.t[1].b = *p++;
    o->in.t[1].c = (float)*p++ * o->scale2;
    o->in.w124 |= 2;
    return 3;
}

long f_8C098B1C(unsigned short *p, FTR *o, TASK *t)
{
    o->in.t[5].a = *p++;
    o->in.t[5].b = *p++;
    o->in.t[5].c = (float)*p++ * o->scale2;
    o->in.w124 |= 32;
    return 3;
}

long f_8C098B8A(unsigned short *p, FTR *o, TASK *t)
{
    o->in.t[3].a = *p++;
    o->in.t[3].b = *p++;
    o->in.t[3].c = (float)*p++ * o->scale2;
    o->in.w124 |= 8;
    return 3;
}

long f_8C098BF8(unsigned short *p, FTR *o, TASK *t)
{
    o->in.t[7].a = *p++;
    o->in.t[7].b = *p++;
    o->in.t[7].c = (float)*p++ * o->scale2;
    o->in.w124 |= 128;
    return 3;
}

long f_8C098C68(unsigned short *p, FTR *o, TASK *t)
{
    o->in.t[2].a = *p++;
    o->in.t[2].b = *p++;
    o->in.t[2].c = (float)*p++ * o->scale2;
    o->in.w124 |= 4;
    return 3;
}

long f_8C098CD6(unsigned short *p, FTR *o, TASK *t)
{
    o->in.t[6].a = *p++;
    o->in.t[6].b = *p++;
    o->in.t[6].c = (float)*p++ * o->scale2;
    o->in.w124 |= 64;
    return 3;
}

long f_8C098D44(unsigned short *p, FTR *o, TASK *t)
{
    o->in.t[0].a = *p++;
    o->in.t[0].b = *p++;
    o->in.t[0].c = (float)*p++ * o->scale2;
    o->in.w124 |= 1;
    return 3;
}

long f_8C098DB2(unsigned short *p, FTR *o, TASK *t)
{
    o->in.t[4].a = *p++;
    o->in.t[4].b = *p++;
    o->in.t[4].c = (float)*p++ * o->scale2;
    o->in.w124 |= 16;
    return 3;
}

/* take an action once it has run that many frames */
long f_8C098E20(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    unsigned short n;

    act = *p++;
    n = *p++;
    if (o->in.w16[0] >= n) {
        f_8C097D08(o, act);
    }
    return 2;
}

/* take an action if its owner was hit */
long f_8C098E74(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    FTR *own;

    act = *p++;
    own = f_8C096792(o);
    if (own->fl2[0] & 32) {
        f_8C097D08(o, act);
    }
    return 1;
}

/* take an action when two of its numbers compare as asked */
long f_8C098EC4(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    unsigned short w52;
    unsigned short opx;
    unsigned short opy;
    short dx;
    short dy;
    short rx;
    short ry;
    float pt[10];

    rx = 0;
    ry = 0;
    act = *p++;
    w52 = *p++;
    opx = *p++;
    dx = (float)*p++ * o->scale;
    opy = *p++;
    dy = (float)*p++ * o->scale2;
    rx = f_8C097D7C(o->in.w64, dx, opx);
    ry = f_8C097D7C(o->in.w66, dy, opy);
    if (rx && ry) {
        f_8C097D08(o, act);
    }
    if (g_8C35AB38[0] & 0x800) {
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
        f_8C093654(1.0f, 0xFFFF00, 0, pt, o->z, 5);
    }
    return 6;
}

/* take an action when it is out of the stage, or of the screen */
long f_8C0990E4(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    short stage;
    unsigned long r;

    r = 0;
    act = *p++;
    stage = *p++;
    if (stage) {
        r = f_8C0966B2(o);
        if (r) {
            f_8C097D08(o, act);
        }
    } else {
        r = f_8C096722(o);
        if (r) {
            f_8C097D08(o, act);
        }
    }
    return 2;
}

/* the script waits here until next frame */
long f_8C099166(unsigned short *p, FTR *o, TASK *t)
{
    o->in.l12 = p;
    if (o->in.b72 & 4) {
        f_8C095FD6(o);
    } else {
        o->in.b72 &= ~2;
    }
    return 16;
}

void f_8C082616(FTR *o, TASK *t);
void f_8C0844FC(FTR *o, MOTST *st, unsigned char fl);
void f_8C084A34(char *x);
void f_8C0824B8(FTR *o);
void f_8C08258C(FTR *o);
void f_8C08D898(FTR *o);
void f_8C076808(FTR *o);
void f_8C0B1804(FTR *o);
void f_8C078F80(FTR *o);
void f_8C079230(FTR *o);

/* a frame of something that runs a script: move it, play its motion, and unless it has
 * left, draw it and let it hit */
long f_8C0991BE(unsigned short *p, FTR *o, TASK *t)
{
    short dx;
    short dy;
    FTR *own;
    unsigned short w;

    if (o->l220 & 0x01402800) {
        own = f_8C096792(o);
        if (own->fl[2] & 0x08000000) {
            o->mot.l8 |= 0x18000;
        } else {
            o->mot.l8 &= 0xFFFE7FFF;
        }
    }
    f_8C082616(o, t);
    dx = o->x - o->in.w68;
    dy = o->y - o->in.w70;
    o->in.w64 += dx;
    o->in.w66 += dy;
    f_8C0844FC(o, &o->mot, o->b140);
    f_8C084A34(&o->x1528[0]);
    if (o->l220 & 0x01E03C00) {
        o->in.w74 = f_8C0965A4(o);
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
        f_8C0965A4(o);
        f_8C0824B8(o);
        f_8C08258C(o);
        f_8C08D898(o);
        f_8C076808(o);
        f_8C0B1804(o);
        f_8C078F80(o);
        f_8C079230(o);
        return 0;
    }
    return 0;
}

/* take an action when its speed passes a value: across down to it, up to it; then up and down */
long f_8C0993B6(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    long v;

    act = *p++;
    v = *p << 16;
    if (o->vx <= v) {
        f_8C097D08(o, act);
    }
    return 2;
}

long f_8C099404(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    long v;

    act = *p++;
    v = *p << 16;
    if (o->vx >= v) {
        f_8C097D08(o, act);
    }
    return 2;
}

long f_8C099450(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    long v;

    act = *p++;
    v = *p << 16;
    if (o->vy <= v) {
        f_8C097D08(o, act);
    }
    return 2;
}

long f_8C09949C(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    long v;

    act = *p++;
    v = *p << 16;
    if (o->vy >= v) {
        f_8C097D08(o, act);
    }
    return 2;
}

/* one of four actions, each with its chance out of 256 */
long f_8C0994E8(unsigned short *p, FTR *o, TASK *t)
{
    short no[4];
    short w[4];
    unsigned short v;
    short r;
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
    r = rand() * 0.0078125f;
    v = 0;
    for (i = 0; i < 4; i++) {
        v += w[i];
        if ((unsigned long)r <= (short)v) {
            break;
        }
    }
    v = i & 3;
    o->w242 = no[v];
    return 6;
}

FTR *f_8C0D0514(unsigned long fl, short n);
void f_8C0DC65A(FTR *o, unsigned long v);

/* give an action to one of its owner's other helpers */
long f_8C0995EE(unsigned short *p, FTR *o, TASK *t)
{
    short n;
    short act;
    FTR *q;

    if (o->in.b72 & 2) {
        n = *p++;
        act = *p++;
        q = f_8C0D0514(o->l220, n);
        q->w242 = act;
    }
    return 2;
}

long f_8C099654(unsigned short *p, FTR *o, TASK *t)
{
    if (o->l220 & 0x01E73C00) {
        return 32;
    }
    return 0;
}

long f_8C099684(unsigned short *p, FTR *o, TASK *t)
{
    FTR *own;

    if (o->l220 & 0x01E03C00) {
        own = f_8C096792(o);
        own->b247 = *p++;
        own->fl2[0] |= 64;
    } else {
        o->b247 = *p++;
        o->fl2[0] |= 64;
    }
    return 1;
}

long f_8C099704(unsigned short *p, FTR *o, TASK *t)
{
    FTR *own;
    FTR *who;
    unsigned long v;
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
            who = f_8C0A3836(o->l220);
            break;
        }
        if (o->l220 & 0x01E03C00) {
            own = f_8C096792(who);
            f_8C0DC65A(own, v);
        } else {
            f_8C0DC65A(who, v);
        }
    }
    return 3;
}

/* put it at a height counted from the bottom of the stage, or of the screen */
long f_8C0997CC(unsigned short *p, FTR *o, TASK *t)
{
    short y;
    short stage;
    long l0;

    stage = *p++;
    y = *p++ * o->scale2;
    if (stage) {
        o->y = g_8C217998.bottom + y;
    } else {
        o->y = g_8C27CA80.bottom + y;
    }
    o->l76 = 0;
    return 2;
}

/* its four numbers: set, add, take away, and take an action on a comparison */
long f_8C099846(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short i;
    short v;

    i = *p++;
    v = *p++;
    o->in.w22[i] = v;
    return 2;
}

long f_8C099886(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short i;
    short v;

    i = *p++;
    v = *p++;
    o->in.w22[i] += v;
    return 2;
}

long f_8C0998CA(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short i;
    short v;

    i = *p++;
    v = *p++;
    o->in.w22[i] -= v;
    return 2;
}

long f_8C09990E(unsigned short *p, FTR *o, TASK *t)
{
    short no;
    unsigned short i;
    unsigned short a;
    unsigned short b;
    unsigned short r;

    r = 0;
    no = *p++;
    i = *p++;
    a = *p++;
    b = *p++;
    if (r = f_8C097D7C(o->in.w22[i], a, b)) {
        f_8C097D08(o, no);
    }
    return 4;
}

/* take an action on a mark of its owner's motion */
long f_8C0999A8(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    FTR *own;

    act = *p++;
    own = f_8C096792(o);
    if (own->mot.l8 & 16) {
        f_8C097D08(o, act);
    }
    return 1;
}

long f_8C0999F8(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    FTR *own;

    act = *p++;
    own = f_8C096792(o);
    if (own->mot.l8 & 32) {
        f_8C097D08(o, act);
    }
    return 1;
}

/* the same on its owner's numbers */
long f_8C099A48(unsigned short *p, FTR *o, TASK *t)
{
    FTR *own;
    unsigned short i;
    short v;

    i = *p++;
    v = *p++;
    own = f_8C096792(o);
    own->in.w22[i] = v;
    return 2;
}

long f_8C099A9C(unsigned short *p, FTR *o, TASK *t)
{
    FTR *own;
    unsigned short i;
    short v;

    i = *p++;
    v = *p++;
    own = f_8C096792(o);
    own->in.w22[i] += v;
    return 2;
}

long f_8C099AF4(unsigned short *p, FTR *o, TASK *t)
{
    FTR *own;
    unsigned short i;
    short v;

    i = *p++;
    v = *p++;
    own = f_8C096792(o);
    own->in.w22[i] -= v;
    return 2;
}

long f_8C099B4C(unsigned short *p, FTR *o, TASK *t)
{
    FTR *own;
    short no;
    unsigned short i;
    unsigned short a;
    unsigned short b;
    unsigned short r;

    r = 0;
    no = *p++;
    i = *p++;
    a = *p++;
    b = *p++;
    own = f_8C096792(o);
    if (r = f_8C097D7C(own->in.w22[i], a, b)) {
        f_8C097D08(o, no);
    }
    return 4;
}

void f_8C0A4B3C(FTR *o);

/* put it at a place: from the corner of the stage or of the screen, from where it is, and
 * both again the way it faces */
long f_8C099BF4(unsigned short *p, FTR *o, TASK *t)
{
    short stage;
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
                o->x = g_8C217998.left + dx;
                o->y = g_8C217998.bottom - dy;
                o->l72 = 0;
                o->l76 = 0;
            } else {
                o->x = g_8C27CA80.left + dx;
                o->y = g_8C27CA80.bottom - dy;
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
                    o->x = g_8C217998.left + dx;
                } else {
                    o->x = g_8C217998.right - dx;
                }
                if (o->b140 & 1) {
                    o->y = g_8C217998.top + dy;
                } else {
                    o->y = g_8C217998.bottom - dy;
                }
                o->l72 = 0;
                o->l76 = 0;
            } else {
                if (o->b140 & 2) {
                    o->x = g_8C27CA80.left + dx;
                } else {
                    o->x = g_8C27CA80.right - dx;
                }
                if (o->b140 & 1) {
                    o->y = g_8C27CA80.top + dy;
                } else {
                    o->y = g_8C27CA80.bottom - dy;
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

long f_8C099E34(unsigned short *p, FTR *o, TASK *t)
{
    if (o->in.b72 & 2) {
        f_8C0A4B3C(o);
    }
    return 0;
}

/* take an action on a frame of its owner's motion with one of these marks */
long f_8C099E6C(unsigned short *p, FTR *o, TASK *t)
{
    FTR *own;
    long unused;
    unsigned short act;
    unsigned short n;

    act = *p++;
    n = *p++;
    own = f_8C096792(o);
    if (own->mot.b25 & n) {
        f_8C097D08(o, act);
    }
    return 2;
}

/* put it where its owner or the other fighter is, across and up, each its own way */
long f_8C099ED0(unsigned short *p, FTR *o, TASK *t)
{
    short w34;
    short w32;
    long unused;
    short kx;
    short ky;
    short d;
    short mid;
    short midy;
    short unused2;
    long unused3;
    long unused4;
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
            own = f_8C096792(o);
            o->x = own->x;
            o->l72 = 0;
            break;
        case 2:
            other = f_8C0A3836(o->l220);
            o->x = other->x;
            o->l72 = 0;
            break;
        case 3:
            own = f_8C096792(o);
            if (o->b140 & 2) {
                o->x += -own->y + 672;
            } else {
                o->x -= -own->y + 672;
            }
            o->l72 = 0;
            break;
        case 4:
            mid = (g_8C217998.right - g_8C217998.left) / 2;
            d = mid - o->x;
            o->x = mid + d;
            o->l72 = 0;
            break;
        }
        switch (ky) {
        case 0:
            break;
        case 1:
            own = f_8C096792(o);
            o->y = own->y;
            o->l76 = 0;
            break;
        case 2:
            other = f_8C0A3836(o->l220);
            o->y = other->y;
            o->l76 = 0;
            break;
        case 3:
            own = f_8C096792(o);
            if (own->b140 & 2) {
                o->y += own->x - g_8C27CAB8;
            } else {
                o->y += g_8C27CABA - own->x;
            }
            o->l76 = 0;
            break;
        case 4:
            midy = (g_8C217998.bottom - g_8C217998.top) / 2;
            d = midy - o->y;
            o->y = midy + d;
            o->l76 = 0;
            break;
        }
    }
    return 4;
}

/* end the script */
long f_8C09A126(unsigned short *p, FTR *o, TASK *t)
{
    o->in.b72 |= 4;
    return 0;
}

/* how it moves toward its target: its speed; with how it speeds up; with a limit */
long f_8C09A14A(unsigned short *p, FTR *o, TASK *t)
{
    short a;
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

long f_8C09A210(unsigned short *p, FTR *o, TASK *t)
{
    short a;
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

long f_8C09A2E8(unsigned short *p, FTR *o, TASK *t)
{
    short a;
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
long f_8C09A3C0(unsigned short *p, FTR *o, TASK *t)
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

long f_8C09A48C(unsigned short *p, FTR *o, TASK *t)
{
    o->w132 = *p++;
    o->w134 = *p++;
    return 2;
}

/* go toward a point counted from its owner, or from the other fighter; then the same
 * turning toward it */
long f_8C09A4C6(unsigned short *p, FTR *o, TASK *t)
{
    FTR *who;
    long unused1[4];
    long fl;
    long unused2;
    short x;
    short y;
    long unused3[2];

    who = f_8C096792(o);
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
    f_8C0970C0(o, t);
    return 0;
}

long f_8C09A5D0(unsigned short *p, FTR *o, TASK *t)
{
    FTR *who;
    long unused1[3];
    long fl;
    long unused2;
    short x;
    short y;
    long unused3[2];

    who = f_8C0A3836(o->l220);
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
    f_8C0970C0(o, t);
    return 0;
}

long f_8C09A6E0(unsigned short *p, FTR *o, TASK *t)
{
    FTR *who;
    long unused1[5];
    long fl;
    short x;
    short y;
    long unused3[4];

    who = f_8C096792(o);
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
    f_8C0972BC(o, t);
    return 0;
}

long f_8C09A7E8(unsigned short *p, FTR *o, TASK *t)
{
    FTR *who;
    long unused1[5];
    long fl;
    short x;
    short y;
    long unused3[4];

    who = f_8C0A3836(o->l220);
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
    f_8C0972BC(o, t);
    return 0;
}

void f_8C0B11FE(unsigned long fl, long n, unsigned long fl2);

long f_8C09A8F8(unsigned short *p, FTR *o, TASK *t)
{
    short n;

    n = *p++;
    o->b927 |= (unsigned char)n;
    return 1;
}

long f_8C09A92C(unsigned short *p, FTR *o, TASK *t)
{
    short n;

    n = *p++;
    o->b927 &= ~n;
    return 1;
}

/* take an action if it was made with a number that small */
long f_8C09A962(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    unsigned short n;

    act = *p++;
    n = *p++;
    if (o->b1520 <= n) {
        f_8C097D08(o, act);
    }
    return 2;
}

/* change sides: it is now the other player's */
long f_8C09A9B8(unsigned short *p, FTR *o, TASK *t)
{
    TASK *tk;
    FTR *other;
    long unused[4];

    tk = f_8C0A37B8(o->l220);
    other = tk->l16;
    if (o->l220 & 0x600C00) {
        f_8C0B11FE(o->l220, o->b1508, other->l220);
    } else {
        o->l220 = (o->l220 & ~12) | (other->l220 & 12);
    }
    return 0;
}

/* take an action when its owner's body is within a box around a point ahead (or is not) */
long f_8C09AA3C(unsigned short *p, FTR *o, TASK *t)
{
    long unused;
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
    own = f_8C096792(o);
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
        f_8C097D08(o, act);
    } else if (k == 1 && r == 0) {
        f_8C097D08(o, act);
    }
    if (g_8C35AB38[0] & 0x800) {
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
        f_8C093654(1.0f, 0xFFFF00, 0, pt, o->z, 5);
    }
    return 6;
}

/* the same with the other fighter's body */
long f_8C09AE84(unsigned short *p, FTR *o, TASK *t)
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
    tk = f_8C0A37B8(o->l220);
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
        f_8C097D08(o, act);
    } else if (k == 1 && r == 0) {
        f_8C097D08(o, act);
    }
    if (g_8C35AB38[0] & 0x800) {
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
        f_8C093654(1.0f, 0xFFFF00, 0, pt, o->z, 5);
    }
    return 6;
}

long f_8C09B1AC(unsigned short *p, FTR *o, TASK *t)
{
    o->in.l32 |= 32;
    o->in.w36[5] = *p++;
    return 1;
}

long f_8C09B1E2(unsigned short *p, FTR *o, TASK *t)
{
    o->in.l32 |= 64;
    o->in.w36[6] = *p++;
    return 1;
}

long f_8C09B218(unsigned short *p, FTR *o, TASK *t)
{
    o->in.l32 |= 128;
    o->in.w36[7] = *p++;
    return 1;
}

/* take an action when its owner is between it and a point ahead */
long f_8C09B250(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    short d;
    FTR *own;
    long unused;
    float pt[10];
    short x;

    act = *p++;
    d = (float)*p++ * o->scale;
    own = f_8C096792(o);
    if (o->b140 & 2) {
        x = o->x + d;
    } else {
        x = o->x - d;
    }
    if (x < o->x) {
        if (x <= own->x && o->x >= own->x) {
            f_8C097D08(o, act);
        }
    } else {
        if (o->x <= own->x && x >= own->x) {
            f_8C097D08(o, act);
        }
    }
    if (g_8C35AB38[0] & 0x800) {
        pt[0] = (float)o->x;
        pt[2] = (float)o->x;
        pt[4] = (float)x;
        pt[6] = (float)x;
        pt[8] = (float)o->x;
        pt[1] = (float)g_8C2179A0.top;
        pt[3] = (float)g_8C2179A0.bottom;
        pt[5] = (float)g_8C2179A0.bottom;
        pt[7] = (float)g_8C2179A0.top;
        pt[9] = (float)g_8C2179A0.top;
        f_8C093654(1.0f, 0xFFFF00, 0, pt, o->z, 5);
    }
    return 2;
}

/* take an action when its owner is that far ahead (or, with a negative distance, that near) */
long f_8C09B3F4(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short act;
    short d;
    FTR *own;
    short dist;
    float pt[10];

    act = *p++;
    d = (float)*p++ * o->scale;
    own = f_8C096792(o);
    if (o->b140 & 2) {
        dist = own->x - o->x;
    } else {
        dist = o->x - own->x;
    }
    if (d < 0) {
        if (dist <= d) {
            f_8C097D08(o, act);
        }
    } else {
        if (dist >= d) {
            f_8C097D08(o, act);
        }
    }
    if (g_8C35AB38[0] & 0x800) {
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
        f_8C093654(1.0f, 0xFFFF00, 0, pt, o->z, 5);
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
SIDE *f_8C0A36EA(unsigned long fl);

long f_8C09B58C(unsigned short *p, FTR *o, TASK *t)
{
    SIDE *s;

    s = f_8C0A36EA(o->l220);
    s->w32 |= *p++;
    return 1;
}

long f_8C09B5D0(unsigned short *p, FTR *o, TASK *t)
{
    SIDE *s;

    s = f_8C0A36EA(o->l220);
    s->w34 |= *p++;
    return 1;
}

long f_8C09B614(unsigned short *p, FTR *o, TASK *t)
{
    SIDE *s;
    unsigned short act;
    unsigned short n;

    act = *p++;
    n = *p++;
    s = f_8C0A36EA(o->l220);
    if (s->w30 & n) {
        f_8C097D08(o, act);
    }
    return 2;
}

long f_8C09B678(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short n;

    if (o->in.b72 & 2) {
        n = *p++;
        f_8C097D4C(o, n);
    }
    return 1;
}

long f_8C09B6C0(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short n;

    n = *p++;
    f_8C097D4C(o, n);
    return 1;
}

/* go on here next frame, or start again from the top */
long f_8C09B6FC(unsigned short *p, FTR *o, TASK *t)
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

long f_8C09B756(unsigned short *p, FTR *o, TASK *t)
{
    o->in.w64 = 0;
    o->in.w66 = 0;
    o->in.w68 = 0;
    o->in.w70 = 0;
    return 0;
}

long f_8C09B794(unsigned short *p, FTR *o, TASK *t)
{
    o->fl[1] &= ~1;
    return 0;
}

/* take an action when a number of its player's fighter compares as asked */
long f_8C09B7BA(unsigned short *p, FTR *o, TASK *t)
{
    long port;
    long ch;
    unsigned short r;
    short act;
    short a;
    unsigned short b;

    r = 0;
    port = (o->l220 & 12) >> 2;
    ch = (o->l220 & 48) >> 4;
    act = *p++;
    a = *p++;
    b = *p++;
    if (r = f_8C097D7C(g_8C27CBA4[port].c[ch].w8, a, b)) {
        f_8C097D08(o, act);
    }
    return 3;
}

long f_8C09B860(unsigned short *p, FTR *o, TASK *t)
{
    o->mot.l8 |= 0x80000;
    return 0;
}

long f_8C09B892(unsigned short *p, FTR *o, TASK *t)
{
    o->mot.l8 &= ~0x80000;
    return 0;
}

void f_8C0B6E26(unsigned long fl);

long f_8C09B8BC(unsigned short *p, FTR *o, TASK *t)
{
    f_8C0B6E26(o->l220);
    return 0;
}

long f_8C09B8EC(unsigned short *p, FTR *o, TASK *t)
{
    g_8C27D3A4.x = *p++;
    g_8C27D3A4.y = *p++;
    g_8C27D3A4.w4 = *p++;
    g_8C27D3A4.w6 = *p++;
    g_8C27D3A4.b8 = *(char *)p++;
    return 5;
}

long f_8C09B95C(unsigned short *p, FTR *o, TASK *t)
{
    g_8C27D3A4.x = *p++;
    g_8C27D3A4.y = *p++;
    g_8C27D3A4.w4 = *p++;
    g_8C27D3A4.w6 = *p++;
    g_8C27D3A4.b8 = *(char *)p++;
    return 5;
}

/* make one of two helpers, at random, somewhere at random in the area set above */
long f_8C09B9CC(unsigned short *p, FTR *o, TASK *t)
{
    long i;
    long dx;
    long dy;
    short no[2];
    short a[2];
    short kind[2];
    short x;
    short y;

    if (o->in.b72 & 2) {
        no[0] = *p++;
        a[0] = *p++;
        kind[0] = *p++;
        no[1] = *p++;
        a[1] = *p++;
        kind[1] = *p++;
        i = rand() * 6.103515625e-05f;
        dx = (long)((float)rand() * g_8C27D3A4.w4 * 6.103515625e-05f) - g_8C27D3A4.w4;
        dy = (long)((float)rand() * g_8C27D3A4.w6 * 6.103515625e-05f) - g_8C27D3A4.w6;
        x = g_8C27D3A4.x + (short)dx;
        y = g_8C27D3A4.y + dy;
        f_8C0967F0(no[i], a[i], kind[i], x, y, o);
    }
    return 6;
}

/* the same for helpers that take hits */
long f_8C09BB18(unsigned short *p, FTR *o, TASK *t)
{
    long i;
    long dx;
    long dy;
    short no[2];
    short a[2];
    short kind[2];
    short c[2];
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
        i = rand() * 6.103515625e-05f;
        dx = (long)((float)rand() * g_8C27D3A4.w4 * 6.103515625e-05f) - g_8C27D3A4.w4;
        dy = (long)((float)rand() * g_8C27D3A4.w6 * 6.103515625e-05f) - g_8C27D3A4.w6;
        x = g_8C27D3A4.x + (short)dx;
        y = g_8C27D3A4.y + dy;
        f_8C096AB0(no[i], a[i], kind[i], x, y, c[i], o);
    }
    return 8;
}

long f_8C0A3BBE(long port);
unsigned char f_8C0A3644(unsigned long fl);

/* take an action when a number of its player (or of the other player) compares as asked */
long f_8C09BC90(unsigned short *p, FTR *o, TASK *t)
{
    long port;
    short act;
    unsigned short a;
    unsigned short b;
    long v;
    unsigned short r;

    r = 0;
    port = (o->l220 & 12) >> 2;
    v = f_8C0A3BBE(port);
    act = *p++;
    a = *p++;
    b = *p++;
    if (r = f_8C097D7C(v, a, b)) {
        f_8C097D08(o, act);
    }
    return 3;
}

long f_8C09BD28(unsigned short *p, FTR *o, TASK *t)
{
    long port;
    short act;
    unsigned short a;
    unsigned short b;
    long v;
    unsigned short r;

    r = 0;
    port = f_8C0A3644(o->l220);
    v = f_8C0A3BBE(port);
    act = *p++;
    a = *p++;
    b = *p++;
    if (r = f_8C097D7C(v, a, b)) {
        f_8C097D08(o, act);
    }
    return 3;
}

unsigned char f_8C0B6388(long id, char b, short c);
void f_8C07BBA4(long port, long n);
void f_8C07BBE0(long port, long n);
char f_8C0A4B16(FTR *o);
short f_8C0A3A60(long port);

long f_8C09BDC2(unsigned short *p, FTR *o, TASK *t)
{
    g_8C27CAB0.a = (short)*p++ << 1;
    g_8C27CAB0.b = (short)*p++ << 1;
    return 2;
}

/* take an action on a flag of its player's record; set it */
long f_8C09BE06(unsigned short *p, FTR *o, TASK *t)
{
    long port;
    short act;

    act = *p++;
    port = (o->l220 & 12) >> 2;
    if (g_8C27CBA4[port].w18 & 1) {
        f_8C097D08(o, act);
    }
    return 1;
}

long f_8C09BE64(unsigned short *p, FTR *o, TASK *t)
{
    long port;

    port = (o->l220 & 12) >> 2;
    g_8C27CBA4[port].w18 |= 2;
    return 0;
}

/* one of three actions for its owner by what the owner is doing (in the air, crouching,
 * standing), if the owner is in one of the states asked for */
long f_8C09BEA0(unsigned short *p, FTR *o, TASK *t)
{
    short unused;
    short act2;
    short act1;
    short act0;
    FTR *own;
    unsigned short mask;
    unsigned char k;
    char hit;
    char all;
    unsigned short got;

    hit = 0;
    all = 0;
    got = 0;
    act0 = *p++;
    act1 = *p++;
    act2 = *p++;
    mask = *p++;
    own = f_8C096792(o);
    if (mask == 0 || mask == 1) {
        hit = 1;
    } else {
        if (mask & 1) {
            all = 1;
        }
        if ((mask & 2)) {
            if (!(own->fl[2] & 1)) {
                k = f_8C0B6388((unsigned short)own->w234, own->b247, own->w236);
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
                k = f_8C0B6388((unsigned short)own->w234, own->b247, own->w236);
                if (k == 80) {
                    got |= 8;
                }
            }
        }
        if ((mask & 16) && !(own->fl[2] & 1)) {
            k = f_8C0B6388((unsigned short)own->w234, own->b247, own->w236);
            if (k == 48) {
                got |= 16;
            }
        }
        if ((mask & 32) && !(own->fl[2] & 1)) {
            k = f_8C0B6388((unsigned short)own->w234, own->b247, own->w236);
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
            f_8C097D08(own, act2);
        } else if (own->fl[0] & 8) {
            f_8C097D08(own, act1);
        } else {
            f_8C097D08(own, act0);
        }
    }
    return 4;
}

long f_8C09C0D4(unsigned short *p, FTR *o, TASK *t)
{
    long port;

    port = (o->l220 & 12) >> 2;
    f_8C07BBA4(port, 16);
    return 0;
}

long f_8C09C10C(unsigned short *p, FTR *o, TASK *t)
{
    long port;

    port = (o->l220 & 12) >> 2;
    f_8C07BBE0(port, 16);
    return 0;
}

long f_8C09C144(unsigned short *p, FTR *o, TASK *t)
{
    short act;

    act = *p++;
    if (f_8C0A4B16(o)) {
        f_8C097D08(o, act);
    }
    return 1;
}

/* the same tests on the other fighter's numbers */
long f_8C09C190(unsigned short *p, FTR *o, TASK *t)
{
    long port;
    long ch;
    unsigned short r;
    FTR *other;
    short act;
    short a;
    unsigned short b;

    r = 0;
    other = f_8C0A3836(o->l220);
    port = (other->l220 & 12) >> 2;
    ch = (other->l220 & 48) >> 4;
    act = *p++;
    a = *p++;
    b = *p++;
    if (r = f_8C097D7C(g_8C27CBA4[port].c[ch].w8, a, b)) {
        f_8C097D08(o, act);
    }
    return 3;
}

long f_8C09C254(unsigned short *p, FTR *o, TASK *t)
{
    long port;
    long ch;
    unsigned short r;
    long v;
    short act;
    short a;
    unsigned short b;

    r = 0;
    port = (o->l220 & 12) >> 2;
    ch = (o->l220 & 48) >> 4;
    act = *p++;
    a = *p++;
    b = *p++;
    v = f_8C0A3A60(port);
    if (r = f_8C097D7C(v, a, b)) {
        f_8C097D08(o, act);
    }
    return 3;
}

long f_8C09C2F8(unsigned short *p, FTR *o, TASK *t)
{
    long port;
    long ch;
    unsigned short r;
    FTR *other;
    long v;
    short act;
    short a;
    unsigned short b;

    r = 0;
    act = *p++;
    a = *p++;
    b = *p++;
    other = f_8C0A3836(o->l220);
    port = (other->l220 & 12) >> 2;
    ch = (other->l220 & 48) >> 4;
    v = f_8C0A3A60(port);
    if (r = f_8C097D7C(v, a, b)) {
        f_8C097D08(o, act);
    }
    return 3;
}

/* the same on a number of one of its player's fighters: 0 the other two together, 1 or 2 the
 * one in that place of the team */
long f_8C09C3AC(unsigned short *p, FTR *o, TASK *t)
{
    long port;
    long ch;
    unsigned short r;
    long v;
    unsigned short k;
    long i;
    short act;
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
            ch = g_8C27CBA4[port].b40[i];
            v += g_8C27CBA4[port].c[ch].w8;
        }
        break;
    case 1:
        ch = g_8C27CBA4[port].b40[1];
        v = g_8C27CBA4[port].c[ch].w8;
        break;
    case 2:
        ch = g_8C27CBA4[port].b40[2];
        v = g_8C27CBA4[port].c[ch].w8;
        break;
    }
    if (r = f_8C097D7C(v, a, b)) {
        f_8C097D08(o, act);
    }
    return 4;
}

/* the same on the other player's fighters */
long f_8C09C524(unsigned short *p, FTR *o, TASK *t)
{
    long port;
    long ch;
    unsigned short r;
    FTR *other;
    long v;
    short act;
    short a;
    unsigned short b;
    unsigned short k;

    r = 0;
    other = f_8C0A3836(o->l220);
    port = (other->l220 & 12) >> 2;
    ch = (other->l220 & 48) >> 4;
    act = *p++;
    a = *p++;
    b = *p++;
    k = *p++;
    switch (k) {
    case 0:
        ch = g_8C27CBA4[port].b40[1];
        v = g_8C27CBA4[port].c[ch].w8;
        ch = g_8C27CBA4[port].b40[2];
        v += g_8C27CBA4[port].c[ch].w8;
        break;
    case 1:
        ch = g_8C27CBA4[port].b40[1];
        v = g_8C27CBA4[port].c[ch].w8;
        break;
    case 2:
        ch = g_8C27CBA4[port].b40[2];
        v = g_8C27CBA4[port].c[ch].w8;
        break;
    }
    if (r = f_8C097D7C(v, a, b)) {
        f_8C097D08(o, act);
    }
    return 4;
}

long f_8C09C6B8(unsigned short *p, FTR *o, TASK *t)
{
    short act;
    unsigned short a;
    unsigned short b;
    unsigned short r;

    r = 0;
    act = *p++;
    a = *p++;
    b = *p++;
    if (r = f_8C097D7C(g_8C27CB78[0], a, b)) {
        f_8C097D08(o, act);
    }
    return 3;
}

/* take an action when where it stands, from the corner of the stage or of the screen,
 * compares as asked across and up */
long f_8C09C734(unsigned short *p, FTR *o, TASK *t)
{
    short act;
    short stage;
    short unused1;
    unsigned short opx;
    unsigned short opy;
    short dx;
    short dy;
    short x;
    short y;
    short unused2;
    short unused3;
    short rx;
    short ry;

    rx = 0;
    ry = 0;
    act = *p++;
    stage = *p++;
    opx = *p++;
    dx = (short)*p++ << 1;
    opy = *p++;
    dy = (short)*p++ << 1;
    if (stage) {
        x = o->x - g_8C217998.left;
        y = g_8C217998.bottom - o->y;
    } else {
        x = o->x - g_8C27CA80.left;
        y = g_8C27CA80.bottom - o->y;
    }
    rx = f_8C097D7C(x, dx, opx);
    ry = f_8C097D7C(y, dy, opy);
    if (rx && ry) {
        f_8C097D08(o, act);
    }
    return 6;
}

/* take an action once it has run a number of frames chosen at random between two */
long f_8C09C844(unsigned short *p, FTR *o, TASK *t)
{
    short no;
    short w4;
    unsigned short hi;
    unsigned short lo;

    no = *p++;
    lo = *p++;
    hi = *p++;
    if (o->in.b72 & 2) {
        o->in.w16[1] = lo + (long)((float)rand() * (hi - lo) * 3.0517578125e-05f);
    }
    if ((unsigned long)o->in.w16[0] >= o->in.w16[1]) {
        f_8C097D08(o, no);
    }
    return 3;
}

long f_8C09C8F8(unsigned short *p, FTR *o, TASK *t)
{
    o->in.l32 |= 256;
    o->in.w36[8] = *p++;
    return 1;
}

/* its numbers at random: set, add, take away; then its owner's */
long f_8C09C936(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short i;
    unsigned short m;

    i = *p++;
    m = *p++;
    o->in.w22[i] = (float)rand() * m * 3.0517578125e-05f;
    return 2;
}

long f_8C09C9AA(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short i;
    unsigned short m;

    i = *p++;
    m = *p++;
    o->in.w22[i] += (float)rand() * m * 3.0517578125e-05f;
    return 2;
}

long f_8C09CA2A(unsigned short *p, FTR *o, TASK *t)
{
    unsigned short i;
    unsigned short m;

    i = *p++;
    m = *p++;
    o->in.w22[i] -= (float)rand() * m * 3.0517578125e-05f;
    return 2;
}

FTR *f_8C079830(TASK *t);

long f_8C09CAAA(unsigned short *p, FTR *o, TASK *t)
{
    long unused;
    FTR *po;
    unsigned short i;
    unsigned short m;

    i = *p++;
    m = *p++;
    po = f_8C079830(t);
    po->in.w22[i] = (float)rand() * m * 3.0517578125e-05f;
    return 2;
}

long f_8C09CB2A(unsigned short *p, FTR *o, TASK *t)
{
    FTR *po;
    unsigned short i;
    unsigned short m;

    i = *p++;
    m = *p++;
    po = f_8C079830(t);
    po->in.w22[i] += (float)rand() * m * 3.0517578125e-05f;
    return 2;
}

long f_8C09CBB6(unsigned short *p, FTR *o, TASK *t)
{
    FTR *po;
    unsigned short i;
    unsigned short m;

    i = *p++;
    m = *p++;
    po = f_8C079830(t);
    po->in.w22[i] -= (float)rand() * m * 3.0517578125e-05f;
    return 2;
}

/* turn it round, or back */
long f_8C09CC42(unsigned short *p, FTR *o, TASK *t)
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
long f_8C09CC98(unsigned short *p, FTR *o, TASK *t)
{
    short act;
    short n;
    FTR *own;

    act = *p++;
    n = *p++;
    own = f_8C096792(o);
    if ((own->fl2[0] & 32) && (short)own->w236 == n) {
        f_8C097D08(o, act);
    }
    return 2;
}

/* take an action once it has reached its target (across, up, or both) */
long f_8C09CD04(unsigned short *p, FTR *o, TASK *t)
{
    short act;

    act = *p++;
    switch (o->b100) {
    case 0:
        if (o->tx == o->x && o->ty == o->y) {
            f_8C097D08(o, act);
        }
        break;
    case 1:
        if (o->tx == o->x) {
            f_8C097D08(o, act);
        }
        break;
    case 2:
        if (o->ty == o->y) {
            f_8C097D08(o, act);
        }
        break;
    }
    return 1;
}

/* take an action while its owner (or the other fighter) is guarding */
long f_8C09CDB4(unsigned short *p, FTR *o, TASK *t)
{
    FTR *who;
    short act;
    short k;

    act = *p++;
    k = *p++;
    if (k) {
        who = f_8C0A3836(o->l220);
    } else {
        who = f_8C0A3806(o->l220);
    }
    if (who->fl[0] & 0x6000) {
        f_8C097D08(o, act);
    }
    return 2;
}

long f_8C09CE2C(unsigned short *p, FTR *o, TASK *t)
{
    f_8C0970C0(o, t);
    return 0;
}

long f_8C09CE64(unsigned short *p, FTR *o, TASK *t)
{
    f_8C0972BC(o, t);
    return 0;
}

/* add to one of the numbers of its owner (or of the other fighter): always, the first time
 * through, or every m frames */
long f_8C09CE90(unsigned short *p, FTR *o, TASK *t)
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
        who = f_8C0A3836(o->l220);
    } else {
        who = f_8C0A3806(o->l220);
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
long f_8C09D024(unsigned short *p, FTR *o, TASK *t)
{
    short n;
    short dx;
    short dy;
    FTR *q;
    FTR *own;

    if (o->in.b72 & 2) {
        n = *p++;
        dx = *p++;
        dy = *p++;
        own = f_8C096792(o);
        q = f_8C0D0514(o->l220, n);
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

long f_8C09D164(unsigned short *p, FTR *o, TASK *t)
{
    o->in.l32 |= 1024;
    o->in.w36[10] = *p++;
    return 1;
}

long f_8C09D19C(unsigned short *p, FTR *o, TASK *t)
{
    o->in.l32 |= 512;
    o->in.w36[9] = *p++;
    return 1;
}

void f_8C0DCAA8(FTR *o, unsigned long v);

long f_8C09D1D4(unsigned short *p, FTR *o, TASK *t)
{
    FTR *own;
    FTR *who;
    unsigned long v;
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
            who = f_8C0A3836(o->l220);
            break;
        }
        if (o->l220 & 0x01E03C00) {
            own = f_8C096792(who);
            f_8C0DCAA8(own, v);
        } else {
            f_8C0DCAA8(who, v);
        }
    }
    return 3;
}

/* stop moving toward its target */
long f_8C09D298(unsigned short *p, FTR *o, TASK *t)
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
void f_8C084038(long a, long b, short c, short d, FTR *o);

long f_8C09D312(unsigned short *p, FTR *o, TASK *t)
{
    short k;

    if (o->in.b72 & 2) {
        k = *p++;
        if (k) {
            f_8C084038(2, 1, 0, 0, o);
        } else {
            f_8C084038(1, 1, 0, 0, o);
        }
    }
    return 1;
}

long f_8C09D380(unsigned short *p, FTR *o, TASK *t)
{
    short k;
    short n;

    if (o->in.b72 & 2) {
        k = *p++;
        n = *p++;
        if (k) {
            f_8C084038(2, 3, n, 0, o);
        } else {
            f_8C084038(1, 3, n, 0, o);
        }
    }
    return 2;
}

long f_8C09D400(unsigned short *p, FTR *o, TASK *t)
{
    short k;
    short unused;
    short m;
    short n;

    if (o->in.b72 & 2) {
        k = *p++;
        n = *p++;
        m = *p++;
        if (k) {
            f_8C084038(2, 4, n, m, o);
        } else {
            f_8C084038(1, 4, n, m, o);
        }
    }
    return 3;
}

long f_8C09D494(unsigned short *p, FTR *o, TASK *t)
{
    short k;
    short unused;
    short m;
    short n;

    if (o->in.b72 & 2) {
        k = *p++;
        n = *p++;
        m = *p++;
        if (k) {
            f_8C084038(2, 6, n, m, o);
        } else {
            f_8C084038(1, 6, n, m, o);
        }
    }
    return 3;
}

/* set its target: from the corner of the stage or of the screen, from where it is, and both
 * again the way it faces */
long f_8C09D528(unsigned short *p, FTR *o, TASK *t)
{
    short stage;
    unsigned short k;
    short dx;
    short dy;

    stage = *p++;
    k = *p++;
    dx = (short)*p++ << 1;
    dy = (short)*p++ << 1;
    switch (k) {
    case 0:
        if (stage) {
            o->tx = g_8C217998.left + dx;
            o->ty = g_8C217998.bottom - dy;
        } else {
            o->tx = g_8C27CA80.left + dx;
            o->ty = g_8C27CA80.bottom - dy;
        }
        break;
    case 1:
        o->tx = o->x + dx;
        o->ty = o->y - dy;
        break;
    case 2:
        if (stage) {
            if (o->b140 & 2) {
                o->tx = g_8C217998.left + dx;
            } else {
                o->tx = g_8C217998.right - dx;
            }
            if (o->b140 & 1) {
                o->ty = g_8C217998.top + dy;
            } else {
                o->ty = g_8C217998.bottom - dy;
            }
        } else {
            if (o->b140 & 2) {
                o->tx = g_8C27CA80.left + dx;
            } else {
                o->tx = g_8C27CA80.right - dx;
            }
            if (o->b140 & 1) {
                o->ty = g_8C27CA80.top + dy;
            } else {
                o->ty = g_8C27CA80.bottom - dy;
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
long f_8C09D774(unsigned short *p, FTR *o, TASK *t)
{
    FTR *who;
    short act;
    short k;

    act = *p++;
    k = *p++;
    if (k) {
        who = f_8C0A3836(o->l220);
    } else {
        who = f_8C0A3806(o->l220);
    }
    if (who->fl[0] & 0x20000) {
        f_8C097D08(o, act);
    }
    return 2;
}

/* which way it faces across and up: leave, clear or set */
long f_8C09D7FC(unsigned short *p, FTR *o, TASK *t)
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

long f_8C09D8A2(unsigned short *p, FTR *o, TASK *t)
{
    FTR *who;

    who = f_8C0A3806(o->l220);
    who->w1158 |= *p++;
    return 1;
}

long f_8C09D8E8(unsigned short *p, FTR *o, TASK *t)
{
    FTR *who;

    who = f_8C0A3806(o->l220);
    who->w1160 |= *p++;
    return 1;
}

long f_8C09D92C(unsigned short *p, FTR *o, TASK *t)
{
    FTR *who;
    short act;
    unsigned short m;

    act = *p++;
    m = *p++;
    who = f_8C0A3806(o->l220);
    if (who->w1156 & m) {
        f_8C097D08(o, act);
    }
    return 2;
}

/* put it at an edge: behind it, then ahead of it (of the stage or of the screen) */
long f_8C09D994(unsigned short *p, FTR *o, TASK *t)
{
    short stage;
    short d;

    stage = *p++;
    d = *p++;
    if (o->b140 & 2) {
        if (stage) {
            o->x = g_8C217998.right - d;
        } else {
            o->x = g_8C27CA80.right - d;
        }
    } else {
        if (stage) {
            o->x = g_8C217998.left + d;
        } else {
            o->x = g_8C27CA80.left + d;
        }
    }
    o->l72 = 0;
    return 2;
}

long f_8C09DA30(unsigned short *p, FTR *o, TASK *t)
{
    short stage;
    short d;

    stage = *p++;
    d = *p++;
    if (o->b140 & 2) {
        if (stage) {
            o->x = g_8C217998.left + d;
        } else {
            o->x = g_8C27CA80.left + d;
        }
    } else {
        if (stage) {
            o->x = g_8C217998.right - d;
        } else {
            o->x = g_8C27CA80.right - d;
        }
    }
    o->l72 = 0;
    return 2;
}

/* going up: put it at the top */
long f_8C09DACC(unsigned short *p, FTR *o, TASK *t)
{
    short stage;
    short d;

    stage = *p++;
    d = *p++;
    if (o->vy > 0) {
        if (stage) {
            o->y = g_8C217998.top + d;
        } else {
            o->y = g_8C27CA80.top + d;
        }
    }
    o->l76 = 0;
    return 2;
}

/* face the way its fighter faces */
long f_8C09DB36(unsigned short *p, FTR *o, TASK *t)
{
    FTR *who;

    who = f_8C0A3806(o->l220);
    o->b140 &= 0xFC;
    o->b140 |= who->b140 & 3;
    return 0;
}

/* numbers of its player's fighter */
long f_8C09DB8C(unsigned short *p, FTR *o, TASK *t)
{
    short a;
    short b;
    long port;
    long ch;
    PLCHAR *c;

    a = *p++;
    b = *p++;
    port = (o->l220 & 12) >> 2;
    ch = (o->l220 & 48) >> 4;
    c = &g_8C27CBA4[port].c[ch];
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
long f_8C09DC38(unsigned short *p, FTR *o, TASK *t)
{
    short stage;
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
            o->x = g_8C217998.left + dx;
            o->y = g_8C217998.bottom - dy;
            o->l72 = 0;
            o->l76 = 0;
        } else {
            o->x = g_8C27CA80.left + dx;
            o->y = g_8C27CA80.bottom - dy;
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
                o->x = g_8C217998.left + dx;
            } else {
                o->x = g_8C217998.right - dx;
            }
            if (o->b140 & 1) {
                o->y = g_8C217998.top + dy;
            } else {
                o->y = g_8C217998.bottom - dy;
            }
            o->l72 = 0;
            o->l76 = 0;
        } else {
            if (o->b140 & 2) {
                o->x = g_8C27CA80.left + dx;
            } else {
                o->x = g_8C27CA80.right - dx;
            }
            if (o->b140 & 1) {
                o->y = g_8C27CA80.top + dy;
            } else {
                o->y = g_8C27CA80.bottom - dy;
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

long f_8C09DE68(unsigned short *p, FTR *o, TASK *t)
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

long f_8C09DEAA(unsigned short *p, FTR *o, TASK *t)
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
long f_8C09DEEC(unsigned short *p, FTR *o, TASK *t)
{
    return 0;
}

/* the action a script's waits ask for now, if any of them is met: -1 if none */
short f_8C09DF02(FTR *o)
{
    FTR *f;
    FTR *own;
    FTR *other;
    unsigned short r;
    short a;
    unsigned short b;
    short unused;
    unsigned short *q;

    f = o;
    f->in.l32 &= 2047;
    f->in.w124 &= 255;
    f->in.l128[1] = 0;
    own = f_8C096792(f);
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
        if (f_8C097B6A(f, q)) {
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
        if (f_8C097C3E(f, q)) {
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
        if (f_8C097B00(f, a, b)) {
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
        if (f_8C097924(f, a, b)) {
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
        if (f_8C09798E(f, a, b)) {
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
        if (f_8C097A48(f, a, b)) {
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
        other = f_8C0A3836(f->l220);
        if (f_8C097B00(other, a, b)) {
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
        other = f_8C0A3836(f->l220);
        if (f_8C097924(other, a, b)) {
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
        other = f_8C0A3836(f->l220);
        if (f_8C09798E(other, a, b)) {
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
        other = f_8C0A3836(f->l220);
        if (f_8C097A48(other, a, b)) {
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
void f_8C09E974(FTR *o)
{
    if (o->in.l32 & 0x200000) {
        f_8C095FD6(o);
    }
    if (o->in.l32 & 0x400000) {
        f_8C095FD6(o);
    }
    if (o->in.l32 & 0x800000) {
        f_8C095FD6(o);
    }
    if (o->in.l32 & 0x1000000) {
        f_8C095FD6(o);
    }
    if (o->in.l32 & 0x20000) {
        f_8C095FD6(o);
    }
    if (o->in.l32 & 0x40000) {
        f_8C095FD6(o);
    }
    if (o->in.l32 & 0x80000) {
        f_8C095FD6(o);
    }
    if (o->in.l32 & 0x100000) {
        f_8C095FD6(o);
    }
    if (o->in.l32 & 0x2000000) {
        f_8C095FD6(o);
    }
    if (o->in.w124 & 256) {
        f_8C095FD6(o);
    }
    if (o->in.w124 & 512) {
        f_8C095FD6(o);
    }
    if (o->in.w124 & 1024) {
        f_8C095FD6(o);
    }
    if (o->in.w124 & 2048) {
        f_8C095FD6(o);
    }
    if (o->in.w124 & 4096) {
        f_8C095FD6(o);
    }
    if (o->in.w124 & 8192) {
        f_8C095FD6(o);
    }
    if (o->in.w124 & 16384) {
        f_8C095FD6(o);
    }
    if (o->in.w124 & 32768) {
        f_8C095FD6(o);
    }
    if (o->in.l128[1] & 1) {
        f_8C095FD6(o);
    }
    if (o->in.l128[1] & 2) {
        f_8C095FD6(o);
    }
}

/* the script's commands, by number */
long (*g_8C12B0B0[157])(unsigned short *p, FTR *o, TASK *t) = {
    f_8C097E38, f_8C097E5A, f_8C097EA0, f_8C097F58,
    f_8C098024, f_8C09805A, f_8C098094, f_8C0980CE,
    f_8C098104, f_8C09811A, f_8C098160, f_8C098196,
    f_8C098320, f_8C098510, f_8C098530, f_8C098664,
    f_8C09879C, f_8C0987CC, f_8C098804, f_8C098846,
    f_8C09887A, f_8C098912, f_8C09893C, f_8C098960,
    f_8C098988, f_8C0989C8, f_8C0989DE, f_8C098A54,
    f_8C098AAE, f_8C098B1C, f_8C098B8A, f_8C098C68,
    f_8C098BF8, f_8C098CD6, f_8C098D44, f_8C098DB2,
    f_8C098E20, f_8C098E74, f_8C098EC4, f_8C0990E4,
    f_8C099166, f_8C0991BE, f_8C0993B6, f_8C099404,
    f_8C099450, f_8C09949C, f_8C0994E8, f_8C0995EE,
    f_8C099654, f_8C099684, f_8C099704, f_8C0997CC,
    f_8C099846, f_8C099886, f_8C0998CA, f_8C09990E,
    f_8C0999A8, f_8C0999F8, f_8C099A48, f_8C099A9C,
    f_8C099AF4, f_8C099B4C, f_8C099BF4, f_8C099E34,
    f_8C099E6C, f_8C099ED0, f_8C09A126, f_8C09A14A,
    f_8C09A210, f_8C09A2E8, f_8C09A3C0, f_8C09A48C,
    f_8C09A4C6, f_8C09A5D0, f_8C09A6E0, f_8C09A7E8,
    f_8C09A8F8, f_8C09A92C, f_8C09A962, f_8C09A9B8,
    f_8C09AA3C, f_8C09AE84, f_8C09B1AC, f_8C09B1E2,
    f_8C09B218, f_8C09B250, f_8C09B3F4, f_8C09B58C,
    f_8C09B5D0, f_8C09B614, f_8C09B678, f_8C09B6C0,
    f_8C09B6FC, f_8C09B756, f_8C09B794, f_8C09B7BA,
    f_8C09B860, f_8C09B892, f_8C09B8BC, f_8C09B8EC,
    f_8C09B95C, f_8C09B9CC, f_8C09BB18, f_8C09BC90,
    f_8C09BD28, f_8C09BDC2, f_8C09BE06, f_8C09BE64,
    f_8C09BEA0, f_8C09C0D4, f_8C09C10C, f_8C09C144,
    f_8C09C190, f_8C09C254, f_8C09C2F8, f_8C09C3AC,
    f_8C09C524, f_8C09C6B8, f_8C09C734, f_8C09C844,
    f_8C09C8F8, f_8C09C936, f_8C09C9AA, f_8C09CA2A,
    f_8C09CAAA, f_8C09CB2A, f_8C09CBB6, f_8C09CC42,
    f_8C09CC98, f_8C09CD04, f_8C09CDB4, f_8C09CE2C,
    f_8C09CE64, f_8C09CE90, f_8C09D024, f_8C09D164,
    f_8C09D19C, f_8C09D1D4, f_8C09D298, f_8C09D312,
    f_8C09D380, f_8C09D400, f_8C09D494, f_8C09D528,
    f_8C09D774, f_8C09D7FC, f_8C09D8A2, f_8C09D8E8,
    f_8C09D92C, f_8C09D994, f_8C09DA30, f_8C09DACC,
    f_8C09DB36, f_8C09DB8C, f_8C09DC38, f_8C09DE68,
    f_8C09DEAA,
};
