/* continue.c - "cntDemoDirector": the continue screen and its movies, and the choice of the
 * winning pose from the victory table
 * From kofxi-atomiswave's src/game/continue.c, the same game on another board. */
#include "game/kofxi.h"

float njRandom(void);         /* 0 to 1 */

typedef struct {
    int unk[4];
    void *work;                 /* 16 */
} TASK;

/* Ninja's NJS_TEXNAME and NJS_TEXLIST */
typedef struct {
    void *filename;
    unsigned int attr;
    unsigned int texaddr;
} NJS_TEXNAME;

typedef struct {
    NJS_TEXNAME *textures;
    unsigned int nbTexture;
} NJS_TEXLIST;

/* the board's credit setting, as far as this file reads it */
typedef struct {
    unsigned char b0;
    unsigned char b1;           /* 1: each player has its own credits */
    char unk2[16];
} SX_SETTING;

/* a player's credits (3 bytes) */
typedef struct {
    char b0;
    char b1;
    char b2;                    /* 2: a credit is in */
} SX_CREDITINFO;

/* a line of the victory table vstable.bin (4 bytes), ended by b0 = 255 */
typedef struct {
    unsigned char b0;           /* 0: the character */
    unsigned char b1;           /* 1: the one beaten, 255 for any */
    short w2;                   /* 2: the pose */
} VSLINE;

extern VSLINE *D_009B4108;
extern void *D_009BBB70[32];
extern unsigned char D_009BD9D0;
extern unsigned char D_009BDB00;
extern unsigned char D_009BDAD0;
extern unsigned char D_009BDAA0;
extern unsigned char sides_in_play;
extern unsigned char game_language;
extern char D_009BD9D8;
extern unsigned char D_009BDAD8_2;
extern unsigned char D_009BDA58[];
extern unsigned char D_009BDAB8[];
extern unsigned char D_009B9E58;
extern unsigned short scene;
extern unsigned char D_0092F364;

/* this file's data: the movies' settings, the pictures' files and texture lists */
unsigned int D_00363340[2] = {
    0x02000200, 0x00400040
};
unsigned int D_00363350[49] = {
    0x00000000, 0x00000001, 0x00400000, 0x00000040, 0x00000000, 0x00B00148,
    0x00180008, 0x00000000, 0x01580000, 0x000800B0, 0x00000010, 0x00000000,
    0x00E00000, 0x002800F0, 0x00000000, 0x00000000, 0x00500000, 0x00000070,
    0x00000000, 0x00000050, 0x00700050, 0x00000000, 0x00A00000, 0x00500000,
    0x00000070, 0x00000000, 0x000000F0, 0x00700050, 0x00000000, 0x01400000,
    0x00500000, 0x00000070, 0x00000000, 0x00000190, 0x00700050, 0x00000000,
    0x00000000, 0x00500070, 0x00000070, 0x00000000, 0x00700050, 0x00700050,
    0x00000000, 0x00A00000, 0x00500070, 0x00000070, 0x00000000, 0x007000F0,
    0x00700050
};
char *D_00363418[2] = { "CONT\\CO_000.LZ", "CONT\\CO_001.LZ" };

/* the file's variables, in the order they have in RAM (8C3695F8-8C369644) */
int D_009B4860;
NJS_TEXNAME D_009B4888[2];
void *D_009B4870[2];                    /* the two pictures */
char D_009B4868;
int D_009B4858;
int D_009B4850;
NJS_TEXNAME D_009B4840[1];
void *D_009B4838[2];
char D_009B4830;
int D_009B4828;

