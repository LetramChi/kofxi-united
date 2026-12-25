/* nameentry.c - the screens between games that play a demo (the opening, the endings): each one
 * starts its demo, waits for its end or for a button, and closes it. And writing the name in the
 * tables of the best
 * @base 8C0E978C */
#include "kofxi.h"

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
    unsigned short w20;         /* 20: wins in a row */
    char unk22[46];
    unsigned long l68;          /* 68: the score */
    char unk72[180];
    MEMBER m[7];                /* 252 */
    char unk476[28];
} PLAYER;

/* a place in the table of scores, and in the one of wins */
typedef struct {
    short chr[3];               /* 0: the team */
    char name[4];               /* 6 */
    unsigned long score;        /* 12 */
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
    long l0;
    long l4;                    /* 4: 1 shown, 2 time over, 4 done, 8 written */
    char unk8[28];
    ENTRY n;                    /* 36 */
} NAMING;

typedef struct {
    short u;
    short v;
    short w;
    short h;
} CELL;

extern PLAYER g_8C27CBA4[];
extern RECORD g_8C189140[10];
extern RECORD2 g_8C1891E0[10];
extern unsigned char g_8C27D384[4];     /* 1 writes his name for the score, 2 for the wins */
extern unsigned char g_8C27CB5E;
extern unsigned short g_8C27CB64;       /* what the game is showing */
extern unsigned short g_8C27CB66;
extern unsigned char g_8C27CB70;        /* the sides */
extern unsigned long g_8C27CB84;        /* the frames */
extern unsigned short g_8C27CA8A;
extern unsigned char g_8C27CAA4;
extern unsigned char g_8C369E15;
extern char g_8C130D71;                 /* the demo is running */
extern unsigned long g_8C217540;        /* its frames */
extern char g_8C217544;                 /* it is over */
extern char g_8C217545;                 /* it was cut */
extern CELL g_8C12EE44[];
extern CELL g_8C12EF1C[];
extern CELL g_8C12EF3C[];
extern char g_8C35BE94[];               /* the font's texture */

int strcmp(const char *a, const char *b);
void f_8C0698A8(TASK *t);
void f_8C079850(void);
void f_8C079B32(void (*func)(TASK *t), TASK *t);
void f_8C079B50(TASK *t);
void f_8C07A118(void (*func)(TASK *t));
void f_8C07A1E4(void);
unsigned short f_8C07A47E(long port, long kind);
void f_8C081530(void);
void f_8C081A74(TASK *t, long n);
long f_8C081AF4(void);
void f_8C0950CC(long n);
void f_8C095750(void);
void f_8C095800(void);
void f_8C095814(void);
void f_8C095854(void);
void f_8C0A0906(void);
char f_8C0A1DAC(void);
void f_8C0A5EC8(TASK *t);
void f_8C0C86E4(void);
void f_8C0C8758(long col);
void f_8C0CDB98(TASK *t);
void f_8C0D6666(void);
void f_8C0D93D0(void);
char f_8C0D93DA(void);
void f_8C0DF798(CELL *c, void *tex, float x, float y, long a, long b, float z, float w, long col,
    long back);
void f_8C0E2360(long alpha);
void f_8C0E2398(long alpha);

void f_8C0E978C(TASK *t);
void f_8C0E9838(TASK *t);
void f_8C0E98EC(TASK *t);
void f_8C0E994C(TASK *t);
void f_8C0E99F0(TASK *t);
void f_8C0E9A6C(TASK *t);
void f_8C0E9B0C(TASK *t);
void f_8C0E9BB8(TASK *t);
void f_8C0E9C34(TASK *t);
void f_8C0E9CD4(TASK *t);
void f_8C0E9D70(TASK *t);
void f_8C0E9DEC(TASK *t);
void f_8C0E9E9C(TASK *t);
void f_8C0E9F4C(TASK *t);
void f_8C0E9FC8(TASK *t);
void f_8C0EA068(void);
void f_8C0EA078(TASK *t);
void f_8C0EA124(TASK *t);
void f_8C0EA1D0(TASK *t);
void f_8C0EA218(TASK *t);
void f_8C0EA2C4(TASK *t);
void f_8C0EA364(TASK *t);
void f_8C0EA3AC(TASK *t);
void f_8C0EA44C(TASK *t);
void f_8C0EA498(TASK *t);
void f_8C0EA4F0(TASK *t);
void f_8C0EA59C(TASK *t);
void f_8C0EA618(TASK *t);
void f_8C0EA6B8(TASK *t);
void f_8C0EA764(TASK *t);
void f_8C0EA7E0(TASK *t);
void f_8C0EA880(TASK *t);
void f_8C0EA91C(TASK *t);
void f_8C0EA98C(TASK *t);
void f_8C0EA9E4(TASK *t);
void f_8C0EAAB8(TASK *t);
void f_8C0EAB1C(TASK *t);
void f_8C0EAB7C(TASK *t);
void f_8C0EAC68(TASK *t);
void f_8C0EACCC(TASK *t);
void f_8C0EAD2C(TASK *t);
void f_8C0EAD9C(TASK *t);
void f_8C0EAE04(TASK *t);
void f_8C0EAE3E(void);
void f_8C0EAFC4(void);
long f_8C0EB008(unsigned long score);
long f_8C0EB054(unsigned short wins);
void f_8C0EB0AC(unsigned char side);
void f_8C0EB842(unsigned char side);
char f_8C0EBD0C(char *name);
void f_8C0EBD6C(void);

