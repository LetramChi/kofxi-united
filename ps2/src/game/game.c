/* game.c - a round being played: the game play and demo tasks, the HUD tasks (timer, bars,
 * READY, hit combo, KO), the fighters' and stage's files
 * From kofxi-atomiswave's src/game/game.c, the same game on another board. */
#include "game/kofxi.h"

typedef struct TASK {
    int unk[4];
    void *work;                 /* 16 */
} TASK;

void func_001A0530(short n);
void func_001307E0(int a, int b);
void func_00156340(void (*func)(TASK *t));
void func_00130000(TASK *t);
void func_0019D430(TASK *t);
void njSetBackColor(unsigned int c0, unsigned int c1, unsigned int c2);
void func_00156390(const char *name);
void func_00155DA0(void (*func)(TASK *t), TASK *t);
void func_003208D0(void);
int func_00320900(void);

void func_0030D830(TASK *t);
void f_8C0CA158(TASK *t);
void func_0030F970(TASK *t);

/* a member of a team (32 bytes) */
typedef struct {
    char b0;
    unsigned char b1;           /* 1: the character */
    char unk2[6];
    short w8;                   /* 8: its life */
    short w10;                  /* 10: the life shown */
    short w12;                  /* 12 */
    short w14;                  /* 14 */
    char unk16[8];
    char b24;                   /* 24 */
    char b25;                   /* 25 */
    char unk26[6];
} MEMBER;

/* a player's slot (504 bytes) */
typedef struct {
    char unk0[1];
    unsigned char b1;                     /* 1: the member on the floor */
    char unk2[1];
    unsigned char b3;            /* 3: the member on the floor */
    char unk4[1];
    unsigned char b5;            /* 5: members in the team */
    unsigned char b6;            /* 6 */
    char b7;                     /* 7: hits in the combo */
    char b8;                     /* 8 */
    char unk9[1];
    unsigned char b10;           /* 10: 1 for a human, 2 for the CPU */
    char unkB[1];
    int l12;                     /* 12 */
    char unk10[2];
    short w18;                   /* 18 */
    unsigned short w20;         /* 20: rounds won */
    char unk16[18];
    unsigned char b40[3];        /* 40: the team order */
    unsigned char b43;          /* 43: the rounds it won in a row */
    char b44;                    /* 44 */
    char unk2D[11];
    int l56[2];                  /* 56: the two gauges' totals */
    char unk40[4];
    int l68;                     /* 68 */
    int l72;                     /* 72 */
    int l76;                     /* 76 */
    unsigned char b80;           /* 80 */
    char unk51[3];
    int l84[4];                  /* 84 */ /* +0x54 here */
    TASK *t84;                   /* 84: the member on the floor's task */ /* +0x64 here */
    TASK *t88;                   /* 88 */ /* +0x68 here */
    TASK *l92[3];                /* 92 */ /* +0x6C here */
    TASK *tasks[3];              /* 104: the members' tasks */ /* +0x78 here */
    char unk84[12];
    int l128[6];                 /* 128 */ /* +0x90 here */
    int l152[6];                 /* 152 */ /* +0xA8 here */
    int l176[8];                 /* 176 */ /* +0xC0 here */
    char unkE0[32];
    int l208[8];                 /* 208 */ /* +0x100 here */
    char unk120[32];
    TASK *l240[3];               /* 240 */ /* +0x140 here */
    MEMBER team[3];              /* 252 */ /* +0x14C here */
    char unk1AC[150];
    char b498;                   /* 498 */ /* +0x242 here */
    char unk243[1];
    int l500;                    /* 500 */ /* +0x244 here */
} PLAYER;                       /* 0x248 bytes; a field's name carries its place on the arcade */

/* a fighter's work area, as far as this file reads it */
typedef struct {
    char unk0[4];
    float f4;                   /* 4 */
    unsigned char b8;                 /* 8 */
    char unk9[131];
    unsigned char b140;                  /* 140 */
    char unk141[3];
    float f144;                 /* 144 */
    float f148;                 /* 148 */
    char unk152[4];
    char x156[64];              /* 156 */
    int l220;                  /* 220 */
    char unk224[10];
    unsigned short w234;        /* 234: the character */
    short w236;                 /* 236 */
    char unk238[926];
    int l1164;                 /* 1164 */
    int l1168;
    int l1172;
    int l1176;
    int l1180;                 /* 1180: flags */
    char unk1184[4];
    char b1188;                 /* 1188 */
    char unk1189[75];
    unsigned char b1264;                 /* 1264 */
} FIGHTER;

typedef struct {
    unsigned char b0;           /* 0 */
    unsigned char b1;           /* 1 */
} SETTINGS;

TASK *func_00155B50(void (*func)(TASK *t), const char *name, int prio, int size, TASK *parent);
void func_00155A10(void);
void func_0014D1F0(void);
void func_00150CC0(void);
void func_0031F610(void);
void func_001738A0(void);
void func_00152290(void);
void func_0017E850(void);
void func_0017DBA0(void);
void func_0015C2F0(void);
void func_0012E930(void);
void func_00322B60(void);
void func_00322C00(int a, int b, float x, float y);
void func_0017EC90(TASK *t);
void func_00161570(TASK *t);
void func_00161AB0(TASK *t);
void func_0031FF90(TASK *t);
void f_8C08469C(TASK *t);
void func_001618E0(TASK *t);
void func_0017F2D0(TASK *t);
void func_0014A930(TASK *t);
void func_00161BB0(TASK *t);
void func_001940F0(TASK *t);
void func_00183C40(TASK *t);
void func_0016A8B0(int a, TASK *t);
void func_0012F7F0(void);
void func_00184CC0(TASK *t);
void func_00184DA0(TASK *t);
void func_001860F0(TASK *t);
void func_00141CF0(TASK *t);
TASK *func_00161ED0(TASK *t, int attr);
void func_0017D790(FIGHTER *f, int side);
void func_00189CD0(int attr, unsigned short ch, FIGHTER *f);
void func_00160FE0(FIGHTER *f, short x, short y);
float func_0012F9C0(int attr, unsigned char b);
short func_0018E2E0(unsigned short ch);
void func_00189AA0(int attr, unsigned short ch, FIGHTER *f, unsigned char side, unsigned char member);
int func_0018DA90(int ch);
void func_00305010(void *p, void *q, int n);
void func_001631A0(TASK *t);
void func_0018B7C0(int side);

/* a point (12 bytes) */
typedef struct {
    float x;
    float y;
    float z;
} VEC;

/* four points and a count (52 bytes) */
typedef struct {
    VEC v[4];
    float f48[3];
    short w48;                  /* 48 */
} QUAD;

/* the same with two more counts (56 bytes) */
typedef struct {
    VEC v[4];
    short w48;                  /* 48 */
    short w50;                  /* 50 */
    char b52;                   /* 52 */
} QUADX;

/* the work area of the timer and of a life bar */
typedef struct {
    char unk0[8];
    int l8;                    /* 8: the side */
    int l12;                   /* 12 */
    char unk16[4];
    short w20;                  /* 20: x */
    short w22;                  /* 22: y */
    float f24;                  /* 24: z */
    char unk28[156];
    char b184;                  /* 184 */
    char unk185;
    char b186;                  /* 186 */
} BAR;

/* the work area of a power gauge's stock */
typedef struct {
    char b0;                    /* 0: the side */
    unsigned char b1;                    /* 1 */
    char b2;                    /* 2 */
    char b3;                    /* 3 */
    char unk4;
    unsigned char b5;           /* 5 */
    unsigned char b6;           /* 6 */
    unsigned char b7;           /* 7 */
    unsigned char b8;           /* 8 */
    char unk9[3];
    int l12;                   /* 12 */
    int l16;                   /* 16 */
} STOCK;

