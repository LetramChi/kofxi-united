/* stmove.c - the stage objects' movement: the movement commands of their scripts, and moving
 * them by their speeds each frame.
 * From kofxi-atomiswave's src/game/stmove.c, the same game on another board. */
#include "game/kofxi.h"

typedef struct {
    int unk[4];
    void *work;
} TASK;

/* a textured vertex (Ninja's NJS_TEXTURE_VTX, 28 bytes) */
typedef struct {
    float x;
    float y;
    float z;
    float u;
    float v;
    unsigned int col;
    unsigned int ocol;
} VTX;

/* where something of the stage sits, and how deep */
typedef struct {
    short x;
    short y;
    float z;
} POS;

/* what a piece of the stage draws */
typedef struct {
    int l0;
    void *p4;                   /* 4 */
    VTX vtx[4];                 /* 8 */
    int l120;                  /* 120 */
    int l124;                  /* 124 */
    short w128;                 /* 128: the texture */
    unsigned short w130;        /* 130: w */
    unsigned short w132;        /* 132: h */
    short w134;                 /* 134 */
    short w136;                 /* 136 */
    unsigned char b138;         /* 138 */
    unsigned char b139;         /* 139: a colour quad */
} QUAD;

/* a turn and its speeds (motion.c's TURN) */
typedef struct {
    float f0;                   /* 0 */
    float f4;                   /* 4 */
    int l8;                    /* 8: speed */
    int l12;                   /* 12 */
    int l16;                   /* 16: acceleration */
    int l20;                   /* 20 */
} TURN;

/* a colour and its fades (motion.c's COLOR) */
typedef struct {
    unsigned char b0;           /* 0 */
    unsigned char b1;           /* 1: the mode */
    unsigned char b2;           /* 2 */
    unsigned char b3;           /* 3 */
    unsigned char b4;           /* 4: the level now */
    unsigned char b5;           /* 5 */
    short w6;                   /* 6 */
    short w8;                   /* 8 */
    short w10;                  /* 10 */
    short w12;                  /* 12 */
    short w14;                  /* 14 */
} COLOR;

/* a part of an object (40 bytes) */
typedef struct {
    unsigned char b0;           /* 0: in use */
    char pad1[1];
    short w2;                   /* 2 */
    int l4;                    /* 4 */
    unsigned short w8;          /* 8: where its texture is cut */
    char pad10[2];
    short w12;                  /* 12 */
    short w14;                  /* 14: x */
    short w16;                  /* 16: y */
    unsigned char b18;          /* 18 */
    unsigned char b19;          /* 19 */
    unsigned char b20;          /* 20: flips */
    unsigned char b21;          /* 21: how it blends */
    COLOR c22;                  /* 22 */
    char pad38[2];
} SMOT;

/* an object's script state (24 bytes, at 292) */
typedef struct {
    unsigned char *pc;          /* 0: the next frame */
    unsigned char *base;        /* 4: where a loop goes back to */
    unsigned short flags;       /* 8 */
    unsigned short no;          /* 10: the script */
    unsigned short w12;         /* 12: this frame's flags */
    unsigned short w14;         /* 14: which commands follow */
    unsigned char b16[2];       /* 16: frames, loops so far */
    unsigned char b18;          /* 18: frames so far */
    unsigned char b19;          /* 19: how long this frame lasts */
    unsigned char b20;          /* 20 */
    char pad21[3];
} SCR;

