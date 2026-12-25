/* cpu.c - the computer's play: what a fighter does when nobody holds its stick. From how far the
 * other is and what it is doing it picks a pack of actions, from the pack an action, and plays the
 * action's script; and it reacts (guards, dodges, jumps shots, calls its team) by the odds of
 * the level's tables
 * @base 8C0E23BC */
#include <mathf.h>
#include "kofxi.h"

/* a fighter, as far as the computer looks at it */
typedef struct FTR {
    short w0;                   /* 0: x */
    short w2;                   /* 2: y */
    char unk4[20];
    long l24;                   /* 24: how fast it goes sideways */
    long l28;                   /* 28: and up */
    char unk32[108];
    unsigned char b140;         /* 140: 2 facing left */
    char unk141[79];
    unsigned long l220;         /* 220: who it is */
    char unk224[10];
    unsigned short w234;        /* 234: the character */
    short w236;                 /* 236: its move */
    char unk238[9];
    unsigned char b247;
    char unk248[268];
    unsigned char b516;         /* 516: its condition: what it is doing */
    char unk517[3];
    unsigned char *p520;        /* 520: the script of the action it plays ("PlayNo") */
    short w524;                 /* 524: "PlayTimer" */
    short w526;
    unsigned char b528;         /* 528: how long it waits before the next action */
    unsigned char b529;         /* 529: the wait's step */
    char unk530[2];
    long l532;                  /* 532: the command is new */
    long l536;
    unsigned char b540;         /* 540: the command */
    char unk541[3];
    long l544;                  /* 544: the wait is over */
    short w548;
    unsigned short w550;
    short w552;                 /* 552: frames since the command */
    short w554;
    short w556;
    char unk558[2];
    unsigned char *p560;        /* 560: the command that goes with another */
    unsigned short w564;        /* 564: the conditions that failed */
    char unk566[2];
    unsigned long l568;         /* 568: the command's flags */
    unsigned long l572;         /* 572: what it has reacted to already */
    short w576;                 /* 576: what it does about a shot */
    short w578;                 /* 578: "ActionTimer" */
    short w580;
    short w582;                 /* 582: before it looks at the next shot */
    short w584;                 /* 584: the buttons it holds */
    unsigned short w586;        /* 586: and in which direction */
    short w588;                 /* 588: the move it waits for */
    char unk590[2];
    unsigned char *p592;
    unsigned char b596;
    unsigned char b597;         /* 597: "Distance" */
    unsigned short w598;        /* 598: "PackNo" */
    unsigned short w600;        /* 600: "ActionNo" */
    unsigned char b602;         /* 602: "D_Cond": what the other is doing */
    unsigned char b603;         /* 603: "Level" */
    unsigned char b604;
    unsigned char b605;         /* 605: the member to call */
    unsigned char b606;
    unsigned char b607;
    unsigned char b608;
    char unk609[7];
    char b616;
    char unk617[24];
    unsigned char b641;         /* 641: the super's flags */
    char b642;
    char unk643[521];
    unsigned long l1164;        /* 1164: what it is doing, in bits */
    unsigned long l1168;
    unsigned long l1172;        /* 1172: what is happening to it */
    unsigned long l1176;
    char unk1180[148];
    unsigned long l1328;
} FTR;

typedef struct {
    long unk[4];
    FTR *work;                  /* 16 */
} TASK;

typedef struct {
    char unk0[8];
    short w8;                   /* 8 */
    char unk10[22];
} MEMB;

/* a side */
typedef struct {
    char b0;
    unsigned char b1;           /* 1: who came in first */
    char b2;
    unsigned char b3;           /* 3: who is in */
    char b4;
    unsigned char b5;           /* 5: how many */
    char unk6[34];
    unsigned char b40[3];       /* 40: their order */
    char unk43[3];
    short w46[5];               /* 46 */
    long l56[2];                /* 56: its power */
    char unk64[88];
    TASK *t152[6];              /* 152: its shots */
    char unk176[32];
    TASK *t208[8];              /* 208 */
    char unk240[12];
    MEMB m[3];                  /* 252 */
    char unk348[156];
} PSLOT;

/* the stage's limits */
typedef struct {
    short w0;
    short ground;               /* 2 */
    short left;                 /* 4 */
    short right;                /* 6 */
} LIMITS;

typedef struct {
    short top;
    short bottom;
    short left;
    short right;
} EDGES;

extern PSLOT g_8C27CBA4[4];
extern LIMITS g_8C217998;
extern EDGES g_8C27CA80;
extern long g_8C35AB3C[];    /* the debug switches */
extern unsigned char g_8C35AB50[32];

void njPrint(long loc, const char *fmt, ...);
void f_8C0E322E(long mode, FTR *o, FTR *q);
long f_8C07A3E2(unsigned long id);
void f_8C080E90(long port, short ch, long idx);
long f_8C08104C(long port, long ch, unsigned short m, unsigned short lv);
unsigned short f_8C081424(long port, short ch, long idx, long which);
long f_8C08148C(FTR *o);
short f_8C083904(void *a);
unsigned short f_8C096722(FTR *o);
FTR *f_8C0A3836(unsigned long id);
short f_8C0A3A18(unsigned long id);
long f_8C0A3BBE(long side);
unsigned char f_8C0A3E64(FTR *o, unsigned char dir);
unsigned char f_8C0A3F50(FTR *o, unsigned char dir);
unsigned char f_8C0A4070(FTR *o, unsigned char dir);
short f_8C0A4910(unsigned long id);
long f_8C0B8096(FTR *b, long s);
long f_8C0B8104(FTR *b, long s);
long f_8C0B8174(FTR *b, long s);
void *f_8C0BCD48(unsigned long id, long ch, long n, long k);
void *f_8C0BCDA8(unsigned char a, unsigned char k);
void *f_8C0BCE14(unsigned char k);
long rand(void);                  /* the library's rand */

void f_8C0E23BC(FTR *o);
long f_8C0E24E4(FTR *o);
long f_8C0E2890(long how, FTR *o);
void f_8C0E2A4A(FTR *o);
long f_8C0E2B00(FTR *o);
long f_8C0E2CC8(FTR *o);
long f_8C0E3004(long all, FTR *o, TASK *t, long *near);
long f_8C0E30D0(FTR *o, FTR *b);
void f_8C0E322E(long mode, FTR *o, FTR *q);
void f_8C0E3C12(FTR *o);
void f_8C0E3C86(FTR *o);
long f_8C0E3D84(FTR *o);
long f_8C0E3E00(FTR *o);
long f_8C0E3E7A(FTR *o);
long f_8C0E3EF2(FTR *o);
long f_8C0E3FD0(FTR *o);
long f_8C0E4048(FTR *o);
long f_8C0E40A8(FTR *o);
long f_8C0E40E8(FTR *o);
long f_8C0E4164(FTR *o);
void f_8C0E41E0(FTR *o);
long f_8C0E42D4(FTR *o, FTR *b);
void f_8C0E44AE(FTR *o);
void f_8C0E4660(unsigned char c, FTR *o);
long f_8C0E46C4(unsigned char c, FTR *o);
void f_8C0E4710(FTR *o, FTR *q);
void f_8C0E47A0(FTR *o, FTR *q);
void f_8C0E483C(FTR *o);
void f_8C0E4896(FTR *o);
void f_8C0E4920(FTR *o);
void f_8C0E4A08(FTR *o);
long f_8C0E4A8C(FTR *o, FTR *b);
long f_8C0E4C02(FTR *o, FTR *b);
long f_8C0E4C8C(FTR *o, FTR *b, long n);
void f_8C0E4D58(FTR *o);
long f_8C0E4DF4(unsigned char c);
long f_8C0E4E4A(unsigned char c, long k);
long f_8C0E4E98(FTR *o);
long f_8C0E50C8(FTR *o);
long f_8C0E5128(FTR *o);
long f_8C0E5198(void);
unsigned char f_8C0E51EC(FTR *o, unsigned char *p);
long f_8C0E532C(FTR *o);
long f_8C0E54BC(FTR *o, FTR *b);
long f_8C0E55CA(FTR *o);
long f_8C0E5658(FTR *o);
long f_8C0E5798(FTR *o, FTR *b);
long f_8C0E58E0(void);
long f_8C0E5988(void);
long f_8C0E5A30(FTR *o);
long f_8C0E5A74(unsigned char c);
long f_8C0E5ADC(void);
long f_8C0E5AFA(void);
long f_8C0E5B20(FTR *o, FTR *b);
long f_8C0E5B58(long k);
long f_8C0E5BE0(long k, long n);
long f_8C0E5C90(FTR *b);
long f_8C0E5D70(long n);
long f_8C0E5E02(void);
unsigned char f_8C0E5E5A(FTR *o);
unsigned char f_8C0E5EDA(FTR *o);
unsigned char f_8C0E5FA0(unsigned char c);
unsigned char f_8C0E5FC0(long side);
unsigned char f_8C0E5FEC(FTR *o, FTR *q);
long f_8C0E604C(unsigned char c, long k);
long f_8C0E60C6(FTR *o, unsigned char dir);
long f_8C0E6134(FTR *o);
long f_8C0E6194(FTR *o, FTR *q, long near, long far);
void f_8C0E6290(FTR *o);
long f_8C0E6444(long n, FTR *o);
long f_8C0E6614(long n, FTR *o);
long f_8C0E66A6(long n, FTR *o);
long f_8C0E6764(long n, FTR *o);
long f_8C0E686C(long n, FTR *o);
long f_8C0E6A24(long n, FTR *o);
long f_8C0E6C42(long n, FTR *o);
long f_8C0E6D26(long n, FTR *o);
long f_8C0E6E50(long n, FTR *o);
long f_8C0E6EF0(long n, FTR *o);
long f_8C0E6F74(void);
long f_8C0E6FD0(FTR *o);
void f_8C0E71B0(FTR *o);
long f_8C0E72CE(FTR *o);
void f_8C0E737A(long n, FTR *o);
void f_8C0E7410(long how, FTR *o);
void f_8C0E7690(long n, FTR *o);
void f_8C0E7898(long n, FTR *o);
void f_8C0E79FC(long n, FTR *o);
void f_8C0E7A14(long n, FTR *o);
void f_8C0E7BF0(long n, FTR *o);
void f_8C0E7D7E(long n, FTR *o);
void f_8C0E7F2A(long n, FTR *o);
void f_8C0E7F64(long n, FTR *o);
void f_8C0E806C(long n, FTR *o);
void f_8C0E82D0(long n, FTR *o);
void f_8C0E84DE(long n, FTR *o);
void f_8C0E84EA(long n, FTR *o, long any);
long f_8C0E8670(long k, long n, FTR *o);
long f_8C0E880A(long k, long n, FTR *o);
long f_8C0E886C(long k, long n, FTR *o);
long f_8C0E8962(long k, long n, FTR *o);
long f_8C0E8B8C(long k, long n, FTR *o);
long f_8C0E8E60(long k, long n, FTR *o);
long f_8C0E8EE0(long k, long n, FTR *o);
long f_8C0E8F38(long k, long n, FTR *o);
long f_8C0E8F94(long k, long n, FTR *o);

/* the actions of a pack that each level chooses from */
const unsigned char g_8C113050[8] = { 0, 1, 3, 5, 7, 9, 11, 12 };
const unsigned char g_8C113058[3] = { 16, 17, 18 };
const unsigned char g_8C11305B[3] = { 20, 21, 22 };

/* how each condition is guarded: 1 to 3 standing, 4 crouching */
const unsigned char g_8C11305E[256] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 3, 4,
    1, 2, 3, 4, 1, 2, 3, 4, 1, 2, 3, 4, 1, 2, 3, 4,
    1, 2, 3, 4, 1, 2, 3, 4, 1, 2, 3, 4, 1, 2, 3, 4,
    1, 2, 3, 4, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    3, 3, 3, 3, 3, 3, 4, 4, 4, 4, 4, 4, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    3, 3, 3, 4, 4, 4, 3, 3, 3, 4, 4, 4, 3, 3, 3, 4,
    4, 4, 1, 1, 1, 3, 3, 3, 0, 0, 0, 0, 0, 0, 3, 4,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* and how far it reaches */