extern PLAYER teams[4];
extern unsigned char D_009BDA50;
extern short D_009BDA60[5];           /* the round's clock */
extern SETTINGS D_0092F35B_2;
extern int D_009BA1F8;
extern unsigned char D_009BDB00;
extern unsigned char D_009BDA90[];
extern int D_01D4D918;
extern char D_009BB830[2];
extern short D_00415C60;
extern unsigned char D_00415C58;
extern unsigned short scene;
extern char D_00415C50;
extern char D_009BDA08;
extern char D_009BD9F8_2;
extern char D_003C0770[][2];
extern char D_00415C68;
extern char D_003C0730[][8];
extern short D_009BD9B8;
extern char D_009BCEC0;
extern short D_009B4510;
extern short D_009B4508;
extern void (*D_00363C40[])(TASK *t);
extern unsigned char D_009BD9D8;
extern short D_003C0790[];
extern int D_00363E60[][3];
extern char D_003636E8[];
extern VEC D_009BC8A0[4];
extern short D_009BC8DC;
extern QUADX D_009BC8E0[4];
extern QUAD D_009BCBC0[4][3];
extern QUAD D_009BC9C0[4][2];
extern unsigned char D_009B4820;
void func_0012F960(void);
void func_00190F30(TASK *t);
void func_001902F0(TASK *t);
void func_00190C80(TASK *t);
void func_001905B0(TASK *t);
void func_00190D20(TASK *t);
void func_001917C0(TASK *t);
void func_00192710(TASK *t);
void func_001918C0(TASK *t);
void func_00192DA0(TASK *t);
void func_0030FF20(TASK *t);
void func_0017DB00(TASK *t);
void func_00311090(int a);
void func_003112F0(void);
int func_003114D0(void);
void func_0014E3F0(int a, int b);
void func_00191DD0(TASK *t);
void func_00191D00(TASK *t);
void func_001A0CC0(void);
void func_003101B0(TASK *t);
void func_003103E0(TASK *t);
FIGHTER *func_0018A040(int side);
extern int D_009BDA40;
void func_003106E0(TASK *t);
void func_00310DD0(TASK *t);
int func_0018A520(int side);
unsigned char func_0018A1C0(void);
void func_0019D1A0(void);
void func_0019D250(void);
extern unsigned char D_009BD9D0;
void func_00155940(void);
void func_00163E00(void);
void func_00322A70(void);
void func_0017E940(void);
void func_0017DBB0(void);
void func_0015C450(void);
void func_0018F1F0(unsigned short n);
void func_0018F420(void *p);
extern char D_00411D10[];
extern char D_01D11508[];
void func_00311270(MEMBER *m, char n);
void func_0032D1D0(void);
void func_0018F460(void);
void func_00153870(void);
void func_00173890(void);
void njReleaseTexture(void *tl);
extern char D_003D0A18[];
void func_0018F5A0(void);
void func_001548D0_2(void);
void func_003507B0(void);
void func_00155DC0(TASK *t);
extern unsigned char D_009BDAF8_2;
extern unsigned char D_009BDAA0;            /* players */
unsigned char func_0018A130(int side);
unsigned char func_0018B5F0(int side);
extern unsigned short D_003C07B0[];
void func_0014CC60(void);
void func_0014CB80(int n);
int sprintf(char *s, const char *fmt, ...);
int gdFsGetDirInfo(char *name, void *dir);
extern int D_003C07E0[64];
void *syMalloc(int size);
void syMallocStat(unsigned int *a, unsigned int *b);
extern unsigned char D_009BBCC0[];
extern unsigned char D_00361DF0[][2][2];
void func_0019B800(int a);
int func_0019B8C0(int x, ...);
void syMemCopy(void *d, void *s, unsigned int n);
unsigned int syTmrDiffCount(unsigned int a, unsigned int b);
unsigned int syTmrCountToMicro(unsigned int c);
short func_0018F4B0(void *p, int a);
extern char g_8C12F2B4[];
extern char g_8C12F2B8[];
void *func_001983B0(void *p);
typedef struct {
    void *filename;
    unsigned int attr;
    unsigned int texaddr;
} NJS_TEXNAME;
void njSetTextureName(NJS_TEXNAME *t, void *addr, int n, unsigned int attr);
extern char D_003D0C60[];
extern char D_003D0A20[];
extern char D_003D0A30[];
void func_003036D0(void *tl);
int func_003036A0(void);
void func_00197FF0(void);
void func_003221B0(void *p, int a, void *b, void *c, void *d, int e, int f);
unsigned short func_00323860(int a, int b);
void func_00323890(int a, int b, int c);
void func_00322030(void);
void func_0018D430(void);
void func_00150940(void);
extern char D_009BD9A0;
void func_001A0C00(void);
short func_00153830(void);
int func_0032D0A0(void);
int func_0018D6C0(void);
int func_0012EDD0(void);
int func_0018D640(void);
int func_00320EF0(unsigned char *step);
int func_00323B40(int a, int b);

/* what gdFsGetDirInfo fills in */
typedef struct {
    int l0;
    int size;                  /* 4 */
    int l8;
    int l12;
} DIRINFO;

extern int D_009BDA38;         /* the round's time */
extern int D_009BDA48;         /* the start task's step */
extern unsigned char sides_in_play;        /* the players a human plays */
extern int D_009BDA10_2;

/* the file's variables, in the order they have in RAM (8C35C128-8C35C138) */
int D_01D4D910;
void func_0033BA10(void);

void func_0014D180(void);

extern unsigned char D_009E9780;       /* the mode */
extern char D_00415D20;
/* the timer's and the difficulty's settings */
typedef struct {
    unsigned char b0;
    unsigned char b1;           /* 1: the difficulty */
    unsigned char b2;           /* 2: the round's time */
} GAMESET;
extern GAMESET D_009CB270;
/* what PRACTICE was set to */
typedef struct {
    char unk0[4];
    float f4;                   /* 4: a time shown, in seconds */
    unsigned char b8;           /* 8: shows it */
    unsigned char b9;           /* 9: how many tries there are, shown when not 0 */
    char unk10[26];
    int l36;                    /* 36: the try */
    char unk40[18];
    short w58;                  /* 58: the clock; -1 for none */
    short w60[4];               /* 60: each side's life */
    char unk68;
    unsigned char b69;          /* 69: the CPU's level */
    unsigned char b70;
} TRAINING;
extern TRAINING D_01DFBED0;
extern int D_01DC0398;
extern signed char D_009BDA00;
extern int D_01DDE8D0;
extern unsigned char D_009BDAD8;
int func_00342EE0(int side);
int func_00342E50(void);
void func_003231A0(int a, int b, float x, float y);
void func_0033A790(void);
void func_0033A8D0(void);
void func_0033A950(void);
void func_0014B030(void);
void func_00161680(TASK *t);
extern unsigned char D_0092F35A;
extern unsigned char D_009E9720;
void func_0013B720(void);
void func_0013B460(void);
void func_0013B5E0(void);
void func_00154680(void);
void func_0033ADB0(void);
void func_0033E170(int side);
unsigned char func_0018A2F0(void);
void func_001940F0(TASK *t);
void func_003532A0(void);
void func_0014B8A0(unsigned char c, int side);

unsigned short func_0014CCB0(void);

void func_0018F3E0(void);

int func_00353F20(TASK *t);

void func_0033AE30(void);

/* starts the attract mode's demo game */
void func_0030D6C0(TASK *t)
{
    func_001A0530(258);
    func_001307E0(0, 0);
    func_00156340(func_00130000);
    D_009BDA38 = 1200;
    njSetBackColor(0, 0, 0);
    D_01D4D910 = 0;
    D_009BDA48 = 0;
    func_00156390("GAME PLAY DEMO");
    func_00155DA0(func_0030D830, t);
}

/* starts a game */
void func_0030D750(TASK *t)
{
    func_001A0530(771);
    func_00156340(func_0019D430);
    D_009BDA38 = 0;
    D_01D4D910 = 0;
    D_009BDA48 = 0;
    njSetBackColor(0, 0, 0);
    func_00156390("GAME PLAY");
    func_00155DA0(func_0030D830, t);
}

/* loads what the round needs, then goes on to the round */
extern int func_0030D7D0(void);
extern int func_00320D60(void);
extern void func_00351940(void (*func)(TASK *t));
extern void func_0030DA70(TASK *t);
extern unsigned char D_009BDAE0;
extern char D_00403618[];
void func_0030D830(TASK *t)
{
    if (func_0030D7D0()) {
        switch (D_009BDA48) {
        case 0:
        case 1:
            func_003208D0();
            func_0019B800(-1);
            func_0019B8C0(14, 14, 15.5, 12, D_00403618);
            D_009BDAE0 |= 2;
            D_009BDA48++;
            break;
        case 2:
            if (func_00320D60()) {
                D_009BDA48++;
            }
            break;
        case 3:
            if ((sides_in_play & 3) == 3) {
                D_009BDA10_2++;
            }
            if (D_009E9780 == 13) {
                func_00351940(func_0030DA70);
            } else {
                func_00155DA0(func_0030DA70, t);
            }
            D_009BDA48 = 0;
            break;
        }
    } else {
        switch (D_009BDA48) {
        case 0:
            func_003208D0();
            D_009BDA48++;
            break;
        case 1:
            if (func_00320900()) {
                D_009BDA48++;
            }
            break;
        case 2:
            if ((sides_in_play & 3) == 3) {
                D_009BDA10_2++;
            }
            if (D_009E9780 == 13) {
                func_00351940(func_0030DA70);
            } else {
                func_00155DA0(func_0030DA70, t);
            }
            D_009BDA48 = 0;
            break;
        }
    }
}

