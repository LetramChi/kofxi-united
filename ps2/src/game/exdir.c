/* exdir.c - the fight's screen: "gauExDirector", which loads the EX movie (the clips the frames
 * around the gauges are made of) with its textures; the life bars, the power gauge, the other
 * gauge and the stun gauge; the tasks that play the frames' clips; the timer; how a hit takes the
 * gauge at 1260; the clips for the round's start and end ("Time over", "KO"), the announcements
 * and the combo counter with its bonus; and the rounds won in a row and the score.
 */
#include "game/kofxi.h"

/* a task of the game's scheduler: its work area at 16 */
typedef struct {
    int unk[4];
    void *work;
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

extern unsigned char D_009BD9D0;
extern int D_009BBB70[];               /* the files read */

/* a team member (team.c) */
typedef struct {
    unsigned char b0;
    unsigned char b1;           /* 1: its character */
    char unk2[6];
    short life;                 /* 8: its life */
    short red;                  /* 10: the life it can win back (the red part of the bar) */
    short stun;                 /* 12: its stun gauge */
    short w14;                  /* 14: the life shown */
    char unk16[16];
} MEMBER;

/* how often a kind of move came in a combo */
typedef struct {
    short n;                    /* 0 */
    short w2;                   /* 2 */
    short w4;                   /* 4 */
} COMBOHIT;

/* a player's slot (team.c) */
typedef struct {
    unsigned char b0;
    unsigned char b1;            /* 1: the member on the floor */
    char unk2[3];
    unsigned char members;       /* 5: how many in the team */
    char unk6[1];
    unsigned char hits;          /* 7: the hits in the combo */
    unsigned char last;          /* 8: the hits the frame before */
    unsigned char shown;         /* 9: the hits shown */
    unsigned char b10;           /* 10: 1 = a human plays it */
    char unkB[1];
    unsigned int flags;          /* 12 */
    char unk10[2];
    unsigned short w18;          /* 18 */
    unsigned short wins;         /* 20: the rounds won in a row */
    char unk16[18];
    unsigned char order[3];      /* 40: the members' order */
    unsigned char b43;           /* 43: how the round was won */
    unsigned char b44;           /* 44 */
    char unk2D[11];
    int gauge[2];                /* 56: the two gauges' totals */
    unsigned char cnt[4];        /* 64: [0] counts the frames the gauges fill by themselves */
    int score;                   /* 68 */
    int bonus;                   /* 72: the combo's bonus */
    char unk4C[256];
    MEMBER team[3];              /* 252 */ /* +0x14C here */
    COMBOHIT moves[11];          /* 348: the combo's moves, by kind */ /* +0x1AC here */
    char unk1EE[90];
} PLAYER;                       /* 0x248 bytes; a field's name carries its place on the arcade */
extern PLAYER teams[4];
extern int D_009BDA70;                 /* the frame count */
extern unsigned char D_009BD9D8;        /* the debug switches */
extern unsigned int D_01D4D918;        /* the game's flags */

/* where a life bar goes on the screen */
typedef struct {
    float x0, y0, z;            /* 0: its left end, top */
    float x1, y1;               /* 12: its left end, bottom */
    float unk20;
    float x2;                   /* 24: its right end, top */
    float unk28[2];
    float x3;                   /* 36: its right end, bottom */
    float unk40[5];
    unsigned char alpha;        /* 60 */
    char unk61[3];
} BARPOS;

/* where a gauge goes on the screen */
typedef struct {
    float x0, y0, z;            /* 0: its left end, top */
    float unk12;
    float y1;                   /* 16: its bottom */
    float unk20;
    float x2;                   /* 24: its right end */
    float unk28[8];
    unsigned short alpha;       /* 60 */
    char unk62[2];
} GAUGEPOS;

/* where the stun gauge goes on the screen */
typedef struct {
    float x0, y0, z;            /* 0: its left end, top */
    float unk12;
    float y1;                   /* 16: its bottom */
    float unk20;
    float x2;                   /* 24: its right end */
    float unk28[5];
    char unk48[2];
    short blink;                /* 50: counts while it blinks */
    unsigned char low;                   /* 52: set while it is low */
    char unk53[3];
} STUNPOS;

/* a coloured point */
typedef struct {
    float x;
    float y;
    float z;
    unsigned int col;
} PVTX;
void func_00304B30(PVTX *v, int n, int a);

extern NJS_TEXLIST g_8C12B598;
extern short g_8C12B5A0[];
extern short g_8C12BEA0[5][9];          /* the shakes, by how hard; 100 ends one */
extern CLIPDEF g_8C12B5B0[];
extern char *g_8C12BE8C[4];
extern char *g_8C12BE9C[1];
extern unsigned int g_8C12BEFC[];       /* the power gauge's colours, by stock */
extern unsigned int g_8C12BF18[];       /* the other gauge's */

TASK *func_00155B50(void (*func)(TASK *t), const char *name, int a, int b, int c);
void func_00155A10(void);
void func_00155DA0(void (*func)(TASK *t), TASK *t);
void func_00155DC0(TASK *t);
void func_0014D1F0(void);
void func_001A0530(int n);
void func_001A0CC0(void);
void func_00155940(void);
void func_0018F5A0(void);
void func_0018F420(void *p);
void func_0018F460(void);
short func_0018F4B0(char **p, int n);
void *func_001983B0(int h);
void func_00197FF0(void);
int func_003036A0(void);
void func_003036D0(NJS_TEXLIST *tl);
void func_003221B0(int a, int b, NJS_TEXLIST *tl, void *c, void *d, int e, int f);
void func_00322A70(void);
void func_00323980(int i, int slot);
TASK *func_00323890(int i, int mode, int slot);
int func_00323B40(int a, int b);
void njSetBackColor(unsigned int c1, unsigned int c2, unsigned int c3);
void njSetTextureName(NJS_TEXNAME *texname, void *addr, unsigned int globalIndex,
                      unsigned int attr);
void njReleaseTexture(NJS_TEXLIST *texlist);

void func_00134930(TASK *t);
void func_00130130(TASK *t);
void f_8C0A60BC(TASK *t);
int func_0032D0A0(void);
void func_001548D0_2(void);

/* a point */
typedef struct {
    float x, y, z;
} POS3;

/* the file's variables, in the order they have in RAM (8C3599DC-8C359FD8) */
unsigned char D_009BCED0;               /* the load's step */
unsigned char g_8C3599DD;               /* the shake: how hard */
BARPOS D_009BCBC0[4][3];
GAUGEPOS D_009BC9C0[4][2];              /* the power gauge, the other */
STUNPOS D_009BC8E0[4];
POS3 D_009BC8A0[3];                     /* where the timer goes: its top left corner, its bottom
                                         * left, its top right */
NJS_TEXNAME g_8C359F04[4];
void *g_8C359FC4[4];                    /* the textures read */
char D_004158B8_3;                        /* set when the movie is loaded */
signed char g_8C359FD6;                 /* the shake's step, -1 when none */
extern unsigned char D_009E9780;       /* the mode */

extern char D_009E95C8;
extern int D_01D11D40;
void func_003054D0(void);

extern unsigned char D_0092F35A;       /* 1 and 3: one against one, no teams */

extern unsigned char D_009CB280;

void func_00134960(TASK *t);

void func_00134930(TASK *t)
{
    if (D_004158B8_3) {
        func_00155DA0(func_00134960, t);
    }
}

void func_00130770(void);

void func_00130130(TASK *t)
{
    int unused;

    D_009BD9D0 = 255;
    func_00155940();
    func_00130770();
    func_001548D0_2();
    func_00155DC0(t);
}

#ifdef NON_MATCHING
/* 0x32D0A0, not matching yet */
/* loads the four textures and the movie; 1 when done */
int func_0032D0A0(void)
{
    int i;
    int h;

    switch (D_009BCED0) {
    case 0:
        func_00197FF0();
        func_0018F460();
        D_009BCED0 = 16;
    case 16:
        if (func_0018F4B0(g_8C12BE8C, 4)) {
            for (i = 0; i < 4; i++) {
                h = D_009BBB70[i];
                g_8C359FC4[i] = func_001983B0(h);
            }
            func_0018F5A0();
            D_009BCED0 = 32;
        }
        break;
    case 32:
        for (i = 0; i < 4; i++) {
            njSetTextureName(&g_8C359F04[i], g_8C359FC4[i], i + 11, 0x40800000);
        }
        D_009BCED0 = 33;
    case 33:
        func_003036D0(&g_8C12B598);
        D_009BCED0 = 34;
        break;
    case 34:
        if (!func_003036A0()) {
            break;
        }
        func_0018F460();
        for (i = 0; i < 4; i++) {
            func_0018F420(&g_8C359FC4[i]);
        }
        func_00197FF0();
        D_009BCED0 = 48;
        break;
    case 48:
        if (func_0018F4B0(g_8C12BE9C, 1)) {
            for (i = 0; i < sizeof g_8C12BE9C / sizeof g_8C12BE9C[0]; i++) {
                func_003221B0(D_009BBB70[i], 0, &g_8C12B598, g_8C12B5A0, g_8C12B5B0, 2, 0);
            }
            func_0018F460();
            D_009BCED0 = 64;
        }
        break;
    case 64:
        return 1;
    }
    return 0;
}
#endif

/* draws the life bar of a side's k-th member: green (yellow when it is not on the floor) up to
 * its life, red up to the life it can win back, black to the end; it blinks white when low */
extern int func_003542B0(void);
void func_0018F8D0(int side, int k)
{
    unsigned char a;
    int i;
    float life;
    unsigned int col;
    int m;
    float red;
    PVTX pv[12];
    float w;

    if (func_003542B0()) {
        return;
    }
    m = teams[side].order[k];
    life = teams[side].team[m].life;
    red = teams[side].team[m].red;
    if (life < 0.0f) {
        life = 0.0f;
    }
    if (red < 0.0f) {
        red = 0.0f;
    }
    w = D_009BCBC0[side][k].x2 - D_009BCBC0[side][k].x0;
    pv[0].x = D_009BCBC0[side][k].x0;
    pv[1].x = D_009BCBC0[side][k].x1;
    if (side) {
        pv[0].x -= 1.0f;
        pv[1].x -= 1.0f;
    }
    pv[2].x = w * (life / 112.0f) + pv[0].x;
    pv[3].x = pv[2].x;
    pv[4].x = pv[2].x;
    pv[5].x = pv[2].x;
    pv[6].x = w * (red / 112.0f) + pv[0].x;
    pv[7].x = pv[6].x;
    pv[8].x = pv[6].x;
    pv[9].x = pv[6].x;
    pv[10].x = D_009BCBC0[side][k].x2;
    pv[11].x = D_009BCBC0[side][k].x3;
    pv[0].y = D_009BCBC0[side][k].y0;
    pv[1].y = D_009BCBC0[side][k].y1;
    if (D_009CB280 == 1) {
        pv[1].y += 1.0f;
    }
    for (i = 1; i <= 5; i++) {
        pv[i * 2].y = pv[0].y;
        (pv + 1)[i * 2].y = pv[1].y;
    }
    for (i = 0; i < 12; i++) {
        pv[i].z = D_009BCBC0[0][0].z;
    }
    a = D_009BCBC0[side][k].alpha;
    if (k == 0) {
        if (teams[side].team[m].w14 <= 11 && (D_009BDA70 & 1)) {
            col = 0xFFFFFF;
        } else if (teams[side].team[m].w14 <= 33.6000023f && (D_009BDA70 & 4)) {
            col = 0xFFFFFF;
        } else if (teams[side].b1 == m) {
            col = 0x11FD43;
        } else if (D_0092F35A) {
            col = 0x11FD43;
        } else {
            col = 0xFCB212;
        }
    } else {
        if (teams[side].b1 == m) {
            col = 0x11FD43;
        } else if (D_0092F35A) {
            col = 0x11FD43;
        } else {
            col = 0xFCB212;
        }
    }
    pv[0].col = pv[1].col = pv[2].col = pv[3].col = col | a << 24;
    pv[4].col = a << 24 | 0xFF0000;
    pv[5].col = pv[4].col;
    pv[6].col = pv[4].col;
    pv[7].col = pv[4].col;
    pv[8].col = 0;
    pv[9].col = pv[8].col;
    pv[10].col = pv[8].col;
    pv[11].col = pv[8].col;
    func_00304B30(pv, 12, 1);
}

/* draws a side's power gauge: the part filled in the colour of its stock, the rest in the colour
 * of the stock below */
extern unsigned int D_00364D00[];
void func_0018FCC0(int side)
{
    PVTX pv[8];
    int i;
    float frac;
    float w;
    int n;

    w = D_009BC9C0[side][0].x2 - D_009BC9C0[side][0].x0;
    n = teams[side].gauge[0] / 112;
    frac = (float)(teams[side].gauge[0] % 112) / 112.0f;
    pv[0].x = D_009BC9C0[side][0].x0;
    pv[1].x = pv[0].x;
    pv[2].x = pv[0].x + w * frac;
    pv[3].x = pv[2].x;
    pv[4].x = pv[2].x;
    pv[5].x = pv[2].x;
    pv[6].x = D_009BC9C0[side][0].x2;
    pv[7].x = pv[6].x;
    pv[0].y = D_009BC9C0[side][0].y0;
    pv[1].y = D_009BC9C0[side][0].y1;
    if (D_009CB280 == 1) {
        pv[1].y += 1.0f;
    }
    for (i = 1; i <= 3; i++) {
        pv[i * 2].y = pv[0].y;
        (pv + 1)[i * 2].y = pv[1].y;
    }
    for (i = 0; i < 8; i++) {
        pv[i].z = D_009BC9C0[side][0].z;
    }
    pv[0].col = (D_00364D00 + 1)[n];
    pv[0].col |= D_009BC9C0[side][0].alpha << 24;
    pv[1].col = pv[0].col;
    pv[2].col = pv[0].col;
    pv[3].col = pv[0].col;
    pv[4].col = D_00364D00[n];
    if (n) {
        pv[4].col |= D_009BC9C0[side][0].alpha << 24;
    }
    pv[5].col = pv[4].col;
    pv[6].col = pv[5].col;
    pv[7].col = pv[6].col;
    func_00304B30(pv, 8, 1);
}

/* draws a side's other gauge the same way; from two stocks up it blinks */
extern unsigned int D_00364D20[];
void func_0018FEB0(int side)
{
    PVTX pv[8];
    int i;
    float frac;
    float w;
    int n;

    w = D_009BC9C0[side][1].x2 - D_009BC9C0[side][1].x0;
    n = teams[side].gauge[1] / 112;
    frac = (float)(teams[side].gauge[1] % 112) / 112.0f;
    pv[0].x = D_009BC9C0[side][1].x0;
    pv[1].x = pv[0].x;
    pv[2].x = pv[0].x + w * frac;
    pv[3].x = pv[2].x;
    pv[4].x = pv[2].x;
    pv[5].x = pv[2].x;
    pv[6].x = D_009BC9C0[side][1].x2;
    pv[7].x = pv[6].x;
    pv[0].y = D_009BC9C0[side][1].y0;
    pv[1].y = D_009BC9C0[side][1].y1;
    if (D_009CB280 == 1) {
        pv[1].y += 1.0f;
    }
    for (i = 1; i <= 3; i++) {
        pv[i * 2].y = pv[0].y;
        (pv + 1)[i * 2].y = pv[1].y;
    }
    for (i = 0; i < 8; i++) {
        pv[i].z = D_009BC9C0[side][1].z;
    }
    if (n >= 2) {
        if (D_009BDA70 & 1) {
            n = 4;
        }
    }
    pv[0].col = (D_00364D20 + 1)[n];
    pv[0].col |= D_009BC9C0[side][1].alpha << 24;
    pv[1].col = pv[0].col;
    pv[2].col = pv[0].col;
    pv[3].col = pv[0].col;
    pv[4].col = D_00364D20[n];
    if (n) {
        pv[4].col |= D_009BC9C0[side][1].alpha << 24;
    }
    pv[5].col = pv[4].col;
    pv[6].col = pv[5].col;
    pv[7].col = pv[6].col;
    func_00304B30(pv, 8, 1);
}

/* draws the stun gauge of the member on the floor: red, blinking with white while it is low */
void func_001900C0(int side)
{
    char i;
    PVTX pv[8];
    float w = D_009BC8E0[side].x2 - D_009BC8E0[side].x0;
    unsigned char m = teams[side].order[0];
    pv[1].x = (pv[0].x = D_009BC8E0[side].x0);
    pv[3].x = (pv[2].x = pv[0].x + (w * (teams[side].team[m].stun / 112.0f)));
    pv[4].x = pv[2].x;
    pv[5].x = pv[2].x;
    pv[6].x = D_009BC8E0[side].x2;
    pv[7].x = pv[6].x;
    pv[0].y = D_009BC8E0[side].y0;
    pv[1].y = D_009BC8E0[side].y1;
    if (D_009CB280 == 1) {
        pv[1].y += 1.0f;
    }
    for (i = 1; i < 4; i++) {
        pv[i * 2].y = pv[0].y;
        pv[1 + i * 2].y = pv[1].y;
    }

    for (i = 0; i < 8; i++) {
        pv[i].z = D_009BC8E0[side].z;
    }

    if (teams[side].team[m].stun >= 37) {
        D_009BC8E0[side].low = 0;
    }
    if (teams[side].team[m].stun < 29) {
        D_009BC8E0[side].low = 1;
    }
    if (D_009BC8E0[side].low) {
        D_009BC8E0[side].blink++;
        if (D_009BC8E0[side].blink & 4) {
            pv[0].col = 0xFFFF0000;
        } else {
            pv[0].col = 0xFFFFFFFF;
        }
    } else {
        pv[0].col = 0xFFFF0000;
    }
    pv[1].col = pv[0].col;
    pv[2].col = pv[0].col;
    pv[3].col = pv[0].col;
    pv[4].col = 0;
    pv[5].col = pv[4].col;
    pv[6].col = pv[5].col;
    pv[7].col = pv[6].col;
    func_00304B30(pv, 8, 1);
}

/* the work of a side's EX movie task */
typedef struct {
    char unk0[8];
    int side;                  /* 8 */
    char unk12[172];
    unsigned char step;         /* 184 */
    unsigned char clip;         /* 185: the clip playing */
} EXWORK;

/* a side's EX movie: the clip for the side and the team (one member or three), then its end;
 * when the side's flag 32 is set it cuts to the last clips */
void func_001902F0(TASK *t)
{
    EXWORK *w;
    int unused[3];

    w = t->work;
    if (teams[w->side].flags & 32) {
        w->step = 32;
    }
    switch (w->step) {
    case 0:
        if (w->side) {
            if (teams[w->side].members == 1) {
                w->clip = 56;
            } else {
                w->clip = 48;
            }
            func_00323890(w->clip, 1, 2);
        } else {
            if (teams[w->side].members == 1) {
                w->clip = 54;
            } else {
                w->clip = 43;
            }
            func_00323890(w->clip, 1, 2);
        }
        w->step = 1;
    case 1:
        if (func_00323B40(w->clip, 2)) {
            w->step = 1;
            break;
        } else {
            break;
        }
    case 16:
        if (w->side) {
            if (teams[w->side].members == 1) {
                func_00323890(57, 1, 2);
            } else {
                func_00323890(49, 1, 2);
            }
        } else {
            if (teams[w->side].members == 1) {
                func_00323890(55, 1, 2);
            } else {
                func_00323890(44, 1, 2);
            }
        }
        w->step = 17;
    case 17:
        break;
    case 32:
        if (w->side) {
            func_00323890(49, 1, 2);
            func_00323890(50, 1, 2);
            func_00323890(51, 1, 2);
            func_00323890(52, 1, 2);
        } else {
            func_00323890(44, 1, 2);
            func_00323890(45, 1, 2);
            func_00323890(46, 1, 2);
            func_00323890(47, 1, 2);
        }
        w->step = 33;
    case 33:
        break;
    }
}

/* the work of a side's gauge frame task */
typedef struct {
    unsigned char side;         /* 0 */
    unsigned char frame;        /* 1: the frame's step */
    unsigned char power;        /* 2: the power gauge's step */
    unsigned char other;        /* 3: the other gauge's step */
    char unk4;
    unsigned char clip[4];      /* 5: the clips playing, one per step */
    char unk9[3];
    int stocks;                /* 12: the power gauge's stocks */
    int ostocks;               /* 16: the other gauge's */
} HUDWORK;

void func_0018D010(int i, int j, unsigned char side);
void func_00190C00(int side);

/* the frames around a side's gauges: the frame comes in, the power gauge flashes when a stock
 * is won, and the other gauge's frame changes with its stocks; with debug switch 2 the gauges
 * fill by themselves, with 4 the other is kept full */
void func_001905B0(TASK *t)
{
    int t1[2][2] = {{58, 59}, {66, 67}};
    int t2[2][2] = {{60, 63}, {68, 71}};
    int t3[2][2] = {{61, 64}, {69, 72}};
    int t4[2][5] = {{62, 65}, {70, 73}};
    int side;
    HUDWORK *w;
    int flags;
    int u36;
    int u32;
    int u28;
    int u24;
    int n1;
    int n0;
    int o1;
    int o0;
    int u4;
    int u0;

    side = 0;
    flags = 0;
    u36 = 0;
    w = t->work;
    side = w->side;
    if (teams[side].b10 == 1) {
        if (D_009BD9D8 & 2) {
            if ((teams[side].cnt[0] & 3) == 3) {
                teams[side].gauge[0]++;
            }
            teams[side].cnt[0]++;
        }
        if (D_009BD9D8 & 4) {
            teams[side].gauge[1] = 224;
        }
    }
    func_0018D010(0, 0, side);
    func_0018D010(1, 0, side);
    o0 = w->stocks;
    o1 = w->ostocks;
    n0 = teams[side].gauge[0] / 112;
    n1 = teams[side].gauge[1] / 112;
    if (w->stocks != n0) {
        w->stocks = n0;
        flags |= 1;
    }
    w->ostocks = n1;
    if (w->frame != 0 && w->frame != 1) {
        if (flags & 1) {
            w->power = 16;
        }
        if (D_01D4D918 & 4) {
            switch (w->ostocks) {
            case 0:
                if (w->other == 0 || w->other == 1) {
                    break;
                }
                w->other = 0;
                break;
            case 1:
                if (w->other == 16 || w->other == 17 || w->other == 32 || w->other == 33) {
                    break;
                }
                w->other = 32;
                break;
            case 2:
                if (w->other == 48 || w->other == 49 || w->other == 64 || w->other == 65) {
                    break;
                }
                w->other = 64;
                break;
            }
        } else {
            func_00190C00(side);
        }
    }
    switch (w->frame) {
    case 0:
        w->clip[0] = t1[side][0];
        func_00323890(w->clip[0], 1, 2);
        w->frame = 1;
        break;
    case 1:
        if (func_00323B40(w->clip[0], 2)) {
            w->frame = 16;
        }
        break;
    case 16:
        w->clip[0] = t1[side][1];
        func_00323890(w->clip[0], 1, 2);
        w->frame = 17;
        break;
    case 17:
        break;
    }
    switch (w->power) {
    case 0:
        w->clip[1] = t2[side][0];
        func_00323890(w->clip[1], 1, 2);
        w->power = 1;
        break;
    case 1:
        break;
    case 16:
        w->clip[1] = t2[side][1];
        func_00323890(w->clip[1], 1, 2);
        w->power = 17;
        break;
    case 17:
        if (func_00323B40(w->clip[1], 2)) {
            w->power = 0;
        }
        break;
    }
    switch (w->other) {
    case 0:
        func_00190C00(side);
        w->other = 1;
        break;
    case 1:
        break;
    case 16:
        func_00190C00(side);
        w->clip[2] = t3[side][0];
        func_00323890(w->clip[2], 1, 2);
        w->other = 17;
        break;
    case 17:
        break;
    case 32:
        func_00190C00(side);
        w->clip[2] = t3[side][1];
        func_00323890(w->clip[2], 1, 2);
        w->other = 33;
        break;
    case 33:
        if (func_00323B40(w->clip[2], 2)) {
            w->other = 16;
        }
        break;
    case 48:
        func_00190C00(side);
        w->clip[3] = t4[side][0];
        func_00323890(w->clip[3], 1, 2);
        w->other = 49;
        break;
    case 49:
        break;
    case 64:
        func_00190C00(side);
        w->clip[3] = t4[side][1];
        func_00323890(w->clip[3], 1, 2);
        w->other = 65;
        break;
    case 65:
        if (func_00323B40(w->clip[3], 2)) {
            w->other = 48;
        }
        break;
    }
}

/* stops the other gauge's frame clips of a side */
void func_00190C00(int side)
{
    if (side == 0) {
        func_00323980(61, 2);
        func_00323980(64, 2);
        func_00323980(62, 2);
        func_00323980(65, 2);
    } else {
        func_00323980(69, 2);
        func_00323980(72, 2);
        func_00323980(70, 2);
        func_00323980(73, 2);
    }
}

void func_0018F8D0(int side, int k);
void func_001900C0(int side);

/* draws a side's life bars, one for each member, and its stun gauge */
void func_00190C80(TASK *t)
{
    int *w;
    int side;

    w = t->work;
    side = *w & 1;
    func_0018F8D0(side, 0);
    if (teams[side].members >= 2) {
        func_0018F8D0(side, 1);
    }
    if (teams[side].members >= 3) {
        func_0018F8D0(side, 2);
    }
    func_001900C0(side);
}

void func_0018FCC0(int side);
void func_0018FEB0(int side);

/* draws a side's power gauge, and the other when it is in play */
void func_00190D20(TASK *t)
{
    int side;
    int *w;

    side = 0;
    w = t->work;
    side = *w & 1;
    func_0018FCC0(side);
    if (D_01D4D918 & 4) {
        func_0018FEB0(side);
    }
}

/* how hard a hit was, from its damage (negative): 0 to 3 */
int func_00190D70(short dmg)
{
    int r;

    r = 0;
    if (dmg <= -1 && dmg >= -10) {
        r = 1;
    } else if (dmg <= -11 && dmg >= -30) {
        r = 2;
    } else if (dmg <= -31) {
        r = 3;
    }
    return r;
}

/* how much a hit takes off the gauge at 1260, by how hard it was (lessened in a long combo, not
 * for 4), larger for the member on the floor */
int func_00190DD0(unsigned int id, char lvl)
{
    char t1[2][5] = {{0, 2, 8, 16, 32}, {0, 3, 12, 24, 32}};
    char t2[3][2] = {{0, 0}, {-1, 1}, {-2, 0}};
    char k;
    int side;
    int mem;
    int n;
    int i;
    int r;

    k = lvl;
    side = (id & 12) >> 2;
    mem = (id & 48) >> 4;
    r = 0;
    if (lvl != 4) {
        n = teams[side].hits;
        if (n <= 3) {
            i = 0;
        } else if (n <= 8) {
            i = 1;
        } else if (n >= 9) {
            i = 2;
        }
        k += t2[i][0];
        if (k < t2[i][1]) {
            k = t2[i][1];
        }
    }
    if (teams[side].b1 == mem) {
        r = t1[1][k];
    } else {
        r = t1[0][k];
    }
    return r;
}

void *func_0018A0A0(int side, int m);
void f_8C0941BC(void *data, int count, short x, short y, float z);
void njSetTexture(void *tl);

/* the sprites a task collects in a frame, drawn at once by f_8C0941BC */
typedef struct {
    int count;
    void *ptr;
    char data[576];
} BATCH;
void func_0013AEC0(BATCH *batch, short n, short x, short y, float z, unsigned short u, unsigned short v, short w,
           short h, float sx, float sy, unsigned short a4, unsigned short a5, unsigned char a6,
           unsigned short tw, unsigned short th, int c0, int c1, int c2, int c3, short cx, short cy,
           short a76, short a80, short a84, short a88, int a92);

/* what a fighter's hits of this frame took off the gauge at 1260 (team.c) */
typedef struct {
    char unk0[1260];
    short w1260;
    short w1262;                /* 1262: how hard the hardest was */
} HITGAUGE;

/* the work of the timer task */
typedef struct {
    char unk0[16];
    unsigned short angle;       /* 16 */
    char unk18[4];
    short w22;                  /* 22 */
    char unk24[160];
    unsigned char step;         /* 184 */
    char unk185;
    char blink;                 /* 186 */
} TIMEWORK;
extern short g_8C27D392;                /* the balance between the sides, -90 to 90 */
extern unsigned char D_009BDA50;        /* where it goes when no one hits (2: by the players) */
extern unsigned char sides_in_play;        /* the players a human plays */
extern short D_009BDA60[5];             /* the time: left, frames to the next second, frames a
                                         * second, the time before, frames gone */
extern unsigned short D_00415C60;       /* the time shown */
extern unsigned int D_009BA208[];

/* the timer: counts down the time (unless the board says it is infinite), plays its clips when
 * it changes, leans toward the side that hits, shakes with the hits, and blinks at ten seconds */
extern short D_009BD9B8;
extern signed char D_009BCEC8;
extern unsigned char D_009BCEC0;
extern short D_00364CA0[][9];
extern unsigned char D_0092F35C;
extern char D_00364290[];
extern void func_00314DA0(void *tex, void *v, int n, float x, float y, float z);
typedef struct { int count; void *ptr; } BAT190;
void func_00190F30(TASK *t) {
 TIMEWORK *w; short x; char data[0x248]; int i; short y; short s; int d; int u36; short ww; int u48; int u12; int col; int u32; int j; BAT190 batch; short hh; HITGAUGE *f; int draw; short u54; char lvl; short tgt;
 u54 = 0;
    lvl = 0;
    col = 0x80FCB212;
    w = t->work;
    batch.count = 0;
    batch.ptr = data;
    if (!(D_01D4D918 & 0x10000)) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 3; j++) {
                f = func_0018A0A0(i, j);
                if (f) {
                    d = f->w1260;
                    if (d != 0) {
                        if (i) {
                            D_009BD9B8 = D_009BD9B8 - d;
                        } else {
                            D_009BD9B8 = D_009BD9B8 + d;
                        }
                    }
                    if (D_009BD9B8 <= -90) {
                        D_009BD9B8 = -90;
                    }
                    if (D_009BD9B8 >= 90) {
                        D_009BD9B8 = 90;
                    }
                    if (lvl < f->w1262) {
                        lvl = f->w1262;
                    }
                    f->w1260 = 0;
                    f->w1262 = 0;
                    if (lvl) {
                        D_009BCEC8 = 0;
                        D_009BCEC0 = lvl;
                    }
                }
            }
        }
    }
    if (D_009BCEC8 >= 0) {
        s = D_00364CA0[D_009BCEC0][D_009BCEC8];
        D_009BCEC8++;
    } else {
        s = 0;
    }
    if (s == 100) {
        D_009BCEC8 = -1;
        D_009BCEC0 = 0;
        s = 0;
    }
    if (D_009BCEC8 == -1 && (D_01D4D918 & 256)) {
        switch (D_009BDA50) {
        case 0:
            tgt = 90;
            break;
        case 1:
            tgt = -90;
            break;
        case 2:
            if ((sides_in_play & 3) == 3) {
                tgt = 0;
            } else if ((sides_in_play & 3) == 1) {
                tgt = -90;
            } else {
                tgt = 90;
            }
            break;
        case 3:
        default:
            break;
        }
        s = tgt - D_009BD9B8;
        if (s >= 4) {
            s = 4;
        } else if (s <= -4) {
            s = -4;
        }
        D_009BD9B8 += s;
        s = 0;
    }
    w->angle = D_009BD9B8 + s;
    D_009BDA60[3] = D_009BDA60[0];
    if (D_01D4D918 & 4) {
        if (!(D_01D4D918 & ~7)) {
            if (D_009BDA60[1] >= 0) {
                D_009BDA60[4]++;
                if (!(D_009BA208[0] & 16)) {
                    D_009BDA60[1]--;
                    if (D_009BDA60[1] < 0) {
                        D_009BDA60[1] = D_009BDA60[2];
                        D_009BDA60[0]--;
                    }
                    if (D_009BDA60[0] < 0) {
                        D_01D4D918 |= 0x40000;
                        D_009BDA60[0] = 0;
                    }
                }
            }
        }
    }
    D_00415C60 = D_009BDA60[0];
    if (D_009BDA60[3] != D_009BDA60[0]) {
        if (D_009BDA60[0] <= 10) {
            w->step = 32;
        } else {
            w->step = 16;
        }
    }
    switch (w->step) {
    case 0:
        func_00323890(37, 1, 2);
        w->step = 1;
    case 1:
        if (func_00323B40(37, 2)) {
            if (D_009BDA60[0] <= 10) {
                w->step = 32;
            } else {
                w->step = 16;
            }
        }
        break;
    case 16:
        if (D_009BDA60[0] % 10 == 9) {
            func_00323890(39, 1, 2);
        } else {
            func_00323890(41, 1, 2);
        }
        w->step = 17;
    case 17:
        break;
    case 32:
        if (D_009BDA60[0] % 10 == 9) {
            func_00323890(40, 1, 2);
        } else {
            func_00323890(42, 1, 2);
        }
        w->step = 33;
    case 33:
        break;
    }
    if (D_009BD9B8 > 0) {
        col = 0x80FF0000;
    }
    if (D_009BD9B8 < 0) {
        col = 0x800000FF;
    }
    x = D_009BC8A0[0].x;
    y = D_009BC8A0[0].y;
    hh = (D_009BC8A0[1].y - D_009BC8A0[0].y) / 2.0f;
    draw = 1;
    if (D_009BDA60[0] <= 10) {
        if (!(D_01D4D918 & 0x10100)) {
            if (w->blink & 4) {
                draw = 1;
            } else {
                draw = 0;
            }
            w->blink++;
        }
    }
    if (D_009BC8A0[0].z == 0.0f) {
        draw = 0;
    }
    if (draw) {
        if (D_0092F35C == 1) {
            func_0013AEC0((BAT190 *)&batch, 1, x, y, 0.0f, 0, 0, 128, 64, 1.0f, 1.0f, 0, 0, 0, 128, 128, -1, -1, -1, -1, 64, 64, 0, 0, 0, (short)w->angle, 8192);
            func_0013AEC0((BAT190 *)&batch, 1, x, y + hh, 0.01f, 0, 64, 128, 64, 1.0f, 1.0f, 0, 0, 0, 128, 128, col, col, col, col, 64, 0, 0, 0, 0, (short)w->angle, 8192);
            func_0013AEC0((BAT190 *)&batch, 3, x, y + hh, 0.01f, 0, 64, 128, 64, 1.0f, 1.0f, 0, 0, 0, 128, 128, -1, -1, -1, -1, 64, 0, 0, 0, 0, (short)w->angle, 0);
        } else {
            func_0013AEC0((BAT190 *)&batch, 1, x, y, 0.0f, 0, 0, 128, 64, 1.0f, 1.0f, 0, 0, 0, 128, 128, -1, -1, -1, -1, 64, 64, 0, 0, 0, 0, 8192);
        }
    }
    w->w22 += 4;
    if (w->w22 >= 0) {
        w->w22 = 0;
    }
    func_00314DA0(D_00364290, data, batch.count, 0.0f, 0.0f, D_009BC8A0[0].z);
}