/* the list begins 8 bytes before what the code fills */
NJS_TEXLIST D_00363420 = { (NJS_TEXNAME *)((char *)D_009B4888 - 8), 2 };
unsigned int D_00363428[1] = {
    0x02000200
};
unsigned int D_00363430[95] = {
    0x00000000, 0x00000000, 0x00E00000, 0x00000028, 0x00000000, 0x000000E8,
    0x002800A8, 0x00000000, 0x01980000, 0x00480000, 0x00000010, 0x00000000,
    0x000001E8, 0x00180008, 0x00000000, 0x01F80000, 0x00080000, 0x00000010,
    0x00000000, 0x00300000, 0x003800F8, 0x00000000, 0x00000000, 0x00F80070,
    0x00000038, 0x00000000, 0x00300100, 0x003800F8, 0x00000000, 0x01000000,
    0x00F80070, 0x00000038, 0x00000000, 0x00B00000, 0x003800F8, 0x00000000,
    0x00000000, 0x00F800F0, 0x00000038, 0x00000000, 0x00B00100, 0x003800F8,
    0x00000000, 0x01000000, 0x00F800F0, 0x00000038, 0x00000000, 0x01500000,
    0x003800F8, 0x00000000, 0x00000000, 0x00F80190, 0x00000038, 0x00000000,
    0x01500100, 0x003800F8, 0x00000000, 0x01000000, 0x00F80190, 0x00000038,
    0x00000000, 0x01300000, 0x00180010, 0x00000000, 0x00100000, 0x00100130,
    0x00000018, 0x00000000, 0x01300020, 0x00180010, 0x00000000, 0x00300000,
    0x00100130, 0x00000018, 0x00000000, 0x01300040, 0x00180010, 0x00000000,
    0x00500000, 0x00100130, 0x00000018, 0x00000000, 0x01300060, 0x00180010,
    0x00000000, 0x00700000, 0x00100130, 0x00000018, 0x00000000, 0x01300080,
    0x00180010, 0x00000000, 0x00900000, 0x00100130, 0x00000018
};
char *D_003635B0[1] = { "CONT\\CS_000.LZ" };
char *D_003635B8[1] = { "CONT\\CSERV.MDP" };
NJS_TEXLIST D_003635C0 = { D_009B4840, 1 };

TASK *func_00155B50(void (*func)(TASK *t), const char *name, int prio, int size, TASK *parent);
void func_00155CA0(TASK *t);
void func_00155DA0(void (*func)(TASK *t), TASK *t);
void func_00155A10(void);
void func_001A0530(int n);
void func_001A0D40(void);
void func_001A0CC0(void);
void func_0014D1F0(void);
void func_001558C0(void);
unsigned short func_00171B30(int pad, int kind);
int rand(void);
void func_001A0C70(unsigned char n);
void func_00322B60(void);
void func_00322A70(void);
void func_003236D0(void);
void func_00323890(int n, int a, int b);
int func_00323B40(int n, int a);
void func_0014E340(void);
void func_0014E3F0(int n, int a);
void sxCreditGetSetting(SX_SETTING *s);
void sxCreditGet(void *c);
void sxCreditGetInfo(unsigned char port, SX_CREDITINFO *info);
int sxCreditIsReady(unsigned char port);
unsigned short func_00171CB0(int pad, int kind);
void njReleaseTexture(NJS_TEXLIST *tl);
void *func_0018E750(char *name);
void *func_001983B0(void *p);
void func_0018F420(void **pp);
void func_0018F460(void);
short func_0018F4B0(char **p, int n);
int func_003036A0(void);
void func_003036D0(NJS_TEXLIST *tl);
void func_00322030(void);
void func_003221B0(void *a, int b, NJS_TEXLIST *tl, void *c, void *d, int e, int f);
void njSetTextureName(NJS_TEXNAME *name, void *addr, unsigned int index, unsigned int attr);
void func_00155DC0(TASK *t);
void func_00156340(void (*func)(TASK *t));
void func_00197FF0(void);
void func_00155940(void);
void func_0031F4C0(void);
void func_0019D740(TASK *t);

void func_00170A90(TASK *t);
void func_00170AE0(TASK *t);
void func_00170C20(TASK *t);
void func_00170C70(TASK *t);
void func_00170CB0(TASK *t);
void func_00170EC0(TASK *t);
void func_00171160(void);
void func_001711B0(TASK *t);
void func_00171380(TASK *t);
void func_00171790(void);

extern void *D_009B4848[1];

typedef struct {
    char unk0;
    unsigned char b1;
    char unk2[30];
} CTMEM;
typedef struct {
    char unk0[332];
    CTMEM team[3];
    char unk1AC[156];
} CTSLOT;
extern CTSLOT teams[];

