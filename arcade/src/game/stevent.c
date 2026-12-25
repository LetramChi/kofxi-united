/* stevent.c - the stage objects' event scripts: starting and running them, and the child
 * objects they start.
 * @base 8C08AF10 */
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
    unsigned short w578[4];     /* 578: the script's variables */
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

/* a point on the stage */
typedef struct {
    unsigned short x;
    unsigned short y;
} POINT;

/* the stage now (stage.c) */
typedef struct {
    char b0;
    char b1;
    unsigned short w;           /* 2: width */
    unsigned short h;           /* 4: height */
    short hw;
    short hh;
    POINT centre;
    short top;
    short bottom;
    short left;
    short right;
    char pad22[2];
    unsigned char *data;
    unsigned char *mdata;
} STAGE;
extern STAGE g_8C2179A0;

/* the camera (stage.c) */
typedef struct {
    short x;
    short y;
    float zoom;
    char unk8[4];
    short y0;                   /* 12: its edges */
    short y1;
    short x0;
    short x1;
} CAMERA;
extern CAMERA g_8C27CAA8;

/* what this file sets in an effect started by f_8C08CBAA */
typedef struct {
    char unk0[26];
    short w26;                  /* 26: the layer */
} EFFECT;

/* what this file reads of a fighter */
typedef struct {
    short x;                    /* 0 */
    short y;                    /* 2 */
    char unk4[6];
    short w10;                  /* 10 */
    char unk12[1004];
    long l1016;                 /* 1016 */
    long l1020;                 /* 1020 */
    char unk1024[56];
    unsigned char b1080;        /* 1080 */
} FIGHTER;

extern long (*g_8C12A884[])(short *p, COLOR *c, unsigned char n);
extern long (*g_8C12A840[])(short *p, void *c, unsigned char n);
extern long (*g_8C12A820[])(short *p, TURN *t, unsigned char n);
extern long (*g_8C12A9C0[])(short *p, SOBJ *o, unsigned char n);
void f_8C0A2060(unsigned long v, SOBJ *o);
long f_8C0840FA(long a, long b);
extern unsigned short *g_8C2179C0;  /* the stage's event scripts */
extern long (*g_8C12A9F0[61])(unsigned short *p, SOBJ *o, TASK *t);
unsigned short f_8C087B98(short n);
void f_8C0950EE();
void f_8C079A54(TASK *t);

typedef struct {
    short x;
    short y;
    unsigned short w4;          /* 4: how far either way, at random */
    unsigned short w6;
    char b8;
} EVPOS;

/* the file's variables, in the order they have in RAM (8C217F20-8C217F2C) */
EVPOS g_8C217F20;                       /* set by f_8C08C5B4; read elsewhere */

/* reset an object's state */
void f_8C08AF10(SOBJ *o)
{
    o->w136 = 0xFFFF;
    o->b628 = 3;
    o->p564 = 0;
    o->p568 = 0;
    o->w578[0] = 0;
    o->w578[1] = 0;
    o->w578[2] = 0;
    o->w578[3] = 0;
    o->l588 = 0;
    o->w592 = 0;
    o->w594 = 0;
    o->w596 = 0;
    o->w598 = 0;
    o->w618 = 0;
    o->w620 = 0;
    o->w622 = 0;
    o->w624 = 0;
    o->w626 = 0;
    o->w572[0] = 0;
    o->w572[1] = 0;
    o->l556 = 0;
    o->l560 = 0;
    o->b700 = 0;
}

void f_8C08B00A(SOBJ *o);
TASK *f_8C079918(void (*func)(TASK *t), const char *name, long prio, long size, TASK *parent);
void f_8C08AC88(SOBJ *w);
void f_8C089DA8(SCR *s);
void f_8C08AF10(SOBJ *o);
void f_8C086A00(SMOT *m);
void f_8C086F9C(QUAD *q);
void f_8C08B190(TASK *t);
long f_8C089DD4(short n, SCR *s);
SOBJ *f_8C079830(TASK *t);
short f_8C08A546(SCR *s);
long f_8C0879D6(long a, SOBJ *o, long b);
long f_8C08B394(short no, short a, unsigned short kind, short x, short y, TASK *t);
void f_8C086920(SOBJ *o);
int rand(void);
long f_8C097D7C(long v, long a, long b);
void f_8C097D08(SOBJ *o, short no);
TASK *f_8C06154C(long no, long a, long b);
void f_8C061128(short no, float z, float dz, long a, long b);
void f_8C0614E8(long no, short x, short y, long a);
FIGHTER *f_8C0A3866(long i);
long f_8C06175A(long no, long a);
long f_8C089E30(SCR *s);
long f_8C089EBE(SOBJ *o);
long f_8C08A000(SOBJ *o);

