/* nameentry.c - the screens between games that play a demo (the opening, the endings): each one
 * starts its demo, waits for its end or for a button, and closes it. And writing the name in the
 * tables of the best
 * From kofxi-atomiswave's src/game/nameentry.c, the same game on another board. */
#include "game/kofxi.h"

typedef struct TASK {
    void (*func)(struct TASK *t);
    char unk4[12];
    void *work;                 /* 16 */
} TASK;

/* a member as the tables see him */
typedef struct {
    char b0;
    unsigned char b1;           /* 1: the character */
    char unk2[30];
} MEMBER;

/* a side */
typedef struct {
    char unk0[20];
    unsigned short w20;          /* 20: wins in a row */
    char unk16[46];
    unsigned int l68;            /* 68: the score */
    char unk48[260];
    MEMBER m[7];                 /* 252 */ /* +0x14C here */
    char unk22C[28];
} PLAYER;                       /* 0x248 bytes; a field's name carries its place on the arcade */

/* a place in the table of scores, and in the one of wins */
typedef struct {
    short chr[3];               /* 0: the team */
    char name[4];               /* 6 */
    unsigned int score;        /* 12 */
} RECORD;

typedef struct {
    short chr[3];
    char name[4];
    unsigned short wins;        /* 10 */
} RECORD2;

/* a name being written */
typedef struct {
    unsigned char b0;           /* 0: its step */
    char unk1;
    char name[4];               /* 2: the letters, by number */
    char unk6[20];
    short w26;                  /* 26: which one */
    short w28;                  /* 28: the letter under the cursor: 61 back, 62 end */
    short w30;
    short w32;                  /* 32: frames it stays once it is written */
    short w34;
    short w36;
    char unk38[6];
} ENTRY;

typedef struct {
    int l0;
    int l4;                    /* 4: 1 shown, 2 time over, 4 done, 8 written */
    char unk8[28];
    ENTRY n;                    /* 36 */
} NAMING;

typedef struct {
    short u;
    short v;
    short w;
    short h;
} CELL;

extern PLAYER teams[];
extern RECORD D_0092EE90[10];
extern RECORD2 D_0092ECD0[10];
extern unsigned char D_009BDA58[4];     /* 1 writes his name for the score, 2 for the wins */
extern unsigned char D_009BDB00;
extern unsigned short scene;       /* what the game is showing */
extern unsigned short D_009BDAA8;
extern unsigned char D_009BDAA0;        /* the sides */
extern unsigned int D_009BDA70;        /* the frames */
extern unsigned short D_009BDA88;
extern unsigned char D_009BD9D0;
extern unsigned char D_0092F360;
extern char D_009BB578;                 /* the demo is running */
extern unsigned int D_009BA228;        /* its frames */
extern char D_009BA220;                 /* it is over */
extern char D_009BA218;                 /* it was cut */
extern CELL g_8C12EE44[];
extern CELL g_8C12EF1C[];
extern CELL D_00366230[];
extern char D_009BD538[];               /* the font's texture */

int strcmp(const char *a, const char *b);
void func_001346C0(TASK *t);
void func_00155A10(void);
void func_00155DA0(void (*func)(TASK *t), TASK *t);
void func_00155DC0(TASK *t);
void func_00156340(void (*func)(TASK *t));
void func_001717D0(void);
unsigned short func_00171B30(int port, int kind);
void func_001762F0(void);
void func_001768A0(TASK *t, int n);
int func_00176930(void);
void func_001A0530(int n);
void func_001A0C00(void);
void func_001A0CC0(void);
void func_001A0CF0(void);
void func_001A0D40(void);
void func_0014D1F0(void);
char func_0014E350(void);
void scene_next(TASK *t);
void func_0019B790(void);
void func_0019B800(int col);
void func_0019D740(TASK *t);
void func_0017A5D0(void);
void func_00178450(void);
char func_00178460(void);
void func_001788C0(CELL *c, void *tex, float x, float y, int a, int b, float z, float w, int col,
    int back);
void func_0017A3D0(int alpha);
void func_0017A400(int alpha);

