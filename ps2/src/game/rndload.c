/* rndload.c - loading a round step by step: the next stage's picture, the fighters' and the
 * stage's files, the effects' palette
 * From kofxi-atomiswave's src/game/rndload.c, the same game on another board. */
#include "game/kofxi.h"

typedef struct TASK {
    int unk[4];
    void *work;                 /* 16 */
} TASK;

/* a member of a team (32 bytes) */
typedef struct {
    char b0;
    unsigned char b1;           /* 1: the character */
    char unk2[2];
    unsigned char b4;           /* 4: the character chosen */
    char unk5[3];
    short w8;                   /* 8: its life */
    short w10;                  /* 10: the life shown */
    short w12;                  /* 12 */
    short w14;                  /* 14 */
    unsigned char b16;          /* 16 */
    char unk17[7];
    char b24;                   /* 24 */
    char b25;                   /* 25 */
    char unk26[6];
} MEMBER;

/* a player's slot (504 bytes) */
typedef struct {
    char unk0[1];
    char b1;                     /* 1: the member on the floor */
    char unk2[1];
    unsigned char b3;            /* 3: the member on the floor */
    char unk4[1];
    unsigned char b5;            /* 5: members in the team */
    char b6;                     /* 6 */
    char b7;                     /* 7: hits in the combo */
    char b8;                     /* 8 */
    char unk9[1];
    unsigned char b10;           /* 10: 1 for a human, 2 for the CPU */
    char unkB[1];
    int l12;                     /* 12 */
    char unk10[2];
    short w18;                   /* 18 */
    char unk14[20];
    char b40[3];                 /* 40: the team order */
    char unk2B[13];
    int l56[2];                  /* 56: the two gauges' totals */
    char unk40[4];
    int l68;                     /* 68 */
    int l72;                     /* 72 */
    int l76;                     /* 76 */
    unsigned char b80;           /* 80 */
    char unk51[19];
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
    char b8;                    /* 8 */
    char unk9[131];
    char b140;                  /* 140 */
    char unk141[3];
    float f144;                 /* 144 */
    float f148;                 /* 148 */
    char unk152[4];
    char x156[64];              /* 156 */
    int l220;                  /* 220 */
    char unk224[10];
    short w234;                 /* 234: the character */
    short w236;                 /* 236 */
    char unk238[4];
    short w242;                 /* 242 */
    char unk244[2];
    char b246;                  /* 246 */
    char unk247[917];
    int l1164[5];              /* 1164 */
    char unk1184[4];
    char b1188;                 /* 1188 */
    char unk1189[75];
    char b1264;                 /* 1264 */
} FIGHTER;

/* the work area of the member change task */
typedef struct {
    int side;                  /* 0 */
    int member;                /* 4 */
    int step;                  /* 8 */
} CHANGE;

typedef struct {
    void *filename;
    unsigned int attr;
    unsigned int texaddr;
} NJS_TEXNAME;

typedef struct {
    NJS_TEXNAME *textures;
    unsigned int nbTexture;
} NJS_TEXLIST;