void f_8C08B00A(SOBJ *o)
{
    o->b628 = 3;
    o->w136 = 0xFFFF;
    o->p564 = 0;
    o->p568 = 0;
    o->l588 = 0;
    o->w592 = 0;
    o->w594 = 0;
    o->w596 = 0;
    o->w598 = 0;
    o->w618 = 0;
    o->w620 = 0;
    o->w622 = 0;
    o->w624 = 0;
    o->w626 = 0;
    o->b700 = 0;
}

void f_8C08B0B0(FIGHTER *f)
{
    f->l1016 = f->l1020;
    f->b1080 &= ~4;
    f->b1080 |= 2;
}

/* the start of event script n */
unsigned char *f_8C08B0E6(long n)
{
    unsigned char *r;
    unsigned short *p;
    unsigned short cnt;
    unsigned long off;

    p = g_8C2179C0;
    cnt = *p++;
    r = (unsigned char *)(p + cnt + 1);
    if (cnt >= n) {
        off = p[n];
        p += cnt;
        r = (unsigned char *)p;
        r += off;
    }
    return r;
}

/* start an object's event script, or end it */
long f_8C08B14A(SOBJ *o, unsigned short no)
{
    if (no != 0xFFFF) {
        o->w136 = no;
    } else {
        o->b628 |= 4;
    }
    return 1;
}

/* run an object's event script for this frame */
void f_8C08B190(TASK *t)
{
    SCR *s;
    SOBJ *o;
    char n;
    long a40;
    long a36;
    long a32;
    unsigned short *p;
    unsigned short c;
    long r;
    unsigned short no;
    long l12;
    long a8;
    long a4;
    long f;

    no = 0xFFFF;
    l12 = 0;
    o = t->work;
    s = &o->scr;
    o->l704 &= ~1;
    if (o->w136 != 0xFFFF) {
        o->w134 = o->w136;
        o->w136 = 0xFFFF;
        o->l704 |= 1;
        f_8C08B00A(o);
    }
    o->w136 = 0xFFFF;
    f = o->b628;
    if (o->b628 & 1) {
        no = f_8C087B98(o->w134);
        o->p564 = f_8C08B0E6(no);
        o->p568 = o->p564;
        o->b628 &= ~1;
    }
    o->l588 = 0;
    p = o->p564;
    if (g_8C2179C4.flags & 32) {
        o->scr.flags |= 1536;
    } else {
        o->scr.flags &= ~1536;
    }
    if (!(g_8C2179C4.flags & 2)) {
        o->w572[0]++;
        for (n = 0; ; n++) {
            c = *p++;
            if (c == 0xFFFF) {
                break;
            }
            if ((c & 0xF000) == 0xA000) {
                c &= 4095;
            } else {
                f_8C0950EE();
            }
            r = g_8C12A9F0[c](p, o, t);
            p += r & 15;
            if ((r & 240) == 32) {
                f_8C079A54(t);
                return;
            }
            if ((r & 240) == 16) {
                break;
            }
        }
        o->b628 |= 32;
    }
    return;
}