extern unsigned short scene;       /* the stage being played */
void func_00193970(void);
void func_00311090(int a);
void func_00155CA0(TASK *t);

/* the round's opening clip; when it has played the round starts */
void func_001917C0(TASK *t)
{
    int unused[2];
    HUDWORK *w;

    w = t->work;
    switch (w->frame) {
    case 0:
        func_00323890(0, 1, 2);
        w->frame = 1;
    case 1:
        if (func_00323B40(0, 2)) {
            w->frame = 48;
        } else {
            break;
        }
    case 48:
        if (scene == 258) {
            func_00193970();
        }
        D_01D4D918 |= 4;
        func_00311090(0);
        func_00155CA0(t);
        if (D_009E9780 == 8) {
            D_009E95C8 = 0;
            if (!D_01D11D40) {
                func_003054D0();
            }
        }
        return;
    }
}

void func_00191B10(int side);
void func_00191B60(int side);
void func_00191BB0(int side);
void func_00191C00(int side);
void func_00191C40(TASK *t);
void func_00191C70(TASK *t);
void func_00191CA0(TASK *t);
void func_00191CB0(TASK *t);
void func_00191CF0(TASK *t);

/* plays the clips for what the side's flags announce */
void func_001918C0(TASK *t)
{
    HUDWORK *w;

    w = t->work;
    if (teams[w->side].hits >= 2) {
    }
    if (teams[w->side].flags & 32) {
        func_00191B10(w->side);
    }
    if (teams[w->side].flags & 128) {
        func_00191B60(w->side);
    }
    if (teams[w->side].flags & 256) {
        func_00191BB0(w->side);
    }
    if (teams[w->side].flags & 4) {
        func_00191C00(w->side);
    }
    if (teams[w->side].flags & 16) {
        func_00191C70(t);
    }
    if (teams[w->side].flags & 8) {
        func_00191C40(t);
    }
    if (teams[w->side].flags & 1) {
        func_00191CA0(t);
    }
    if (teams[w->side].flags & 2) {
        func_00191CB0(t);
    }
    if (teams[w->side].flags & 64) {
        func_00191CF0(t);
    }
}