extern unsigned char D_009E9780;
unsigned short func_00351C80(void);

/* the winning pose of character ch over character vs: the one the table gives, the one the
 * buttons held pick (A to D, with E four further), or one of the four at random */
short func_0015EAA0(int pad, unsigned char ch, unsigned char vs, int fixed)
{
    int base;
    short u32;
    int u28;
    unsigned short key;
    short u24;
    int sel;
    short u18;
    short res;
    short found;
    short u12;
    int u8;
    VSLINE *p;
    VSLINE *q;

    base = 0;
    sel = -1;
    res = -1;
    found = 0;
    p = D_009B4108;
    if (ch == 45) {
        if (teams[!pad].team[0].b1 == 13) {
            vs = 13;
        }
        if (teams[!pad].team[1].b1 == 13) {
            vs = 13;
        }
        if (teams[!pad].team[2].b1 == 13) {
            vs = 13;
        }
    }
    if (vs == 47) {
        vs = 30;
    }
    if (fixed != 0) {
        res = 506;
    } else {
        while (p->b0 != 255) {
            if (p->b0 == ch) {
                found = 1;
                q = p;
                break;
            }
            p++;
        }
        if (found) {
            while (p->b0 == ch) {
                if (p->b1 == vs) {
                    res = p->w2;
                    break;
                }
                if (p->b1 == 255) {
                    base = p->w2;
                }
                p++;
            }
        }
        if (ch != 39) {
            key = func_00171B30(pad, 1);
            if (D_009E9780 == 13) {
                key = func_00351C80();
            }
            if (key & 0xF00) {
                if (key & 0x100) {
                    sel = 0;
                } else if (key & 0x200) {
                    sel = 1;
                } else if (key & 0x400) {
                    sel = 2;
                } else if (key & 0x800) {
                    sel = 3;
                }
                if (key & 0x1000) {
                    sel += 4;
                }
                res = (short)base + sel;
            }
            if (res == -1) {
                res = base + njRandom() * 8.0f;
            }
        }
    }
    return res;
}

/* the same, going on to func_0019D740 */
void func_001709D0(TASK *t)
{
    njSetBackColor(0, 0, 0);
    func_001A0D40();
    func_001558C0();
    func_00155A10();
    func_0014D1F0();
    func_00197FF0();
    func_001A0530(772);
    func_00156340(func_0019D740);
    func_001A0CC0();
    D_009B4868 = 0;
    D_009B4850 = 0;
    func_00155B50(func_00170CB0, "cntDemoDirector", 9, 0, 0);
    func_00155DA0(func_00170A90, t);
}

/* waits for the continue screen to be done */
void func_00170A90(TASK *t)
{
    if (D_009B4868) {
        func_001A0CC0();
        func_00155DA0(func_00170AE0, t);
    }
}

void func_00170AE0(TASK *t)
{
    D_009BD9D0 = 255;
    func_00155940();
    func_00171160();
    func_00155DC0(t);
}

/* the same, when the game asks for it and the side is not out of credits */
void func_00170B20(TASK *t)
{
    unsigned char c;
    TASK *tk;
    int *w;

    func_001558C0();
    func_001A0D40();
    func_00155A10();
    func_0014D1F0();
    njSetBackColor(0, 0, 0);
    func_001A0530(773);
    func_00156340(func_0019D740);
    D_009B4830 = 0;
    c = D_009BDB00;
    c &= 3;
    func_001A0CC0();
    if (D_0092F364 & 8) {
        if (c != 3) {
            tk = func_00155B50(func_001711B0, "cntDemoDirector", 9, 4, 0);
            w = tk->work;
            D_009B4828 = 0;
            *w = -1;
            func_00155DA0(func_00170C20, t);
            return;
        }
    }
    func_00155DA0(func_00170C70, t);
    return;
}

/* waits for the movie to be done */
void func_00170C20(TASK *t)
{
    if (D_009B4830) {
        func_001A0CC0();
        func_00155DA0(func_00170C70, t);
    }
    func_0031F4C0();
}

void func_00170C70(TASK *t)
{
    D_009BD9D0 = 255;
    func_00155940();
    func_00171790();
    func_00155DC0(t);
}