const unsigned char g_8C11315E[256] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1,
    2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5,
    1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4,
    5, 5, 5, 5, 1, 2, 3, 4, 5, 1, 2, 3, 4, 5, 1, 2,
    3, 4, 5, 1, 2, 3, 4, 5, 1, 2, 3, 4, 5, 1, 2, 3,
    4, 5, 0, 0, 0, 0, 0, 0, 6, 6, 6, 6, 0, 0, 0, 0,
    2, 2, 2, 3, 3, 3, 2, 2, 2, 3, 3, 3, 1, 2, 3, 4,
    5, 2, 2, 2, 3, 3, 3, 2, 2, 2, 5, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    2, 2, 3, 2, 2, 3, 3, 3, 3, 3, 3, 3, 2, 2, 3, 2,
    2, 3, 2, 2, 3, 2, 2, 3, 2, 2, 3, 2, 2, 3, 3, 2,
    1, 2, 3, 4, 5, 1, 2, 3, 4, 5, 1, 2, 3, 4, 5, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* how high it goes */
const unsigned char g_8C11325E[256] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    1, 2, 3, 1, 2, 3, 1, 2, 3, 1, 2, 3, 0, 0, 0, 0,
    0, 1, 2, 3, 1, 2, 3, 1, 2, 3, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    1, 2, 3, 1, 2, 3, 1, 2, 3, 1, 2, 3, 1, 2, 3, 0,
    1, 2, 3, 1, 2, 3, 1, 2, 3, 1, 2, 3, 1, 2, 3, 1,
    2, 3, 1, 2, 3, 1, 2, 3, 1, 2, 3, 1, 2, 3, 4, 4,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* and what kind of shot it is */
const unsigned char g_8C11335E[256] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 8, 8, 8, 9, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 5, 5, 5, 5, 5, 5, 0,
    1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 3, 3, 3, 3,
    3, 3, 3, 3, 3, 4, 4, 4, 6, 6, 6, 6, 6, 6, 7, 7,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

const long g_8C113460[2] = { 21, 43 };
/* the last command of each kind */
const long g_8C113468[20] = {
    9, 15, 35, 47, 62, 73, 79, 121, 127, 175,
    191, 193, 200, 208, 215, 229, 237, 242, 253, 255,
};

/* how each kind of command is played */
void (*g_8C131D38[20])(long n, FTR *o) = {
    f_8C0E737A, f_8C0E7410, f_8C0E7690, f_8C0E7898,
    f_8C0E79FC, f_8C0E7D7E, f_8C0E7F2A, f_8C0E7F64,
    f_8C0E84DE, f_8C0E806C, f_8C0E82D0, f_8C0E84DE,
    f_8C0E84DE, f_8C0E84DE, f_8C0E84DE, f_8C0E84DE,
    f_8C0E84DE, f_8C0E84DE, f_8C0E84DE, f_8C0E84DE,
};

/* when it is over: 0 not yet, 1 yes, 2 yes and the next one starts at once */
long (*g_8C131D88[20])(long k, long n, FTR *o) = {
    f_8C0E8670, f_8C0E880A, f_8C0E8670, f_8C0E886C,
    f_8C0E8962, f_8C0E8962, f_8C0E8B8C, f_8C0E880A,
    f_8C0E8E60, f_8C0E8962, f_8C0E8962, f_8C0E8F38,
    f_8C0E8F38, f_8C0E8F38, f_8C0E8F38, f_8C0E8F38,
    f_8C0E8EE0, f_8C0E8F38, f_8C0E8F38, f_8C0E8F94,
};

/* and those that only ask something */
#define NONE ((long (*)(long, FTR *))f_8C0E84DE)
long (*g_8C131DD8[20])(long n, FTR *o) = {
    NONE, NONE, NONE, NONE,
    NONE, NONE, NONE, NONE,
    f_8C0E6D26, NONE, NONE, f_8C0E66A6,
    f_8C0E6764, f_8C0E686C, f_8C0E6614, f_8C0E6A24,
    f_8C0E6444, f_8C0E6C42, f_8C0E6E50, NONE,
};

/* the option's settings and the test menu's */
unsigned char g_8C131E28 = 0;          /* the debug lines' row */
unsigned char g_8C131E29 = 0;          /* the difficulty */
unsigned char g_8C131E2A = 0;          /* the stage */
unsigned short g_8C131E2C = 0;         /* the time left */
char g_8C131E2E = 0;                   /* what the test menu adds to the level */
long g_8C131E30 = 0;
unsigned short g_8C131E34 = 0;                  /* the action the test menu plays */
long g_8C131E38 = 0;
long g_8C131E3C = 0;
long g_8C131E40 = 0;
long g_8C131E44 = 0;                   /* guarding by itself since it was hit */
unsigned char g_8C131E48 = 0;          /* and for how long it has not been */
char g_8C131E49 = 0;                   /* the grade's parts */
char g_8C131E4A = 0;
char g_8C131E4B = 0;
char g_8C131E4C = 0;
char g_8C131E4D = 0;
char g_8C131E4E = 0;

/* the file's variables, in the order they have in RAM (8C36A294-8C36A320) */
unsigned char g_8C36A294;               /* the grade */
unsigned char g_8C36A295;               /* the guard */
FTR *g_8C36A298;                        /* who it guards from */
FTR *g_8C36A29C;                        /* the shot it has seen */
unsigned char g_8C36A2A0[128];          /* nothing refers to it */

void f_8C0E23BC(FTR *o)
{
    o->p520 = 0;
    o->w524 = 0;
    o->w526 = 0;
    o->b528 = 0;
    o->b529 = 0;
    o->l532 = 1;
    o->l536 = 1;
    o->b540 = 255;
    o->l544 = 0;
    o->w548 = 0;
    o->w550 = 0;
    o->p560 = 0;
    o->w564 = 0;
    o->l568 = 0;
    o->l572 = 0;
    o->w576 = 0;
    o->w578 = 0;
    o->w580 = 0;
    o->w552 = 0;
    o->w554 = 0;
    o->w584 = 0;
    o->w586 = 0;
    o->w556 = 0;
    o->b596 = 0;
    o->w588 = 0;
    o->b606 = 0;
    o->b607 = 0;
    o->b608 = 0;
}

long f_8C0E24E4(FTR *o)
{
    long next;
    FTR *q;
    long wait;
    long again;
    long r;
    long side;
    long mine;
    long n;

    if (!o) {
        return 0;
    }
    q = f_8C0A3836(o->l220);
    if (!q) {
        return 0;
    }
    side = (q->l220 & 12) >> 2;
    mine = (o->l220 & 12) >> 2;
    if (o->l1176 & 64 && o->b606 != o->b247) {
        f_8C0E23BC(o);
        o->b606 = o->b247;
    }
    o->w578++;
    next = 0;
    o->l572 &= ~65536;
    g_8C36A294 = f_8C0E4E98(o);
    if (!g_8C131E30) {
    }
    if (o->l1172 & 1 || o->l1164 & 8192) {
        o->l568 |= 32;
    }
    if (o->l1172 & 1) {
        if (!(o->l572 & 0x40000)) {
            o->p520 = 0;
            o->l572 |= 0x40000;
        }
    } else {
        o->l572 &= ~0x40000;
    }
    if (o->l1164 & 8192 && f_8C096722(o)) {
        o->p520 = 0;
    }
    if (f_8C0E2B00(o)) {
        o->w584 = 0;
        o->w586 = 0;
        return 0;
    }
    if (!(o->l568 & 64) && f_8C0E2CC8(o)) {
        o->w584 = 0;
        o->w586 = 0;
        return 0;
    }
    if (o->w578 > 2400) {
        next = 1;
    }
    if (!o->p520) {
        next = 1;
    } else if (o->p520[0] == 255) {
        next = 1;
    }
    if (next) {
        switch (o->b529) {
        case 0:
            wait = f_8C0E6F74();
            if (wait < 0) {
                wait = 0;
            }
            o->b528 = wait;
            o->b529 = 1;
        case 1:
            if (o->b528) {
                o->b528--;
                return 0;
            }
            o->b529 = 2;
        case 2:
            if (!(o->l1168 & 2) || o->l1164 & 8192 || o->l1172 & 1 || o->l1172 & 512) {
                f_8C0E44AE(o);
                f_8C0E2A4A(o);
            } else {
                return 0;
            }
            break;
        }
    }
    f_8C0E6290(o);
    n = 0;
    do {
        again = 0;
        if (n > 10) {
            break;
        }
        if (!o->p520) {
            o->b540 = 255;
        } else {
            o->b540 = o->p520[0];
        }
        f_8C0E4660(o->b540, o);
        r = f_8C0E46C4(o->b540, o);
        if (r) {
            if (o->p520) {
                o->p520++;
                n++;
                if (r == 2) {
                    again = 1;
                }
            }
            o->w550 = 0;
            o->w580 = o->w578;
            o->w578 = 0;
        }
    } while (again);
    f_8C0E483C(o);
    return 0;
}

long f_8C0E2890(long how, FTR *o)
{
    long next;
    FTR *q;
    unsigned char *p;
    unsigned short *tbl;
    long side;

    q = f_8C0A3836(o->l220);
    if (q == 0) {
        return 1;
    }
    side = (q->l220 & 12) >> 2;
    next = 0;
    if (o->l1172 & 1) {
        o->p520 = 0;
        return 0;
    }
    if (o->p520 == 0) {
        next = 1;
    } else if (o->p520[0] == 255) {
        next = 1;
    }
    o->b602 = f_8C0E5E5A(o);
    f_8C0E532C(o);
    if (next != 0) {
        if (!(o->l1168 & 2) || o->l1164 & 8192 && !(o->l1164 & 16384)) {
            switch (how) {
            case 0:
                tbl = f_8C0BCD48(o->l220, o->w234, o->b247, 5);
                tbl += g_8C131E34 + 1;
                p = f_8C0BCD48(o->l220, o->w234, o->b247, 5);
                p += tbl[0];
                o->p520 = p;
                o->w600 = g_8C131E34;
                break;
            case 1:
                o->p520 = g_8C35AB50;
                o->w600 = 0;
                break;
            }
            f_8C0E2A4A(o);
        } else {
            return 1;
        }
    }
    return 0;
}

void f_8C0E2A4A(FTR *o)
{
    o->w580 = o->w578;
    o->w578 = 0;
    o->b529 = 0;
    o->w550 = 0;
    o->l568 = 0;
    o->w564 = 0;
    o->l532 = 1;
    o->w556 = 0;
    o->w588 = 0;
    o->l572 &= ~0x20000;
    o->w552 = 0;
    o->w554 = 0;
    o->w584 = 0;
    o->w586 = 0;
    o->b607 = 0;
    o->b608 = 0;
}

long f_8C0E2B00(FTR *o)
{
    FTR *q;
    long side;

    q = f_8C0A3836(o->l220);
    if (q == 0) {
        return 1;
    }
    side = (q->l220 & 12) >> 2;
    if (q->l1176 & 16384) {
        if (!(o->l572 & 2) && o->l1172 & 1) {
            o->l572 |= 2;
            if (f_8C0E4048(o) != 0) {
            }
        }
        o->p520 = 0;
        return 1;
    }
    o->l572 &= ~2;
    if (o->l1176 & 8192) {
        if (!(o->l572 & 1) && o->l28 < 0) {
            o->l572 |= 1;
            if (f_8C0E40A8(o) != 0) {
            }
        }
        o->p520 = 0;
        return 1;
    }
    o->l572 &= ~1;
    if (o->l1172 & 128) {
        if (f_8C0E3FD0(o) != 0) {
        }
        return 1;
    }
    if (g_8C131E3C != 0) {
        if (o->l1172 & 1 || o->l1172 & 1024) {
            if (!(o->l572 & 16384)) {
                o->l572 |= 16384;
                f_8C0E41E0(o);
            }
            if (o->l572 & 32768) {
                f_8C0E4920(o);
                return 1;
            }
        } else {
            o->l572 &= ~16384;
            o->l572 &= ~32768;
        }
    }
    return 0;
}

