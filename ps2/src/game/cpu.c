/* cpu.c - the computer's play: what a fighter does when nobody holds its stick. From how far the
 * other is and what it is doing it picks a pack of actions, from the pack an action, and plays the
 * action's script; and it reacts (guards, dodges, jumps shots, calls its team) by the odds of
 * the level's tables
 * From kofxi-atomiswave's src/game/cpu.c, the same game on another board. */
#include "game/lib.h"
#include "game/kofxi.h"

float njRandom(void);         /* 0 to 1 */

/* a fighter, as far as the computer looks at it */
typedef struct FTR {
    short w0;                   /* 0: x */
    short w2;                   /* 2: y */
    char unk4[20];
    int l24;                   /* 24: how fast it goes sideways */
    int l28;                   /* 28: and up */
    char unk32[108];
    unsigned char b140;         /* 140: 2 facing left */
    char unk141[79];
    unsigned int l220;         /* 220: who it is */
    char unk224[10];
    unsigned short w234;        /* 234: the character */
    unsigned short w236;                 /* 236: its move */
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
    int l532;                  /* 532: the command is new */
    int l536;
    unsigned char b540;         /* 540: the command */
    char unk541[3];
    int l544;                  /* 544: the wait is over */
    unsigned short w548;
    unsigned short w550;
    short w552;                 /* 552: frames since the command */
    short w554;
    short w556;
    char unk558[2];
    unsigned char *p560;        /* 560: the command that goes with another */
    unsigned short w564;        /* 564: the conditions that failed */
    char unk566[2];
    unsigned int l568;         /* 568: the command's flags */
    unsigned int l572;         /* 572: what it has reacted to already */
    short w576;                 /* 576: what it does about a shot */
    short w578;                 /* 578: "ActionTimer" */
    short w580;
    short w582;                 /* 582: before it looks at the next shot */
    unsigned short w584;                 /* 584: the buttons it holds */
    unsigned short w586;        /* 586: and in which direction */
    unsigned short w588;                 /* 588: the move it waits for */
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
    unsigned char b642;
    char unk643[521];
    unsigned int l1164;        /* 1164: what it is doing, in bits */
    unsigned int l1168;
    unsigned int l1172;        /* 1172: what is happening to it */
    unsigned int l1176;
    char unk1180[148];
    unsigned int l1328;
} FTR;

typedef struct {
    int unk[4];
    FTR *work;                  /* 16 */
} TASK;

typedef struct {
    char b0;
    signed char b1;             /* 1: the character */
    char unk2[6];
    short w8;                   /* 8 */
    char unk10[22];
} MEMB;

/* a side */
typedef struct {
    char b0;
    unsigned char b1;            /* 1: who came in first */
    char b2;
    unsigned char b3;            /* 3: who is in */
    char b4;
    unsigned char b5;            /* 5: how many */
    char unk6[34];
    unsigned char b40[3];        /* 40: their order */
    char unk2B[5];
    short w46[4];                /* 46 */ /* +0x30 here */
    int l56[2];                  /* 56: its power */
    char unk40[56];
    TASK *t104[3];              /* 104: its members' tasks */ /* +0x78 here */
    char unk84[36];
    TASK *t152[6];               /* 152: its shots */ /* +0xA8 here */
    char unkC0[64];
    TASK *t208[8];               /* 208 */ /* +0x100 here */
    char unk120[44];
    MEMB m[3];                   /* 252 */ /* +0x14C here */
    char unk1AC[156];
} PSLOT;                       /* 0x248 bytes; a field's name carries its place on the arcade */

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

extern PSLOT teams[4];
extern LIMITS D_0092F118;
extern EDGES D_009BDB18;
extern int D_009BA20C[];    /* the debug switches */
extern unsigned char g_8C35AB50[32];

void njPrint(int loc, const char *fmt, ...);
void f_8C0E322E(int mode, FTR *o, FTR *q);
int func_00171AB0(unsigned int id);
void func_0016A050(int port, unsigned short ch, int idx);
int func_0016A220(int port, int ch, unsigned short m, unsigned short lv);
unsigned short func_0016A650(int port, unsigned short ch, int idx, int which);
int func_0016A6B0(FTR *o);
unsigned char func_001601A0(void *a);
unsigned short func_001421F0(FTR *o);
FTR *func_0018A010(unsigned int id);
short func_0018A210(unsigned int id);
int func_0018A520(unsigned char side);
unsigned char func_0018A8C0(FTR *o, unsigned char dir);
unsigned char func_0018A9F0(FTR *o, unsigned char dir);
unsigned char func_0018AB50(FTR *o, unsigned char dir);
unsigned char func_0018B420(unsigned int id);
int func_00183570(FTR *b, int s);
int func_00183600(FTR *b, int s);
int func_00183690(FTR *b, int s);
void *func_0018DC80(unsigned int id, int ch, int n, int k);
void *func_0018DCC0(unsigned char a, int k);
void *func_0018DD20(unsigned char k);
int rand(void);                  /* the library's rand */

void func_0013B890(FTR *o);
int func_0013B910(FTR *o);
int f_8C0E2890(int how, FTR *o);
void func_0013BC90(FTR *o);
int func_0013BCF0(FTR *o);
int func_0013BE80(FTR *o);
unsigned short func_0013C1E0(int all, FTR *o, TASK *t, int *near);
int func_0013C2A0(FTR *o, FTR *b);
void f_8C0E322E(int mode, FTR *o, FTR *q);
void func_0013C3F0(FTR *o);
void f_8C0E3C86(FTR *o);
int func_0013C470(FTR *o);
int func_0013C4D0(FTR *o);
int func_0013C530(FTR *o);
int func_0013C5A0(FTR *o);
int func_0013C670(FTR *o);
int func_0013C6F0(FTR *o);
int func_0013C750(FTR *o);
int func_0013C790(FTR *o);
int func_0013C800(FTR *o);
void func_0013C870(FTR *o);
int func_0013C980(FTR *o, FTR *b);
void func_0013CB60(FTR *o);
void func_0013CC90(unsigned char c, FTR *o);
int func_0013CD10(unsigned char c, FTR *o);
void func_0013CD80(FTR *o, FTR *q);
void func_0013CE20(FTR *o, FTR *q);
void func_0013CEE0(FTR *o);
void func_0013CF30(FTR *o);
void func_0013CFA0(FTR *o);
void func_0013D0C0(FTR *o);
int func_0013D150(FTR *o, FTR *b);
int func_0013D2D0(FTR *o, FTR *b);
int func_0013D360(FTR *o, FTR *b, int n);
void func_0013D420(FTR *o);
int func_0013D4C0(unsigned char c);
int func_0013D510(unsigned char c, int k);
int func_0013D540(FTR *o);
int func_0013D780(FTR *o);
int func_0013D7E0(FTR *o);
int func_0013D860(void);
unsigned char func_0013D8C0(FTR *o, unsigned char *p);
int func_0013DA20(FTR *o);
int func_0013DB70(FTR *o, FTR *b);
int func_0013DC70(FTR *o);
int func_0013DD00(FTR *o);
int func_0013DE30(FTR *o, FTR *b);
int func_0013DF70(void);
int func_0013E010(void);
int func_0013E0B0(FTR *o);
int func_0013E0F0(unsigned char c);
int func_0013E170(void);
int func_0013E1A0(void);
int func_0013E1D0(FTR *o, FTR *b);
int func_0013E200(int k);
int func_0013E280(int k, int n);
int func_0013E340(FTR *b);
int func_0013E440(int n);
int func_0013E4F0(void);
unsigned char func_0013E540(FTR *o);
unsigned char func_0013E5E0(FTR *o);
unsigned char func_0013E6A0(unsigned char c);
unsigned char func_0013E6C0(int side);
unsigned char func_0013E6F0(FTR *o, FTR *q);
int func_0013E750(unsigned char c, int k);
int func_0013E7F0(FTR *o, unsigned char dir);
int func_0013E850(FTR *o);
int func_0013E8B0(FTR *o, FTR *q, int near, int far);
void func_0013E9A0(FTR *o);
int func_0013EB50(int n, FTR *o);
int func_0013ED10(int n, FTR *o);
int func_0013EDB0(int n, FTR *o);
int func_0013EE70(int n, FTR *o);
int func_0013EF70(int n, FTR *o);
int func_0013F120(int n, FTR *o);
int func_0013F360(int n, FTR *o);
int func_0013F450(int n, FTR *o);
int func_0013F570(int n, FTR *o);
int func_0013F600(int n, FTR *o);
int func_0013F680(void);
int func_0013F6E0(FTR *o);
void func_0013F8A0(FTR *o);
int func_0013F9B0(FTR *o);
void func_0013FA60(int n, FTR *o);
void func_0013FAF0(int how, FTR *o);
void func_00140350(int n, FTR *o);
void func_00140580(int n, FTR *o);
void func_00140740(int n, FTR *o);
void f_8C0E7A14(int n, FTR *o);
void func_00140750(int n, FTR *o);
void func_001408F0(int n, FTR *o);
void func_00140AB0(int n, FTR *o);
void func_00140B10(int n, FTR *o);
void func_00140C00(int n, FTR *o);
void func_00140DD0(int n, FTR *o);
void func_00140F40(int n, FTR *o);
void func_00140F50(int n, FTR *o, int any);
int func_001410D0(int k, int n, FTR *o);
int func_00141230(int k, int n, FTR *o);
int func_00141280(int k, int n, FTR *o);
int func_00141340(int k, int n, FTR *o);
int func_00141510(int k, int n, FTR *o);
int func_00141830(int k, int n, FTR *o);
int func_001418B0(int k, int n, FTR *o);
int func_00141910(int k, int n, FTR *o);
int func_00141980(int k, int n, FTR *o);