void func_00329670_2(TASK *t);
void task_title(TASK *t);
void func_0017BCA0(TASK *t);
void func_0017B290(TASK *t);
void func_0017B330(TASK *t);
void func_0017BE50(TASK *t);
void func_0017B040(TASK *t);
void func_0017B0E0(TASK *t);
void func_0017BE50_2(TASK *t);
void func_0017B890(TASK *t);
void func_0017B920(TASK *t);
void func_0017B9C0(TASK *t);
void func_0017BD10(TASK *t);
void func_0017BDB0(TASK *t);
void func_0017BE50_3(TASK *t);
void f_8C0EA068(void);
void func_0017B4E0(TASK *t);
void func_0017B580(TASK *t);
void func_0017B650(TASK *t);
void func_0017B6B0(TASK *t);
void func_0017B770(TASK *t);
void func_0017B830(TASK *t);
void func_0017BB20(TASK *t);
void f_8C0EA44C(TASK *t);
void func_0017BAA0(TASK *t);
void func_00329420(TASK *t);
void func_003294C0(TASK *t);
void func_0017BE50_4(TASK *t);
void func_003291D0(TASK *t);
void func_00329270(TASK *t);
void func_0017BE50_5(TASK *t);
void func_00328C70(TASK *t);
void func_00328D00(TASK *t);
void func_00328DA0(TASK *t);
void f_8C0EA9E4(TASK *t);
void func_00329760(TASK *t);
void func_003297D0(TASK *t);
void func_00329670(TASK *t);
void func_00329760_2(TASK *t);
void func_003297D0_2(TASK *t);
void func_0017BF20(TASK *t);
void func_0017BFA0(TASK *t);
void func_0017C040(TASK *t);
void func_0017C0A0(void);
void func_0017C2B0(void);
int func_0017C330(unsigned int score);
int func_0017C410(unsigned short wins);
void func_0017C4C0(unsigned char side);
void func_0017CFF0(unsigned char side);
char func_0017D260(char *name);
void func_0017D2E0(void);

int D_009BB6A0 = 0;                    /* how far each demo has faded */
int D_009BB698 = 0;

/* where each side writes his name */
extern short g_8C131E84[4];
extern short g_8C131E8C[4];

/* the names that are not allowed */
char D_003638A0[20][4] = {
    "69 ", " 69", "6 9", "ASS", "BUM",
    "CUM", "FAC", "FAG", "GAY", "JEW",
    "JIZ", "JAP", "KKK", "SEX", "WOG",
    "XXX", "XX ", " XX", "X X", "   ",
};

/* the letters, and the letter of each character */
extern char g_8C131EE4[64];

/* and where they are in the font's texture */
extern CELL g_8C131FA4[63];

/* the file's variables, in the order they have in RAM (8C36A320-8C36A4B0) */
unsigned short D_009BB690;              /* the frames of the title */
NAMING D_009BB6D0[4];
unsigned char D_009BB828[4];            /* the side's place in each table */
unsigned char D_009BB820[4];
short D_009BB6C0[4];                    /* frames without the stick after a repeat */
short D_009BB6B8[4];                    /* and to the next one */
unsigned short D_009BB6B0[4];           /* the keys */
char D_009BB818;
short g_8C36A486[4];                    /* the time left */

extern unsigned char D_009E9780;       /* the mode */
extern char D_009BB6A8[];

extern char D_009BDAD8;
void func_0032D220(void);
void func_001A4B00(void);
void func_0032C7D0(void);
void func_0014BC30(int n);
void func_0014CC60(void);

extern RECORD D_0092EDF0[10];
extern RECORD D_0092ED50[10];

extern RECORD2 D_0092EC50[10];

void task_title(TASK *t)
{
    if (D_009BA228 > 1450) {
        func_0019B800(-1);
        func_001788C0(D_00366230, D_009BD538, 268.0f, 416.0f, 0, 1, 15.5f, 512.0f, -1, 0);
    }
    if (D_009BB578) {
        D_009BA228++;
    }
    if (D_009BA220) {
        func_00155DA0(func_0017BCA0, t);
        func_001A0CF0();
    }
    return;
}

void func_0017BCA0(TASK *t)
{
    if (func_00178460() == 0) {
        func_0017A5D0();
    }
    if (func_00178460() != 5) {
        return;
    }
    func_00155DC0(t);
    njSetBackColor(0, 0, 0);
    return;
}

void func_0017B290(TASK *t)
{
    func_001717D0();
    func_00155A10();
    func_0014D1F0();
    func_001A0C00();
    njSetBackColor(0, 0, 0);
    func_001A0530(775);
    func_00156340(func_0019D740);
    func_001762F0();
    func_001768A0(t, 5);
    func_00178450();
    func_00155DA0(func_0017B330, t);
    D_009BA228 = 0;
}

void D_0017B3D0(TASK *t);

void func_0017B330(TASK *t)
{
    int skip = 0;

    if (D_009BA228 > 200) {
        skip = func_00176930();
    }
    if (D_009BA220 || skip) {
        D_009BA218 = skip;
        func_00155DA0(D_0017B3D0, t);
        func_001A0CC0();
    }
    if (D_009BB578) {
        D_009BA228++;
    }
}