void func_003208D0(void);
int func_00320900(void);
void func_00150CC0(void);
void func_0031F610(void);
void func_0017E850(void);
void func_0017DBA0(void);
void func_0015C2F0(void);
void func_00322B60(void);
void func_00322C00(int a, int b, float x, float y);
extern PLAYER teams[4];
void func_0018F420(void *p);
void func_0018F460(void);
void njReleaseTexture(void *tl);
void func_0018F5A0(void);
void func_003507B0(void);
extern int D_01DC0390;
short func_0018F4B0(void *p, int a);
extern char *g_8C12F2B4[];
extern char *g_8C12F2B8[];
extern void *D_009BBB70[];
void *func_001983B0(void *p);
void njSetTextureName(NJS_TEXNAME *t, void *addr, int n, unsigned int attr);
extern NJS_TEXLIST D_003D0C60;
extern short D_003D0A20[][2];
extern CLIPDEF D_003D0A30[];
void func_003036D0(void *tl);
int func_003036A0(void);
void func_00197FF0(void);
void func_003221B0(void *p, int a, void *b, void *c, void *d, int e, int f);
unsigned short func_00323860(int a, int b);
void func_00323890(int a, int b, int c);
extern char D_0092F0FE;
void func_00322030(void);
void func_0018D430(void);
void func_00150940(void);
extern char D_009BCED0;
extern char D_009BD9A0;
void func_001A0C00(void);
int func_00153830(void);
int func_0032D0A0(void);
int func_0018D6C0(void);
int func_0012EDD0(void);
int func_0018D640(void);
int func_00320EF0(unsigned char *step);
int njCalcTexture(int a);
int func_00321490(unsigned char ch);
int func_0018E810(unsigned short n);
void syMallocStat(unsigned int *a, unsigned int *b);
unsigned char func_003212A0(MEMBER *m, unsigned char n);
int func_0018DA90(int ch);
void njSetTextureInfo(void *info, void *tex, int attr, int w, int h);
extern char D_009B9DD0[];
extern NJS_TEXNAME D_009B6DD0[1024];
extern NJS_TEXLIST D_003636E8;
void nuLoadTexture(NJS_TEXLIST *tl);
extern int D_003663C0;
int func_0012EC30(MEMBER *m, unsigned char n);
int func_00163100(unsigned short ch, int a);
void func_0018EFC0(int ch, void *tl, void *a, void *b, int size);
extern NJS_TEXLIST D_003D0A18;
void f_8C0BED72(int ch);
int func_00303610(const char *name);
unsigned char func_00189E10(int side);
void func_00311270(MEMBER *m, char n);
unsigned char f_8C06796C(int side);
extern int D_01D4D918;
void func_00189CD0(int attr, short ch, FIGHTER *f);
void func_00160FE0(FIGHTER *f, void *data, int size);
extern void *D_00363E60[][3];
float func_0012F9C0(int attr, char b);
short func_0018E2E0(short ch);
void func_00189AA0(int attr, short ch, FIGHTER *f, int side, int member);
void func_00305010(void *p, void *q, int n);
void func_00155CA0(TASK *t);
unsigned char func_0018A490(void);
unsigned char func_0018A1C0(void);
unsigned char func_0018A2F0(void);
void func_0019EC00(void);
void func_0019ECC0(void);
void func_001A0CF0(void);
void func_00155DC0(TASK *t);
void func_001A0910(void);
void func_00155DA0(void (*func)(TASK *t), TASK *t);
void func_0030D750(TASK *t);
void func_0015DA50_2(TASK *t);
void func_0019EAE0(char a);
void func_0019EB30(char a);
void func_0015DB00(TASK *t);
void func_001709D0(TASK *t);
void func_001A0A20(void);
void func_00328E10(TASK *t);
void func_001A0AD0(void);
void func_0017B040(TASK *t);
void func_0017BF20(TASK *t);
unsigned short func_0019D250(void);
int func_00323B40(int a, int b);

/* the file's variables, in the order they have in RAM (8C35C138-8C3651B0) */
int D_01DC0388;
char D_01DC7010[9216];
char D_01DC0410[27656];
NJS_TEXNAME D_01DC0400[1];
void *D_01DC03F8[1];
unsigned char D_01DC03F0;
unsigned char D_01DC03E8;
unsigned char D_01DC03E0;
unsigned char D_01DC03D8;
MEMBER *D_01DC03C0[6];
unsigned int D_01DC03A0[6];

int func_0014B540(unsigned short ch, unsigned char n, unsigned char k);
int func_0014B730(unsigned short ch, unsigned char n, unsigned char k);
void func_0014B010(void);
int func_0014BD50(int n);
int func_0014BA80(char stage);
extern char D_0092F340;            /* the stage */