/* start a child object running event script no, placed from its parent */
long f_8C08B394(short no, short a, unsigned short kind, short x, short y, TASK *t)
{
    TASK *c;
    SOBJ *o;
    SOBJ *po;
    QUAD *q;

    c = f_8C079918(f_8C08B190, "", 39, 712, t);
    if (c != 0) {
        o = c->work;
        po = t->work;
        f_8C08AC88(o);
        f_8C089DA8(&o->scr);
        f_8C08AF10(o);
        f_8C086A00(o->m316);
        q = &o->q;
        f_8C086F9C(q);
        o->b121 = po->b121;
        o->pt.x = po->pt.x + x;
        o->pt.y = po->pt.y + y;
        o->l112 = po->l112;
        o->l116 = po->l116;
        o->l556 = x;
        o->l560 = y;
        o->w132 = 0;
        o->w134 = no;
        o->w136 = 0xFFFF;
        o->b120 = po->b120;
        o->f124 = 1.0f;
        o->f128 = 1.0f;
        o->t76.f0 = 1.0f;
        o->t76.f4 = 1.0f;
        switch (kind) {
        case 0:
            o->pt.z = po->pt.z + 0.00100000005f;
            break;
        case 1:
            o->pt.z = po->pt.z + -0.00100000005f;
            break;
        case 2:
            o->pt.z = po->pt.z + 0.00100000005f;
            break;
        case 3:
            o->pt.z = po->pt.z + -0.00100000005f;
            break;
        default:
            break;
        }
        return 1;
    }
    return 0;
}

/* event commands (the table at 8C12A9F0): each returns the words it read, plus 16 to stop
 * for this frame and 32 to end the object */

/* go to event script n */
long f_8C08B578(unsigned short *p, SOBJ *o, TASK *t)
{
    f_8C08B14A(o, *p);
    return 1;
}

/* start object script n */
long f_8C08B59E(unsigned short *p, SOBJ *o, TASK *t)
{
    SCR *s;

    if (o->b628 & 2) {
        s = &o->scr;
        f_8C089DD4(*p, s);
    }
    o->b700 = 1;
    return 1;
}

/* start a child object */
long f_8C08B5EC(unsigned short *p, SOBJ *o, TASK *t)
{
    short w10;
    short no;
    short a;
    short kind;
    short x;
    short y;

    if (o->b628 & 2) {
        no = *p++;
        a = *p++;
        kind = *p++;
        x = *p++;
        y = *p++;
        f_8C08B394(no, a, kind, x, y, t);
    }
    return 5;
}

long f_8C08B676(unsigned short *p, SOBJ *o, TASK *t)
{
    return 0;
}

/* restart the frame count */
long f_8C08B68C(unsigned short *p, SOBJ *o, TASK *t)
{
    o->w572[0] = 0;
    return 0;
}

/* follow the parent object, so far from it */
long f_8C08B6AC(unsigned short *p, SOBJ *o, TASK *t)
{
    SOBJ *po;
    short dx;
    short dy;

    dx = *p++;
    dy = *p++;
    po = f_8C079830(t);
    o->b120 = po->b120;
    if (po->b120 & 2) {
        o->pt.x = po->pt.x - (short)o->l556 - dx;
        o->l56 = 0;
    } else {
        o->pt.x = po->pt.x + (short)o->l556 + dx;
        o->l56 = 0;
    }
    if (po->b120 & 1) {
        o->pt.y = po->pt.y - (short)o->l560 - dy;
        o->l60 = 0;
    } else {
        o->pt.y = po->pt.y + (short)o->l560 + dy;
        o->l60 = 0;
    }
    return 2;
}

/* go to event script n once the object script is on its last frame, after so many loops */
long f_8C08B79E(unsigned short *p, SOBJ *o, TASK *t)
{
    SCR *s;
    short no;
    unsigned short n;

    no = *p++;
    n = *p++;
    if (n) {
        n--;
    }
    s = &o->scr;
    if (f_8C08A546(s) && n <= s->b16[1]) {
        f_8C08B14A(o, no);
    }
    return 2;
}

long f_8C08B814(unsigned short *p, SOBJ *o, TASK *t)
{
    return 2;
}

/* go to event script n when falling onto something */
long f_8C08B82A(unsigned short *p, SOBJ *o, TASK *t)
{
    short no;
    unsigned short b;
    unsigned short a;

    no = *p++;
    a = *p++;
    b = *p++;
    if (o->l20 < 0) {
        if (f_8C0879D6(a, o, b)) {
            f_8C08B14A(o, no);
        }
    }
    return 3;
}

long f_8C08B898(unsigned short *p, SOBJ *o, TASK *t)
{
    return 3;
}

long f_8C08B8AE(unsigned short *p, SOBJ *o, TASK *t)
{
    return 3;
}

long f_8C08B8C4(unsigned short *p, SOBJ *o, TASK *t)
{
    return 3;
}

