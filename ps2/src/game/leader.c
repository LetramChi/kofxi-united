/* leader.c - "LeaderDirector": the victory screen after a match (the pictures win_*.lz and
 * its movie Win_Movie.Mdp), the winning side's bonuses and score, and SNK's "VICTORY DEMO"
 * menu that shows it with any fighters
 * From kofxi-atomiswave's src/game/leader.c, the same game on another board. */
#include "game/kofxi.h"

typedef struct {
    int unk[4];
    void *work;                 /* 16 */
} TASK;

/* Ninja's NJS_TEXNAME, NJS_TEXLIST and NJS_TEXINFO */
typedef struct {
    void *filename;
    unsigned int attr;
    unsigned int texaddr;
} NJS_TEXNAME;

typedef struct {
    NJS_TEXNAME *textures;
    unsigned int nbTexture;
} NJS_TEXLIST;

typedef struct {
    char unk[36];
} NJS_TEXINFO;

/* the head of a win_*.lz picture: its tiles, a grid of b20 by b21 */
typedef struct {
    char unk0[12];
    int l12;                   /* 12: where the tiles start */
    short w16;                  /* 16: a tile's width */
    short w18;                  /* 18: a tile's height */
    unsigned char b20;          /* 20: tiles across */
    unsigned char b21;          /* 21: tiles down */
} WINPIC;

/* a picture's grid */
typedef struct {
    short w0;
    short w2;
} GRID;

/* a member of a team, as far as this file reads it (32 bytes) */
typedef struct {
    char b0;
    unsigned char b1;           /* 1: the character */
    char unk2[6];
    short w8;                   /* 8: the life left */
    char unk10[22];
} SLOT;

/* a player (504 bytes) */
typedef struct {
    char unk0[5];
    unsigned char b5;            /* 5: the members still standing */
    char b6;                     /* 6: who plays it */
    char unk7[3];
    unsigned char b10;           /* 10: how the player plays (2: by hand) */
    char unkB[9];
    unsigned short w20;          /* 20: the wins in a row */
    char unk16[18];
    unsigned char b40[3];        /* 40: the order of the members */
    char unk2B[33];
    int l76;                     /* 76: the score */
    int unk80;
    int l84;                    /* 84: the score's parts, kept when there are no teams */
    int l88;                    /* 88 */
    int l92;                    /* 92 */
    int l96;                    /* 96 */
    char unk100[232];
    SLOT team[3];                /* 252 */ /* +0x14C here */
    char unk1AC[150];
    char b498;                   /* 498: the special finishes */ /* +0x242 here */
    char unk243[5];
} PLAYER;                       /* 0x248 bytes; a field's name carries its place on the arcade */

/* a line of the menu (3 bytes) */
typedef struct {
    char b0;                    /* 0: its value */
    char b1;                    /* 1: the highest */
    char b2;                    /* 2: the lowest */
} MENULINE;

/* the menu's work */
typedef struct {
    char b0;                    /* 0: the line the cursor is on */
    char b1;                    /* 1: the last line */
    char b2;                    /* 2: the first */
    MENULINE line[10];          /* 3 */
} MENU;

/* the result the screen shows (40 bytes) */
typedef struct {
    int l0;                    /* 0: how the winner played */
    int l4;                    /* 4: the winning side */
    int l8;                    /* 8: the life bonus */
    int l12;                   /* 12: the time bonus */
    int l16;                   /* 16: the special finish bonus */
    int l20;                   /* 20: the perfect bonus */
    int l24;                   /* 24: the total */
    int l28;                   /* 28: the wins in a row */
    unsigned char b32;          /* 32: the members still standing */
    unsigned char b33;                   /* 33: a bonus voice was played */
    unsigned char b34[3];       /* 34: its members' characters */
    unsigned char b37[3];       /* 37: the other side's */
} RESULT;
extern char D_0092F0FE;
extern unsigned char D_009BD9D0;
extern NJS_TEXLIST g_8C12F544;
extern short g_8C12F550[][2];
extern void *D_009B4108;
extern CLIPDEF g_8C12F758[];
extern PLAYER teams[4];
extern short D_009BDA60[];   /* [0]: the time left */
extern unsigned char D_009BDA50;
extern unsigned char D_0092F35E_2;
extern char D_009BD9F8_2;
extern unsigned char sides_in_play;
extern void *D_009BBB70[32];