extern int D_01DC0380;
void func_001A58D0(void);
int func_001284A8(const char *fmt, ...);

extern short D_01DCF370;
int func_0018F5F0(void);

void *func_0032CF10(char *name, int size);
void func_0032C890(int n, void *p);
void *func_0032C8B0(int n, int i);

void func_003206C0(void)
{
    D_01DC03F0 = 0;
}

/* loads the next stage's picture, a step a frame; 1 once it is in */
int func_003206D0(void)
{
    unsigned int i;
    void *p;

    switch (D_01DC03F0) {
    case 0:
        func_0018F460();
        D_01DC03F0 = 16;
        D_01DC0390 = 0;
    case 16:
        p = func_0032CF10("PACK\\LOAD.GRC", 0x100000);
        func_0032C890(3, p);
        for (i = 0; i <= 0; i++) {
            D_01DC03F8[i] = func_0032C8B0(3, i + 1);
        }
        func_0018F5A0();
        D_01DC03F0 = 32;
        break;
    case 32:
        for (i = 0; i <= 0; i++) {
            D_01DC0400[i].texaddr = (int)D_01DC03F8[i];
        }
        D_01DC03F0 = 33;
    case 33:
        func_003036D0(&D_003D0C60);
        D_01DC03F0 = 34;
        break;
    case 34:
        if (!func_003036A0()) {
            break;
        }
        func_0018F460();
        func_00197FF0();
        D_01DC03F0 = 48;
        break;
    case 48:
        func_003221B0(func_0032C8B0(3, 0), 0, &D_003D0C60, D_003D0A20, D_003D0A30, 0, 384);
        func_0018F460();
        D_01DC03F0 = 64;
        break;
    case 64:
        return 1;
    }
    return 0;
}

extern void *D_00405320[1];

void func_0010F948(void *p);

extern NJS_TEXLIST D_003507E0;

void func_003436E0(void *tl);

/* frees the next stage's picture */
void func_003507B0(void)
{
    unsigned int i;

    for (i = 0; i < 1; i++) {
        func_0010F948(&D_00405320[i]);
    }
    func_003436E0(&D_003507E0);
}

#ifdef NON_MATCHING
/* 0x3208D0, not matching yet */
void func_003208D0(void)
{
    D_01DC03E0 = 0;
}
#endif

/* loads what a round needs, a step a frame; 1 once all is in */
int func_00320900(void)
{
    int u72[64];
    int size[6];
    int i;
    int k;
    int n;
    int tbl[17] = { 5, 6, 7, 8, 9, 10, 11, 12, 13, 16, 17, 18, 19, 20, 21, 22, 23 };

    if (func_00323860(0, 0) != 0xFFFF) {
        func_00323890(tbl[D_0092F340], 1, 0);
    }
    D_01DC0380++;
    switch (D_01DC03E0) {
    case 0:
        func_00322030();
        func_00322B60();
        func_0017E850();
        func_0017DBA0();
        func_0015C2F0();
        func_00197FF0();
        func_0018D430();
        func_00150940();
        func_003206C0();
        D_01DCF370 = 0;
        D_009BCED0 = 0;
        D_01DC03E8 = 0;
        D_009BD9A0 = 0;
        D_01DC0388 = 1;
        D_01DC0380 = 0;
        for (i = 0; i < 2; i++) {
            for (k = 0; k < 3; k++) {
                n = i * 3 + k;
                D_01DC03A0[n] = n;
                D_01DC03C0[n] = &teams[i].team[k];
                size[n] = func_00311250(teams[i].team[k].b1);
            }
        }
        D_01DC03E0++;
        break;
    case 1:
        func_001A0C00();
        if (func_003206D0()) {
            func_00322C00(256, 383, 2.6f, 0.0001f);
            func_00322C00(384, 511, 15.0f, 0.01f);
            func_00323890(1, 1, 0);
            func_00323890(0, 1, 0);
            D_01DC03E0++;
        }
        break;
    case 2:
        if (func_00153830()) {
            D_01DC03E0 = 13;
        }
        break;
    case 3:
        func_00150CC0();
        func_0031F610();
        D_01DC03E0++;
        break;
    case 4:
        if (func_0032D0A0()) {
            D_01DC03E0++;
        }
        break;
    case 5:
        if (func_0018F5F0()) {
            D_01DC03E0++;
        }
        break;
    case 6:
        if (func_0018D6C0()) {
            D_01DC03E0++;
        }
        break;
    case 7:
        if (func_0012EDD0()) {
            D_01DC03E0++;
        }
        break;
    case 8:
        if (func_0018D640()) {
            D_01DC03E0++;
        }
        break;
    case 9:
        if (func_00320EF0(&D_01DC03E8)) {
            D_01DC03E0++;
        }
        break;
    case 10:
        func_00323890(14, 1, 0);
        D_01DC03E0++;
        break;
    case 11:
        if (func_00323B40(14, 0)) {
            D_01DC03E0++;
        }
        break;
    case 12:
        D_01DC0388 = 0;
        func_001A58D0();
        func_001284A8("lodGameLoadDirector %i\n", D_01DC0380);
        return 1;
    case 13:
        if (func_0014BA80(D_0092F340)) {
            D_01DC03E0 = 3;
        }
        break;
    }
    return 0;
}

