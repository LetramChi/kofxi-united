/* select.c - the selects before a fight: "CharaDirector", the character select (its starting
 * values, the hidden characters the board's play time has unlocked, the computer's random teams),
 * "LeaderDirector", the leader select, and "OrderDirector", the order select; and their data.
 * From kofxi-atomiswave's src/game/select.c, the same game on another board. */
#include "game/kofxi.h"
#include "game/sprite.h"

float njRandom(void);         /* 0 to 1 */

/* a task of the game's scheduler: its work area at 16 */
typedef struct {
    int unk[4];
    void *work;
} TASK;

/* sx's SX_SYSTEM_TIMES: how long the board has been on */
typedef struct {
    unsigned int frame;
    unsigned int over;
    unsigned int count;
} SX_SYSTEM_TIMES;

/* the play time a hidden character needs */
typedef struct {
    unsigned int frame;
    unsigned int over;
    unsigned int unused;
} UNLOCK;

extern char D_0092F338_2;
extern char D_009BDA08;
extern unsigned char D_009BDAA0;   /* players */
extern char D_009BDA98;
extern unsigned char D_009BD9D0;
extern unsigned char D_0092F364;
extern int D_009BBB70[1];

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

/* a team member's line in the player state (32 bytes) */
typedef struct {
    unsigned char b0;           /* 0: 1 computer pick, 2 team */
    unsigned char b1;           /* 1: the character, in fighting order */
    char b2;                    /* 2 */
    char b3;                    /* 3 */
    unsigned char b4;           /* 4: the character */
    unsigned char b5;           /* 5 */
    unsigned char b6;           /* 6 */
    char unk7[9];
    unsigned char b16;          /* 16 */
    char unk17[15];
} MEMBER;

/* KOF XI's player state (504 bytes) */
typedef struct {
    char unk0[1];
    unsigned char b1;            /* 1: the leader, 0-2 */
    unsigned char b2;            /* 2 */
    char unk3[2];
    unsigned char b5;            /* 5: how the team was made */
    char unk6[4];
    unsigned char b10;           /* 10 */
    char unkB[29];
    unsigned char b40[3];        /* 40 */
    char unk2B[25];
    int l68;                     /* 68 */
    int l72;                     /* 72 */
    int l76;                     /* 76 */
    unsigned char f80;           /* 80: bit 1 a human plays */
    char unk51[251];
    MEMBER team[3];              /* 252 */ /* +0x14C here */
    char unk1AC[156];
} PLAYER;                       /* 0x248 bytes; a field's name carries its place on the arcade */

extern PLAYER teams[4];
/* the board's settings: bits 0-6 every hidden character, bit 7 ... */
extern unsigned int D_009BA210[];

/* a character on the select's grid (10 bytes) */
typedef struct {
    signed char b0;             /* 0: -1 hidden */
    char b1;
    short x;                    /* 2 */
    short y;                    /* 4 */
    unsigned char up;           /* 6 */
    unsigned char down;         /* 7 */
    unsigned char left;         /* 8 */
    unsigned char right;        /* 9 */
} GRID;

/* the work areas of the select's tasks */
typedef struct {
    int player;                /* 0 */
    unsigned short w4;          /* 4: the character under the cursor */
    unsigned short w6;          /* 6: how many are picked */
    unsigned short w8;          /* 8: a wait before the next move sound */
    unsigned short w10;         /* 10: inputs saved while it was not this player's turn */
    unsigned char b12;          /* 12: 0 pick, 1 random, 2 a whole team */
    unsigned char sel[3];       /* 13 */
    unsigned char how[3];       /* 16 */
    unsigned char b19;          /* 19: frames */
    short x;                    /* 20 */
    short y;                    /* 22 */
    float z;                    /* 24 */
} CURSOR_WORK;

/* the sprites a task collects in a frame, drawn at once by f_8C0941BC */
typedef struct {
    int count;
    void *ptr;
    char data[576];
} BATCH;

typedef struct {
    short u;
    short v;
} TEXPOS;

typedef struct {
    int player;                /* 0 */
    short w4;                   /* 4 */
    short w6;                   /* 6 */
    float z;                    /* 8 */
} PANEL_WORK;

typedef struct {
    int player;                /* 0 */
    int l4;                    /* 4: an angle, 0-359 */
    short w8;                   /* 8 */
    short w10;                  /* 10 */
    float z;                    /* 12 */
} FACE_WORK;

TASK *func_00155B50(void (*func)(TASK *t), const char *name, int a, int b, int c);
void func_00155DA0(void (*func)(TASK *t), TASK *t);
void func_00155DC0(TASK *t);
void func_00322030(void);
void func_003221B0(int a, int b, NJS_TEXLIST *tl, void *c, void *d, int e, int f);
int func_003036A0(void);
void func_003036D0(NJS_TEXLIST *tl);
void func_00197FF0(void);
int func_0018E750(char *name);
void func_0018F420(void *p);
void func_0018F460(void);
short func_0018F4B0(void *p, int n);
void *func_001983B0(int h);
void func_001A0C00(void);
void func_0014E340(void);
void func_0014E3F0(int id, int n);
void func_0012F700(int a, int b, int pal);
float func_00322E60(int i, int slot);
void func_00322B60(void);
TASK *func_00323890(int i, int mode, int slot);
void func_00323980(int i, int slot);
int func_00323B40(int i, int slot);
int func_00323B70(int i, int slot);
void func_001325D0(TASK *t);
void func_001334A0(TASK *t);
void func_001338A0(TASK *t);
void func_00134000(TASK *t);
void njSetTexture(NJS_TEXLIST *tl);
void njSetPaletteMode(unsigned int mode);
void njSetPaletteBankNum(unsigned int bank, int n);
void njSetTextureName(NJS_TEXNAME *texname, void *addr, unsigned int globalIndex,
                      unsigned int attr);
void func_00156340(void (*func)(TASK *t));
void func_00132240(void);
void f_8C0699BC(TASK *t);
void f_8C066C00(TASK *t);
void func_00130FA0(TASK *t);
void func_00329840(TASK *t);
void func_001507E0(void);
void func_001A0CC0(void);
void func_001A0530(int n);
void func_001A0D40(void);
void func_001558C0(void);
void func_00155940(void);
void sxSysGetTimes(SX_SYSTEM_TIMES *out);
int rand(void);

void func_00130840(int check);
void func_00130980(int unused);
void f_8C0668E4(TASK *t);
void func_00130E30(TASK *t);
void func_00130E70(TASK *t);
void func_00130EE0(TASK *t);
void func_00131100(TASK *t);
void func_00131480(TASK *t);
void func_00131C70(void);
int func_00131CD0(void);
unsigned short func_00132290(int player, unsigned short c, int dir);
int func_00131E40(int player, unsigned short c, int check);
void func_00132240(void);
unsigned short func_00171B30(int player, int kind);
unsigned char func_0013B150(unsigned short in);
unsigned char func_0013B010(unsigned char c, unsigned char want);
void func_0013ADF0(void *batch, unsigned short n, short x, short y, float z, unsigned short u, unsigned short v,
           short w, short h, float sx, float sy, unsigned short a4, unsigned short a5, unsigned char a6,
           unsigned short tw, unsigned short th, int c0, int c1, int c2, int c3);
void f_8C0941BC(void *data, int count, short x, short y, float z);
void func_0013AEC0(void *batch, short n, short x, short y, float z, unsigned short u, unsigned short v, short w,
           short h, float sx, float sy, unsigned short a4, unsigned short a5, unsigned char a6,
           unsigned short tw, unsigned short th, int c0, int c1, int c2, int c3, short cx, short cy,
           short a76, short a80, short a84, short a88, int a92);
extern unsigned char game_language;
void njReleaseTexture(NJS_TEXLIST *texlist);
void func_00322A70(void);
void func_0018F5A0(void);

/* one quad of a draw batch (96 bytes) */
typedef struct {
    short n;                    /* 0 */
    short x;                    /* 2 */
    short y;                    /* 4 */
    short unk6;
    float z;                    /* 8 */
    short u;                    /* 12 */
    short v;                    /* 14 */
    short w;                    /* 16 */
    short h;                    /* 18 */
    char flags;                 /* 20 */
    char b21;                   /* 21 */
    short unk22;
    float sx;                   /* 24 */
    float sy;                   /* 28 */
    short tw;                   /* 32 */
    short th;                   /* 34 */
    int col[4];                /* 36 */
    int l52;                   /* 52 */
    int l56;                   /* 56 */
    int l60;                   /* 60 */
    int l64;                   /* 64 */
    float cx;                   /* 68 */
    float cy;                   /* 72 */
    float f76;                  /* 76 */
    int l80;                   /* 80 */
    int l84;                   /* 84 */
    int l88;                   /* 88 */
    int l92;                   /* 92 */
} QUAD_ENTRY;

/* the head of a draw batch: the quads so far and where they go */
typedef struct {
    int count;
    QUAD_ENTRY *ptr;
} QBATCH;

/* the work areas of the leader select's tasks */
typedef struct {
    unsigned char player;       /* 0 */
    char state;                 /* 1: 48 when the leader is chosen */
    char unk2[2];
    int l4;                    /* 4 */
    unsigned char spr;          /* 8: the sprite of the leader's portrait */
} LFACE_WORK;

typedef struct {
    unsigned char player;       /* 0 */
    char b1;                    /* 1 */
    char b2;                    /* 2 */
} LCURSOR_WORK;

typedef struct {
    unsigned char player;       /* 0 */
    char b1;                    /* 1 */
    char unk2[2];
    short x;                    /* 4 */
    short y;                    /* 6 */
    float z;                    /* 8 */
    char unk12[132];
    short w144;                 /* 144 */
    char b146;                  /* 146 */
} LPANEL_WORK;

typedef struct {
    int player;                /* 0 */
    int slot;                  /* 4 */
    int l8;                    /* 8 */
    int l12;                   /* 12 */
    int l16;                   /* 16 */
    int l20;                   /* 20 */
    int unk24;
    int l28;                   /* 28 */
    int l32;                   /* 32 */
    int blink;                 /* 36 */
    short x;                    /* 40 */
    short y;                    /* 42 */
    float z;                    /* 44 */
} LMEMBER_WORK;

/* the order select's tasks */
typedef struct {
    unsigned char player;       /* 0 */
    char state;                 /* 1: 50 when the order is in */
    char unk2[2];
    int l4;                    /* 4 */
    int spr;                   /* 8: the sprite it waits on */
} OFACE_WORK;

typedef struct {
    unsigned char player;       /* 0 */
    char b1;                    /* 1: members placed so far */
    unsigned char b2;           /* 2: the buttons used, a bit each */
    char b3;                    /* 3: 1 when done */
    unsigned char b4;           /* 4: bit 7 a random order, 0-5 which */
} OCURSOR_WORK;

extern unsigned int D_009BA208[];    /* the board's settings */
extern char D_009BD9F8_2;
void func_0013AFC0(TASK *t);
void func_00139620(TASK *t);
void func_001394B0(TASK *t);
void func_001395B0(TASK *t);
void func_00139D50(TASK *t);
void func_0013A500(TASK *t);
void func_00155A10(void);
void func_00156390(const char *name);
void func_0014D1F0(void);
void func_00197F80(void);
void func_0030D6C0(TASK *t);
void func_0030D750(TASK *t);
void func_00130800(void);
void func_00139440(TASK *t);
void func_0019FE60(int player);
void func_00137130(int player, short c);
void func_0014CC60(void);
void func_00136040(TASK *t);
void njSetBackColor(unsigned int c1, unsigned int c2, unsigned int c3);
void func_003236D0(void);
void func_00137260(TASK *t);
void func_00137710(TASK *t);
void func_00137BA0(TASK *t);
void func_00137FC0(TASK *t);
void func_001380F0(TASK *t);
void func_00138C50(TASK *t);
void func_00155CA0(TASK *t);
void func_00175EE0(void);
void func_001354A0(TASK *t);
void func_00134930_2(TASK *t);
void func_00134960(TASK *t);

/* the computer's teams: 11 teams of three, then 7 characters alone */
char D_0035C4A0[18][3] = {
    { 0, 1, 2 }, { 3, 4, 5 }, { 6, 7, 8 }, { 9, 10, 11 }, { 12, 13, 14 }, { 15, 16, 17 },
    { 18, 19, 20 }, { 21, 22, 23 }, { 24, 25, 26 }, { 27, 28, 29 }, { 30, 31, 32 },
    { 33, -1, -1 }, { 34, -1, -1 }, { 35, -1, -1 }, { 36, -1, -1 }, { 37, -1, -1 },
    { 38, -1, -1 }, { 39, -1, -1 },
};

/* the character select's 47 texture files */
extern char *g_8C1280DC[47];

/* the select's grid: the 40 places, where they are drawn and where each direction leads */
extern GRID D_0035C550[40];

/* each character's small portrait on the select's texture */
TEXPOS D_0035C730[40] = {
    { 0, 616 }, { 56, 616 }, { 112, 616 }, { 168, 616 }, { 224, 616 }, { 280, 616 }, { 336, 616 },
    { 392, 616 }, { 448, 616 }, { 504, 616 }, { 560, 616 }, { 616, 616 }, { 672, 616 },
    { 728, 616 }, { 784, 616 }, { 840, 616 }, { 896, 616 }, { 952, 616 }, { 0, 672 }, { 56, 672 },
    { 112, 672 }, { 168, 672 }, { 224, 672 }, { 280, 672 }, { 336, 672 }, { 392, 672 },
    { 448, 672 }, { 504, 672 }, { 560, 672 }, { 616, 672 }, { 672, 672 }, { 728, 672 },
    { 784, 672 }, { 840, 672 }, { 896, 672 }, { 952, 672 }, { 0, 728 }, { 56, 728 }, { 112, 728 },
    { 168, 728 },
};

/* the same, for a hidden character still locked */
TEXPOS D_0035C7F0[40] = {
    { 0, 888 }, { 56, 888 }, { 112, 888 }, { 168, 888 }, { 224, 888 }, { 280, 888 }, { 336, 888 },
    { 392, 888 }, { 448, 888 }, { 504, 888 }, { 560, 888 }, { 616, 888 }, { 672, 888 },
    { 728, 888 }, { 784, 888 }, { 840, 888 }, { 896, 888 }, { 952, 888 }, { 0, 944 }, { 56, 944 },
    { 112, 944 }, { 168, 944 }, { 224, 944 }, { 280, 944 }, { 336, 944 }, { 392, 944 },
    { 448, 944 }, { 504, 944 }, { 560, 944 }, { 616, 944 }, { 672, 944 }, { 728, 944 },
    { 784, 944 }, { 840, 944 }, { 896, 944 }, { 952, 944 }, { 224, 728 }, { 280, 728 },
    { 336, 728 }, { 392, 728 },
};