void func_00191B10(int side)
{
    int unused;

    switch (side) {
    case 0:
        func_00323890(5, 1, 2);
        break;
    case 1:
        func_00323890(6, 1, 2);
        break;
    }
}

void func_00191B60(int side)
{
    int unused;

    switch (side) {
    case 0:
        func_00323890(75, 1, 2);
        break;
    case 1:
        func_00323890(77, 1, 2);
        break;
    }
}

void func_00191BB0(int side)
{
    int unused;

    switch (side) {
    case 0:
        func_00323890(76, 1, 2);
        break;
    case 1:
        func_00323890(78, 1, 2);
        break;
    }
}

void func_00191C00(int side)
{
    int unused;

    if (side) {
        func_00323890(4, 1, 2);
    } else {
        func_00323890(3, 1, 2);
    }
}

void func_00191C40(TASK *t)
{
    int unused;

    func_00323980(8, 2);
    func_00323890(7, 1, 2);
}

void func_00191C70(TASK *t)
{
    int unused;

    func_00323980(7, 2);
    func_00323890(8, 1, 2);
}

void func_00191CA0(TASK *t)
{
    int unused;

    func_00323890(1, 1, 2);
}

void func_00191CB0(TASK *t)
{
    int unused;

    if (D_01D4D918 & 0x10100) {
        return;
    }
    func_00323890(2, 1, 2);
}

