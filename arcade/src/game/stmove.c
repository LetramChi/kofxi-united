/* stmove.c - the stage objects' movement: the movement commands of their scripts, and moving
 * them by their speeds each frame.
 * @base 8C08A56C */
#include "kofxi.h"

typedef struct {
    long unk[4];
    void *work;
} TASK;

/* a textured vertex (Ninja's NJS_TEXTURE_VTX, 28 bytes) */
typedef struct {
    float x;
    float y;
    float z;
    float u;
    float v;
    unsigned long col;
    unsigned long ocol;
} VTX;

/* where something of the stage sits, and how deep */
typedef struct {
    short x;
    short y;
    float z;
} POS;

/* what a piece of the stage draws */
typedef struct {
    long l0;
    void *p4;                   /* 4 */
    VTX vtx[4];                 /* 8 */
    long l120;                  /* 120 */
    long l124;                  /* 124 */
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
    long l8;                    /* 8: speed */
    long l12;                   /* 12 */
    long l16;                   /* 16: acceleration */
    long l20;                   /* 20 */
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
    long l4;                    /* 4 */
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
    long l8;                    /* 8: x, moved by */
    long l12;                   /* 12: y */
    long l16;                   /* 16: speed x */
    long l20;                   /* 20: speed y */
    long l24;                   /* 24: acceleration x */
    long l28;                   /* 28: acceleration y */
    unsigned char b32;          /* 32: x set by the script */
    unsigned char b33;          /* 33: y */
    char pad34[2];
    long l36;                   /* 36 */
    long l40;                   /* 40 */
    long l44;                   /* 44 */
    long l48;                   /* 48 */
    long l52;                   /* 52 */
    long l56;                   /* 56: x, the fraction */
    long l60;                   /* 60: y, the fraction */
    short w64;                  /* 64: how far it may go, x */
    short w66;                  /* 66: y */
    long l68;                   /* 68 */
    long l72;                   /* 72 */
    TURN t76;                   /* 76: its scale, and how it changes */
    char unk100[12];
    long l112;                  /* 112 */
    long l116;                  /* 116 */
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
    long l556;                  /* 556 */
    long l560;                  /* 560 */
    void *p564;                 /* 564: its event script */
    void *p568;                 /* 568: where the script began */
    short w572[2];              /* 572: frames run, ... */
    char unk576[2];
    short w578;                 /* 578 */
    short w580;                 /* 580 */
    short w582;                 /* 582 */
    short w584;                 /* 584 */
    char unk586[2];
    long l588;                  /* 588 */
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
    unsigned long l704;         /* 704 */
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
extern STAGEFLAGS g_8C2179C4;

/* what this file reads of a fighter */
typedef struct {
    char unk0[1016];
    long l1016;                 /* 1016 */
    long l1020;                 /* 1020 */
    char unk1024[56];
    unsigned char b1080;        /* 1080 */
} FIGHTER;

extern unsigned char *g_8C2179B8;   /* the stage's data */
extern long g_8C35C138;
extern long (*g_8C12A884[])(short *p, COLOR *c, unsigned char n);
extern long (*g_8C12A840[])(short *p, void *c, unsigned char n);
extern long (*g_8C12A820[])(short *p, TURN *t, unsigned char n);
void f_8C0A2060(unsigned long v, SOBJ *o);
long f_8C0840FA(long a, long b);
extern long (*g_8C12A9C0[12])(short *p, SOBJ *o, unsigned char n);
extern unsigned short *g_8C2179C0;  /* the stage's event scripts */
extern long (*g_8C12A9F0[])(unsigned short *p, SOBJ *o, TASK *t);
unsigned short f_8C087B98(short n);
void f_8C0950EE();
void f_8C079A54(TASK *t);
void f_8C08B00A(SOBJ *o);
TASK *f_8C079918(void (*func)(TASK *t), const char *name, long prio, long size, TASK *parent);
void f_8C08AC88(SOBJ *w);
void f_8C089DA8(SCR *s);
void f_8C08AF10(SOBJ *o);
void f_8C086A00(SMOT *m);
void f_8C086F9C(QUAD *q);
void f_8C08B190(TASK *t);
long f_8C089E30(SCR *s);
long f_8C089EBE(SOBJ *o);
long f_8C08A000(SOBJ *o);

/* nothing */
long f_8C08A56C(short *p, SOBJ *w, unsigned char n)
{
    return 0;
}

/* stop */
long f_8C08A586(short *p, SOBJ *w, unsigned char n)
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
long f_8C08A604(short *p, SOBJ *w, unsigned char n)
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
long f_8C08A688(short *p, SOBJ *w, unsigned char n)
{
    long v;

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
long f_8C08A710(short *p, SOBJ *w, unsigned char n)
{
    long v;
    long a;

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
long f_8C08A7AC(short *p, SOBJ *w, unsigned char n)
{
    long a;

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
long f_8C08A82C(short *p, SOBJ *w, unsigned char n)
{
    long v;

    v = *p++;
    switch (n) {
    case 1:
        w->l8 = 0;
        w->l16 = v << 8;
        w->l24 = 0;
        w->l48 = 0;
        w->l36 = (unsigned short)*p << 1;
        w->b32 = 2;
        w->l16 = f_8C0840FA(w->l16, w->l36);
        break;
    case 2:
        w->l12 = 0;
        w->l20 = v << 8;
        w->l28 = 0;
        w->l52 = 0;
        w->l40 = (unsigned short)*p << 1;
        w->b33 = 2;
        w->l20 = f_8C0840FA(w->l20, w->l40);
        break;
    }
    return 4;
}

long f_8C08A902(short *p, SOBJ *w, unsigned char n)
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

long f_8C08A98C(short *p, SOBJ *w, unsigned char n)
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

long f_8C08AA16(short *p, SOBJ *w, unsigned char n)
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

long f_8C08AAA8(short *p, SOBJ *w, unsigned char n)
{
    long v;
    long d;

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

long f_8C08AB64(short *p, SOBJ *w, unsigned char n)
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

/* run one movement command by hand */
long f_8C08AC34(unsigned char n, unsigned short c, short a, short b, SOBJ *w)
{
    short buf[2];

    buf[0] = a;
    buf[1] = b;
    g_8C12A9C0[c & 15](buf, w, n);
    return -1;
}

/* clear an object's movement */
void f_8C08AC88(SOBJ *w)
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
void f_8C08AD16(SOBJ *w, SCR *s, unsigned char f)
{
    long pos;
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
            w->l16 = f_8C0840FA(w->l16, w->l36);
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
            w->l20 = f_8C0840FA(w->l20, w->l40);
        } else if (w->b33 & 1) {
            w->l20 += w->l28;
        }
        w->l60 = pos % 65536;
        w->pt.y = pos / 65536;
    }
}

/* the movement commands, by number */
long (*g_8C12A9C0[12])(short *p, SOBJ *o, unsigned char n) = {
    f_8C08A56C,
    f_8C08A586,
    f_8C08A604,
    f_8C08A688,
    f_8C08A710,
    f_8C08A7AC,
    f_8C08A82C,
    f_8C08A902,
    f_8C08A98C,
    f_8C08AA16,
    f_8C08AAA8,
    f_8C08AB64,
};
