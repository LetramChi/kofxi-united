/* exdir.c - the fight's screen: "gauExDirector", which loads the EX movie (the clips the frames
 * around the gauges are made of) with its textures; the life bars, the power gauge, the other
 * gauge and the stun gauge; the tasks that play the frames' clips; the timer; how a hit takes the
 * gauge at 1260; the clips for the round's start and end ("Time over", "KO"), the announcements
 * and the combo counter with its bonus; and the rounds won in a row and the score.
 * @base 8C0A5FD4
 */
#include "kofxi.h"

/* a task of the game's scheduler: its work area at 16 */
typedef struct {
    long unk[4];
    void *work;
} TASK;

/* Ninja's NJS_TEXNAME and NJS_TEXLIST */
typedef struct {
    void *filename;
    unsigned long attr;
    unsigned long texaddr;
} NJS_TEXNAME;

typedef struct {
    NJS_TEXNAME *textures;
    unsigned long nbTexture;
} NJS_TEXLIST;

extern unsigned char g_8C27CAA4;
extern long g_8C35B158[];               /* the files read */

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
    unsigned char b1;           /* 1: the member on the floor */
    char unk2b[3];
    unsigned char members;      /* 5: how many in the team */
    char unk6;
    unsigned char hits;         /* 7: the hits in the combo */
    unsigned char last;         /* 8: the hits the frame before */
    unsigned char shown;        /* 9: the hits shown */
    unsigned char b10;          /* 10: 1 = a human plays it */
    char unk11;
    unsigned long flags;        /* 12 */
    char unk16[2];
    unsigned short w18;         /* 18 */
    unsigned short wins;        /* 20: the rounds won in a row */
    char unk22[18];
    unsigned char order[3];     /* 40: the members' order */
    unsigned char b43;          /* 43: how the round was won */
    char unk44[12];
    long gauge[2];              /* 56: the two gauges' totals */
    unsigned char cnt[4];       /* 64: [0] counts the frames the gauges fill by themselves */
    long score;                 /* 68 */
    long bonus;                 /* 72: the combo's bonus */
    char unk76[176];
    MEMBER team[3];             /* 252 */
    COMBOHIT moves[11];         /* 348: the combo's moves, by kind */
    char unk414[90];
} PLAYER;
extern PLAYER g_8C27CBA4[4];
extern long g_8C27CB84;                 /* the frame count */
extern unsigned char g_8C27CAA2;        /* the debug switches */
extern unsigned long g_8C35BF24;        /* the game's flags */

/* where a life bar goes on the screen */
typedef struct {
    float x0, y0, z;            /* 0: its left end, top */
    float x1, y1;               /* 12: its left end, bottom */
    float unk20;
    float x2;                   /* 24: its right end, top */
    float unk28[2];
    float x3;                   /* 36: its right end, bottom */
    float unk40[2];
    unsigned char alpha;        /* 48 */
    char unk49[3];
} BARPOS;

/* where a gauge goes on the screen */
typedef struct {
    float x0, y0, z;            /* 0: its left end, top */
    float unk12;
    float y1;                   /* 16: its bottom */
    float unk20;
    float x2;                   /* 24: its right end */
    float unk28[5];
    unsigned short alpha;       /* 48 */
    char unk50[2];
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
    char low;                   /* 52: set while it is low */
    char unk53[3];
} STUNPOS;

/* a coloured point */
typedef struct {
    float x;
    float y;
    float z;
    unsigned long col;
} PVTX;
void f_8C0937F8(PVTX *v, long n, long a);

extern NJS_TEXLIST g_8C12B598;
extern short g_8C12B5A0[];
extern short g_8C12BEA0[5][9];          /* the shakes, by how hard; 100 ends one */
extern CLIPDEF g_8C12B5B0[];
extern char *g_8C12BE8C[4];
extern char *g_8C12BE9C[1];
extern unsigned long g_8C12BEFC[];       /* the power gauge's colours, by stock */
extern unsigned long g_8C12BF18[];       /* the other gauge's */

TASK *f_8C079918(void (*func)(TASK *t), const char *name, long a, long b, long c);
void f_8C079850(void);
void f_8C079B32(void (*func)(TASK *t), TASK *t);
void f_8C079B50(TASK *t);
void f_8C0A0906(void);
void f_8C0950CC(long n);
void f_8C095800(void);
void f_8C0DB380(void);
void f_8C0BEC9C(void);
void f_8C0BEB70(void *p);
void f_8C0BEB96(void);
short f_8C0BEBCA(char **p, long n);
void *f_8C0EBEEC(long h);
void f_8C0A9CB8(void);
long f_8C091E82(void);
void f_8C091F22(NJS_TEXLIST *tl);
void f_8C060BF8(long a, long b, NJS_TEXLIST *tl, void *c, void *d, long e, long f);
void f_8C060E54(void);
void f_8C061622(long i, long slot);
TASK *f_8C06154C(long i, long mode, long slot);
long f_8C06175A(long a, long b);
void njSetBackColor(unsigned long c1, unsigned long c2, unsigned long c3);
void njSetTextureName(NJS_TEXNAME *texname, void *addr, unsigned long globalIndex,
                      unsigned long attr);
void njReleaseTexture(NJS_TEXLIST *texlist);

void f_8C0A6064(TASK *t);
void f_8C0A6090(TASK *t);
void f_8C0A60BC(TASK *t);
long f_8C0A611C(void);
void f_8C0A6326(void);

/* a point */
typedef struct {
    float x, y, z;
} POS3;

/* the file's variables, in the order they have in RAM (8C3599DC-8C359FD8) */
unsigned char g_8C3599DC;               /* the load's step */
unsigned char g_8C3599DD;               /* the shake: how hard */
BARPOS g_8C3599E0[4][3];
GAUGEPOS g_8C359C50[4][2];              /* the power gauge, the other */
STUNPOS g_8C359DF0[4];
POS3 g_8C359ED0[3];                     /* where the timer goes: its top left corner, its bottom
                                         * left, its top right */
unsigned char g_8C359EF4[12];           /* nothing refers to it */
short g_8C359F00;
NJS_TEXNAME g_8C359F04[4];
unsigned char g_8C359F34[144];          /* nothing refers to it */
void *g_8C359FC4[4];                    /* the textures read */
char g_8C359FD4;                        /* set when the movie is loaded */
unsigned char g_8C359FD5;               /* the director's step */
signed char g_8C359FD6;                 /* the shake's step, -1 when none */

/* starts the EX movie: the director loads it, this task waits for it */
void f_8C0A5FD4(TASK *t)
{
    f_8C079850();
    f_8C0A0906();
    njSetBackColor(0, 0, 0);
    f_8C0950CC(772);
    f_8C095800();
    g_8C359FD4 = 0;
    g_8C359FD5 = 0;
    f_8C079918(f_8C0A60BC, "gauExDirector", 9, 0, 0);
    f_8C079B32(f_8C0A6064, t);
}

void f_8C0A6064(TASK *t)
{
    if (g_8C359FD4) {
        f_8C079B32(f_8C0A6090, t);
    }
}

void f_8C0A6090(TASK *t)
{
    long unused;

    g_8C27CAA4 = 255;
    f_8C0DB380();
    f_8C0BEC9C();
    f_8C0A6326();
    f_8C079B50(t);
}

/* "gauExDirector" */
void f_8C0A60BC(TASK *t)
{
    switch (g_8C359FD5) {
    case 0:
        g_8C3599DC = 0;
        g_8C359FD5 = 1;
    case 1:
        if (f_8C0A611C()) {
            g_8C359FD5++;
        }
        break;
    case 2:
        break;
    }
}