long g_8C131E6C = 0;                    /* how far each demo has faded */
long g_8C131E70 = 0;
long g_8C131E74 = 0;
long g_8C131E78 = 0;
long g_8C131E7C = 0;
long g_8C131E80 = 0;

/* where each side writes his name */
short g_8C131E84[4] = { 13, 476, 0, 0 };
short g_8C131E8C[4] = { -4, -4, 0, 0 };

/* the names that are not allowed */
char g_8C131E94[20][4] = {
    "69 ", " 69", "6 9", "ASS", "BUM",
    "CUM", "FAC", "FAG", "GAY", "JEW",
    "JIZ", "JAP", "KKK", "SEX", "WOG",
    "XXX", "XX ", " XX", "X X", "   ",
};

/* the letters, and the letter of each character */
char g_8C131EE4[64] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ1234567890!?\"#$%&'()[]:;,.<>+-*/=_ {}";
unsigned char g_8C131F24[128] = {
    60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60,
    60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60,
    60, 36, 38, 39, 40, 41, 42, 43, 44, 45, 56, 54, 50, 55, 51, 57,
    35, 26, 27, 28, 29, 30, 31, 32, 33, 34, 48, 49, 52, 58, 53, 37,
    60, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14,
    15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 46, 60, 47, 60, 59,
    60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60,
    60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60,
};

/* and where they are in the font's texture */
CELL g_8C131FA4[63] = {
    { 16, 32, 16, 16 }, { 32, 32, 16, 16 }, { 48, 32, 16, 16 }, { 64, 32, 16, 16 },
    { 80, 32, 16, 16 }, { 96, 32, 16, 16 }, { 112, 32, 16, 16 }, { 128, 32, 16, 16 },
    { 144, 32, 16, 16 }, { 160, 32, 16, 16 }, { 176, 32, 16, 16 }, { 192, 32, 16, 16 },
    { 208, 32, 16, 16 }, { 224, 32, 16, 16 }, { 240, 32, 16, 16 }, { 0, 48, 16, 16 },
    { 16, 48, 16, 16 }, { 32, 48, 16, 16 }, { 48, 48, 16, 16 }, { 64, 48, 16, 16 },
    { 80, 48, 16, 16 }, { 96, 48, 16, 16 }, { 112, 48, 16, 16 }, { 128, 48, 16, 16 },
    { 144, 48, 16, 16 }, { 160, 48, 16, 16 }, { 16, 16, 16, 16 }, { 32, 16, 16, 16 },
    { 48, 16, 16, 16 }, { 64, 16, 16, 16 }, { 80, 16, 16, 16 }, { 96, 16, 16, 16 },
    { 112, 16, 16, 16 }, { 128, 16, 16, 16 }, { 144, 16, 16, 16 }, { 0, 16, 16, 16 },
    { 16, 0, 16, 16 }, { 240, 16, 16, 16 }, { 32, 0, 16, 16 }, { 48, 0, 16, 16 },
    { 64, 0, 16, 16 }, { 80, 0, 16, 16 }, { 96, 0, 16, 16 }, { 112, 0, 16, 16 },
    { 128, 0, 16, 16 }, { 144, 0, 16, 16 }, { 176, 48, 16, 16 }, { 208, 48, 16, 16 },
    { 160, 16, 16, 16 }, { 176, 16, 16, 16 }, { 192, 0, 16, 16 }, { 224, 0, 16, 16 },
    { 192, 16, 16, 16 }, { 224, 16, 16, 16 }, { 176, 0, 16, 16 }, { 208, 0, 16, 16 },
    { 160, 0, 16, 16 }, { 240, 0, 16, 16 }, { 208, 16, 16, 16 }, { 240, 48, 16, 16 },
    { 0, 32, 16, 16 }, { 16, 64, 16, 16 }, { 32, 64, 16, 16 },
};

/* the file's variables, in the order they have in RAM (8C36A320-8C36A4B0) */
unsigned short g_8C36A320;              /* the frames of the title */
NAMING g_8C36A324[4];
unsigned char g_8C36A464[4];            /* the side's place in each table */
unsigned char g_8C36A468[4];
short g_8C36A46C[4];                    /* frames without the stick after a repeat */
short g_8C36A474[4];                    /* and to the next one */
unsigned short g_8C36A47C[4];           /* the keys */
unsigned char g_8C36A484[1];            /* nothing refers to it */
char g_8C36A485;
short g_8C36A486[4];                    /* the time left */
unsigned char g_8C36A48E[34];           /* nothing refers to it */