long f_8C08B8DA(unsigned short *p, SOBJ *o, TASK *t)
{
    return 3;
}

long f_8C08B8F0(unsigned short *p, SOBJ *o, TASK *t)
{
    return 3;
}

long f_8C08B906(unsigned short *p, SOBJ *o, TASK *t)
{
    return 3;
}

long f_8C08B91C(unsigned short *p, SOBJ *o, TASK *t)
{
    return 3;
}

/* go to event script n once the frame count reaches so much */
long f_8C08B932(unsigned short *p, SOBJ *o, TASK *t)
{
    short no;
    short n;

    no = *p++;
    n = *p++;
    if ((unsigned long)o->w572[0] >= n) {
        f_8C08B14A(o, no);
    }
    return 2;
}

/* go to event script n when the parent object changed its script */
long f_8C08B97E(unsigned short *p, SOBJ *o, TASK *t)
{
    short no;
    SOBJ *po;

    if (!(o->b628 & 2)) {
        no = *p++;
        po = f_8C079830(t);
        if (po->l704 & 1) {
            f_8C08B14A(o, no);
        }
    }
    return 1;
}

long f_8C08B9D8(unsigned short *p, SOBJ *o, TASK *t)
{
    return 6;
}

/* go to event script n when off the stage, or off the screen */
long f_8C08B9EE(unsigned short *p, SOBJ *o, TASK *t)
{
    short no;
    short k;
    long l4;
    long n;

    n = 0;
    no = *p++;
    k = *p++;
    if (k) {
        if (o->b628 & 8) {
            if (o->pt.y < 0) {
                n++;
            }
            if (o->pt.y > g_8C2179A0.h) {
                n++;
            }
            if (o->pt.x < 0) {
                n++;
            }
            if (o->pt.x > g_8C2179A0.w) {
                n++;
            }
            if (n) {
                f_8C08B14A(o, no);
            }
        }
    } else {
        if (o->b628 & 16) {
            if (o->pt.y < g_8C27CAA8.y0) {
                n++;
            }
            if (o->pt.y > g_8C27CAA8.y1) {
                n++;
            }
            if (o->pt.x < g_8C27CAA8.x0) {
                n++;
            }
            if (o->pt.x > g_8C27CAA8.x1) {
                n++;
            }
            if (n) {
                f_8C08B14A(o, no);
            }
        }
    }
    return 2;
}

/* wait here until the event script is changed */
long f_8C08BB14(unsigned short *p, SOBJ *o, TASK *t)
{
    if (o->b628 & 4) {
        o->p564 = p;
        o->b628 &= ~4;
        o->b628 |= 2;
    } else {
        o->b628 &= ~2;
    }
    return 16;
}

long f_8C08BB6E(unsigned short *p, SOBJ *o, TASK *t)
{
    if (o->b700) {
        f_8C086920(o);
    }
    return 0;
}

/* go to event script n once the x speed down to so much */
long f_8C08BBA4(unsigned short *p, SOBJ *o, TASK *t)
{
    short no;
    long v;

    no = *p++;
    v = *p << 16;
    if (o->l16 <= v) {
        f_8C08B14A(o, no);
    }
    return 2;
}

/* go to event script n once the x speed up to so much */
long f_8C08BBEA(unsigned short *p, SOBJ *o, TASK *t)
{
    short no;
    long v;

    no = *p++;
    v = *p << 16;
    if (o->l16 >= v) {
        f_8C08B14A(o, no);
    }
    return 2;
}

/* go to event script n once the y speed down to so much */
long f_8C08BC30(unsigned short *p, SOBJ *o, TASK *t)
{
    short no;
    long v;

    no = *p++;
    v = *p << 16;
    if (o->l20 <= v) {
        f_8C08B14A(o, no);
    }
    return 2;
}

/* go to event script n once the y speed up to so much */
long f_8C08BC76(unsigned short *p, SOBJ *o, TASK *t)
{
    short no;
    long v;

    no = *p++;
    v = *p << 16;
    if (o->l20 >= v) {
        f_8C08B14A(o, no);
    }
    return 2;
}