void func_00191CF0(TASK *t)
{
    int unused;

    func_00323890(74, 1, 2);
}

extern unsigned short D_0092F348;
extern unsigned int D_00411D18[];
void func_0014CC60(void);
short func_0018A250(unsigned char side);
int func_00323B70(int i, int slot);
void func_00323510(int i, int on, int slot);
void func_00192190(TASK *t);

/* "Time over": its clip, then the "KO" task */
void func_00191D00(TASK *t)
{
    HUDWORK *w;
    HUDWORK *nw;
    TASK *nt;

    w = t->work;
    switch (w->frame) {
    case 0:
        func_00323890(14, 1, 2);
        w->frame = 1;
    case 1:
        if (func_00323B40(14, 2)) {
            w->frame = 2;
        }
        break;
    case 2:
        nt = func_00155B50(func_00192190, "KO", 57, 3, 0);
        nw = nt->work;
        nw->frame = 0;
        D_01D4D918 |= 8;
        func_00155CA0(t);
        return;
    }
}

/* the end of a round: the clip for how it was won, then the "KO" task */
void func_00191DD0(TASK *t)
{
    HUDWORK *w;
    HUDWORK *nw;
    TASK *nt;

    w = t->work;
    switch (w->frame) {
    case 0:
        switch (D_009BDA50) {
        case 0:
            switch (teams[0].b43) {
            case 0:
                w->frame = 16;
                break;
            case 1:
                w->frame = 32;
                break;
            case 2:
                w->frame = 48;
                break;
            case 3:
                w->frame = 64;
                break;
            }
            break;
        case 1:
            switch (teams[1].b43) {
            case 0:
                w->frame = 16;
                break;
            case 1:
                w->frame = 32;
                break;
            case 2:
                w->frame = 48;
                break;
            case 3:
                w->frame = 64;
                break;
            }
            break;
        case 2:
        case 3:
        default:
            w->frame = 80;
            break;
        }
        D_0092F348 |= 32;
        teams[0].w18 |= 2048;
        teams[1].w18 |= 2048;
        D_00411D18[0] |= 1;
        func_0014CC60();
        break;
    case 16:
        func_00323890(53, 1, 2);
        if (D_009E9780 != 7) {
            func_00323890(9, 1, 2);
        }
        w->power = 9;
        w->frame = 96;
        break;
    case 32:
        func_00323890(53, 1, 2);
        if (D_009E9780 != 7) {
            func_00323890(11, 1, 2);
        }
        w->power = 11;
        w->frame = 96;
        break;
    case 48:
        func_00323890(53, 1, 2);
        if (D_009E9780 != 7) {
            func_00323890(12, 1, 2);
        }
        w->power = 12;
        w->frame = 96;
        break;
    case 64:
        func_00323890(53, 1, 2);
        if (D_009E9780 != 7) {
            func_00323890(13, 1, 2);
        }
        w->power = 13;
        w->frame = 96;
        break;
    case 80:
        func_00323890(53, 1, 2);
        if (D_009E9780 != 7) {
            func_00323890(10, 1, 2);
        }
        w->power = 10;
        w->frame = 96;
        break;
    case 96:
        if (func_00323B40(w->power, 2)) {
            w->frame = 112;
            teams[0].w18 |= 4096;
            teams[1].w18 |= 4096;
            D_0092F348 &= 0xFFDF;
            D_00411D18[0] &= ~1;
        }
        break;
    case 112:
        if (D_01D4D918 & 0x20000) {
            nt = func_00155B50(func_00192190, "KO", 57, 3, 0);
            nw = nt->work;
            nw->frame = 0;
            D_01D4D918 |= 16;
            func_00155CA0(t);
            return;
        }
        break;
    }
}