void f_8C0E978C(TASK *t)
{
    f_8C07A1E4();
    f_8C079850();
    f_8C0A0906();
    f_8C095750();
    njSetBackColor(0, 0, 0);
    f_8C0950CC(256);
    f_8C07A118(f_8C0EAB7C);
    f_8C081530();
    f_8C081A74(t, 0);
    f_8C0D93D0();
    f_8C079B32(f_8C0E9838, t);
    g_8C217544 = 0;
    g_8C217540 = 0;
}

void f_8C0E9838(TASK *t)
{
    if (g_8C217540 > 1450) {
        f_8C0C8758(-1);
        f_8C0DF798(g_8C12EF3C, g_8C35BE94, 268.0f, 416.0f, 0, 1, 15.5f, 512.0f, -1, 0);
    }
    if (g_8C130D71) {
        g_8C217540++;
    }
    if (g_8C217544) {
        f_8C079B32(f_8C0E98EC, t);
        f_8C095814();
    }
    return;
}

void f_8C0E98EC(TASK *t)
{
    if (f_8C0D93DA() == 0) {
        f_8C0D6666();
    }
    if (f_8C0D93DA() != 5) {
        return;
    }
    f_8C079B50(t);
    njSetBackColor(0, 0, 0);
    return;
}

void f_8C0E994C(TASK *t)
{
    f_8C07A1E4();
    f_8C079850();
    f_8C0A0906();
    f_8C095750();
    njSetBackColor(0, 0, 0);
    f_8C0950CC(775);
    f_8C07A118(f_8C0CDB98);
    f_8C081530();
    f_8C081A74(t, 5);
    f_8C0D93D0();
    f_8C079B32(f_8C0E99F0, t);
    g_8C217540 = 0;
}

void f_8C0E99F0(TASK *t)
{
    long skip = 0;

    if (g_8C217540 > 200) {
        skip = f_8C081AF4();
    }
    if (g_8C217544 || skip) {
        g_8C217545 = skip;
        f_8C079B32(f_8C0E9A6C, t);
        f_8C095800();
    }
    if (g_8C130D71) {
        g_8C217540++;
    }
}

void f_8C0E9A6C(TASK *t)
{
    if (g_8C217545 != 0 && f_8C0A1DAC() == 0) {
        if (g_8C131E6C < 255) {
            g_8C131E6C += 2;
        }
        f_8C0E2398(g_8C131E6C);
        return;
    }
    g_8C131E6C = 0;
    g_8C217545 = 0;
    if (f_8C0D93DA() == 0) {
        f_8C0D6666();
    }
    if (f_8C0D93DA() != 5) {
        return;
    }
    f_8C079B50(t);
}

void f_8C0E9B0C(TASK *t)
{
    f_8C07A1E4();
    f_8C079850();
    f_8C0A0906();
    f_8C095800();
    njSetBackColor(0, 0, 0);
    f_8C0950CC(775);
    f_8C07A118(f_8C0CDB98);
    f_8C081530();
    f_8C081A74(t, 6);
    f_8C0D93D0();
    f_8C079B32(f_8C0E9BB8, t);
    g_8C217544 = 0;
    g_8C217540 = 0;
}

void f_8C0E9BB8(TASK *t)
{
    long skip = 0;

    if (g_8C217540 > 200) {
        skip = f_8C081AF4();
    }
    if (g_8C217544 || skip) {
        g_8C217545 = skip;
        f_8C079B32(f_8C0E9C34, t);
        f_8C095800();
    }
    if (g_8C130D71) {
        g_8C217540++;
    }
}

void f_8C0E9C34(TASK *t)
{
    if (g_8C217545 != 0 && f_8C0A1DAC() == 0) {
        if (g_8C131E70 < 255) {
            g_8C131E70 += 2;
        }
        f_8C0E2398(g_8C131E70);
        return;
    }
    g_8C131E70 = 0;
    g_8C217545 = 0;
    if (f_8C0D93DA() == 0) {
        f_8C0D6666();
    }
    if (f_8C0D93DA() != 5) {
        return;
    }
    f_8C079B50(t);
}

void f_8C0E9CD4(TASK *t)
{
    f_8C07A1E4();
    f_8C079850();
    f_8C0A0906();
    f_8C095800();
    njSetBackColor(0, 0, 0);
    f_8C0950CC(775);
    f_8C081530();
    f_8C081A74(t, 7);
    f_8C0D93D0();
    f_8C079B32(f_8C0E9D70, t);
    g_8C217544 = 0;
    g_8C217540 = 0;
}

void f_8C0E9D70(TASK *t)
{
    long skip = 0;

    if (g_8C217540 > 200) {
        skip = f_8C081AF4();
    }
    if (g_8C217544 || skip) {
        g_8C217545 = skip;
        f_8C079B32(f_8C0E9DEC, t);
        f_8C095800();
    }
    if (g_8C130D71) {
        g_8C217540++;
    }
}

void f_8C0E9DEC(TASK *t)
{
    if (g_8C217545 != 0 && f_8C0A1DAC() == 0) {
        if (g_8C131E74 < 255) {
            g_8C131E74 += 2;
        }
        f_8C0E2398(g_8C131E74);
        return;
    }
    g_8C131E74 = 0;
    g_8C217545 = 0;
    if (f_8C0D93DA() == 0) {
        f_8C0D6666();
    }
    if (f_8C0D93DA() != 5) {
        return;
    }
    f_8C079850();
    f_8C079B32(f_8C0CDB98, t);
}