TASK *func_00155B50(void (*func)(TASK *t), const char *name, int prio, int size, TASK *parent);
void func_00155CA0(TASK *t);
void func_00155DA0(void (*func)(TASK *t), TASK *t);
void func_00155DC0(TASK *t);
void func_00155A10(void);
void func_00156340(void (*func)(TASK *t));
void func_001A0530(int n);
void func_001A0D40(void);
void func_001A0CC0(void);
void func_0014D1F0(void);
void func_001558C0(void);
void func_00155940(void);
void func_0019D740(TASK *t);
void func_00322C00(int first, int last, float z0, float dz);
void *func_0018E750(char *name);
void *func_001983B0(void *p);
void func_0018F420(void **pp);
void func_0018F460(void);
short func_0018F4B0(char **p, int n);
int func_003036A0(void);
void func_003036D0(NJS_TEXLIST *tl);
void func_00322030(void);
void func_003221B0(void *a, int b, NJS_TEXLIST *tl, void *c, void *d, int e, int f);
void func_00197FF0(void);
void func_0019B970(void);
void func_0019BE10(int n);
char func_0019C100_2(void);
void func_00322B60(void);
void func_00323890(int n, int a, int b);
int func_00323B40(int n, int a);
unsigned char func_00189E10(int side);
void func_001A0C70(unsigned char n);
unsigned short func_00171B30(int pad, int kind);
void func_0014E340(void);
void func_00322A70(void);
void func_0019ACB0(void);
void func_0019ADB0(void);
void func_0018B460_2(unsigned char side);
void syMemSet(void *p, int c, int n);
void njReleaseTexture(NJS_TEXLIST *tl);
unsigned short func_00171CB0(int pad, int kind);
void njPrint(int loc, const char *fmt, ...);
int sprintf(char *s, const char *fmt, ...);
void njSetTextureInfo(NJS_TEXINFO *info, void *tex, int type, int w, int h);
void njSetTextureName(NJS_TEXNAME *name, void *addr, unsigned int index, unsigned int attr);

/* the file's variables, in the order they have in RAM (8C368980-8C3695F8) */
short g_8C368980[6];                    /* the first texture of each picture */
RESULT D_009B4150;
NJS_TEXNAME g_8C3689BC[64];
NJS_TEXINFO g_8C368CBC[64];
GRID g_8C3695C4[3];
unsigned char D_009B4148;
short D_009B4140;
unsigned char D_009B4138;
unsigned char D_009B4130;               /* the director's step */
void *g_8C3695D8[5];                    /* the five pictures */
unsigned char g_8C3695F4;               /* what the menu asked for */

extern NJS_TEXLIST g_8C12F544;
extern void *D_009B4108;
extern short g_8C12F550[][2];
extern CLIPDEF g_8C12F758[237];

extern char *g_8C130450[];

void func_0015DA50(TASK *t);
void f_8C0D1CAC(TASK *t);
void func_0015DBA0(TASK *t);
void func_0015DBF0(TASK *t);
void func_0015DC30(TASK *t);
void func_0015E0A0(TASK *t);
void func_0015E550(void);
void func_0015E5D0(int side);
void func_0015E9E0(void);
void func_0019D740_2(TASK *t);
void f_8C0D2EF4(TASK *t);
void f_8C0D2F68(TASK *t);
void f_8C0D2F8A(TASK *t);
void f_8C0D3104(TASK *t);

extern unsigned char D_009E9780;       /* the mode */
extern unsigned char D_0092F35A;       /* 1 and 3: one against one, no teams */
extern unsigned char D_009E9498;

extern unsigned char D_0092F35E;