/* sets up a match's first round: the slots, the tasks and the fighters */
/* sets up a match's first round: the slots, the tasks and the fighters */
#ifdef KOFXI_PORT
int training_life(int side);            /* port/src/training.c */
#endif
void func_0030DA70(TASK *t)
{
    TASK *tk;
    FIGHTER *f;
    unsigned char *bw;
    int side = 0;
    int i;
    int j;
    int i2;
    int j2;
    int attr;
    unsigned short ch;
    short *sw;
    PLAYER *p;
    int lvl;
    int v;

    D_01DC0398 = 0;
    func_00155A10();
    func_0014D1F0();
    D_009BDA00 = 0;
    func_00150CC0();
    func_0031F610();
    D_009BDA50 = 3;
    D_009BDA60[0] = 99;
    D_009BDA60[3] = 0;
    D_009BDA60[4] = 0;
    if (D_009E9780 == 8) {
        D_01DDE8D0 = 0;
    }
    if (D_0092F35B_2.b0 == 1) {
        switch (D_009CB270.b2) {
        case 0:
            D_009BDA60[1] = D_009BDA60[2] = 126;
            break;
        case 1:
            D_009BDA60[1] = D_009BDA60[2] = 108;
            break;
        default:
        case 2:
            D_009BDA60[1] = D_009BDA60[2] = 90;
            break;
        case 3:
            D_009BDA60[1] = D_009BDA60[2] = 72;
            break;
        case 4:
            D_009BDA60[1] = D_009BDA60[2] = 54;
            break;
        case 5:
            D_009BDA60[1] = D_009BDA60[2] = -1;
            break;
        }
    } else {
        switch (D_009CB270.b2) {
        case 0:
            D_009BDA60[1] = D_009BDA60[2] = 134;
            break;
        case 1:
            D_009BDA60[1] = D_009BDA60[2] = 126;
            break;
        default:
        case 2:
            D_009BDA60[1] = D_009BDA60[2] = 108;
            break;
        case 3:
            D_009BDA60[1] = D_009BDA60[2] = 90;
            break;
        case 4:
            D_009BDA60[1] = D_009BDA60[2] = 72;
            break;
        case 5:
            D_009BDA60[1] = D_009BDA60[2] = -1;
            break;
        }
    }
    switch (D_009E9780) {
    case 8:
    case 14:
    case 6:
        D_009BDA60[1] = D_009BDA60[2] = -1;
        break;
    case 7:
        if (D_01DFBED0.w58 == -1) {
            D_009BDA60[0] = 99;
            D_009BDA60[1] = D_009BDA60[2] = -1;
        } else {
            D_009BDA60[0] = D_01DFBED0.w58;
            D_009BDA60[1] = D_009BDA60[2] = 90;
        }
        break;
    case 13:
        if (D_0092F35B_2.b0 == 1) {
            D_009BDA60[1] = D_009BDA60[2] = 90;
        } else {
            D_009BDA60[1] = D_009BDA60[2] = 108;
        }
        break;
    }
    if (!D_0092F35B_2.b1 && D_009E9780 != 7 && teams[0].b5 != teams[1].b5) {
        D_009BDA60[1] = D_009BDA60[2] = -1;
    }
    if (scene == 258) {
        D_009BDA60[1] = D_009BDA60[2] = 90;
    }
    func_001738A0();
    func_00152290();
    func_0017E850();
    func_0017DBA0();
    func_0015C2F0();
    D_009BA1F8 = 0;
    func_0012E930();
    for (i = 0; i < 4; i++) {
        p = &teams[i];
        p->b80 &= 247;
        p->b6 = 85;
        p->b44 = 0;
        p->b7 = 0;
        p->b8 = 0;
        p->l12 = 0;
        p->w18 = 0;
        p->b3 = p->b40[0];
        p->t84 = 0;
        p->t88 = 0;
        p->l72 = 0;
        p->l84[0] = 0;
        p->l84[1] = 0;
        p->l84[2] = 0;
        p->l84[3] = 0;
        if (D_009BDB00 & 1 << i) {
            p->l76 += D_009BDA90[i];
        }
        p->l68 = p->l76;
        for (j = 0; j < 3; j++) {
            p->l92[j] = 0;
            p->tasks[j] = 0;
            p->l240[j] = 0;
            p->team[j].b24 = 0;
            p->team[j].b25 = 0;
        }
        for (j = 0; j < 6; j++) {
            p->l128[j] = 0;
            p->l152[j] = 0;
        }
        for (j = 0; j < 16; j++) {
            p->l176[j] = 0;
            p->l208[j] = 0;
        }
        if (p->b10 == 1) {
            side = i;
        }
    }
    D_009BDB00 = 0;
    D_01D4D918 = 0;
    D_009BB830[0] = 0;
    D_009BB830[1] = 0;
    func_00322B60();
    func_00322C00(1, 5, 3.0f, 0.01f);
    func_003231A0(6, 100, 15.0f, 0.01f);
    func_00322C00(256, 300, 2.6f, 0.0001f);
    if (D_009E9780 == 6 || D_009E9780 == 14) {
        D_00415C60 = 0;
        D_00415C58 = 0;
        D_00415C50 = 0;
    } else if (D_009E9780 == 7) {
        D_00415C60 = 0;
        D_00415C58 = D_01DFBED0.b69;
        D_00415C50 = D_01DFBED0.b70;
    } else {
        D_00415C60 = 0;
        D_00415C58 = D_009CB270.b1;
        if (scene == 258) {
            D_00415C58 = 3;
            D_00415C50 = 3;
        } else {
            v = D_003C0770[D_009BDA08][0] * D_009BDA90[side];
            if (v <= D_003C0770[D_009BDA08][1]) {
                v = D_003C0770[D_009BDA08][1];
            }
            D_00415C68 = v;
            lvl = D_003C0730[D_00415C58][D_009BD9F8_2] + v;
            if (lvl < 0) {
                lvl = 0;
            }
            if (lvl > 7) {
                lvl = 7;
            }
            D_00415C50 = lvl;
        }
    }
    D_009BD9B8 = 0;
    D_009BCEC0 = 0;
    D_009B4510 = 0;
    D_009B4508 = 0;
    tk = func_00155B50(func_0017EC90, " ", 36, 0, 0);
    tk = func_00155B50(func_00161570, " ", 36, 0, 0);
    tk = func_00155B50(func_00161AB0, " ", 36, 0, 0);
    tk = func_00155B50(func_0031FF90, " ", 36, 0, 0);
    tk = func_00155B50(func_00161680, " ", 36, 0, 0);
    tk = func_00155B50(func_001618E0, " ", 36, 0, 0);
    tk = func_00155B50(func_0017F2D0, " ", 36, 0, 0);
    tk = func_00155B50(func_0014A930, " ", 38, 0, 0);
    tk = func_00155B50(func_00161BB0, " ", 56, 0, 0);
    tk = func_00155B50(func_001940F0, " ", 56, 0, 0);
    tk = func_00155B50(func_00183C40, " ", 18, 0, 0);
    func_0016A8B0(1, t);
    for (i = 0; i < 4; i++) {
        teams[i].l56[0] = 0;
        teams[i].l56[1] = 0;
        for (j = 0; j < 3; j++) {
            if (teams[i].b10 == 2) {
                if (D_009BD9D8 & 1) {
                    teams[i].team[j].w8 = D_003C0790[D_009BD9F8_2];
                } else {
                    teams[i].team[j].w8 = 112;
                }
            } else {
                teams[i].team[j].w8 = 112;
            }
            if (D_009E9780 == 13 && func_00342EE0(i) > 0) {
                teams[i].team[j].w8 = 56;
            }
            if (D_009E9780 == 7) {
                teams[i].team[j].w8 = D_01DFBED0.w60[i];
            }
            PORT_ONLY(if (teams[i].team[j].w8 > training_life(i)) teams[i].team[j].w8 = training_life(i);)
            teams[i].team[j].w10 = teams[i].team[j].w8;
            teams[i].team[j].w12 = 112;
            teams[i].team[j].w14 = 112;
        }
    }
    func_0012F7F0();
    for (i = 0; i < 2; i++) {
        tk = func_00155B50(func_00184CC0, " ", i + 2, 2, 0);
        sw = tk->work;
        *sw = i;
        tk = func_00155B50(func_00184DA0, "SIDE PAUSE", i + 6, 1, 0);
        bw = tk->work;
        *bw = 256 | (i & 3 | i << 2 & 12);
        tk = func_00155B50(D_00363C40[0], " ", i + 10, 36, 0);
        teams[i].t88 = tk;
        for (j = 0; j < teams[i].b5; j++) {
            if (D_009E9780 == 13) {
                attr = i & 3 | i << 2 & 12 | j << 4 & 48 | 256;
            } else if (teams[i].b10 == 1) {
                attr = i & 3 | i << 2 & 12 | j << 4 & 48 | 256;
            } else {
                attr = i & 3 | i << 2 & 12 | j << 4 & 48 | 512;
            }
            tk = func_00155B50(func_001860F0, " ", i + 14, 1548, 0);
            teams[i].l92[j] = tk;
            tk = func_00155B50(func_00141CF0, " ", i + 19, 1548, 0);
            teams[i].tasks[j] = tk;
            tk = func_00161ED0(tk, attr);
            teams[i].l240[j] = tk;
        }
        teams[i].t84 = teams[i].tasks[teams[i].b3];
    }
    for (i2 = 0; i2 < 2; i2++) {
        if (D_009E9780 == 13) {
            v = func_00342EE0(i2);
            if (v < -1) {
                teams[i2].l56[1] = 224;
            }
            if (v < -3) {
                teams[i2].l56[0] = 336;
            }
        }
        tk = teams[i2].t88;
        f = tk->work;
        func_0017D790(f, i2);
        for (j2 = 0; j2 < teams[i2].b5; j2++) {
            if (D_009E9780 == 13) {
                attr = i2 & 3 | i2 << 2 & 12 | j2 << 4 & 48 | 256;
            } else if (teams[i2].b10 == 1) {
                attr = i2 & 3 | i2 << 2 & 12 | j2 << 4 & 48 | 256;
            } else {
                attr = i2 & 3 | i2 << 2 & 12 | j2 << 4 & 48 | 512;
            }
            ch = teams[i2].team[j2].b1;
            tk = teams[i2].l92[j2];
            f = tk->work;
            f->l220 = attr;
            f->w234 = ch;
            f->w236 = 0;
            f->l1164 = 0;
            f->l1168 = 0;
            f->l1172 = 0;
            f->l1176 = 0;
            f->l1180 = 0;
            tk = teams[i2].tasks[j2];
            f = tk->work;
            func_00189CD0(attr, ch, f);
            func_00160FE0(f, D_00363E60[i2][j2], 672);
            f->b8 = 0;
            f->f4 = func_0012F9C0(f->l220, f->b8);
            f->f144 = 2.0f;
            f->f148 = 2.0f;
            f->l1180 = f->l1180 | 256;
            f->b1188 = func_0018E2E0(f->w234) >> 8;
            func_00189AA0(attr, ch, f, i2, j2);
            f->b140 = 60;
            if (i2 == 0) {
                f->b140 |= 2;
            }
            func_00305010(f->x156, D_003636E8, func_0018DA90(teams[i2].team[j2].b1));
            func_001631A0(tk);
        }
        tk = teams[i2].t84;
        f = tk->work;
        f->b140 &= 3;
        func_0018B7C0(i2);
    }
    if (D_009E9780 == 8) {
        func_0033A790();
        func_0033A8D0();
        func_0033A950();
        D_009BDAD8 = 0;
    }
    if (D_009E9780 == 4 || D_009E9780 == 5) {
        func_0014B030();
    }
    func_00155DA0(func_0030F970, t);
}