void func_0017BE50(TASK *t)
{
    if (D_009BA218 != 0 && func_0014E350() == 0) {
        if (D_009BB6A0 < 255) {
            D_009BB6A0 += 2;
        }
        func_0017A3D0(D_009BB6A0);
        return;
    }
    D_009BB6A0 = 0;
    D_009BA218 = 0;
    if (func_00178460() == 0) {
        func_0017A5D0();
    }
    if (func_00178460() != 5) {
        return;
    }
    func_00155DC0(t);
}

void func_0017B040(TASK *t)
{
    func_001717D0();
    func_00155A10();
    func_0014D1F0();
    func_001A0CC0();
    njSetBackColor(0, 0, 0);
    func_001A0530(775);
    func_00156340(func_0019D740);
    func_001762F0();
    func_001768A0(t, 6);
    func_00178450();
    func_00155DA0(func_0017B0E0, t);
    D_009BA220 = 0;
    D_009BA228 = 0;
}

void D_0017B180(TASK *t);

void func_0017B0E0(TASK *t)
{
    int skip = 0;

    if (D_009BA228 > 200) {
        skip = func_00176930();
    }
    if (D_009BA220 || skip) {
        D_009BA218 = skip;
        func_00155DA0(D_0017B180, t);
        func_001A0CC0();
    }
    if (D_009BB578) {
        D_009BA228++;
    }
}

void func_0017B890(TASK *t)
{
    func_001717D0();
    func_00155A10();
    func_0014D1F0();
    func_001A0CC0();
    njSetBackColor(0, 0, 0);
    func_001A0530(775);
    func_001762F0();
    func_001768A0(t, 7);
    func_00178450();
    func_00155DA0(func_0017B920, t);
    D_009BA220 = 0;
    D_009BA228 = 0;
}

void func_0017B920(TASK *t)
{
    int skip = 0;

    if (D_009BA228 > 200) {
        skip = func_00176930();
    }
    if (D_009BA220 || skip) {
        D_009BA218 = skip;
        func_00155DA0(func_0017B9C0, t);
        func_001A0CC0();
    }
    if (D_009BB578) {
        D_009BA228++;
    }
}

void func_0017B9C0(TASK *t)
{
    if (D_009BA218 != 0 && func_0014E350() == 0) {
        if (D_009BB698 < 255) {
            D_009BB698 += 2;
        }
        func_0017A400(D_009BB698);
        return;
    }
    D_009BB698 = 0;
    D_009BA218 = 0;
    if (func_00178460() == 0) {
        func_0017A5D0();
    }
    if (func_00178460() != 5) {
        return;
    }
    func_00155A10();
    func_00155DA0(func_0019D740, t);
}

void func_0017BD10(TASK *t)
{
    func_001717D0();
    func_00155A10();
    func_0014D1F0();
    func_001A0CC0();
    njSetBackColor(0xFFFFFF, 0xFFFFFF, 0xFFFFFF);
    func_001A0530(775);
    func_00156340(func_0019D740);
    func_001762F0();
    func_001768A0(t, 2);
    func_00178450();
    func_00155DA0(func_0017BDB0, t);
    D_009BA220 = 0;
    D_009BA228 = 0;
}

void func_0017BDB0(TASK *t)
{
    int skip = 0;

    if (D_009BA228 > 200) {
        skip = func_00176930();
    }
    if (D_009BA220 || skip) {
        D_009BA218 = skip;
        func_00155DA0(func_0017BE50_3, t);
        func_001A0CC0();
    }
    if (D_009BB578) {
        D_009BA228++;
    }
}

void func_0017B4E0(TASK *t)
{
    func_00155A10();
    func_001717D0();
    njSetBackColor(0, 0, 0);
    func_001A0530(512);
    func_00156340(scene_next);
    func_001A0C00();
    func_001762F0();
    func_001768A0(t, 8);
    func_00178450();
    func_00155DA0(func_0017B580, t);
    D_009BB690 = 0;
    D_009BB578 = 0;
    return;
}

void func_0017B580(TASK *t)
{
    if (D_009BB578) {
        func_0019B800(-1);
        func_001788C0(D_00366230, D_009BD538, 268.0f, 416.0f, 0, 1, 15.5f, 512.0f, -1, 0);
    }
    if (D_009BB690 > 3600 || D_009BA220 == 1) {
        func_00155DA0(func_0017B650, t);
        func_001A0CF0();
    }
    D_009BB690++;
}

