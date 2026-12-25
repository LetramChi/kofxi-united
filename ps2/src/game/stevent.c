/* stevent.c - the stage objects' event scripts: starting and running them, and the child
 * objects they start.
 * From kofxi-atomiswave's src/game/stevent.c, the same game on another board. */
#include "game/kofxi.h"

float njRandom(void);         /* 0 to 1 */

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
    unsigned short w572[2];              /* 572: frames run, ... */
    char unk576[2];
    unsigned short w578[4];     /* 578: the script's variables */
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
    char b700;         /* 700 */
    char unk701[3];
    unsigned int l704;         /* 704 */
    unsigned char b708;         /* 708 */
    char unk709[3];
} SOBJ;

/* the stage's flags (stage.c) */
typedef struct {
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
} STAGESHAKE;
extern unsigned short D_0092F348;
extern STAGESHAKE D_0092EFD8;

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
extern STAGE D_0092F0FE;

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
extern CAMERA camera_ptr;

/* what this file sets in an effect started by func_0032C3E0 */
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
    int l1016;                 /* 1016 */
    int l1020;                 /* 1020 */
    char unk1024[56];
    unsigned char b1080;        /* 1080 */
} FIGHTER;

extern int (*D_00361D60[])(short *p, COLOR *c, unsigned char n);
extern int (*D_00361DD0[])(short *p, void *c, unsigned char n);
extern int (*D_00361DE0[])(short *p, TURN *t, unsigned char n);
extern int (*D_00361DA0_2[])(short *p, SOBJ *o, unsigned char n);
void func_0014E3F0(unsigned int v, SOBJ *o);
int func_00161010(int a, int b);
extern unsigned short *D_0092EF78;  /* the stage's event scripts */
extern int (*D_003D1720[61])(unsigned short *p, SOBJ *o, TASK *t);
unsigned short func_00153420(unsigned short n);
void func_001A0560();
void func_00155CA0(TASK *t);

typedef struct {
    short x;
    short y;
    unsigned short w4;          /* 4: how far either way, at random */
    unsigned short w6;
    char b8;
} EVPOS;

/* the file's variables, in the order they have in RAM (8C217F20-8C217F2C) */
EVPOS D_01DCF350;                       /* set by func_0032BB50; read elsewhere */

/* reset an object's state */
void func_0032A750(SOBJ *o)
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

void func_0032A7C0(SOBJ *o);
TASK *func_00155B50(void (*func)(TASK *t), const char *name, int prio, int size, TASK *parent);
void func_00321C20(SOBJ *w);
void func_0032A010(SCR *s);
void func_0032A750(SOBJ *o);
void func_001521D0(SMOT *m);
void func_00152810(QUAD *q);
void func_0032A880(TASK *t);
int func_0032A030(unsigned short n, SCR *s);
SOBJ *func_001559F0(TASK *t);
short func_0032A740(SCR *s);
int func_00153260(int a, SOBJ *o, int b);
int func_0032AA30(unsigned short no, unsigned short a, unsigned short kind, short x, short y, TASK *t);
void func_001520E0(SOBJ *o);
int rand(void);
int func_001438C0(int v, int a, int b);
void func_00143850(SOBJ *o, unsigned short no);
TASK *func_00323890(int no, int a, int b);
void func_00322EB0(unsigned short no, float z, float dz, int a, int b);
void func_00323820(int no, short x, short y, int a);
FIGHTER *func_0018A040(int i);
int func_00323B40(int no, int a);
int func_0032A0A0(SCR *s);
int func_0032A110(SOBJ *o);
int func_0032A250(SOBJ *o);

void func_0032A7C0(SOBJ *o)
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