/* the sizes of the leader and order select's 7 textures */
extern TEXSIZE g_8C129018[7];

/* the leader and order select's sprite frames */
extern FRAME g_8C129034[69];

/* the leader and order select's portraits, by character (0 none) */
extern char *g_8C1293FC[42];

/* the file's variables, in the order they have in RAM (8C18EF28-8C18F444) */
short D_00415978[2];
short D_00415970[2];
TASK *D_00415C48[2];
TASK *D_00415C30[2][3];
TASK *D_00415C28[2];
TASK *D_00415C20[2];
TASK *D_00415C18_2[2];
TASK *D_00415C10[2];
TASK *D_00415C08[2];
TASK *D_00415C00[2];
unsigned char D_00415BF8;
unsigned short D_00415AE0[9][4][3];
char D_00415AA0[64];                    /* the computer's picks so far */
unsigned short D_00415A98;               /* the hidden characters unlocked, a bit each */
void *g_8C18F09C[47];
unsigned char D_004159B8;               /* frames */
unsigned char D_004159B0[2];            /* each player's slot, bit 7 when just chosen */
unsigned char D_004159A8[3];            /* each slot: 255 free, else the player in it */
unsigned char D_004159A0[4];
unsigned char D_00415998[4];
unsigned short D_00415980[4][3];
short D_00415968[2];                    /* the select's time: seconds, frames */
unsigned short D_00415960;
int D_00415958;
int D_00415950;
void *g_8C18F18C[7];
NJS_TEXNAME g_8C18F1A8[7];
unsigned char D_004158C0;
char D_004158B8_2;
unsigned char D_004158B0;
char D_004158A8;                        /* set when both orders are in */
char D_004158A0[4];                     /* each player: 1 a human picks the leader */
int D_00415898;
int D_00415608;

extern NJS_TEXLIST g_8C1294A4;
extern char *g_8C1294AC;
extern NJS_TEXLIST D_0035D840_2;

/* the play time each hidden character needs */
extern UNLOCK g_8C1294B8[5];
extern unsigned char D_009E9780;       /* the mode */
extern unsigned char D_00415D28;
extern unsigned char D_01DCF360;
extern unsigned char D_0092F35A;       /* 1 and 3: one against one, no teams */
void func_0032D410(TASK *t);
void func_00350D80_2(void);
void func_00314DA0(void *tex, void *data, int count, float x, float y, float z);
extern char D_0035D838[];
extern unsigned char D_009E9748;       /* the side of the one who plays when one chooses for both */
int func_00351290(void);
int func_00351300(void);

int func_00342E90(void);
void func_003541D0(int player, void *cur);
void func_0032C7D0(void);
void func_00156380(void *fn);
extern char D_0035D840[];
void func_003515D0(TASK *t);

extern unsigned int D_01DFBEE4;       /* the practice mode's inputs */
extern unsigned char D_009E9720;       /* the practice dummy's side */
int func_001A3420(int player, int kind, int mask);
int func_00350E10(void);
int func_00350FF0(void);

extern char D_009BD9F8;
extern int D_009BDA10;
extern unsigned char D_0092F35B;
extern unsigned char D_0092F35C;
extern unsigned char D_009CB270;
extern unsigned char D_009CB273;

extern TASK *D_00415C18[];
int func_00351390(void);
int func_00351420(void);

void func_00312A10(int bank, int pal);

/* the character select's starting values */
void func_00130800(void)
{
    D_00415978[1] = 90;
    D_00415978[0] = 20;
    D_00415970[1] = 60;
    D_00415970[0] = 10;
    D_00415960 = 0;
}

extern const int g_8C110528[5];

extern unsigned short D_00415A98; extern unsigned char D_009E9780; extern unsigned short D_009BEC80; extern unsigned int D_01DFBEE4; extern int func_00342E60(void);
#ifdef KOFXI_PORT
extern unsigned short port_unlocked(void);
#else
#define port_unlocked() D_009BEC80
#endif
/* which of the five hidden characters the board's play time has unlocked */
void func_00130840(int check)
{
    int v;
    D_00415A98 = 0;
    if (D_009E9780 == 13 && func_00342E60() == 0)
        return;
    D_00415A98 = port_unlocked() & 0x1F;
    D_00415A98 |= port_unlocked() & 0x3F80;
    if (D_009E9780 == 13 && func_00342E60() == 1)
        return;
    D_00415A98 |= port_unlocked() & 0x60;
    if (D_009E9780 == 7) {
        v = D_01DFBEE4;
        if (v & 0x200)
            D_00415A98 |= 0x80;
        if (v & 0x400)
            D_00415A98 |= 0x100;
        if (v & 0x800)
            D_00415A98 |= 0x400;
        if (v & 0x1000)
            D_00415A98 |= 0x800;
    }
}

/* the computer's teams for 9 stages, 4 at a time: a random team not taken yet */
void func_00130980(int unused)
{
    unsigned char r;
    unsigned char c;
    char pick;
    int i;
    int j;
    int p;
    int k;
    int ok;
    char used[21];

    r = 0;
    c = 0;
    pick = -1;
    func_00132240();
    for (p = 0; p < 4; p++) {
        for (i = 0; i < 21; i++) {
            used[i] = 0;
        }
        for (i = 0; i < 9; i++) {
            r = (int)(njRandom() * 11.0f);
            for (j = 0; j < 11; j++) {
                c = (r + j) % 11;
                ok = 1;
                for (k = 0; k < p; k++) {
                    if (D_00415AE0[i][k][0] == D_0035C4A0[c][0]) {
                        ok = 0;
                    }
                }
                if (ok) {
                    if (!used[c]) {
                        pick = c;
                        used[c] = 1;
                        break;
                    }
                }
            }
            if (pick == -1) {
                pick = r;
            }
            for (j = 0; j < 3; j++) {
                D_00415AE0[i][p][j] = D_0035C4A0[pick][j];
            }
        }
    }
}

void func_00130E30(TASK *t)
{
    func_001A0CC0();
    func_00155DA0(func_00130E70, t);
}

#ifdef KOFXI_PORT
int port_how_to_play(void);                 /* port/src/language.c: Vans's pictures are there */
#endif

void func_00130E70(TASK *t)
{
    D_009BD9D0 = 255;
    func_00155940();
    if (D_0092F364 & 0x40 PORT_ONLY(|| port_how_to_play())) {
        func_00155DA0(func_00329840, t);
    } else {
        func_00155DA0(func_00130EE0, t);
    }
}

void func_001A4B00(void); void func_0032C7D0(void);
void func_00134850(TASK *t);
void func_00131170(TASK *t);
/* start "CharaDirector" */
void func_00130EE0(TASK *t)
{
    char unused[84];
    func_001A4B00();
    func_0032C7D0();
    func_001A0D40();
    func_001A0CC0();
    func_001558C0();
    njSetBackColor(0, 0, 0);
    func_001A0530(769);
    func_00156340(func_00134850);
    D_00415958 = 0;
    D_00415950 = 0;
    func_00155B50(func_00131170, "CharaDirector", 9, 4, 0);
    func_00155DA0(func_00130FA0, t);
    D_004158C0 = 0;
    func_00130800();
    D_00415960 = 0;
    return;
}

/* each frame of the character select: the player whose turn it is takes the first free slot */
void func_00130FA0(TASK *t)
{
    int unused8;
    int i;
    unsigned char s;

    D_004159B0[0] &= 0x7F;
    D_004159B0[1] &= 0x7F;
    if (D_004159B8 & 1) {
        s = D_004159B0[0];
        for (i = 0; i < 3; i++) {
            if (D_004159A8[i] == 255) {
                D_004159A8[i] = 0;
                D_004159A8[s] = 255;
                D_004159B0[0] = i | 0x80;
                break;
            }
        }
    } else {
        s = D_004159B0[1];
        for (i = 0; i < 3; i++) {
            if (D_004159A8[i] == 255) {
                D_004159A8[i] = 1;
                D_004159A8[s] = 255;
                D_004159B0[1] = i | 0x80;
                break;
            }
        }
    }
    D_004159B8++;
    if (D_00415950) {
        func_001A0CC0();
        func_00155DA0(func_00131100, t);
    }
}

void func_00131100(TASK *t)
{
    D_009BD9D0 = 255;
    func_00155940();
    func_00131C70();
    if (D_009E9780 == 13) {
        func_00156380(func_003515D0);
    } else {
        func_00155DC0(t);
    }
}

/* the character select itself: set up, start the cursors, panels and faces, count the time down
 * until both players are done, then the leader select (func_0014E340) */
void func_00131480(TASK *t)
{
    int i;
    int j;
    TASK *nt;
    CURSOR_WORK *cur;
    FACE_WORK *face;
    PANEL_WORK *plate;
    PANEL_WORK *mem;
    int unused8;
    int unused4;
    int r;

    switch (D_00415958) {
    case 0:
        func_001A0C00();
        njSetTexture(&D_0035D840_2);
        njSetPaletteMode(0);
        func_0012F700(256, 256, D_00415608);
        func_0012F700(512, 256, D_00415608 + 2560);
        njSetPaletteBankNum(7, 16);
        njSetPaletteBankNum(12, 32);
        njSetBackColor(0xFFFFFF, 0xFFFFFF, 0xFFFFFF);
        func_00322B60();
        func_00323890(1, 1, 0);
        func_00323890(0, 1, 0);
        func_00323890(3, 1, 0);
        func_00323890(2, 1, 0);
        func_0014E3F0(1034, 0);
        func_0014E3F0(356, 0);
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 3; j++) {
                D_00415980[i][j] = 255;
            }
        }
        for (i = 0; i < 4; i++) {
            r = njRandom() * 11.0f;
            if (!(teams[i].f80 & 8)) {
                for (j = 0; j < 3; j++) {
                    if (teams[i].team[j].b4 != 255) {
                        switch (teams[i].team[j].b0) {
                        case 0:
                        break;
                        case 1:
                        teams[i].team[j].b4 = func_00132290(i, teams[i].team[j].b4, 4);
                        break;
                        case 2:
                        teams[i].team[j].b4 = D_0035C4A0[r][j];
                        break;
                        }
                    }
                }
            }
        }
        D_00415958 = 1;
        break;
    case 1:
        if (func_00323B40(0, 0)) {
            D_00415958 = 16;
        } else {
            break;
        }
    case 16:
        if (D_009E9780 == 13) {
            func_00350D80_2();
        }
        nt = func_00155B50(func_001325D0, "1P CTRL", 12, 28, 0);
        cur = nt->work;
        cur->player = 0;
        cur->w6 = 0;
        cur->w4 = 0;
        cur->z = func_00322E60(94, 0);
        cur->w10 = 0;
        cur->b12 = 0;
        cur->w8 = 0;
        cur->b19 = 0;
        cur->sel[0] = cur->w4;
        if (D_009E9780 == 7) {
            func_003541D0(0, cur);
        }
        if (D_009E9780 == 13) {
            if (func_00342E90()) {
                if (teams[0].b10 == 1) {
                    cur->b12 = 1;
                }
            }
        }
        nt = func_00155B50(func_001325D0, "2P CTRL", 12, 28, 0);
        cur = nt->work;
        cur->player = 1;
        cur->w6 = 0;
        cur->w4 = 5;
        cur->w10 = 0;
        cur->z = func_00322E60(104, 0);
        cur->b12 = 0;
        cur->w8 = 0;
        cur->b19 = 0;
        cur->sel[0] = cur->w4;
        if (D_009E9780 == 7) {
            func_003541D0(1, cur);
        }
        if (D_009E9780 == 13) {
            if (func_00342E90()) {
                if (teams[1].b10 == 1) {
                    cur->b12 = 1;
                }
            }
        }
        nt = func_00155B50(func_00134000, "MEMBER", 12, 12, 0);
        mem = nt->work;
        mem->player = 0;
        mem->w4 = 0;
        mem->w6 = 0;
        mem->z = func_00322E60(108, 0);
        nt = func_00155B50(func_00134000, "MEMBER", 12, 12, 0);
        mem = nt->work;
        mem->player = 1;
        mem->w4 = 0;
        mem->w6 = 0;
        mem->z = func_00322E60(111, 0);
        nt = func_00155B50(func_001338A0, "1P Plate", 12, 12, 0);
        plate = nt->work;
        plate->player = 0;
        plate->w4 = 0;
        plate->w6 = 0;
        plate->z = func_00322E60(114, 0);
        nt = func_00155B50(func_001338A0, "2P Plate", 12, 12, 0);
        plate = nt->work;
        plate->player = 1;
        plate->w4 = 0;
        plate->w6 = 0;
        plate->z = func_00322E60(115, 0);
        nt = func_00155B50(func_001334A0, "1P FACE", 12, 16, 0);
        face = nt->work;
        face->player = 0;
        face->w8 = 0;
        face->w10 = 0;
        face->z = func_00322E60(3, 0);
        nt = func_00155B50(func_001334A0, "2P FACE", 12, 16, 0);
        face = nt->work;
        face->player = 1;
        face->w8 = 0;
        face->w10 = 0;
        face->z = func_00322E60(5, 0);
        D_00415958 = 17;
        break;
    case 17:
        if (func_00131CD0()) {
            if (!func_00323B70(4, 0)) {
                func_00323890(4, 1, 0);
            }
        } else {
            if (func_00323B70(4, 0)) {
                func_00323980(4, 0);
            }
        }
        if (D_009E9780 == 13) {
            D_00415978[1]--;
            if (D_00415978[1] < 0) {
                D_00415978[1] = 60;
                D_00415978[0]--;
            }
        }
        if (D_00415978[0] < 0) {
            func_001A0CC0();
            D_00415960 = 1;
            D_00415978[0] = 0;
        }
        if (D_00415BF8 == 3) {
            func_001A0CC0();
            D_00415968[1] = 60;
            D_00415968[0] = 0;
            D_00415960 = 0;
            D_00415958 = 18;
        }
        break;
    case 18:
        D_00415968[1]--;
        if (D_00415968[1] < 0) {
            D_00415968[1] = 60;
            D_00415968[0]--;
        }
        if (D_00415968[0] < 0) {
            D_00415960 = 1;
            D_00415968[0] = 0;
        }
        if (D_00415960) {
            D_00415958 = 19;
        }
        break;
    case 19:
        func_0014E340();
        func_00323890(5, 1, 0);
        D_00415958 = 20;
        break;
    case 20:
        if (func_00323B40(5, 0)) {
            D_00415958 = 48;
        }
        break;
    case 48:
        D_00415950 = 1;
        njSetBackColor(0, 0, 0);
        break;
    }
}