long f_8C0E2CC8(FTR *o)
{
    FTR *q;
    long side;
    TASK *t;
    long i;
    long near;
    long r;

    q = f_8C0A3836(o->l220);
    if (q == 0) {
        return 1;
    }
    side = (q->l220 & 12) >> 2;
    near = 0;
    for (i = 0; i < 6; i++) {
        t = g_8C27CBA4[side].t152[i];
        if (f_8C0E3004(1, o, t, &near) != 0) {
            return 1;
        }
    }
    for (i = 0; i < 8; i++) {
        t = g_8C27CBA4[side].t208[i];
        if (f_8C0E3004(0, o, t, &near) != 0) {
            return 1;
        }
    }
    if (near == 0) {
        o->l572 &= ~16;
        o->l572 &= ~32;
        o->l572 &= ~64;
    }
    if ((q->b516 >= 120 && q->b516 <= 127) || (q->b516 >= 140 && q->b516 <= 150) || (q->b516 >= 176 && q->b516 <= 181) || (q->b516 >= 216 && q->b516 <= 221)) {
        o->l572 |= 2048;
    } else {
        o->l572 &= ~2048;
    }
    if (f_8C0B8096(o, side) != 0) {
        if (!(o->l1172 & 512)) {
            r = 0;
            if (!(o->l572 & 256)) {
                o->l572 |= 256;
                r = f_8C0E3D84(o);
            } else if (q->l1176 & 128) {
                r = f_8C0E3E00(o);
            }
            if (r != 0) {
                f_8C0E4D58(o);
                return 1;
            }
        }
    } else {
        o->l572 &= ~512;
        o->l572 &= ~1024;
        o->l572 &= ~256;
    }
    if (o->l1172 & 1024) {
        if (!(o->l572 & 4)) {
            o->l572 |= 4;
            if (f_8C0E3E7A(o) != 0) {
                o->l572 |= 8;
            }
        }
        if (o->l572 & 8) {
            f_8C0E4896(o);
        }
        o->p520 = 0;
    } else {
        o->l572 &= ~4;
        o->l572 &= ~8;
    }
    if (o->l572 & 1024) {
        f_8C0E4A08(o);
    }
    if (o->l1172 & 512) {
        o->l572 |= 512;
        if (q->l1176 & 128 && f_8C0E3EF2(o) != 0) {
            o->p520 = 0;
        }
        return 1;
    }
    return 0;
}

long f_8C0E3004(long all, FTR *o, TASK *t, long *near)
{
    FTR *b;

    if (t == 0) {
        return 0;
    }
    b = t->work;
    if (b == 0) {
        return 0;
    }
    if (!(b->l1168 & 1)) {
        return 0;
    }
    if (o->b140 & 2) {
        if (o->w0 > b->w0) {
            return 0;
        }
    } else if (o->w0 < b->w0) {
        return 0;
    }
    *near = 1;
    o->l572 |= 4;
    if (f_8C0E30D0(o, b) != 0) {
        if (all == 0) {
        } else {
        }
        return 1;
    }
    return 0;
}

long f_8C0E30D0(FTR *o, FTR *b)
{
    long unk0[2];

    o->w582--;
    if ((b->b516 >= 120 && b->b516 <= 127) || (b->b516 >= 140 && b->b516 <= 152) || (b->b516 >= 216 && b->b516 <= 221) || b->b516 == 191) {
        o->l572 |= 2048;
    } else {
        o->l572 &= ~2048;
    }
    g_8C36A29C = b;
    if (!(o->l572 & 32)) {
        if (o->w582 <= 0) {
            o->l572 &= ~16;
        }
        if (!(o->l572 & 16)) {
            o->l572 |= 16;
            o->w582 = f_8C0E5E02();
            f_8C0E42D4(o, b);
        }
    }
    if (o->l572 & 32) {
        if (o->w582 <= 0) {
            o->l572 &= ~32;
        }
        if (f_8C0E4A8C(o, b) != 0) {
            return 1;
        }
    }
    return 0;
}

/* the test menu's lines: what the computer is doing, and why */
void f_8C0E322E(long mode, FTR *o, FTR *q)
{
    long y = 13;
    long n;
    unsigned char lv;
    unsigned char no;
    char *type[3] = { "", "STAND", "CROUCH" };
    char *range[6] = { "", "S.SHORT", "SHORT", "MIDDLE", "LONG", "S.LONG" };
    char *flag[2] = { "Off", "On" };
    char *level[3] = { "Ground", "Up    ", "Down  " };

    if ((g_8C35AB3C[0] & 32) == 0) {
        return;
    }
    switch (mode) {
    case 0:
        njPrint(LOC(y, g_8C131E28), "Mode : Play");
        njPrintColor(0xFFFF0000);
        njPrint(LOC(y + 4, g_8C131E28), "Distance %d", o->b597);
        njPrintColor(0xFF0088FF);
        njPrint(LOC(y + 5, g_8C131E28), "PackNo   %X", o->w598);
        njPrintColor(0xFFDDDD00);
        njPrint(LOC(y + 6, g_8C131E28), "ActionNo %X", o->w600);
        njPrintColor(0xFFFF0000);
        njPrint(LOC(y + 7, g_8C131E28), "PlayNo   %X", o->b540);
        njPrint(LOC(y + 8, g_8C131E28), "PlayTimer %d", o->w524);
        njPrint(LOC(y + 9, g_8C131E28), "ActionTimer %d", o->w578);
        break;
    case 1:
        njPrintColor(0xFFFF0000);
        njPrint(LOC(y, g_8C131E28), "Mode : TestPlay");
        njPrint(LOC(y + 4, g_8C131E28), "Distance %d", o->b597);
        njPrintColor(0xFFDDDD00);
        njPrint(LOC(y + 5, g_8C131E28), "ActionNo %X", o->w600);
        njPrintColor(0xFFFF0000);
        njPrint(LOC(y + 6, g_8C131E28), "PlayNo   %X", o->b540);
        njPrint(LOC(y + 7, g_8C131E28), "PlayTimer %d", o->w524);
        break;
    case 2:
        njPrintColor(0xFFFFFFFF);
        njPrint(LOC(y, g_8C131E28), "Mode : Wait %d/%d", o->b528, f_8C0E6F74());
        break;
    case 3:
        njPrintColor(0xFFFFFF00);
        njPrint(LOC(y, g_8C131E28), "Mode : Guard");
        break;
    case 4:
        njPrintColor(0xFF00FF00);
        njPrint(LOC(y, g_8C131E28), "Mode : HGuard");
        break;
    case 5:
        njPrintColor(0xFF0000FF);
        njPrint(LOC(y, g_8C131E28), "Mode : Down");
        break;
    case 6:
        njPrintColor(0xFF0000FF);
        njPrint(LOC(y, g_8C131E28), "Mode : Throw");
        break;
    case 13:
        njPrintColor(0xFF0000FF);
        njPrint(LOC(y, g_8C131E28), "Mode : Piyo");
        break;
    case 7:
        njPrintColor(0xFF00FFFF);
        njPrint(LOC(y, g_8C131E28), "Mode : Bullet");
        njPrintColor(0xFFFF0000);
        break;
    case 8:
        njPrintColor(0xFF888888);
        break;
    case 9:
        njPrintColor(0xFFFF0000);
        njPrint(LOC(y, g_8C131E28), "Mode : Deffence");
        break;
    case 10:
        njPrintColor(0xFF00FFFF);
        switch (o->w576) {
        case 0:
            njPrint(LOC(y + 10, g_8C131E28), "Flag : BulletGuard");
            break;
        case 1:
            njPrint(LOC(y + 10, g_8C131E28), "Flag : BulletStep");
            break;
        default:
            njPrint(LOC(y + 10, g_8C131E28), "Flag : BulletJump");
            break;
        }
        break;
    case 11:
        njPrintColor(0xFFFF8800);
        njPrint(LOC(y, g_8C131E28), "Mode : Option");
        njPrintColor(0xFFFF0000);
        njPrint(LOC(y + 4, g_8C131E28), "OptionD_Cond %X", q->b516);
        break;
    case 12:
        if (g_8C36A298) {
            n = g_8C36A298->b516;
        } else {
            n = o->b516;
        }
        njPrintColor(0xFFFF0000);
        njPrint(LOC(y, g_8C131E28), "Mode : AutoGuard");
        njPrint(LOC(y + 1, g_8C131E28), "D_Cond     %X", n);
        njPrint(LOC(y + 2, g_8C131E28), "Distance   %d", o->b597);
        njPrint(LOC(y + 3, g_8C131E28), "GuardType  %s", type[g_8C36A295]);
        njPrint(LOC(y + 4, g_8C131E28), "GuardRange %s", range[g_8C11315E[n]]);
        return;
        break;
    case 14:
        if (g_8C36A298) {
            n = g_8C36A298->b516;
        } else {
            n = o->b516;
        }
        njPrintColor(0xFFFF0000);
        njPrint(LOC(y, g_8C131E28), "Mode : FirstAutoGuard");
        njPrint(LOC(y + 1, g_8C131E28), "D_Cond     %X", n);
        njPrint(LOC(y + 2, g_8C131E28), "Distance   %d", o->b597);
        njPrint(LOC(y + 3, g_8C131E28), "GuardType  %s", type[g_8C36A295]);
        njPrint(LOC(y + 4, g_8C131E28), "GuardRange %s", range[g_8C11315E[n]]);
        if (g_8C131E44 == 0) {
            njPrintColor(0xFF0000FF);
        }
        njPrint(LOC(y + 5, g_8C131E28), "GuardFlag   %s", flag[g_8C131E44]);
        return;
        break;
    }
    njPrintColor(0xFFFF0000);
    njPrint(LOC(y + 1, g_8C131E28), "Grade %2d(%d+%d+%d+%d+%d+%d)", g_8C36A294, g_8C131E49, g_8C131E4A,
        g_8C131E4B, g_8C131E4C, g_8C131E4D, g_8C131E4E);
    lv = o->b603 >> 6;
    no = o->b603 & 63;
    njPrint(LOC(y + 2, g_8C131E28), "Level %s %d(%d)", level[lv], no, g_8C131E2E);
    if (mode != 7 && mode != 10) {
        njPrintColor(0xFFDD00DD);
        njPrint(LOC(y + 3, g_8C131E28), "D_Cond   %X", o->b602);
    }
    njPrintColor(0xFFFF0000);
    njPrint(LOC(y + 9, g_8C131E28), "ActionTimer %d", o->w578);
}

void f_8C0E3C12(FTR *o)
{
    FTR *q;
    long side;
    long mine;
    long unk0;

    q = f_8C0A3836(o->l220);
    if (q == 0) {
        return;
    }
    side = (q->l220 & 12) >> 2;
    mine = (o->l220 & 12) >> 2;
    g_8C36A295 = 0;
    g_8C36A298 = 0;
    f_8C0E532C(o);
    f_8C0E7410(2, o);
}

void f_8C0E3C86(FTR *o)
{
    FTR *q;
    long side;
    long mine;
    long unk0;

    q = f_8C0A3836(o->l220);
    if (q == 0) {
        return;
    }
    side = (q->l220 & 12) >> 2;
    mine = (o->l220 & 12) >> 2;
    g_8C36A295 = 0;
    g_8C36A298 = 0;
    f_8C0E532C(o);
    if (!(o->l1172 & 512) && !(o->l1172 & 1)) {
        g_8C131E48++;
    } else if (o->l1172 & 1) {
        g_8C131E48 = 0;
        g_8C131E44 = 1;
    }
    if (o->l1172 & 512) {
        g_8C131E48 = 0;
    }
    if (g_8C131E48 > 15) {
        g_8C131E44 = 0;
    }
    if (g_8C131E44 != 0) {
        f_8C0E7410(2, o);
    }
}

long f_8C0E3D84(FTR *o)
{
    long unk8[4];
    FTR *q;
    long mine;

    mine = (o->l220 & 12) >> 2;
    q = f_8C0A3836(o->l220);
    if (q == 0) {
        return 0;
    }
    if (o->l572 & 2048) {
        return 0;
    }
    if (f_8C0E5B58(1) == 0) {
        return 0;
    }
    return 1;
}

long f_8C0E3E00(FTR *o)
{
    long unk8[4];
    FTR *q;
    long mine;

    mine = (o->l220 & 12) >> 2;
    q = f_8C0A3836(o->l220);
    if (q == 0) {
        return 0;
    }
    if (o->l572 & 2048) {
        return 0;
    }
    if (f_8C0E5B58(2) == 0) {
        return 0;
    }
    return 1;
}

long f_8C0E3E7A(FTR *o)
{
    long unk8[2];
    long r;
    long unk0;

    if (f_8C0E5B58(3) == 0) {
        return 0;
    }
    r = f_8C0E5BE0(1, 3);
    switch (r) {
    case 0:
        o->w576 = 0;
        break;
    case 1:
        o->w576 = 1;
        break;
    case 2:
        o->w576 = 2;
        break;
    }
    return 1;
}