/* go to one of four event scripts, by chance, each with its weight out of 256 */
long f_8C08BCBC(unsigned short *p, SOBJ *o, TASK *t)
{
    short no[4];
    short w[4];
    unsigned short v;
    short r;
    unsigned short i;

    no[0] = *p++;
    no[1] = *p++;
    no[2] = *p++;
    no[3] = *p++;
    v = *p++;
    w[0] = (unsigned char)(v >> 8);
    w[1] = (unsigned char)v;
    v = *p++;
    w[2] = (unsigned char)(v >> 8);
    w[3] = (unsigned char)v;
    r = rand() * 0.0078125f;
    v = 0;
    for (i = 0; i < 4; i++) {
        v += w[i];
        if ((unsigned long)r <= (short)v) {
            break;
        }
    }
    v = i & 3;
    o->w136 = no[v];
    return 6;
}

long f_8C08BDC0(unsigned short *p, SOBJ *o, TASK *t)
{
    return 2;
}

/* end the object */
long f_8C08BDD8(unsigned short *p, SOBJ *o, TASK *t)
{
    return 32;
}

/* set the height, from the floor or from the top of the screen */
long f_8C08BDEE(unsigned short *p, SOBJ *o, TASK *t)
{
    short y;
    short k;
    long l0;

    k = *p++;
    y = *p++ * o->f128;
    if (k) {
        o->pt.y = y + 672;
    } else {
        o->pt.y = g_8C27CAA8.y1 + y;
    }
    return 2;
}

/* set variable i */
long f_8C08BE5A(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short i;
    short v;

    i = *p++;
    v = *p++;
    o->w578[i] = v;
    return 2;
}

/* add to variable i */
long f_8C08BE9A(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short i;
    short v;

    i = *p++;
    v = *p++;
    o->w578[i] += v;
    return 2;
}

/* take from variable i */
long f_8C08BEDE(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short i;
    short v;

    i = *p++;
    v = *p++;
    o->w578[i] -= v;
    return 2;
}

/* go to event script n when variable i passes a test */
long f_8C08BF22(unsigned short *p, SOBJ *o, TASK *t)
{
    short no;
    unsigned short i;
    unsigned short a;
    unsigned short b;
    unsigned short r;

    r = 0;
    no = *p++;
    i = *p++;
    a = *p++;
    b = *p++;
    if (r = f_8C097D7C(o->w578[i], a, b)) {
        f_8C097D08(o, no);
    }
    return 4;
}

/* go to event script n when the parent object's script is ... */
long f_8C08BFBC(unsigned short *p, SOBJ *o, TASK *t)
{
    short no;
    SOBJ *po;

    no = *p++;
    po = f_8C079830(t);
    if (po->scr.flags & 16) {
        f_8C097D08(o, no);
    }
    return 1;
}

/* go to event script n when the parent object's script is ... */
long f_8C08C010(unsigned short *p, SOBJ *o, TASK *t)
{
    short no;
    SOBJ *po;

    no = *p++;
    po = f_8C079830(t);
    if (po->scr.flags & 32) {
        f_8C097D08(o, no);
    }
    return 1;
}

/* set the parent object's variable i */
long f_8C08C064(unsigned short *p, SOBJ *o, TASK *t)
{
    long l8;
    SOBJ *po;
    unsigned short i;
    short v;

    i = *p++;
    v = *p++;
    po = f_8C079830(t);
    po->w578[i] = v;
    return 2;
}

/* add to the parent object's variable i */
long f_8C08C0B8(unsigned short *p, SOBJ *o, TASK *t)
{
    SOBJ *po;
    unsigned short i;
    short v;

    i = *p++;
    v = *p++;
    po = f_8C079830(t);
    po->w578[i] += v;
    return 2;
}

/* take from the parent object's variable i */
long f_8C08C110(unsigned short *p, SOBJ *o, TASK *t)
{
    SOBJ *po;
    unsigned short i;
    short v;

    i = *p++;
    v = *p++;
    po = f_8C079830(t);
    po->w578[i] -= v;
    return 2;
}