/* "KO": the clip for who won (a perfect, or not) or a draw */
void func_00192190(TASK *t)
{
    HUDWORK *w;

    w = t->work;
    switch (w->frame) {
    case 0:
        if (D_009E9780 == 7 || D_009E9780 == 8) {
            w->frame = 96;
            break;
        }
        switch (D_009BDA50) {
        case 0:
            if (teams[0].b10 == 2 && D_009E9780 != 13) {
                w->frame = 48;
            } else {
                w->frame = 17;
                if (!D_0092F35A) {
                    if (func_0018A250(0) == 336) {
                        w->frame = 16;
                    }
                } else {
                    if (teams[0].team[teams[0].order[0]].life == 112) {
                        w->frame = 16;
                    }
                }
            }
            break;
        case 1:
            if (teams[1].b10 == 2 && D_009E9780 != 13) {
                w->frame = 48;
            } else {
                w->frame = 33;
                if (!D_0092F35A) {
                    if (func_0018A250(1) == 336) {
                        w->frame = 32;
                    }
                } else {
                    if (teams[1].team[teams[1].order[0]].life == 112) {
                        w->frame = 32;
                    }
                }
            }
            break;
        case 2:
        case 3:
        default:
            w->frame = 64;
            break;
        }
        D_01D4D918 |= 512;
        break;
    case 16:
        func_00323890(19, 1, 2);
        w->power = 19;
        w->frame = 80;
        break;
    case 17:
        func_00323890(16, 1, 2);
        w->power = 16;
        w->frame = 80;
        break;
    case 32:
        func_00323890(20, 1, 2);
        w->power = 20;
        w->frame = 80;
        break;
    case 33:
        func_00323890(17, 1, 2);
        w->power = 17;
        w->frame = 80;
        break;
    case 48:
        func_00323890(18, 1, 2);
        w->power = 18;
        w->frame = 80;
        break;
    case 64:
        func_00323890(15, 1, 2);
        w->power = 15;
        w->frame = 80;
        break;
    case 80:
        if (func_00323B40(w->power, 2)) {
            w->frame = 96;
        }
        break;
    case 96:
        D_01D4D918 |= 32;
        func_00155CA0(t);
        return;
    }
}