long f_8C0E3EF2(FTR *o)
{
    long unk16[2];
    long r;
    long unk8;
    FTR *q;
    long side;

    q = f_8C0A3836(o->l220);
    if (q == 0) {
        return 0;
    }
    side = (q->l220 & 12) >> 2;
    if (o->l572 & 2048) {
        return 0;
    }
    if (f_8C0B8096(o, side) == 0) {
        return 0;
    }
    r = f_8C0E5BE0(2, 3);
    switch (r) {
    case 0:
        o->l572 &= ~1024;
        break;
    case 1:
        o->l572 |= 1024;
        break;
    case 2:
        o->l572 &= ~1024;
        return 0;
    }
    return 1;
}

long f_8C0E3FD0(FTR *o)
{
    long unk12;
    long r;
    long unk4;
    long port;

    port = f_8C07A3E2(o->l220);
    if (f_8C0E5B58(0) == 0) {
        return 0;
    }
    r = (long)((float)rand() * 0.000244140630f);
    f_8C08104C(port, (r + 2), 0, 1);
    return 1;
}

long f_8C0E4048(FTR *o)
{
    FTR *q;

    q = f_8C0A3836(o->l220);
    if (q == 0) {
        return 0;
    }
    if (f_8C0E5B58(6) == 0) {
        return 0;
    }
    f_8C08148C(o);
    return 1;
}

long f_8C0E40A8(FTR *o)
{
    if (f_8C0E40E8(o) != 0) {
        return 1;
    }
    if (f_8C0E4164(o) != 0) {
        return 1;
    }
    return 0;
}

long f_8C0E40E8(FTR *o)
{
    long unk8[3];
    long port;
    FTR *q;

    q = f_8C0A3836(o->l220);
    if (q == 0) {
        return 0;
    }
    port = f_8C07A3E2(o->l220);
    if (f_8C0E5B58(4) == 0) {
        return 0;
    }
    f_8C08104C(port, 4, 768, 1);
    return 1;
}

long f_8C0E4164(FTR *o)
{
    long unk8[3];
    long port;
    FTR *q;

    q = f_8C0A3836(o->l220);
    if (q == 0) {
        return 0;
    }
    port = f_8C07A3E2(o->l220);
    if (f_8C0E5B58(5) == 0) {
        return 0;
    }
    f_8C08104C(port, 8, 768, 1);
    return 1;
}

void f_8C0E41E0(FTR *o)
{
    long side;
    long i;
    long max;
    long best;
    long v;
    long r;

    r = (long)((float)rand() * 0.00012207031251f);
    if (r != 0) {
        return;
    }
    side = (o->l220 & 12) >> 2;
    max = 0;
    best = g_8C27CBA4[side].b3;
    for (i = 0; i < g_8C27CBA4[side].b5; i++) {
        v = g_8C27CBA4[side].m[g_8C27CBA4[side].b40[i]].w8;
        if (max < v) {
            max = v;
            best = i;
        }
    }
    o->b605 = g_8C27CBA4[side].b40[best];
    o->l572 |= 32768;
}

long f_8C0E42D4(FTR *o, FTR *b)
{
    long unk24[2];
    long r;
    long unk16;
    long n;
    long high;
    long type;
    long kind;

    if (f_8C0E5B58(7) == 0 && !(o->l572 & 8192)) {
        return 0;
    }
    r = f_8C0E5BE0(4, 3);
    o->l572 |= 32;
    o->w582 = 500;
    high = g_8C11325E[b->b516];
    type = g_8C11305E[b->b516];
    kind = g_8C11335E[b->b516];
    switch (r) {
    case 0:
        if (kind == 5) {
            o->l572 &= ~16;
            o->l572 &= ~32;
            o->l572 |= 8192;
            return 0;
        }
        o->w576 = 0;
        break;
    case 1:
        if (high == 4 || kind == 2 || kind == 9) {
            o->l572 &= ~16;
            o->l572 &= ~32;
            o->l572 |= 8192;
            return 0;
        }
        o->w576 = 1;
        break;
    case 2:
        if (high == 4 || high == 3 || kind == 4 || type == 1 || kind == 8 || kind == 9) {
            o->l572 &= ~16;
            o->l572 &= ~32;
            o->l572 |= 8192;
            return 0;
        }
        o->l572 &= ~64;
        n = f_8C0E5C90(b);
        o->w576 = n + 2;
        break;
    }
    o->l572 &= ~8192;
    return 1;
}

void f_8C0E44AE(FTR *o)
{
    long dist;
    FTR *q;
    long cond;
    unsigned char *p;
    unsigned short *tbl;
    long unk8;
    long pack;
    long act;

    q = f_8C0A3836(o->l220);
    if (q == 0) {
        return;
    }
    cond = f_8C0E5E5A(o);
    o->b602 = cond;
    if (cond == 255) {
        o->p520 = 0;
        return;
    }
    dist = f_8C0E532C(o);
    p = f_8C0BCD48(o->l220, o->w234, o->b247, 4);
    if (p == 0) {
        return;
    }
    p += cond * 8 + dist + 2;
    pack = p[0];
    o->w598 = pack;
    p = f_8C0BCD48(o->l220, o->w234, o->b247, 3);
    if (p == 0) {
        return;
    }
    p += pack * 24 + 2;
    act = f_8C0E51EC(o, p);
    o->w600 = act;
    tbl = f_8C0BCD48(o->l220, o->w234, o->b247, 5);
    if (tbl == 0) {
        return;
    }
    tbl += act + 1;
    p = f_8C0BCD48(o->l220, o->w234, o->b247, 5);
    if (p == 0) {
        return;
    }
    p += tbl[0];
    o->p520 = p;
}

void f_8C0E4660(unsigned char c, FTR *o)
{
    long k;
    long n;

    k = f_8C0E4DF4(c);
    n = f_8C0E4E4A(c, k);
    if (o->w524 > 0) {
        o->w524--;
    } else {
        o->w524 = 0;
    }
    g_8C131D38[k](n, o);
}

long f_8C0E46C4(unsigned char c, FTR *o)
{
    long n;
    long k;
    long r;

    k = f_8C0E4DF4(c);
    n = f_8C0E4E4A(c, k);
    r = g_8C131D88[k](k, n, o);
    return r;
}

void f_8C0E4710(FTR *o, FTR *q)
{
    long type;

    if (q == 0) {
        q = f_8C0A3836(o->l220);
        if (q == 0) {
            return;
        }
    }
    g_8C36A298 = q;
    type = g_8C11305E[q->b516];
    switch (type) {
    case 1:
    case 2:
    case 3:
        g_8C36A295 = 1;
        break;
    case 4:
        g_8C36A295 = 2;
        break;
    default:
        g_8C36A295 = 1;
        break;
    }
}

void f_8C0E47A0(FTR *o, FTR *q)
{
    long type;
    long port;

    o->l572 |= 128;
    port = f_8C07A3E2(o->l220);
    type = g_8C11305E[q->b516];
    switch (type) {
    case 1:
    case 2:
    case 3:
        f_8C08104C(port, 8, 0, 1);
        break;
    case 4:
        f_8C08104C(port, 7, 0, 1);
        break;
    default:
        f_8C08104C(port, 8, 0, 1);
        break;
    }
}

void f_8C0E483C(FTR *o)
{
    long port;

    if (!o->w584 && !o->w586) {
        return;
    }
    port = f_8C07A3E2(o->l220);
    f_8C08104C(port, o->w586, o->w584, 1);
}

void f_8C0E4896(FTR *o)
{
    long mine;

    mine = (o->l220 & 12) >> 2;
    switch (o->w576) {
    case 0:
        o->l532 = 1;
        f_8C0E79FC(8, o);
        break;
    case 1:
        o->l532 = 1;
        f_8C0E79FC(6, o);
        break;
    case 2:
        o->l532 = 1;
        f_8C0E79FC(7, o);
        break;
    }
}

void f_8C0E4920(FTR *o)
{
    long side;
    long at;
    long i;
    unsigned char none;

    at = 0;
    none = 255;
    side = (o->l220 & 12) >> 2;
    for (i = 0; i < g_8C27CBA4[side].b5; i++) {
        if (g_8C27CBA4[side].b40[i] == o->b605) {
            at = i;
            break;
        }
    }
    switch (at) {
    case 0:
        return;
    case 1:
        if (f_8C0E60C6(o, 0) != 0) {
            o->l532 = 1;
            f_8C0E79FC(9, o);
        }
        break;
    case 2:
        if (f_8C0E60C6(o, 1) != 0) {
            o->l532 = 1;
            f_8C0E79FC(10, o);
        }
        break;
    }
}

void f_8C0E4A08(FTR *o)
{
    FTR *q;
    long unk0[3];

    q = f_8C0A3836(o->l220);
    if (q == 0) {
        return;
    }
    if (o->l572 & 128) {
        f_8C0E7410(2, o);
    } else if (o->b540 == 11) {
        f_8C0E7410(1, o);
    } else {
        f_8C0E7410(0, o);
    }
    o->l568 &= ~64;
}

long f_8C0E4A8C(FTR *o, FTR *b)
{
    long mine;
    long dist;
    long range;
    long unk8;
    long cond;
    long unk0;

    mine = (o->l220 & 12) >> 2;
    dist = f_8C0E54BC(o, b);
    cond = b->b516;
    range = f_8C0E5B20(o, b);
    if (o->l572 & 2048) {
        return 0;
    }
    if (f_8C0E5798(o, b) == 0) {
        return 0;
    }
    if (range < dist) {
        return 0;
    }
    if (o->l1168 & 8192 && o->w524 == 0) {
        o->l572 &= ~32;
        return 0;
    }
    switch (o->w576) {
    case 0:
        o->l572 |= 512;
        f_8C0E7410(2, o);
        o->l568 &= ~64;
        break;
    case 1:
        if (f_8C0E4C02(o, b) == 0) {
            return 0;
        }
        break;
    case 2:
    case 3:
        if (f_8C0E4C8C(o, b, (o->w576 - 2)) == 0) {
            return 0;
        }
        break;
    case 4:
    case 5:
        if (f_8C0E4C8C(o, b, (o->w576 + 5)) == 0) {
            return 0;
        }
        break;
    }
    return 1;
}

long f_8C0E4C02(FTR *o, FTR *b)
{
    long dist;

    dist = f_8C0E54BC(o, b);
    if (dist < 1) {
        o->l572 &= ~16;
        o->l572 &= ~32;
        o->l572 |= 8192;
        return 0;
    }
    if (!(o->l572 & 64)) {
        o->l572 |= 64;
        o->l532 = 1;
        f_8C0E79FC(3, o);
    }
    return 1;
}

long f_8C0E4C8C(FTR *o, FTR *b, long n)
{
    long dist;

    dist = f_8C0E54BC(o, b);
    if (dist < 1) {
        o->l572 &= ~16;
        o->l572 &= ~32;
        o->l572 |= 8192;
        return 0;
    }
    if (!(o->l572 & 64)) {
        o->l572 |= 64;
        o->w524 = 5;
        o->l532 = 1;
    }
    if (o->w524 > 0) {
        o->w524--;
    } else {
        o->w524 = 0;
    }
    f_8C0E7898(n, o);
    if (!o->w524) {
        o->l532 = 1;
    }
    return 1;
}

void f_8C0E4D58(FTR *o)
{
    long mine;
    long r;

    mine = (o->l220 & 12) >> 2;
    r = f_8C0E5BE0(3, 3);
    switch (r) {
    case 0:
        o->l572 |= 1024;
        f_8C0E7410(2, o);
        o->l568 &= ~64;
        break;
    case 1:
        o->l532 = 1;
        f_8C0E79FC(3, o);
        break;
    case 2:
        o->l532 = 1;
        f_8C0E79FC(4, o);
        break;
    }
}

long f_8C0E4DF4(unsigned char c)
{
    long i;

    for (i = 0; i < 20; i++) {
        if (c <= g_8C113468[i] && c >= 0) {
            break;
        }
    }
    if (i == 20) {
        i = 19;
    }
    return i;
}

long f_8C0E4E4A(unsigned char c, long k)
{
    long r;

    if (k >= 20) {
        r = 0;
    }
    if (k > 0) {
        r = (c - g_8C113468[k - 1]) - 1;
    } else {
        r = c;
    }
    return r;
}