void f_8C0E9E9C(TASK *t)
{
    f_8C07A1E4();
    f_8C079850();
    f_8C0A0906();
    f_8C095800();
    njSetBackColor(0xFFFFFF, 0xFFFFFF, 0xFFFFFF);
    f_8C0950CC(775);
    f_8C07A118(f_8C0CDB98);
    f_8C081530();
    f_8C081A74(t, 2);
    f_8C0D93D0();
    f_8C079B32(f_8C0E9F4C, t);
    g_8C217544 = 0;
    g_8C217540 = 0;
}

void f_8C0E9F4C(TASK *t)
{
    long skip = 0;

    if (g_8C217540 > 200) {
        skip = f_8C081AF4();
    }
    if (g_8C217544 || skip) {
        g_8C217545 = skip;
        f_8C079B32(f_8C0E9FC8, t);
        f_8C095800();
    }
    if (g_8C130D71) {
        g_8C217540++;
    }
}

void f_8C0E9FC8(TASK *t)
{
    if (g_8C217545 != 0 && f_8C0A1DAC() == 0) {
        if (g_8C131E78 < 255) {
            g_8C131E78 += 2;
        }
        f_8C0E2360(g_8C131E78);
        return;
    }
    g_8C131E78 = 0;
    g_8C217545 = 0;
    if (f_8C0D93DA() == 0) {
        f_8C0D6666();
    }
    if (f_8C0D93DA() != 5) {
        return;
    }
    f_8C079B50(t);
}

void f_8C0EA068(void)
{
    g_8C36A320 = 0;
}

void f_8C0EA078(TASK *t)
{
    f_8C079850();
    f_8C07A1E4();
    njSetBackColor(0, 0, 0);
    f_8C0950CC(512);
    f_8C07A118(f_8C0A5EC8);
    f_8C095750();
    f_8C081530();
    f_8C081A74(t, 8);
    f_8C0D93D0();
    f_8C079B32(f_8C0EA124, t);
    g_8C36A320 = 0;
    g_8C130D71 = 0;
    return;
}

void f_8C0EA124(TASK *t)
{
    if (g_8C130D71) {
        f_8C0C8758(-1);
        f_8C0DF798(g_8C12EF3C, g_8C35BE94, 268.0f, 416.0f, 0, 1, 15.5f, 512.0f, -1, 0);
    }
    if (g_8C36A320 > 3600 || g_8C217544 == 1) {
        f_8C079B32(f_8C0EA1D0, t);
        f_8C095814();
    }
    g_8C36A320++;
}

void f_8C0EA1D0(TASK *t)
{
    if (f_8C0D93DA() == 0) {
        f_8C0D6666();
    }
    if (f_8C0D93DA() != 5) {
        return;
    }
    f_8C079B50(t);
}

void f_8C0EA218(TASK *t)
{
    f_8C079850();
    f_8C07A1E4();
    njSetBackColor(0, 0, 0);
    f_8C0950CC(513);
    f_8C07A118(f_8C0A5EC8);
    f_8C095750();
    g_8C36A320 = 0;
    f_8C081530();
    f_8C081A74(t, 9);
    f_8C0D93D0();
    f_8C079B32(f_8C0EA2C4, t);
    g_8C130D71 = 0;
    return;
}

void f_8C0EA2C4(TASK *t)
{
    if (g_8C130D71) {
        f_8C0C8758(-1);
        f_8C0DF798(g_8C12EF3C, g_8C35BE94, 268.0f, 416.0f, 0, 1, 15.5f, 512.0f, -1, 0);
    }
    if (g_8C36A320 > 3600) {
        f_8C079B32(f_8C0EA364, t);
        f_8C095814();
    }
    g_8C36A320++;
}

void f_8C0EA364(TASK *t)
{
    if (f_8C0D93DA() == 0) {
        f_8C0D6666();
    }
    if (f_8C0D93DA() != 5) {
        return;
    }
    f_8C079B50(t);
}

PORT_ONLY(int port_no_logos(void);)      /* the logos, before the opening. They are seen only in the tests, that count frames */
void f_8C0EA3AC(TASK *t)
{
    f_8C079850();
    f_8C07A1E4();
    f_8C0950CC(4);
    f_8C095750();
    f_8C07A118(f_8C0E978C);
#ifdef KOFXI_PORT
    if (port_no_logos()) { f_8C079B50(t); return; }
#endif
    f_8C081530();
    f_8C081A74(t, 11);
    f_8C0D93D0();
    g_8C217544 = 0;
    g_8C217540 = 0;
    njSetBackColor(0, 0, 0);
    f_8C079B32(f_8C0EA44C, t);
}

void f_8C0EA44C(TASK *t)
{
    if (g_8C217544) {
        f_8C079B32(f_8C0EA498, t);
        f_8C095814();
    }
    g_8C217540++;
    return;
}