void func_0017B650(TASK *t)
{
    if (func_00178460() == 0) {
        func_0017A5D0();
    }
    if (func_00178460() != 5) {
        return;
    }
    func_00155DC0(t);
}

void func_0017B6B0(TASK *t)
{
    func_00155A10();
    func_001717D0();
    func_0032D220();
    func_001A4B00();
    func_0032C7D0();
    njSetBackColor(0, 0, 0);
    D_009E9780 = 0;
    D_009BDAD8 = 0;
    func_001A0530(513);
    func_00156340(scene_next);
    func_001A0C00();
    D_009BB690 = 0;
    func_001762F0();
    func_001768A0(t, 9);
    func_00178450();
    func_00155DA0(func_0017B770, t);
    D_009BB578 = 0;
    return;
}

void func_0017B770(TASK *t)
{
    if (D_009BB578) {
        func_0019B800(-1);
        func_001788C0(D_00366230, D_009BD538, 268.0f, 416.0f, 0, 1, 15.5f, 512.0f, -1, 0);
    }
    if (D_009BB690 > 3600) {
        func_00155DA0(func_0017B830, t);
        func_001A0CF0();
    }
    D_009BB690++;
}

void func_0017B830(TASK *t)
{
    if (func_00178460() == 0) {
        func_0017A5D0();
    }
    if (func_00178460() != 5) {
        return;
    }
    func_00155DC0(t);
}

void func_0017BB20(TASK *t)
{
    func_001717D0();
    func_00155A10();
    func_0014D1F0();
    func_001A0C00();
    njSetBackColor(0, 0, 0);
    func_001A0530(256);
    func_00156340(func_00329670_2);
    func_001762F0();
    func_001768A0(t, 0);
    func_00178450();
    func_00155DA0(task_title, t);
    D_009BA220 = 0;
    D_009BA228 = 0;
    func_0014BC30(0);
}

void func_0017BAA0(TASK *t)
{
    njSetBackColor(0, 0, 0);
    if (func_00178460() == 0) {
        func_0017A5D0();
    }
    if (func_00178460() != 5) {
        return;
    }
    func_00155DC0(t);
}

void func_00329420(TASK *t)
{
    func_001717D0();
    func_00155A10();
    func_0014D1F0();
    func_001A0C00();
    njSetBackColor(0, 0, 0);
    func_001A0530(775);
    func_00156340(func_0019D740);
    func_001762F0();
    func_001768A0(t, 3);
    func_00178450();
    func_00155DA0(func_003294C0, t);
    D_009BA220 = 0;
    D_009BA228 = 0;
}

void D_00329560(TASK *t);

void func_003294C0(TASK *t)
{
    int skip = 0;

    if (D_009BA228 > 200) {
        skip = func_00176930();
    }
    if (D_009BA220 || skip) {
        D_009BA218 = skip;
        func_00155DA0(D_00329560, t);
        func_001A0CC0();
    }
    if (D_009BB578) {
        D_009BA228++;
    }
}

void func_003291D0(TASK *t)
{
    func_001717D0();
    func_00155A10();
    func_0014D1F0();
    func_001A0C00();
    njSetBackColor(0, 0, 0);
    func_001A0530(775);
    func_00156340(func_0019D740);
    func_001762F0();
    func_001768A0(t, 4);
    func_00178450();
    func_00155DA0(func_00329270, t);
    D_009BA220 = 0;
    D_009BA228 = 0;
}

void D_00329310(TASK *t);

void func_00329270(TASK *t)
{
    int skip = 0;

    if (D_009BA228 > 200) {
        skip = func_00176930();
    }
    if (D_009BA220 || skip) {
        D_009BA218 = skip;
        func_00155DA0(D_00329310, t);
        func_001A0CC0();
    }
    if (D_009BB578) {
        D_009BA228++;
    }
}

void func_00328C70(TASK *t)
{
    func_001717D0();
    func_00155A10();
    func_0014D1F0();
    func_001A0CC0();
    njSetBackColor(0, 0, 0);
    func_001A0530(775);
    func_001762F0();
    func_001768A0(t, 12);
    func_00178450();
    func_00155DA0(func_00328D00, t);
    D_009BA220 = 0;
    D_009BA228 = 0;
}

void func_00328D00(TASK *t)
{
    int skip = 0;

    if (D_009BA228 > 200) {
        skip = func_00176930();
    }
    if (D_009BA220 || skip) {
        func_00155DA0(func_00328DA0, t);
        func_001A0CC0();
    }
    if (D_009BB578) {
        D_009BA228++;
    }
}