/* the start of event script n */
unsigned char *func_0032A810(int n)
{
    unsigned char *r;
    unsigned short *p;
    unsigned short cnt;
    unsigned int off;

    p = D_0092EF78;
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
int func_0032A850(SOBJ *o, unsigned short no)
{
    if (no != 0xFFFF) {
        o->w136 = no;
    } else {
        o->b628 |= 4;
    }
    return 1;
}

/* run an object's event script for this frame */
void func_0032A880(TASK *t)
{
    SCR *s;
    SOBJ *o;
    char n;
    int a40;
    int a36;
    int a32;
    unsigned short *p;
    unsigned short c;
    int r;
    unsigned short no;
    int l12;
    int a8;
    int a4;
    int f;

    no = 0xFFFF;
    l12 = 0;
    o = t->work;
    s = &o->scr;
    o->l704 &= ~1;
    if (o->w136 != 0xFFFF) {
        o->w134 = o->w136;
        o->w136 = 0xFFFF;
        o->l704 |= 1;
        func_0032A7C0(o);
    }
    o->w136 = 0xFFFF;
    f = o->b628;
    if (o->b628 & 1) {
        no = func_00153420(o->w134);
        o->p564 = func_0032A810(no);
        o->p568 = o->p564;
        o->b628 &= ~1;
    }
    o->l588 = 0;
    p = o->p564;
    if (D_0092F348 & 32) {
        o->scr.flags |= 1536;
    } else {
        o->scr.flags &= ~1536;
    }
    if (!(D_0092F348 & 2)) {
        o->w572[0]++;
        for (n = 0; ; n++) {
            c = *p++;
            if (c == 0xFFFF) {
                break;
            }
            if ((c & 0xF000) == 0xA000) {
                c &= 4095;
            } else {
                func_001A0560();
            }
            r = D_003D1720[c](p, o, t);
            p += r & 15;
            if ((r & 240) == 32) {
                func_00155CA0(t);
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
int func_0032AA30(unsigned short no, unsigned short a, unsigned short kind, short x, short y, TASK *t)
{
    TASK *c;
    SOBJ *o;
    SOBJ *po;
    QUAD *q;

    c = func_00155B50(func_0032A880, "", 39, 712, t);
    if (c != 0) {
        o = c->work;
        po = t->work;
        func_00321C20(o);
        func_0032A010(&o->scr);
        func_0032A750(o);
        func_001521D0(o->m316);
        q = &o->q;
        func_00152810(q);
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
            o->pt.z = po->pt.z - 0.00100000005f;
            break;
        case 2:
            o->pt.z = po->pt.z + 0.00100000005f;
            break;
        case 3:
            o->pt.z = po->pt.z - 0.00100000005f;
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
int func_0032AC00(unsigned short *p, SOBJ *o, TASK *t)
{
    func_0032A850(o, *p);
    return 1;
}

/* start object script n */
int func_0032AC30(unsigned short *p, SOBJ *o, TASK *t)
{
    SCR *s;

    if (o->b628 & 2) {
        s = &o->scr;
        func_0032A030(*p, s);
    }
    o->b700 = 1;
    return 1;
}

/* start a child object */
int func_0032AC70(unsigned short *p, SOBJ *o, TASK *t)
{
    short w10;
    short no;
    short a;
    short kind;
    short x;
    unsigned short y;

    if (o->b628 & 2) {
        func_0032AA30(p[0], p[1], p[2], p[3], p[4], t);
    }
    return 5;
}

int func_0032ACC0(unsigned short *p, SOBJ *o, TASK *t)
{
    return 0;
}

/* restart the frame count */
int func_0032ACD0(unsigned short *p, SOBJ *o, TASK *t)
{
    o->w572[0] = 0;
    return 0;
}

/* follow the parent object, so far from it */
int func_0032ACE0(unsigned short *p, SOBJ *o, TASK *t)
{
    SOBJ *po;
    short dx;
    short dy;

    dx = *p++;
    dy = *p++;
    po = func_001559F0(t);
    o->b120 = po->b120;
    if (po->b120 & 2) {
        o->pt.x = po->pt.x - (o->l556 + dx);
        o->l56 = 0;
    } else {
        o->pt.x = po->pt.x + (o->l556 + dx);
        o->l56 = 0;
    }
    if (po->b120 & 1) {
        o->pt.y = po->pt.y - (o->l560 + dy);
        o->l60 = 0;
    } else {
        o->pt.y = o->l560 + dy + po->pt.y;
        o->l60 = 0;
    }
    return 2;
}

/* go to event script n once the object script is on its last frame, after so many loops */
int func_0032ADD0(unsigned short *p, SOBJ *o, TASK *t)
{
    SCR *s;
    unsigned short no;
    unsigned short n;

    no = *p++;
    n = *p++;
    if (n) {
        n--;
    }
    s = &o->scr;
    if (func_0032A740(s) && n <= s->b16[1]) {
        func_0032A850(o, no);
    }
    return 2;
}

int func_0032AE60(unsigned short *p, SOBJ *o, TASK *t)
{
    return 2;
}

/* go to event script n when falling onto something */
int func_0032AE70(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short no;
    unsigned short b;
    unsigned short a;

    no = *p++;
    a = *p++;
    b = *p++;
    if (o->l20 < 0) {
        if (func_00153260(a, o, b)) {
            func_0032A850(o, no);
        }
    }
    return 3;
}

int func_0032AED0(unsigned short *p, SOBJ *o, TASK *t)
{
    return 3;
}

int func_0032AEE0(unsigned short *p, SOBJ *o, TASK *t)
{
    return 3;
}

int func_0032AEF0(unsigned short *p, SOBJ *o, TASK *t)
{
    return 3;
}

int func_0032AF00(unsigned short *p, SOBJ *o, TASK *t)
{
    return 3;
}

int func_0032AF10(unsigned short *p, SOBJ *o, TASK *t)
{
    return 3;
}

int func_0032AF20(unsigned short *p, SOBJ *o, TASK *t)
{
    return 3;
}

int func_0032AF30(unsigned short *p, SOBJ *o, TASK *t)
{
    return 3;
}

/* go to event script n once the frame count reaches so much */
int func_0032AF40(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short no;
    unsigned short n;

    no = *p++;
    n = *p++;
    if (o->w572[0] >= n) {
        func_0032A850(o, no);
    }
    return 2;
}

/* go to event script n when the parent object changed its script */
int func_0032AF80(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short no;
    SOBJ *po;

    if (!(o->b628 & 2)) {
        no = *p++;
        po = func_001559F0(t);
        if (po->l704 & 1) {
            func_0032A850(o, no);
        }
    }
    return 1;
}

int func_0032AFE0(unsigned short *p, SOBJ *o, TASK *t)
{
    return 6;
}

/* go to event script n when off the stage, or off the screen */
int func_0032AFF0(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short no;
    unsigned short k;
    int l4;
    int n;

    n = 0;
    no = *p++;
    k = *p++;
    if (k) {
        if (o->b628 & 8) {
            if (o->pt.y < 0) {
                n++;
            }
            if (o->pt.y > D_0092F0FE.h) {
                n++;
            }
            if (o->pt.x < 0) {
                n++;
            }
            if (o->pt.x > D_0092F0FE.w) {
                n++;
            }
            if (n) {
                func_0032A850(o, no);
            }
        }
    } else {
        if (o->b628 & 16) {
            if (o->pt.y < camera_ptr.y0) {
                n++;
            }
            if (o->pt.y > camera_ptr.y1) {
                n++;
            }
            if (o->pt.x < camera_ptr.x0) {
                n++;
            }
            if (o->pt.x > camera_ptr.x1) {
                n++;
            }
            if (n) {
                func_0032A850(o, no);
            }
        }
    }
    return 2;
}

/* wait here until the event script is changed */
int func_0032B120(unsigned short *p, SOBJ *o, TASK *t)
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

int func_0032B160(unsigned short *p, SOBJ *o, TASK *t)
{
    if (o->b700) {
        func_001520E0(o);
    }
    return 0;
}

/* go to event script n once the x speed down to so much */
int func_0032B190(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short no;
    int v;

    no = *p++;
    v = *p << 16;
    if (o->l16 <= v) {
        func_0032A850(o, no);
    }
    return 2;
}

/* go to event script n once the x speed up to so much */
int func_0032B1D0(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short no;
    int v;

    no = *p++;
    v = *p << 16;
    if (o->l16 >= v) {
        func_0032A850(o, no);
    }
    return 2;
}

/* go to event script n once the y speed down to so much */
int func_0032B210(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short no;
    int v;

    no = *p++;
    v = *p << 16;
    if (o->l20 <= v) {
        func_0032A850(o, no);
    }
    return 2;
}

/* go to event script n once the y speed up to so much */
int func_0032B250(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short no;
    int v;

    no = *p++;
    v = *p << 16;
    if (o->l20 >= v) {
        func_0032A850(o, no);
    }
    return 2;
}

float func_0019F230(void);

/* go to one of four event scripts, by chance, each with its weight out of 256 */
int func_0032B290(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short no[4];
    short w[4];
    unsigned short v;
    unsigned short r;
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
    r = func_0019F230() * 256.0f;
    v = 0;
    for (i = 0; i < 4; i++) {
        v += w[i];
        if (r <= v) {
            break;
        }
    }
    v = i & 3;
    o->w136 = no[v];
    return 6;
}

int func_0032B3C0(unsigned short *p, SOBJ *o, TASK *t)
{
    return 2;
}

/* end the object */
int func_0032B3D0(unsigned short *p, SOBJ *o, TASK *t)
{
    return 32;
}

/* set the height, from the floor or from the top of the screen */
int func_0032B3E0(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short y;
    unsigned short k;
    int l0;

    k = *p++;
    y = *p++ * o->f128;
    if (k) {
        o->pt.y = y + 672;
    } else {
        o->pt.y = camera_ptr.y1 + y;
    }
    return 2;
}

/* set variable i */
int func_0032B490(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short i;
    short v;

    i = *p++;
    v = *p++;
    o->w578[i] = v;
    return 2;
}

/* add to variable i */
int func_0032B4B0(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short i;
    unsigned short v;

    i = *p++;
    v = *p++;
    o->w578[i] += v;
    return 2;
}

/* take from variable i */
int func_0032B4E0(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short i;
    short v;

    i = *p++;
    v = *p++;
    o->w578[i] -= v;
    return 2;
}

/* go to event script n when variable i passes a test */
int func_0032B510(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short no;
    unsigned short i;
    unsigned short a;
    unsigned short b;
    unsigned short r;

    r = 0;
    no = *p++;
    i = *p++;
    a = *p++;
    b = *p++;
    if (r = func_001438C0(o->w578[i], a, b)) {
        func_00143850(o, no);
    }
    return 4;
}

/* go to event script n when the parent object's script is ... */
int func_0032B580(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short no;
    SOBJ *po;

    no = *p++;
    po = func_001559F0(t);
    if (po->scr.flags & 16) {
        func_00143850(o, no);
    }
    return 1;
}

/* go to event script n when the parent object's script is ... */
int func_0032B5E0(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short no;
    SOBJ *po;

    no = *p++;
    po = func_001559F0(t);
    if (po->scr.flags & 32) {
        func_00143850(o, no);
    }
    return 1;
}

/* set the parent object's variable i */
int func_0032B640(unsigned short *p, SOBJ *o, TASK *t)
{
    int l8;
    SOBJ *po;
    unsigned short i;
    unsigned short v;

    i = *p++;
    v = *p++;
    po = func_001559F0(t);
    po->w578[i] = v;
    return 2;
}

/* add to the parent object's variable i */
int func_0032B690(unsigned short *p, SOBJ *o, TASK *t)
{
    SOBJ *po;
    unsigned short i;
    unsigned short v;

    i = *p++;
    v = *p++;
    po = func_001559F0(t);
    po->w578[i] += v;
    return 2;
}

/* take from the parent object's variable i */
int func_0032B6E0(unsigned short *p, SOBJ *o, TASK *t)
{
    SOBJ *po;
    unsigned short i;
    unsigned short v;

    i = *p++;
    v = *p++;
    po = func_001559F0(t);
    po->w578[i] -= v;
    return 2;
}

/* go to event script n when the parent object's variable i passes a test */
int func_0032B730(unsigned short *p, SOBJ *o, TASK *t)
{
    SOBJ *po;
    unsigned short no;
    unsigned short i;
    unsigned short a;
    unsigned short b;
    unsigned short r;

    r = 0;
    no = *p++;
    i = *p++;
    a = *p++;
    b = *p++;
    po = func_001559F0(t);
    if (r = func_001438C0(po->w578[i], a, b)) {
        func_00143850(o, no);
    }
    return 4;
}

/* place the object: on the stage or on the screen, set or moved, facing or not */
int func_0032B7C0(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short k;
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
                o->pt.x = camera_ptr.x0 + x;
                o->pt.y = camera_ptr.y0 + y;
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
                    o->pt.x = D_0092F0FE.w - x;
                }
                if (o->b120 & 1) {
                    o->pt.y = y;
                } else {
                    o->pt.y = D_0092F0FE.h - y;
                }
            } else {
                if (o->b120 & 2) {
                    o->pt.x = camera_ptr.x0 + x;
                } else {
                    o->pt.x = camera_ptr.x1 - x;
                }
                if (o->b120 & 1) {
                    o->pt.y = camera_ptr.y0 + y;
                } else {
                    o->pt.y = camera_ptr.y1 - y;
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
int func_0032B9C0(unsigned short *p, SOBJ *o, TASK *t)
{
    o->b120 ^= 2;
    return 0;
}

/* wait here until the event script is changed, without stopping */
int func_0032B9E0(unsigned short *p, SOBJ *o, TASK *t)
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

int func_0032BA20(unsigned short *p, SOBJ *o, TASK *t)
{
    o->w620 = 0;
    o->w622 = 0;
    o->w624 = 0;
    o->w626 = 0;
    return 0;
}

/* go to event script n when the place, on the stage or on the screen, passes two tests */
int func_0032BA40(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short no;
    unsigned short k;
    unsigned short opx;
    unsigned short opy;
    short vx;
    short vy;
    short x;
    short y;
    unsigned short rx;
    unsigned short ry;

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
        x = camera_ptr.x0 - o->pt.x;
        y = camera_ptr.y0 - o->pt.y;
    }
    rx = func_001438C0(x, vx, opx);
    ry = func_001438C0(y, vy, opy);
    if (rx && ry) {
        func_0032A850(o, no);
    }
    return 6;
}

int func_0032BB30(unsigned short *p, SOBJ *o, TASK *t)
{
    o->b628 |= 4;
    return 0;
}

int func_0032BB50(unsigned short *p, SOBJ *o, TASK *t)
{
    D_01DCF350.x = (short)*p++ * o->f124;
    D_01DCF350.y = (short)*p++ * o->f128;
    D_01DCF350.w4 = *p++;
    D_01DCF350.w6 = *p++;
    D_01DCF350.b8 = *p++;
    return 5;
}

/* start one of two child objects, at random, somewhere near the place set by func_0032BB50 */
int func_0032BBD0(unsigned short *p, SOBJ *o, TASK *t)
{
    int l32;
    int l28;
    int i;
    int dx;
    int dy;
    unsigned short no[2];
    unsigned short a[2];
    unsigned short kind[2];
    short x;
    short y;

    if (o->b628 & 2) {
        no[0] = *p++;
        a[0] = *p++;
        kind[0] = *p++;
        no[1] = *p++;
        a[1] = *p++;
        kind[1] = *p++;
        i = func_0019F230() * 2.0f;
        dx = (int)(func_0019F230() * D_01DCF350.w4 * 2.0f) - D_01DCF350.w4;
        dy = (int)(func_0019F230() * D_01DCF350.w6 * 2.0f) - D_01DCF350.w6;
        x = D_01DCF350.x + dx;
        y = D_01DCF350.y + dy;
        func_0032AA30(no[i], a[i], kind[i], x, y, t);
    }
    return 6;
}

/* go to event script n after a random number of frames, between two counts */
int func_0032BD60(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short no;
    short w4;
    unsigned short hi;
    unsigned short lo;

    no = *p++;
    lo = *p++;
    hi = *p++;
    if (o->b628 & 2) {
        o->w572[1] = lo + (int)(func_0019F230() * (hi - lo));
    }
    if (o->w572[0] >= o->w572[1]) {
        func_0032A850(o, no);
    }
    return 3;
}

/* face one way or the other */
int func_0032BE10(unsigned short *p, SOBJ *o, TASK *t)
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
int func_0032BE50(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short i;
    unsigned int m;

    i = *p++;
    m = *p++;
    o->w578[i] = m * func_0019F230();
    return 2;
}

/* add a random number below m to variable i */
int func_0032BF10(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short i;
    unsigned short m;

    i = *p++;
    m = *p++;
    o->w578[i] += func_0019F230() * m;
    return 2;
}

/* take a random number below m from variable i */
int func_0032C010(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short i;
    unsigned short m;

    i = *p++;
    m = *p++;
    o->w578[i] -= func_0019F230() * m;
    return 2;
}

/* set the parent object's variable i to a random number below m */
int func_0032C110(unsigned short *p, SOBJ *o, TASK *t)
{
    int l8;
    SOBJ *po;
    unsigned short i;
    unsigned int m;

    i = *p++;
    m = *p++;
    po = func_001559F0(t);
    po->w578[i] = m * func_0019F230();
    return 2;
}

/* add a random number below m to the parent object's variable i */
int func_0032C1E0(unsigned short *p, SOBJ *o, TASK *t)
{
    SOBJ *po;
    unsigned short i;
    unsigned short m;

    i = *p++;
    m = *p++;
    po = func_001559F0(t);
    po->w578[i] += func_0019F230() * m;
    return 2;
}

/* take a random number below m from the parent object's variable i */
int func_0032C2E0(unsigned short *p, SOBJ *o, TASK *t)
{
    SOBJ *po;
    unsigned short i;
    unsigned short m;

    i = *p++;
    m = *p++;
    po = func_001559F0(t);
    po->w578[i] -= func_0019F230() * m;
    return 2;
}

/* start effect n at the object, just in front of it */
int func_0032C3E0(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short no;
    TASK *c;
    EFFECT *e;

    no = *p++;
    if (o->b628 & 2) {
        c = func_00323890(no, 2, 1);
        if (c) {
            func_00322EB0(no, o->pt.z, 0.00100000005f, 2, 1);
            e = c->work;
            e->w26 = o->b121;
            func_00323820(no, o->pt.x, o->pt.y, 1);
        }
    }
    return 1;
}

/* go to event script n by how many fighters are inside a box */
int func_0032C490(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short no;
    unsigned short k;
    short y0;
    short y1;
    short x0;
    short x1;
    unsigned short e;
    short w16;
    int i;
    FIGHTER *f;
    int n;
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
        f = func_0018A040(i);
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
                func_0032A850(o, no);
            }
        } else {
            if (n >= 1) {
                func_0032A850(o, no);
            }
        }
    } else {
        if (e) {
            if (n == 0) {
                func_0032A850(o, no);
            }
        } else {
            if (n >= 2) {
                func_0032A850(o, no);
            }
        }
    }
    return 7;
}

/* go to event script n when a fighter is level with x */
int func_0032C610(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short no;
    FIGHTER *f;
    int n;
    short v;
    short x;
    short y;
    int i;

    n = 0;
    no = *p++;
    v = *p++;
    for (i = 0; i < 4; i++) {
        f = func_0018A040(i);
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
        func_0032A850(o, no);
    }
    return 2;
}

/* go to event script n when the stage is shaking this way */
int func_0032C6F0(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short no;
    unsigned short k;

    no = *p++;
    k = *p++;
    if (D_0092F348 & 4) {
        if (D_0092EFD8.b6 == k) {
            func_0032A850(o, no);
        }
    }
    return 2;
}

/* go to event script n when effect m is ... */
int func_0032C740(unsigned short *p, SOBJ *o, TASK *t)
{
    unsigned short m;
    unsigned short no;
    int l4;
    int l0;

    no = *p++;
    m = *p++;
    if (func_00323B40(m, 1)) {
        func_0032A850(o, no);
    }
    return 2;
}

/* the event commands, by number */
int (*D_003D1720[61])(unsigned short *p, SOBJ *o, TASK *t) = {
    func_0032AC00,
    func_0032AC30,
    func_0032AC70,
    func_0032ACC0,
    func_0032ACD0,
    func_0032ACE0,
    func_0032ADD0,
    func_0032AE60,
    func_0032AE70,
    func_0032AED0,
    func_0032AEE0,
    func_0032AEF0,
    func_0032AF00,
    func_0032AF10,
    func_0032AF20,
    func_0032AF30,
    func_0032AF40,
    func_0032AF80,
    func_0032AFE0,
    func_0032AFF0,
    func_0032B120,
    func_0032B160,
    func_0032B190,
    func_0032B1D0,
    func_0032B210,
    func_0032B250,
    func_0032B290,
    func_0032B3C0,
    func_0032B3D0,
    func_0032B3E0,
    func_0032B490,
    func_0032B4B0,
    func_0032B4E0,
    func_0032B510,
    func_0032B580,
    func_0032B5E0,
    func_0032B640,
    func_0032B690,
    func_0032B6E0,
    func_0032B730,
    func_0032B7C0,
    func_0032B9C0,
    func_0032B9E0,
    func_0032BA20,
    func_0032BA40,
    func_0032BB30,
    func_0032BB50,
    func_0032BBD0,
    func_0032BD60,
    func_0032BE10,
    func_0032BE50,
    func_0032BF10,
    func_0032C010,
    func_0032C110,
    func_0032C1E0,
    func_0032C2E0,
    func_0032C3E0,
    func_0032C490,
    func_0032C610,
    func_0032C6F0,
    func_0032C740,
};