void f_8C0EA498(TASK *t)
{
    njSetBackColor(0, 0, 0);
    if (f_8C0D93DA() == 0) {
        f_8C0D6666();
    }
    if (f_8C0D93DA() != 5) {
        return;
    }
    f_8C079B50(t);
}

void f_8C0EA4F0(TASK *t)
{
    f_8C07A1E4();
    f_8C079850();
    f_8C0A0906();
    f_8C095750();
    njSetBackColor(0, 0, 0);
    f_8C0950CC(775);
    f_8C07A118(f_8C0CDB98);
    f_8C081530();
    f_8C081A74(t, 3);
    f_8C0D93D0();
    f_8C079B32(f_8C0EA59C, t);
    g_8C217544 = 0;
    g_8C217540 = 0;
}

void f_8C0EA59C(TASK *t)
{
    long skip = 0;

    if (g_8C217540 > 200) {
        skip = f_8C081AF4();
    }
    if (g_8C217544 || skip) {
        g_8C217545 = skip;
        f_8C079B32(f_8C0EA618, t);
        f_8C095800();
    }
    if (g_8C130D71) {
        g_8C217540++;
    }
}

void f_8C0EA618(TASK *t)
{
    if (g_8C217545 != 0 && f_8C0A1DAC() == 0) {
        if (g_8C131E7C < 255) {
            g_8C131E7C += 2;
        }
        f_8C0E2360(g_8C131E7C);
        return;
    }
    g_8C131E7C = 0;
    g_8C217545 = 0;
    if (f_8C0D93DA() == 0) {
        f_8C0D6666();
    }
    if (f_8C0D93DA() != 5) {
        return;
    }
    f_8C079B50(t);
}

void f_8C0EA6B8(TASK *t)
{
    f_8C07A1E4();
    f_8C079850();
    f_8C0A0906();
    f_8C095750();
    njSetBackColor(0, 0, 0);
    f_8C0950CC(775);
    f_8C07A118(f_8C0CDB98);
    f_8C081530();
    f_8C081A74(t, 4);
    f_8C0D93D0();
    f_8C079B32(f_8C0EA764, t);
    g_8C217544 = 0;
    g_8C217540 = 0;
}

void f_8C0EA764(TASK *t)
{
    long skip = 0;

    if (g_8C217540 > 200) {
        skip = f_8C081AF4();
    }
    if (g_8C217544 || skip) {
        g_8C217545 = skip;
        f_8C079B32(f_8C0EA7E0, t);
        f_8C095800();
    }
    if (g_8C130D71) {
        g_8C217540++;
    }
}

void f_8C0EA7E0(TASK *t)
{
    if (g_8C217545 != 0 && f_8C0A1DAC() == 0) {
        if (g_8C131E80 < 255) {
            g_8C131E80 += 2;
        }
        f_8C0E2398(g_8C131E80);
        return;
    }
    g_8C131E80 = 0;
    g_8C217545 = 0;
    if (f_8C0D93DA() == 0) {
        f_8C0D6666();
    }
    if (f_8C0D93DA() != 5) {
        return;
    }
    f_8C079B50(t);
}

void f_8C0EA880(TASK *t)
{
    f_8C07A1E4();
    f_8C079850();
    f_8C0A0906();
    f_8C095800();
    njSetBackColor(0, 0, 0);
    f_8C0950CC(775);
    f_8C081530();
    f_8C081A74(t, 12);
    f_8C0D93D0();
    f_8C079B32(f_8C0EA91C, t);
    g_8C217544 = 0;
    g_8C217540 = 0;
}

void f_8C0EA91C(TASK *t)
{
    long skip = 0;

    if (g_8C217540 > 200) {
        skip = f_8C081AF4();
    }
    if (g_8C217544 || skip) {
        f_8C079B32(f_8C0EA98C, t);
        f_8C095800();
    }
    if (g_8C130D71) {
        g_8C217540++;
    }
}

void f_8C0EA98C(TASK *t)
{
    if (f_8C0D93DA() == 0) {
        f_8C0D6666();
    }
    if (f_8C0D93DA() != 5) {
        return;
    }
    f_8C079850();
    f_8C079B32(f_8C0CDB98, t);
}

PORT_ONLY(int replay_begins(void *task);)
void f_8C0EA9E4(TASK *t)
{
    PORT_ONLY(if (replay_begins(t)) return;)
#ifdef KOFXI_PORT                       /* who plays goes to the opening at once */
    if (port_no_logos()) {
        f_8C0950CC(7);
        f_8C0C86E4();
        f_8C079B32(f_8C0A5EC8, t);      /* also with credits or in free play, that go to the title */
        return;
    }
#endif
    f_8C07A1E4();
    f_8C079850();
    f_8C0A0906();
    f_8C095750();
    njSetBackColor(0, 0, 0);
    f_8C0950CC(7);
    f_8C0C86E4();
    f_8C07A118(f_8C0CDB98);
    f_8C081530();
    f_8C081A74(t, 13);
    f_8C0D93D0();
    if (g_8C369E15 == 0) {
        f_8C079B32(f_8C0EAAB8, t);
    } else {
        f_8C079B32(f_8C0EAB1C, t);
    }
    g_8C217544 = 0;
    g_8C217540 = 0;
}