void func_00328DA0(TASK *t)
{
    if (func_00178460() == 0) {
        func_0017A5D0();
    }
    if (func_00178460() != 5) {
        return;
    }
    func_00155A10();
    func_00155DA0(func_0019D740, t);
}

void func_00329760(TASK *t)
{
    int skip = 0;

    if (D_009BA220 || skip) {
        D_009BA218 = skip;
        func_00155DA0(func_003297D0, t);
        func_001A0CF0();
    }
    if (D_009BB578) {
        D_009BA228++;
    }
}

void func_003297D0(TASK *t)
{
    if (func_00178460() == 0) {
        func_0017A5D0();
    }
    if (func_00178460() != 5) {
        return;
    }
    func_00155DC0(t);
    njSetBackColor(0, 0, 0);
    return;
}

void func_00329670(TASK *t)
{
    func_001717D0();
    func_00155A10();
    func_0014D1F0();
    func_001A0C00();
    njSetBackColor(0, 0, 0);
    func_001A0530(8);
    if (D_009BDAA8 == 0) {
        func_00156340(scene_next);
    } else {
        func_00156340(func_001346C0);
    }
    func_001762F0();
    func_001768A0(t, 14);
    func_00178450();
    if (D_0092F360 == 1) {
        func_00155DA0(func_00329760_2, t);
    } else {
        func_00155DA0(func_003297D0_2, t);
    }
    D_009BA220 = 0;
    D_009BA228 = 0;
}

void func_0017BF20(TASK *t)
{
    int unk0[2];

    func_001A0530(780);
    func_001A0D40();
    func_00155A10();
    func_0014D1F0();
    njSetBackColor(0, 0, 0);
    func_00156340(func_0019D740);
    func_0017C0A0();
    func_00155DA0(func_0017BFA0, t);
}

void func_0017BFA0(TASK *t)
{
    unsigned char i;
    unsigned char n;

    n = 0;
    for (i = 0; i < D_009BDAA0; i++) {
        if (D_009BDA58[i] & 3) {
            n++;
        }
    }
    if (!n) {
        func_001A0CF0();
        func_00155DA0(func_0017C040, t);
    }
}

void func_0017C040(TASK *t)
{
    int unk0;

    D_009BD9D0 = 255;
    func_00155A10();
    func_0014D1F0();
    D_009BDA88 &= 65532;
    func_00155DC0(t);
    return;
}

/* who has made a record, and starts writing his name */
void func_0017C0A0(void)
{
    int i;
    int k;
    int rank;

    D_009BB818 = 0;
    D_009BDA88 &= 3;
    for (i = 0; i < D_009BDAA0; i++) {
        for (k = 0; k < 2; k++) {
            if (D_009BDB00 & (1 << i)) {
                if (D_009BDA88 & (1 << k)) {
                    if (D_009E9780 == 6) {
                        rank = func_0017C410(teams[i].w20);
                        if (rank <= 9) {
                            D_009BDA58[i] |= 2;
                            D_009BB6D0[i].n.b0 = 0;
                            D_009BB6B0[i] = 0;
                            D_009BB6B8[i] = 0;
                            D_009BB6A8[i] = 0;
                            D_009BB6C0[i] = 0;
                        }
                    } else if (k == 0) {
                        rank = func_0017C330(teams[i].l68);
                        if (rank <= 9) {
                            D_009BDA58[i] |= 1;
                            D_009BB6D0[i].n.b0 = 0;
                            D_009BB6B0[i] = 0;
                            D_009BB6B8[i] = 0;
                            D_009BB6A8[i] = 0;
                            D_009BB6C0[i] = 0;
                        }
                    } else {
                        rank = func_0017C410(teams[i].w20);
                        if (rank <= 9) {
                            D_009BDA58[i] |= 2;
                            D_009BB6D0[i].n.b0 = 0;
                            D_009BB6B0[i] = 0;
                            D_009BB6B8[i] = 0;
                            D_009BB6A8[i] = 0;
                            D_009BB6C0[i] = 0;
                        }
                    }
                }
            }
        }
    }
}

void func_0017C2B0(void)
{
    unsigned char i;

    for (i = 0; i < D_009BDAA0; i++) {
        if (D_009BDA58[i] & 3) {
            func_0017C4C0(i);
        }
    }
}

int func_0017C330(unsigned int score)
{
    RECORD *p;
    int i;
    if (D_009E9780 == 13) {
        goto last;
    }
    switch (D_009E9780) {
    case 1:
    case 3:
    case 5:
    case 7:
    last:
        return 10;
    }
    for (i = 0; i <= 9; i++) {
        if (D_009E9780 == 4) {
            p = &D_0092EDF0[i];
        } else if (D_009E9780 == 2) {
            p = &D_0092ED50[i];
        } else {
            p = &D_0092EE90[i];
        }
        if (p->score <= score) {
            return i;
        }
    }
    return 10;
}