/* the same for the rounds after it */
/* the same for the rounds after it */
void func_0030E8D0(TASK *t)
{
    TASK *tk;
    FIGHTER *f;
    unsigned char *bw;
    int side = 0;
    int i;
    int j;
    int i2;
    int j2;
    int attr;
    unsigned short ch;
    short *sw;
    unsigned char w;
    PLAYER *p;
    int lvl;
    unsigned char m;
    int v;

    D_01DC0398 = 0;
    func_00155A10();
    func_0014D1F0();
    if (D_0092F35A == 3) {
        D_009BD9F8_2++;
        if (D_009BD9F8_2 > 64) {
            D_009BD9F8_2 = 64;
        }
        D_009BDA10_2++;
        if (D_009BDA10_2 > 999) {
            D_009BDA10_2 = 999;
        }
        w = (func_0018A1C0() & 1) != 0;
        if (D_009E9780 == 7) {
            teams[D_009E9720].w20++;
            func_0013B720();
        } else {
            teams[w].w20 = D_009BDA10_2;
            func_0013B460();
            func_0013B5E0();
        }
        func_00154680();
        func_001A0C00();
    }
    if (D_009E9780 == 8) {
        D_01DDE8D0 = 0;
        func_0033ADB0();
        func_0033E170(func_0018A2F0());
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 3; j++) {
                teams[i].team[j].w8 = 112;
            }
        }
    }
    func_00150CC0();
    func_0031F610();
    D_009BDA50 = 3;
    D_009BDA60[0] = 99;
    D_009BDA60[3] = 0;
    D_009BDA60[4] = 0;
    if (D_0092F35B_2.b0 == 1) {
        switch (D_009CB270.b2) {
        case 0:
            D_009BDA60[1] = D_009BDA60[2] = 126;
            break;
        case 1:
            D_009BDA60[1] = D_009BDA60[2] = 108;
            break;
        default:
        case 2:
            D_009BDA60[1] = D_009BDA60[2] = 90;
            break;
        case 3:
            D_009BDA60[1] = D_009BDA60[2] = 72;
            break;
        case 4:
            D_009BDA60[1] = D_009BDA60[2] = 54;
            break;
        case 5:
            D_009BDA60[1] = D_009BDA60[2] = -1;
            break;
        }
    } else {
        switch (D_009CB270.b2) {
        case 0:
            D_009BDA60[1] = D_009BDA60[2] = 134;
            break;
        case 1:
            D_009BDA60[1] = D_009BDA60[2] = 126;
            break;
        default:
        case 2:
            D_009BDA60[1] = D_009BDA60[2] = 108;
            break;
        case 3:
            D_009BDA60[1] = D_009BDA60[2] = 90;
            break;
        case 4:
            D_009BDA60[1] = D_009BDA60[2] = 72;
            break;
        case 5:
            D_009BDA60[1] = D_009BDA60[2] = -1;
            break;
        }
    }
    switch (D_009E9780) {
    case 8:
    case 14:
    case 6:
        D_009BDA60[1] = D_009BDA60[2] = -1;
        break;
    case 7:
        if (D_01DFBED0.w58 == -1) {
            D_009BDA60[0] = 99;
            D_009BDA60[1] = D_009BDA60[2] = -1;
        } else {
            D_009BDA60[0] = D_01DFBED0.w58;
            D_009BDA60[1] = D_009BDA60[2] = 90;
        }
        break;
    case 13:
        if (D_0092F35B_2.b0 == 1) {
            D_009BDA60[1] = D_009BDA60[2] = 90;
        } else {
            D_009BDA60[1] = D_009BDA60[2] = 108;
        }
        break;
    }
    if (D_009BDA00 == -1 && D_009BDA60[1] >= 0) {
        D_009BDA60[0] = 50;
    }
    if (!D_0092F35B_2.b1 && D_009E9780 != 7 && teams[0].b5 != teams[1].b5) {
        D_009BDA60[1] = D_009BDA60[2] = -1;
    }
    func_001738A0();
    func_00152290();
    func_0017E850();
    func_0017DBA0();
    func_0015C2F0();
    D_009BA1F8 = 0;
    func_0012E930();
    for (j = 0; j < 4; j++) {
        p = &teams[j];
        p->b80 &= 247;
        p->b6 = 85;
        p->b7 = 0;
        p->b8 = 0;
        p->l12 = 0;
        p->w18 = 0;
        if (D_0092F35A == 2) {
            m = p->b40[0];
            if (D_009BDA00 != -1) {
                if (p->team[m].w8 >= 0) {
                    p->team[m].w8 += 28;
                    if (p->team[m].w8 > 112) {
                        p->team[m].w8 = 112;
                    }
                } else {
                    p->b40[0] = p->b40[1];
                    p->b40[1] = p->b40[2];
                    p->b40[2] = m;
                    m = p->b40[0];
                }
            } else {
                m = p->b40[0];
                p->team[m].w8 = 56;
            }
        } else if (D_0092F35A == 1) {
            m = p->b40[0];
            if (D_009BDA00 != -1) {
                p->team[m].w8 = 112;
            } else {
                p->team[m].w8 = 56;
            }
        } else if (D_0092F35A == 3) {
            m = p->b40[0];
            if (sides_in_play & 1 << j) {
                switch (p->b43) {
                case 0:
                    p->team[m].w8 += 14;
                    break;
                case 1:
                    p->team[m].w8 += 28;
                    break;
                case 2:
                    p->team[m].w8 += 56;
                    break;
                case 3:
                    p->team[m].w8 += 74;
                    break;
                }
                if (p->team[m].w8 > 112) {
                    p->team[m].w8 = 112;
                }
            } else {
                p->team[m].w8 = 112;
            }
        } else {
            m = p->b40[0];
        }
        p->b3 = m;
        p->t84 = 0;
        p->t88 = 0;
        for (i = 0; i < 3; i++) {
            p->l92[i] = 0;
            p->tasks[i] = 0;
            p->l240[i] = 0;
            p->team[i].b24 = 0;
            p->team[i].b25 = 0;
        }
        for (i = 0; i < 6; i++) {
            p->l128[i] = 0;
            p->l152[i] = 0;
        }
        for (i = 0; i < 16; i++) {
            p->l176[i] = 0;
            p->l208[i] = 0;
        }
        if (p->b10 == 1) {
            side = j;
        }
    }
    func_001A0C00();
    D_009BDB00 = 0;
    D_01D4D918 = 0;
    D_009BB830[0] = 0;
    D_009BB830[1] = 0;
    func_00322B60();
    func_00322C00(1, 5, 3.0f, 0.01f);
    func_00322C00(6, 100, 15.0f, 0.01f);
    func_00322C00(256, 300, 2.6f, 0.0001f);
    if (D_009E9780 == 6 || D_009E9780 == 14) {
        D_00415C60 = 0;
        if (D_009BD9F8_2 >= 64) {
            D_00415C58 = 7;
            D_00415C50 = 7;
        } else {
            D_00415C58 = D_009BD9F8_2 / 8;
            D_00415C50 = D_009BD9F8_2 % 8;
        }
    } else if (D_009E9780 == 7) {
        D_00415C60 = 0;
        D_00415C58 = D_01DFBED0.b69;
        D_00415C50 = D_01DFBED0.b70;
    } else {
        D_00415C60 = 0;
        D_00415C58 = D_009CB270.b1;
        if (scene == 258) {
            D_00415C50 = 3;
        } else {
            v = D_003C0770[D_009BDA08][0] * D_009BDA90[side];
            if (v <= D_003C0770[D_009BDA08][1]) {
                v = D_003C0770[D_009BDA08][1];
            }
            D_00415C68 = v;
            lvl = D_003C0730[D_00415C58][D_009BD9F8_2] + v;
            if (lvl < 0) {
                lvl = 0;
            }
            if (lvl > 7) {
                lvl = 7;
            }
            D_00415C50 = lvl;
        }
    }
    D_009BD9B8 = 0;
    D_009BCEC0 = 0;
    D_009B4510 = 0;
    D_009B4508 = 0;
    tk = func_00155B50(func_0017EC90, " ", 36, 0, 0);
    tk = func_00155B50(func_00161570, " ", 36, 0, 0);
    tk = func_00155B50(func_00161AB0, " ", 36, 0, 0);
    tk = func_00155B50(func_0031FF90, " ", 36, 0, 0);
    tk = func_00155B50(func_00161680, " ", 36, 0, 0);
    tk = func_00155B50(func_001618E0, " ", 36, 0, 0);
    tk = func_00155B50(func_0017F2D0, " ", 36, 0, 0);
    tk = func_00155B50(func_0014A930, " ", 38, 0, 0);
    tk = func_00155B50(func_00161BB0, " ", 56, 0, 0);
    tk = func_00155B50(func_001940F0, " ", 56, 0, 0);
    tk = func_00155B50(func_00183C40, " ", 18, 0, 0);
    func_0016A8B0(1, t);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            teams[i].team[j].w10 = teams[i].team[j].w8;
            teams[i].team[j].w12 = 112;
            teams[i].team[j].w14 = 112;
        }
    }
    func_0012F7F0();
    for (j = 0; j < 2; j++) {
        tk = func_00155B50(func_00184CC0, " ", j + 2, 2, 0);
        sw = tk->work;
        *sw = j;
        tk = func_00155B50(func_00184DA0, "SIDE PAUSE", j + 6, 1, 0);
        bw = tk->work;
        *bw = 256 | (j & 3 | j << 2 & 12);
        tk = func_00155B50(D_00363C40[0], " ", j + 10, 36, 0);
        teams[j].t88 = tk;
        for (i = 0; i < teams[j].b5; i++) {
            if (D_009E9780 == 13) {
                attr = j & 3 | j << 2 & 12 | i << 4 & 48 | 256;
            } else if (teams[j].b10 == 1) {
                attr = j & 3 | j << 2 & 12 | i << 4 & 48 | 256;
            } else {
                attr = j & 3 | j << 2 & 12 | i << 4 & 48 | 512;
            }
            tk = func_00155B50(func_001860F0, " ", j + 14, 1548, 0);
            teams[j].l92[i] = tk;
            tk = func_00155B50(func_00141CF0, " ", j + 19, 1548, 0);
            teams[j].tasks[i] = tk;
            tk = func_00161ED0(tk, attr);
            teams[j].l240[i] = tk;
        }
        teams[j].t84 = teams[j].tasks[teams[j].b3];
    }
    for (i2 = 0; i2 < 2; i2++) {
        tk = teams[i2].t88;
        f = tk->work;
        func_0017D790(f, i2);
        for (j2 = 0; j2 < teams[i2].b5; j2++) {
            if (D_009E9780 == 13) {
                attr = i2 & 3 | i2 << 2 & 12 | j2 << 4 & 48 | 256;
            } else if (teams[i2].b10 == 1) {
                attr = i2 & 3 | i2 << 2 & 12 | j2 << 4 & 48 | 256;
            } else {
                attr = i2 & 3 | i2 << 2 & 12 | j2 << 4 & 48 | 512;
            }
            ch = teams[i2].team[j2].b1;
            tk = teams[i2].l92[j2];
            f = tk->work;
            f->l220 = attr;
            f->w234 = ch;
            f->w236 = 0;
            f->l1164 = 0;
            f->l1168 = 0;
            f->l1172 = 0;
            f->l1176 = 0;
            f->l1180 = 0;
            tk = teams[i2].tasks[j2];
            f = tk->work;
            func_00189CD0(attr, ch, f);
            func_00160FE0(f, D_00363E60[i2][j2], 672);
            f->b8 = 0;
            f->f4 = func_0012F9C0(f->l220, f->b8);
            f->f144 = 2.0f;
            f->f148 = 2.0f;
            f->l1180 = f->l1180 | 256;
            f->b1188 = func_0018E2E0(f->w234) >> 8;
            func_00189AA0(attr, ch, f, i2, j2);
            f->b140 = 60;
            if (i2 == 0) {
                f->b140 |= 2;
            }
            func_00305010(f->x156, D_003636E8, func_0018DA90(teams[i2].team[j2].b1));
            func_001631A0(tk);
        }
        tk = teams[i2].t84;
        f = tk->work;
        f->b140 &= 3;
        func_0018B7C0(i2);
    }
    if (D_009E9780 == 8) {
        func_0033A790();
        func_0033A8D0();
        func_0033A950();
        D_009BDAD8 = 0;
    }
    if (D_009E9780 == 4 || D_009E9780 == 5) {
        func_0014B030();
    }
    func_00155DA0(func_0030F970, t);
}