#ifdef NON_MATCHING
/* 0x131C70, not matching yet */
/* free the select's textures and palette */
void func_00131C70(void)
{
    int i;

    for (i = 0; i < sizeof g_8C1280DC / sizeof g_8C1280DC[0]; i++) {
        func_0018F420(&g_8C18F09C[i]);
    }
    njReleaseTexture(&D_0035D840_2);
    func_0018F420(&D_00415608);
    func_00322A70();
    func_0018F5A0();
}
#endif

/* whether any hidden character is open (by the settings or the play time) */
int func_00131CD0(void)
{
    int r;

    r = 0;
    if (D_009BA210[0] & 1) {
        r = 1;
    }
    if (D_009BA210[0] & 2) {
        r = 1;
    }
    if (D_009BA210[0] & 4) {
        r = 1;
    }
    if (D_009BA210[0] & 8) {
        r = 1;
    }
    if (D_009BA210[0] & 16) {
        r = 1;
    }
    if (D_009BA210[0] & 32) {
        r = 1;
    }
    if (D_009BA210[0] & 64) {
        r = 1;
    }
    if (D_00415A98 & 1) {
        r = 1;
    }
    if (D_00415A98 & 2) {
        r = 1;
    }
    if (D_00415A98 & 4) {
        r = 1;
    }
    if (D_00415A98 & 8) {
        r = 1;
    }
    if (D_00415A98 & 16) {
        r = 1;
    }
    if (D_00415A98 & 32) {
        r = 1;
    }
    if (D_00415A98 & 64) {
        r = 1;
    }
    if (D_00415A98 & 128) {
        r = 1;
    }
    if (D_00415A98 & 256) {
        r = 1;
    }
    if (D_00415A98 & 512) {
        r = 1;
    }
    if (D_00415A98 & 1024) {
        r = 1;
    }
    if (D_00415A98 & 2048) {
        r = 1;
    }
    if (D_00415A98 & 4096) {
        r = 1;
    }
    if (D_00415A98 & 8192) {
        r = 1;
    }
    return r;
}

/* whether character c can't be picked by player: hidden and locked, or already in the team */
int func_00131E40(int player, unsigned short c, int check)
{
    int j;
    int bad;

    bad = 0;
    if (check && D_0035C550[c].b0 == -1) {
        bad = 1;
    }
    if (D_0035C550[c].b0 >= 1) {
        switch (c) {
        case 33:
            if (!(D_00415A98 & 1)) {
                bad = 1;
            }
            if (D_009BA210[0] & 1) {
                bad = 0;
            }
            break;
        case 34:
            if (!(D_00415A98 & 2)) {
                bad = 1;
            }
            if (D_009BA210[0] & 2) {
                bad = 0;
            }
            break;
        case 35:
            if (!(D_00415A98 & 4)) {
                bad = 1;
            }
            if (D_009BA210[0] & 4) {
                bad = 0;
            }
            break;
        case 36:
            if (!(D_00415A98 & 8)) {
                bad = 1;
            }
            if (D_009BA210[0] & 8) {
                bad = 0;
            }
            break;
        case 37:
            if (!(D_00415A98 & 16)) {
                bad = 1;
            }
            if (D_009BA210[0] & 16) {
                bad = 0;
            }
            break;
        case 38:
            if (!(D_00415A98 & 32)) {
                bad = 1;
            }
            if (D_009BA210[0] & 32) {
                bad = 0;
            }
            break;
        case 39:
            if (!(D_00415A98 & 64)) {
                bad = 1;
            }
            if (D_009BA210[0] & 64) {
                bad = 0;
            }
            break;
        case 40:
            break;
        case 41:
            if (!(D_00415A98 & 128)) {
                bad = 1;
            }
            break;
        case 42:
            if (!(D_00415A98 & 256)) {
                bad = 1;
            }
            break;
        case 43:
            if (!(D_00415A98 & 512)) {
                bad = 1;
            }
            break;
        case 44:
            if (!(D_00415A98 & 1024)) {
                bad = 1;
            }
            break;
        case 45:
            if (!(D_00415A98 & 2048)) {
                bad = 1;
            }
            break;
        case 46:
            if (!(D_00415A98 & 4096)) {
                bad = 1;
            }
            break;
        case 47:
            if (!(D_00415A98 & 8192)) {
                bad = 1;
            }
            break;
        }
    }
    if (!bad && !(D_009BA210[0] & 128)) {
        for (j = 0; j < 3; j++) {
            if (teams[player].team[j].b4 == c) {
                bad = 1;
            }
        }
    }
#ifndef KOFXI_PORT                      /* in the PC port they are two characters as any other */
    if (!bad && c == 47) {
        for (j = 0; j < 3; j++) {
            if (teams[player].team[j].b4 == 30) {
                bad = 1;
            }
        }
    }
    if (!bad && c == 30) {
        for (j = 0; j < 3; j++) {
            if (teams[player].team[j].b4 == 47) {
                bad = 1;
            }
        }
    }
#endif
    return bad;
}

/* forget the computer's picks */
void func_00132240(void)
{
    int i;

    for (i = 0; i < 64; i++) {
        D_00415AA0[i] = 0;
    }
}

/* move player's cursor from c (0 up, 1 down, 2 left, 3 right, 4 random, 5 next) to a
 * character it can take */
unsigned short func_00132290(int player, unsigned short c, int dir)
{
    unsigned short next;
    unsigned short cur;
    unsigned short start;
    int unused4;
    int bad;

    cur = c;
    start = c;
    switch (dir) {
    case 0:
        do {
            cur = next = D_0035C550[cur].up;
            if (start == cur) {
                cur = next = D_0035C550[cur].up;
                cur = next = D_0035C550[cur].right;
                start = cur;
            }
            bad = func_00131E40(player, next, 0);
        } while (bad);
        break;
    case 1:
        do {
            cur = next = D_0035C550[cur].down;
            if (start == cur) {
                cur = next = D_0035C550[cur].down;
                cur = next = D_0035C550[cur].right;
                start = cur;
            }
            bad = func_00131E40(player, next, 0);
        } while (bad);
        break;
    case 2:
        do {
            cur = next = D_0035C550[cur].left;
            if (start == cur) {
                cur = next = D_0035C550[cur].left;
                cur = next = D_0035C550[cur].down;
                start = cur;
            }
            bad = func_00131E40(player, next, 0);
        } while (bad);
        break;
    case 3:
        do {
            cur = next = D_0035C550[cur].right;
            if (start == cur) {
                cur = next = D_0035C550[cur].right;
                cur = next = D_0035C550[cur].down;
                start = cur;
            }
            bad = func_00131E40(player, next, 0);
        } while (bad);
        break;
    case 4:
        do {
            cur = next = njRandom() * 48.0f;
            bad = func_00131E40(player, next, 1);
        } while (bad);
        break;
    case 5:
        do {
            cur = next = D_0035C550[cur].right;
            if (start == cur) {
                cur = next = D_0035C550[cur].right;
                cur = next = D_0035C550[cur].down;
                break;
            }
            bad = func_00131E40(player, next, 1);
        } while (bad);
        break;
    }
    return cur;
}

unsigned short func_00171BE0(int player, int kind);

/* a player's cursor on the select, each frame: pick a character (or a random one, or a whole
 * team), draw the cursor and the picked ones, and say when the player is done */
void func_001325D0(TASK *t)
{
    unsigned short in;
    CURSOR_WORK *cur;
    int player;
    unsigned short k;
    int side;
    int j;
    int n;
    int r;
    struct {
        char data[584];
        int count;
        void *ptr;
    } batch;
    PLAYER *p;
    unsigned char a;
    char b;
    float z;
    TEXPOS *pos;

    batch.count = 0;
    batch.ptr = batch.data;
    cur = t->work;
    player = cur->player;
    p = &teams[player];
    if (teams[player].b10 == 1) {
        if (p->f80 & 1) {
            if (p->f80 & 8) {
                D_004159A0[player] = p->team[0].b4;
                D_00415BF8 |= 1 << player;
                p->f80 |= 1;
                for (j = 0; j < 3; j++) {
                D_00415980[player][j] = teams[player].team[j].b4;
                }
            } else {
                if (D_004159B0[player & 1] & 128) {
                    r = njRandom() * 11.0f;
                    D_00415998[player] = 0;
                    for (j = 0; j < 3; j++) {
                        switch (teams[player].team[j].b0) {
                        case 0:
                        D_00415980[player][j] = teams[player].team[j].b4;
                        break;
                        case 1:
                        D_00415998[player] = 1;
                        cur->w4 = func_00132290(player, cur->w4, 4);
                        D_00415980[player][j] = cur->w4;
                        break;
                        case 2:
                        D_00415998[player] = 2;
                        cur->w4 = D_0035C4A0[r][j];
                        D_00415980[player][j] = D_0035C4A0[r][j];
                        break;
                        }
                    }
                    if (!D_00415998[player]) {
                        p->f80 |= 9;
                    }
                }
            D_004159A0[player] = D_00415980[player][0];
                in = func_00171BE0(player, 2);
                if (D_00415960) {
                    in = 256;
                }
                if (D_00415BF8 & ~(1 << player) & 3) {
                    in = 256;
                }
                if (in & 0xF00) {
                    D_00415BF8 |= 1 << player;
                    p->f80 |= 9;
                    func_0014E3F0(312, 0);
                    for (j = 0; j < 3; j++) {
                    D_00415980[player][j] = teams[player].team[j].b4;
                    }
                }
            }
        } else {
            if (cur->w6 >= p->b5) {
                D_004159A0[player] = p->team[p->b5 - 1].b4;
                if (D_009E9780 == 13) {
                    if (!(D_00415BF8 & (1 << player)) && func_00350E10()) {
                        D_00415BF8 |= 1 << player;
                        p->f80 |= 9;
                    }
                } else {
                    D_00415BF8 |= 1 << player;
                    p->f80 |= 9;
                }
            } else {
                in = func_00171BE0(player, 1);
                if (!(D_009E9780 == 7 && (D_01DFBEE4 & 0xB01E00)) && !(D_009E9780 == 13 && func_00342E90())
                    && (in & 0x2000)) {
                    k = func_00171BE0(player, 2);
                    if (k & 1) {
                        if (cur->b12) {
                        cur->b12 = 0;
                        } else {
                        cur->b12 = 1;
                        }
                    }
                    if (k & 2) {
                        if (cur->b12) {
                        cur->b12 = 0;
                        } else {
                        cur->b12 = 1;
                        }
                    }
                    if (k & 12) {
                        if (cur->b12) {
                        cur->b12 = 0;
                        } else if (cur->w6 == 0) {
                        if (D_0092F35A == 1) {
                            cur->b12 = 1;
                        } else if (D_0092F35A == 3) {
                            cur->b12 = 1;
                        } else {
                            cur->b12 = 2;
                        }
                        } else {
                        cur->b12 = 1;
                        }
                    }
                }
                if (D_004159B0[player & 1] & 128) {
                    in = func_00171BE0(player, 7);
                    in |= cur->w10;
                    if (D_00415960) {
                        in = 256;
                    }
                    if (D_009E9780 == 7) {
                        if (player == D_009E9720 && (D_01DFBEE4 & 0x901E00)) {
                            in &= 0xFF00;
                        }
                        if (player == D_009E9720 && (D_01DFBEE4 & 0x200000)) {
                            in &= 0xFF00;
                            cur->b12 = 1;
                        }
                    }
                    switch (cur->b12) {
                    case 0:
                        if (in & 1) {
                        cur->w4 = func_00132290(player, cur->w4, 0);
                        }
                        if (in & 2) {
                        cur->w4 = func_00132290(player, cur->w4, 1);
                        }
                        if (in & 4) {
                        cur->w4 = func_00132290(player, cur->w4, 2);
                        }
                        if (in & 8) {
                        cur->w4 = func_00132290(player, cur->w4, 3);
                        }
                        if ((in & 0xFF) && cur->w8 == 0) {
                        func_0014E3F0(293, 0);
                        cur->w8 = 3;
                        }
                        cur->sel[0] = cur->w4;
                        cur->how[0] = 0;
                        break;
                    case 1:
                        if (!(in & 0x2000)) {
                        if (in & 0xFF) {
                            cur->b12 = 0;
                            if (D_009E9780 == 13 && func_00342E90()) {
                                cur->b12 = 1;
                            }
                        }
                        }
                        func_0014E3F0(293, 0);
                        cur->w4 = func_00132290(player, cur->w4, 4);
                        cur->sel[0] = cur->w4;
                        cur->how[0] = 1;
                        break;
                    case 2:
                        if (!(in & 0x2000)) {
                        if (in & 0xFF) {
                            cur->b12 = 0;
                            if (D_009E9780 == 13 && func_00342E90()) {
                                cur->b12 = 1;
                            }
                        }
                        }
                        func_0014E3F0(293, 0);
                        r = njRandom() * 11.0f;
                        cur->w4 = D_0035C4A0[r][0];
                        cur->sel[0] = D_0035C4A0[r][0];
                        cur->sel[1] = D_0035C4A0[r][1];
                        cur->sel[2] = D_0035C4A0[r][2];
                        cur->how[0] = 2;
                        cur->how[1] = 2;
                        cur->how[2] = 2;
                        break;
                    }
                    cur->w10 = 0;
                } else {
                    cur->w10 = func_00171BE0(player, 7) | cur->w10;
                }
                switch (cur->b12) {
                case 0:
                case 1:
                    n = 1;
                    break;
                case 2:
                    n = 3;
                    break;
                }
                in = func_00171BE0(player, 2);
                if (D_00415960) {
                    in = 256;
                }
                for (j = 0; j < n; j++) {
                    cur->w4 = cur->sel[j];
                    if (in & 0xCF00) {
                        if (!func_00131E40(player, cur->w4, 1)) {
                        in = func_00171BE0(player, 1);
                        if (D_00415960) {
                            in = 256;
                        }
                        in &= 0xDFFF;
                        side = player;
                        if (D_009E9780 == 8) {
                            side = D_009E9748;
                        }
                        if (func_001A3420(side, 1, 0x400)) {
                            in |= 0x2000;
                        }
                        a = func_0013B150(in);
                        teams[player].team[cur->w6].b5 = 255;
                        b = func_0013B010(cur->w4, a);
                        D_00415980[player][cur->w6] = cur->w4;
                        teams[player].team[cur->w6].b4 = cur->w4;
                        teams[player].team[cur->w6].b5 = b;
                        teams[player].team[cur->w6].b6 = b;
                        teams[player].team[cur->w6].b0 = cur->how[j];
                        cur->w6++;
                        }
                    }
                }
                z = 0.0f;
                for (j = 0; j < n; j++) {
                    cur->w4 = cur->sel[j];
                    if (D_0035C550[cur->w4].b0 == -1) {
                        pos = &D_0035C7F0[cur->w4];
                    } else {
                        pos = &D_0035C730[cur->w4];
                    }
                    cur->x = D_0035C550[cur->w4].x;
                    cur->y = D_0035C550[cur->w4].y;
                    switch (player) {
                    case 0:
                        if (cur->b19 & 8) {
                        func_0013ADF0(&batch.count, 3, -11, -11, z, 0, 0, 64, 64, 1.0f, 1.0f, 0, 0, 0, 64, 64,
                                   -1, -1, -1, -1);
                        } else {
                        func_0013ADF0(&batch.count, 4, -11, -11, z, 0, 0, 64, 64, 1.0f, 1.0f, 0, 0, 0, 64, 64,
                                   -1, -1, -1, -1);
                        }
                    func_0013ADF0(&batch.count, 0, -7, -7, z + 0.03f, pos->u, pos->v, 56, 56, 1.0f, 1.0f, 1, 0,
                               0, 1024, 1024, -1, -1, -1, -1);
                        break;
                    case 1:
                        if (cur->b19 & 8) {
                        func_0013ADF0(&batch.count, 5, -11, -11, z, 0, 0, 64, 64, 1.0f, 1.0f, 0, 0, 0, 64, 64,
                                   -1, -1, -1, -1);
                        } else {
                        func_0013ADF0(&batch.count, 6, -11, -11, z, 0, 0, 64, 64, 1.0f, 1.0f, 0, 0, 0, 64, 64,
                                   -1, -1, -1, -1);
                        }
                    func_0013ADF0(&batch.count, 0, -7, -7, z + 0.03f, pos->u, pos->v, 56, 56, 1.0f, 1.0f, 0, 0,
                               0, 1024, 1024, -1, -1, -1, -1);
                        break;
                    }
                    func_00314DA0(D_0035D840, batch.data, batch.count, cur->x, cur->y, cur->z);
                }
                cur->w4 = cur->sel[0];
                D_004159A0[player] = cur->w4;
                D_00415998[player] = cur->b12 & 3;
                D_00415BF8 &= ~(1 << player);
                if (in & 0xCF00) {
                    if (D_0035C550[cur->w4].b0 != -1) {
                        func_0014E3F0(312, 0);
                    } else if (!D_00415960) {
                        func_0014E3F0(295, 0);
                    }
                    cur->w4 = func_00132290(player, cur->w4, 5);
                    cur->sel[0] = cur->w4;
                }
            }
        }
    } else if (D_009E9780 == 13) {
        if (!(D_00415BF8 & (1 << player)) && func_00350FF0()) {
            D_00415BF8 |= 1 << player;
        }
    } else {
        D_00415BF8 |= 1 << player;
    }
    if (cur->w8) {
        cur->w8--;
    }
    cur->b19++;
}