int func_0017C410(unsigned short wins)
{
    RECORD2 *p;
    int i;
    if (D_009E9780 == 13) {
        goto last;
    }
    switch (D_009E9780) {
    case 1:
    case 3:
    case 5:
    case 7:
    last:
        return 10;
    }
    for (i = 0; i <= 9; i++) {
        if (D_009E9780 == 6) {
            p = &D_0092EC50[i];
        } else {
            p = &D_0092ECD0[i];
        }
        if (p->wins <= wins) {
            return i;
        }
    }
    return 10;
}

/* a side writing his name: 1 score, 2 wins */
extern short D_00363888[4];
extern short D_00363890[4];
extern char D_003638F0[64];
extern CELL D_00363930[63];
extern CELL D_00366210[];
extern CELL D_00366138[];
extern short D_009BB810[4];             /* the time left */
extern unsigned short D_009BDAB0;
extern unsigned char D_009CB280;
void func_0014E3F0(int id, int n);
/* a side writing his name: 1 score, 2 wins */
void func_0017C4C0(unsigned char side)
{
    NAMING *w;
    ENTRY *n;
    unsigned short keys;
    char name[4];
    char bad;
    unsigned char k;
    unsigned char i;
    short y;

    w = &D_009BB6D0[side];
    n = &w->n;
    if (w->l4 & 2) {
        n->b0 = 32;
        w->l4 &= ~2;
    }
    func_0017D2E0();
    switch (n->b0) {
    case 0:
        func_0017CFF0(side);
        n->b0 = 16;
    case 16:
        n->w34 = side * 320 + 114;
        n->w36 = -4;
        n->name[0] = 0;
        n->name[1] = 60;
        n->name[2] = 60;
        n->name[3] = 60;
        n->w26 = 0;
        n->w28 = 0;
        n->w30 = 30;
        w->l4 = 0;
        D_009BB810[side] = 1200;
        n->b0 = 17;
        break;
    case 17:
        keys = D_009BB6B0[side];
        if (keys & 2) {
            func_0014E3F0(0x125, 0);
            n->w28++;
            if (n->w28 > 62) {
                if (n->w26 <= 2) {
                    n->w28 = 0;
                } else {
                    n->w28 = 61;
                }
            }
        }
        if (keys & 1) {
            func_0014E3F0(0x125, 0);
            n->w28--;
            k = 61;
            if (n->w26 <= 2) {
                k = 0;
            }
            if (n->w28 < k) {
                n->w28 = 62;
            }
        }
        if (keys & 7936) {
            switch (n->w28) {
            case 61:
                func_0014E3F0(0x13E, 0);
                n->name[n->w26] = 60;
                n->w26--;
                if (n->w26 < 0) {
                    n->w26 = 0;
                }
                break;
            case 62:
                func_0014E3F0(0x126, 0);
                n->w28 = 60;
                n->b0 = 32;
                break;
            default:
                func_0014E3F0(0x126, 0);
                n->w26++;
                if (n->w26 >= 3) {
                    n->w28 = 62;
                }
                break;
            }
        }
        break;
    case 32:
        for (i = n->w26; i < 4; i++) {
            n->name[i] = 60;
        }
        for (i = 0; i < 4; i++) {
            if (n->name[i] == 61 || n->name[i] == 62) {
                n->name[i] = 60;
            }
        }
        name[0] = D_003638F0[n->name[0]];
        name[1] = D_003638F0[n->name[1]];
        name[2] = D_003638F0[n->name[2]];
        name[3] = 0;
        bad = func_0017D260(name);
        switch (bad) {
        case 0:
        case 1:
            n->name[0] = 10;
            n->name[1] = 14;
            n->name[2] = 5;
            break;
        case 2:
            break;
        }
        n->b0 = 33;
    case 33:
        if (D_009BDA58[side] & 1) {
            if (D_009E9780 == 4) {
                D_0092EDF0[D_009BB828[side]].name[0] = D_003638F0[n->name[0]];
                D_0092EDF0[D_009BB828[side]].name[1] = D_003638F0[n->name[1]];
                D_0092EDF0[D_009BB828[side]].name[2] = D_003638F0[n->name[2]];
                D_0092EDF0[D_009BB828[side]].name[3] = 0;
            } else if (D_009E9780 == 2) {
                D_0092ED50[D_009BB828[side]].name[0] = D_003638F0[n->name[0]];
                D_0092ED50[D_009BB828[side]].name[1] = D_003638F0[n->name[1]];
                D_0092ED50[D_009BB828[side]].name[2] = D_003638F0[n->name[2]];
                D_0092ED50[D_009BB828[side]].name[3] = 0;
            } else {
                D_0092EE90[D_009BB828[side]].name[0] = D_003638F0[n->name[0]];
                D_0092EE90[D_009BB828[side]].name[1] = D_003638F0[n->name[1]];
                D_0092EE90[D_009BB828[side]].name[2] = D_003638F0[n->name[2]];
                D_0092EE90[D_009BB828[side]].name[3] = 0;
            }
        }
        if (D_009BDA58[side] & 2) {
            if (D_009E9780 == 6) {
                D_0092EC50[D_009BB820[side]].name[0] = D_003638F0[n->name[0]];
                D_0092EC50[D_009BB820[side]].name[1] = D_003638F0[n->name[1]];
                D_0092EC50[D_009BB820[side]].name[2] = D_003638F0[n->name[2]];
                D_0092EC50[D_009BB820[side]].name[3] = 0;
            } else {
                D_0092ECD0[D_009BB820[side]].name[0] = D_003638F0[n->name[0]];
                D_0092ECD0[D_009BB820[side]].name[1] = D_003638F0[n->name[1]];
                D_0092ECD0[D_009BB820[side]].name[2] = D_003638F0[n->name[2]];
                D_0092ECD0[D_009BB820[side]].name[3] = 0;
            }
        }
        w->l4 |= 8;
        w->l4 |= 4;
        n->w32 = 180;
        n->b0 = 48;
        break;
    case 48:
        n->w32--;
        if (n->w32 < 0) {
            D_009BDA58[side] &= 254;
            D_009BDA58[side] |= 4;
            D_009BDA58[side] &= 253;
            D_009BDA58[side] |= 8;
            n->b0 = 32;
            return;
        }
    }
    if (!(w->l4 & 8)) {
        n->name[n->w26] = n->w28;
    }
    y = D_00363890[side];
    y += (short)(D_009CB280 ? 8 : 20);
    if (D_009BDAB0 == 780) {
        y += 16;
    }
    func_001788C0(D_00366210, D_009BD538, (float)D_00363888[side], (float)y, 0, 1, 17.0f, 512.0f, -1, 0);
    func_001788C0(D_00366138, D_009BD538, (float)(D_00363888[side] + 80), (float)y, 0, 1, 17.0f, 512.0f, -1, 0);
    for (k = 0; k < 4; k++) {
        if (k == n->w26) {
            if (w->l4 & 1) {
                y = D_00363890[side] + 6;
                y += (short)(D_009CB280 ? 8 : 20);
                if (D_009BDAB0 == 780) {
                    y += 16;
                }
                func_001788C0(&D_00363930[n->name[k]], D_009BD538, (float)(D_00363888[side] + 96 + (k * 16)), (float)y, 0, 1, 17.0f, 512.0f, -1, 0);
            }
            continue;
        }
        y = D_00363890[side] + 6;
        y += (short)(D_009CB280 ? 8 : 20);
        if (D_009BDAB0 == 780) {
            y += 16;
        }
        func_001788C0(&D_00363930[n->name[k]], D_009BD538, (float)(D_00363888[side] + 96 + (k * 16)), (float)y, 0, 1, 17.0f, 512.0f, -1, 0);
    }
    if (!(w->l4 & 4)) {
        D_009BB810[side]--;
        if (D_009BB810[side] < 0) {
            w->l4 |= 2;
            w->l4 |= 4;
        }
        if (D_009BDA70 % 5 == 0) {
            w->l4 ^= 1;
        }
    } else {
        w->l4 |= 1;
    }
}