/* the four ways in: after the match (0 or 1 into D_009B4148), going on to the menu or to
 * the next round */
void func_0015DA50(TASK *t)
{
    func_001A0530(776);
    func_001A0D40();
    func_001558C0();
    func_00155A10();
    func_0014D1F0();
    D_009B4130 = 0;
    D_009B4138 = 0;
    D_009B4148 = 0;
    D_009B4140 = 150;
    func_00155B50(func_0015DC30, "LeaderDirector", 9, 4, 0)->work;
    func_00156340(func_0019D740_2);
    func_00155DA0(func_0015DBA0, t);
}

void func_0015DB00(TASK *t)
{
    func_001A0530(776);
    func_001A0D40();
    func_001558C0();
    D_009B4130 = 0;
    D_009B4138 = 0;
    D_009B4148 = 1;
    D_009B4140 = 150;
    func_00155B50(func_0015DC30, "LeaderDirector", 9, 4, 0)->work;
    func_00156340(func_0019D740);
    func_00155DA0(func_0015DBA0, t);
}

/* waits for the director to be done */
void func_0015DBA0(TASK *t)
{
    int u0;

    if (D_009B4138) {
        func_001A0CC0();
        func_00155DA0(func_0015DBF0, t);
    }
}

void func_0015DBF0(TASK *t)
{
    D_009BD9D0 = 255;
    func_00155940();
    func_0015E550();
    func_00155DC0(t);
}

/* the director: loads the pictures and the movie, then plays it */
typedef struct {
    WINPIC *p;
    int unk4[2];
} WINTEX;
extern WINPIC *D_009B4110[];
extern WINTEX D_009B4188[];
extern short D_009B4480[];
extern NJS_TEXLIST D_00360D70;
extern char D_00360D80[];
extern char D_00360F90[];
extern char D_00361CE8[];
extern char D_00361CF0[];
extern signed char D_0092F340;
extern void func_0014BC30(int k);
extern void func_001A58D0(void);
void func_0015DC30(TASK *t)
{
    int i;
    int x;
    void *p;
    char buf1[64];
    char buf0[32];

    switch (D_009B4130) {
    case 0:
        func_0015E9E0();
        func_00322C00(1, 100, 0.0f, 0.5f);
        D_009B4130++;
    case 1:
        p = func_0018E750("WIN\\WIN_000.LZ");
        D_009B4110[0] = func_001983B0(p);
        func_0018F420(&p);
        sprintf(buf1, "WIN\\BG%02X.LZ", D_0092F340);
        p = func_0018E750(buf1);
        D_009B4110[1] = func_001983B0(p);
        func_0018F420(&p);
        x = D_009B4150.b34[2];
        sprintf(buf0, "WIN\\SBUST%02X.LZ", x);
        p = func_0018E750(buf0);
        D_009B4110[2] = func_001983B0(p);
        func_0018F420(&p);
        x = D_009B4150.b34[1];
        sprintf(buf0, "WIN\\MBUST%02X.LZ", x);
        p = func_0018E750(buf0);
        D_009B4110[3] = func_001983B0(p);
        func_0018F420(&p);
        x = D_009B4150.b34[0];
        sprintf(buf0, "WIN\\LBUST%02X.LZ", x);
        p = func_0018E750(buf0);
        D_009B4110[4] = func_001983B0(p);
        func_0018F420(&p);
        D_009B4130++;
        break;
    case 2:
        D_009B4480[0] = 0;
        D_009B4188[0].p = D_009B4110[0];
        D_009B4480[1] = D_009B4480[0] + 1;
        D_009B4188[1].p = D_009B4110[1];
        D_009B4480[2] = D_009B4480[1] + 1;
        D_009B4188[2].p = D_009B4110[2];
        D_009B4480[3] = D_009B4480[2] + 1;
        D_009B4188[3].p = D_009B4110[3];
        D_009B4480[4] = D_009B4480[3] + 1;
        D_009B4188[4].p = D_009B4110[4];
        D_009B4480[5] = D_009B4480[4] + 1;
        D_00360D70.nbTexture = D_009B4480[5];
        func_003036D0(&D_00360D70);
        func_00197FF0();
        D_009B4130++;
        break;
    case 3:
        if (func_003036A0()) {
            func_00322030();
            func_0018F460();
            D_009B4130++;
        }
        break;
    case 4:
        if (func_0018F4B0(D_00361CE8, 1)) {
            for (i = 0; (unsigned int)i < 1; i++) {
                func_003221B0(D_009BBB70[i], 0, &D_00360D70, D_00360D80, D_00360F90, 0, 0);
            }
            func_0018F460();
            D_009B4130++;
        }
        break;
    case 5:
        if (func_0018F4B0(D_00361CF0, 1)) {
            D_009B4108 = D_009BBB70[0];
            func_0018F460();
            D_009B4130++;
        }
        break;
    case 6:
        func_0019B970();
        D_009B4130++;
    case 7:
        if (func_0019C100_2() == 1) {
            D_009B4130++;
        }
        break;
    case 8:
        func_0019BE10(0);
        D_009B4130++;
    case 9:
        if (func_0019C100_2() == 1) {
            D_009B4130++;
        }
        break;
    case 10:
        func_0014BC30(1);
        D_009B4130 = 0;
        func_001A58D0();
        func_00155DA0(func_0015E0A0, t);
        break;
    }
}