/* go to event script n when the parent object's variable i passes a test */
long f_8C08C168(unsigned short *p, SOBJ *o, TASK *t)
{
    SOBJ *po;
    short no;
    unsigned short i;
    unsigned short a;
    unsigned short b;
    unsigned short r;

    r = 0;
    no = *p++;
    i = *p++;
    a = *p++;
    b = *p++;
    po = f_8C079830(t);
    if (r = f_8C097D7C(po->w578[i], a, b)) {
        f_8C097D08(o, no);
    }
    return 4;
}

/* place the object: on the stage or on the screen, set or moved, facing or not */
long f_8C08C210(unsigned short *p, SOBJ *o, TASK *t)
{
    short k;
    unsigned short mode;
    short x;
    short y;

    k = *p++;
    mode = *p++;
    x = *p++;
    y = *p++;
    if (o->b628 & 2) {
        switch (mode) {
        case 0:
            if (k) {
                o->pt.x = x;
                o->pt.y = y;
            } else {
                o->pt.x = g_8C27CAA8.x0 + x;
                o->pt.y = g_8C27CAA8.y0 + y;
            }
            break;
        case 1:
            o->pt.x += x;
            o->pt.y += y;
            break;
        case 2:
            if (k) {
                if (o->b120 & 2) {
                    o->pt.x = x;
                } else {
                    o->pt.x = g_8C2179A0.w - x;
                }
                if (o->b120 & 1) {
                    o->pt.y = y;
                } else {
                    o->pt.y = g_8C2179A0.h - y;
                }
            } else {
                if (o->b120 & 2) {
                    o->pt.x = g_8C27CAA8.x0 + x;
                } else {
                    o->pt.x = g_8C27CAA8.x1 - x;
                }
                if (o->b120 & 1) {
                    o->pt.y = g_8C27CAA8.y0 + y;
                } else {
                    o->pt.y = g_8C27CAA8.y1 - y;
                }
            }
            break;
        case 3:
            if (o->b120 & 2) {
                o->pt.x += x;
            } else {
                o->pt.x -= x;
            }
            if (o->b120 & 1) {
                o->pt.y += y;
            } else {
                o->pt.y -= y;
            }
            break;
        }
    }
    return 4;
}

/* turn the object round */
long f_8C08C3E0(unsigned short *p, SOBJ *o, TASK *t)
{
    o->b120 ^= 2;
    return 0;
}

/* wait here until the event script is changed, without stopping */
long f_8C08C402(unsigned short *p, SOBJ *o, TASK *t)
{
    if (o->b628 & 4) {
        o->p564 = p;
        o->b628 &= ~4;
        o->b628 |= 2;
    } else {
        o->b628 &= ~2;
    }
    return 128;
}

long f_8C08C45E(unsigned short *p, SOBJ *o, TASK *t)
{
    o->w620 = 0;
    o->w622 = 0;
    o->w624 = 0;
    o->w626 = 0;
    return 0;
}

/* go to event script n when the place, on the stage or on the screen, passes two tests */
long f_8C08C49C(unsigned short *p, SOBJ *o, TASK *t)
{
    short no;
    short k;
    unsigned short opx;
    unsigned short opy;
    short vx;
    short vy;
    short x;
    short y;
    short rx;
    short ry;

    rx = 0;
    ry = 0;
    no = *p++;
    k = *p++;
    opx = *p++;
    vx = *p++;
    opy = *p++;
    vy = *p++;
    if (k) {
        x = o->pt.x;
        y = o->pt.y;
    } else {
        x = g_8C27CAA8.x0 - o->pt.x;
        y = g_8C27CAA8.y0 - o->pt.y;
    }
    rx = f_8C097D7C(x, vx, opx);
    ry = f_8C097D7C(y, vy, opy);
    if (rx && ry) {
        f_8C08B14A(o, no);
    }
    return 6;
}

long f_8C08C590(unsigned short *p, SOBJ *o, TASK *t)
{
    o->b628 |= 4;
    return 0;
}

long f_8C08C5B4(unsigned short *p, SOBJ *o, TASK *t)
{
    g_8C217F20.x = (short)*p++ * o->f124;
    g_8C217F20.y = (short)*p++ * o->f128;
    g_8C217F20.w4 = *p++;
    g_8C217F20.w6 = *p++;
    g_8C217F20.b8 = *p++;
    return 5;
}