/* loads the four textures and the movie; 1 when done */
long f_8C0A611C(void)
{
    long i;
    long h;

    switch (g_8C3599DC) {
    case 0:
        f_8C0A9CB8();
        f_8C0BEB96();
        g_8C3599DC = 16;
    case 16:
        if (f_8C0BEBCA(g_8C12BE8C, 4)) {
            for (i = 0; i < 4; i++) {
                h = g_8C35B158[i];
                g_8C359FC4[i] = f_8C0EBEEC(h);
            }
            f_8C0BEC9C();
            g_8C3599DC = 32;
        }
        break;
    case 32:
        for (i = 0; i < 4; i++) {
            njSetTextureName(&g_8C359F04[i], g_8C359FC4[i], i + 11, 0x40800000);
        }
        g_8C3599DC = 33;
    case 33:
        f_8C091F22(&g_8C12B598);
        g_8C3599DC = 34;
        break;
    case 34:
        if (!f_8C091E82()) {
            break;
        }
        f_8C0BEB96();
        for (i = 0; i < 4; i++) {
            f_8C0BEB70(&g_8C359FC4[i]);
        }
        f_8C0A9CB8();
        g_8C3599DC = 48;
        break;
    case 48:
        if (f_8C0BEBCA(g_8C12BE9C, 1)) {
            for (i = 0; i < sizeof g_8C12BE9C / sizeof g_8C12BE9C[0]; i++) {
                f_8C060BF8(g_8C35B158[i], 0, &g_8C12B598, g_8C12B5A0, g_8C12B5B0, 2, 0);
            }
            f_8C0BEB96();
            g_8C3599DC = 64;
        }
        break;
    case 64:
        return 1;
    }
    return 0;
}

/* frees the textures and the movie */
void f_8C0A6326(void)
{
    long i;

    for (i = 0; i < 4; i++) {
        f_8C0BEB70(&g_8C359FC4[i]);
    }
    njReleaseTexture(&g_8C12B598);
    f_8C060E54();
}

/* draws the life bar of a side's k-th member: green (yellow when it is not on the floor) up to
 * its life, red up to the life it can win back, black to the end; it blinks white when low */
void f_8C0A6398(long side, long k)
{
    PVTX pv[12];
    long i;
    float life;
    float red;
    long m;
    float w;
    unsigned char a;
    unsigned long col;

    m = g_8C27CBA4[side].order[k];
    life = g_8C27CBA4[side].team[m].life;
    red = g_8C27CBA4[side].team[m].red;
    if (life < 0.0f) {
        life = 0.0f;
    }
    if (red < 0.0f) {
        red = 0.0f;
    }
    w = g_8C3599E0[side][k].x2 - g_8C3599E0[side][k].x0;
    pv[0].x = g_8C3599E0[side][k].x0;
    pv[1].x = g_8C3599E0[side][k].x1;
    pv[2].x = life / 112.0f * w + pv[0].x;
    pv[3].x = pv[2].x;
    pv[4].x = pv[2].x;
    pv[5].x = pv[2].x;
    pv[6].x = red / 112.0f * w + pv[0].x;
    pv[7].x = pv[6].x;
    pv[8].x = pv[6].x;
    pv[9].x = pv[6].x;
    pv[10].x = g_8C3599E0[side][k].x2;
    pv[11].x = g_8C3599E0[side][k].x3;
    pv[0].y = g_8C3599E0[side][k].y0;
    pv[1].y = g_8C3599E0[side][k].y1;
    for (i = 1; i <= 5; i++) {
        pv[i * 2].y = pv[0].y;
        (pv + 1)[i * 2].y = pv[1].y;
    }
    pv[0].y = g_8C3599E0[side][k].y0;
    pv[1].y = g_8C3599E0[side][k].y1;
    for (i = 0; i < 12; i++) {
        pv[i].z = g_8C3599E0[side][k].z;
    }
    a = g_8C3599E0[side][k].alpha;
    if (k == 0) {
        if (g_8C27CBA4[side].team[m].w14 <= 11 && (g_8C27CB84 & 1)) {
            col = 0xFFFFFF;
        } else if (g_8C27CBA4[side].team[m].w14 <= 33.6000023f && (g_8C27CB84 & 4)) {
            col = 0xFFFFFF;
        } else if (g_8C27CBA4[side].b1 == m) {
            col = 0x11FD43;
        } else {
            col = 0xFCB212;
        }
    } else {
        if (g_8C27CBA4[side].b1 == m) {
            col = 0x11FD43;
        } else {
            col = 0xFCB212;
        }
    }
    pv[0].col = pv[1].col = pv[2].col = pv[3].col = a << 24 | col;
    pv[4].col = a << 24 | 0xFF0000;
    pv[5].col = pv[4].col;
    pv[6].col = pv[4].col;
    pv[7].col = pv[4].col;
    pv[8].col = 0;
    pv[9].col = pv[8].col;
    pv[10].col = pv[8].col;
    pv[11].col = pv[8].col;
    f_8C0937F8(pv, 12, 1);
}

/* draws a side's power gauge: the part filled in the colour of its stock, the rest in the colour
 * of the stock below */
void f_8C0A6850(long side)
{
    PVTX pv[8];
    long i;
    float frac;
    float w;
    long n;

    w = g_8C359C50[side][0].x2 - g_8C359C50[side][0].x0;
    n = g_8C27CBA4[side].gauge[0] / 112;
    frac = (float)(g_8C27CBA4[side].gauge[0] % 112) / 112.0f;
    pv[0].x = g_8C359C50[side][0].x0;
    pv[1].x = pv[0].x;
    pv[2].x = pv[0].x + w * frac;
    pv[3].x = pv[2].x;
    pv[4].x = pv[2].x;
    pv[5].x = pv[2].x;
    pv[6].x = g_8C359C50[side][0].x2;
    pv[7].x = pv[6].x;
    pv[0].y = g_8C359C50[side][0].y0;
    pv[1].y = g_8C359C50[side][0].y1;
    for (i = 1; i <= 3; i++) {
        pv[i * 2].y = pv[0].y;
        (pv + 1)[i * 2].y = pv[1].y;
    }
    for (i = 0; i < 8; i++) {
        pv[i].z = g_8C359C50[side][0].z;
    }
    pv[0].col = (g_8C12BEFC + 1)[n];
    pv[0].col |= g_8C359C50[side][0].alpha << 24;
    pv[1].col = pv[0].col;
    pv[2].col = pv[0].col;
    pv[3].col = pv[0].col;
    pv[4].col = g_8C12BEFC[n];
    if (n) {
        pv[4].col |= g_8C359C50[side][0].alpha << 24;
    }
    pv[5].col = pv[4].col;
    pv[6].col = pv[5].col;
    pv[7].col = pv[6].col;
    f_8C0937F8(pv, 8, 1);
}

/* draws a side's other gauge the same way; from two stocks up it blinks */
void f_8C0A6A90(long side)
{
    PVTX pv[8];
    long i;
    float frac;
    float w;
    long n;

    w = g_8C359C50[side][1].x2 - g_8C359C50[side][1].x0;
    n = g_8C27CBA4[side].gauge[1] / 112;
    frac = (float)(g_8C27CBA4[side].gauge[1] % 112) / 112.0f;
    pv[0].x = g_8C359C50[side][1].x0;
    pv[1].x = pv[0].x;
    pv[2].x = pv[0].x + w * frac;
    pv[3].x = pv[2].x;
    pv[4].x = pv[2].x;
    pv[5].x = pv[2].x;
    pv[6].x = g_8C359C50[side][1].x2;
    pv[7].x = pv[6].x;
    pv[0].y = g_8C359C50[side][1].y0;
    pv[1].y = g_8C359C50[side][1].y1;
    for (i = 1; i <= 3; i++) {
        pv[i * 2].y = pv[0].y;
        (pv + 1)[i * 2].y = pv[1].y;
    }
    for (i = 0; i < 8; i++) {
        pv[i].z = g_8C359C50[side][1].z;
    }
    if (n >= 2) {
        if (g_8C27CB84 & 1) {
            n = 4;
        }
    }
    pv[0].col = (g_8C12BF18 + 1)[n];
    pv[0].col |= g_8C359C50[side][1].alpha << 24;
    pv[1].col = pv[0].col;
    pv[2].col = pv[0].col;
    pv[3].col = pv[0].col;
    pv[4].col = g_8C12BF18[n];
    if (n) {
        pv[4].col |= g_8C359C50[side][1].alpha << 24;
    }
    pv[5].col = pv[4].col;
    pv[6].col = pv[5].col;
    pv[7].col = pv[6].col;
    f_8C0937F8(pv, 8, 1);
}