void f_8C0EAAB8(TASK *t)
{
    long skip = 0;

    if (g_8C217544 || skip) {
        g_8C217545 = skip;
        f_8C079B32(f_8C0EAB1C, t);
        f_8C095814();
    }
    if (g_8C130D71) {
        g_8C217540++;
    }
}

void f_8C0EAB1C(TASK *t)
{
    if (f_8C0D93DA() == 0) {
        f_8C0D6666();
    }
    if (f_8C0D93DA() != 5) {
        return;
    }
    f_8C079B50(t);
    njSetBackColor(0, 0, 0);
    return;
}

void f_8C0EAB7C(TASK *t)
{
    f_8C07A1E4();
    f_8C079850();
    f_8C0A0906();
    f_8C095750();
    njSetBackColor(0, 0, 0);
    f_8C0950CC(8);
    if (g_8C27CB66 == 0) {
        f_8C07A118(f_8C0A5EC8);
    } else {
        f_8C07A118(f_8C0698A8);
    }
    f_8C081530();
    f_8C081A74(t, 14);
    f_8C0D93D0();
    if (g_8C369E15 == 1) {
        f_8C079B32(f_8C0EAC68, t);
    } else {
        f_8C079B32(f_8C0EACCC, t);
    }
    g_8C217544 = 0;
    g_8C217540 = 0;
}

void f_8C0EAC68(TASK *t)
{
    long skip = 0;

    if (g_8C217544 || skip) {
        g_8C217545 = skip;
        f_8C079B32(f_8C0EACCC, t);
        f_8C095814();
    }
    if (g_8C130D71) {
        g_8C217540++;
    }
}

void f_8C0EACCC(TASK *t)
{
    if (f_8C0D93DA() == 0) {
        f_8C0D6666();
    }
    if (f_8C0D93DA() != 5) {
        return;
    }
    f_8C079B50(t);
    njSetBackColor(0, 0, 0);
    return;
}

void f_8C0EAD2C(TASK *t)
{
    long unk0[2];

    f_8C0950CC(780);
    f_8C095854();
    f_8C079850();
    f_8C0A0906();
    njSetBackColor(0, 0, 0);
    f_8C07A118(f_8C0CDB98);
    f_8C0EAE3E();
    f_8C079B32(f_8C0EAD9C, t);
}

void f_8C0EAD9C(TASK *t)
{
    unsigned char i;
    unsigned char n;

    n = 0;
    for (i = 0; i < g_8C27CB70; i++) {
        if (g_8C27D384[i] & 3) {
            n++;
        }
    }
    if (!n) {
        f_8C095814();
        f_8C079B32(f_8C0EAE04, t);
    }
}

void f_8C0EAE04(TASK *t)
{
    long unk0;

    g_8C27CAA4 = 255;
    f_8C079850();
    f_8C0A0906();
    g_8C27CA8A &= 65532;
    f_8C079B50(t);
    return;
}

/* who has made a record, and starts writing his name */
void f_8C0EAE3E(void)
{
    long i;
    long k;
    long rank;

    g_8C36A485 = 0;
    g_8C27CA8A &= 3;
    for (i = 0; i < g_8C27CB70; i++) {
        for (k = 0; k < 2; k++) {
            if ((1 << i) & g_8C27CB5E) {
                if ((1 << k) & g_8C27CA8A) {
                    if (k == 0) {
                        rank = f_8C0EB008(g_8C27CBA4[i].l68);
                        if (rank <= 9) {
                            g_8C27D384[i] |= 1;
                            g_8C36A324[i].n.b0 = 0;
                            g_8C36A47C[i] = 0;
                            g_8C36A474[i] = 0;
                            g_8C36A46C[i] = 0;
                        }
                    } else {
                        rank = f_8C0EB054(g_8C27CBA4[i].w20);
                        if (rank <= 9) {
                            g_8C27D384[i] |= 2;
                            g_8C36A324[i].n.b0 = 0;
                            g_8C36A47C[i] = 0;
                            g_8C36A474[i] = 0;
                            g_8C36A46C[i] = 0;
                        }
                    }
                }
            }
        }
    }
}

void f_8C0EAFC4(void)
{
    unsigned char i;

    for (i = 0; i < g_8C27CB70; i++) {
        if (g_8C27D384[i] & 3) {
            f_8C0EB0AC(i);
        }
    }
}

/* the place of a score among the ten best, 10 when it is not one */
long f_8C0EB008(unsigned long score)
{
    RECORD *p;
    long i;

    for (i = 0; i <= 9; i++) {
        p = &g_8C189140[i];
        if (p->score <= score) {
            return i;
        }
    }
    i = 10;
    return i;
    return;
}

/* the place of a run of wins */
long f_8C0EB054(unsigned short wins)
{
    RECORD2 *p;
    long i;

    for (i = 0; i <= 9; i++) {
        p = &g_8C1891E0[i];
        if (p->wins <= wins) {
            return i;
        }
    }
    i = 10;
    return i;
    return;
}