long f_8C0E4E98(FTR *o)
{
    long grade;
    unsigned char *p;
    long mine;
    FTR *q;
    long side;
    long stage;
    long level;
    long lead;
    long life;
    long time;
    long men;
    long his;
    long match;

    q = f_8C0A3836(o->l220);
    if (q == 0) {
        return 0;
    }
    side = (q->l220 & 12) >> 2;
    mine = (o->l220 & 12) >> 2;
    stage = f_8C0E5ADC();
    level = f_8C0E5AFA();
    life = f_8C0E50C8(o);
    lead = f_8C0E5128(o);
    time = f_8C0E5198();
    men = f_8C0E5FC0(mine);
    his = f_8C0E5FC0(side);
    match = f_8C0E5FEC(o, q);
    grade = 0;
    p = f_8C0BCE14(0);
    if (p == 0) {
        return 0;
    }
    p += level * 8 + stage;
    g_8C131E49 = p[0];
    grade += p[0];
    p = f_8C0BCE14(1);
    if (p == 0) {
        return 0;
    }
    p += stage;
    g_8C131E4A = p[0];
    grade += p[0];
    p = f_8C0BCE14(2);
    if (p == 0) {
        return 0;
    }
    p += time;
    g_8C131E4B = p[0];
    grade += p[0];
    p += lead * 5;
    g_8C131E4B += p[0];
    grade += p[0];
    p = f_8C0BCE14(3);
    if (p == 0) {
        return 0;
    }
    p += life;
    g_8C131E4C = p[0];
    grade += p[0];
    p += lead * 4;
    g_8C131E4C += p[0];
    grade += p[0];
    p = f_8C0BCE14(4);
    if (p == 0) {
        return 0;
    }
    p += his * 3 + men;
    g_8C131E4D = p[0];
    grade += p[0];
    g_8C131E4E = match;
    grade += match;
    if (grade >= 16) {
        grade = 15;
    }
    return grade;
}

/* in quarters: 0 nearly all, 3 almost none */
long f_8C0E50C8(FTR *o)
{
    long life;

    life = f_8C0A3A18(o->l220);
    if (life >= 84) {
        return 0;
    } else if (life >= 56) {
        return 1;
    } else if (life >= 28) {
        return 2;
    } else {
        return 3;
    }
}

long f_8C0E5128(FTR *o)
{
    FTR *q;
    long mine;
    long his;

    q = f_8C0A3836(o->l220);
    if (q == 0) {
        return 1;
    }
    mine = (short)f_8C0A3A18(o->l220);
    his = (short)f_8C0A3A18(q->l220);
    if (mine > his) {
        return 1;
    }
    return 2;
}

long f_8C0E5198(void)
{
    long time;

    time = g_8C131E2C;
    if (time >= 50) {
        return 0;
    } else if (time >= 40) {
        return 1;
    } else if (time >= 30) {
        return 2;
    } else if (time >= 20) {
        return 3;
    } else {
        return 4;
    }
}

unsigned char f_8C0E51EC(FTR *o, unsigned char *p)
{
    long where;
    long n;
    long unk8;
    long r;
    long lv;

    if (!(o->l1168 & 8192)) {
        where = 0;
    } else if (o->l28 < 0) {
        where = 2;
    } else {
        where = 1;
    }
    switch (where) {
    case 0:
        lv = f_8C0E58E0();
        lv += g_8C131E2E;
        if (lv < 0) {
            lv = 0;
        }
        if (lv >= 8) {
            lv = 7;
        }
        o->b603 = lv;
        p += g_8C113050[lv];
        n = 4;
        break;
    case 1:
        lv = f_8C0E5988();
        o->b603 = lv;
        o->b603 |= 64;
        p += g_8C113058[lv];
        n = 2;
        break;
    case 2:
        lv = f_8C0E5988();
        o->b603 = lv;
        o->b603 |= 128;
        p += g_8C11305B[lv];
        n = 2;
        break;
    }
    r = (long)(((float)rand() * (float)n) * 3.0517579e-05f);
    p += r;
    return p[0];
}

long f_8C0E532C(FTR *o)
{
    long r;
    FTR *q;
    long k;
    unsigned char *p;
    long lim;
    long dist;
    long i;
    long near;
    long far;

    q = f_8C0A3836(o->l220);
    if (q == 0) {
        return 0;
    }
    p = f_8C0BCD48(o->l220, o->w234, o->b247, 0);
    if (p == 0) {
        return 0;
    }
    p += PORT_HOST(q->w234) * 72;
    near = p[60] * 2;
    far = p[66] * 2;
    if ((r = f_8C0E6194(o, q, near, far)) != 0) {
        o->b597 = r + 4;
        return r + 4;
    }
    dist = (long)(fabsf((float)(q->w0 - o->w0)));
    k = f_8C0E55CA(o);
    p = f_8C0BCD48(o->l220, o->w234, o->b247, 0);
    if (p == 0) {
        return 0;
    }
    p += PORT_HOST(q->w234) * 72;
    p += k * 6;
    lim = 0;
    for (i = 0; i < 4; i++) {
        lim = p[0] * 2;
        if (lim >= dist) {
            break;
        }
        p++;
    }
    r = i;
    o->b597 = r;
    return r;
}

long f_8C0E54BC(FTR *o, FTR *b)
{
    long r;
    FTR *q;
    long k;
    unsigned char *p;
    long lim;
    long dist;
    long i;

    r = 0;
    q = f_8C0A3836(o->l220);
    if (q == 0) {
        return 0;
    }
    dist = (long)(fabsf((float)(b->w0 - o->w0)));
    if (!(o->l1168 & 8192)) {
        k = 8;
    } else {
        k = 9;
    }
    p = f_8C0BCD48(o->l220, o->w234, o->b247, 0);
    if (p == 0) {
        return 0;
    }
    p += PORT_HOST(q->w234) * 72;
    p += k * 6;
    lim = 0;
    for (i = 0; i < 4; i++) {
        lim = p[0] * 2;
        if (lim >= dist) {
            break;
        }
        p++;
    }
    r = i;
    return r;
}

long f_8C0E55CA(FTR *o)
{
    long k;
    long unk8[2];
    FTR *q;
    long side;

    q = f_8C0A3836(o->l220);
    if (q == 0) {
        return 0;
    }
    side = (q->l220 & 12) >> 2;
    k = 0;
    if (o->l1168 & 8192) {
        k += 4;
    }
    if (q->l1168 & 8192) {
        k += 2;
    }
    if (f_8C0B8096(o, side) != 0) {
        k++;
    }
    return k;
}

long f_8C0E5658(FTR *o)
{
    long unk28;
    FTR *q;
    long k;
    unsigned char *p;
    long unk12;
    long up;
    long down;
    long y;

    q = f_8C0A3836(o->l220);
    if (q == 0) {
        return 0;
    }
    k = f_8C0E55CA(o);
    p = f_8C0BCD48(o->l220, o->w234, o->b247, 0);
    if (p == 0) {
        return 0;
    }
    p += PORT_HOST(q->w234) * 72;
    p += k * 6;
    up = p[4] * 2;
    down = p[5] * 2;
    if (up == 0 && down == 0) {
        return 1;
    }
    y = g_8C217998.ground - q->w2;
    if (k < 6) {
        if (q->w2 <= (g_8C217998.ground - up) && q->w2 >= (g_8C217998.ground - down)) {
            return 1;
        }
    } else if (q->w2 <= (o->w2 + up) && q->w2 >= (o->w2 - down)) {
        return 1;
    }
    return 0;
}

long f_8C0E5798(FTR *o, FTR *b)
{
    long unk24;
    FTR *q;
    long k;
    unsigned char *p;
    long unk8;
    long up;
    long down;

    q = f_8C0A3836(o->l220);
    if (q == 0) {
        return 0;
    }
    if (!(o->l1168 & 8192)) {
        k = 8;
    } else {
        k = 9;
    }
    p = f_8C0BCD48(o->l220, o->w234, o->b247, 0);
    if (p == 0) {
        return 0;
    }
    p += PORT_HOST(q->w234) * 72;
    p += k * 6;
    up = p[4] * 2;
    down = p[5] * 2;
    if (up == 0 && down == 0) {
        return 1;
    }
    if (k == 8) {
        if (b->w2 <= (g_8C217998.ground - up) && b->w2 >= (g_8C217998.ground - down)) {
            return 1;
        }
    } else if (b->w2 <= (o->w2 + up) && b->w2 >= (o->w2 - down)) {
        return 1;
    }
    return 0;
}

long f_8C0E58E0(void)
{
    unsigned char *p;
    long r;
    long sum;
    long i;

    p = f_8C0BCE14(7);
    if (p == 0) {
        return 0;
    }
    p += g_8C36A294 * 8;
    r = (long)((float)rand() * 0.0077819827f);
    sum = 0;
    for (i = 0; i < 8; i++) {
        sum += p[0];
        if (r <= sum) {
            break;
        }
        p++;
    }
    if (i >= 8) {
        i = 7;
    }
    return i;
}

long f_8C0E5988(void)
{
    unsigned char *p;
    long r;
    long sum;
    long i;

    p = f_8C0BCE14(8);
    if (p == 0) {
        return 0;
    }
    p += g_8C36A294 * 3;
    r = (long)((float)rand() * 0.0077819827f);
    sum = 0;
    for (i = 0; i < 3; i++) {
        sum += p[0];
        if (r <= sum) {
            break;
        }
        p++;
    }
    if (i >= 3) {
        i = 2;
    }
    return i;
}

long f_8C0E5A30(FTR *o)
{
    long unk0[2];

    if (o->l1164 & 0x20000000) {
        return 0;
    }
    if (o->l1164 & 0x40000000) {
        return 1;
    }
    return 2;
}

long f_8C0E5A74(unsigned char c)
{
    long n;
    long k;

    if (f_8C0E604C(c, 2) != 0) {
        n = f_8C0E4E4A(c, 2);
        k = n / 5;
        if (k == 1 || k == 3) {
            return 1;
        }
        return 0;
    }
    return 2;
}

long f_8C0E5ADC(void)
{
    if (g_8C131E2A > 7) {
        g_8C131E2A = 7;
    }
    return g_8C131E2A;
}

long f_8C0E5AFA(void)
{
    if (g_8C131E29 > 7) {
        g_8C131E29 = 7;
    }
    return g_8C131E29;
}

long f_8C0E5B20(FTR *o, FTR *b)
{
    long r;
    long unk4;
    long cond;

    cond = b->b516;
    r = g_8C11315E[cond];
    if (r == 0) {
        r = 3;
    }
    return r;
}

long f_8C0E5B58(long k)
{
    unsigned char *p;
    long r;
    long lim;

    p = f_8C0BCDA8(255, 0);
    if (p == 0) {
        return 0;
    }
    p += g_8C36A294 * 9 + k;
    r = (long)((float)rand() * 0.0078125f);
    lim = p[0];
    if (r > lim) {
        return 0;
    }
    return 1;
}

long f_8C0E5BE0(long k, long n)
{
    unsigned char *p;
    long r;
    long sum;
    long i;

    p = f_8C0BCDA8(255, k);
    if (p == 0) {
        return 0;
    }
    p += g_8C36A294 * n;
    r = (long)((float)rand() * 0.0078125f);
    sum = 0;
    for (i = 0; i < n; i++) {
        sum += p[0];
        if (r <= sum) {
            break;
        }
        p++;
    }
    if (i >= n) {
        i = n - 1;
    }
    return i;
}

long f_8C0E5C90(FTR *b)
{
    long high;
    long cond;
    long odds[4];
    long i;
    long r;
    long sum;

    cond = b->b516;
    high = g_8C11325E[cond];
    switch (high) {
    case 1:
        odds[0] = 40;
        odds[1] = 86;
        odds[2] = 40;
        odds[3] = 90;
        break;
    case 2:
    default:
        odds[0] = 64;
        odds[1] = 64;
        odds[2] = 64;
        odds[3] = 64;
        break;
    case 3:
        odds[0] = 72;
        odds[1] = 56;
        odds[2] = 72;
        odds[3] = 56;
        break;
    }
    sum = 0;
    r = (long)((float)rand() * 0.0078125f);
    for (i = 0; i < 4; i++) {
        sum += odds[i];
        if (r <= sum) {
            break;
        }
    }
    if (i >= 4) {
        i = 3;
    }
    return i;
}

long f_8C0E5D70(long n)
{
    long r;
    long a;
    long b;

    if (n < 30) {
        r = n + 1;
    } else if (n < 36) {
        a = (long)(((float)rand() * 0.00027465823f)) + 1;
        b = (n - 30) * 10;
        r = a + b;
    } else {
        a = (long)(((float)rand() * 0.0009155274f)) + 1;
        if (n == 36) {
            r = a + 30;
        } else {
            r = a;
        }
    }
    return r;
}