/* the director: loads the pictures and the movie, then plays it */
void func_00170CB0(TASK *t)
{
    int i;
    void *p;
    char *names[1] = { "CONT\\CONT.MDP" };

    switch (D_009B4850) {
    case 0:
        for (i = 0; i < 2; i++) {
            D_009B4870[i] = 0;
        }
        func_00322030();
        D_009B4860 = 20;
        D_009B4858 = 0;
        D_009B4850 = 16;
    case 16:
        p = func_0018E750(D_00363418[0]);
        D_009B4870[0] = func_001983B0(p);
        func_0018F420(&p);
        D_009B4850 = 17;
        break;
    case 17:
        p = func_0018E750(D_00363418[1]);
        D_009B4870[1] = func_001983B0(p);
        func_0018F420(&p);
        D_009B4850 = 32;
        break;
    case 32:
        for (i = 0; i < 2; i++) {
            D_009B4888[i].filename = D_009B4870[i];
        }
        D_009B4850 = 33;
    case 33:
        func_003036D0(&D_00363420);
        func_00197FF0();
        D_009B4850 = 34;
        for (i = 0; i < 3; i++) {
            D_009BBB70[i] = 0;
        }
        break;
    case 34:
        if (func_003036A0()) {
            D_009B4850 = 48;
        }
        break;
    case 48:
        if (func_0018F4B0(names, 1)) {
            func_003221B0(D_009BBB70[0], 0, &D_00363420, D_00363340, D_00363350, 0, 0);
            D_009B4850 = 0;
            func_0018F460();
            func_00155DA0(func_00170EC0, t);
        }
        break;
    }
}

/* after the movie: the countdown, the voice and the buttons that buy a continue */
void func_00170EC0(TASK *t)
{
    int u8;
    unsigned short key;
    unsigned char i;
    int side;

    for (i = 0; i < D_009BDAA0; i++) {
        if (D_009BDB00 & (1 << i)) {
            side = i;
        }
    }
    switch (D_009B4850) {
    case 0:
        func_001A0CC0();
        func_001A0C70(side);
        njSetBackColor(0xFFFFFF, 0xFFFFFF, 0xFFFFFF);
        func_00322B60();
        func_00323890(0, 1, 0);
        D_009B4850 = 1;
        break;
    case 1:
        if (func_00323B40(0, 0)) {
            func_003236D0();
            D_009B4850 = 16;
        } else {
            break;
        }
    case 16:
        key = func_00171B30(side, 2);
        if (D_009BDAD0 & (1 << side)) {
            D_009B4858 = 0;
            D_009B4860 = 20;
        }
        if ((key & 0x1F00) && D_009B4860 <= 17) {
            D_009B4858 = 0;
            D_009B4860--;
        }
        if (D_009B4858 >= 60) {
            D_009B4858 = 0;
            D_009B4860--;
        }
        if (D_009B4860 < 0) {
            func_003236D0();
            D_009B4850 = 32;
            D_009B4860 = 0;
        } else {
            if (!D_009B4858) {
                func_003236D0();
                func_00322B60();
                func_00323890(1, 1, 0);
            }
            D_009B4858++;
            break;
        }
    case 32:
        func_0014E340();
        func_00322B60();
        func_00323890(2, 1, 0);
        D_009B4850 = 33;
        break;
    case 33:
        if (func_00323B40(2, 0)) {
            D_009B4850 = 48;
        }
        break;
    case 48:
        D_009B4868 = 1;
        break;
    }
}

/* frees the pictures and the movie */
void func_00171160(void)
{
    func_00155A10();
    njReleaseTexture(&D_00363420);
    func_00322A70();
    func_0018F420(&D_009B4870[0]);
    func_0018F420(&D_009B4870[1]);
}