/* after the movie: the voices, then waits for a button or the time */
void func_0015E0A0(TASK *t)
{
    unsigned short key;

    switch (D_009B4130) {
    case 0:
        func_001A0CC0();
        func_00322B60();
        if (D_009B4150.b32 == 3) {
            func_00323890(0, 1, 0);
        } else {
            func_00323890(6, 1, 0);
        }
        func_00323890(4, 1, 0);
        func_00323890(8, 1, 0);
        switch (D_009B4148) {
        case 0:
            if (D_009B4150.l0 == 1) {
                func_00323890(1, 1, 0);
            } else {
                func_00323890(5, 1, 0);
            }
            break;
        case 1:
            func_00323890(2, 1, 0);
            D_009B4150.b33 = 0;
            switch (D_0092F35E) {
            case 1:
                if (D_009B4150.l28 >= 10) {
                    func_00323890(3, 1, 0);
                    D_009B4150.b33 = 1;
                }
                break;
            case 2:
                if (D_009B4150.l28 >= 20) {
                    func_00323890(3, 1, 0);
                    D_009B4150.b33 = 1;
                }
                break;
            case 3:
                if (D_009B4150.l28 >= 30) {
                    func_00323890(3, 1, 0);
                    D_009B4150.b33 = 1;
                }
                break;
            case 4:
                if (D_009B4150.l28 > 0) {
                    func_00323890(3, 1, 0);
                    D_009B4150.b33 = 1;
                }
                break;
            case 0:
            default:
                break;
            }
            break;
        case 2:
            func_00323890(5, 1, 0);
            break;
        }
        switch (D_009B4150.b32) {
        case 3:
            if (D_009B4150.b34[2] >= 41) {
                func_00323890(89, 1, 0);
            } else {
                func_00323890(D_009B4150.b34[2] + 89, 1, 0);
            }
        case 2:
            if (D_009B4150.b34[1] >= 41) {
                func_00323890(49, 1, 0);
            } else {
                func_00323890(D_009B4150.b34[1] + 49, 1, 0);
            }
        case 1:
            if (D_009B4150.b34[0] >= 41) {
                func_00323890(9, 1, 0);
            } else {
                func_00323890(D_009B4150.b34[0] + 9, 1, 0);
            }
            break;
        }
        D_009B4130 = 1;
        break;
    case 1:
        if (D_009B4150.l0 == 1) {
            if (D_009BD9F8_2 != 7) {
                if (!D_009B4150.b33) {
                    func_001A0C70(func_00189E10(D_009B4150.l4));
                }
            } else {
                func_001A0CC0();
            }
        }
        if (func_00323B40(4, 0)) {
            D_009B4130 = 10;
        }
        if (D_009B4140 < 0) {
            key = 0;
            if (sides_in_play & 1) {
                key = func_00171B30(0, 2);
            } else if (sides_in_play & 2) {
                key = func_00171B30(1, 2);
            } else if (sides_in_play & 4) {
                key = func_00171B30(2, 2);
            } else if (sides_in_play & 8) {
                key = func_00171B30(3, 2);
            }
            if (key & 0x1F00) {
                D_009B4130 = 10;
            }
        } else {
            D_009B4140--;
        }
        break;
    case 10:
        func_0014E340();
        func_00323890(7, 1, 0);
        D_009B4130++;
    case 11:
        if (func_00323B40(7, 0)) {
            D_009B4130 = 32;
        }
        break;
    case 32:
        D_009B4138 = 1;
        break;
    }
}