/* turns the clips 21 to 36 on while clip 7 or 8 plays, off otherwise */
void func_001924D0(HUDWORK *w)
{
    if (func_00323B70(7, 2) || func_00323B70(8, 2)) {
        func_00323510(21, 1, 2);
        func_00323510(22, 1, 2);
        func_00323510(23, 1, 2);
        func_00323510(24, 1, 2);
        func_00323510(25, 1, 2);
        func_00323510(26, 1, 2);
        func_00323510(27, 1, 2);
        func_00323510(28, 1, 2);
        func_00323510(29, 1, 2);
        func_00323510(30, 1, 2);
        func_00323510(31, 1, 2);
        func_00323510(32, 1, 2);
        func_00323510(33, 1, 2);
        func_00323510(34, 1, 2);
        func_00323510(35, 1, 2);
        func_00323510(36, 1, 2);
    } else {
        func_00323510(21, 0, 2);
        func_00323510(22, 0, 2);
        func_00323510(23, 0, 2);
        func_00323510(24, 0, 2);
        func_00323510(25, 0, 2);
        func_00323510(26, 0, 2);
        func_00323510(27, 0, 2);
        func_00323510(28, 0, 2);
        func_00323510(29, 0, 2);
        func_00323510(30, 0, 2);
        func_00323510(31, 0, 2);
        func_00323510(32, 0, 2);
        func_00323510(33, 0, 2);
        func_00323510(34, 0, 2);
        func_00323510(35, 0, 2);
        func_00323510(36, 0, 2);
    }
}