/* start one of two child objects, at random, somewhere near the place set by f_8C08C5B4 */
long f_8C08C646(unsigned short *p, SOBJ *o, TASK *t)
{
    long l32;
    long l28;
    long i;
    long dx;
    long dy;
    short no[2];
    short a[2];
    short kind[2];
    short x;
    short y;

    if (o->b628 & 2) {
        no[0] = *p++;
        a[0] = *p++;
        kind[0] = *p++;
        no[1] = *p++;
        a[1] = *p++;
        kind[1] = *p++;
        i = rand() * 6.103515625e-05f;
        dx = (long)((float)rand() * g_8C217F20.w4 * 6.103515625e-05f) - g_8C217F20.w4;
        dy = (long)((float)rand() * g_8C217F20.w6 * 6.103515625e-05f) - g_8C217F20.w6;
        x = g_8C217F20.x + (short)dx;
        y = g_8C217F20.y + dy;
        f_8C08B394(no[i], a[i], kind[i], x, y, t);
    }
    return 6;
}

/* go to event script n after a random number of frames, between two counts */
long f_8C08C794(unsigned short *p, SOBJ *o, TASK *t)
{
    short no;
    short w4;
    unsigned short hi;
    unsigned short lo;

    no = *p++;
    lo = *p++;
    hi = *p++;
    if (o->b628 & 2) {
        o->w572[1] = lo + (long)((float)rand() * (hi - lo) * 3.0517578125e-05f);
    }
    if ((unsigned long)o->w572[0] >= o->w572[1]) {
        f_8C08B14A(o, no);
    }
    return 3;
}

/* face one way or the other */
long f_8C08C848(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short k;

    k = *p++;
    switch (k) {
    case 0:
        o->b120 |= 2;
        break;
    case 1:
        o->b120 &= ~2;
        break;
    }
    return 1;
}

/* set variable i to a random number below m */
long f_8C08C8A0(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short i;
    unsigned short m;

    i = *p++;
    m = *p++;
    o->w578[i] = (float)rand() * m * 3.0517578125e-05f;
    return 2;
}

/* add a random number below m to variable i */
long f_8C08C914(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short i;
    unsigned short m;

    i = *p++;
    m = *p++;
    o->w578[i] += (float)rand() * m * 3.0517578125e-05f;
    return 2;
}

/* take a random number below m from variable i */
long f_8C08C994(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short i;
    unsigned short m;

    i = *p++;
    m = *p++;
    o->w578[i] -= (float)rand() * m * 3.0517578125e-05f;
    return 2;
}

/* set the parent object's variable i to a random number below m */
long f_8C08CA14(unsigned short *p, SOBJ *o, TASK *t)
{
    long l8;
    SOBJ *po;
    unsigned short i;
    unsigned short m;

    i = *p++;
    m = *p++;
    po = f_8C079830(t);
    po->w578[i] = (float)rand() * m * 3.0517578125e-05f;
    return 2;
}

/* add a random number below m to the parent object's variable i */
long f_8C08CA94(unsigned short *p, SOBJ *o, TASK *t)
{
    SOBJ *po;
    unsigned short i;
    unsigned short m;

    i = *p++;
    m = *p++;
    po = f_8C079830(t);
    po->w578[i] += (float)rand() * m * 3.0517578125e-05f;
    return 2;
}

/* take a random number below m from the parent object's variable i */
long f_8C08CB1E(unsigned short *p, SOBJ *o, TASK *t)
{
    SOBJ *po;
    unsigned short i;
    unsigned short m;

    i = *p++;
    m = *p++;
    po = f_8C079830(t);
    po->w578[i] -= (float)rand() * m * 3.0517578125e-05f;
    return 2;
}

/* start effect n at the object, just in front of it */
long f_8C08CBAA(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short no;
    TASK *c;
    EFFECT *e;

    no = *p++;
    if (o->b628 & 2) {
        c = f_8C06154C(no, 2, 1);
        if (c) {
            f_8C061128(no, o->pt.z, 0.00100000005f, 2, 1);
            e = c->work;
            e->w26 = o->b121;
            f_8C0614E8(no, o->pt.x, o->pt.y, 1);
        }
    }
    return 1;
}