/* a side writing his name: 1 score, 2 wins */
void f_8C0EB0AC(unsigned char side)
{
    NAMING *w;
    ENTRY *n;
    unsigned short keys;
    char name[4];
    char bad;
    unsigned char k;
    unsigned char i;
    long unk4[4];
    short unk2;
    short y;

    w = &g_8C36A324[side];
    n = &w->n;
    if (w->l4 & 2) {
        n->b0 = 32;
        w->l4 &= ~2;
    }
    f_8C0EBD6C();
    switch (n->b0) {
    case 0:
        f_8C0EB842(side);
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
        g_8C36A486[side] = 1200;
        n->b0 = 17;
        break;
    case 17:
        keys = g_8C36A47C[side];
        if (keys & 2) {
            n->w28++;
            if (n->w28 > 62) {
                if (n->w26 < 3) {
                    n->w28 = 0;
                } else {
                    n->w28 = 61;
                }
            }
        }
        if (keys & 1) {
            n->w28--;
            k = 61;
            if (n->w26 < 3) {
                k = 0;
            }
            if (n->w28 < k) {
                n->w28 = 62;
            }
        }
        if (keys & 7936) {
            switch (n->w28) {
            case 61:
                n->name[n->w26] = 60;
                n->w26--;
                if (n->w26 < 0) {
                    n->w26 = 0;
                }
                break;
            case 62:
                n->w28 = 60;
                n->b0 = 32;
                break;
            default:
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
        name[0] = g_8C131EE4[n->name[0]];
        name[1] = g_8C131EE4[n->name[1]];
        name[2] = g_8C131EE4[n->name[2]];
        name[3] = 0;
        bad = f_8C0EBD0C(name);
        switch (bad) {
        case 1:
        case -1:
            n->name[0] = 10;
            n->name[1] = 14;
            n->name[2] = 5;
            break;
        case 0:
        default:
            break;
        }
        n->b0 = 33;
    case 33:
        if (g_8C27D384[side] & 1) {
            g_8C189140[g_8C36A464[side]].name[0] = g_8C131EE4[n->name[0]];
            g_8C189140[g_8C36A464[side]].name[1] = g_8C131EE4[n->name[1]];
            g_8C189140[g_8C36A464[side]].name[2] = g_8C131EE4[n->name[2]];
            g_8C189140[g_8C36A464[side]].name[3] = 0;
        }
        if (g_8C27D384[side] & 2) {
            g_8C1891E0[g_8C36A468[side]].name[0] = g_8C131EE4[n->name[0]];
            g_8C1891E0[g_8C36A468[side]].name[1] = g_8C131EE4[n->name[1]];
            g_8C1891E0[g_8C36A468[side]].name[2] = g_8C131EE4[n->name[2]];
            g_8C1891E0[g_8C36A468[side]].name[3] = 0;
        }
        w->l4 |= 8;
        w->l4 |= 4;
        n->w32 = 180;
        n->b0 = 48;
        break;
    case 48:
        n->w32--;
        if (n->w32 < 0) {
            g_8C27D384[side] &= 254;
            g_8C27D384[side] |= 4;
            g_8C27D384[side] &= 253;
            g_8C27D384[side] |= 8;
            n->b0 = 32;
            return;
        }
    }
    if (!(w->l4 & 8)) {
        n->name[n->w26] = n->w28;
    }
    y = g_8C131E8C[side];
    if (g_8C27CB64 == 780) {
        y += 16;
    }
    f_8C0DF798(g_8C12EF1C, g_8C35BE94, (float)g_8C131E84[side], (float)y, 0, 1, 17.0f, 512.0f, -1, 0);
    f_8C0DF798(g_8C12EE44, g_8C35BE94, (float)(g_8C131E84[side] + 80), (float)y, 0, 1, 17.0f, 512.0f, -1, 0);
    for (k = 0; k < 4; k++) {
        if (k == n->w26) {
            if (w->l4 & 1) {
                y = g_8C131E8C[side] + 6;
                if (g_8C27CB64 == 780) {
                    y += 16;
                }
                f_8C0DF798(&g_8C131FA4[n->name[k]], g_8C35BE94, (float)(g_8C131E84[side] + (k << 4) + 96), (float)y, 0, 1, 17.0f, 512.0f, -1, 0);
            }
            continue;
        }
        y = g_8C131E8C[side] + 6;
        if (g_8C27CB64 == 780) {
            y += 16;
        }
        f_8C0DF798(&g_8C131FA4[n->name[k]], g_8C35BE94, (float)(g_8C131E84[side] + (k << 4) + 96), (float)y, 0, 1, 17.0f, 512.0f, -1, 0);
    }
    if (!(w->l4 & 4)) {
        g_8C36A486[side]--;
        if (g_8C36A486[side] < 0) {
            w->l4 |= 2;
            w->l4 |= 4;
        }
        if (g_8C27CB84 % 20 == 0) {
            w->l4 ^= 1;
        }
    } else {
        w->l4 |= 1;
    }
}

/* make room in the tables and put the side in them, still without a name */
void f_8C0EB842(unsigned char side)
{
    long i;
    long at;
    long at2;
    RECORD a;
    RECORD2 b;

    for (i = 0; i < 3; i++) {
        a.chr[i] = g_8C27CBA4[side].m[i].b1;
        b.chr[i] = g_8C27CBA4[side].m[i].b1;
    }
    a.name[0] = 32;
    a.name[1] = 32;
    a.name[2] = 32;
    a.name[3] = 32;
    b.name[0] = 32;
    b.name[1] = 32;
    b.name[2] = 32;
    b.name[3] = 32;
    a.score = g_8C27CBA4[side].l68;
    b.wins = g_8C27CBA4[side].w20;
    at = g_8C36A464[side];
    at2 = g_8C36A468[side];
    if (g_8C27D384[side] & 1) {
        for (i = 9; i > -1; i--) {
            if (i < 9 && i >= 0) {
                (g_8C189140 + 1)[i].chr[0] = g_8C189140[i].chr[0];
                (g_8C189140 + 1)[i].chr[1] = g_8C189140[i].chr[1];
                (g_8C189140 + 1)[i].chr[2] = g_8C189140[i].chr[2];
                (g_8C189140 + 1)[i].name[0] = g_8C189140[i].name[0];
                (g_8C189140 + 1)[i].name[1] = g_8C189140[i].name[1];
                (g_8C189140 + 1)[i].name[2] = g_8C189140[i].name[2];
                (g_8C189140 + 1)[i].name[3] = 0;
                (g_8C189140 + 1)[i].score = g_8C189140[i].score;
            }
            if (i == at) {
                break;
            }
        }
        g_8C189140[at].chr[0] = a.chr[0];
        g_8C189140[at].chr[1] = a.chr[1];
        g_8C189140[at].chr[2] = a.chr[2];
        g_8C189140[at].name[0] = a.name[0];
        g_8C189140[at].name[1] = a.name[1];
        g_8C189140[at].name[2] = a.name[2];
        g_8C189140[at].name[3] = a.name[3];
        g_8C189140[at].score = a.score;
    }
    if (g_8C27D384[side] & 2) {
        for (i = 9; i > -1; i--) {
            if (i < 9 && i >= 0) {
                (g_8C1891E0 + 1)[i].chr[0] = g_8C1891E0[i].chr[0];
                (g_8C1891E0 + 1)[i].chr[1] = g_8C1891E0[i].chr[1];
                (g_8C1891E0 + 1)[i].chr[2] = g_8C1891E0[i].chr[2];
                (g_8C1891E0 + 1)[i].name[0] = g_8C1891E0[i].name[0];
                (g_8C1891E0 + 1)[i].name[1] = g_8C1891E0[i].name[1];
                (g_8C1891E0 + 1)[i].name[2] = g_8C1891E0[i].name[2];
                (g_8C1891E0 + 1)[i].name[3] = 0;
                (g_8C1891E0 + 1)[i].wins = g_8C1891E0[i].wins;
            }
            if (i == at2) {
                break;
            }
        }
        g_8C1891E0[at2].chr[0] = b.chr[0];
        g_8C1891E0[at2].chr[1] = b.chr[1];
        g_8C1891E0[at2].chr[2] = b.chr[2];
        g_8C1891E0[at2].name[0] = b.name[0];
        g_8C1891E0[at2].name[1] = b.name[1];
        g_8C1891E0[at2].name[2] = b.name[2];
        g_8C1891E0[at2].name[3] = 0;
        g_8C1891E0[at2].wins = b.wins;
    }
}

/* whether a name is one of those that are not allowed */
char f_8C0EBD0C(char *name)
{
    char bad;
    long r;
    unsigned char i;

    bad = 0;
    for (i = 0; i < 20; i++) {
        r = strcmp(g_8C131E94[i], name);
        if (r == 0) {
            bad = 1;
            break;
        }
    }
    return bad;
    return;
}

/* the sticks and buttons, the stick repeating */
void f_8C0EBD6C(void)
{
    unsigned char i;
    unsigned short on;
    unsigned short hit;
    unsigned short unk4;
    unsigned short but;
    unsigned short start;

    for (i = 0; i < g_8C27CB70; i++) {
        on = f_8C07A47E(i, 1);
        start = on;
        but = f_8C07A47E(i, 2);
        hit = but;
        on &= 15;
        hit &= 15;
        but &= 3840;
        start &= 12288;
        g_8C36A47C[i] = 0;
        if (g_8C36A46C[i] > 0) {
            g_8C36A46C[i]--;
        }
        if (g_8C36A46C[i] <= 0) {
            if (hit) {
                g_8C36A47C[i] = hit;
                g_8C36A474[i] = 16;
            }
        }
        g_8C36A474[i]--;
        if (g_8C36A474[i] <= 0) {
            g_8C36A474[i] = 16;
            g_8C36A47C[i] |= on;
            if (on & 15) {
                g_8C36A46C[i] = 2;
            }
        }
        g_8C36A47C[i] |= but;
        g_8C36A47C[i] |= start;
    }
}