void func_0019FE60(int player);

#ifdef KOFXI_PORT
void training_sign(int side, int on);
#endif
/* the combo counter: the hits as they come, the combo's bonus when it ends, and its clips */
void func_00192710(TASK *t)
{
    HUDWORK *w;
    int side;
    int flags = 0;
    int i;
    PLAYER *p;
    int total;
    int per;
    struct {
        int base;              /* the bonus for a move of this kind */
        int more;              /* for each more of it */
        int add;
    } tbl[11] = {
        {300, 200, 0}, {600, 500, 0}, {0, 0, 0}, {1000, 600, 0}, {1000, 600, 0}, {2000, 800, 0},
        {4000, 800, 0}, {5000, 1000, 2}, {6000, 1500, 2}, {8000, 2000, 3}, {9000, 2500, 3},
    };

    w = t->work;
    side = w->side;
    p = &teams[side];
    if (teams[side].hits == 2 && teams[side].last == 1) {
        if (teams[side].hits > 99) {
            teams[side].hits = 99;
        }
        teams[side].shown = teams[side].hits;
        w->frame = 0;
    } else if (teams[side].hits >= 3 && teams[side].hits != teams[side].last) {
        if (teams[side].hits > 99) {
            teams[side].hits = 99;
        }
        teams[side].shown = teams[side].hits;
        if (w->frame != 0 && w->frame != 1) {
            w->frame = 16;
            flags = 1;
            if (teams[side].hits / 10 % 10 != teams[side].last / 10 % 10) {
                flags |= 2;
            }
        }
    } else if (teams[side].hits == 0 && teams[side].last >= 2) {
        teams[side].shown = teams[side].last;
        if (w->frame == 18) {
            w->frame = 32;
        }
    } else if (teams[side].hits == 0 && w->frame == 18) {
        w->frame = 32;
    }
    if (teams[side].hits == 0 && teams[side].last >= 0) {
        total = 0;
        for (i = 0; i < 11; i++) {
            if (p->moves[i].n) {
                total += tbl[i].base;
                if (p->moves[i].n >= 2) {
                    if (p->moves[i].w4) {
                        per = p->moves[i].w2 + tbl[i].add - 1;
                    } else {
                        per = p->moves[i].w2 - 1;
                    }
                    total += tbl[i].more * per;
                }
            }
        }
        if (total) {
            func_0018D3E0(side, total);
            p->bonus = total;
            func_0019FE60(side);
        }
    }
    switch (w->frame) {
    case 0:
        if (side) {
            func_00323890(32, 1, 2);
            w->power = 32;
        } else {
            func_00323890(25, 1, 2);
            w->power = 25;
        }
        w->frame = 1;
    case 1:
        func_001924D0(w);
        if (func_00323B40(w->power, 2)) {
            w->frame = 16;
        }
        break;
    case 16:
        if (side) {
            func_00323890(36, 1, 2);
            func_00323890(31, 1, 2);
            if (flags & 2) {
                func_00323890(34, 1, 2);
            }
            w->power = 31;
        } else {
            func_00323890(35, 1, 2);
            func_00323890(24, 1, 2);
            if (flags & 2) {
                func_00323890(27, 1, 2);
            }
            w->power = 24;
        }
        w->frame = 17;
    case 17:
        func_001924D0(w);
        if (func_00323B40(w->power, 2)) {
            w->frame = 18;
        }
        break;
    case 18:
        func_001924D0(w);
        break;
    case 32:
        if (side) {
            func_00323890(33, 1, 2);
            w->power = 33;
        } else {
            func_00323890(26, 1, 2);
            w->power = 26;
        }
        w->frame = 33;
    case 33:
        func_001924D0(w);
        if (func_00323B40(w->power, 2)) {
            w->frame = 48;
        }
        break;
    case 48:
        if (teams[side].shown >= 30) {
            if (side) {
                func_00323890(29, 1, 2);
                w->power = 29;
            } else {
                func_00323890(22, 1, 2);
                w->power = 22;
            }
        } else if (teams[side].shown >= 20) {
            if (side) {
                func_00323890(28, 1, 2);
                w->power = 28;
            } else {
                func_00323890(21, 1, 2);
                w->power = 21;
            }
        } else if (teams[side].shown >= 10) {
            if (side) {
                func_00323890(30, 1, 2);
                w->power = 30;
            } else {
                func_00323890(23, 1, 2);
                w->power = 23;
            }
        }
        w->frame = 49;
    case 49:
        func_001924D0(w);
        if (func_00323B40(w->power, 2)) {
            w->frame = 64;
        }
        break;
    case 64:
        break;
    case 80:
        break;
    }
#ifdef KOFXI_PORT
    training_sign(side, w->frame <= 18);        /* HIT COMBO is there, and is not leaving yet */
#endif
    teams[side].last = teams[side].hits;
}