/* loads the fighters' files and the effects' textures, a step a frame; 1 once all is in */
int func_00320EF0(unsigned char *step)
{
    int i;
    int u28[2];
    int x;
    int u16[2];
    int *p;
    unsigned int a;
    unsigned int b;
    int t;

    switch (*step) {
    case 0:
        t = njCalcTexture(1);
        if (func_00321490(48)) {
            func_0014B010();
            (*step)++;
        }
        t = njCalcTexture(1);
        break;
    case 1:
        if (func_0014BD50(2)) {
            *step = 3;
        }
        break;
    case 2:
        if (func_0014BA80(D_0092F340)) {
            *step = 3;
        }
        break;
    case 3:
        if (func_0018E810(49)) {
            syMallocStat(&a, &b);
            D_01DC0390 = a;
            D_01DC03D8 = 0;
            (*step)++;
        }
        break;
    case 4:
        if (func_003212A0(D_01DC03C0[0], D_01DC03A0[0])) {
            D_01DC03D8 = 0;
            (*step)++;
        }
        break;
    case 5:
        if (func_003212A0(D_01DC03C0[1], D_01DC03A0[1])) {
            D_01DC03D8 = 0;
            (*step)++;
        }
        break;
    case 6:
        if (func_003212A0(D_01DC03C0[2], D_01DC03A0[2])) {
            D_01DC03D8 = 0;
            (*step)++;
        }
        break;
    case 7:
        if (func_003212A0(D_01DC03C0[3], D_01DC03A0[3])) {
            D_01DC03D8 = 0;
            (*step)++;
        }
        break;
    case 8:
        if (func_003212A0(D_01DC03C0[4], D_01DC03A0[4])) {
            D_01DC03D8 = 0;
            (*step)++;
        }
        break;
    case 9:
        if (func_003212A0(D_01DC03C0[5], D_01DC03A0[5])) {
            D_01DC03D8 = 0;
            (*step)++;
        }
        break;
    case 10:
        syMallocStat(&a, &b);
        p = (int *)func_0018DA90(teams[0].team[0].b1);
        x = *p;
        njSetTextureInfo(D_009B9DD0, 0, 1280, 8, 128);
        for (i = 0; i < 1024; i++) {
            njSetTextureName(&D_009B6DD0[i], D_009B9DD0, i + 256, 0x08800000);
        }
        D_003636E8.nbTexture = 1024;
        nuLoadTexture(&D_003636E8);
        *step = 11;
        break;
    case 11:
        if (func_003036A0()) {
            (*step)++;
        } else {
            break;
        }
    case 12:
        return 1;
    case 13:
        break;
    }
    return 0;
}