/* make room in the tables and put the side in them, still without a name */
extern RECORD D_0092EDF0[];
extern RECORD D_0092ED50[];
extern RECORD2 D_0092EC50[];
void func_0017CFF0(unsigned char side)
{
    RECORD2 *q;
    RECORD2 b;
    int i;
    RECORD *p;
    RECORD a;
    int at;
    int at2;

    for (i = 0; i < 3; i++) {
        a.chr[i] = teams[side].m[i].b1;
        b.chr[i] = teams[side].m[i].b1;
    }
    a.name[0] = 32;
    a.name[1] = 32;
    a.name[2] = 32;
    a.name[3] = 32;
    b.name[0] = 32;
    b.name[1] = 32;
    b.name[2] = 32;
    b.name[3] = 32;
    a.score = teams[side].l68;
    b.wins = teams[side].w20;
    at = D_009BB828[side];
    at2 = D_009BB820[side];
    if (D_009BDA58[side] & 1) {
        if (D_009E9780 == 4) {
            p = D_0092EDF0;
        } else if (D_009E9780 == 2) {
            p = D_0092ED50;
        } else {
            p = D_0092EE90;
        }
        for (i = 9; i > -1; i--) {
            if (i < 9 && i >= 0) {
                (p + 1)[i].chr[0] = p[i].chr[0];
                (p + 1)[i].chr[1] = p[i].chr[1];
                (p + 1)[i].chr[2] = p[i].chr[2];
                (p + 1)[i].name[0] = p[i].name[0];
                (p + 1)[i].name[1] = p[i].name[1];
                (p + 1)[i].name[2] = p[i].name[2];
                (p + 1)[i].name[3] = 0;
                (p + 1)[i].score = p[i].score;
            }
            if (i == at) {
                break;
            }
        }
        p[at].chr[0] = a.chr[0];
        p[at].chr[1] = a.chr[1];
        p[at].chr[2] = a.chr[2];
        p[at].name[0] = a.name[0];
        p[at].name[1] = a.name[1];
        p[at].name[2] = a.name[2];
        p[at].name[3] = a.name[3];
        p[at].score = a.score;
    }
    if (D_009BDA58[side] & 2) {
        if (D_009E9780 == 6) {
            q = D_0092EC50;
        } else {
            q = D_0092ECD0;
        }
        for (i = 9; i > -1; i--) {
            if (i < 9 && i >= 0) {
                (q + 1)[i].chr[0] = q[i].chr[0];
                (q + 1)[i].chr[1] = q[i].chr[1];
                (q + 1)[i].chr[2] = q[i].chr[2];
                (q + 1)[i].name[0] = q[i].name[0];
                (q + 1)[i].name[1] = q[i].name[1];
                (q + 1)[i].name[2] = q[i].name[2];
                (q + 1)[i].name[3] = 0;
                (q + 1)[i].wins = q[i].wins;
            }
            if (i == at2) {
                break;
            }
        }
        q[at2].chr[0] = b.chr[0];
        q[at2].chr[1] = b.chr[1];
        q[at2].chr[2] = b.chr[2];
        q[at2].name[0] = b.name[0];
        q[at2].name[1] = b.name[1];
        q[at2].name[2] = b.name[2];
        q[at2].name[3] = 0;
        q[at2].wins = b.wins;
    }
}