/* the actions of a pack that each level chooses from */
const unsigned char D_003DC750[8] = { 0, 1, 3, 5, 7, 9, 11, 12 };
const unsigned char D_003DC758[3] = { 16, 17, 18 };
const unsigned char D_003DC760[3] = { 20, 21, 22 };

/* how each condition is guarded: 1 to 3 standing, 4 crouching */
const unsigned char D_003DC770[256] = {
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
const unsigned char D_003DC870[256] = {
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
const unsigned char D_003DC970[256] = {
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
const unsigned char D_003DCA70[256] = {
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
/* the last command of each kind */
const int D_003DCB70[20] = {
    9, 15, 35, 47, 62, 73, 79, 121, 127, 175,
    191, 193, 200, 208, 215, 229, 237, 242, 253, 255,
};

/* how each kind of command is played */
void (*D_0035DCC0[20])(int n, FTR *o) = {
    func_0013FA60, func_0013FAF0, func_00140350, func_00140580,
    func_00140740, func_001408F0, func_00140AB0, func_00140B10,
    func_00140F40, func_00140C00, func_00140DD0, func_00140F40,
    func_00140F40, func_00140F40, func_00140F40, func_00140F40,
    func_00140F40, func_00140F40, func_00140F40, func_00140F40,
};

/* when it is over: 0 not yet, 1 yes, 2 yes and the next one starts at once */
int (*D_0035DD10[20])(int k, int n, FTR *o) = {
    func_001410D0, func_00141230, func_001410D0, func_00141280,
    func_00141340, func_00141340, func_00141510, func_00141230,
    func_00141830, func_00141340, func_00141340, func_00141910,
    func_00141910, func_00141910, func_00141910, func_00141910,
    func_001418B0, func_00141910, func_00141910, func_00141980,
};

/* and those that only ask something */
#define NONE ((int (*)(int, FTR *))func_00140F40)
int (*D_0035DD60[20])(int n, FTR *o) = {
    NONE, NONE, NONE, NONE,
    NONE, NONE, NONE, NONE,
    func_0013F450, NONE, NONE, func_0013EDB0,
    func_0013EE70, func_0013EF70, func_0013ED10, func_0013F120,
    func_0013EB50, func_0013F360, func_0013F570, NONE,
};
unsigned char D_00415C50 = 0;          /* the difficulty */
unsigned char D_00415C58 = 0;          /* the stage */
unsigned short D_00415C60 = 0;         /* the time left */
char D_00415C68 = 0;                   /* what the test menu adds to the level */
int g_8C131E30 = 0;
int D_00415C70 = 0;
char D_00415C78 = 0;                   /* the grade's parts */
char D_00415C80 = 0;
char D_00415C88 = 0;
char D_00415C90 = 0;
char D_00415C98 = 0;
char D_00415CA0 = 0;

/* the file's variables, in the order they have in RAM (8C36A294-8C36A320) */
unsigned char D_00415CC0;               /* the grade */
unsigned char D_00415CB8;               /* the guard */
FTR *D_00415CB0;                        /* who it guards from */
FTR *D_00415CA8;                        /* the shot it has seen */
int func_00336FE0(FTR *o);
int func_003543F0(FTR *o);
extern unsigned char D_0092F35A;
extern unsigned char D_0092F35B;

extern unsigned char D_009E9780;       /* the mode */

void func_0013B890(FTR *o)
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

int func_0013B910(FTR *o)
{
    int next;
    FTR *q;
    int wait;
    int again;
    int r;
    int side;
    int mine;
    int n;

    if (!o) {
        return 0;
    }
    q = func_0018A010(o->l220);
    if (!q) {
        return 0;
    }
    side = (q->l220 & 12) >> 2;
    mine = (o->l220 & 12) >> 2;
    if (o->l1176 & 64 && o->b606 != o->b247) {
        func_0013B890(o);
        o->b606 = o->b247;
    }
    if (!func_00336FE0(o)) {
        return 0;
    }
    if (!func_003543F0(o)) {
        return 0;
    }
    o->w578++;
    next = 0;
    o->l572 &= ~65536;
    D_00415CC0 = func_0013D540(o);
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
    if (o->l1164 & 8192 && func_001421F0(o)) {
        o->p520 = 0;
    }
    if (func_0013BCF0(o)) {
        o->w584 = 0;
        o->w586 = 0;
        return 0;
    }
    if (!(o->l568 & 64) && func_0013BE80(o)) {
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
            wait = func_0013F680();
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
                func_0013CB60(o);
                func_0013BC90(o);
            } else {
                return 0;
            }
            break;
        }
    }
    func_0013E9A0(o);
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
        func_0013CC90(o->b540, o);
        r = func_0013CD10(o->b540, o);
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
    func_0013CEE0(o);
    return 0;
}

void func_0013BC90(FTR *o)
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

int func_0013BCF0(FTR *o)
{
    FTR *q;
    int side;

    q = func_0018A010(o->l220);
    if (q == 0) {
        return 1;
    }
    side = (q->l220 & 12) >> 2;
    if (q->l1176 & 16384) {
        if (!(o->l572 & 2) && o->l1172 & 1) {
            o->l572 |= 2;
            if (func_0013C6F0(o) != 0) {
            }
        }
        o->p520 = 0;
        return 1;
    }
    o->l572 &= ~2;
    if (o->l1176 & 8192) {
        if (!(o->l572 & 1) && o->l28 < 0) {
            o->l572 |= 1;
            if (func_0013C750(o) != 0) {
            }
        }
        o->p520 = 0;
        return 1;
    }
    o->l572 &= ~1;
    if (o->l1172 & 128) {
        if (func_0013C670(o) != 0) {
        }
        return 1;
    }
    if (D_00415C70 != 0) {
        if (o->l1172 & 1 || o->l1172 & 1024) {
            if (!(o->l572 & 16384)) {
                o->l572 |= 16384;
                func_0013C870(o);
            }
            if (o->l572 & 32768) {
                func_0013CFA0(o);
                return 1;
            }
        } else {
            o->l572 &= ~16384;
            o->l572 &= ~32768;
        }
    }
    return 0;
}

int func_0013BE80(FTR *o)
{
    FTR *q;
    int side;
    TASK *t;
    int i;
    int near;
    int r;

    q = func_0018A010(o->l220);
    if (q == 0) {
        return 1;
    }
    side = (q->l220 & 12) >> 2;
    near = 0;
    for (i = 0; i < 6; i++) {
        t = teams[side].t152[i];
        if (func_0013C1E0(1, o, t, &near)) {
            return 1;
        }
    }
    for (i = 0; i < (D_0092F35B == 1 ? 8 : 16); i++) {
        t = teams[side].t208[i];
        if (func_0013C1E0(0, o, t, &near)) {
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
    if (func_00183570(o, side) != 0) {
        if (!(o->l1172 & 512)) {
            r = 0;
            if (!(o->l572 & 256)) {
                o->l572 |= 256;
                r = func_0013C470(o);
            } else if (q->l1176 & 128) {
                r = func_0013C4D0(o);
            }
            if (r != 0) {
                func_0013D420(o);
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
            if (func_0013C530(o) != 0) {
                o->l572 |= 8;
            }
        }
        if (o->l572 & 8) {
            func_0013CF30(o);
        }
        o->p520 = 0;
    } else {
        o->l572 &= ~4;
        o->l572 &= ~8;
    }
    if (o->l572 & 1024) {
        func_0013D0C0(o);
    }
    if (o->l1172 & 512) {
        o->l572 |= 512;
        if (q->l1176 & 128 && func_0013C5A0(o) != 0) {
            o->p520 = 0;
        }
        return 1;
    }
    return 0;
}

unsigned short func_0013C1E0(int all, FTR *o, TASK *t, int *near)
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
    if (func_0013C2A0(o, b) != 0) {
        if (all == 0) {
        } else {
        }
        return 1;
    }
    return 0;
}

int func_0013C2A0(FTR *o, FTR *b)
{
    int unk0[2];

    o->w582--;
    if ((b->b516 >= 120 && b->b516 <= 127) || (b->b516 >= 140 && b->b516 <= 152) || (b->b516 >= 216 && b->b516 <= 221) || b->b516 == 191) {
        o->l572 |= 2048;
    } else {
        o->l572 &= ~2048;
    }
    D_00415CA8 = b;
    if (!(o->l572 & 32)) {
        if (o->w582 <= 0) {
            o->l572 &= ~16;
        }
        if (!(o->l572 & 16)) {
            o->l572 |= 16;
            o->w582 = func_0013E4F0();
            func_0013C980(o, b);
        }
    }
    if (o->l572 & 32) {
        if (o->w582 <= 0) {
            o->l572 &= ~32;
        }
        if (func_0013D150(o, b) != 0) {
            return 1;
        }
    }
    return 0;
}

void func_0013C3F0(FTR *o)
{
    FTR *q;
    int side;
    int mine;
    int unk0;

    q = func_0018A010(o->l220);
    if (q == 0) {
        PORT_ONLY(return 0;)
        return;
    }
    side = (q->l220 & 12) >> 2;
    mine = (o->l220 & 12) >> 2;
    D_00415CB8 = 0;
    D_00415CB0 = 0;
    func_0013DA20(o);
    if (D_009E9780 == 8) {
        func_0013FAF0(0, o);
    } else {
        func_0013FAF0(2, o);
    }
}

int func_0013C470(FTR *o)
{
    int unk8[4];
    FTR *q;
    int mine;

    mine = (o->l220 & 12) >> 2;
    q = func_0018A010(o->l220);
    if (q == 0) {
        return 0;
    }
    if (o->l572 & 2048) {
        return 0;
    }
    if (func_0013E200(1) == 0) {
        return 0;
    }
    return 1;
}

int func_0013C4D0(FTR *o)
{
    int unk8[4];
    FTR *q;
    int mine;

    mine = (o->l220 & 12) >> 2;
    q = func_0018A010(o->l220);
    if (q == 0) {
        return 0;
    }
    if (o->l572 & 2048) {
        return 0;
    }
    if (func_0013E200(2) == 0) {
        return 0;
    }
    return 1;
}

int func_0013C530(FTR *o)
{
    int unk8[2];
    int r;
    int unk0;

    if (func_0013E200(3) == 0) {
        return 0;
    }
    r = func_0013E280(1, 3);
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

int func_0013C5A0(FTR *o)
{
    int unk16[2];
    int r;
    int unk8;
    FTR *q;
    int side;

    q = func_0018A010(o->l220);
    if (q == 0) {
        return 0;
    }
    side = (q->l220 & 12) >> 2;
    if (o->l572 & 2048) {
        return 0;
    }
    if (func_00183570(o, side) == 0) {
        return 0;
    }
    r = func_0013E280(2, 3);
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

int func_0013C670(FTR *o)
{
    int unk12;
    int r;
    int unk4;
    int port;

    port = func_00171AB0(o->l220);
    if (func_0013E200(0) == 0) {
        return 0;
    }
    r = (int)(njRandom() * 8.0f);
    func_0016A220(port, (r + 2), 0, 1);
    return 1;
}

int func_0013C6F0(FTR *o)
{
    FTR *q;

    q = func_0018A010(o->l220);
    if (q == 0) {
        return 0;
    }
    if (func_0013E200(6) == 0) {
        return 0;
    }
    func_0016A6B0(o);
    return 1;
}

int func_0013C750(FTR *o)
{
    if (func_0013C790(o) != 0) {
        return 1;
    }
    if (func_0013C800(o) != 0) {
        return 1;
    }
    return 0;
}

int func_0013C790(FTR *o)
{
    int unk8[3];
    int port;
    FTR *q;

    q = func_0018A010(o->l220);
    if (q == 0) {
        return 0;
    }
    port = func_00171AB0(o->l220);
    if (func_0013E200(4) == 0) {
        return 0;
    }
    func_0016A220(port, 4, 768, 1);
    return 1;
}

int func_0013C800(FTR *o)
{
    int unk8[3];
    int port;
    FTR *q;

    q = func_0018A010(o->l220);
    if (q == 0) {
        return 0;
    }
    port = func_00171AB0(o->l220);
    if (func_0013E200(5) == 0) {
        return 0;
    }
    func_0016A220(port, 8, 768, 1);
    return 1;
}

void func_0013C870(FTR *o)
{
    int side;
    int i;
    int max;
    int best;
    int v;
    int r;

    r = (int)(njRandom() * 4.0f);
    if (r != 0) {
        return;
    }
    side = (o->l220 & 12) >> 2;
    max = 0;
    best = teams[side].b3;
    for (i = 0; i < teams[side].b5; i++) {
        v = teams[side].m[teams[side].b40[i]].w8;
        if (max < v) {
            max = v;
            best = i;
        }
    }
    o->b605 = teams[side].b40[best];
    o->l572 |= 32768;
}

int func_0013C980(FTR *o, FTR *b)
{
    int unk24[2];
    int r;
    int unk16;
    int n;
    int high;
    int type;
    int kind;

    if (func_0013E200(7) == 0 && !(o->l572 & 8192)) {
        return 0;
    }
    r = func_0013E280(4, 3);
    o->l572 |= 32;
    o->w582 = 500;
    high = D_003DC970[b->b516];
    type = D_003DC770[b->b516];
    kind = D_003DCA70[b->b516];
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
        n = func_0013E340(b);
        o->w576 = n + 2;
        break;
    }
    o->l572 &= ~8192;
    return 1;
}

void func_0013CB60(FTR *o)
{
    int dist;
    FTR *q;
    int cond;
    unsigned char *p;
    unsigned short *tbl;
    int unk8;
    int pack;
    int act;

    q = func_0018A010(o->l220);
    if (q == 0) {
        return;
    }
    cond = func_0013E540(o);
    o->b602 = cond;
    if (cond == 255) {
        o->p520 = 0;
        return;
    }
    dist = func_0013DA20(o);
    p = func_0018DC80(o->l220, o->w234, o->b247, 4);
    if (p == 0) {
        return;
    }
    p += 2 + cond * 8 + dist;
    pack = p[0];
    o->w598 = pack;
    p = func_0018DC80(o->l220, o->w234, o->b247, 3);
    if (p == 0) {
        return;
    }
    p += pack * 24 + 2;
    act = func_0013D8C0(o, p);
    o->w600 = act;
    tbl = func_0018DC80(o->l220, o->w234, o->b247, 5);
    if (tbl == 0) {
        return;
    }
    tbl += act + 1;
    p = func_0018DC80(o->l220, o->w234, o->b247, 5);
    if (p == 0) {
        return;
    }
    p += tbl[0];
    o->p520 = p;
}

void func_0013CC90(unsigned char c, FTR *o)
{
    int k;
    int n;

    k = func_0013D4C0(c);
    n = func_0013D510(c, k);
    if (o->w524 > 0) {
        o->w524--;
    } else {
        o->w524 = 0;
    }
    D_0035DCC0[k](n, o);
}

int func_0013CD10(unsigned char c, FTR *o)
{
    int n;
    int k;
    int r;

    k = func_0013D4C0(c);
    n = func_0013D510(c, k);
    r = D_0035DD10[k](k, n, o);
    return r;
}

void func_0013CD80(FTR *o, FTR *q)
{
    int type;

    if (q == 0) {
        q = func_0018A010(o->l220);
        if (q == 0) {
            return;
        }
    }
    D_00415CB0 = q;
    type = D_003DC770[q->b516];
    switch (type) {
    case 1:
    case 2:
    case 3:
        D_00415CB8 = 1;
        break;
    case 4:
        D_00415CB8 = 2;
        break;
    default:
        D_00415CB8 = 1;
        break;
    }
}

void func_0013CE20(FTR *o, FTR *q)
{
    int type;
    int port;

    o->l572 |= 128;
    port = func_00171AB0(o->l220);
    type = D_003DC770[q->b516];
    switch (type) {
    case 1:
    case 2:
    case 3:
        func_0016A220(port, 8, 0, 1);
        break;
    case 4:
        func_0016A220(port, 7, 0, 1);
        break;
    default:
        func_0016A220(port, 8, 0, 1);
        break;
    }
}

void func_0013CEE0(FTR *o)
{
    int port;

    if (!o->w584 && !o->w586) {
        return;
    }
    port = func_00171AB0(o->l220);
    func_0016A220(port, o->w586, o->w584, 1);
}

void func_0013CF30(FTR *o)
{
    int mine;

    mine = (o->l220 & 12) >> 2;
    switch (o->w576) {
    case 0:
        o->l532 = 1;
        func_00140740(8, o);
        break;
    case 1:
        o->l532 = 1;
        func_00140740(6, o);
        break;
    case 2:
        o->l532 = 1;
        func_00140740(7, o);
        break;
    }
}

void func_0013CFA0(FTR *o)
{
    int side;
    int at;
    int i;
    unsigned char none;

    at = 0;
    none = 255;
    side = (o->l220 & 12) >> 2;
    for (i = 0; i < teams[side].b5; i++) {
        if (teams[side].b40[i] == o->b605) {
            at = i;
            break;
        }
    }
    switch (at) {
    case 0:
        return;
    case 1:
        if (func_0013E7F0(o, 0) != 0) {
            o->l532 = 1;
            func_00140740(9, o);
        }
        break;
    case 2:
        if (func_0013E7F0(o, 1) != 0) {
            o->l532 = 1;
            func_00140740(10, o);
        }
        break;
    }
}

void func_0013D0C0(FTR *o)
{
    FTR *q;
    int unk0[3];

    q = func_0018A010(o->l220);
    if (q == 0) {
        return;
    }
    if (o->l572 & 128) {
        func_0013FAF0(2, o);
    } else if (o->b540 == 11) {
        func_0013FAF0(1, o);
    } else {
        func_0013FAF0(0, o);
    }
    o->l568 &= ~64;
}

int func_0013D150(FTR *o, FTR *b)
{
    int mine;
    int dist;
    int range;
    int unk8;
    int cond;
    int unk0;

    mine = (o->l220 & 12) >> 2;
    dist = func_0013DB70(o, b);
    cond = b->b516;
    range = func_0013E1D0(o, b);
    if (o->l572 & 2048) {
        return 0;
    }
    if (func_0013DE30(o, b) == 0) {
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
        func_0013FAF0(2, o);
        o->l568 &= ~64;
        break;
    case 1:
        if (func_0013D2D0(o, b) == 0) {
            return 0;
        }
        break;
    case 2:
    case 3:
        if (func_0013D360(o, b, (o->w576 - 2)) == 0) {
            return 0;
        }
        break;
    case 4:
    case 5:
        if (func_0013D360(o, b, (o->w576 + 5)) == 0) {
            return 0;
        }
        break;
    }
    return 1;
}

int func_0013D2D0(FTR *o, FTR *b)
{
    int dist;

    dist = func_0013DB70(o, b);
    if (dist < 1) {
        o->l572 &= ~16;
        o->l572 &= ~32;
        o->l572 |= 8192;
        return 0;
    }
    if (!(o->l572 & 64)) {
        o->l572 |= 64;
        o->l532 = 1;
        func_00140740(3, o);
    }
    return 1;
}

int func_0013D360(FTR *o, FTR *b, int n)
{
    int dist;

    dist = func_0013DB70(o, b);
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
    func_00140580(n, o);
    if (!o->w524) {
        o->l532 = 1;
    }
    return 1;
}

void func_0013D420(FTR *o)
{
    int mine;
    int r;

    mine = (o->l220 & 12) >> 2;
    r = func_0013E280(3, 3);
    switch (r) {
    case 0:
        o->l572 |= 1024;
        func_0013FAF0(2, o);
        o->l568 &= ~64;
        break;
    case 1:
        o->l532 = 1;
        func_00140740(3, o);
        break;
    case 2:
        o->l532 = 1;
        func_00140740(4, o);
        break;
    }
}

int func_0013D4C0(unsigned char c)
{
    int i;

    for (i = 0; i < 20; i++) {
        if (c <= D_003DCB70[i] && c >= 0) {
            break;
        }
    }
    if (i == 20) {
        i = 19;
    }
    return i;
}

int func_0013D510(unsigned char c, int k)
{
    int r;

    if (k >= 20) {
        r = 0;
    }
    if (k > 0) {
        r = c - (D_003DCB70[k - 1] + 1);
    } else {
        r = c;
    }
    return r;
}

int func_0013D540(FTR *o)
{
    int grade;
    unsigned char *p;
    int mine;
    FTR *q;
    int side;
    int stage;
    int level;
    int lead;
    int life;
    int time;
    int men;
    int his;
    int match;

    q = func_0018A010(o->l220);
    if (q == 0) {
        return 0;
    }
    side = (q->l220 & 12) >> 2;
    mine = (o->l220 & 12) >> 2;
    stage = func_0013E170();
    level = func_0013E1A0();
    life = func_0013D780(o);
    lead = func_0013D7E0(o);
    time = func_0013D860();
    men = func_0013E6C0(mine);
    his = func_0013E6C0(side);
    match = func_0013E6F0(o, q);
    grade = 0;
    p = func_0018DD20(0);
    if (p == 0) {
        return 0;
    }
    p += level * 8 + stage;
    D_00415C78 = p[0];
    grade += (unsigned char)p[0];
    p = func_0018DD20(1);
    if (p == 0) {
        return 0;
    }
    p += stage;
    D_00415C80 = p[0];
    grade += (unsigned char)p[0];
    p = func_0018DD20(2);
    if (p == 0) {
        return 0;
    }
    p += time;
    D_00415C88 = p[0];
    grade += (unsigned char)p[0];
    p += lead * 5;
    D_00415C88 += p[0];
    grade += (unsigned char)p[0];
    p = func_0018DD20(3);
    if (p == 0) {
        return 0;
    }
    p += life;
    D_00415C90 = p[0];
    grade += (unsigned char)p[0];
    p += lead * 4;
    D_00415C90 += p[0];
    grade += (unsigned char)p[0];
    p = func_0018DD20(4);
    if (p == 0) {
        return 0;
    }
    p += his * 3 + men;
    D_00415C98 = p[0];
    grade += (unsigned char)p[0];
    D_00415CA0 = match;
    grade += match;
    if (grade >= 16) {
        grade = 15;
    }
    return grade;
}

/* in quarters: 0 nearly all, 3 almost none */
int func_0013D780(FTR *o)
{
    int life;

    life = func_0018A210(o->l220);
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

int func_0013D7E0(FTR *o)
{
    FTR *q;
    int mine;
    int his;

    q = func_0018A010(o->l220);
    if (q == 0) {
        return 1;
    }
    mine = (short)func_0018A210(o->l220);
    his = (short)func_0018A210(q->l220);
    if (mine > his) {
        return 1;
    }
    return 2;
}

int func_0013D860(void)
{
    int time;

    time = D_00415C60;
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

unsigned char func_0013D8C0(FTR *o, unsigned char *p)
{
    int where;
    int n;
    int unk8;
    int r;
    int lv;

    if (!(o->l1168 & 8192)) {
        where = 0;
    } else if (o->l28 < 0) {
        where = 2;
    } else {
        where = 1;
    }
    switch (where) {
    case 0:
        lv = func_0013DF70();
        lv += D_00415C68;
        if (lv < 0) {
            lv = 0;
        }
        if (lv >= 8) {
            lv = 7;
        }
        o->b603 = lv;
        p += D_003DC750[lv];
        n = 4;
        break;
    case 1:
        lv = func_0013E010();
        o->b603 = lv;
        o->b603 |= 64;
        p += D_003DC758[lv];
        n = 2;
        break;
    case 2:
        lv = func_0013E010();
        o->b603 = lv;
        o->b603 |= 128;
        p += D_003DC760[lv];
        n = 2;
        break;
    }
    r = (int)((njRandom() * (float)n));
    p += r;
    return p[0];
}

int func_0013DA20(FTR *o)
{
    int r;
    FTR *q;
    int k;
    unsigned char *p;
    int lim;
    int dist;
    int i;
    int near;
    int far;

    q = func_0018A010(o->l220);
    if (q == 0) {
        return 0;
    }
    p = func_0018DC80(o->l220, o->w234, o->b247, 0);
    if (p == 0) {
        return 0;
    }
    p += q->w234 * 72;
    near = p[60] * 2;
    far = p[66] * 2;
    if ((r = func_0013E8B0(o, q, near, far)) != 0) {
        o->b597 = r + 4;
        return r + 4;
    }
    dist = (int)(game_fabsf((float)(q->w0 - o->w0)));
    k = func_0013DC70(o);
    p = func_0018DC80(o->l220, o->w234, o->b247, 0);
    if (p == 0) {
        return 0;
    }
    p += q->w234 * 72;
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

int func_0013DB70(FTR *o, FTR *b)
{
    int r;
    FTR *q;
    int k;
    unsigned char *p;
    int lim;
    int dist;
    int i;

    r = 0;
    q = func_0018A010(o->l220);
    if (q == 0) {
        return 0;
    }
    dist = (int)(game_fabsf((float)(b->w0 - o->w0)));
    if (!(o->l1168 & 8192)) {
        k = 8;
    } else {
        k = 9;
    }
    p = func_0018DC80(o->l220, o->w234, o->b247, 0);
    if (p == 0) {
        return 0;
    }
    p += q->w234 * 72;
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

int func_0013DC70(FTR *o)
{
    int k;
    int unk8[2];
    FTR *q;
    int side;

    q = func_0018A010(o->l220);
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
    if (func_00183570(o, side) != 0) {
        k++;
    }
    return k;
}

int func_0013DD00(FTR *o)
{
    int unk28;
    FTR *q;
    int k;
    unsigned char *p;
    int unk12;
    int up;
    int down;
    int y;

    q = func_0018A010(o->l220);
    if (q == 0) {
        return 0;
    }
    k = func_0013DC70(o);
    p = func_0018DC80(o->l220, o->w234, o->b247, 0);
    if (p == 0) {
        return 0;
    }
    p += q->w234 * 72;
    p += k * 6;
    up = p[4] * 2;
    down = p[5] * 2;
    if (up == 0 && down == 0) {
        return 1;
    }
    y = D_0092F118.ground - q->w2;
    if (k < 6) {
        if (q->w2 <= (D_0092F118.ground - up) && q->w2 >= (D_0092F118.ground - down)) {
            return 1;
        }
    } else if (q->w2 <= (o->w2 + up) && q->w2 >= (o->w2 - down)) {
        return 1;
    }
    return 0;
}

int func_0013DE30(FTR *o, FTR *b)
{
    int unk24;
    FTR *q;
    int k;
    unsigned char *p;
    int unk8;
    int up;
    int down;

    q = func_0018A010(o->l220);
    if (q == 0) {
        return 0;
    }
    if (!(o->l1168 & 8192)) {
        k = 8;
    } else {
        k = 9;
    }
    p = func_0018DC80(o->l220, o->w234, o->b247, 0);
    if (p == 0) {
        return 0;
    }
    p += q->w234 * 72;
    p += k * 6;
    up = p[4] * 2;
    down = p[5] * 2;
    if (up == 0 && down == 0) {
        return 1;
    }
    if (k == 8) {
        if (b->w2 <= (D_0092F118.ground - up) && b->w2 >= (D_0092F118.ground - down)) {
            return 1;
        }
    } else if (b->w2 <= (o->w2 + up) && b->w2 >= (o->w2 - down)) {
        return 1;
    }
    return 0;
}

int func_0013DF70(void)
{
    unsigned char *p;
    int r;
    int sum;
    int i;

    p = func_0018DD20(7);
    if (p == 0) {
        return 0;
    }
    p += D_00415CC0 * 8;
    r = (int)((float)njRandom() * 255.0f);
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

int func_0013E010(void)
{
    unsigned char *p;
    int r;
    int sum;
    int i;

    p = func_0018DD20(8);
    if (p == 0) {
        return 0;
    }
    p += D_00415CC0 * 3;
    r = (int)((float)njRandom() * 255.0f);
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

int func_0013E0B0(FTR *o)
{
    int unk0[2];

    if (o->l1164 & 0x20000000) {
        return 0;
    }
    if (o->l1164 & 0x40000000) {
        return 1;
    }
    return 2;
}

int func_0013E0F0(unsigned char c)
{
    int n;
    int k;

    if (func_0013E750(c, 2) != 0) {
        n = func_0013D510(c, 2);
        k = n / 5;
        if (k == 1 || k == 3) {
            return 1;
        }
        return 0;
    }
    return 2;
}

int func_0013E170(void)
{
    if (D_00415C58 > 7) {
        D_00415C58 = 7;
    }
    return D_00415C58;
}

int func_0013E1A0(void)
{
    if (D_00415C50 > 7) {
        D_00415C50 = 7;
    }
    return D_00415C50;
}

int func_0013E1D0(FTR *o, FTR *b)
{
    int r;
    int unk4;
    int cond;

    cond = b->b516;
    r = D_003DC870[cond];
    if (r == 0) {
        r = 3;
    }
    return r;
}

int func_0013E200(int k)
{
    unsigned char *p;
    int r;
    int lim;

    p = func_0018DCC0(255, 0);
    if (p == 0) {
        return 0;
    }
    p += D_00415CC0 * 9 + k;
    r = (int)(njRandom() * 256.0f);
    lim = p[0];
    if (r > lim) {
        return 0;
    }
    return 1;
}

int func_0013E280(int k, int n)
{
    unsigned char *p;
    int r;
    int sum;
    int i;

    p = func_0018DCC0(255, k);
    if (p == 0) {
        return 0;
    }
    p += D_00415CC0 * n;
    r = (int)(njRandom() * 256.0f);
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

int func_0013E340(FTR *b)
{
    int high;
    int cond;
    int odds[4];
    int i;
    int r;
    int sum;

    cond = b->b516;
    high = D_003DC970[cond];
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
    r = (int)(njRandom() * 256.0f);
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

int func_0013E440(int n)
{
    int r;
    int a;
    int b;

    if (n < 30) {
        r = n + 1;
    } else if (n < 36) {
        a = (int)((njRandom() * 9.0f)) + 1;
        b = (n - 30) * 10;
        r = b + a;
    } else {
        a = (int)((njRandom() * 30.0f)) + 1;
        if (n == 36) {
            r = a + 30;
        } else {
            r = a;
        }
    }
    return r;
}

int func_0013E4F0(void)
{
    unsigned char *p;
    int unk0[2];

    p = func_0018DCC0(255, 0);
    if (p == 0) {
        return 0;
    }
    p += D_00415CC0 * 9 + 8;
    return p[0];
}

unsigned char func_0013E540(FTR *o)
{
    int r;

    if (o->l572 & 16) {
        r = D_00415CA8->b516;
        if (r >= 151 && r <= 152) {
            r = func_0013E5E0(o);
        }
    } else {
        r = func_0013E5E0(o);
    }
    if (r == 245 && !((short)func_001601A0(&o->b616))) {
        r = 255;
    }
    return r;
}

unsigned char func_0013E5E0(FTR *o)
{
    FTR *q;
    int r;
    int cond;

    q = func_0018A010(o->l220);
    if (q == 0) {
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
        if (func_0013DD00(o) == 0 && !(q->l1172 & 1)) {
            o->p520 = 0;
            PORT_ONLY(return 0;)        /* what func_0013DD00 gave */
            return;
        }
    }
    return r;
}

unsigned char func_0013E6A0(unsigned char c)
{
    return D_003DC870[c];
}

unsigned char func_0013E6C0(int side)
{
    int n;

    n = func_0018A520(side);
    return 3 - n;
}

unsigned char func_0013E6F0(FTR *o, FTR *q)
{
    unsigned char *p;
    int n;

    n = 48;
    p = func_0018DD20(6);
    if (p == 0) {
        return 0;
    }
    p += o->w234 * n;
    p += q->w234;
    return p[0];
}

int func_0013E750(unsigned char c, int k)
{
    if (k == 0) {
        if (c <= D_003DCB70[k]) {
            return 1;
        }
    } else {
        if (k >= 20) {
            return 0;
        }
        if (c > D_003DCB70[k - 1] && c <= D_003DCB70[k]) {
            return 1;
        }
    }
    return 0;
}

int func_0013E7F0(FTR *o, unsigned char dir)
{
    unsigned char r;

    r = 255;
    r = func_0018A9F0(o, dir);
    if (r != 255) {
        return 1;
    }
    r = func_0018AB50(o, dir);
    if (r != 255) {
        return 1;
    }
    return 0;
}

int func_0013E850(FTR *o)
{
    unsigned char r;

    r = 255;
    r = func_0018A8C0(o, 0);
    if (r != 255) {
        return 1;
    }
    r = func_0018A8C0(o, 1);
    if (r != 255) {
        return 1;
    }
    return 0;
}

int func_0013E8B0(FTR *o, FTR *q, int near, int far)
{
    if (o->w0 <= (D_0092F118.left + near) && q->w0 <= (D_0092F118.left + near) && q->w0 < o->w0) {
        return 2;
    }
    if (o->w0 <= (D_0092F118.left + far) && q->w0 <= (D_0092F118.left + far) && o->w0 < q->w0) {
        return 1;
    }
    if (o->w0 >= (D_0092F118.right - near) && q->w0 >= (D_0092F118.right - near) && o->w0 < q->w0) {
        return 2;
    }
    if (o->w0 >= (D_0092F118.right - far) && q->w0 >= (D_0092F118.right - far) && q->w0 < o->w0) {
        return 1;
    }
    return 0;
}

void func_0013E9A0(FTR *o)
{
    FTR *q;

    q = func_0018A010(o->l220);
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

int func_0013EB50(int n, FTR *o)
{
    FTR *q;

    q = func_0018A010(o->l220);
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

int func_0013ED10(int n, FTR *o)
{
    int which;
    int lim;
    int mine;

    if (n < 5) {
        which = 0;
        lim = (n + 1) * 112;
    } else {
        which = 1;
        lim = (n - 4) * 112;
    }
    mine = (o->l220 & 12) >> 2;
    if (teams[mine].l56[which] >= lim) {
        o->w564 &= 65533;
        return 1;
    }
    o->w564 |= 2;
    return 0;
}

int func_0013EDB0(int n, FTR *o)
{
    int mine;

    if (n == 0) {
        if (!((short)func_0018B420(o->l220))) {
            o->w564 |= 128;
            return 0;
        }
    } else {
        mine = (o->l220 & 12) >> 2;
        if (teams[mine].w46[teams[mine].b3] > 0) {
            o->w564 |= 128;
            return 0;
        }
    }
    o->w564 &= 65407;
    return 1;
}

int func_0013EE70(int n, FTR *o)
{
    int r;
    int range;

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
        r = (int)((njRandom() * (float)range));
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

int func_0013EF70(int n, FTR *o)
{
    FTR *q;
    int mine;
    int his;

    q = func_0018A010(o->l220);
    if (q == 0) {
        return 0;
    }
    mine = (short)func_0018A210(o->l220);
    his = (short)func_0018A210(q->l220);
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

int func_0013F120(int n, FTR *o)
{
    int side;
    int k;
    FTR *q;

    q = func_0018A010(o->l220);
    if (q == 0) {
        return 0;
    }
    if (n < 2) {
        if (!n) {
            side = (o->l220 & 12) >> 2;
        } else {
            side = (q->l220 & 12) >> 2;
        }
        if (!D_0092F35A) {
            if (teams[side].b1 != teams[side].b3) {
                o->w564 |= 16;
                return 0;
            } else {
                o->w564 &= 65519;
                return 1;
            }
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
            if (func_0018A520(side) < 3) {
                o->w564 |= 32;
                return 0;
            }
            break;
        case 1:
            if (func_0018A520(side) < 2) {
                o->w564 |= 32;
                return 0;
            }
            break;
        case 2:
            if (func_0018A520(side) < 2) {
                o->w564 |= 32;
                return 0;
            }
            break;
        case 3:
            if (func_0018A520(side) >= 3) {
                o->w564 |= 32;
                return 0;
            }
            break;
        case 4:
            if (func_0018A520(side) >= 2) {
                o->w564 |= 32;
                return 0;
            }
            break;
        case 5:
            if (func_0018A520(side) >= 2) {
                o->w564 |= 32;
                return 0;
            }
            break;
        }
        o->w564 &= 65503;
        return 1;
    }
}

int func_0013F360(int n, FTR *o)
{
    int time;

    time = D_00415C60;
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

int func_0013F450(int n, FTR *o)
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

int func_0013F570(int n, FTR *o)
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
}

int func_0013F600(int n, FTR *o)
{
    if (!(o->l568 & 4096)) {
        o->l568 |= 4096;
        o->w556 += func_0013E440(n);
    }
    if (o->w556 > o->w552) {
        return 1;
    }
    o->l568 &= ~4096;
    return 0;
}

int func_0013F680(void)
{
    unsigned char *p;
    int level;
    int stage;

    stage = func_0013E170();
    level = func_0013E1A0();
    p = func_0018DD20(5);
    if (p == 0) {
        return 0;
    }
    p += level * 8 + stage;
    return p[0];
}

int func_0013F6E0(FTR *o)
{
    int n;
    int k;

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
        k = func_0013D4C0(o->p592[0]);
        n = func_0013D510(o->p592[0], k);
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
            if (D_0035DD60[k](n, o) != 0) {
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
            if (func_0013F600(n, o) != 0) {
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

void func_0013F8A0(FTR *o)
{
    unsigned char *p;
    int k;
    int n;
    int first;
    int timer;
    int flags;
    int t554;
    int t552;

    k = func_0013F6E0(o);
    p = o->p560;
    first = o->l532;
    timer = o->w524;
    flags = o->l568;
    t554 = o->w554;
    t552 = o->w552;
    o->l532 = 1;
    if (k >= 0) {
        n = func_0013D510(p[0], k);
        D_0035DCC0[k](n, o);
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

int func_0013F9B0(FTR *o)
{
    unsigned char *p;
    unsigned char n;

    p = o->p520 + 1;
    if (func_0013E750(p[0], 8) == 0) {
        return 0;
    }
    n = func_0013D510(p[0], 8);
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

void func_0013FA60(int n, FTR *o)
{
    int port;
    int k;

    if (o->l532 != 0) {
        o->w524 = 1;
        o->l532 = 0;
        o->l568 = 0;
        o->l544 = 0;
        o->w554 = o->w552;
        o->w552 = 0;
    }
    port = func_00171AB0(o->l220);
    k = n / 5;
    if (k != 0) {
        func_0016A220(port, 6, 0, 1);
    }
}

extern int D_01DDE8D0;
extern int D_01DDE8D8;
extern unsigned int D_01DFBEE4;
extern unsigned char D_009E9748;
extern unsigned char D_009E9720;
extern unsigned char D_009CB240;
extern unsigned char D_009CB241;
extern unsigned char D_009CB244;
void func_0013FAF0(int how, FTR *o)
{
    int port;
    FTR *q;
    int found;
    int i;
    TASK *t;
    FTR *b;
    int side;
    FTR *who;
    signed char ch;
    FTR *foe;

    found = 0;
    who = 0;
    port = func_00171AB0(o->l220);
    q = func_0018A010(o->l220);
    if (!q) {
        return;
    }
    side = (q->l220 & 12) >> 2;
    if (how == 1) {
        func_0016A220(port, 6, 0, 1);
    }
    if (D_009E9780 == 8) {
        ch = teams[D_009E9748].m[(signed char)teams[D_009E9748].b3].b1;
        foe = teams[D_009E9748].t104[(signed char)teams[D_009E9748].b3]->work;
    }
    if (D_009E9780 == 7) {
        ch = teams[D_009E9720].m[(signed char)teams[D_009E9720].b3].b1;
        foe = teams[D_009E9720].t104[(signed char)teams[D_009E9720].b3]->work;
    }
    if (func_00183570(o, side)) {
        D_01DDE8D0 = 5;
        who = q;
        found = 1;
        if (D_009E9780 == 7 || D_009E9780 == 8) {
            if (ch == 0x1E) {
                if (*(unsigned short *)((char *)foe + 0x482) == 0x86 || *(unsigned short *)((char *)foe + 0x482) == 0x87) {
                    found = 0;
                    D_01DDE8D0 = 0;
                }
            }
        }
    } else {
        if (D_009E9780 == 8 && D_009CB240 == 0 && (D_009CB241 == 0 || D_009CB241 == 1) && (D_009CB244 == 1 || D_009CB244 == 3 || D_009CB244 == 5 || D_009CB244 == 6)) {
            if (D_01DDE8D0 > 0) {
                found = 1;
                who = q;
                D_01DDE8D0--;
            } else if (ch == 1) {
                if (*(unsigned short *)((char *)foe + 0x482) == 0x8E || *(unsigned short *)((char *)foe + 0x482) == 0x8F) {
                    who = q;
                    found = 1;
                    D_01DDE8D0 = 5;
                }
            } else if (ch == 0x26) {
                if (*(unsigned short *)((char *)foe + 0x482) == 0x85 || *(unsigned short *)((char *)foe + 0x482) == 0x86) {
                    who = q;
                    found = 1;
                    D_01DDE8D0 = 5;
                }
            } else if (ch == 0x29) {
                if (*(unsigned short *)((char *)foe + 0x482) == 0xA4 || *(unsigned short *)((char *)foe + 0x482) == 0x9E || *(unsigned short *)((char *)foe + 0x482) == 0x9C) {
                    found = 1;
                    who = q;
                    D_01DDE8D0 = 5;
                }
            }
        } else if (D_009E9780 == 8 && D_009CB240 == 0 && (D_009CB241 == 0 || D_009CB241 == 1) && D_009CB244 == 2 && D_01DDE8D8 > 0) {
            if (D_01DDE8D0 > 0) {
                found = 1;
                who = q;
                D_01DDE8D0--;
            }
        }
        if (D_009E9780 == 7 && (D_01DFBEE4 & 0x80)) {
            if (D_01DDE8D0 > 0) {
                who = q;
                found = 1;
                D_01DDE8D0--;
            } else if (ch == 1) {
                if (*(unsigned short *)((char *)foe + 0x482) == 0x8E || *(unsigned short *)((char *)foe + 0x482) == 0x8F) {
                    who = q;
                    found = 1;
                    D_01DDE8D0 = 5;
                }
            } else if (ch == 0x26) {
                if (*(unsigned short *)((char *)foe + 0x482) == 0x85 || *(unsigned short *)((char *)foe + 0x482) == 0x86) {
                    who = q;
                    found = 1;
                    D_01DDE8D0 = 5;
                }
            } else if (ch == 0x29) {
                if (*(unsigned short *)((char *)foe + 0x482) == 0xA4 || *(unsigned short *)((char *)foe + 0x482) == 0x9E || *(unsigned short *)((char *)foe + 0x482) == 0x9C) {
                    who = q;
                    found = 1;
                    D_01DDE8D0 = 5;
                }
            }
        }
    }
    if (func_00183600(o, side)) {
        for (i = 0; i < 6; i++) {
            t = teams[side].t152[i];
            if (t == 0) {
                continue;
            }
            b = t->work;
            if (b == 0) {
                continue;
            }
            if (b->l1168 & 1) {
                func_0013DB70(o, b);
                func_0013E1D0(o, b);
                who = b;
                found = 1;
                D_01DDE8D0 = 5;
            }
        }
    }
    if (func_00183690(o, side)) {
        for (i = 0; i < (D_0092F35B == 1 ? 8 : 16); i++) {
            t = teams[side].t208[i];
            if (t == 0) {
                continue;
            }
            b = t->work;
            if (b == 0) {
                continue;
            }
            if (b->l1168 & 1) {
                func_0013DB70(o, b);
                func_0013E1D0(o, b);
                who = b;
                found = 1;
                D_01DDE8D0 = 5;
            }
        }
    }
    if (D_009E9780 == 7 && (D_01DFBEE4 & 0x80)) {
        if (*(unsigned short *)((char *)foe + 0x482) == 0x3F && !(o->l1168 & 0x2000)) {
            how = 1;
        } else if (ch == 0xB) {
            if (*(unsigned short *)((char *)foe + 0x482) == 0x7F || *(unsigned short *)((char *)foe + 0x482) == 0x80 || *(unsigned short *)((char *)foe + 0x482) == 0x70 || *(unsigned short *)((char *)foe + 0x482) == 0x71) {
                how = 1;
            }
        } else if (ch == 0x27) {
            if ((*(unsigned short *)((char *)foe + 0x482) == 0x45 || *(unsigned short *)((char *)foe + 0x482) == 0x46) && !(o->l1168 & 0x2000)) {
                how = 1;
            }
        } else if (ch == 0x25) {
            if (*(unsigned short *)((char *)foe + 0x482) == 0x6E || *(unsigned short *)((char *)foe + 0x482) == 0x6F) {
                how = 1;
            }
        } else if (ch == 0x11) {
            if (*(unsigned short *)((char *)foe + 0x482) == 0x3E) {
                how = 1;
            }
        } else if (ch == 3) {
            if (*(unsigned short *)((char *)foe + 0x482) == 0x40) {
                how = 1;
            }
        } else if (ch == 0x14) {
            if (*(unsigned short *)((char *)foe + 0x482) == 0x47) {
                how = 1;
            }
        } else if (ch == 0x2D) {
            if (*(unsigned short *)((char *)foe + 0x482) == 0x47) {
                how = 1;
            }
        } else if (ch == 0x2A) {
            if (*(unsigned short *)((char *)foe + 0x482) == 0x7B || *(unsigned short *)((char *)foe + 0x482) == 0x7C) {
                how = 1;
            }
        }
    }
    func_0013CD80(o, who);
    if (!found) {
        return;
    }
    o->l568 |= 64;
    switch (how) {
    case 0:
        o->l572 &= ~128;
        func_0016A220(port, 8, 0, 1);
        break;
    case 1:
        o->l572 &= ~128;
        func_0016A220(port, 7, 0, 1);
        break;
    case 2:
        o->l572 |= 128;
        func_0013CE20(o, who);
        break;
    }
    if (o->w524) {
        o->w524 = 1;
    }
    o->w554 = o->w552;
    o->w552 = 0;
}

void func_00140350(int n, FTR *o)
{
    int port;
    int k;
    int c;

    port = func_00171AB0(o->l220);
    k = n / 5;
    if (o->l532 != 0) {
        c = o->p520[1];
        if (func_0013E750(c, 6) != 0) {
            o->w524 = 0;
            o->l532 = 0;
            o->l568 = 0;
            return;
        }
        switch (k) {
        case 0:
            func_0016A220(port, 4, 0, 1);
            break;
        case 1:
            func_0016A220(port, 8, 0, 1);
            break;
        case 2:
            if (!(o->l1164 & 0x80000) && !(o->l1164 & 0x100000) && !(o->l1164 & 0x200000)) {
                func_0016A220(port, 35, 0, 1);
            } else {
                func_0016A220(port, 4, 0, 1);
            }
            break;
        case 3:
            if (!(o->l1164 & 0x400000)) {
                func_0016A220(port, 36, 0, 1);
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
            func_0016A220(port, 4, 0, 1);
            break;
        case 1:
            func_0016A220(port, 8, 0, 1);
            break;
        case 2:
            if (o->l1164 & 0x80000 || o->l1164 & 0x100000 || o->l1164 & 0x200000) {
                func_0016A220(port, 4, 0, 1);
            }
            break;
        }
    }
}

void func_00140580(int n, FTR *o)
{
    int port;
    int how;
    int k;
    int ch;

    port = func_00171AB0(o->l220);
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
            func_0016A220(port, 0, 0, 1);
            func_0016A220(port, ch, 0, 1);
            o->l568 = 0;
            break;
        case 2:
        case 3:
            func_0016A220(port, 0, 0, 1);
            func_0016A220(port, 48, 0, 1);
            func_0016A220(port, ch, 0, 1);
            break;
        }
        o->w524 = 6;
        o->l532 = 0;
        o->l544 = 0;
        o->w554 = o->w552;
        o->w552 = 0;
    } else if (how == 0 || how == 3) {
        func_0016A220(port, 0, 0, 1);
        func_0016A220(port, ch, 0, 1);
    }
}

void func_00140740(int n, FTR *o)
{
    func_00140750(n, o);
}

void func_00140750(int n, FTR *o)
{
    int port;

    port = func_00171AB0(o->l220);
    if (o->l532 != 0) {
        o->l572 |= 0x20000;
        o->w588 = 0;
        o->w554 = o->w552;
        o->w552 = 0;
        func_0016A220(port, 0, 0, 1);
        switch (n) {
        case 0:
            func_0016A220(port, 4, 1024, 1);
            break;
        case 1:
            func_0016A220(port, 4, 2048, 1);
            break;
        case 2:
            func_0016A220(port, 0, 8192, 1);
            break;
        case 3:
        case 6:
            func_0016A220(port, 4, 768, 1);
            break;
        case 4:
        case 7:
            func_0016A220(port, 8, 768, 1);
            break;
        case 5:
        case 8:
            func_0016A220(port, 0, 4096, 1);
            break;
        case 9:
            func_0016A220(port, 0, 1280, 1);
            break;
        case 10:
            func_0016A220(port, 0, 2560, 1);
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

void func_001408F0(int n, FTR *o)
{
    int port;
    int btn;
    int how;
    int ch;

    if (o->l532 != 0) {
        port = func_00171AB0(o->l220);
        if (n == 0) {
            o->l572 |= 0x20000;
            o->w588 = 0;
            o->w584 = 0;
            o->w586 = 0;
        } else {
            how = (n - 1) / 5;
            btn = (n - 1) % 5;
            if (!how) {
                ch = 0;
            } else {
                ch = 6;
            }
            o->l572 |= 0x20000;
            o->w588 = 0;
            o->w554 = o->w552;
            o->w552 = 0;
            func_0016A220(port, ch, 0, 1);
            switch (btn) {
            case 0:
                func_0016A220(port, ch, 256, 1);
                break;
            case 1:
                func_0016A220(port, ch, 512, 1);
                break;
            case 2:
                func_0016A220(port, ch, 1024, 1);
                break;
            case 3:
                func_0016A220(port, ch, 2048, 1);
                break;
            case 4:
                func_0016A220(port, ch, 4096, 1);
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

void func_00140AB0(int n, FTR *o)
{
    if (func_00141510(6, n, o) != 0) {
        return;
    }
    func_00140F50(n, o, 1);
}

void func_00140B10(int n, FTR *o)
{
    int unk4[3];
    int t;

    if (o->l544) {
        o->l532 = 1;
    }
    if (o->l532) {
        t = func_0013E440(n);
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
        func_00140F50(n, o, 0);
    } else {
        o->w524 = 0;
    }
}

void func_00140C00(int n, FTR *o)
{
    unsigned char *p;
    int port;
    unsigned char mv;
    int hold;
    int unk0;

    if (o->l544 != 0) {
        o->l568 &= 65536;
        o->l544 = 0;
        return;
    }
    if (o->l572 & 65536) {
        return;
    }
    if (o->l532 != 0) {
        port = func_00171AB0(o->l220);
        p = func_0018DC80(o->l220, o->w234, o->b247, 1);
        if (p == 0) {
            return;
        }
        p += n;
        mv = p[0] & 127;
        func_0016A220(port, 0, 0, 16);
        func_0016A050(port, o->w234, mv);
        o->w588 = func_0016A650(port, o->w234, mv, 2);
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
        port = func_00171AB0(o->l220);
        p = func_0018DC80(o->l220, o->w234, o->b247, 1);
        if (p == 0) {
            return;
        }
        p += n;
        mv = p[0] & 127;
        hold = p[0] >> 7;
        if (hold != 0 && o->l568 & 16384) {
            o->l568 |= 8192;
            o->w584 = func_0016A650(port, o->w234, mv, 0);
            o->w586 = func_0016A650(port, o->w234, mv, 1);
        }
    }
}

void func_00140DD0(int n, FTR *o)
{
    unsigned short *p;
    int unk64;
    int r;
    int sum;
    int i;
    int cmd;
    int mine;
    int unk0[11];

    if (o->l544 != 0) {
        o->l568 = 0;
        o->l544 = 0;
    }
    if (o->l532 != 0) {
        mine = (o->l220 & 12) >> 2;
        p = func_0018DC80(o->l220, o->w234, o->b247, 2);
        if (p == 0) {
            return;
        }
        p += n * 4;
        r = (int)(njRandom() * 256.0f);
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
            func_00140350(n, o);
        } else if (cmd < 8) {
            n = cmd - 2;
            func_00140740(n, o);
        } else if (cmd < 10) {
            n = cmd + 1;
            func_00140740(n, o);
        } else if (cmd < 20) {
            n = cmd - 9;
            func_001408F0(n, o);
        } else {
            n = cmd - 20;
            func_00140C00(n, o);
        }
        o->b596 = cmd;
        o->l532 = 0;
        o->w524 = 1;
    } else {
        if (o->b596 >= 20) {
            n = o->b596 - 20;
            func_00140C00(n, o);
        }
        return;
    }
}

void func_00140F40(int n, FTR *o)
{
}

void func_00140F50(int n, FTR *o, int any)
{
    unsigned char c;
    int first;
    int timer;
    int back;
    int k;
    int ok;
    int t554;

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
    } while (func_0013E750(c, 7) != 0);
    if (any == 0) {
        k = func_0013D4C0(c);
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
    if (func_0013E750(c, 19) != 0 || func_0013E750(c, 6) != 0 || func_0013E750(c, 7) != 0) {
        ok = 0;
    }
    if (ok != 0) {
        func_0013CC90(c, o);
        if (func_0013CD10(c, o) != 0) {
            o->l532 = 1;
        }
    }
    o->l536 = o->l532;
    o->l532 = first;
    o->w526 = o->w524;
    o->w524 = timer;
    o->w554 = t554;
}

int func_001410D0(int k, int n, FTR *o)
{
    int mine;
    int r;
    FTR *q;
    int side;

    mine = (o->l220 & 12) >> 2;
    r = n % 5;
    q = func_0018A010(o->l220);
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
        if (func_00183570(o, side)) {
            o->l532 = 1;
            o->l568 |= 1024;
            return 1;
        }
        break;
    case 2:
        if (func_00183570(o, side)) {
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

int func_00141230(int k, int n, FTR *o)
{
    int unk0;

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

int func_00141280(int k, int n, FTR *o)
{
    int r;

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

int func_00141340(int k, int n, FTR *o)
{
    int what;
    int unk8;
    int c;
    int mine;

    if (o->w524 != 0) {
        return 0;
    }
    mine = (o->l220 & 12) >> 2;
    what = func_0013F9B0(o);
    c = o->p520[1];
    if (func_0013E750(c, 6) != 0 || func_0013E750(o->p520[0], 6) != 0) {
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
        func_0013F8A0(o);
    } else if (o->b641 & 16) {
        func_0013F8A0(o);
    } else if (o->l1172 & 0x20000 && o->l1172 & 0x8000000 && func_0013E850(o) != 0) {
        o->l572 |= 65536;
        func_0013F8A0(o);
    }
    if (o->w550 > 100) {
        o->l532 = 1;
        return 1;
    }
    return 0;
}

int func_00141510(int k, int n, FTR *o)
{
    unsigned char *p;
    FTR *q;
    int dist;
    int t;
    int unk12;
    int lim;
    int i;
    int back;

    q = func_0018A010(o->l220);
    if (q == 0) {
        return 0;
    }
    if (o->l568 & 1024 || o->l568 & 2048) {
        o->l532 = 1;
        return 1;
    }
    t = func_0013DC70(o);
    p = func_0018DC80(o->l220, o->w234, o->b247, 0);
    if (p == 0) {
        return 0;
    }
    p += q->w234 * 72;
    p += t * 6;
    lim = 0;
    if (n != 4) {
        for (i = 0; i < (n + 1); i++) {
            lim = p[0] * 2;
            p++;
        }
    }
    dist = (int)(game_fabsf((float)(q->w0 - o->w0)));
    if ((o->p520 - 1) == 0) {
        PORT_ONLY(return q->w0 - o->w0;)
        return;
    }
    back = func_0013E0B0(o);
    if (back == 2) {
        if (o->l24 > 0) {
            back = 0;
        } else if (o->l24 < 0) {
            back = 1;
        } else {
            /* without a script SNK reads the byte before address 0 */
            if (o->p520) {
                back = func_0013E0F0(o->p520[-1]);
            } else {
                back = 0;
            }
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
            lim = D_009BDB18.left + 45;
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
            lim = D_009BDB18.right - 45;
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

int func_00141830(int k, int n, FTR *o)
{
    if (!(o->l1168 & 2) && !(o->l1168 & 8192)) {
        return 2;
    }
    if (o->l544 == 0) {
        func_0013F450(n, o);
        o->l532 = 1;
    }
    if (o->l568 & 256) {
        return 2;
    }
    return 0;
}

int func_001418B0(int k, int n, FTR *o)
{
    func_0013EB50(n, o);
    if (!o->l544) {
        o->l532 = 1;
    }
    if (o->w564) {
        o->p520 = 0;
    }
    return 2;
}

int func_00141910(int k, int n, FTR *o)
{
    if (!o->l544) {
        D_0035DD60[k](n, o);
        o->l532 = 1;
    }
    if (o->w564) {
        o->p520 = 0;
    }
    return 2;
}

int func_00141980(int k, int n, FTR *o)
{
    if (!n) {
        return 2;
    }
    return 0;
}