/* the first frame of a round: clears the shadows' and lights' points and makes the HUD */
void func_0030F970(TASK *t)
{
    TASK *tk;
    int u36;
    char *rw;
    BAR *w;
    char *hw;
    STOCK *gw;
    int *pw;
    int *iw;
    int i;
    int j;
    int k;

    func_0012F960();
    if (D_01D4D918 & 2) {
        for (i = 0; i < 4; i++) {
            D_009BC8A0[i].x = 0.0f;
            D_009BC8A0[i].y = 0.0f;
            D_009BC8A0[i].z = 0.0f;
        }
        D_009BC8DC = 0;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                D_009BC8E0[i].v[j].x = 0.0f;
                D_009BC8E0[i].v[j].y = 0.0f;
                D_009BC8E0[i].v[j].z = 0.0f;
            }
            D_009BC8E0[i].w48 = 0;
            D_009BC8E0[i].w50 = 0;
            D_009BC8E0[i].b52 = 0;
            for (j = 0; j < 3; j++) {
                for (k = 0; k < 4; k++) {
                    D_009BCBC0[i][j].v[k].x = 0.0f;
                    D_009BCBC0[i][j].v[k].y = 0.0f;
                    D_009BCBC0[i][j].v[k].z = 0.0f;
                }
                D_009BCBC0[i][j].w48 = 0;
            }
            for (j = 0; j < 2; j++) {
                for (k = 0; k < 4; k++) {
                    D_009BC9C0[i][j].v[k].x = 0.0f;
                    D_009BC9C0[i][j].v[k].y = 0.0f;
                    D_009BC9C0[i][j].v[k].z = 0.0f;
                }
                D_009BC9C0[i][j].w48 = 0;
            }
        }
        tk = func_00155B50(func_00190F30, "TIMER", 66, 188, 0);
        w = tk->work;
        w->l8 = 0;
        w->w20 = 256;
        w->w22 = -128;
        w->f24 = 14.0f;
        w->l12 = -1;
        w->b184 = 0;
        w->b186 = 0;
        tk = func_00155B50(func_001902F0, "HPBAR", 57, 188, 0);
        w = tk->work;
        w->l8 = 0;
        w->w20 = -296;
        w->w22 = 16;
        w->f24 = 14.95f;
        w->l12 = -1;
        w->b184 = 0;
        tk = func_00155B50(func_00190C80, "POWBAR", 66, 4, 0);
        pw = tk->work;
        *pw = 0;
        tk = func_00155B50(func_001902F0, "HPBAR", 57, 188, 0);
        w = tk->work;
        w->l8 = 1;
        w->w20 = 640;
        w->w22 = 16;
        w->f24 = 14.95f;
        w->l12 = -1;
        w->b184 = 0;
        tk = func_00155B50(func_00190C80, "POWBAR", 66, 4, 0);
        pw = tk->work;
        *pw = 1;
        tk = func_00155B50(func_001905B0, "POWBAR", 57, 20, 0);
        gw = tk->work;
        gw->b5 = 255;
        gw->b6 = 255;
        gw->b7 = 255;
        gw->b8 = 255;
        gw->l12 = 0;
        gw->b0 = 0;
        gw->l16 = 0;
        gw->b1 = 0;
        gw->b2 = 1;
        gw->b3 = 0;
        tk = func_00155B50(func_001905B0, "POWBAR", 57, 20, 0);
        gw = tk->work;
        gw->b5 = 255;
        gw->b6 = 255;
        gw->b7 = 255;
        gw->b8 = 255;
        gw->l12 = 0;
        gw->b0 = 1;
        gw->l16 = 0;
        gw->b1 = 0;
        gw->b2 = 1;
        gw->b3 = 0;
        tk = func_00155B50(func_00190D20, "POWBAR", 66, 4, 0);
        pw = tk->work;
        *pw = 0;
        tk = func_00155B50(func_00190D20, "POWBAR", 66, 4, 0);
        pw = tk->work;
        *pw = 1;
        tk = func_00155B50(func_001917C0, "READY", 57, 3, 0);
        rw = tk->work;
        rw[0] = 0;
        rw[1] = 0;
        func_0014D180();
        tk = func_00155B50(func_00192710, "HitCombo", 57, 3, 0);
        hw = tk->work;
        hw[0] = 0;
        hw[1] = 64;
        tk = func_00155B50(func_00192710, "HitCombo", 57, 3, 0);
        hw = tk->work;
        hw[0] = 1;
        hw[1] = 64;
        tk = func_00155B50(func_001918C0, "1P TELOP", 57, 3, 0);
        rw = tk->work;
        rw[0] = 0;
        rw[1] = 0;
        tk = func_00155B50(func_001918C0, "2P TELOP", 57, 3, 0);
        rw = tk->work;
        rw[0] = 1;
        rw[1] = 0;
        tk = func_00155B50(func_00192DA0, "1P INFO", 66, 4, 0);
        iw = tk->work;
        *iw = 0;
        tk = func_00155B50(func_00192DA0, "2P INFO", 66, 4, 0);
        iw = tk->work;
        *iw = 1;
        func_00155DA0(func_0030FF20, t);
    }
    func_0017DB00(t);
    if (D_009B4820 & 1) {
        if (!(D_01D4D918 & 1)) {
            func_00311090(1);
        }
        D_01D4D918 |= 1;
        D_009B4820 |= 2;
    }
}