/* whether a name is one of those that are not allowed */
char func_0017D260(char *name)
{
    char bad;
    int r;
    unsigned char i;

    bad = 2;
    for (i = 0; i < 20; i++) {
        r = strcmp(D_003638A0[i], name);
        if (r == 0) {
            bad = 0;
            break;
        }
    }
    return bad;
    return;
}

/* the sticks and buttons, the stick repeating */
extern unsigned short D_00363B28[];
void func_0017D2E0(void)
{
    unsigned short hit;
    unsigned short on;
    unsigned short k;
    unsigned short t;
    unsigned char i;

    for (i = 0; i < D_009BDAA0; i++) {
        on = func_00171B30(i, 1);
        hit = func_00171B30(i, 2);
        D_009BB6B0[i] = 0;
        if (D_009BB6C0[i] > 0) {
            D_009BB6C0[i]--;
        }
        if (D_009BB6C0[i] <= 0) {
            t = hit & 15;
            if (t) {
                D_009BB6B0[i] = t;
                ((unsigned char *)D_009BB6A8)[i] = 0;
                D_009BB6B8[i] = D_00363B28[(((unsigned char *)D_009BB6A8)[i] & 0x30) >> 4];
            }
        }
        k = on;
        if ((unsigned short)(on & 15) & 15) {
            ((unsigned char *)D_009BB6A8)[i]++;
            if (((unsigned char *)D_009BB6A8)[i] > 0x3F) {
                ((unsigned char *)D_009BB6A8)[i] = 0x3F;
            }
        } else {
            ((unsigned char *)D_009BB6A8)[i] = 0;
        }
        if (--D_009BB6B8[i] <= 0) {
            D_009BB6B8[i] = D_00363B28[(((unsigned char *)D_009BB6A8)[i] & 0x30) >> 4];
            D_009BB6B0[i] |= k & 15;
            if ((unsigned short)(on & 15) & 15) {
                D_009BB6C0[i] = 1;
            }
        }
        D_009BB6B0[i] |= hit & 0xF00;
        D_009BB6B0[i] |= on & 0x3000;
    }
}