/* a player's face on the select: the picked character's portrait with its palette, in a turning
 * frame */
void func_001334A0(TASK *t)
{
    int unused244;
    FACE_WORK *face;
    int player;
    int bank2;
    int unused228;
    struct {
        char data[200];
        int count;
        void *ptr;
    } batch;
    int c;
    int unused4[5];

    unused228 = 0;
    batch.count = 0;
    batch.ptr = batch.data;
    face = t->work;
    player = face->player;
    face->l4++;
    face->l4 = face->l4 % 360;
    c = D_004159A0[player];
    if (c != 255) {
        bank2 = (c & 63) + 7;
        njSetTexture(&D_0035D840_2);
        if (c >= 41) {
            func_00312A10(bank2 - 1, D_00415608 + (c - 1) * 512);
        } else {
            func_00312A10(bank2, D_00415608 + c * 512);
        }
    }
    switch (player) {
    case 0:
        func_0013AEC0(&batch.count, 0, -75, -15, 0.0f, 9, 1, 366, 366, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1, -1,
                   -1, -1, 183, 183, 0, 0, 0, face->l4, 8192);
        if (c != 255) {
            if (c >= 41) {
        func_0013ADF0(&batch.count, bank2 - 1, -19, 40, 0.0f, 0, 0, 256, 256, 1.0f, 1.0f, 1, 0, 0, 256, 256, -1,
                   -1, -1, -1);
            } else {
        func_0013ADF0(&batch.count, bank2, -19, 40, 0.0f, 0, 0, 256, 256, 1.0f, 1.0f, 1, 0, 0, 256, 256, -1, -1,
                   -1, -1);
            }
        }
        break;
    case 1:
        func_0013AEC0(&batch.count, 0, 348, -15, 0.0f, 385, 1, 366, 366, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1,
                   -1, -1, -1, 183, 183, 0, 0, 0, 360 - face->l4, 8192);
        if (c != 255) {
            if (c >= 41) {
        func_0013ADF0(&batch.count, bank2 - 1, 404, 40, 0.0f, 0, 0, 256, 256, 1.0f, 1.0f, 0, 0, 0, 256, 256, -1,
                   -1, -1, -1);
            } else {
        func_0013ADF0(&batch.count, bank2, 404, 40, 0.0f, 0, 0, 256, 256, 1.0f, 1.0f, 0, 0, 0, 256, 256, -1, -1,
                   -1, -1);
            }
        }
        break;
    }
    func_00314DA0(D_0035D840, batch.data, batch.count, face->w8, face->w10, face->z);
}

/* a player's name plate: the picked character's name (or "random", "team") */
void func_001338A0(TASK *t)
{
    PANEL_WORK *plate;
    int player;
    int unused124;
    struct {
        char data[104];
        int count;
        void *ptr;
    } batch;
    int c;
    int unused4[3];
    unsigned char mode;

    unused124 = 0;
    batch.count = 0;
    batch.ptr = batch.data;
    plate = t->work;
    player = plate->player;
    c = D_004159A0[player];
    if (c != 255) {
        mode = D_00415998[player];
        switch (player) {
        case 0:
            switch (mode) {
            case 0:
                if (c == 14) {
                    switch (game_language) {
                    case 0:
                    func_0013ADF0(&batch.count, 0, 54, 328, 0.0f, (c % 7) * 136, (c / 7) * 24 + 392, 136, 24,
                               1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1, -1, -1, -1);
                        break;
                    case 1:
                    case 2:
                    default:
                    func_0013ADF0(&batch.count, 0, 54, 328, 0.0f, 0, 784, 136, 24, 1.0f, 1.0f, 0, 0, 0, 1024,
                               1024, -1, -1, -1, -1);
                        break;
                    }
                } else if (c >= 41) {
                func_0013ADF0(&batch.count, 0, 54, 328, 0.0f, (c - 41) * 136, 784, 136, 24, 1.0f, 1.0f, 0, 0, 0,
                           1024, 1024, -1, -1, -1, -1);
                } else {
                func_0013ADF0(&batch.count, 0, 54, 328, 0.0f, (c % 7) * 136, (c / 7) * 24 + 392, 136, 24, 1.0f,
                           1.0f, 0, 0, 0, 1024, 1024, -1, -1, -1, -1);
                }
                break;
            case 1:
            func_0013ADF0(&batch.count, 0, 54, 328, 0.0f, 816, 512, 136, 24, 1.0f, 1.0f, 0, 0, 0, 1024, 1024,
                       -1, -1, -1, -1);
                break;
            case 2:
            func_0013ADF0(&batch.count, 0, 54, 328, 0.0f, 680, 512, 136, 24, 1.0f, 1.0f, 0, 0, 0, 1024, 1024,
                       -1, -1, -1, -1);
                break;
            }
            break;
        case 1:
            switch (mode) {
            case 0:
                if (c == 14) {
                    switch (game_language) {
                    case 0:
                    func_0013ADF0(&batch.count, 0, 484, 328, 0.0f, (c % 7) * 136, (c / 7) * 24 + 392, 136, 24,
                               1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1, -1, -1, -1);
                        break;
                    case 1:
                    case 2:
                    default:
                    func_0013ADF0(&batch.count, 0, 484, 328, 0.0f, 0, 784, 136, 24, 1.0f, 1.0f, 0, 0, 0, 1024,
                               1024, -1, -1, -1, -1);
                        break;
                    }
                } else if (c >= 41) {
                func_0013ADF0(&batch.count, 0, 484, 328, 0.0f, (c - 41) * 136, 784, 136, 24, 1.0f, 1.0f, 0, 0,
                           0, 1024, 1024, -1, -1, -1, -1);
                } else {
                func_0013ADF0(&batch.count, 0, 484, 328, 0.0f, (c % 7) * 136, (c / 7) * 24 + 392, 136, 24, 1.0f,
                           1.0f, 0, 0, 0, 1024, 1024, -1, -1, -1, -1);
                }
                break;
            case 1:
            func_0013ADF0(&batch.count, 0, 484, 328, 0.0f, 816, 512, 136, 24, 1.0f, 1.0f, 0, 0, 0, 1024, 1024,
                       -1, -1, -1, -1);
                break;
            case 2:
            func_0013ADF0(&batch.count, 0, 484, 328, 0.0f, 680, 512, 136, 24, 1.0f, 1.0f, 0, 0, 0, 1024, 1024,
                       -1, -1, -1, -1);
                break;
            }
            break;
        }
    }
    func_00314DA0(D_0035D840, batch.data, batch.count, plate->w4, plate->w6, plate->z);
}

/* a player's three members on the select, small, in the order picked */
void func_00134000(TASK *t)
{
    PANEL_WORK *mem;
    int player;
    struct {
        char data[584];
        int count;
        void *ptr;
    } batch;

    mem = t->work;
    player = mem->player;
    batch.count = 0;
    batch.ptr = batch.data;
    switch (player) {
    case 0:
        if (D_00415980[player][0] != 255) {
            func_0013ADF0(&batch.count, 0, 260, 91, 0.0f,
                       (D_00415980[player][0] < 41 ? D_00415980[player][0] : D_00415980[player][0] - 1) % 18 * 56,
                       (D_00415980[player][0] < 41 ? D_00415980[player][0] : D_00415980[player][0] - 1) / 18 * 56 + 616,
                       56, 56, 1.0f, 1.0f, 1, 0, 0, 1024, 1024, -1, -1, -1, -1);
        }
        if (D_0092F35A != 1 && D_0092F35A != 3) {
            if (D_00415980[player][1] != 255) {
                func_0013ADF0(&batch.count, 0, 260, 148, 0.01f,
                           (D_00415980[player][1] < 41 ? D_00415980[player][1] : D_00415980[player][1] - 1) % 18 * 56,
                           (D_00415980[player][1] < 41 ? D_00415980[player][1] : D_00415980[player][1] - 1) / 18 * 56 + 616,
                           56, 56, 1.0f, 1.0f, 1, 0, 0, 1024, 1024, -1, -1, -1, -1);
            }
            if (D_00415980[player][2] != 255) {
                func_0013ADF0(&batch.count, 0, 260, 204, 0.02f,
                           (D_00415980[player][2] < 41 ? D_00415980[player][2] : D_00415980[player][2] - 1) % 18 * 56,
                           (D_00415980[player][2] < 41 ? D_00415980[player][2] : D_00415980[player][2] - 1) / 18 * 56 + 616,
                           56, 56, 1.0f, 1.0f, 1, 0, 0, 1024, 1024, -1, -1, -1, -1);
            }
        }
        break;
    case 1:
        if (D_00415980[player][0] != 255) {
            func_0013ADF0(&batch.count, 0, 325, 91, 0.0f,
                       (D_00415980[player][0] < 41 ? D_00415980[player][0] : D_00415980[player][0] - 1) % 18 * 56,
                       (D_00415980[player][0] < 41 ? D_00415980[player][0] : D_00415980[player][0] - 1) / 18 * 56 + 616,
                       56, 56, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1, -1, -1, -1);
        }
        if (D_0092F35A != 1 && D_0092F35A != 3) {
            if (D_00415980[player][1] != 255) {
                func_0013ADF0(&batch.count, 0, 325, 148, 0.01f,
                           (D_00415980[player][1] < 41 ? D_00415980[player][1] : D_00415980[player][1] - 1) % 18 * 56,
                           (D_00415980[player][1] < 41 ? D_00415980[player][1] : D_00415980[player][1] - 1) / 18 * 56 + 616,
                           56, 56, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1, -1, -1, -1);
            }
            if (D_00415980[player][2] != 255) {
                func_0013ADF0(&batch.count, 0, 325, 204, 0.02f,
                           (D_00415980[player][2] < 41 ? D_00415980[player][2] : D_00415980[player][2] - 1) % 18 * 56,
                           (D_00415980[player][2] < 41 ? D_00415980[player][2] : D_00415980[player][2] - 1) / 18 * 56 + 616,
                           56, 56, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1, -1, -1, -1);
            }
        }
        break;
    }
    func_00314DA0(D_0035D840, batch.data, batch.count, mem->w4, mem->w6, mem->z);
}

/* which players pick their leader themselves */
void func_00134660(void)
{
    int i;
    PLAYER *p;

    for (i = 0; i < 4; i++) {
        p = &teams[i];
        if (p->f80 & 2) {
            D_004158A0[i] = 1;
        } else {
            D_004158A0[i] = 0;
        }
    }
}