/* the director of the continue-service movie */
void func_001711B0(TASK *t)
{
    int i;
    void *p;
    int *w;

    w = t->work;
    switch (D_009B4828) {
    case 0:
        for (i = 0; i < 2; i++) {
            D_009B4838[i] = 0;
        }
        func_00322030();
        D_009B4828 = 16;
    case 16:
        p = func_0018E750(D_003635B0[0]);
        D_009B4838[0] = func_001983B0(p);
        func_0018F420(&p);
    case 32:
        for (i = 0; i < 1; i++) {
            D_009B4848[i] = D_009B4838[i];
        }
        D_009B4828 = 33;
    case 33:
        func_003036D0(&D_003635C0);
        func_00197FF0();
        D_009B4828 = 34;
        for (i = 0; i < 2; i++) {
            D_009BBB70[i] = 0;
        }
        break;
    case 34:
        if (func_003036A0()) {
            D_009B4828 = 48;
            func_00197FF0();
            func_0018F460();
            func_00322030();
        }
        break;
    case 48:
        if (func_0018F4B0(D_003635B8, 1)) {
            for (i = 0; i < sizeof D_003635B8 / sizeof D_003635B8[0]; i++) {
                func_003221B0(D_009BBB70[i], 0, &D_003635C0, D_00363428, D_00363430, 0, 0);
            }
            func_0018F460();
            D_009B4828 = 0;
            func_00155DA0(func_00171380, t);
        }
        break;
    }
}

/* after the continue-service movie: the voices, then a button picks the service */
void func_00171380(TASK *t)
{
    int u96;
    unsigned short key = 0;
    short u92;
    int kind;
    int *w;
    int tbl[3][7] = {
        { 1, 0, 2, 3, 4, 5, 0 },
        { 7, 6, 8, 9, 10, 11, 0 },
        { 13, 12, 14, 15, 16, 17, 0 }
    };

    w = t->work;
    switch (game_language) {
    case 0:
        kind = 0;
        break;
    case 1:
        kind = 1;
        break;
    case 2:
        kind = 2;
        break;
    default:
        kind = 0;
        break;
    }
    switch (D_009B4828) {
    case 0:
        njSetBackColor(0xFFFFFF, 0xFFFFFF, 0xFFFFFF);
        func_00322B60();
        *w = tbl[kind][0];
        func_00323890(*w, 1, 0);
        D_009B4858 = 60;
        D_009B4860 = 9;
        D_009B4828 = 1;
    case 1:
        if (func_00323B40(*w, 0)) {
            func_003236D0();
            D_009B4828 = 16;
        } else {
            break;
        }
    case 16:
        func_00322B60();
        *w = tbl[kind][1];
        func_00323890(*w, 1, 0);
        D_009B4828 = 17;
    case 17:
        if (sides_in_play & 1) {
            key = func_00171B30(0, 2);
        } else if (sides_in_play & 2) {
            key = func_00171B30(1, 2);
        } else if (sides_in_play & 4) {
            key = func_00171B30(2, 2);
        } else if (sides_in_play & 8) {
            key = func_00171B30(3, 2);
        }
        if (D_009B4858 < 0) {
            D_009B4858 = 60;
            D_009B4860--;
        }
        D_009B4858--;
        if (D_009B4860 < 0) {
            key |= 0x800;
            D_009B4860 = 0;
        }
        if (key & 0x700) {
            if (key & 0x100) {
                D_009BD9D8 = 1;
                *w = tbl[kind][2];
            } else if (key & 0x200) {
                D_009BD9D8 = 2;
                *w = tbl[kind][3];
            } else if (key & 0x400) {
                D_009BD9D8 = 4;
                *w = tbl[kind][4];
            }
            D_009B4828 = 32;
        } else if (key & 0x800) {
            D_009BD9D8 = 0;
            *w = tbl[kind][5];
            D_009B4828 = 32;
        }
        break;
    case 32:
        func_0014E3F0(294, 0);
        func_0014E340();
        func_00323890(*w, 1, 0);
        D_009B4828 = 33;
        break;
    case 33:
        if (func_00323B40(*w, 0)) {
            njSetBackColor(0, 0, 0);
            D_009B4828 = 48;
        }
        break;
    case 48:
        D_009B4830 = 1;
        break;
    }
}

/* frees the continue-service movie */
void func_00171790(void)
{
    func_00155A10();
    njReleaseTexture(&D_003635C0);
    func_00322A70();
}