long f_8C0E5E02(void)
{
    unsigned char *p;
    long unk0[2];

    p = f_8C0BCDA8(255, 0);
    if (p == 0) {
        return 0;
    }
    p += g_8C36A294 * 9 + 8;
    return p[0];
}

unsigned char f_8C0E5E5A(FTR *o)
{
    long r;

    if (o->l572 & 16) {
        r = g_8C36A29C->b516;
        if (r >= 151 && r <= 152) {
            r = f_8C0E5EDA(o);
        }
    } else {
        r = f_8C0E5EDA(o);
    }
    if (r == 245 && (short)f_8C083904(&o->b616) == 0) {
        r = 255;
    }
    return r;
}

unsigned char f_8C0E5EDA(FTR *o)
{
    FTR *q;
    long r;
    long cond;

    q = f_8C0A3836(o->l220);
    if (q == 0) {
        PORT_ONLY(return 0;)
        return;
    }
    if (o->l568 & 32) {
        cond = o->b516;
        if (cond >= 160 && cond <= 169) {
            r = cond + 80;
        } else if (cond == 21) {
            r = 253;
        } else {
            r = q->b516;
        }
    } else {
        r = q->b516;
        if (f_8C0E5658(o) == 0 && !(q->l1172 & 1)) {
            o->p520 = 0;
            PORT_ONLY(return (unsigned char)520;)     /* the member's offset */
            return;
        }
    }
    return r;
}

unsigned char f_8C0E5FA0(unsigned char c)
{
    return g_8C11315E[c];
}

unsigned char f_8C0E5FC0(long side)
{
    long n;

    n = f_8C0A3BBE(side);
    return 3 - n;
}

unsigned char f_8C0E5FEC(FTR *o, FTR *q)
{
    unsigned char *p;
    long n;

    n = 40;
    p = f_8C0BCE14(6);
    if (p == 0) {
        return 0;
    }
    p += PORT_HOST(o->w234) * n;
    p += PORT_HOST(q->w234);
    return p[0];
}

long f_8C0E604C(unsigned char c, long k)
{
    if (k == 0) {
        if (c <= g_8C113468[k]) {
            return 1;
        }
    } else {
        if (k >= 20) {
            return 0;
        }
        if (c > g_8C113468[k - 1] && c <= g_8C113468[k]) {
            return 1;
        }
    }
    return 0;
}

long f_8C0E60C6(FTR *o, unsigned char dir)
{
    unsigned char r;

    r = 255;
    r = f_8C0A3F50(o, dir);
    if (r != 255) {
        return 1;
    }
    r = f_8C0A4070(o, dir);
    if (r != 255) {
        return 1;
    }
    return 0;
}

long f_8C0E6134(FTR *o)
{
    unsigned char r;

    r = 255;
    r = f_8C0A3E64(o, 0);
    if (r != 255) {
        return 1;
    }
    r = f_8C0A3E64(o, 1);
    if (r != 255) {
        return 1;
    }
    return 0;
}

long f_8C0E6194(FTR *o, FTR *q, long near, long far)
{
    if (o->w0 <= (g_8C217998.left + near) && q->w0 <= (g_8C217998.left + near) && q->w0 < o->w0) {
        return 2;
    }
    if (o->w0 <= (g_8C217998.left + far) && q->w0 <= (g_8C217998.left + far) && o->w0 < q->w0) {
        return 1;
    }
    if (o->w0 >= (g_8C217998.right - near) && q->w0 >= (g_8C217998.right - near) && o->w0 < q->w0) {
        return 2;
    }
    if (o->w0 >= (g_8C217998.right - far) && q->w0 >= (g_8C217998.right - far) && q->w0 < o->w0) {
        return 1;
    }
    return 0;
}

void f_8C0E6290(FTR *o)
{
    FTR *q;

    q = f_8C0A3836(o->l220);
    if (!q) {
        return;
    }
    if (o->l1172 & 0x80000) {
        o->l568 |= 1;
    }
    if (o->l1172 & 0x1000000) {
        o->l568 |= 0x20000;
    }
    if (q->l1172 & 512) {
        o->l568 |= 2;
    }
    if (o->l1172 & 0x20000) {
        o->l568 |= 4;
    }
    if (q->l1328 & 65536) {
        o->l568 |= 16;
    }
    if (o->l1176 & 32) {
        if (o->w548 != o->w236) {
            o->l572 &= ~4096;
        }
        if (o->l572 & 0x20000) {
            if (o->w236 == o->w588 || !o->w588) {
                if (!(o->l572 & 4096)) {
                    o->l568 |= 16384;
                    o->w548 = o->w236;
                    o->w588 = 0;
                    o->l572 &= ~0x20000;
                }
            } else if (o->w236) {
                if (o->b607 > 10) {
                    o->p520 = 0;
                }
                o->b607++;
            }
        }
        o->l572 |= 4096;
    } else {
        o->l572 &= ~4096;
    }
}

long f_8C0E6444(long n, FTR *o)
{
    FTR *q;

    q = f_8C0A3836(o->l220);
    if (q == 0) {
        return 0;
    }
    switch (n) {
    case 0:
        if (o->l568 & 1) {
            o->w564 &= 65534;
            return 1;
        }
        break;
    case 1:
        if (o->l568 & 2) {
            o->w564 &= 65534;
            return 1;
        }
        break;
    case 2:
        if (o->l568 & 4) {
            o->w564 &= 65534;
            return 1;
        }
        break;
    case 3:
        if (o->l568 & 16) {
            o->w564 &= 65534;
            return 1;
        }
        break;
    case 4:
        if (o->l568 & 1) {
            o->w564 |= 1;
            return 0;
        }
        break;
    case 5:
        if (o->l568 & 2) {
            o->w564 |= 1;
            return 0;
        }
        break;
    case 6:
        if (o->l568 & 4) {
            o->w564 |= 1;
            return 0;
        }
        break;
    case 7:
        if (o->l568 & 16) {
            o->w564 |= 1;
            return 0;
        }
        break;
    }
    if (n < 4) {
        o->w564 |= 1;
        return 0;
    } else {
        o->w564 &= 65534;
        return 0;
    }
}

long f_8C0E6614(long n, FTR *o)
{
    long which;
    long lim;
    long mine;

    if (n < 5) {
        which = 0;
        lim = (n + 1) * 112;
    } else {
        which = 1;
        lim = (n - 4) * 112;
    }
    mine = (o->l220 & 12) >> 2;
    if (g_8C27CBA4[mine].l56[which] >= lim) {
        o->w564 &= 65533;
        return 1;
    }
    o->w564 |= 2;
    return 0;
}

long f_8C0E66A6(long n, FTR *o)
{
    long mine;

    if (n == 0) {
        if ((short)f_8C0A4910(o->l220) == 0) {
            o->w564 |= 128;
            return 0;
        }
    } else {
        mine = (o->l220 & 12) >> 2;
        if (g_8C27CBA4[mine].w46[g_8C27CBA4[mine].b3] > 0) {
            o->w564 |= 128;
            return 0;
        }
    }
    o->w564 &= 65407;
    return 1;
}

long f_8C0E6764(long n, FTR *o)
{
    long r;
    long range;

    if (o->l568 & 8) {
        if (o->w564 & 4) {
            return 0;
        }
        return 1;
    } else {
        o->l568 |= 8;
        if (n < 4) {
            range = 1 << (n + 1);
        } else {
            range = 1 << (n - 2);
        }
        r = (long)(((float)rand() * (float)range) * 3.0517579e-05f);
        if (n < 4) {
            if (r == 0) {
                o->w564 &= 65531;
                return 1;
            } else {
                o->w564 |= 4;
                return 0;
            }
        } else {
            if (r == 0) {
                o->w564 |= 4;
                return 0;
            } else {
                o->w564 &= 65531;
                return 1;
            }
        }
        return 0;
    }
}

long f_8C0E686C(long n, FTR *o)
{
    FTR *q;
    long mine;
    long his;

    q = f_8C0A3836(o->l220);
    if (q == 0) {
        return 0;
    }
    mine = (short)f_8C0A3A18(o->l220);
    his = (short)f_8C0A3A18(q->l220);
    switch (n) {
    case 0:
        if (mine > his) {
            o->w564 |= 8;
            return 0;
        }
        break;
    case 1:
        if (mine < his) {
            o->w564 |= 8;
            return 0;
        }
        break;
    case 2:
        if (mine < 84) {
            o->w564 |= 8;
            return 0;
        }
        break;
    case 3:
        if (mine < 56) {
            o->w564 |= 8;
            return 0;
        }
        break;
    case 4:
        if (mine < 28) {
            o->w564 |= 8;
            return 0;
        }
        break;
    case 5:
        if (mine >= 84) {
            o->w564 |= 8;
            return 0;
        }
        break;
    case 6:
        if (mine >= 56) {
            o->w564 |= 8;
            return 0;
        }
        break;
    case 7:
        if (mine >= 28) {
            o->w564 |= 8;
            return 0;
        }
        break;
    }
    o->w564 &= 65527;
    return 1;
}

long f_8C0E6A24(long n, FTR *o)
{
    long side;
    long k;
    FTR *q;

    q = f_8C0A3836(o->l220);
    if (q == 0) {
        return 0;
    }
    if (n < 2) {
        if (n == 0) {
            side = (o->l220 & 12) >> 2;
        } else {
            side = (q->l220 & 12) >> 2;
        }
        if (g_8C27CBA4[side].b1 != g_8C27CBA4[side].b3) {
            o->w564 |= 16;
            return 0;
        } else {
            o->w564 &= 65519;
            return 1;
        }
    } else {
        if (n < 8) {
            side = (o->l220 & 12) >> 2;
            k = n - 2;
        } else {
            side = (q->l220 & 12) >> 2;
            k = n - 8;
        }
        switch (k) {
        case 0:
            if (f_8C0A3BBE(side) < 3) {
                o->w564 |= 32;
                return 0;
            }
            break;
        case 1:
            if (f_8C0A3BBE(side) < 2) {
                o->w564 |= 32;
                return 0;
            }
            break;
        case 2:
            if (f_8C0A3BBE(side) < 2) {
                o->w564 |= 32;
                return 0;
            }
            break;
        case 3:
            if (f_8C0A3BBE(side) >= 3) {
                o->w564 |= 32;
                return 0;
            }
            break;
        case 4:
            if (f_8C0A3BBE(side) >= 2) {
                o->w564 |= 32;
                return 0;
            }
            break;
        case 5:
            if (f_8C0A3BBE(side) >= 2) {
                o->w564 |= 32;
                return 0;
            }
            break;
        }
        o->w564 &= 65503;
        return 1;
    }
}

long f_8C0E6C42(long n, FTR *o)
{
    long time;

    time = g_8C131E2C;
    switch (n) {
    case 0:
        if (time > 50) {
            o->w564 |= 64;
            return 0;
        }
        break;
    case 1:
        if (time > 40) {
            o->w564 |= 64;
            return 0;
        }
        break;
    case 2:
        if (time > 30) {
            o->w564 |= 64;
            return 0;
        }
        break;
    case 3:
        if (time > 20) {
            o->w564 |= 64;
            return 0;
        }
        break;
    case 4:
        if (time > 10) {
            o->w564 |= 64;
            return 0;
        }
        break;
    }
    o->w564 &= 65471;
    return 1;
}

long f_8C0E6D26(long n, FTR *o)
{
    switch (n) {
    case 0:
        if (o->l1168 & 8192) {
            o->l568 |= 256;
            return 1;
        }
        break;
    case 1:
        if (!(o->l1168 & 2)) {
            o->l568 |= 256;
            return 1;
        }
        break;
    case 2:
        if (o->b642 != 0) {
            o->l568 |= 256;
            return 1;
        }
        break;
    case 3:
        if (o->b641 & 16) {
            o->l568 |= 256;
            return 1;
        }
        break;
    case 4:
        if (o->l28 < 0) {
            o->l568 |= 256;
            return 1;
        }
        break;
    case 5:
        if (!(o->l1168 & 8192)) {
            o->l568 |= 256;
            return 1;
        }
        break;
    }
    o->l568 &= ~256;
    return 0;
}

long f_8C0E6E50(long n, FTR *o)
{
    switch (n) {
    case 0:
        if (o->l568 & 0x20000) {
            o->w564 &= 65279;
            return 1;
        } else {
            o->w564 |= 256;
            return 0;
        }
        break;
    case 1:
        if (o->l568 & 0x20000) {
            o->w564 |= 256;
            return 0;
        } else {
            o->w564 &= 65279;
            return 0;
        }
        break;
    }
    PORT_ONLY(return 0;)
}