#ifdef NON_MATCHING
/* 0x15E550, not matching yet */
/* frees the pictures and the movie */
void func_0015E550(void)
{
    njReleaseTexture(&g_8C12F544);
    func_00322A70();
    func_0019ACB0();
    func_0019ADB0();
    func_0018F420(&D_009B4108);
}
#endif

/* the winning side's members, its bonuses and its score */
void func_0015E5D0(int side)
{
    int i;
    int n;
    unsigned char c;
    float life;
    float full;
    int k;

    life = 0.0f;
    full = 0.0f;
    k = 0;
    syMemSet(&D_009B4150, 0, 40);
    D_009B4150.l0 = 0;
    D_009B4150.l0 = teams[side].b10;
    for (i = 0; i < 3; i++) {
        c = teams[side].b40[i];
        (&D_009B4150.b34[0])[i] = teams[side].team[c].b1;
        life += teams[side].team[i].w8;
    }
    D_009B4150.b32 = teams[side].b5;
    if (D_009B4148) {
        func_0018B460_2(side);
    }
    D_009B4150.l28 = teams[side].w20;
    if (D_009E9780 == 13) {
        D_009B4150.l28 = D_009E9498;
    }
    full = teams[side].b5 * 112;
    D_009B4150.l4 = side;
    n = func_00189E10(side);
    for (i = 0; i < 3; i++) {
        c = teams[n].b40[i];
        (&D_009B4150.b37[0])[i] = teams[n].team[c].b1;
    }
    if (D_0092F35A) {
        D_009B4150.l8 = teams[side].l84;
        D_009B4150.l20 = teams[side].l92;
        D_009B4150.l16 = teams[side].l88;
        D_009B4150.l12 = teams[side].l96;
    } else {
        D_009B4150.l8 = (int)(life / full * 100.0f) * 300;
        if (life == full) {
            D_009B4150.l20 = 900000;
        } else {
            D_009B4150.l20 = 0;
        }
        D_009B4150.l16 = teams[side].b498 * 100000;
        if (D_009BDA60[0] >= 90) {
            k = 1000;
        } else if (D_009BDA60[0] >= 80) {
            k = 600;
        } else if (D_009BDA60[0] >= 60) {
            k = 400;
        } else if (D_009BDA60[0] >= 40) {
            k = 300;
        } else if (D_009BDA60[0] >= 20) {
            k = 2000;
        } else if (D_009BDA60[0] >= 0) {
            k = 100;
        }
        D_009B4150.l12 = D_009BDA60[0] * k;
    }
    D_009B4150.l24 = D_009B4150.l8 + D_009B4150.l20 + D_009B4150.l16 + D_009B4150.l12;
    if (!D_009B4148) {
        teams[side].l76 += D_009B4150.l24;
    }
}

/* the bonuses of the side or sides that won */
void func_0015E9E0(void)
{
    int i;

    switch (D_009BDA50) {
    case 0:
        func_0015E5D0(0);
        break;
    case 1:
        func_0015E5D0(1);
        break;
    case 2:
    case 3:
    default:
        for (i = 0; i < 4; i++) {
            if (teams[i].b10 == 2) {
                func_0015E5D0(i);
            }
        }
        break;
    }
}