typedef struct {
    short u, v, w, h;
} SPRRECT;
extern SPRRECT D_003660C0[];            /* the font's characters (from 28) and the labels */
extern char D_009BD538[];               /* the font's texture */
void func_001788C0(SPRRECT *s, void *tex, float x, float y, int a, int b, float c, float d,
                int e, int f);
int sprintf(char *s, const char *fmt, ...);

/* a side's rounds won in a row, with two humans; its score and the rounds against the machine */
extern unsigned char D_009E9720;
extern int D_009BDA10;
extern unsigned char D_009BDB10;
extern SPRRECT D_00364C70[];
extern char D_00364290[];
int func_003542B0(void);
void func_0020A3E0(void);
int func_00192D60(void);
/* a side's rounds won in a row, with two humans; its score and the rounds against the machine */
void func_00192DA0(TASK *t)
{
    char buf[32];
    PLAYER *p;
    int i;
    int side;
    int *w;
    int n;

    n = func_003542B0();
    if (n) {
        return;
    }
    w = t->work;
    side = *w;
    p = &teams[side];
    if (D_01D4D918 & 4) {
        if (D_009E9780 == 13) {
            func_0020A3E0();
        } else {
            if (D_009E9780 == 8) {
                return;
            }
            if (D_009E9780 == 7 && side == D_009E9720) {
                if (D_009E9720 == 0) {
                    if (D_0092F35A == 3) {
                        if (p->wins) {
                            func_001788C0(&D_003660C0[12], D_009BD538, 64.0f, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            sprintf(buf, "%02d", p->wins);
                            for (i = 0; i < 2; i++) {
                                func_001788C0(&D_003660C0[buf[i] - 28], D_009BD538, i * 14 + 120, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            }
                        } else {
                            func_001788C0(&D_003660C0[11], D_009BD538, 64.0f, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                        }
                    } else {
                        func_001788C0(&D_003660C0[11], D_009BD538, 64.0f, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                    }
                } else {
                    if (D_0092F35A == 3) {
                        if (p->wins) {
                            func_001788C0(&D_003660C0[12], D_009BD538, 496.0f, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            sprintf(buf, "%02d", p->wins);
                            for (i = 0; i < 2; i++) {
                                func_001788C0(&D_003660C0[buf[i] - 28], D_009BD538, i * 14 + 552, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            }
                        } else {
                            func_001788C0(&D_003660C0[11], D_009BD538, 488.0f, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                        }
                    } else {
                        func_001788C0(&D_003660C0[11], D_009BD538, 488.0f, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                    }
                }
            } else if (p->b10 == 1) {
                if ((D_009BDB10 & 3) == 3) {
                    if (D_009E9780 != 13) {
                        switch (side) {
                        case 0:
                            if (p->wins) {
                                if (func_00192D60()) {
                                    n = -1;
                                    func_001788C0(&D_003660C0[13], D_009BD538, 64.0f, 11.0f, 0, 1, 15.5f, 512.0f, n, 0);
                                } else {
                                    n = -1;
                                    func_001788C0(&D_003660C0[12], D_009BD538, 64.0f, 11.0f, 0, 1, 15.5f, 512.0f, n, 0);
                                }
                                sprintf(buf, "%02d", p->wins);
                                for (i = 0; i < 2; i++) {
                                    func_001788C0(&D_003660C0[buf[i] - 28], D_009BD538, i * 14 + 120, 11.0f, 0, 1, 15.5f, 512.0f, n, 0);
                                }
                            } else {
                                func_001788C0(&D_003660C0[11], D_009BD538, 64.0f, 11.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            }
                            break;
                        case 1:
                            if (p->wins) {
                                if (func_00192D60()) {
                                    n = -1;
                                    func_001788C0(&D_003660C0[13], D_009BD538, 496.0f, 11.0f, 0, 1, 15.5f, 512.0f, n, 0);
                                } else {
                                    n = -1;
                                    func_001788C0(&D_003660C0[12], D_009BD538, 496.0f, 11.0f, 0, 1, 15.5f, 512.0f, n, 0);
                                }
                                sprintf(buf, "%02d", p->wins);
                                for (i = 0; i < 2; i++) {
                                    func_001788C0(&D_003660C0[buf[i] - 28], D_009BD538, i * 14 + 552, 11.0f, 0, 1, 15.5f, 512.0f, n, 0);
                                }
                            } else {
                                func_001788C0(&D_003660C0[11], D_009BD538, 488.0f, 11.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            }
                            break;
                        }
                    }
                } else {
                    switch (side) {
                    case 0:
                        if (D_009E9780 == 6 || D_009E9780 == 14) {
                            func_001788C0(&D_003660C0[12], D_009BD538, 64.0f, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            sprintf(buf, "%03d", D_009BDA10);
                            for (i = 0; i < 3; i++) {
                                func_001788C0(&D_003660C0[buf[i] - 28], D_009BD538, i * 14 + 120, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            }
                        } else {
                            func_001788C0(&D_003660C0[14], D_009BD538, 64.0f, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            sprintf(buf, "%08d", p->score);
                            for (i = 0; i < 8; i++) {
                                func_001788C0(&D_003660C0[buf[i] - 28], D_009BD538, i * 14 + 112, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            }
                        }
                        break;
                    case 1:
                        if (D_009E9780 == 6 || D_009E9780 == 14) {
                            func_001788C0(&D_003660C0[12], D_009BD538, 496.0f, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            sprintf(buf, "%03d", D_009BDA10);
                            for (i = 0; i < 3; i++) {
                                func_001788C0(&D_003660C0[buf[i] - 28], D_009BD538, i * 14 + 552, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            }
                        } else {
                            func_001788C0(&D_003660C0[14], D_009BD538, 420.0f, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            sprintf(buf, "%08d", p->score);
                            for (i = 0; i < 8; i++) {
                                func_001788C0(&D_003660C0[buf[i] - 28], D_009BD538, i * 14 + 472, 13.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                            }
                        }
                        break;
                    }
                }
            }
        }
    }
    if (D_0092F35A == 1 && D_009BC8A0[0].z > 1.0f) {
        if (side) {
            func_001788C0(&D_00364C70[p->b44], D_00364290, 552.0f, 51.0f + D_009BC8A0[4].y, 0, 1, 15.5f, 512.0f, -1, 0);
        } else {
            func_001788C0(&D_00364C70[p->b44], D_00364290, 62.0f, 51.0f + D_009BC8A0[4].y, 0, 1, 15.5f, 512.0f, -1, 0);
        }
    }
}

/* clip 79 */
void func_00193970(void)
{
    func_00323890(79, 1, 2);
}

extern NJS_TEXLIST g_8C12B598;
extern short g_8C12B5A0[8];
extern CLIPDEF g_8C12B5B0[162];
extern char *g_8C12BE8C[4];
extern char *g_8C12BE9C[1];
extern short g_8C12BEA0[5][9];
extern unsigned int g_8C12BEFC[7];
extern unsigned int g_8C12BF18[6];