long f_8C0E6EF0(long n, FTR *o)
{
    if (!(o->l568 & 4096)) {
        o->l568 |= 4096;
        o->w556 += f_8C0E5D70(n);
    }
    if (o->w556 > o->w552) {
        return 1;
    }
    o->l568 &= ~4096;
    return 0;
}

long f_8C0E6F74(void)
{
    unsigned char *p;
    long level;
    long stage;

    stage = f_8C0E5ADC();
    level = f_8C0E5AFA();
    p = f_8C0BCE14(5);
    if (p == 0) {
        return 0;
    }
    p += level * 8 + stage;
    return p[0];
}

long f_8C0E6FD0(FTR *o)
{
    long n;
    long k;

    if (!(o->l568 & 32768)) {
        o->l568 |= 32768;
        o->p592 = o->p520 + 1;
        if (o->p592 == 0) {
            return -1;
        }
        o->w556 = 0;
        o->b604 = 0;
    }
    do {
        if (o->b604 > 10) {
            return -1;
        }
        k = f_8C0E4DF4(o->p592[0]);
        n = f_8C0E4E4A(o->p592[0], k);
        switch (k) {
        case 0:
        case 2:
        case 4:
        case 5:
        case 9:
        case 10:
            o->p560 = o->p592;
            return k;
            break;
        case 8:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
            if (g_8C131DD8[k](n, o) != 0) {
                o->p592++;
                o->b604++;
                continue;
            }
            if (k == 12) {
                o->p520 = 0;
            }
            break;
        case 7:
            o->l568 |= 65536;
            if (f_8C0E6EF0(n, o) != 0) {
                return -1;
            } else {
                o->p592++;
                o->b604++;
                continue;
            }
            break;
        }
        if (o->p592[0] == 254) {
            o->p592++;
            o->b604++;
        } else {
            return -1;
        }
    } while (o->p592[0] != 255);
    return -1;
}

void f_8C0E71B0(FTR *o)
{
    unsigned char *p;
    long k;
    long n;
    long first;
    long timer;
    long flags;
    long t554;
    long t552;

    k = f_8C0E6FD0(o);
    p = o->p560;
    first = o->l532;
    timer = o->w524;
    flags = o->l568;
    t554 = o->w554;
    t552 = o->w552;
    o->l532 = 1;
    if (k >= 0) {
        n = f_8C0E4E4A(p[0], k);
        g_8C131D38[k](n, o);
    } else {
        o->l532 = first;
        o->w524 = timer;
        return;
    }
    o->l532 = first;
    o->w524 = timer;
    o->w554 = t554;
    o->w552 = t552;
    o->l568 &= 512;
    o->l568 |= flags & -513;
    o->l568 &= ~16384;
    o->l568 |= 128;
    o->w550++;
}

long f_8C0E72CE(FTR *o)
{
    unsigned char *p;
    unsigned char n;

    p = o->p520 + 1;
    if (f_8C0E604C(p[0], 8) == 0) {
        return 0;
    }
    n = f_8C0E4E4A(p[0], 8);
    switch (n) {
    case 0:
        return 6;
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
        return 4;
    case 5:
        return 5;
    }
    return 0;
}

void f_8C0E737A(long n, FTR *o)
{
    long port;
    long k;

    if (o->l532 != 0) {
        o->w524 = 1;
        o->l532 = 0;
        o->l568 = 0;
        o->l544 = 0;
        o->w554 = o->w552;
        o->w552 = 0;
    }
    port = f_8C07A3E2(o->l220);
    k = n / 5;
    if (k != 0) {
        f_8C08104C(port, 6, 0, 1);
    }
}

void f_8C0E7410(long how, FTR *o)
{
    long port;
    FTR *q;
    long found;
    long i;
    TASK *t;
    FTR *b;
    long side;
    long unk12;
    long dist;
    long range;
    FTR *who;

    found = 0;
    who = 0;
    port = f_8C07A3E2(o->l220);
    q = f_8C0A3836(o->l220);
    if (!q) {
        return;
    }
    side = (q->l220 & 12) >> 2;
    if (how == 1) {
        f_8C08104C(port, 6, 0, 1);
    }
    if (f_8C0B8096(o, side)) {
        found = 1;
        who = q;
    }
    if (f_8C0B8104(o, side)) {
        for (i = 0; i < 6; i++) {
            t = g_8C27CBA4[side].t152[i];
            if (t == 0) {
                continue;
            }
            b = t->work;
            if (b == 0) {
                continue;
            }
            if (b->l1168 & 1) {
                dist = f_8C0E54BC(o, b);
                range = f_8C0E5B20(o, b);
                found = 1;
                who = b;
            }
        }
    }
    if (f_8C0B8174(o, side)) {
        for (i = 0; i < 8; i++) {
            t = g_8C27CBA4[side].t208[i];
            if (t == 0) {
                continue;
            }
            b = t->work;
            if (b == 0) {
                continue;
            }
            if (b->l1168 & 1) {
                dist = f_8C0E54BC(o, b);
                range = f_8C0E5B20(o, b);
                found = 1;
                who = b;
            }
        }
    }
    f_8C0E4710(o, who);
    if (!found) {
        return;
    }
    o->l568 |= 64;
    switch (how) {
    case 0:
        o->l572 &= ~128;
        f_8C08104C(port, 8, 0, 1);
        break;
    case 1:
        o->l572 &= ~128;
        f_8C08104C(port, 7, 0, 1);
        break;
    case 2:
        o->l572 |= 128;
        f_8C0E47A0(o, who);
        break;
    }
    if (o->w524) {
        o->w524 = 1;
    }
    o->w554 = o->w552;
    o->w552 = 0;
}

void f_8C0E7690(long n, FTR *o)
{
    long port;
    long k;
    long c;

    port = f_8C07A3E2(o->l220);
    k = n / 5;
    if (o->l532 != 0) {
        c = o->p520[1];
        if (f_8C0E604C(c, 6) != 0) {
            o->w524 = 0;
            o->l532 = 0;
            o->l568 = 0;
            return;
        }
        switch (k) {
        case 0:
            f_8C08104C(port, 4, 0, 1);
            break;
        case 1:
            f_8C08104C(port, 8, 0, 1);
            break;
        case 2:
            if (!(o->l1164 & 0x80000) && !(o->l1164 & 0x100000) && !(o->l1164 & 0x200000)) {
                f_8C08104C(port, 35, 0, 1);
            } else {
                f_8C08104C(port, 4, 0, 1);
            }
            break;
        case 3:
            if (!(o->l1164 & 0x400000)) {
                f_8C08104C(port, 36, 0, 1);
            }
            break;
        }
        o->w524 = 1;
        o->l532 = 0;
        o->l568 = 0;
        o->l544 = 0;
        o->w554 = o->w552;
        o->w552 = 0;
    } else {
        switch (k) {
        case 0:
            f_8C08104C(port, 4, 0, 1);
            break;
        case 1:
            f_8C08104C(port, 8, 0, 1);
            break;
        case 2:
            if (o->l1164 & 0x80000 || o->l1164 & 0x100000 || o->l1164 & 0x200000) {
                f_8C08104C(port, 4, 0, 1);
            }
            break;
        }
    }
}

void f_8C0E7898(long n, FTR *o)
{
    long port;
    long how;
    long k;
    long ch;

    port = f_8C07A3E2(o->l220);
    how = n / 3;
    k = n % 3;
    switch (k) {
    case 0:
        ch = 2;
        break;
    case 1:
        ch = 3;
        break;
    case 2:
        ch = 9;
        break;
    }
    if (o->l532 != 0 && !(o->l1168 & 8192)) {
        switch (how) {
        case 0:
        case 1:
            f_8C08104C(port, 0, 0, 1);
            f_8C08104C(port, ch, 0, 1);
            o->l568 = 0;
            break;
        case 2:
        case 3:
            f_8C08104C(port, 0, 0, 1);
            f_8C08104C(port, 48, 0, 1);
            f_8C08104C(port, ch, 0, 1);
            break;
        }
        o->w524 = 6;
        o->l532 = 0;
        o->l544 = 0;
        o->w554 = o->w552;
        o->w552 = 0;
    } else if (how == 0 || how == 3) {
        f_8C08104C(port, 0, 0, 1);
        f_8C08104C(port, ch, 0, 1);
    }
}

void f_8C0E79FC(long n, FTR *o)
{
    f_8C0E7BF0(n, o);
}

void f_8C0E7A14(long n, FTR *o)
{
    long port;
    long mine;

    mine = (o->l220 & 12) >> 2;
    port = f_8C07A3E2(o->l220);
    if (o->l532 != 0) {
        o->l572 |= 0x20000;
        o->w588 = 0;
        o->w554 = o->w552;
        o->w552 = 0;
        f_8C08104C(port, 0, 0, 1);
        switch (n) {
        case 0:
            f_8C08104C(port, 0, 3072, 1);
            break;
        case 1:
            f_8C08104C(port, 0, 3072, 1);
            break;
        case 2:
            f_8C08104C(port, 0, 8192, 1);
            break;
        case 3:
            if (g_8C27CBA4[mine].l56[0] < 0x700000) {
                f_8C08104C(port, 35, 0, 1);
                break;
            }
            f_8C08104C(port, 0, 768, 1);
            break;
        case 4:
            f_8C08104C(port, 36, 0, 1);
            break;
        case 5:
        case 8:
            f_8C08104C(port, 0, 4096, 1);
            break;
        case 6:
            f_8C08104C(port, 35, 0, 1);
            break;
        case 7:
            break;
        case 9:
            f_8C08104C(port, 0, 4096, 1);
            break;
        case 10:
            f_8C08104C(port, 0, 4096, 1);
            break;
        }
        o->w524 = 2;
        o->l532 = 0;
        o->l568 = 0;
    }
    if (o->l544 != 0) {
        o->l568 = 0;
        o->l544 = 0;
    }
}

void f_8C0E7BF0(long n, FTR *o)
{
    long port;

    port = f_8C07A3E2(o->l220);
    if (o->l532 != 0) {
        o->l572 |= 0x20000;
        o->w588 = 0;
        o->w554 = o->w552;
        o->w552 = 0;
        f_8C08104C(port, 0, 0, 1);
        switch (n) {
        case 0:
            f_8C08104C(port, 4, 1024, 1);
            break;
        case 1:
            f_8C08104C(port, 4, 2048, 1);
            break;
        case 2:
            f_8C08104C(port, 0, 8192, 1);
            break;
        case 3:
        case 6:
            f_8C08104C(port, 4, 768, 1);
            break;
        case 4:
        case 7:
            f_8C08104C(port, 8, 768, 1);
            break;
        case 5:
        case 8:
            f_8C08104C(port, 0, 4096, 1);
            break;
        case 9:
            f_8C08104C(port, 0, 1280, 1);
            break;
        case 10:
            f_8C08104C(port, 0, 2560, 1);
            break;
        }
        o->w524 = 2;
        o->l532 = 0;
        o->l568 = 0;
    }
    if (o->l544 != 0) {
        o->l568 = 0;
        o->l544 = 0;
    }
}

void f_8C0E7D7E(long n, FTR *o)
{
    long port;
    long btn;
    long how;
    long ch;

    if (o->l532 != 0) {
        port = f_8C07A3E2(o->l220);
        if (n == 0) {
            o->l572 |= 0x20000;
            o->w588 = 0;
            o->w584 = 0;
            o->w586 = 0;
        } else {
            how = (n - 1) / 5;
            btn = (n - 1) % 5;
            if (how == 0) {
                ch = 0;
            } else {
                ch = 6;
            }
            o->l572 |= 0x20000;
            o->w588 = 0;
            o->w554 = o->w552;
            o->w552 = 0;
            f_8C08104C(port, ch, 0, 1);
            switch (btn) {
            case 0:
                f_8C08104C(port, ch, 256, 1);
                break;
            case 1:
                f_8C08104C(port, ch, 512, 1);
                break;
            case 2:
                f_8C08104C(port, ch, 1024, 1);
                break;
            case 3:
                f_8C08104C(port, ch, 2048, 1);
                break;
            case 4:
                f_8C08104C(port, ch, 4096, 1);
                break;
            }
        }
        o->w524 = 2;
        o->l532 = 0;
        o->l568 = 0;
        o->l568 |= 512;
    }
    if (o->l544 != 0) {
        o->l568 = 0;
        o->l544 = 0;
    }
}