/* the leader select straight from the debug menu */
void func_001346C0(TASK *t)
{
    int unused;

    func_001A0D40();
    func_001558C0();
    func_00155A10();
    func_0014D1F0();
    func_00197F80();
    D_004158C0 = 0;
    D_004158B8_2 = 0;
    func_001A0D40();
    D_009BDA98 = 0;
    D_009BDAA0 = 2;
    D_0092F338_2 = 0;
    D_009BDA08 = 0;
    D_009BD9F8 = 0;
    D_009BDA10 = 0;
    func_001507E0();
    func_00130980(0);
    func_00130840(0);
    D_009E9780 = 0;
    D_0092F35A = 0;
    D_0092F35B = D_009CB270;
    D_0092F35C = D_009CB273;
    func_00155B50(func_001354A0, "LeaderDirector", 9, 4, 0);
    func_001A0530(260);
    func_00156340(func_0030D6C0);
    func_001A0CC0();
    func_00134660();
    func_00156390("LEADER SEL DEBUG");
    func_00155DA0(func_00134930_2, t);
}

void func_00134960(TASK *t)
{
    func_00155DA0(func_00139440, t);
}

/* "LeaderDirector": the computer's and the debug teams, then load the seven faces the select
 * shows and hand over to func_00136040 */
typedef struct {
    char unk0[0x2C];
    unsigned char b2C;
    unsigned char b2D[3];
    unsigned char b30;
} LINK2;
extern LINK2 D_01DFBED0_2;
extern void *D_00415930[7];
extern NJS_TEXNAME D_004158D8[7];
extern char D_0035D450[];
extern char D_0035D470[];
void func_0013B420(int n);
int func_0032CF10(char *name, int size);
void func_0032C890(int n, int size);
void *func_0032C8B0(int n, int i);
void func_0014BD10(void);
int func_0014BD50(int n);
void func_001369A0(TASK *t);
/* "LeaderDirector": the computer's and the debug teams, then load the seven faces the select
 * shows and hand over to func_00136040, or to func_001369A0 when it is one against one */
void func_001354A0(TASK *t)
{
    MEMBER *m;
    unsigned char r;
    int j2;
    int x;
    int i;
    int j;
    unsigned short c;
    char p;
    unsigned char ch;
    unsigned char lv[7];

    switch (D_004158C0) {
    case 0:
    for (i = 0; i < D_009BDAA0; i++) {
        if (teams[i].b10 == 1 && !(teams[i].f80 & 8)) {
            p = 11.0f * njRandom();
            for (j = 0; j < 3; j++) {
                m = &teams[i].team[j];
                switch (m->b0) {
                case 0: break;
                case 1:
                    do { c = 48.0f * njRandom(); } while (func_00131E40(i, c, 1));
                    m->b4 = c;
                    break;
                case 2: m->b4 = D_0035C4A0[p][j]; break;
                }
            }
        }
    }
    for (i = 0; i < D_009BDAA0; i++) {
        switch (teams[i].b10) {
        case 1:
            if (teams[i].b5 == 1) { teams[i].team[1].b4 = teams[i].team[0].b4; teams[i].team[2].b4 = teams[i].team[0].b4; }
            if ((teams[i].f80 & 2) && D_0092F35A == 0 && (teams[i].b2 & 1)) teams[i].b1 = teams[i].b5 * njRandom();
            break;
        case 2:
        default:
            switch (D_009BDA08) {
            case 1: teams[i].b5 = 1; func_00137130(i, 0x21); break;
            case 2: teams[i].b5 = 1; func_00137130(i, 0x22); break;
            case 3: teams[i].b5 = 1; func_00137130(i, 0x23); break;
            case 4: teams[i].b5 = 1; func_00137130(i, 0x24); break;
            case 5: teams[i].b5 = 1; func_00137130(i, 0x25); break;
            case 6: teams[i].b5 = 1; func_00137130(i, 0x26); break;
            case 7: teams[i].b5 = 1; func_00137130(i, 0x27); break;
            case 0:
            default:
                if (D_009E9780 == 13) break;
                if (D_0092F35A == 1) {
                    if (D_009E9780 == 7 && D_01DFBED0_2.b2C != 0xFF) {
                        if (D_01DFBED0_2.b2C == 0xF0) { teams[i].b5 = 3; D_0092F35A = 0; }
                        else { teams[i].b5 = 1; r = D_01DFBED0_2.b2C; func_00137130(i, r); break; }
                    } else {
                        teams[i].b5 = 1;
                        func_00137130(i, (unsigned char)D_00415AE0[D_009BD9F8_2][i][(unsigned char)(3.0f * njRandom())]);
                        break;
                    }
                } else if (D_0092F35A == 3) {
                    if (D_009E9780 == 7 && D_01DFBED0_2.b2C != 0xFF) { teams[i].b5 = 1; func_00137130(i, D_01DFBED0_2.b2C); }
                    else { teams[i].b5 = 1; func_0013B420(i); }
                    break;
                } else {
                    teams[i].b5 = 3;
                    if (D_0092F35A == 0) {
                        if (D_009E9780 == 7 && D_01DFBED0_2.b2C != 0xFF) {
                            if (D_01DFBED0_2.b30 == 1) {
                                teams[i].b5 = 1;
                                if (D_01DFBED0_2.b2C == 0xFE) {
                                    func_00137130(i, (unsigned char)D_00415AE0[D_009BD9F8_2][i][(unsigned char)(3.0f * njRandom())]);
                                } else func_00137130(i, D_01DFBED0_2.b2C);
                            } else {
                                teams[i].b1 = 0;
                                for (j = 0; j < 3; j++) teams[i].team[j].b4 = teams[i].team[j].b5 = 0xFF;
                                for (j2 = 0; j2 < 3; j2++) {
                                    m = &teams[i].team[j2];
                                    m->b0 = 0;
                                    m->b5 = 0xFF;
                                    ch = D_01DFBED0_2.b2D[j2];
                                    x = func_0013B150(0x100);
 r = func_0013B010(ch, x);
                                    m->b4 = ch; m->b5 = r; m->b6 = r;
                                }
                                teams[i].b10 = 2; teams[i].l68 = 0; teams[i].l72 = 0; teams[i].l76 = 0;
                                func_0019FE60(i);
                            }
                            break;
                        }
                        teams[i].b1 = teams[i].b5 * njRandom();
                    } else teams[i].b1 = 0xFF;
                }
                for (j = 0; j < 3; j++) teams[i].team[j].b4 = teams[i].team[j].b5 = 0xFF;
                for (j = 0; j < 3; j++) {
                    m = &teams[i].team[j];
                    m->b0 = 0;
                    m->b5 = 0xFF;
                    ch = (unsigned char)D_00415AE0[D_009BD9F8_2][i][j];
                    x = func_0013B150(0x100);
 r = func_0013B010(ch, x);
                    m->b4 = ch; m->b5 = r; m->b6 = r;
                }
                break;
            }
            teams[i].b10 = 2; teams[i].l68 = 0; teams[i].l72 = 0; teams[i].l76 = 0;
            func_0019FE60(i);
            break;
        }
    }
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 3; j++) {
                teams[i].team[j].b16 = 255;
                teams[i].b40[j] = 255;
            }
        }
        lv[0] = 0;
        lv[1] = teams[0].team[0].b4 + 1;
        lv[2] = teams[0].team[1].b4 + 1;
        lv[3] = teams[0].team[2].b4 + 1;
        lv[4] = teams[1].team[0].b4 + 1;
        lv[5] = teams[1].team[1].b4 + 1;
        lv[6] = teams[1].team[2].b4 + 1;
        for (i = 0; i < 7; i++) {
            if (lv[i] >= 48) {
                lv[i] = 48;
            }
        }
        func_00322030();
        D_004158C0 = 16;
        D_00415BF8 = 0;
    case 16:
        func_0032C890(2, func_0032CF10("PACK\\ORDER.GRC", 0x500000));
        for (i = 0; i < 7; i++) {
            if (lv[i] >= 41) {
                D_00415930[i] = func_0032C8B0(2, lv[i]);
            } else {
                D_00415930[i] = func_0032C8B0(2, lv[i] + 1);
            }
        }
        D_004158C0 = 32;
        break;
    case 32:
        for (i = 0; i < 7; i++) {
            D_004158D8[i].filename = D_00415930[i];
        }
        D_004158C0 = 33;
    case 33:
        func_003036D0((NJS_TEXLIST *)D_0035D838);
        D_004158C0 = 34;
        break;
    case 34:
        if (func_003036A0()) {
            D_004158C0 = 48;
            func_00197FF0();
            func_0018F460();
        }
        break;
    case 48:
        func_003221B0((int)func_0032C8B0(2, 0), 0, (NJS_TEXLIST *)D_0035D838, D_0035D450, D_0035D470, 0, 0);
        func_0018F460();
        D_004158C0 = 64;
        func_0014BD10();
        break;
    case 64:
        if (func_0014BD50(1)) {
            D_004158C0 = 0;
            if (D_0092F35A == 0) {
                func_00155DA0(func_00136040, t);
            } else {
                func_00155DA0(func_001369A0, t);
            }
        }
        break;
    }
}

/* the leader select: start its sprites, the faces, cursors, lines, members and arrows, then
 * count the time down until both leaders are chosen */
void func_00136040(TASK *t)
{
    TASK *nt;
    int unused312;
    int unused308;
    LCURSOR_WORK *cur;
    LPANEL_WORK *lr;
    LPANEL_WORK *arrow;
    LMEMBER_WORK *mw;
    LFACE_WORK *face;
    LPANEL_WORK *line;
    int unused280;
    int n;
    int i;
    int j;
    int x[6][3] = {
        {52, 0, 0}, {150, 150, 0}, {150, 52, 150}, {444, 0, 0}, {346, 346, 0}, {346, 444, 346}
    };
    int y[6][3] = {
        {137, 0, 0}, {32, 241, 0}, {32, 137, 241}, {137, 0, 0}, {32, 241, 0}, {32, 137, 241}
    };
    int k;
    int bg[2][3] = {{2, 3, 4}, {31, 32, 33}};
    int frame[2][3] = {{69, 73, 73}, {75, 79, 79}};
    int sel[2][3][3] = {
        {{1, 1, 1}, {0, 2, 0}, {0, 1, 2}}, {{4, 4, 4}, {3, 5, 3}, {3, 4, 5}}
    };

    switch (D_004158C0) {
    case 0:
        func_001A0C00();
        njSetBackColor(0xFFFFFF, 0xFFFFFF, 0xFFFFFF);
        func_00322B60();
        func_00323890(0, 1, 0);
        func_00323890(60, 1, 0);
        func_00323890(81, 1, 0);
        func_00323890(bg[0][teams[0].b5 - 1], 1, 0);
        func_00323890(bg[1][teams[1].b5 - 1], 1, 0);
        if (!D_004158A0[0]) {
            func_00323890(frame[0][teams[0].b5 - 1], 1, 0);
        }
        if (!D_004158A0[1]) {
            func_00323890(frame[1][teams[1].b5 - 1], 1, 0);
        }
        D_004158C0 = 1;
        break;
    case 1:
        if (func_00323B40(bg[0][teams[0].b5 - 1], 0) &&
            func_00323B40(bg[1][teams[1].b5 - 1], 0)) {
            D_004158C0++;
            } else {
            break;
            }
    case 2:
        func_00323890(89, 1, 0);
        D_00415D28 = 1;
        D_01DCF360 = 0;
        func_00155B50(func_0032D410, "LSelLine1P", 13, 0, 0);
        D_004158C0++;
    case 3:
        if (func_00323B40(89, 0)) {
            func_003236D0();
            D_004158C0 = 16;
        } else {
            break;
        }
    case 16:
        func_00323890(1, 1, 0);
        func_00323890(61, 1, 0);
        func_00323890(82, 1, 0);
        if (D_009E9780 == 13) {
            func_00350D80_2();
        }
        nt = func_00155B50(func_00137260, "", 10, 12, 0);
        face = nt->work;
        face->player = 0;
        face->state = 0;
        face->l4 = 0;
        D_00415C20[face->player] = nt;
        nt = func_00155B50(func_00137260, "", 10, 12, 0);
        face = nt->work;
        face->player = 1;
        face->state = 0;
        face->l4 = 0;
        D_00415C20[face->player] = nt;
        nt = func_00155B50(func_00137710, "LSelCorsol1P", 11, 3, 0);
        cur = nt->work;
        cur->player = 0;
        cur->b1 = 0;
        cur->b2 = -1;
        D_00415C28[cur->player] = nt;
        nt = func_00155B50(func_00137710, "LSelCorsol2P", 11, 3, 0);
        cur = nt->work;
        cur->player = 1;
        cur->b1 = 0;
        cur->b2 = -1;
        D_00415C28[cur->player] = nt;
        nt = func_00155B50(func_00138C50, "LSelLine1P", 12, 144, 0);
        line = nt->work;
        line->player = 0;
        line->b1 = -1;
        line->x = 0;
        line->y = 0;
        line->z = 10.0f;
        D_00415C00[line->player] = nt;
        nt = func_00155B50(func_00138C50, "LSelLine2P", 12, 144, 0);
        line = nt->work;
        line->player = 1;
        line->b1 = -1;
        line->x = 0;
        line->y = 0;
        line->z = 10.0f;
        D_00415C00[line->player] = nt;
        for (i = 0; i < 2; i++) {
            for (j = 0; j < teams[i].b5; j++) {
                k = i * 3 + (teams[i].b5 - 1);
                nt = func_00155B50(func_001380F0, "", 13, 180, 0);
                mw = nt->work;
                mw->player = i;
                mw->slot = j;
                mw->l8 = i + 1;
                mw->l12 = -1;
                mw->l16 = -1;
                mw->l20 = sel[i][teams[i].b5 - 1][j];
                mw->x = x[k][j];
                mw->y = y[k][j];
                mw->z = 10.0f;
                mw->l28 = 255;
                mw->l32 = -1;
                D_00415C30[mw->player][mw->slot] = nt;
            }
        }
        nt = func_00155B50(func_00137BA0, "LR", 14, 148, 0);
        lr = nt->work;
        lr->player = 0;
        lr->b1 = -1;
        lr->x = 3;
        lr->y = 399;
        lr->z = 15.0f;
        lr->b146 = 0;
        lr->w144 = 248;
        D_00415C48[0] = nt;
        nt = func_00155B50(func_00137BA0, "LR", 14, 148, 0);
        lr = nt->work;
        lr->player = 1;
        lr->b1 = -1;
        lr->x = 389;
        lr->y = 399;
        lr->z = 15.0f;
        lr->b146 = 2;
        lr->w144 = 248;
        D_00415C48[1] = nt;
        nt = func_00155B50(func_00137FC0, "LR", 15, 144, 0);
        arrow = nt->work;
        arrow->player = 0;
        arrow->b1 = 0;
        arrow->x = 224;
        arrow->y = 409;
        arrow->z = 15.0f;
        D_00415C08[arrow->player] = nt;
        nt = func_00155B50(func_00137FC0, "LR", 15, 144, 0);
        arrow = nt->work;
        arrow->player = 1;
        arrow->b1 = 0;
        arrow->x = 342;
        arrow->y = 409;
        arrow->z = 15.0f;
        D_00415C08[arrow->player] = nt;
        D_004158C0 = 32;
    case 32:
        if (D_009E9780 == 13) {
            D_00415970[1]--;
            if (D_00415970[1] < 0) {
                D_00415970[1] = 60;
                D_00415970[0]--;
            }
            if (D_00415970[0] < 0) {
                D_00415960 = 1;
                D_00415970[0] = 0;
            }
        }
        n = 0;
        for (i = 0; i < 2; i++) {
            nt = D_00415C20[i];
            face = nt->work;
            if (face->state == 48) {
                n++;
            }
        }
        if (n == 2) {
            D_004158C0 = 48;
        }
        break;
    case 48:
        D_004158B8_2 = 1;
        break;
    }
}