/* an object of the stage (712 bytes) */
typedef struct {
    POS pt;                     /* 0: where, how deep */
    int l8;                    /* 8: x, moved by */
    int l12;                   /* 12: y */
    int l16;                   /* 16: speed x */
    int l20;                   /* 20: speed y */
    int l24;                   /* 24: acceleration x */
    int l28;                   /* 28: acceleration y */
    unsigned char b32;          /* 32: x set by the script */
    unsigned char b33;          /* 33: y */
    char pad34[2];
    int l36;                   /* 36 */
    int l40;                   /* 40 */
    int l44;                   /* 44 */
    int l48;                   /* 48 */
    int l52;                   /* 52 */
    int l56;                   /* 56: x, the fraction */
    int l60;                   /* 60: y, the fraction */
    short w64;                  /* 64: how far it may go, x */
    short w66;                  /* 66: y */
    int l68;                   /* 68 */
    int l72;                   /* 72 */
    TURN t76;                   /* 76: its scale, and how it changes */
    char unk100[12];
    int l112;                  /* 112 */
    int l116;                  /* 116 */
    unsigned char b120;         /* 120 */
    unsigned char b121;         /* 121: the layer */
    char unk122[2];
    float f124;                 /* 124 */
    float f128;                 /* 128 */
    unsigned short w132;        /* 132: the motion */
    short w134;                 /* 134 */
    unsigned short w136;        /* 136 */
    char unk138[2];
    QUAD q;                     /* 140 */
    char unk280[12];
    SCR scr;                    /* 292: its script */
    SMOT m316[6];               /* 316: its parts */
    int l556;                  /* 556 */
    int l560;                  /* 560 */
    void *p564;                 /* 564: its event script */
    void *p568;                 /* 568: where the script began */
    short w572[2];              /* 572: frames run, ... */
    char unk576[2];
    short w578;                 /* 578 */
    short w580;                 /* 580 */
    short w582;                 /* 582 */
    short w584;                 /* 584 */
    char unk586[2];
    int l588;                  /* 588 */
    short w592;                 /* 592 */
    short w594;                 /* 594 */
    short w596;                 /* 596 */
    short w598;                 /* 598 */
    char unk600[18];
    short w618;                 /* 618 */
    short w620;                 /* 620 */
    short w622;                 /* 622 */
    short w624;                 /* 624 */
    short w626;                 /* 626 */
    unsigned char b628;         /* 628 */
    char unk629[71];
    unsigned char b700;         /* 700 */
    char unk701[3];
    unsigned int l704;         /* 704 */
    unsigned char b708;         /* 708 */
    char unk709[3];
} SOBJ;

/* the stage's flags (stage.c) */
typedef struct {
    unsigned short flags;
    short dx;
    short dy;
    unsigned char b6;
    unsigned char b7;
    unsigned char b8;
    unsigned char b9;
    unsigned char b10;
    char pad11[1];
    short w12;
    short w14;
} STAGEFLAGS;
extern STAGEFLAGS D_0092F348;

/* what this file reads of a fighter */
typedef struct {
    char unk0[1016];
    int l1016;                 /* 1016 */
    int l1020;                 /* 1020 */
    char unk1024[56];
    unsigned char b1080;        /* 1080 */
} FIGHTER;

extern unsigned char *D_0092EF88;   /* the stage's data */
extern int D_01DC0388;
extern int (*D_00361D60[])(short *p, COLOR *c, unsigned char n);
extern int (*D_00361DD0[])(short *p, void *c, unsigned char n);
extern int (*D_00361DE0[])(short *p, TURN *t, unsigned char n);
void func_0014E3F0(unsigned int v, SOBJ *o);
int func_00161010(int a, int b);
extern int (*D_00361DA0_2[12])(short *p, SOBJ *o, unsigned char n);
extern unsigned short *D_0092EF78;  /* the stage's event scripts */
extern int (*D_003D1720[])(unsigned short *p, SOBJ *o, TASK *t);
unsigned short func_00153420(short n);
void func_001A0560();
void func_00155CA0(TASK *t);
void func_0032A7C0(SOBJ *o);
TASK *func_00155B50(void (*func)(TASK *t), const char *name, int prio, int size, TASK *parent);
void func_00321C20(SOBJ *w);
void func_0032A010(SCR *s);
void func_0032A750(SOBJ *o);
void func_001521D0(SMOT *m);
void func_00152810(QUAD *q);
void func_0032A880(TASK *t);
int func_0032A0A0(SCR *s);
int func_0032A110(SOBJ *o);
int func_0032A250(SOBJ *o);

/* stop */
int func_00321650(short *p, SOBJ *w, unsigned char n)
{
    switch (n) {
    case 1:
        w->l8 = 0;
        w->l16 = 0;
        w->l24 = 0;
        w->l48 = 0;
        w->l36 = 0;
        w->b32 = 1;
        break;
    case 2:
        w->l12 = 0;
        w->l20 = 0;
        w->l28 = 0;
        w->l52 = 0;
        w->l40 = 0;
        w->b33 = 1;
        break;
    }
    return 0;
}