/* the round being fought: ends it on a KO or when the time runs out */
void func_0030FF20(TASK *t)
{
    short u70;
    unsigned short s;
    int u60[2];
    TASK *tk;
    int u52;
    char *kw;
    int u8[10];
    int a = -1;
    int b = -1;

    func_0033AE30();
    func_003112F0();
    func_0012F960();
    func_0017DB00(t);
    func_003532A0();
    if (D_01D4D918 & 128) {
        D_01D4D918 |= 256;
    } else if (D_01D4D918 & 0x40000) {
        D_01D4D918 |= 0x10000;
        func_0014E3F0(295, 0);
    }
    if (D_01D4D918 & 256) {
        tk = func_00155B50(func_00191DD0, "KO", 57, 3, 0);
        kw = tk->work;
        kw[1] = 0;
    } else if (D_01D4D918 & 0x10000) {
        tk = func_00155B50(func_00191D00, "TimeOver", 57, 3, 0);
        kw = tk->work;
        kw[1] = 0;
    }
    s = scene;
    if (s == 258) {
        if (--D_009BDA38 <= 0) {
            func_001A0CC0();
            func_00155DA0(func_003101B0, t);
            return;
        }
    }
    if (D_01D4D918 & 0x10100) {
        func_001A0CC0();
        D_009BDA50 = 3;
        switch (func_003114D0()) {
        case 0:
            teams[0].b6 = 1;
            teams[1].b6 = 0;
            D_009BDA50 = 0;
            if (D_009E9780 != 8) {
                D_00415D20 = 1;
                func_0014B8A0(teams[0].team[teams[0].b3].b1, 0);
            }
            break;
        case 1:
            teams[0].b6 = 0;
            teams[1].b6 = 1;
            D_009BDA50 = 1;
            if (D_009E9780 != 8) {
                D_00415D20 = 1;
                func_0014B8A0(teams[1].team[teams[1].b3].b1, 1);
            }
            break;
        default:
            teams[0].b6 = 0;
            teams[1].b6 = 0;
            D_009BDA50 = 2;
            break;
        }
        D_009BDA40 = 900;
        func_00155DA0(func_003101B0, t);
        return;
    }
    return;
}

/* after the KO: the winner's pose */
void func_003101B0(TASK *t)
{
    int u16;
    unsigned short s;
    short u12;
    int u4[2];
    FIGHTER *f;

    func_003112F0();
    func_0012F960();
    func_0017DB00(t);
    s = scene;
    if (s == 258) {
        if (--D_009BDA38 <= 0) {
            func_00155DA0(func_003103E0, t);
            return;
        }
    }
    if (D_01D4D918 & 512) {
        if (D_01D4D918 & 0x10000) {
            teams[0].team[teams[0].b3].b24 = 5;
            teams[1].team[teams[1].b3].b24 = 5;
        } else {
            switch (D_009BDA50) {
            case 0:
                teams[0].team[teams[0].b3].b24 = 1;
                f = func_0018A040(1);
                if (f) {
                    f->b140 &= 3;
                    f->b140 |= 60;
                }
                break;
            case 1:
                teams[1].team[teams[1].b3].b24 = 1;
                f = func_0018A040(0);
                if (f) {
                    f->b140 &= 3;
                    f->b140 |= 60;
                }
                break;
            case 2:
            case 3:
            default:
                teams[0].team[teams[0].b3].b24 = 5;
                teams[1].team[teams[1].b3].b24 = 5;
                break;
            }
        }
    }
    D_009BDA40--;
    if (D_01D4D918 & 24 || D_009BDA40 <= 0) {
        D_009BDA40 = 900;
        func_0033BA10();
        func_00155DA0(func_003103E0, t);
    }
}