#ifdef NON_MATCHING
/* 0x1370B0, not matching yet */
/* the leader select's end: free its textures and files */
void func_001370B0(void)
{
    int i;

    func_0014D1F0();
    func_0014CC60();
    njReleaseTexture(&g_8C1294A4);
    func_00322A70();
    func_0018F5A0();
    for (i = 0; i < 7; i++) {
    }
}
#endif

/* a debug team: character c leads, the two others empty */
void func_00137130(int player, short c)
{
    int j;
    MEMBER *m;
    unsigned char x;
    unsigned char y;

    if (!D_0092F35A) {
        teams[player].b1 = 0;
    } else {
        teams[player].b1 = 255;
    }
    teams[player].b2 = 0;
    for (j = 0; j < 3; j++) {
        m = &teams[player].team[j];
        m->b5 = 255;
        m->b4 = 255;
    }
    for (j = 0; j < 3; j++) {
        m = &teams[player].team[j];
        m->b0 = 0;
        if (j) {
            m->b4 = c;
            m->b5 = 0;
            m->b6 = 0;
        } else {
            m->b4 = c;
            m->b5 = 255;
            x = func_0013B150(256);
            y = func_0013B010(c, x);
            m->b5 = y;
            m->b6 = y;
        }
    }
}

/* a player's leader: wait for the cursor's pick, then put the leader's portrait up */
void func_00137260(TASK *t)
{
    int j;
    TASK *nt;
    LCURSOR_WORK *cur;
    LPANEL_WORK *lr;
    LMEMBER_WORK *mw;
    LPANEL_WORK *line;
    LFACE_WORK *face;
    char order[3][3] = {{0, 1, 2}, {1, 0, 2}, {2, 1, 0}};
    unsigned char line_of[3][3] = {{1, 0, 0}, {0, 2, 0}, {0, 1, 2}};
    int face_spr[2][3][3] = {
        {{14, 14, 14}, {17, 17, 16}, {21, 19, 20}}, {{43, 43, 43}, {46, 46, 45}, {50, 48, 49}}
    };
    int name_spr[2][3][3] = {
        {{70, 70, 70}, {74, 74, 72}, {74, 70, 72}}, {{76, 76, 76}, {80, 80, 78}, {80, 76, 78}}
    };

    face = t->work;
    switch (face->state) {
    case 0:
        nt = D_00415C28[face->player];
        cur = nt->work;
        cur->b2 = 0;
        nt = D_00415C48[face->player];
        lr = nt->work;
        lr->b1 = 0;
        face->state = 1;
        break;
    case 1:
        nt = D_00415C28[face->player];
        cur = nt->work;
        nt = D_00415C00[face->player];
        line = nt->work;
        if (D_004158A0[face->player] == 0) {
            line->b1 = line_of[teams[face->player].b5 - 1][cur->b1];
        } else {
            line->b1 = -1;
        }
        for (j = 0; j < teams[face->player].b5; j++) {
            nt = D_00415C30[face->player][j];
            mw = nt->work;
            if (teams[face->player].b10 == 1) {
                if (cur->b1 == j) {
                    mw->l8 = 6;
                } else {
                    mw->l8 = face->player + 1;
                }
            } else {
                mw->l8 = face->player + 1;
            }
        }
        if (cur->b2) {
            face->state = 2;
            face->l4 = 0;
        }
        break;
    case 2:
        nt = D_00415C48[face->player];
        lr = nt->work;
        lr->b1 = 64;
        nt = D_00415C00[face->player];
        line = nt->work;
        line->b1 = -1;
        for (j = 0; j < teams[face->player].b5; j++) {
            nt = D_00415C30[face->player][j];
            mw = nt->work;
            mw->l8 = -1;
            mw->l32 = -1;
            mw->l20 = -1;
            mw->l16 = -1;
            func_00155CA0(nt);
        }
        nt = D_00415C28[face->player];
        cur = nt->work;
        if (D_004158A0[face->player] == 0) {
            face->spr = name_spr[face->player][teams[face->player].b5 - 1][cur->b1];
            func_00323890(face->spr, 1, 0);
        }
        face->spr = face_spr[face->player][teams[face->player].b5 - 1][cur->b1];
        func_00323890(face->spr, 1, 0);
        face->state = 3;
        break;
    case 3:
        if (func_00323B40(face->spr, 0)) {
            face->state = 48;
        } else {
            break;
        }
    case 48:
        break;
    }
}

/* a player's cursor on the leader select: left and right move it, a button picks, the
 * random button jumps; the computer picks at random */
void func_00137710(TASK *t)
{
    unsigned short in;
    unsigned short trig;
    LCURSOR_WORK *cur;
    PLAYER *p;
    LCURSOR_WORK *o;
    int pick[3][2] = {{1, 2}, {0, 2}, {0, 1}};
    int r;

    cur = t->work;
    p = &teams[cur->player];
    if (cur->b2 >= 0) {
        if (p->b10 == 1) {
            if (!(p->f80 & 2)) {
                if (D_009E9780 == 8) {
                    if (cur->player == D_009E9748) {
                        in = func_00171B30(cur->player, 2);
                        trig = func_00171B30(cur->player, 1);
                    } else {
                        o = D_00415C28[cur->player ^ 1]->work;
                        if (o->b2) {
                            in = func_00171B30(cur->player ^ 1, 2);
                            trig = func_00171B30(cur->player ^ 1, 1);
                        } else {
                            in = 0;
                            trig = 0;
                        }
                    }
                } else {
                    in = func_00171B30(cur->player, 2);
                    trig = func_00171B30(cur->player, 1);
                }
                if ((unsigned short)D_00415960) {
                    in = 256;
                }
                if (in & 0x1F00) {
                    p->f80 |= 2;
                    p->b1 = cur->b1;
                    func_0014E3F0(312, 0);
                    if (trig & 0x2000) {
                        p->b2 = 1;
                    }
                    return;
                } else if (in & 1) {
                    cur->b1--;
                    func_0014E3F0(293, 0);
                } else if (in & 2) {
                    cur->b1++;
                    func_0014E3F0(293, 0);
                } else if (trig & 0x2000) {
                    r = njRandom() * 2.0f;
                    cur->b1 = pick[cur->b1][r];
                    func_0014E3F0(293, 0);
                }
                if (cur->b1 < 0) {
                    cur->b1 = teams[cur->player].b5 - 1;
                }
                if (cur->b1 >= teams[cur->player].b5) {
                    cur->b1 = 0;
                }
                D_004159A0[cur->player] = cur->b1;
            } else {
              if (D_009E9780 == 13) {
                if (cur->b2 != 1 && func_00351290()) {
                    cur->b2 = 1;
                    cur->b1 = p->b1;
                    D_004159A0[cur->player] = cur->b1;
                }
            } else {
                cur->b2 = 1;
                cur->b1 = p->b1;
                D_004159A0[cur->player] = cur->b1;
            }
            return;
          }
        } else if (D_009E9780 == 13) {
            if (cur->b2 != 1 && func_00351300()) {
                cur->b2 = 1;
                cur->b1 = p->b1;
                D_004159A0[cur->player] = cur->b1;
            }
        } else {
            if (cur->b2 == 0) {
                if (teams[cur->player].b5 != 1) {
                    p->b1 = (int)(njRandom() * 3.0f * 6.0f) % 3;
                } else {
                    p->b1 = 0;
                }
            }
            cur->b2 = 1;
            cur->b1 = p->b1;
            D_004159A0[cur->player] = cur->b1;
        }
    }
}

/* the banner over a player's side: which of five it shows (0 pick your leader, 16 ..., 64 the
 * leader is chosen), each step once */
void func_00137BA0(TASK *t)
{
    LPANEL_WORK *lr;

    lr = t->work;
    switch (lr->b1) {
    case 0:
        if (!lr->player) {
            func_00323980(5, 0);
            func_00323980(6, 0);
            func_00323980(7, 0);
            func_00323980(8, 0);
            func_00323980(9, 0);
            func_00323890(5, 1, 0);
        } else {
            func_00323980(34, 0);
            func_00323980(35, 0);
            func_00323980(36, 0);
            func_00323980(37, 0);
            func_00323980(38, 0);
            func_00323890(34, 1, 0);
        }
        lr->b1++;
        break;
    case 1:
        break;
    case 16:
        if (!lr->player) {
            func_00323980(5, 0);
            func_00323980(6, 0);
            func_00323980(7, 0);
            func_00323980(8, 0);
            func_00323980(9, 0);
            func_00323890(6, 1, 0);
        } else {
            func_00323980(34, 0);
            func_00323980(35, 0);
            func_00323980(36, 0);
            func_00323980(37, 0);
            func_00323980(38, 0);
            func_00323890(35, 1, 0);
        }
        lr->b1++;
        break;
    case 17:
        break;
    case 32:
        if (!lr->player) {
            func_00323980(5, 0);
            func_00323980(6, 0);
            func_00323980(7, 0);
            func_00323980(8, 0);
            func_00323980(9, 0);
            func_00323890(7, 1, 0);
        } else {
            func_00323980(34, 0);
            func_00323980(35, 0);
            func_00323980(36, 0);
            func_00323980(37, 0);
            func_00323980(38, 0);
            func_00323890(36, 1, 0);
        }
        lr->b1++;
        break;
    case 33:
        break;
    case 48:
        if (!lr->player) {
            func_00323980(5, 0);
            func_00323980(6, 0);
            func_00323980(7, 0);
            func_00323980(8, 0);
            func_00323980(9, 0);
            func_00323890(8, 1, 0);
        } else {
            func_00323980(34, 0);
            func_00323980(35, 0);
            func_00323980(36, 0);
            func_00323980(37, 0);
            func_00323980(38, 0);
            func_00323890(37, 1, 0);
        }
        lr->b1++;
        break;
    case 49:
        break;
    case 64:
        if (!lr->player) {
            func_00323980(5, 0);
            func_00323980(6, 0);
            func_00323980(7, 0);
            func_00323980(8, 0);
            func_00323980(9, 0);
            func_00323890(9, 1, 0);
        } else {
            func_00323980(34, 0);
            func_00323980(35, 0);
            func_00323980(36, 0);
            func_00323980(37, 0);
            func_00323980(38, 0);
            func_00323890(38, 1, 0);
        }
        lr->b1++;
        break;
    case 65:
        break;
    default:
        break;
    }
}

/* the arrow under a player's side: which one it shows */
void func_00137FC0(TASK *t)
{
    LPANEL_WORK *arrow;
    int side;
    int spr[2][3] = {{63, 64, 65}, {66, 67, 68}};

    arrow = t->work;
    side = arrow->player & 1;
    switch (arrow->b1) {
    case 0:
        break;
    case 16:
        func_00323890(spr[side][0], 1, 0);
        arrow->b1 = 64;
        break;
    case 32:
        func_00323890(spr[side][1], 1, 0);
        arrow->b1 = 64;
        break;
    case 48:
        func_00323890(spr[side][2], 1, 0);
        arrow->b1 = 64;
        break;
    case 64:
        break;
    }
}