/* move by so much */
int func_003216B0(short *p, SOBJ *w, unsigned char n)
{
    short v;

    v = *p;
    switch (n) {
    case 1:
        w->l8 = v;
        w->l16 = 0;
        w->l24 = 0;
        w->l48 = 0;
        w->l36 = 0;
        w->b32 = 1;
        break;
    case 2:
        w->l12 = v;
        w->l20 = 0;
        w->l28 = 0;
        w->l52 = 0;
        w->l40 = 0;
        w->b33 = 1;
        break;
    }
    return 2;
}

/* move at a speed */
int func_00321730(short *p, SOBJ *w, unsigned char n)
{
    int v;

    v = *p;
    switch (n) {
    case 1:
        w->l8 = 0;
        w->l16 = v << 8;
        w->l24 = 0;
        w->l48 = 0;
        w->l36 = 0;
        w->b32 = 1;
        break;
    case 2:
        w->l12 = 0;
        w->l20 = v << 8;
        w->l28 = 0;
        w->l52 = 0;
        w->l40 = 0;
        w->b33 = 1;
        break;
    }
    return 2;
}

/* move at a speed, with an acceleration */
int func_003217A0(short *p, SOBJ *w, unsigned char n)
{
    int v;
    int a;

    v = *p++;
    a = *p;
    switch (n) {
    case 1:
        w->l8 = 0;
        w->l16 = v << 8;
        w->l24 = a << 4;
        w->l48 = 0;
        w->l36 = 0;
        w->b32 = 1;
        break;
    case 2:
        w->l12 = 0;
        w->l20 = v << 8;
        w->l28 = a << 4;
        w->l52 = 0;
        w->l40 = 0;
        w->b33 = 1;
        break;
    }
    return 4;
}

/* an acceleration */
int func_00321820(short *p, SOBJ *w, unsigned char n)
{
    int a;

    a = *p;
    switch (n) {
    case 1:
        w->l8 = 0;
        w->l24 = a << 4;
        w->l48 = 0;
        w->l36 = 0;
        w->b32 = 1;
        break;
    case 2:
        w->l12 = 0;
        w->l28 = a << 4;
        w->l48 = 0;
        w->l40 = 0;
        w->b33 = 1;
        break;
    }
    return 2;
}

/* move at a speed, slowing by a factor */
int func_00321890(short *p, SOBJ *w, unsigned char n)
{
    int v;

    v = *p++;
    switch (n) {
    case 1:
        w->l8 = 0;
        w->l16 = v << 8;
        w->l24 = 0;
        w->l48 = 0;
        w->l36 = (unsigned short)*p << 1;
        w->b32 = 2;
        w->l16 = func_00161010(w->l16, w->l36);
        break;
    case 2:
        w->l12 = 0;
        w->l20 = v << 8;
        w->l28 = 0;
        w->l52 = 0;
        w->l40 = (unsigned short)*p << 1;
        w->b33 = 2;
        w->l20 = func_00161010(w->l20, w->l40);
        break;
    }
    return 4;
}

int func_00321940(short *p, SOBJ *w, unsigned char n)
{
    short v;

    v = *p++;
    switch (n) {
    case 1:
        w->l8 = 0;
        w->l16 = 0;
        w->l24 = 0;
        w->l48 = v;
        w->l36 = 0;
        w->b32 = 4;
        break;
    case 2:
        w->l12 = 0;
        w->l20 = 0;
        w->l28 = 0;
        w->l52 = v;
        w->l40 = 0;
        w->b33 = 4;
        break;
    }
    return 2;
}

int func_003219C0(short *p, SOBJ *w, unsigned char n)
{
    short v;

    v = *p++;
    switch (n) {
    case 1:
        w->l8 = 0;
        w->l16 = 0;
        w->l24 = 0;
        w->l48 = v;
        w->l36 = 0;
        w->b32 = 8;
        break;
    case 2:
        w->l12 = 0;
        w->l20 = 0;
        w->l28 = 0;
        w->l52 = v;
        w->l40 = 0;
        w->b33 = 8;
        break;
    }
    return 2;
}