/* the winner's pose: waits for it to end */
void func_003103E0(TASK *t)
{
    short u6;
    unsigned short s;
    int u0;

    func_0012F960();
    func_0017DB00(t);
    func_003112F0();
    s = scene;
    if (s == 258) {
        if (--D_009BDA38 <= 0) {
            func_0016A8B0(0, t);
            D_009B4820 = 0;
            D_009BDA40 = 300;
            func_00155DA0(func_003106E0, t);
            return;
        }
    }
    D_009BDA40--;
    if (D_01D4D918 & 64 || D_009BDA40 <= 0 || D_009E9780 == 8) {
        if (D_009E9780 == 7 && func_00353F20(t)) {
            return;
        }
        func_0016A8B0(0, t);
        D_009B4820 = 0;
        D_009BDA40 = 300;
        func_00155DA0(func_003106E0, t);
        return;
    }
    return;
}

/* the round is over: counts it for each player */
extern unsigned char D_0092F35A;
extern unsigned char D_0092F35D;
extern short D_009BDA68;
extern signed char D_009BDA00;
extern void func_0031E7F0(int r, int g, int b);
extern void func_0030E8C0(TASK *t);
extern void func_0030E8D0(TASK *t);
extern void func_00310510(PLAYER *p);
extern void func_00310630(int side);
extern void func_00342770(void);
void func_003106E0(TASK *t)
{
    int i;
    int n;
    unsigned char b;

    func_0012F960();
    func_0017DB00(t);
    if (D_009E9780 != 7) {
        func_003112F0();
    }
    D_009BDA40--;
    if (!(D_009B4820 & 1) && D_009BDA40 > 0) {
        return;
    }
    func_0031E7F0(0, 0, 0);
    for (i = 0; i < 4; i++) {
        teams[i].l76 = teams[i].l68;
        if ((sides_in_play & 3) != 3) {
            teams[i].l500 += D_009BDA68;
            teams[i].b498++;
        }
        if (teams[i].b5 != func_0018A520((unsigned char)i)) {
            teams[i].b498 = 0;
        }
    }
    if (D_009E9780 == 8) {
        func_0019B800(-1);
        func_0019B8C0(14, 14, 15.5, 12, D_00403618);
        func_00155DA0(func_0030E8C0, t);
        return;
    }
    n = D_0092F35A;
    if (n) {
        if (n == 2) {
            switch (D_009BDA50) {
            case 0:
                func_00310510(&teams[0]);
                break;
            case 1:
                func_00310510(&teams[1]);
                break;
            }
            for (i = 0; i < 2; i++) {
                if (teams[i].b6 == 0) {
                    teams[i].team[teams[i].b3].w8 = -1;
                }
            }
            n = 0;
            for (i = 0; i < 2; i++) {
                if (func_0018A520((unsigned char)i) == 0) {
                    n += i + 1;
                }
            }
            switch (n) {
            case 0:
            D_009BDA00++;
            func_00155DA0(func_0030E8D0, t);
            return;
            case 1:
            teams[0].b6 = 0;
            teams[1].b6 = 1;
            D_009BDA50 = 1;
            break;
            case 2:
            teams[0].b6 = 1;
            teams[1].b6 = 0;
            D_009BDA50 = 0;
            break;
            case 3:
            if (D_009BDA00 != -1) {
                teams[0].team[teams[0].b3].w8 = 0;
                teams[1].team[teams[1].b3].w8 = 0;
                D_009BDA00 = -1;
            func_00155DA0(func_0030E8D0, t);
            return;
            }
            teams[0].b6 = 0;
            teams[1].b6 = 0;
            D_009BDA50 = 3;
            break;
            }
        } else if (n == 1) {
            switch (D_009BDA50) {
            case 0:
                ((unsigned char *)&teams[0])[0x2C]++;
                func_00310510(&teams[0]);
                break;
            case 1:
                ((unsigned char *)&teams[1])[0x2C]++;
                func_00310510(&teams[1]);
                break;
            case 2:
            case 3:
                ((unsigned char *)&teams[0])[0x2C]++;
                ((unsigned char *)&teams[1])[0x2C]++;
                break;
            }
            n = 0;
            for (i = 0; i < 2; i++) {
                if (((unsigned char *)&teams[i])[0x2C] > D_0092F35D) {
                    n += i + 1;
                }
            }
            if (n == 3) {
                if (((unsigned char *)&teams[0])[0x2C] > ((unsigned char *)&teams[1])[0x2C]) {
                    n = 1;
                }
                if (((unsigned char *)&teams[1])[0x2C] > ((unsigned char *)&teams[0])[0x2C]) {
                    n = 2;
                }
            }
            switch (n) {
            case 0:
            D_009BDA00++;
            func_00155DA0(func_0030E8D0, t);
            return;
            case 1:
            teams[0].b6 = 1;
            teams[1].b6 = 0;
            D_009BDA50 = 0;
            break;
            case 2:
            teams[0].b6 = 0;
            teams[1].b6 = 1;
            D_009BDA50 = 1;
            break;
            case 3:
            if (D_009BDA00 != -1) {
                D_009BDA00 = -1;
            func_00155DA0(func_0030E8D0, t);
            return;
            }
            teams[0].b6 = 0;
            teams[1].b6 = 0;
            D_009BDA50 = 3;
            break;
            }
        } else {
            b = func_0018A1C0();
            switch (D_009BDA50) {
            case 0:
                if (b & 1) {
            teams[0].b6 = 1;
            teams[1].b6 = 0;
            D_009BDA50 = 0;
            break;
                }
                func_00342770();
                func_00310630(1);
            func_00155DA0(func_0030E8D0, t);
            return;
            case 1:
                if (b & 2) {
            teams[0].b6 = 0;
            teams[1].b6 = 1;
            D_009BDA50 = 1;
            break;
                }
                func_00342770();
                func_00310630(0);
            func_00155DA0(func_0030E8D0, t);
            return;
            case 2:
            case 3:
            teams[0].b6 = 0;
            teams[1].b6 = 0;
            D_009BDA50 = 3;
            break;
            }
        }
    }
    b = func_0018A1C0();
    if (b) {
        if (b & 1) {
            if (teams[1].b6) {
                func_00310630(0);
            }
        }
        if (b & 2) {
            if (teams[0].b6) {
                func_00310630(1);
            }
        }
        func_0019D1A0();
    }
    func_0019D250();
    func_00155DA0(func_00310DD0, t);
}

void func_0018F880(void);

void func_003208A0(void);

/* between rounds: frees the round's files and tasks, step by step */
void func_00310DD0(TASK *t)
{
    int i;
    int j;

    D_009BD9D0 = 255;
    njSetBackColor(0, 0, 0);
    switch (D_01D4D910) {
    case 0:
        func_00155940();
        func_00163E00();
        D_01D4D910++;
        break;
    case 1:
        func_00322A70();
        func_0017E940();
        func_0017DBB0();
        func_0015C450();
        func_0018F1F0(48);
        func_0018F420(D_00411D10);
        func_0018F420(D_01D11508);
        D_01D4D910++;
        break;
    case 2:
        func_00311270(&teams[0].team[0], 0);
        func_00311270(&teams[0].team[1], 1);
        func_00311270(&teams[0].team[2], 2);
        func_00311270(&teams[1].team[0], 3);
        func_00311270(&teams[1].team[1], 4);
        func_00311270(&teams[1].team[2], 5);
        func_0032D1D0();
        func_0018F3E0();
        func_0018F1F0(49);
        D_01D4D910++;
        break;
    case 3:
        func_00153870();
        func_00173890();
        njReleaseTexture(D_003D0A18);
        func_0018F5A0();
        func_0018F880();
        func_003208A0();
        for (i = 0; i < 4; i++) {
            teams[i].t84 = 0;
            teams[i].t88 = 0;
            for (j = 0; j < 3; j++) {
                teams[i].l92[j] = 0;
                teams[i].tasks[j] = 0;
                teams[i].l240[j] = 0;
            }
            for (j = 0; j < 6; j++) {
                teams[i].l128[j] = 0;
                teams[i].l152[j] = 0;
            }
            for (j = 0; j < 16; j++) {
                teams[i].l176[j] = 0;
                teams[i].l208[j] = 0;
            }
        }
        D_009BD9D8 = 0;
        D_01D4D910++;
        break;
    case 4:
        func_00155DC0(t);
        break;
    }
    return;
}