/* a team member's portrait on the leader select, its colour frame and number */
void func_001380F0(TASK *t)
{
    LMEMBER_WORK *mw;
    struct {
        char data[968];
        int count;
        void *ptr;
    } batch;
    int unused4;
    int col;

    batch.count = 0;
    batch.ptr = batch.data;
    mw = t->work;
    switch (mw->l20) {
    case 0:
        func_0013ADF0(&batch.count, 0, 0, 0, 0.0f, 0, 208, 144, 144, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1, -1,
                   -1, -1);
        break;
    case 1:
        func_0013ADF0(&batch.count, 0, 0, 0, 0.0f, 152, 208, 144, 144, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1, -1,
                   -1, -1);
        break;
    case 2:
        func_0013ADF0(&batch.count, 0, 0, 0, 0.0f, 304, 208, 144, 144, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1, -1,
                   -1, -1);
        break;
    case 3:
        func_0013ADF0(&batch.count, 0, 0, 0, 0.0f, 456, 208, 144, 144, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1, -1,
                   -1, -1);
        break;
    case 4:
        func_0013ADF0(&batch.count, 0, 0, 0, 0.0f, 608, 208, 144, 144, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1, -1,
                   -1, -1);
        break;
    case 5:
        func_0013ADF0(&batch.count, 0, 0, 0, 0.0f, 760, 208, 144, 144, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1, -1,
                   -1, -1);
        break;
    }
    switch (mw->l8) {
    case 0:
        func_0013ADF0(&batch.count, 0, 0, 0, 0.0f, 0, 360, 144, 144, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1, -1,
                   -1, -1);
        break;
    case 1:
        func_0013ADF0(&batch.count, 0, 0, 0, 0.0f, 152, 360, 144, 144, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1, -1,
                   -1, -1);
        break;
    case 2:
        func_0013ADF0(&batch.count, 0, 0, 0, 0.0f, 304, 360, 144, 144, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1, -1,
                   -1, -1);
        break;
    case 3:
        func_0013ADF0(&batch.count, 0, 0, 0, 0.0f, 456, 360, 144, 144, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1, -1,
                   -1, -1);
        break;
    case 4:
        func_0013ADF0(&batch.count, 0, 0, 0, 0.0f, 608, 360, 144, 144, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1, -1,
                   -1, -1);
        break;
    case 5:
        func_0013ADF0(&batch.count, 0, 0, 0, 0.0f, 760, 360, 144, 144, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1, -1,
                   -1, -1);
        break;
    case 6:
        if (mw->l12 != mw->l8) {
            mw->blink = 1;
        }
        if (mw->blink % 2) {
            func_0013ADF0(&batch.count, 0, 0, 0, 0.0f, 0, 360, 144, 144, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1,
                       -1, -1, -1);
        } else if (mw->player) {
            func_0013ADF0(&batch.count, 0, 0, 0, 0.0f, 304, 360, 144, 144, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1,
                       -1, -1, -1);
        } else {
            func_0013ADF0(&batch.count, 0, 0, 0, 0.0f, 152, 360, 144, 144, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1,
                       -1, -1, -1);
        }
        mw->blink++;
        break;
    }
    switch (mw->player) {
    case 0:
    case 2:
        func_0013ADF0(&batch.count, mw->player * 3 + mw->slot + 1, 8, 8, 0.0f, 0, 0, 128, 128, 1.0f, 1.0f, 1, 0,
                   0, 128, 128, -1, -1, -1, -1);
        break;
    case 1:
    case 3:
        func_0013ADF0(&batch.count, mw->player * 3 + mw->slot + 1, 8, 8, 0.0f, 0, 0, 128, 128, 1.0f, 1.0f, 0, 0,
                   0, 128, 128, -1, -1, -1, -1);
        break;
    }
    switch (mw->l16) {
    case 0:
        func_0013ADF0(&batch.count, 0, 0, 0, 1.0f, 0, 512, 144, 144, 1.0f, 1.0f, 0, 0, 0, 1024, 1024,
                   0x4CFFFFFF, 0x4CFFFFFF, 0x4CFFFFFF, 0x4CFFFFFF);
        func_0013ADF0(&batch.count, 0, 43, 41, 2.0f, 272, 152, 56, 56, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1, -1,
                   -1, -1);
        break;
    case 1:
        func_0013ADF0(&batch.count, 0, 0, 0, 1.0f, 0, 512, 144, 144, 1.0f, 1.0f, 0, 0, 0, 1024, 1024,
                   0x4CFFFFFF, 0x4CFFFFFF, 0x4CFFFFFF, 0x4CFFFFFF);
        func_0013ADF0(&batch.count, 0, 42, 41, 2.0f, 336, 152, 64, 56, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1, -1,
                   -1, -1);
        break;
    case 2:
        func_0013ADF0(&batch.count, 0, 0, 0, 1.0f, 0, 512, 144, 144, 1.0f, 1.0f, 0, 0, 0, 1024, 1024,
                   0x4CFFFFFF, 0x4CFFFFFF, 0x4CFFFFFF, 0x4CFFFFFF);
        func_0013ADF0(&batch.count, 0, 43, 41, 2.0f, 408, 152, 64, 56, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1, -1,
                   -1, -1);
        break;
    }
    switch (mw->l32) {
    case 0:
        col = mw->l28 << 24 | 0xFFFFFF;
        func_0013ADF0(&batch.count, 0, 0, 0, 0.0f, 0, 360, 144, 144, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, col, col,
                   col, col);
        mw->l28 -= 18;
        if (mw->l28 < 0) {
            mw->l28 = 255;
            mw->l32 = -1;
        }
        break;
    }
    func_00314DA0(D_0035D838, batch.data, batch.count, mw->x, mw->y, mw->z);
    mw->l12 = mw->l8;
}

/* the lines from a player's chosen leader to the three member slots */
void func_00138C50(TASK *t)
{
    LPANEL_WORK *line;
    struct {
        char data[968];
        int count;
        void *ptr;
    } batch;

    batch.count = 0;
    batch.ptr = batch.data;
    line = t->work;
    switch (line->player) {
    case 0:
        switch (line->b1) {
        case 0:
            func_0013ADF0(&batch.count, 0, 0, 47, 0.0f, 528, 96, 168, 24, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1,
                       -1, -1, -1);
            break;
        case 1:
            func_0013ADF0(&batch.count, 0, 0, 120, 0.0f, 528, 128, 120, 24, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1,
                       -1, -1, -1);
            break;
        case 2:
            func_0013ADF0(&batch.count, 0, 0, 353, 0.0f, 528, 160, 176, 24, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1,
                       -1, -1, -1);
            break;
        case 3:
            func_0013ADF0(&batch.count, 0, 0, 47, 0.0f, 576, 0, 168, 24, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1,
                       -1, -1, -1);
            func_0013ADF0(&batch.count, 0, 0, 120, 0.0f, 544, 32, 120, 24, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1,
                       -1, -1, -1);
            func_0013ADF0(&batch.count, 0, 0, 353, 0.0f, 528, 64, 176, 24, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1,
                       -1, -1, -1);
            break;
        case 4:
            func_0013ADF0(&batch.count, 0, 0, 47, 0.0f, 576, 0, 168, 24, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1,
                       -1, -1, -1);
            func_0013ADF0(&batch.count, 0, 0, 353, 0.0f, 528, 64, 176, 24, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1,
                       -1, -1, -1);
            break;
        case 5:
            func_0013ADF0(&batch.count, 0, 0, 120, 0.0f, 544, 32, 120, 24, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1,
                       -1, -1, -1);
            break;
        }
        break;
    case 1:
        switch (line->b1) {
        case 0:
            func_0013ADF0(&batch.count, 0, 472, 47, 0.0f, 704, 96, 168, 24, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1,
                       -1, -1, -1);
            break;
        case 1:
            func_0013ADF0(&batch.count, 0, 520, 120, 0.0f, 656, 128, 120, 24, 1.0f, 1.0f, 0, 0, 0, 1024, 1024,
                       -1, -1, -1, -1);
            break;
        case 2:
            func_0013ADF0(&batch.count, 0, 464, 353, 0.0f, 712, 160, 176, 24, 1.0f, 1.0f, 0, 0, 0, 1024, 1024,
                       -1, -1, -1, -1);
            break;
        case 3:
            func_0013ADF0(&batch.count, 0, 472, 47, 0.0f, 752, 0, 168, 24, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1,
                       -1, -1, -1);
            func_0013ADF0(&batch.count, 0, 520, 120, 0.0f, 672, 32, 120, 24, 1.0f, 1.0f, 0, 0, 0, 1024, 1024,
                       -1, -1, -1, -1);
            func_0013ADF0(&batch.count, 0, 464, 353, 0.0f, 712, 64, 176, 24, 1.0f, 1.0f, 0, 0, 0, 1024, 1024,
                       -1, -1, -1, -1);
            break;
        case 4:
            func_0013ADF0(&batch.count, 0, 472, 47, 0.0f, 752, 0, 168, 24, 1.0f, 1.0f, 0, 0, 0, 1024, 1024, -1,
                       -1, -1, -1);
            func_0013ADF0(&batch.count, 0, 464, 353, 0.0f, 712, 64, 176, 24, 1.0f, 1.0f, 0, 0, 0, 1024, 1024,
                       -1, -1, -1, -1);
            break;
        case 5:
            func_0013ADF0(&batch.count, 0, 520, 120, 0.0f, 672, 32, 120, 24, 1.0f, 1.0f, 0, 0, 0, 1024, 1024,
                       -1, -1, -1, -1);
            break;
        }
        break;
    }
    func_00314DA0(D_0035D838, batch.data, batch.count, line->x, line->y, line->z);
}

/* start the order select */
void func_00139440(TASK *t)
{
    func_001A0D40();
    D_004158B0 = 0;
    D_004158A8 = 0;
    func_00155B50(func_00139620, "OrderDirector", 9, 4, 0);
    func_00130800();
    func_00155DA0(func_001394B0, t);
}

void D_00139560(TASK *t);

/* wait for the orders, then copy each team's picks into their fighting order */
void func_001394B0(TASK *t)
{
    int i;
    int j;

    if (D_004158A8) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 3; j++) {
                teams[i].team[j].b1 = teams[i].team[j].b4;
                teams[i].team[j].b2 = teams[i].team[j].b5;
                teams[i].team[j].b3 = teams[i].team[j].b6;
            }
        }
        func_001A0CC0();
        func_00155DA0(D_00139560, t);
    }
}

void func_001370B0(void);

/* the order select's end: free the leader select's textures, then on to the next scene */
void func_001395B0(TASK *t)
{
    D_009BD9D0 = 255;
    func_00155940();
    func_001370B0();
    if (D_009BA208[0] & 0x100000) {
        func_00155DA0(func_0013AFC0, t);
    } else {
        func_00155DC0(t);
    }
}

/* "OrderDirector": the background and frames, each side's order panel and cursor, then count
 * the time down until both orders are in */
void func_00139620(TASK *t)
{
    int i;
    int unused36;
    int n;
    TASK *nt2;
    TASK *nt;
    OCURSOR_WORK *cw;
    OFACE_WORK *ow;
    int unused12;
    int unused8;
    LPANEL_WORK *arrow;
    LPANEL_WORK *line;

    switch (D_004158B0) {
    case 0:
        if (D_0092F35A == 1 || D_0092F35A == 3) {
            D_004158B0 = 3;
            break;
        }
        func_00323890(90, 1, 0);
        D_004158B0++;
    case 1:
        if (func_00323B40(90, 0)) {
            D_004158B0++;
        } else {
            break;
        }
    case 2:
        switch (teams[0].b5) {
        case 1:
            func_00323890(10, 1, 0);
            func_00323890(83, 1, 0);
            D_00415898 = 83;
            break;
        case 2:
            func_00323890(11, 1, 0);
            func_00323890(84, 1, 0);
            D_00415898 = 84;
            break;
        case 3:
            func_00323890(12, 1, 0);
            func_00323890(85, 1, 0);
            D_00415898 = 85;
            break;
        }
        switch (teams[1].b5) {
        case 1:
            func_00323890(39, 1, 0);
            func_00323890(86, 1, 0);
            break;
        case 2:
            func_00323890(40, 1, 0);
            func_00323890(87, 1, 0);
            break;
        case 3:
            func_00323890(41, 1, 0);
            func_00323890(88, 1, 0);
            break;
        }
        D_004158B0++;
    case 3:
        if (func_00323B40(D_00415898, 0)) {
            if (D_009E9780 == 13) {
                func_00350D80_2();
            }
            nt = func_00155B50(func_00139D50, "", 10, 12, 0);
            ow = nt->work;
            ow->player = 0;
            ow->state = 0;
            ow->l4 = 0;
            D_00415C10[ow->player] = nt;
            nt = func_00155B50(func_00139D50, "", 10, 12, 0);
            ow = nt->work;
            ow->player = 1;
            ow->state = 0;
            ow->l4 = 0;
            D_00415C10[ow->player] = nt;
            nt = func_00155B50(func_0013A500, "LR", 11, 5, 0);
            cw = nt->work;
            cw->player = 0;
            cw->b1 = 0;
            cw->b2 = 0;
            cw->b3 = 0;
            cw->b4 = 0;
            D_00415C18_2[cw->player] = nt;
            nt = func_00155B50(func_0013A500, "LR", 11, 5, 0);
            cw = nt->work;
            cw->player = 1;
            cw->b1 = 0;
            cw->b2 = 0;
            cw->b3 = 0;
            cw->b4 = 0;
            D_00415C18_2[cw->player] = nt;
            nt2 = D_00415C00[0];
            line = nt2->work;
            line->b1 = -1;
            nt2 = D_00415C00[1];
            line = nt2->work;
            line->b1 = -1;
            D_004158B0++;
        }
        break;
    case 4:
        if (D_009E9780 == 13) {
            D_00415970[1]--;
            if (D_00415970[1] < 0) {
                D_00415970[1] = 60;
                D_00415970[0]--;
            }
            if (D_00415970[0] < 0) {
                D_00415960 = 1;
                D_00415970[0] = 0;
            }
        }
        for (i = 0; i < 2; i++) {
            nt2 = D_00415C18_2[i];
            cw = nt2->work;
            nt2 = D_00415C08[i];
            arrow = nt2->work;
            arrow->b1 = cw->b1;
            switch (cw->b1) {
            case 0:
                arrow->b1 = 0;
                break;
            case 1:
                arrow->b1 = 16;
                break;
            case 2:
                arrow->b1 = 32;
                break;
            case 3:
                arrow->b1 = 48;
                break;
            }
        }
        n = 0;
        for (i = 0; i < 2; i++) {
            nt = D_00415C10[i];
            ow = nt->work;
            if (ow->state == 50) {
                n++;
            }
        }
        if (n == 2) {
            D_004158B0++;
        }
        break;
    case 5:
        if (D_0092F35A == 1 || D_0092F35A == 3) {
            D_00415968[1] = 60;
            D_00415968[0] = 0;
            D_004158B0 = 7;
            break;
        }
        for (i = 0; i < 2; i++) {
            nt = D_00415C10[i];
            ow = nt->work;
            ow->state = 64;
        }
        D_004158B0++;
        break;
    case 6:
        n = 0;
        for (i = 0; i < 2; i++) {
            nt = D_00415C10[i];
            ow = nt->work;
            if (ow->state == 80) {
                n++;
            }
        }
        if (n == 2) {
            D_00415968[1] = 60;
            D_00415968[0] = 0;
            D_004158B0++;
        }
        break;
    case 7:
        D_00415968[1]--;
        if (D_00415968[1] < 0) {
            D_00415968[1] = 60;
            D_00415968[0]--;
        }
        if (D_00415968[0] < 0) {
            D_00415960 = 1;
            D_00415968[0] = 0;
        }
        if ((unsigned short)D_00415960) {
            D_004158B0++;
        }
        break;
    case 8:
        func_0014E340();
        func_00323890(62, 1, 0);
        D_004158B0++;
    case 9:
        if (func_00323B40(62, 0)) {
            D_004158B0++;
            njSetBackColor(0, 0, 0);
        } else {
            break;
        }
    case 10:
        D_004158A8 = 1;
        break;
    }
}

/* a player's order panel: each member's portrait comes up as the cursor passes it, then all
 * three in the chosen order */