void f_8C0E7F2A(long n, FTR *o)
{
    if (f_8C0E8B8C(6, n, o) != 0) {
        return;
    }
    f_8C0E84EA(n, o, 1);
}

void f_8C0E7F64(long n, FTR *o)
{
    long unk4[3];
    long t;

    if (o->l544) {
        o->l532 = 1;
    }
    if (o->l532) {
        t = f_8C0E5D70(n);
        if (o->l568 & 65536) {
            o->w524 = t - o->w554;
            o->w554 -= t;
            if (o->w554 < 0) {
                o->w554 = 0;
            }
            if (!o->w554) {
                o->l568 = 0;
            } else {
                o->l568 &= 65536;
            }
        } else {
            o->w524 = t;
            o->l568 = 0;
        }
        o->l532 = 0;
        o->l536 = 1;
        o->l544 = 0;
    }
    if (o->w524 >= 0) {
        f_8C0E84EA(n, o, 0);
    } else {
        o->w524 = 0;
    }
}

void f_8C0E806C(long n, FTR *o)
{
    unsigned char *p;
    long port;
    unsigned char mv;
    long hold;
    long unk0;

    if (o->l544 != 0) {
        o->l568 &= 65536;
        o->l544 = 0;
        return;
    }
    if (o->l572 & 65536) {
        return;
    }
    if (o->l532 != 0) {
        port = f_8C07A3E2(o->l220);
        p = f_8C0BCD48(o->l220, o->w234, o->b247, 1);
        if (p == 0) {
            return;
        }
        p += n;
        mv = p[0] & 127;
        f_8C08104C(port, 0, 0, 16);
        f_8C080E90(port, o->w234, mv);
        o->w588 = f_8C081424(port, o->w234, mv, 2);
        o->l572 |= 0x20000;
        o->l532 = 0;
        o->l568 = 0;
        o->w554 = o->w552;
        o->w552 = 0;
        o->w584 = 0;
        o->w586 = 0;
        o->w524 = 2;
    } else {
        o->w552++;
    }
    if (!(o->l568 & 8192)) {
        port = f_8C07A3E2(o->l220);
        p = f_8C0BCD48(o->l220, o->w234, o->b247, 1);
        if (p == 0) {
            return;
        }
        p += n;
        mv = p[0] & 127;
        hold = p[0] >> 7;
        if (hold != 0 && o->l568 & 16384) {
            o->l568 |= 8192;
            o->w584 = f_8C081424(port, o->w234, mv, 0);
            o->w586 = f_8C081424(port, o->w234, mv, 1);
        }
    }
}

void f_8C0E82D0(long n, FTR *o)
{
    unsigned short *p;
    long unk64;
    long r;
    long sum;
    long i;
    long cmd;
    long mine;
    long unk0[11];

    if (o->l544 != 0) {
        o->l568 = 0;
        o->l544 = 0;
    }
    if (o->l532 != 0) {
        mine = (o->l220 & 12) >> 2;
        p = f_8C0BCD48(o->l220, o->w234, o->b247, 2);
        if (p == 0) {
            return;
        }
        p += n * 4;
        r = (long)((float)rand() * 0.0078125f);
        sum = 0;
        for (i = 0; i < 4; i++) {
            sum += p[0] & 255;
            if (r <= sum) {
                break;
            }
            p++;
        }
        cmd = p[0] >> 8;
        o->l568 = 0;
        if (cmd < 2) {
            n = cmd * 5 + 10;
            f_8C0E7690(n, o);
        } else if (cmd < 8) {
            n = cmd - 2;
            f_8C0E79FC(n, o);
        } else if (cmd < 10) {
            n = cmd + 1;
            f_8C0E79FC(n, o);
        } else if (cmd < 20) {
            n = cmd - 9;
            f_8C0E7D7E(n, o);
        } else {
            n = cmd - 20;
            f_8C0E806C(n, o);
        }
        o->b596 = cmd;
        o->l532 = 0;
        o->w524 = 1;
    } else {
        if (o->b596 >= 20) {
            n = o->b596 - 20;
            f_8C0E806C(n, o);
        }
        return;
    }
}

void f_8C0E84DE(long n, FTR *o)
{
}

void f_8C0E84EA(long n, FTR *o, long any)
{
    unsigned char c;
    long first;
    long timer;
    long back;
    long k;
    long ok;
    long t554;

    first = o->l532;
    o->l532 = o->l536;
    timer = o->w524;
    o->w524 = o->w526;
    t554 = o->w554;
    ok = 1;
    back = 1;
    do {
        c = *(o->p520 - back);
        back++;
        if (back > 10) {
            return;
        }
    } while (f_8C0E604C(c, 7) != 0);
    if (any == 0) {
        k = f_8C0E4DF4(c);
        switch (k) {
        case 3:
        case 4:
        case 6:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
            ok = 0;
            break;
        }
    }
    if (f_8C0E604C(c, 19) != 0 || f_8C0E604C(c, 6) != 0 || f_8C0E604C(c, 7) != 0) {
        ok = 0;
    }
    if (ok != 0) {
        f_8C0E4660(c, o);
        if (f_8C0E46C4(c, o) != 0) {
            o->l532 = 1;
        }
    }
    o->l536 = o->l532;
    o->l532 = first;
    o->w526 = o->w524;
    o->w524 = timer;
    o->w554 = t554;
}

long f_8C0E8670(long k, long n, FTR *o)
{
    long mine;
    long r;
    FTR *q;
    long side;

    mine = (o->l220 & 12) >> 2;
    r = n % 5;
    q = f_8C0A3836(o->l220);
    if (!q) {
        return 0;
    }
    side = (q->l220 & 12) >> 2;
    switch (r) {
    case 0:
        break;
    case 1:
        if (o->l568 & 1024) {
            return 1;
        }
        if (f_8C0B8096(o, side)) {
            o->l532 = 1;
            o->l568 |= 1024;
            return 1;
        }
        break;
    case 2:
        if (f_8C0B8096(o, side)) {
            o->p520 = 0;
            o->l532 = 1;
            return 1;
        }
        break;
    case 3:
        if (o->l568 & 2048) {
            return 1;
        }
        if (q->l1176 & 128) {
            o->l532 = 1;
            o->l568 |= 2048;
            return 1;
        }
        break;
    case 4:
        if (q->l1176 & 128) {
            o->p520 = 0;
            o->l532 = 1;
            return 1;
        }
        break;
    }
    if (!o->w524) {
        o->l532 = 1;
        return 1;
    }
    return 0;
}

long f_8C0E880A(long k, long n, FTR *o)
{
    long unk0;

    if (o->l568 & 1024 || o->l568 & 2048) {
        o->l532 = 1;
        return 2;
    }
    if (!o->w524) {
        o->l532 = 1;
        return 2;
    }
    return 0;
}

long f_8C0E886C(long k, long n, FTR *o)
{
    long r;

    r = n % 3;
    if (r == 2) {
        if (o->l1164 & 0x80000 || o->l1164 & 0x100000 || o->l1164 & 0x200000) {
            o->l532 = 1;
            o->b608 = 0;
            return 1;
        }
    }
    if (!o->w524) {
        o->l532 = 1;
        if (o->b608 > 3) {
            o->l532 = 1;
            o->b608 = 0;
            return 1;
        }
        o->b608++;
    }
    if (o->l1168 & 8192) {
        o->l532 = 1;
        o->b608 = 0;
        return 1;
    }
    return 0;
}

long f_8C0E8962(long k, long n, FTR *o)
{
    long what;
    long unk8;
    long c;
    long mine;

    if (o->w524 != 0) {
        return 0;
    }
    mine = (o->l220 & 12) >> 2;
    what = f_8C0E72CE(o);
    c = o->p520[1];
    if (f_8C0E604C(c, 6) != 0 || f_8C0E604C(o->p520[0], 6) != 0) {
        o->w524 = 0;
        o->l532 = 0;
        o->l568 = 0;
        return 2;
    }
    if (!(o->l1168 & 2) && !(o->l1168 & 8192)) {
        o->w584 = 0;
        o->w586 = 0;
        if (!(o->l568 & 128)) {
            o->l532 = 1;
        } else if (o->l568 & 512) {
            o->l532 = 1;
        } else {
            o->l532 = 0;
            o->l544 = 1;
        }
        return 2;
    }
    if (what == 1) {
        return 0;
    }
    if (o->l568 & 128) {
        if (o->l568 & 16384) {
            o->l532 = 0;
            o->l544 = 1;
            o->w554 = o->w552;
            o->w552 = 0;
            return 2;
        }
    }
    if (o->b642 != 0) {
        f_8C0E71B0(o);
    } else if (o->b641 & 16) {
        f_8C0E71B0(o);
    } else if (o->l1172 & 0x20000 && o->l1172 & 0x8000000 && f_8C0E6134(o) != 0) {
        o->l572 |= 65536;
        f_8C0E71B0(o);
    }
    if (o->w550 > 100) {
        o->l532 = 1;
        return 1;
    }
    return 0;
}

long f_8C0E8B8C(long k, long n, FTR *o)
{
    unsigned char *p;
    FTR *q;
    long dist;
    long t;
    long unk12;
    long lim;
    long i;
    long back;

    q = f_8C0A3836(o->l220);
    if (q == 0) {
        return 0;
    }
    if (o->l568 & 1024 || o->l568 & 2048) {
        o->l532 = 1;
        return 1;
    }
    t = f_8C0E55CA(o);
    p = f_8C0BCD48(o->l220, o->w234, o->b247, 0);
    if (p == 0) {
        return 0;
    }
    p += PORT_HOST(q->w234) * 72;
    p += t * 6;
    lim = 0;
    if (n != 4) {
        for (i = 0; i < (n + 1); i++) {
            lim = p[0] * 2;
            p++;
        }
    }
    dist = (long)(fabsf((float)(q->w0 - o->w0)));
    if ((o->p520 - 1) == 0) {
        PORT_ONLY(return 520;)      /* the member's offset */
        return;
    }
    back = f_8C0E5A30(o);
    if (back == 2) {
        if (o->l24 > 0) {
            back = 0;
        } else if (o->l24 < 0) {
            back = 1;
        } else {
            /* without a script SNK reads the byte before address 0 */
            PORT_ONLY(if (!o->p520) { back = f_8C0E5A74(0); } else)
            back = f_8C0E5A74(o->p520[-1]);
        }
    }
    if (back == 2) {
        o->l532 = 1;
        return 1;
    }
    if (n != 4) {
        switch (back) {
        case 0:
            if (dist <= lim) {
                o->l532 = 1;
                return 1;
            }
            break;
        case 1:
            if (dist >= lim) {
                o->l532 = 1;
                return 1;
            }
            break;
        }
    }
    if (back == 1 || n == 4) {
        if (o->b140 & 2) {
            lim = g_8C27CA80.left + 45;
            switch (back) {
            case 0:
                if (o->w0 >= lim) {
                    o->l532 = 1;
                    return 1;
                }
                break;
            case 1:
                if (o->w0 <= lim) {
                    o->l532 = 1;
                    return 1;
                }
                break;
            }
        } else {
            lim = g_8C27CA80.right - 45;
            switch (back) {
            case 0:
                if (o->w0 <= lim) {
                    o->l532 = 1;
                    return 1;
                }
                break;
            case 1:
                if (o->w0 >= lim) {
                    o->l532 = 1;
                    return 1;
                }
                break;
            }
        }
    }
    return 0;
}

long f_8C0E8E60(long k, long n, FTR *o)
{
    if (!(o->l1168 & 2) && !(o->l1168 & 8192)) {
        return 2;
    }
    if (o->l544 == 0) {
        f_8C0E6D26(n, o);
        o->l532 = 1;
    }
    if (o->l568 & 256) {
        return 2;
    }
    return 0;
}

long f_8C0E8EE0(long k, long n, FTR *o)
{
    f_8C0E6444(n, o);
    if (!o->l544) {
        o->l532 = 1;
    }
    if (o->w564) {
        o->p520 = 0;
    }
    return 2;
}

long f_8C0E8F38(long k, long n, FTR *o)
{
    if (!o->l544) {
        g_8C131DD8[k](n, o);
        o->l532 = 1;
    }
    if (o->w564) {
        o->p520 = 0;
    }
    return 2;
}

long f_8C0E8F94(long k, long n, FTR *o)
{
    if (n == 0) {
        return 2;
    }
    return 0;
}