/* the music of the stage: on (a) or off for the boss stage */
void func_00311090(int a)
{
    unsigned char b;
    unsigned short m;
    int i;
    int side;

    side = 0;
    m = func_0014CCB0();
    if (!m) {
        if ((sides_in_play & 3) == 3) {
            for (i = 0; i < 4; i++) {
                if (teams[i].b10 == 1) {
                    if (D_009BDAF8_2 & 1 << i) {
                        side = i;
                        break;
                    }
                }
            }
        } else {
            for (i = 0; i < 4; i++) {
                if (teams[i].b10 != 1) {
                    side = i;
                    break;
                }
            }
        }
        b = func_0018A130(side);
        switch (b) {
        case 18:
        case 19:
        case 20:
            b = func_0018B5F0(side);
            break;
        }
        if (b > 20) {
            b = 18;
        }
        m = D_003C07B0[b];
    }
    if (a) {
        if (D_009BDA08 == 7) {
            func_0014CC60();
            func_0014CB80(m & 255 | 1024);
        }
    } else {
        if (D_009BDA08 != 7) {
            func_0014CC60();
            func_0014CB80(m & 255 | 1024);
        }
    }
}

/* the size of a character's .UNI file */
int func_00311250(unsigned short ch)
{
    int r;

    r = D_003C07E0[ch];
    return r;
}

/* frees a member's files */
void func_00311270(MEMBER *m, char n)
{
    int i;
    int u4[5];
    unsigned short ch;
    unsigned char b;
    char u0;

    ch = m->b1;
    func_0018F1F0(ch);
    for (i = 0; i < 2; i++) {
        b = D_00361DF0[ch][i][0];
        if (b != 255) {
            func_0018F1F0(b);
        }
    }
}

/* the stage number on screen, in a game against the CPU */
/* what is being played, on screen in a game against the CPU */
void func_003112F0(void)
{
    float f;
    int n;
    int c;

    if ((sides_in_play & 3) != 3) {
        if (D_009E9780 == 13) {
            func_0019B800(-1);
            func_0019B8C0(15, 28, 15.5, 12, "NEOGEO %02d", func_00342E50() + 1);
        } else if (D_009E9780 == 6 || D_009E9780 == 14) {
        } else if (D_009E9780 == 7) {
            func_0019B800(-1);
            if (D_01DFBED0.b8) {
                f = D_01DFBED0.f4;
                n = 100.0 * f;
                c = n % 100;
                n = f;
                func_0019B8C0(16, 28, 15.5, 12, "%02d'%02d\"%02d", n / 60, n % 60, c);
            } else if (D_01DFBED0.b9) {
                func_0019B8C0(17, 28, 15.5, 12, "%02d/%02d", D_01DFBED0.l36, D_01DFBED0.b9);
            }
        } else if ((sides_in_play & 3) == 1 || (sides_in_play & 3) == 2) {
            func_0019B800(-1);
            func_0019B8C0(16, 28, 15.5, 12, "STAGE %02d", D_009BD9F8_2 + 1);
        }
    }
}

/* who won the round: 0 or 1, or 2 for a draw (members still standing, then the life left) */
extern unsigned char D_0092F35A;
extern unsigned char D_0092F35C;
int func_003114D0(void)
{
    int i;
    int j;
    TASK *tk;
    FIGHTER *f;
    unsigned char cnt[4];
    unsigned char x[4];
    short sum[4];
    short dead[4];
    unsigned char flag[4][3];
    short a;
    short b;

    if (D_0092F35C == 0) {
        if (D_0092F35A == 0) {
            sum[0] = sum[1] = sum[2] = sum[3] = 0;
            dead[0] = dead[1] = dead[2] = dead[3] = 0;
            for (i = 0; i < D_009BDAA0; i++) {
                for (j = 0; j < teams[i].b5; j++) {
                    if (teams[i].team[j].w8 >= 0) {
                        sum[i] += teams[i].team[j].w8;
                    } else {
                        dead[i]++;
                    }
                }
            }
            if (dead[0] == teams[0].b5 && dead[1] == teams[1].b5) {
                return 2;
            }
            if (dead[0] == teams[0].b5) {
                return 1;
            }
            if (dead[1] == teams[1].b5) {
                return 0;
            }
            if (teams[1].b5 > teams[0].b5) {
                if (sum[0] > 0) {
                    return 0;
                }
            }
            if (teams[0].b5 > teams[1].b5) {
                if (sum[1] > 0) {
                    return 1;
                }
            }
            if (sum[0] > sum[1]) {
                return 0;
            }
            if (sum[1] > sum[0]) {
                return 1;
            }
            return 2;
        } else {
i = teams[0].b40[0];
j = teams[1].b40[0];
b = teams[1].team[j].w8;
a = teams[0].team[i].w8;
            if (a > b) {
                return 0;
            }
            if (b > a) {
                return 1;
            }
            return 2;
        }
    }
    if (D_0092F35A) {
i = teams[0].b40[0];
j = teams[1].b40[0];
b = teams[1].team[j].w8;
a = teams[0].team[i].w8;
        if (a < 0 && b < 0) {
            return 2;
        }
        if (a < 0) {
            return 1;
        }
        if (b < 0) {
            return 0;
        }
        if (D_009BD9B8 > 0) {
            return 0;
        }
        if (D_009BD9B8 < 0) {
            return 1;
        }
        return 2;
    }
    for (i = 0; i < D_009BDAA0; i++) {
        for (j = 0; j < 3; j++) {
            flag[i][j] = 0;
        }
        cnt[i] = 0;
        x[i] = 0;
    }
    for (i = 0; i < D_009BDAA0; i++) {
        for (j = 0; j < 3; j++) {
            tk = teams[i].tasks[teams[i].b40[j]];
            if (j < teams[i].b5) {
                if (tk) {
                    f = tk->work;
                    flag[i][j] = f->b1264 & 128;
                    if (flag[i][j]) {
                        if (teams[i].b40[j] == teams[i].b1) {
                            x[i] = flag[i][j];
                        }
                    }
                } else {
                    flag[i][j] = 0;
                }
            } else {
                flag[i][j] = 128;
            }
        }
    }
    for (i = 0; i < D_009BDAA0; i++) {
        for (j = 0; j < 3; j++) {
            if (flag[i][j]) {
                cnt[i]++;
            }
        }
    }
    if (cnt[0] != cnt[1]) {
        if (cnt[0] < cnt[1]) {
            if (cnt[1] >= 3) {
                return 0;
            }
            if (D_009BD9B8 == 0) {
                if (x[0] == x[1]) {
                    return 2;
                }
                if (!x[0]) {
                    return 0;
                }
                return 1;
            }
            if (D_009BD9B8 > 0) {
                return 0;
            }
            if (D_009BD9B8 < 0) {
                return 1;
            }
            return 2;
        } else {
            if (cnt[0] >= 3) {
                return 1;
            }
            if (D_009BD9B8 == 0) {
                if (x[0] == x[1]) {
                    return 2;
                }
                if (!x[0]) {
                    return 0;
                }
                return 1;
            }
            if (D_009BD9B8 > 0) {
                return 0;
            }
            if (D_009BD9B8 < 0) {
                return 1;
            }
            return 2;
        }
    } else {
        if (cnt[0] >= 3) {
            return 2;
        }
        if (D_009BD9B8 == 0) {
            if (x[0] == x[1]) {
                return 2;
            }
            if (!x[0]) {
                return 0;
            }
            return 1;
        }
        if (D_009BD9B8 > 0) {
            return 0;
        }
        if (D_009BD9B8 < 0) {
            return 1;
        }
        return 2;
    }
}
unsigned short D_003C07B0[] = { 5, 17, 1, 4, 11, 2, 25, 0, 12, 6, 3, 8, 9, 8, 7, 7, 24, 23, 0, 0, 0, 0 };
int D_003C07E0[64] = {
    1896866, 1899906, 1510818, 1697570, 1669890, 1390786, 1703426, 1275586, 1432290, 1476738,
    1414434, 1069698, 1836610, 1427650, 1869058, 1301314, 1214754, 1775842, 1795938, 1464418,
    1739682, 1371970, 1437026, 1346242, 1237474, 1188706, 1416514, 1703298, 1712194, 1848770,
    1630274, 1960706, 1090818, 1271330, 1361730, 1346338, 1339490, 1883010, 1739170, 1798946,
    1036002, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