void func_00139D50(TASK *t)
{
    int j;
    TASK *nt;
    OCURSOR_WORK *cw;
    LPANEL_WORK *lr;
    int unused160;
    int unused156;
    OFACE_WORK *ow;
    char ch = 0;
    unsigned char m;
    int unused144;
    int row;
    int spr;
    int k;
    int name_spr[2][3][3] = {
        {{28, 29, 30}, {22, 23, 24}, {25, 26, 27}}, {{57, 58, 59}, {51, 52, 53}, {54, 55, 56}}
    };
    int face_spr[2][3] = {{13, 15, 18}, {42, 44, 47}};
    int rows[3][3] = {{1, 1, 1}, {0, 2, 0}, {0, 1, 2}};

    ow = t->work;
    switch (ow->state) {
    case 0:
        nt = D_00415C48[ow->player];
        lr = nt->work;
        lr->b1 = 16;
        ow->state++;
    case 1:
        nt = D_00415C18_2[ow->player];
        cw = nt->work;
        if (cw->b1 >= 1) {
            ow->l4 = 0;
            m = teams[ow->player].b40[0];
            ch = teams[ow->player].team[m].b16;
            spr = face_spr[ow->player][teams[ow->player].b5 - 1];
            func_00323890(spr, 1, 0);
            ow->spr = spr;
            if (ch & 0x80) {
                k = m;
                row = rows[teams[ow->player].b5 - 1][k];
                spr = name_spr[ow->player][row][0];
                func_00323890(spr, 1, 0);
            }
            if (cw->b3) {
                ow->state = 48;
            } else {
                ow->state = 16;
            }
        }
        break;
    case 16:
        nt = D_00415C48[ow->player];
        lr = nt->work;
        lr->b1 = 32;
        ow->state++;
    case 17:
        nt = D_00415C18_2[ow->player];
        cw = nt->work;
        if (cw->b1 >= 2) {
            ow->l4 = 0;
            m = teams[ow->player].b40[1];
            ch = teams[ow->player].team[m].b16;
            spr = face_spr[ow->player][teams[ow->player].b5 - 1];
            func_00323890(spr, 1, 0);
            ow->spr = spr;
            if (ch & 0x80) {
                k = m;
                row = rows[teams[ow->player].b5 - 1][k];
                spr = name_spr[ow->player][row][1];
                func_00323890(spr, 1, 0);
            }
            if (cw->b3) {
                ow->state = 48;
            } else {
                ow->state = 32;
            }
        }
        break;
    case 32:
        nt = D_00415C48[ow->player];
        lr = nt->work;
        lr->b1 = 48;
        ow->state++;
    case 33:
        nt = D_00415C18_2[ow->player];
        cw = nt->work;
        if (cw->b1 >= 3) {
            ow->l4 = 0;
            m = teams[ow->player].b40[2];
            ch = teams[ow->player].team[m].b16;
            spr = face_spr[ow->player][teams[ow->player].b5 - 1];
            func_00323890(spr, 1, 0);
            ow->spr = spr;
            if (ch & 0x80) {
                k = m;
                row = rows[teams[ow->player].b5 - 1][k];
                spr = name_spr[ow->player][row][2];
                func_00323890(spr, 1, 0);
            }
            ow->state = 48;
        }
        break;
    case 48:
        nt = D_00415C48[ow->player];
        lr = nt->work;
        lr->b1 = 64;
        ow->state++;
    case 49:
        if (func_00323B40(ow->spr, 0)) {
            ow->state++;
        }
        break;
    case 50:
        break;
    case 64:
        spr = face_spr[ow->player][teams[ow->player].b5 - 1];
        func_00323890(spr, 1, 0);
        ow->spr = spr;
        for (j = 0; j < teams[ow->player].b5; j++) {
            m = teams[ow->player].b40[j];
            ch = teams[ow->player].team[m].b16;
            row = rows[teams[ow->player].b5 - 1][m];
            spr = name_spr[ow->player][row][j];
            func_00323890(spr, 1, 0);
        }
        ow->state++;
    case 65:
        if (func_00323B40(ow->spr, 0)) {
            ow->state = 80;
        }
        break;
    case 80:
        break;
    }
}

/* a player's order: buttons A, B and C put the next member in the slot they stand for; the
 * random button picks one of the six orders; the computer orders at random */
void func_0013A500(TASK *t)
{
    unsigned short in;
    OCURSOR_WORK *cw;
    int unused52;
    int flag = 0;
    unsigned short held;
    OCURSOR_WORK *o;
    unsigned short keys[3] = {0x200, 0x500, 0x700};
    unsigned short n;
    unsigned char slot;
    unsigned char map[3][3] = {{0, 0, 0}, {0, 0, 1}, {0, 1, 2}};
    unsigned char perms[6][3] = {{0, 1, 2}, {0, 2, 1}, {1, 0, 2}, {1, 2, 0}, {2, 0, 1}, {2, 1, 0}};
    int r;
    int i;

    cw = t->work;
    if (teams[cw->player].b10 == 1) {
        if (cw->b1 < teams[cw->player].b5) {
            if (teams[cw->player].b5 == 1) {
                in = keys[2];
            } else {
                if (D_009E9780 == 8) {
                    if (cw->player == D_009E9748) {
                        in = func_00171BE0(cw->player, 1);
                        held = func_00171BE0(cw->player, 1);
                    } else {
                        o = D_00415C18[cw->player ^ 1]->work;
                        if (o->b3) {
                            in = func_00171BE0(cw->player ^ 1, 2);
                            held = func_00171BE0(cw->player ^ 1, 1);
                        } else {
                            in = 0;
                            held = 0;
                        }
                    }
                } else {
                    in = func_00171BE0(cw->player, 1);
                    held = func_00171BE0(cw->player, 1);
                }
                if (held & 0x1000) {
                    flag = 128;
                }
                if ((held & 0x2000) && (in & 0x700) && !cw->b2) {
                    cw->b4 = (int)(njRandom() * 6.0f * 6.0f) % 6;
                    cw->b4 |= 0x80;
                }
                if (D_00415960) {
                    in = keys[2];
                }
            }
            n = teams[cw->player].b5 - 1;
            if (cw->b4 & 0x80) {
                for (i = 0; i < 3; i++) {
                    switch (perms[cw->b4 & 0x7F][i]) {
                    case 0:
                        if (!(cw->b2 & 1) && (keys[n] & 0x100)) {
                            in = 0x100;
                        }
                        break;
                    case 1:
                        if (!(cw->b2 & 2) && (keys[n] & 0x200)) {
                            in = 0x200;
                        }
                        break;
                    case 2:
                        if (!(cw->b2 & 4) && (keys[n] & 0x400)) {
                            in = 0x400;
                        }
                        break;
                    }
                }
            }
            if ((in & 0x100) && !(cw->b2 & 1) && (keys[n] & 0x100)) {
                slot = map[n][0];
                teams[cw->player].b40[cw->b1] = slot;
                teams[cw->player].team[slot].b16 = cw->b1 | flag;
                cw->b2 |= 1;
                func_0014E3F0(294, 0);
                cw->b1++;
                return;
            } else if ((in & 0x200) && !(cw->b2 & 2) && (keys[n] & 0x200)) {
                slot = map[n][1];
                teams[cw->player].b40[cw->b1] = slot;
                teams[cw->player].team[slot].b16 = cw->b1 | flag;
                cw->b2 |= 2;
                func_0014E3F0(294, 0);
                cw->b1++;
                return;
            } else if ((in & 0x400) && !(cw->b2 & 4) && (keys[n] & 0x400)) {
                slot = map[n][2];
                teams[cw->player].b40[cw->b1] = slot;
                teams[cw->player].team[slot].b16 = cw->b1 | flag;
                cw->b2 |= 4;
                func_0014E3F0(294, 0);
                cw->b1++;
                return;
            }
        }
        if (cw->b1 >= teams[cw->player].b5) {
            if (teams[cw->player].b5 == 1) {
                teams[cw->player].b40[0] = 0;
                teams[cw->player].b40[1] = 1;
                teams[cw->player].b40[2] = 2;
                teams[cw->player].team[0].b16 = 0;
                teams[cw->player].team[1].b16 = 1;
                teams[cw->player].team[2].b16 = 2;
            }
            if (D_009E9780 == 13) {
                if (cw->b3 != 1 && func_00351390()) {
                    cw->b3 = 1;
                    cw->b1 = 3;
                }
            } else {
                cw->b3 = 1;
                cw->b1 = 3;
            }
        }
    } else if (D_009E9780 == 13) {
        if (cw->b3 != 1 && func_00351420()) {
            func_0014E3F0(294, 0);
            cw->b3 = 1;
            cw->b1 = 3;
        }
    } else {
        cw->b3 = 1;
        if (cw->b1 < teams[cw->player].b5) {
            if (teams[cw->player].b5 != 1) {
                r = (int)(njRandom() * 6.0f * 6.0f) % 6;
            } else {
                r = 0;
            }
            for (i = 0; i < 3; i++) {
                teams[cw->player].b40[i] = perms[r][i];
                teams[cw->player].team[perms[r][i]].b16 = i;
            }
            func_0014E3F0(294, 0);
        }
        cw->b1 = 3;
    }
}

/* add a quad to a draw batch */
void func_0013ADF0(void *batch, unsigned short n, short x, short y, float z, unsigned short u, unsigned short v,
           short w, short h, float sx, float sy, unsigned short a4, unsigned short a5, unsigned char a6,
           unsigned short tw, unsigned short th, int c0, int c1, int c2, int c3)
{
    QUAD_ENTRY *q;

    q = &((QBATCH *)batch)->ptr[((QBATCH *)batch)->count];
    q->n = n;
    q->x = x;
    q->y = y;
    q->z = z;
    q->u = u;
    q->v = v;
    q->w = w;
    q->h = h;
    q->flags = a4 | a5 << 1;
    q->b21 = a6;
    q->sx = sx;
    q->sy = sy;
    q->tw = tw;
    q->th = th;
    q->col[0] = c0;
    q->col[1] = c1;
    q->col[2] = c2;
    q->col[3] = c3;
    q->l52 = 0;
    q->l56 = 0;
    q->l60 = 0;
    q->l64 = 0;
    q->cx = 0.0f;
    q->cy = 0.0f;
    q->f76 = 0.0f;
    q->l80 = 0;
    q->l84 = 0;
    q->l88 = 0;
    q->l92 = 0;
    ((QBATCH *)batch)->count++;
}

/* add a quad that turns about (cx, cy) to a draw batch */
void func_0013AEC0(void *batch, short n, short x, short y, float z, unsigned short u, unsigned short v, short w,
           short h, float sx, float sy, unsigned short a4, unsigned short a5, unsigned char a6,
           unsigned short tw, unsigned short th, int c0, int c1, int c2, int c3, short cx, short cy,
           short a76, short a80, short a84, short a88, int a92)
{
    QUAD_ENTRY *q;

    q = &((QBATCH *)batch)->ptr[((QBATCH *)batch)->count];
    q->n = n;
    q->x = x;
    q->y = y;
    q->z = z;
    q->u = u;
    q->v = v;
    q->w = w;
    q->h = h;
    q->flags = a4 | a5 << 1;
    q->b21 = a6;
    q->sx = sx;
    q->sy = sy;
    q->tw = tw;
    q->th = th;
    q->col[0] = c0;
    q->col[1] = c1;
    q->col[2] = c2;
    q->col[3] = c3;
    q->l52 = 0;
    q->l56 = 0;
    q->l60 = 0;
    q->l64 = 0;
    q->cx = cx;
    q->cy = cy;
    q->f76 = a76;
    q->l80 = a80;
    q->l84 = a84;
    q->l88 = a88;
    q->l92 = a92;
    ((QBATCH *)batch)->count++;
}

/* after the order select: wait for a button, then on (func_0030D750) */
void func_0013AFC0(TASK *t)
{
    int in;

    func_00175EE0();
    in = func_00171B30(0, 2);
    if (in & 0x100) {
        func_00155DA0(func_0030D750, t);
    }
}

/* the colour a character gets: the one asked for, or when another player already has the same
 * character in that colour, the first colour of the character's list nobody uses */
unsigned char func_0013B010(unsigned char c, unsigned char want)
{
    int i;
    int j;
    int found = 0;
    char order[4][12] = {
        {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11}, {4, 5, 6, 7, 8, 0, 1, 2, 3, 9, 10, 11},
        {8, 9, 10, 11, 0, 1, 2, 3, 4, 5, 6, 7}, {0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3}
    };
    unsigned char used[12] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    unsigned char b5;
    unsigned char b4;
    unsigned char row;
    unsigned char v;
    unsigned char ret;

    PORT_ONLY(if (c >= 41 && c < 48 && want < 12) want %= 6;)       /* the seven added ones have six colours: the rest is empty */
    ret = want;
    if (D_009E9780 == 13) {
        return ret;
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            b5 = teams[i].team[j].b5;
            b4 = teams[i].team[j].b4;
#ifdef KOFXI_PORT                       /* 12 and up are the player's own colours, and 255 none yet: `used` has no place for them */
            if (b4 == c && b5 >= 12) {
                found |= b5 == want;
                continue;
            }
#endif
            if (b4 == c && b5 == want) {
                found = 1;
                used[(unsigned char)b5] = 1;
            } else if (b4 == c) {
                used[(unsigned char)b5] = 1;
            }
        }
    }
    if (found) {
        row = 3;
        PORT_ONLY(row = 0;)             /* all twelve, not only the first four: with SAME CHARACTERS there may be six alike */
        for (i = 0; i < 12; i++) {
            v = order[row][i];
            PORT_ONLY(if (c >= 41 && c < 48 && v >= 6) continue;)
            if (!used[v]) {
                ret = v;
                break;
            }
        }
    }
    return ret;
}

/* the colour a button picks: A-D, plus 4 with start held, 8 with the other one */
unsigned char func_0013B150(unsigned short in)
{
    int base = 0;
    int r = 0;

    if (in & 0x1000) {
        base = 4;
    } else if (in & 0x2000) {
        base = 8;
    }
    if (in & 0x100) {
        r = base;
    } else if (in & 0x200) {
        r = base + 1;
    } else if (in & 0x400) {
        r = base + 2;
    } else if (in & 0x800) {
        r = base + 3;
    } else if (in & 0x4000) {
        r = 12;
    } else if (in & 0x8000) {
        r = 13;
    }
    return r;
}