int func_00321A40(short *p, SOBJ *w, unsigned char n)
{
    short v;

    v = *p++;
    switch (n) {
    case 1:
        w->l8 = v >> 8;
        w->l16 = 0;
        w->l24 = 0;
        w->l48 = 0;
        w->l36 = 0;
        w->b32 = 1;
        break;
    case 2:
        w->l12 = v >> 8;
        w->l20 = 0;
        w->l28 = 0;
        w->l52 = 0;
        w->l40 = 0;
        w->b33 = 1;
        break;
    }
    return 2;
}

int func_00321AC0(short *p, SOBJ *w, unsigned char n)
{
    int v;
    int d;

    v = *p++;
    d = *p;
    switch (n) {
    case 1:
        w->l8 = 0;
        w->l16 = v << 8;
        w->l24 = 0;
        w->l48 = 0;
        w->l36 = 0;
        w->b32 = 16;
        w->w64 = d >> 8;
        w->l68 = 0;
        break;
    case 2:
        w->l12 = 0;
        w->l20 = v << 8;
        w->l28 = 0;
        w->l52 = 0;
        w->l40 = 0;
        w->b33 = 16;
        w->w66 = d >> 8;
        w->l72 = 0;
        break;
    }
    return 4;
}

int func_00321B50(short *p, SOBJ *w, unsigned char n)
{
    short v;
    short a;
    short d;

    v = *p++;
    a = *p++;
    d = *p;
    switch (n) {
    case 1:
        w->l8 = 0;
        w->l16 = v << 8;
        w->l24 = a << 4;
        w->l48 = 0;
        w->l36 = 0;
        w->b32 = 16;
        w->w64 = d >> 8;
        w->l68 = 0;
        break;
    case 2:
        w->l12 = 0;
        w->l20 = v << 8;
        w->l28 = a << 4;
        w->l52 = 0;
        w->l40 = 0;
        w->b33 = 16;
        w->w66 = d >> 8;
        w->l72 = 0;
        break;
    }
    return 6;
}

/* clear an object's movement */
void func_00321C20(SOBJ *w)
{
    w->pt.x = 0;
    w->pt.y = 0;
    w->l8 = 0;
    w->l12 = 0;
    w->l16 = 0;
    w->l20 = 0;
    w->l24 = 0;
    w->l28 = 0;
    w->l48 = 0;
    w->l52 = 0;
    w->l36 = 0;
    w->l40 = 0;
    w->b32 = 0;
    w->b33 = 0;
    w->w64 = 0;
    w->w66 = 0;
    w->l68 = 0;
    w->l72 = 0;
    w->l56 = 0;
    w->l60 = 0;
}

/* move an object by its speeds */
void func_00321C80(SOBJ *w, SCR *s, unsigned char f)
{
    int pos;
    unsigned char d;

    d = f & 3;
    d ^= f >> 6 & 3;
    if (!(s->flags & 9216)) {
        if (d & 2) {
            w->pt.x += w->l8 * 2;
        } else {
            w->pt.x -= w->l8 * 2;
        }
        w->l8 = 0;
        pos = w->pt.x << 16;
        pos += w->l56;
        if (d & 2) {
            pos += w->l16 * 2;
        } else {
            pos -= w->l16 * 2;
        }
        if (w->b32 & 2) {
            w->l16 = func_00161010(w->l16, w->l36);
        } else if (w->b32 & 1) {
            w->l16 += w->l24;
        }
        w->l56 = pos % 65536;
        w->pt.x = pos / 65536;
        if (d & 1) {
            w->pt.y += w->l12 * 2;
        } else {
            w->pt.y -= w->l12 * 2;
        }
        w->l12 = 0;
        pos = w->pt.y << 16;
        pos += w->l60;
        if (d & 1) {
            pos += w->l20 * 2;
        } else {
            pos -= w->l20 * 2;
        }
        if (w->b33 & 2) {
            w->l20 = func_00161010(w->l20, w->l40);
        } else if (w->b33 & 1) {
            w->l20 += w->l28;
        }
        w->l60 = pos % 65536;
        w->pt.y = pos / 65536;
    }
}