/* go to event script n by how many fighters are inside a box */
long f_8C08CC48(unsigned short *p, SOBJ *o, TASK *t)
{
    short no;
    short k;
    short y0;
    short y1;
    short x0;
    short x1;
    short e;
    short w16;
    long i;
    FIGHTER *f;
    long n;
    short x;
    short y;

    n = 0;
    no = *p++;
    k = *p++;
    y0 = *p++;
    y1 = *p++;
    x0 = *p++;
    x1 = *p++;
    e = *p++;
    for (i = 0; i < 4; i++) {
        f = f_8C0A3866(i);
        if (f) {
            x = f->x;
            y = f->y;
            if (x0 <= x && x1 >= x && y0 <= y && y1 >= y) {
                n++;
            }
        }
    }
    if (k) {
        if (e) {
            if (n <= 1) {
                f_8C08B14A(o, no);
            }
        } else {
            if (n >= 1) {
                f_8C08B14A(o, no);
            }
        }
    } else {
        if (e) {
            if (n == 0) {
                f_8C08B14A(o, no);
            }
        } else {
            if (n >= 2) {
                f_8C08B14A(o, no);
            }
        }
    }
    return 7;
}

/* go to event script n when a fighter is level with x */
long f_8C08CD94(unsigned short *p, SOBJ *o, TASK *t)
{
    short no;
    FIGHTER *f;
    long n;
    short v;
    short x;
    short y;
    long i;

    n = 0;
    no = *p++;
    v = *p++;
    for (i = 0; i < 4; i++) {
        f = f_8C0A3866(i);
        if (f) {
            x = f->x;
            y = f->w10;
            if (x < v && v <= y) {
                n++;
            } else if (y <= v && v < x) {
                n++;
            }
        }
    }
    if (n) {
        f_8C08B14A(o, no);
    }
    return 2;
}

/* go to event script n when the stage is shaking this way */
long f_8C08CE4C(unsigned short *p, SOBJ *o, TASK *t)
{
    short no;
    unsigned short k;

    no = *p++;
    k = *p++;
    if (g_8C2179C4.flags & 4) {
        if (g_8C2179C4.b6 == k) {
            f_8C08B14A(o, no);
        }
    }
    return 2;
}

/* go to event script n when effect m is ... */
long f_8C08CEB0(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short m;
    short no;
    long l4;
    long l0;

    no = *p++;
    m = *p++;
    if (f_8C06175A(m, 1)) {
        f_8C08B14A(o, no);
    }
    return 2;
}

/* the event commands, by number */
long (*g_8C12A9F0[61])(unsigned short *p, SOBJ *o, TASK *t) = {
    f_8C08B578,
    f_8C08B59E,
    f_8C08B5EC,
    f_8C08B676,
    f_8C08B68C,
    f_8C08B6AC,
    f_8C08B79E,
    f_8C08B814,
    f_8C08B82A,
    f_8C08B898,
    f_8C08B8AE,
    f_8C08B8C4,
    f_8C08B8DA,
    f_8C08B8F0,
    f_8C08B906,
    f_8C08B91C,
    f_8C08B932,
    f_8C08B97E,
    f_8C08B9D8,
    f_8C08B9EE,
    f_8C08BB14,
    f_8C08BB6E,
    f_8C08BBA4,
    f_8C08BBEA,
    f_8C08BC30,
    f_8C08BC76,
    f_8C08BCBC,
    f_8C08BDC0,
    f_8C08BDD8,
    f_8C08BDEE,
    f_8C08BE5A,
    f_8C08BE9A,
    f_8C08BEDE,
    f_8C08BF22,
    f_8C08BFBC,
    f_8C08C010,
    f_8C08C064,
    f_8C08C0B8,
    f_8C08C110,
    f_8C08C168,
    f_8C08C210,
    f_8C08C3E0,
    f_8C08C402,
    f_8C08C45E,
    f_8C08C49C,
    f_8C08C590,
    f_8C08C5B4,
    f_8C08C646,
    f_8C08C794,
    f_8C08C848,
    f_8C08C8A0,
    f_8C08C914,
    f_8C08C994,
    f_8C08CA14,
    f_8C08CA94,
    f_8C08CB1E,
    f_8C08CBAA,
    f_8C08CC48,
    f_8C08CD94,
    f_8C08CE4C,
    f_8C08CEB0,
};