/* loads a member's files, a step a frame; 1 once they are in */
unsigned char func_003212A0(MEMBER *m, unsigned char n)
{
    long ch;
    if (m->b1 == 255) {
        m->b1 = 0;
    }
    ch = m->b1;
    switch (D_01DC03D8) {
    case 0:
        if (func_0018E810(ch)) {
            D_01DC03D8++;
        }
        break;

    case 1:
        if (((-1) == D_003663C0) && func_0012EC30(m, n)) {
            D_01DC03D8++;
        }
        break;

    case 2:
        if (func_00163100(ch, 0)) {
            D_01DC03D8 += 1;
        }
        break;

    case 3:
        if (func_00163100(ch, 1)) {
            D_01DC03D8++;
        }
        break;

    case 4:
        if (func_0014B540(ch, (unsigned int)n, (unsigned int)m->b16)) {
            D_01DC03D8 = 5;
        }
        break;

    case 5:
        if (func_0014B730(ch, (unsigned int)n, (short)m->b16)) {
            D_01DC03D8 = 0;
            return 1;
        }
        break;
    }

    return 0;
}

/* loads the effects of a character: their textures, then their palette */
int func_00321490(unsigned char ch)
{
    int u;

    switch (D_009BD9A0) {
    case 0:
        if (func_0018E810(ch)) {
            func_0018EFC0(ch, &D_003D0A18, D_01DC7010, D_01DC0410, 16384);
            D_009BD9A0++;
        }
        break;
    case 1:
        func_003036D0(&D_003D0A18);
        D_009BD9A0++;
        break;
    case 2:
        if (D_003663C0 != -1) {
            break;
        }
        D_009BD9A0++;
        break;
    case 3:
        if (func_00303610("PAL\\EFC.PAL")) {
            D_009BD9A0++;
        }
        break;
    case 4:
        D_009BD9A0 = 0;
        return 1;
    default:
        D_009BD9A0 = 0;
        break;
    }
    return 0;
}

/* the data */
NJS_TEXLIST D_003D0A18 = { D_01DC7010, 1 };
short D_003D0A20[][2] = { { 512, 256 }, { 1536, 704 } };
CLIPDEF D_003D0A30[] = {
    { 0, 0, 0, 0, 0, 352, 112 }, { 0, 0, 0, 352, 0, 88, 88 }, { 0, 0, 0, 440, 0, 56, 56 },
    { 0, 0, 0, 0, 112, 176, 80 }, { 0, 0, 0, 176, 112, 144, 72 },
    { 0, 0, 0, 176, 184, 56, 24 }, { 0, 0, 0, 232, 184, 88, 24 },
    { 0, 0, 0, 320, 184, 56, 24 }, { 0, 0, 0, 376, 184, 128, 24 }, { 0, 0, 0, 0, 208, 80, 24 },
    { 0, 0, 0, 80, 208, 136, 24 }, { 0, 0, 0, 216, 208, 120, 24 },
    { 0, 0, 0, 336, 208, 152, 24 }, { 0, 0, 0, 0, 232, 232, 24 },
    { 0, 0, 0, 320, 112, 56, 24 }, { 0, 0, 0, 376, 112, 64, 24 },
    { 0, 0, 0, 440, 112, 72, 24 }, { 0, 0, 0, 320, 136, 64, 24 },
    { 0, 0, 0, 384, 136, 64, 24 }, { 0, 0, 0, 448, 136, 64, 24 },
    { 0, 0, 0, 320, 160, 56, 24 }, { 0, 0, 0, 376, 160, 64, 24 },
    { 0, 0, 0, 440, 160, 40, 24 }, { 0, 0, 1, 0, 0, 1536, 704 }
};
NJS_TEXLIST D_003D0C60 = { D_01DC0400, 1 };