/* draws the stun gauge of the member on the floor: red, blinking with white while it is low */
void f_8C0A6CEC(long side)
{
    PVTX pv[8];
    long i;
    float frac;
    long u16;
    long u12;
    long m;
    float w;
    long u0;

    m = g_8C27CBA4[side].order[0];
    w = g_8C359DF0[side].x2 - g_8C359DF0[side].x0;
    frac = g_8C27CBA4[side].team[m].stun / 112.0f;
    pv[0].x = g_8C359DF0[side].x0;
    pv[1].x = pv[0].x;
    pv[2].x = pv[0].x + w * frac;
    pv[3].x = pv[2].x;
    pv[4].x = pv[2].x;
    pv[5].x = pv[2].x;
    pv[6].x = g_8C359DF0[side].x2;
    pv[7].x = pv[6].x;
    pv[0].y = g_8C359DF0[side].y0;
    pv[1].y = g_8C359DF0[side].y1;
    for (i = 1; i <= 3; i++) {
        pv[i * 2].y = pv[0].y;
        (pv + 1)[i * 2].y = pv[1].y;
    }
    for (i = 0; i < 8; i++) {
        pv[i].z = g_8C359DF0[side].z;
    }
    if (g_8C27CBA4[side].team[m].stun >= 37) {
        g_8C359DF0[side].low = 0;
    }
    if (g_8C27CBA4[side].team[m].stun <= 28) {
        g_8C359DF0[side].low = 1;
    }
    if (g_8C359DF0[side].low) {
        g_8C359DF0[side].blink++;
        if (g_8C359DF0[side].blink & 4) {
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
    f_8C0937F8(pv, 8, 1);
}

/* the work of a side's EX movie task */
typedef struct {
    char unk0[8];
    long side;                  /* 8 */
    char unk12[172];
    unsigned char step;         /* 184 */
    unsigned char clip;         /* 185: the clip playing */
} EXWORK;

/* a side's EX movie: the clip for the side and the team (one member or three), then its end;
 * when the side's flag 32 is set it cuts to the last clips */
void f_8C0A6F8C(TASK *t)
{
    EXWORK *w;
    long unused[3];

    w = t->work;
    if (g_8C27CBA4[w->side].flags & 32) {
        w->step = 32;
    }
    switch (w->step) {
    case 0:
        if (w->side) {
            if (g_8C27CBA4[w->side].members == 1) {
                w->clip = 56;
            } else {
                w->clip = 48;
            }
            f_8C06154C(w->clip, 1, 2);
        } else {
            if (g_8C27CBA4[w->side].members == 1) {
                w->clip = 54;
            } else {
                w->clip = 43;
            }
            f_8C06154C(w->clip, 1, 2);
        }
        w->step = 1;
    case 1:
        if (f_8C06175A(w->clip, 2)) {
            w->step = 1;
            break;
        } else {
            break;
        }
    case 16:
        if (w->side) {
            if (g_8C27CBA4[w->side].members == 1) {
                f_8C06154C(57, 1, 2);
            } else {
                f_8C06154C(49, 1, 2);
            }
        } else {
            if (g_8C27CBA4[w->side].members == 1) {
                f_8C06154C(55, 1, 2);
            } else {
                f_8C06154C(44, 1, 2);
            }
        }
        w->step = 17;
    case 17:
        break;
    case 32:
        if (w->side) {
            f_8C06154C(49, 1, 2);
            f_8C06154C(50, 1, 2);
            f_8C06154C(51, 1, 2);
            f_8C06154C(52, 1, 2);
        } else {
            f_8C06154C(44, 1, 2);
            f_8C06154C(45, 1, 2);
            f_8C06154C(46, 1, 2);
            f_8C06154C(47, 1, 2);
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
    long stocks;                /* 12: the power gauge's stocks */
    long ostocks;               /* 16: the other gauge's */
} HUDWORK;

void f_8C0A5D6C(long i, long j, unsigned char side);
void f_8C0A76E0(long side);

/* the frames around a side's gauges: the frame comes in, the power gauge flashes when a stock
 * is won, and the other gauge's frame changes with its stocks; with debug switch 2 the gauges
 * fill by themselves, with 4 the other is kept full */
void f_8C0A71BC(TASK *t)
{
    long t1[2][2] = {{58, 59}, {66, 67}};
    long t2[2][2] = {{60, 63}, {68, 71}};
    long t3[2][2] = {{61, 64}, {69, 72}};
    long t4[2][5] = {{62, 65}, {70, 73}};
    long side;
    HUDWORK *w;
    long flags;
    long u36;
    long u32;
    long u28;
    long u24;
    long n1;
    long n0;
    long o1;
    long o0;
    long u4;
    long u0;

    side = 0;
    flags = 0;
    u36 = 0;
    w = t->work;
    side = w->side;
    if (g_8C27CBA4[side].b10 == 1) {
        if (g_8C27CAA2 & 2) {
            if ((g_8C27CBA4[side].cnt[0] & 3) == 3) {
                g_8C27CBA4[side].gauge[0]++;
            }
            g_8C27CBA4[side].cnt[0]++;
        }
        if (g_8C27CAA2 & 4) {
            g_8C27CBA4[side].gauge[1] = 224;
        }
    }
    f_8C0A5D6C(0, 0, side);
    f_8C0A5D6C(1, 0, side);
    o0 = w->stocks;
    o1 = w->ostocks;
    n0 = g_8C27CBA4[side].gauge[0] / 112;
    n1 = g_8C27CBA4[side].gauge[1] / 112;
    if (w->stocks != n0) {
        w->stocks = n0;
        flags |= 1;
    }
    w->ostocks = n1;
    if (w->frame != 0 && w->frame != 1) {
        if (flags & 1) {
            w->power = 16;
        }
        if (g_8C35BF24 & 4) {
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
            f_8C0A76E0(side);
        }
    }
    switch (w->frame) {
    case 0:
        w->clip[0] = t1[side][0];
        f_8C06154C(w->clip[0], 1, 2);
        w->frame = 1;
        break;
    case 1:
        if (f_8C06175A(w->clip[0], 2)) {
            w->frame = 16;
        }
        break;
    case 16:
        w->clip[0] = t1[side][1];
        f_8C06154C(w->clip[0], 1, 2);
        w->frame = 17;
        break;
    case 17:
        break;
    }
    switch (w->power) {
    case 0:
        w->clip[1] = t2[side][0];
        f_8C06154C(w->clip[1], 1, 2);
        w->power = 1;
        break;
    case 1:
        break;
    case 16:
        w->clip[1] = t2[side][1];
        f_8C06154C(w->clip[1], 1, 2);
        w->power = 17;
        break;
    case 17:
        if (f_8C06175A(w->clip[1], 2)) {
            w->power = 0;
        }
        break;
    }
    switch (w->other) {
    case 0:
        f_8C0A76E0(side);
        w->other = 1;
        break;
    case 1:
        break;
    case 16:
        f_8C0A76E0(side);
        w->clip[2] = t3[side][0];
        f_8C06154C(w->clip[2], 1, 2);
        w->other = 17;
        break;
    case 17:
        break;
    case 32:
        f_8C0A76E0(side);
        w->clip[2] = t3[side][1];
        f_8C06154C(w->clip[2], 1, 2);
        w->other = 33;
        break;
    case 33:
        if (f_8C06175A(w->clip[2], 2)) {
            w->other = 16;
        }
        break;
    case 48:
        f_8C0A76E0(side);
        w->clip[3] = t4[side][0];
        f_8C06154C(w->clip[3], 1, 2);
        w->other = 49;
        break;
    case 49:
        break;
    case 64:
        f_8C0A76E0(side);
        w->clip[3] = t4[side][1];
        f_8C06154C(w->clip[3], 1, 2);
        w->other = 65;
        break;
    case 65:
        if (f_8C06175A(w->clip[3], 2)) {
            w->other = 48;
        }
        break;
    }
}

/* stops the other gauge's frame clips of a side */
void f_8C0A76E0(long side)
{
    if (side == 0) {
        f_8C061622(61, 2);
        f_8C061622(64, 2);
        f_8C061622(62, 2);
        f_8C061622(65, 2);
    } else {
        f_8C061622(69, 2);
        f_8C061622(72, 2);
        f_8C061622(70, 2);
        f_8C061622(73, 2);
    }
}

/* draws a side's life bars, one for each member, and its stun gauge */
void f_8C0A774C(TASK *t)
{
    long *w;
    long side;

    w = t->work;
    side = *w & 1;
    f_8C0A6398(side, 0);
    if (g_8C27CBA4[side].members >= 2) {
        f_8C0A6398(side, 1);
    }
    if (g_8C27CBA4[side].members >= 3) {
        f_8C0A6398(side, 2);
    }
    f_8C0A6CEC(side);
}

/* draws a side's power gauge, and the other when it is in play */
void f_8C0A77C0(TASK *t)
{
    long side;
    long *w;

    side = 0;
    w = t->work;
    side = *w & 1;
    f_8C0A6850(side);
    if (g_8C35BF24 & 4) {
        f_8C0A6A90(side);
    }
}

/* how hard a hit was, from its damage (negative): 0 to 3 */
long f_8C0A77F8(short dmg)
{
    long r;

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
long f_8C0A784E(unsigned long id, char lvl)
{
    char t1[2][5] = {{0, 2, 8, 16, 32}, {0, 3, 12, 24, 32}};
    char t2[3][2] = {{0, 0}, {-1, 1}, {-2, 0}};
    char k;
    long side;
    long mem;
    long n;
    long i;
    long r;

    k = lvl;
    side = (id & 12) >> 2;
    mem = (id & 48) >> 4;
    r = 0;
    if (lvl != 4) {
        n = g_8C27CBA4[side].hits;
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
    if (g_8C27CBA4[side].b1 == mem) {
        r = t1[1][k];
    } else {
        r = t1[0][k];
    }
    return r;
}

void *f_8C0A38CA(long side, long m);
#ifdef KOFXI_PORT                       /* without it the floats would go as doubles there */
void f_8C06DF92(void *batch, short n, short x, short y, float z, float sx, float sy,
                unsigned short u, unsigned short v, short w, short h, char a4, unsigned short a5,
                char a6, short tw, short th, long c0, long c1, long c2, long c3, short cx, short cy,
                short a76, short a80, short a84, short a88, long a92);
#else
void f_8C06DF92();                       /* no prototype: see docs/matching.md */
#endif
void f_8C0941BC(void *data, long count, short x, short y, float z);
void njSetTexture(void *tl);

/* the sprites a task collects in a frame, drawn at once by f_8C0941BC */
typedef struct {
    long count;
    void *ptr;
    char data[576];
} BATCH;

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
extern unsigned char g_8C27D394;        /* where it goes when no one hits (2: by the players) */
extern unsigned char g_8C27CB5D;        /* the players a human plays */
extern short g_8C27CB78[5];             /* the time: left, frames to the next second, frames a
                                         * second, the time before, frames gone */
extern unsigned short g_8C131E2C;       /* the time shown */
extern unsigned long g_8C35AB38[];

/* the timer: counts down the time (unless the board says it is infinite), plays its clips when
 * it changes, leans toward the side that hits, shakes with the hits, and blinks at ten seconds */
void f_8C0A7964(TASK *t)
{
    TIMEWORK *w;
    BATCH batch;
    long col;
    short u54;
    long u48;
    long i;
    long j;
    long u36;
    long u32;
    short s;
    char lvl;
    short x;
    short y;
    short ww;
    short hh;
    unsigned short d;
    long u12;
    long draw;
    HITGAUGE *f;
    short tgt;

    col = 0x80FCB212;
    u54 = 0;
    lvl = 0;
    w = t->work;
    batch.count = 0;
    batch.ptr = batch.data;
    if (!(g_8C35BF24 & 0x10000)) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 3; j++) {
                f = f_8C0A38CA(i, j);
                if (f) {
                    d = f->w1260;
                    if (d != 0) {
                        if (i) {
                            g_8C27D392 -= d;
                        } else {
                            g_8C27D392 += d;
                        }
                    }
                    if (g_8C27D392 <= -90) {
                        g_8C27D392 = -90;
                    }
                    if (g_8C27D392 >= 90) {
                        g_8C27D392 = 90;
                    }
                    if (lvl < f->w1262) {
                        lvl = f->w1262;
                    }
                    f->w1260 = 0;
                    f->w1262 = 0;
                    if (lvl) {
                        g_8C359FD6 = 0;
                        g_8C3599DD = lvl;
                    }
                }
            }
        }
    }
    if (g_8C359FD6 >= 0) {
        s = g_8C12BEA0[g_8C3599DD][g_8C359FD6];
        g_8C359FD6++;
    } else {
        s = 0;
    }
    if (s == 100) {
        g_8C359FD6 = -1;
        g_8C3599DD = 0;
        s = 0;
    }
    if (g_8C359FD6 == -1 && (g_8C35BF24 & 256)) {
        switch (g_8C27D394) {
        case 0:
            tgt = 90;
            break;
        case 1:
            tgt = -90;
            break;
        case 2:
            if ((g_8C27CB5D & 3) == 3) {
                tgt = 0;
            } else if ((g_8C27CB5D & 3) == 1) {
                tgt = -90;
            } else {
                tgt = 90;
            }
            break;
        case 3:
        default:
            break;
        }
        s = tgt - g_8C27D392;
        if (s >= 4) {
            s = 4;
        } else if (s <= -4) {
            s = -4;
        }
        g_8C27D392 += s;
        s = 0;
    } else if (g_8C359FD6 == -1 && (g_8C35BF24 & 0x10000)) {
        switch (g_8C27D394) {
        case 0:
            break;
        case 1:
            break;
        case 2:
            if ((g_8C27CB5D & 3) == 1) {
                tgt = -90;
            } else if ((g_8C27CB5D & 3) == 2) {
                tgt = 90;
            }
            break;
        case 3:
        default:
            break;
        }
    }
    w->angle = g_8C27D392 + s;
    g_8C27CB78[3] = g_8C27CB78[0];
    if (g_8C35BF24 & 4) {
        if (!(g_8C35BF24 & ~7)) {
            g_8C27CB78[4]++;
            if (!(g_8C35AB38[0] & 16)) {
                g_8C27CB78[1]--;
                if (g_8C27CB78[1] < 0) {
                    g_8C27CB78[1] = g_8C27CB78[2];
                    g_8C27CB78[0]--;
                    if (g_8C131E2C > 99) {
                        g_8C131E2C = 99;
                    }
                }
                if (g_8C27CB78[0] < 0) {
                    g_8C35BF24 |= 0x40000;
                    g_8C27CB78[0] = 0;
                }
            }
        }
    }
    g_8C131E2C = g_8C27CB78[0];
    if (g_8C27CB78[3] != g_8C27CB78[0]) {
        if (g_8C27CB78[0] <= 10) {
            w->step = 32;
        } else {
            w->step = 16;
        }
    }
    switch (w->step) {
    case 0:
        f_8C06154C(37, 1, 2);
        w->step = 1;
    case 1:
        if (f_8C06175A(37, 2)) {
            if (g_8C27CB78[0] <= 10) {
                w->step = 32;
            } else {
                w->step = 16;
            }
        }
        break;
    case 16:
        if (g_8C27CB78[0] % 10 == 9) {
            f_8C06154C(39, 1, 2);
        } else {
            f_8C06154C(41, 1, 2);
        }
        w->step = 17;
    case 17:
        break;
    case 32:
        if (g_8C27CB78[0] % 10 == 9) {
            f_8C06154C(40, 1, 2);
        } else {
            f_8C06154C(42, 1, 2);
        }
        w->step = 33;
    case 33:
        break;
    }
    if (g_8C27D392 > 0) {
        col = 0x80FF0000;
    }
    if (g_8C27D392 < 0) {
        col = 0x800000FF;
    }
    x = g_8C359ED0[0].x;
    y = g_8C359ED0[0].y;
    ww = g_8C359ED0[2].x - g_8C359ED0[0].x;
    hh = (g_8C359ED0[1].y - g_8C359ED0[0].y) / 2.0f;
    draw = 1;
    if (g_8C27CB78[0] <= 10) {
        if (!(g_8C35BF24 & 0x10100)) {
            if (w->blink & 4) {
                draw = 1;
            } else {
                draw = 0;
            }
            w->blink++;
        }
    }
    if (draw) {
        f_8C06DF92(&batch, 1, x, y, 0.0f, 1.0f, 1.0f, 0, 0, 128, 64, 0, 0, 0, 128, 128, -1, -1, -1,
                   -1, 64, 64, 0, 0, 0, w->angle, 8192);
        f_8C06DF92(&batch, 1, x, y + hh, 0.01f, 1.0f, 1.0f, 0, 64, 128, 64, 0, 0, 0, 128, 128, col,
                   col, col, col, 64, 0, 0, 0, 0, w->angle, 8192);
        f_8C06DF92(&batch, 3, x, y + hh, 0.01f, 1.0f, 1.0f, 0, 64, 128, 64, 0, 0, 0, 128, 128, -1,
                   -1, -1, -1, 64, 0, 0, 0, 0, w->angle, 0);
    }
    w->w22 += 4;
    if (w->w22 >= 0) {
        w->w22 = 0;
    }
    njSetTexture(&g_8C12B598);
    f_8C0941BC(batch.data, batch.count, 0, 0, g_8C359ED0[0].z);
}

extern unsigned short g_8C27CB64;       /* the stage being played */
void f_8C0A98F8(void);
void f_8C0CBEA0(long a);
void f_8C079A54(TASK *t);

/* the round's opening clip; when it has played the round starts */
void f_8C0A8090(TASK *t)
{
    long unused[2];
    HUDWORK *w;

    w = t->work;
    switch (w->frame) {
    case 0:
        f_8C06154C(0, 1, 2);
        w->frame = 1;
    case 1:
        if (f_8C06175A(0, 2)) {
            w->frame = 48;
        } else {
            break;
        }
    case 48:
        if (g_8C27CB64 == 258) {
            f_8C0A98F8();
        }
        g_8C35BF24 |= 4;
        f_8C0CBEA0(0);
        f_8C079A54(t);
        return;
    }
}

void f_8C0A8278(long side);
void f_8C0A82B8(long side);
void f_8C0A82F8(long side);
void f_8C0A8338(long side);
void f_8C0A836C(TASK *t);
void f_8C0A8390(TASK *t);
void f_8C0A83BC(TASK *t);
void f_8C0A83D6(TASK *t);
void f_8C0A8410(TASK *t);

/* plays the clips for what the side's flags announce */
void f_8C0A8138(TASK *t)
{
    HUDWORK *w;

    w = t->work;
    if (g_8C27CBA4[w->side].hits >= 2) {
    }
    if (g_8C27CBA4[w->side].flags & 32) {
        f_8C0A8278(w->side);
    }
    if (g_8C27CBA4[w->side].flags & 128) {
        f_8C0A82B8(w->side);
    }
    if (g_8C27CBA4[w->side].flags & 256) {
        f_8C0A82F8(w->side);
    }
    if (g_8C27CBA4[w->side].flags & 4) {
        f_8C0A8338(w->side);
    }
    if (g_8C27CBA4[w->side].flags & 16) {
        f_8C0A8390(t);
    }
    if (g_8C27CBA4[w->side].flags & 8) {
        f_8C0A836C(t);
    }
    if (g_8C27CBA4[w->side].flags & 1) {
        f_8C0A83BC(t);
    }
    if (g_8C27CBA4[w->side].flags & 2) {
        f_8C0A83D6(t);
    }
    if (g_8C27CBA4[w->side].flags & 64) {
        f_8C0A8410(t);
    }
}

void f_8C0A8278(long side)
{
    long unused;

    switch (side) {
    case 0:
        f_8C06154C(5, 1, 2);
        break;
    case 1:
        f_8C06154C(6, 1, 2);
        break;
    }
}

void f_8C0A82B8(long side)
{
    long unused;

    switch (side) {
    case 0:
        f_8C06154C(75, 1, 2);
        break;
    case 1:
        f_8C06154C(77, 1, 2);
        break;
    }
}

void f_8C0A82F8(long side)
{
    long unused;

    switch (side) {
    case 0:
        f_8C06154C(76, 1, 2);
        break;
    case 1:
        f_8C06154C(78, 1, 2);
        break;
    }
}

void f_8C0A8338(long side)
{
    long unused;

    if (side) {
        f_8C06154C(4, 1, 2);
    } else {
        f_8C06154C(3, 1, 2);
    }
}

void f_8C0A836C(TASK *t)
{
    long unused;

    f_8C061622(8, 2);
    f_8C06154C(7, 1, 2);
}

void f_8C0A8390(TASK *t)
{
    long unused;

    f_8C061622(7, 2);
    f_8C06154C(8, 1, 2);
}

void f_8C0A83BC(TASK *t)
{
    long unused;

    f_8C06154C(1, 1, 2);
}

void f_8C0A83D6(TASK *t)
{
    long unused;

    if (g_8C35BF24 & 0x10100) {
        return;
    }
    f_8C06154C(2, 1, 2);
}

void f_8C0A8410(TASK *t)
{
    long unused;

    f_8C06154C(74, 1, 2);
}

extern unsigned short g_8C2179C4;
extern unsigned long g_8C3651B0[];
void f_8C0A2038(void);
short f_8C0A3A60(unsigned char side);
long f_8C0617A4(long i, long slot);
void f_8C0611F8(long i, long on, long slot);
void f_8C0A87C0(TASK *t);

/* "Time over": its clip, then the "KO" task */
void f_8C0A8430(TASK *t)
{
    HUDWORK *w;
    HUDWORK *nw;
    TASK *nt;

    w = t->work;
    switch (w->frame) {
    case 0:
        f_8C06154C(14, 1, 2);
        w->frame = 1;
    case 1:
        if (f_8C06175A(14, 2)) {
            w->frame = 2;
        }
        break;
    case 2:
        nt = f_8C079918(f_8C0A87C0, "KO", 57, 3, 0);
        nw = nt->work;
        nw->frame = 0;
        g_8C35BF24 |= 8;
        f_8C079A54(t);
        return;
    }
}

/* the end of a round: the clip for how it was won, then the "KO" task */
void f_8C0A84D8(TASK *t)
{
    HUDWORK *w;
    HUDWORK *nw;
    TASK *nt;

    w = t->work;
    switch (w->frame) {
    case 0:
        switch (g_8C27D394) {
        case 0:
            switch (g_8C27CBA4[0].b43) {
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
            switch (g_8C27CBA4[1].b43) {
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
        g_8C2179C4 |= 32;
        g_8C27CBA4[0].w18 |= 2048;
        g_8C27CBA4[1].w18 |= 2048;
        g_8C3651B0[0] |= 1;
        f_8C0A2038();
        break;
    case 16:
        f_8C06154C(53, 1, 2);
        f_8C06154C(9, 1, 2);
        w->power = 9;
        w->frame = 96;
        break;
    case 32:
        f_8C06154C(53, 1, 2);
        f_8C06154C(11, 1, 2);
        w->power = 11;
        w->frame = 96;
        break;
    case 48:
        f_8C06154C(53, 1, 2);
        f_8C06154C(12, 1, 2);
        w->power = 12;
        w->frame = 96;
        break;
    case 64:
        f_8C06154C(53, 1, 2);
        f_8C06154C(13, 1, 2);
        w->power = 13;
        w->frame = 96;
        break;
    case 80:
        f_8C06154C(53, 1, 2);
        f_8C06154C(10, 1, 2);
        w->power = 10;
        w->frame = 96;
        break;
    case 96:
        if (f_8C06175A(w->power, 2)) {
            w->frame = 112;
            g_8C27CBA4[0].w18 |= 4096;
            g_8C27CBA4[1].w18 |= 4096;
            g_8C2179C4 &= 0xFFDF;
            g_8C3651B0[0] &= ~1;
        }
        break;
    case 112:
        if (g_8C35BF24 & 0x20000) {
            nt = f_8C079918(f_8C0A87C0, "KO", 57, 3, 0);
            nw = nt->work;
            nw->frame = 0;
            g_8C35BF24 |= 16;
            f_8C079A54(t);
            return;
        }
        break;
    }
}

/* "KO": the clip for who won (a perfect, or not) or a draw */
void f_8C0A87C0(TASK *t)
{
    HUDWORK *w;

    w = t->work;
    switch (w->frame) {
    case 0:
        switch (g_8C27D394) {
        case 0:
            if (g_8C27CBA4[0].b10 == 2) {
                w->frame = 48;
            } else if (f_8C0A3A60(0) == 336) {
                w->frame = 16;
            } else {
                w->frame = 17;
            }
            break;
        case 1:
            if (g_8C27CBA4[1].b10 == 2) {
                w->frame = 48;
            } else if (f_8C0A3A60(1) == 336) {
                w->frame = 32;
            } else {
                w->frame = 33;
            }
            break;
        case 2:
        case 3:
        default:
            w->frame = 64;
            break;
        }
        g_8C35BF24 |= 512;
        break;
    case 16:
        f_8C06154C(19, 1, 2);
        w->power = 19;
        w->frame = 80;
        break;
    case 17:
        f_8C06154C(16, 1, 2);
        w->power = 16;
        w->frame = 80;
        break;
    case 32:
        f_8C06154C(20, 1, 2);
        w->power = 20;
        w->frame = 80;
        break;
    case 33:
        f_8C06154C(17, 1, 2);
        w->power = 17;
        w->frame = 80;
        break;
    case 48:
        f_8C06154C(18, 1, 2);
        w->power = 18;
        w->frame = 80;
        break;
    case 64:
        f_8C06154C(15, 1, 2);
        w->power = 15;
        w->frame = 80;
        break;
    case 80:
        if (f_8C06175A(w->power, 2)) {
            w->frame = 96;
        }
        break;
    case 96:
        g_8C35BF24 |= 32;
        f_8C079A54(t);
        return;
    }
}

/* turns the clips 21 to 36 on while clip 7 or 8 plays, off otherwise */
void f_8C0A89CC(HUDWORK *w)
{
    if (f_8C0617A4(7, 2) || f_8C0617A4(8, 2)) {
        f_8C0611F8(21, 1, 2);
        f_8C0611F8(22, 1, 2);
        f_8C0611F8(23, 1, 2);
        f_8C0611F8(24, 1, 2);
        f_8C0611F8(25, 1, 2);
        f_8C0611F8(26, 1, 2);
        f_8C0611F8(27, 1, 2);
        f_8C0611F8(28, 1, 2);
        f_8C0611F8(29, 1, 2);
        f_8C0611F8(30, 1, 2);
        f_8C0611F8(31, 1, 2);
        f_8C0611F8(32, 1, 2);
        f_8C0611F8(33, 1, 2);
        f_8C0611F8(34, 1, 2);
        f_8C0611F8(35, 1, 2);
        f_8C0611F8(36, 1, 2);
    } else {
        f_8C0611F8(21, 0, 2);
        f_8C0611F8(22, 0, 2);
        f_8C0611F8(23, 0, 2);
        f_8C0611F8(24, 0, 2);
        f_8C0611F8(25, 0, 2);
        f_8C0611F8(26, 0, 2);
        f_8C0611F8(27, 0, 2);
        f_8C0611F8(28, 0, 2);
        f_8C0611F8(29, 0, 2);
        f_8C0611F8(30, 0, 2);
        f_8C0611F8(31, 0, 2);
        f_8C0611F8(32, 0, 2);
        f_8C0611F8(33, 0, 2);
        f_8C0611F8(34, 0, 2);
        f_8C0611F8(35, 0, 2);
        f_8C0611F8(36, 0, 2);
    }
}

void f_8C094958(long player);

/* the combo counter: the hits as they come, the combo's bonus when it ends, and its clips */
void f_8C0A8B88(TASK *t)
{
    HUDWORK *w;
    long side;
    long flags = 0;
    long i;
    PLAYER *p;
    long total;
    long per;
    struct {
        long base;              /* the bonus for a move of this kind */
        long more;              /* for each more of it */
        long add;
    } tbl[11] = {
        {300, 200, 0}, {600, 500, 0}, {0, 0, 0}, {1000, 600, 0}, {1000, 600, 0}, {2000, 800, 0},
        {4000, 800, 0}, {5000, 1000, 2}, {6000, 1500, 2}, {8000, 2000, 3}, {9000, 2500, 3},
    };

    w = t->work;
    side = w->side;
    p = &g_8C27CBA4[side];
    if (g_8C27CBA4[side].hits == 2 && g_8C27CBA4[side].last == 1) {
        if (g_8C27CBA4[side].hits > 99) {
            g_8C27CBA4[side].hits = 99;
        }
        g_8C27CBA4[side].shown = g_8C27CBA4[side].hits;
        w->frame = 0;
    } else if (g_8C27CBA4[side].hits >= 3 && g_8C27CBA4[side].hits != g_8C27CBA4[side].last) {
        if (g_8C27CBA4[side].hits > 99) {
            g_8C27CBA4[side].hits = 99;
        }
        g_8C27CBA4[side].shown = g_8C27CBA4[side].hits;
        if (w->frame != 0 && w->frame != 1) {
            w->frame = 16;
            flags = 1;
            if (g_8C27CBA4[side].hits / 10 % 10 != g_8C27CBA4[side].last / 10 % 10) {
                flags |= 2;
            }
        }
    } else if (g_8C27CBA4[side].hits == 0 && g_8C27CBA4[side].last >= 2) {
        g_8C27CBA4[side].shown = g_8C27CBA4[side].last;
        if (w->frame == 18) {
            w->frame = 32;
        }
    } else if (g_8C27CBA4[side].hits == 0 && w->frame == 18) {
        w->frame = 32;
    }
    if (g_8C27CBA4[side].hits == 0 && g_8C27CBA4[side].last >= 0) {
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
            f_8C0A5E94(side, total);
            p->bonus = total;
            f_8C094958(side);
        }
    }
    switch (w->frame) {
    case 0:
        if (side) {
            f_8C06154C(32, 1, 2);
            w->power = 32;
        } else {
            f_8C06154C(25, 1, 2);
            w->power = 25;
        }
        w->frame = 1;
    case 1:
        f_8C0A89CC(w);
        if (f_8C06175A(w->power, 2)) {
            w->frame = 16;
        }
        break;
    case 16:
        if (side) {
            f_8C06154C(36, 1, 2);
            f_8C06154C(31, 1, 2);
            if (flags & 2) {
                f_8C06154C(34, 1, 2);
            }
            w->power = 31;
        } else {
            f_8C06154C(35, 1, 2);
            f_8C06154C(24, 1, 2);
            if (flags & 2) {
                f_8C06154C(27, 1, 2);
            }
            w->power = 24;
        }
        w->frame = 17;
    case 17:
        f_8C0A89CC(w);
        if (f_8C06175A(w->power, 2)) {
            w->frame = 18;
        }
        break;
    case 18:
        f_8C0A89CC(w);
        break;
    case 32:
        if (side) {
            f_8C06154C(33, 1, 2);
            w->power = 33;
        } else {
            f_8C06154C(26, 1, 2);
            w->power = 26;
        }
        w->frame = 33;
    case 33:
        f_8C0A89CC(w);
        if (f_8C06175A(w->power, 2)) {
            w->frame = 48;
        }
        break;
    case 48:
        if (g_8C27CBA4[side].shown >= 30) {
            if (side) {
                f_8C06154C(29, 1, 2);
                w->power = 29;
            } else {
                f_8C06154C(22, 1, 2);
                w->power = 22;
            }
        } else if (g_8C27CBA4[side].shown >= 20) {
            if (side) {
                f_8C06154C(28, 1, 2);
                w->power = 28;
            } else {
                f_8C06154C(21, 1, 2);
                w->power = 21;
            }
        } else if (g_8C27CBA4[side].shown >= 10) {
            if (side) {
                f_8C06154C(30, 1, 2);
                w->power = 30;
            } else {
                f_8C06154C(23, 1, 2);
                w->power = 23;
            }
        }
        w->frame = 49;
    case 49:
        f_8C0A89CC(w);
        if (f_8C06175A(w->power, 2)) {
            w->frame = 64;
        }
        break;
    case 64:
        break;
    case 80:
        break;
    }
    g_8C27CBA4[side].last = g_8C27CBA4[side].hits;
}

typedef struct {
    short u, v, w, h;
} SPRRECT;
extern SPRRECT g_8C12EDCC[];            /* the font's characters (from 28) and the labels */
extern char g_8C35BE94[];               /* the font's texture */
void f_8C0DF798(SPRRECT *s, void *tex, float x, float y, long a, long b, float c, float d,
                long e, long f);
int sprintf(char *s, const char *fmt, ...);

/* a side's rounds won in a row, with two humans; its score and the rounds against the machine */
void f_8C0A9318(TASK *t)
{
    long *w;
    PLAYER *p;
    long side;
    char buf[32];
    long i;

    w = t->work;
    side = *w;
    p = &g_8C27CBA4[side];
    if (g_8C35BF24 & 4) {
        if (p->b10 == 1) {
            if ((g_8C27CB5D & 3) == 3) {
                switch (side) {
                case 0:
                    if (p->wins) {
                        f_8C0DF798(&g_8C12EDCC[12], g_8C35BE94, 64.0f, -5.0f, 0, 1,
                                   15.5f, 512.0f, -1, 0);
                        sprintf(buf, "%02d", p->wins);
                        for (i = 0; i < 2; i++) {
                            f_8C0DF798(&g_8C12EDCC[buf[i] - 28], g_8C35BE94, i * 14 + 120,
                                       -5.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                        }
                    } else {
                        f_8C0DF798(&g_8C12EDCC[11], g_8C35BE94, 64.0f, -5.0f, 0, 1,
                                   15.5f, 512.0f, -1, 0);
                    }
                    break;
                case 1:
                    if (p->wins) {
                        f_8C0DF798(&g_8C12EDCC[12], g_8C35BE94, 496.0f, -5.0f, 0, 1,
                                   15.5f, 512.0f, -1, 0);
                        sprintf(buf, "%02d", p->wins);
                        for (i = 0; i < 2; i++) {
                            f_8C0DF798(&g_8C12EDCC[buf[i] - 28], g_8C35BE94, i * 14 + 552,
                                       -5.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                        }
                    } else {
                        f_8C0DF798(&g_8C12EDCC[11], g_8C35BE94, 488.0f, -5.0f, 0, 1,
                                   15.5f, 512.0f, -1, 0);
                    }
                    break;
                }
            } else {
                switch (side) {
                case 0:
                    if (p->wins) {
                        f_8C0DF798(&g_8C12EDCC[12], g_8C35BE94, 64.0f, -3.0f, 0, 1,
                                   15.5f, 512.0f, -1, 0);
                        sprintf(buf, "%02d", p->wins);
                        for (i = 0; i < 2; i++) {
                            f_8C0DF798(&g_8C12EDCC[buf[i] - 28], g_8C35BE94, i * 14 + 120,
                                       -3.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                        }
                    }
                    f_8C0DF798(&g_8C12EDCC[14], g_8C35BE94, 64.0f, 13.0f, 0, 1,
                               15.5f, 512.0f, -1, 0);
                    sprintf(buf, "%08d", p->score);
                    for (i = 0; i < 8; i++) {
                        f_8C0DF798(&g_8C12EDCC[buf[i] - 28], g_8C35BE94, i * 14 + 112, 13.0f, 0, 1,
                                   15.5f, 512.0f, -1, 0);
                    }
                    break;
                case 1:
                    if (p->wins) {
                        f_8C0DF798(&g_8C12EDCC[12], g_8C35BE94, 496.0f, -3.0f, 0, 1,
                                   15.5f, 512.0f, -1, 0);
                        sprintf(buf, "%02d", p->wins);
                        for (i = 0; i < 2; i++) {
                            f_8C0DF798(&g_8C12EDCC[buf[i] - 28], g_8C35BE94, i * 14 + 552,
                                       -3.0f, 0, 1, 15.5f, 512.0f, -1, 0);
                        }
                    }
                    f_8C0DF798(&g_8C12EDCC[14], g_8C35BE94, 420.0f, 13.0f, 0, 1,
                               15.5f, 512.0f, -1, 0);
                    sprintf(buf, "%08d", p->score);
                    for (i = 0; i < 8; i++) {
                        f_8C0DF798(&g_8C12EDCC[buf[i] - 28], g_8C35BE94, i * 14 + 472, 13.0f, 0, 1,
                                   15.5f, 512.0f, -1, 0);
                    }
                    break;
                }
            }
        }
    }
}

/* clip 79 */
void f_8C0A98F8(void)
{
    f_8C06154C(79, 1, 2);
}

NJS_TEXLIST g_8C12B598 = { g_8C359F04, 4 };
short g_8C12B5A0[8] = { 1024, 1024, 128, 128, 128, 128, 128, 128 };   /* the movie's sizes */
CLIPDEF g_8C12B5B0[PORT_ONLY(14 +) 162] = {
    {0, 0, 0, 360, 0, 72, 72},
    {0, 0, 0, 264, 224, 32, 32},
    {0, 0, 0, 0, 0, 248, 96},
    {0, 0, 0, 0, 104, 248, 96},
    {0, 0, 0, 304, 0, 48, 96},
    {0, 0, 0, 248, 0, 48, 96},
    {0, 0, 0, 0, 208, 168, 48},
    {0, 0, 0, 216, 208, 40, 48},
    {0, 0, 0, 168, 208, 40, 48},
    {0, 0, 0, 304, 144, 32, 32},
    {0, 0, 0, 304, 104, 32, 32},
    {0, 0, 0, 304, 176, 8, 8},
    {0, 0, 0, 280, 208, 8, 8},
    {0, 0, 0, 264, 208, 8, 8},
    {0, 0, 1, 0, 0, 128, 128},
    {0, 0, 2, 0, 0, 128, 128},
    {0, 0, 0, 280, 208, 8, 8},
    {0, 0, 0, 264, 208, 8, 8},
    {0, 0, 0, 280, 208, 8, 8},
    {0, 0, 0, 264, 208, 8, 8},
    {0, 0, 0, 320, 176, 8, 8},
    {0, 0, 0, 440, 0, 24, 40},
    {0, 0, 0, 464, 0, 24, 40},
    {0, 0, 0, 488, 0, 24, 40},
    {0, 0, 0, 512, 0, 24, 40},
    {0, 0, 0, 536, 0, 24, 40},
    {0, 0, 0, 560, 0, 24, 40},
    {0, 0, 0, 584, 0, 24, 40},
    {0, 0, 0, 608, 0, 24, 40},
    {0, 0, 0, 632, 0, 24, 40},
    {0, 0, 0, 656, 0, 24, 40},
    {0, 0, 0, 440, 48, 24, 24},
    {0, 0, 0, 464, 48, 24, 24},
    {0, 0, 0, 488, 48, 24, 24},
    {0, 0, 0, 512, 48, 24, 24},
    {0, 0, 0, 536, 48, 24, 24},
    {0, 0, 0, 560, 48, 24, 24},
    {0, 0, 0, 0, 264, 56, 64},
    {0, 0, 0, 56, 264, 56, 64},
    {0, 0, 0, 112, 264, 56, 64},
    {0, 0, 0, 168, 264, 56, 64},
    {0, 0, 0, 224, 264, 56, 64},
    {0, 0, 0, 280, 264, 56, 64},
    {0, 0, 0, 336, 264, 56, 64},
    {0, 0, 0, 392, 264, 56, 64},
    {0, 0, 0, 448, 264, 56, 64},
    {0, 0, 0, 504, 264, 56, 64},
    {0, 0, 0, 336, 120, 248, 72},
    {0, 0, 0, 360, 80, 216, 40},
    {0, 0, 0, 296, 584, 216, 152},
    {0, 0, 0, 512, 584, 144, 144},
    {0, 0, 0, 0, 616, 144, 128},
    {0, 0, 0, 144, 616, 152, 128},
    {0, 0, 0, 296, 192, 120, 48},
    {0, 0, 0, 424, 192, 144, 48},
    {0, 0, 0, 304, 240, 120, 24},
    {0, 0, 0, 688, 0, 120, 32},
    {0, 0, 0, 816, 0, 128, 32},
    {0, 0, 0, 560, 304, 144, 32},
    {0, 0, 0, 584, 40, 160, 120},
    {0, 0, 0, 744, 40, 160, 120},
    {0, 0, 0, 904, 40, 120, 32},
    {0, 0, 0, 904, 72, 120, 32},
    {0, 0, 0, 912, 104, 104, 32},
    {0, 0, 0, 584, 160, 232, 48},
    {0, 0, 0, 896, 160, 72, 48},
    {0, 0, 0, 816, 160, 80, 48},
    {0, 0, 0, 576, 208, 144, 48},
    {0, 0, 0, 728, 208, 152, 48},
    {0, 0, 0, 560, 256, 240, 48},
    {0, 0, 0, 888, 208, 120, 32},
    {0, 0, 0, 800, 256, 160, 40},
    {0, 0, 0, 704, 304, 144, 32},
    {0, 0, 0, 656, 584, 280, 64},
    {0, 0, 0, 0, 808, 640, 160},
    {0, 0, 0, 352, 744, 344, 64},
    {0, 0, 0, 656, 648, 200, 48},
    {0, 0, 0, 0, 744, 120, 32},
    {0, 0, 0, 120, 744, 120, 32},
    {0, 0, 0, 696, 696, 328, 136},
    {0, 0, 0, 0, 336, 72, 72},
    {0, 0, 0, 72, 336, 72, 72},
    {0, 0, 0, 144, 336, 72, 72},
    {0, 0, 0, 216, 336, 72, 72},
    {0, 0, 0, 288, 336, 72, 72},
    {0, 0, 0, 360, 336, 72, 72},
    {0, 0, 0, 432, 336, 72, 72},
    {0, 0, 0, 504, 336, 72, 72},
    {0, 0, 0, 576, 336, 72, 72},
    {0, 0, 0, 648, 336, 72, 72},
    {0, 0, 0, 720, 336, 72, 72},
    {0, 0, 0, 792, 336, 72, 72},
    {0, 0, 0, 864, 336, 72, 72},
    {0, 0, 0, 936, 336, 72, 72},
    {0, 0, 0, 0, 408, 72, 72},
    {0, 0, 0, 72, 408, 72, 72},
    {0, 0, 0, 144, 408, 72, 72},
    {0, 0, 0, 216, 408, 72, 72},
    {0, 0, 0, 288, 408, 72, 72},
    {0, 0, 0, 360, 408, 72, 72},
    {0, 0, 0, 432, 408, 72, 72},
    {0, 0, 0, 504, 408, 72, 72},
    {0, 0, 0, 576, 408, 72, 72},
    {0, 0, 0, 648, 408, 72, 72},
    {0, 0, 0, 720, 408, 72, 72},
    {0, 0, 0, 792, 408, 72, 72},
    {0, 0, 0, 864, 408, 72, 72},
    {0, 0, 0, 936, 408, 72, 72},
    {0, 0, 0, 0, 480, 72, 72},
    {0, 0, 0, 72, 480, 72, 72},
    {0, 0, 0, 144, 480, 72, 72},
    {0, 0, 0, 216, 480, 72, 72},
    {0, 0, 0, 288, 480, 72, 72},
    {0, 0, 0, 360, 480, 72, 72},
    {0, 0, 0, 432, 480, 72, 72},
    {0, 0, 0, 504, 480, 72, 72},
    {0, 0, 0, 576, 480, 72, 72},
    {0, 0, 0, 648, 480, 72, 72},
    {0, 0, 0, 720, 480, 72, 72},
    {0, 0, 0, 792, 480, 72, 72},
    {0, 0, 0, 864, 480, 72, 72},
    {0, 0, 0, 0, 552, 32, 32},
    {0, 0, 0, 32, 552, 32, 32},
    {0, 0, 0, 64, 552, 32, 32},
    {0, 0, 0, 96, 552, 32, 32},
    {0, 0, 0, 128, 552, 32, 32},
    {0, 0, 0, 160, 552, 32, 32},
    {0, 0, 0, 192, 552, 32, 32},
    {0, 0, 0, 224, 552, 32, 32},
    {0, 0, 0, 256, 552, 32, 32},
    {0, 0, 0, 288, 552, 32, 32},
    {0, 0, 0, 320, 552, 32, 32},
    {0, 0, 0, 352, 552, 32, 32},
    {0, 0, 0, 384, 552, 32, 32},
    {0, 0, 0, 416, 552, 32, 32},
    {0, 0, 0, 448, 552, 32, 32},
    {0, 0, 0, 480, 552, 32, 32},
    {0, 0, 0, 512, 552, 32, 32},
    {0, 0, 0, 544, 552, 32, 32},
    {0, 0, 0, 576, 552, 32, 32},
    {0, 0, 0, 608, 552, 32, 32},
    {0, 0, 0, 640, 552, 32, 32},
    {0, 0, 0, 672, 552, 32, 32},
    {0, 0, 0, 704, 552, 32, 32},
    {0, 0, 0, 736, 552, 32, 32},
    {0, 0, 0, 768, 552, 32, 32},
    {0, 0, 0, 800, 552, 32, 32},
    {0, 0, 0, 832, 552, 32, 32},
    {0, 0, 0, 864, 552, 32, 32},
    {0, 0, 0, 896, 552, 32, 32},
    {0, 0, 0, 928, 552, 32, 32},
    {0, 0, 0, 960, 552, 32, 32},
    {0, 0, 0, 992, 552, 32, 32},
    {0, 0, 0, 0, 584, 32, 32},
    {0, 0, 0, 32, 584, 32, 32},
    {0, 0, 0, 64, 584, 32, 32},
    {0, 0, 0, 96, 584, 32, 32},
    {0, 0, 0, 128, 584, 32, 32},
    {0, 0, 0, 160, 584, 32, 32},
    {0, 0, 0, 192, 584, 32, 32},
    {0, 0, 0, 224, 584, 32, 32},
    {0, 0, 0, 256, 584, 32, 32},
#ifdef KOFXI_PORT                       /* 162: the PS2 version's seven, large and small */
    {0, 0, 0, 696, 832, 72, 72},
    {0, 0, 0, 768, 832, 72, 72},
    {0, 0, 0, 840, 832, 72, 72},
    {0, 0, 0, 696, 904, 72, 72},
    {0, 0, 0, 768, 904, 72, 72},
    {0, 0, 0, 840, 904, 72, 72},
    {0, 0, 0, 912, 904, 72, 72},
    {0, 0, 0, 696, 991, 32, 32},
    {0, 0, 0, 728, 991, 32, 32},
    {0, 0, 0, 760, 991, 32, 32},
    {0, 0, 0, 792, 991, 32, 32},
    {0, 0, 0, 824, 991, 32, 32},
    {0, 0, 0, 856, 991, 32, 32},
    {0, 0, 0, 888, 991, 32, 32},
#endif
};
char *g_8C12BE8C[4] = { "ex_000.lz", "ex_001.lz", "ex_002.lz", "ex_003.lz" };
char *g_8C12BE9C[1] = { "Ex_Movie.Mdp" };
short g_8C12BEA0[5][9] = {
    {2, -2, 1, -1, 100, 0, 0, 0, 0},
    {2, -2, 1, -1, 100, 0, 0, 0, 0},
    {12, -6, 4, -4, 2, -2, 100, 0, 0},
    {24, -12, 12, -12, 6, -6, 2, -2, 100},
    {48, -24, 24, -24, 12, -12, 4, -4, 100},
};
unsigned long g_8C12BEFC[7] = { 0x00000000, 0x000000FF, 0x0000FF00, 0x00FFFF00,
                                 0x00FF7F00, 0x00FF0000, 0x00FFFFFF };
unsigned long g_8C12BF18[6] = { 0x00000000, 0x00FFFF00, 0x000000FF,
                                 0x00FF0000, 0x00FFFFFF, 0x00FFFFFF };
unsigned long g_8C12BF30[4] = { 0x00000000, 0xFFFF0000, 0xFFFFFFFF, 0x00000000 };   /* not used */
