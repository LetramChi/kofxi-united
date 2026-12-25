/* motion.c - a fighter's motion player: the script of each move, its frames, and the
 * effects and sounds it starts.
 * From kofxi-atomiswave's src/game/motion.c, the same game on another board. */
#include "game/kofxi.h"
#include "game/lib.h"
#define njAbs(n) ((float)game_fabsf((float)(n)))

/* a task of the game's scheduler: its work area at 16 */
typedef struct {
    int unk[4];
    void *work;
} TASK;

/* the motion a fighter is playing (at 616 in the fighter) */
typedef struct {
    int l0;                    /* 0: the script, where it is (from the table) */
    int l4;                    /* 4: where it loops to */
    int l8;                    /* 8: flags */
    unsigned short w12;         /* 12: the motion */
    unsigned short w14;         /* 14: flags */
    unsigned short w16;         /* 16 */
    unsigned char b18[2];       /* 18: frames into the step, loops */
    unsigned char b20;          /* 20: frames of the step */
    unsigned char b21;          /* 21: the step's length */
    unsigned char a22[10];      /* 22 */
    unsigned short w32;         /* 32 */
    unsigned char b34;          /* 34 */
    char pad35[1];
} ANIM;

/* how the fighter moves (at the start of the fighter) */
typedef struct {
    short w0;                   /* 0: x */
    short w2;                   /* 2: y */
    char unk4[6];
    short w10;                  /* 10: x the frame before */
    short w12;                  /* 12: y the frame before */
    short w14;                  /* 14 */
    short w16;                  /* 16 */
    short w18;                  /* 18 */
    short w20;                  /* 20 */
    char unk22[2];
    int l24;                   /* 24: speed x */
    int l28;                   /* 28: speed y */
    int l32;                   /* 32: acceleration x */
    int l36;                   /* 36: acceleration y */
    int l40;                   /* 40 */
    int l44;                   /* 44 */
    unsigned char b48;          /* 48: x set by the motion */
    unsigned char b49;          /* 49: y set by the motion */
    char unk50[2];
    int l52;                   /* 52 */
    int l56;                   /* 56 */
    short w60;                  /* 60: x at the start */
    short w62;                  /* 62: y at the start */
    int l64;                   /* 64 */
    int l68;                   /* 68 */
    int l72;                   /* 72: x, the fraction */
    int l76;                   /* 76: y, the fraction */
    int l80;                   /* 80 */
    int l84;                   /* 84 */
    short w88;                  /* 88 */
    short w90;                  /* 90 */
    int l92;                   /* 92 */
    int l96;                   /* 96 */
    char unk100[4];
    int l104;                  /* 104 */
    int l108;                  /* 108 */
    unsigned char b112;         /* 112 */
    char unk113[3];
    int l116;                  /* 116 */
    char unk120[20];
} MOVE;

/* a part's turn: the angle and its speeds (what a part command sets) */
typedef struct {
    float f0;                   /* 0: angle x */
    float f4;                   /* 4: angle y */
    int l8;                    /* 8: speed x */
    int l12;                   /* 12: speed y */
    int l16;                   /* 16: acceleration x */
    int l20;                   /* 20: acceleration y */
} TURN;

/* a part's colour: how it is set, the colour, its fades */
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

/* a box of the fighter's body (10 bytes) */
typedef struct {
    short w0;                   /* 0: x */
    short w2;                   /* 2: y */
    unsigned char b4;           /* 4 */
    unsigned char b5;           /* 5 */
    unsigned char b6;           /* 6 */
    unsigned char b7;           /* 7 */
    unsigned char b8;           /* 8 */
    char b9;                    /* 9 */
} HIT;

/* what the motion moves (at 788 in the fighter) */
typedef struct {
    HIT h[7];                   /* 0: the boxes */
    char unk70[68];
    unsigned char b138;         /* 138 */
    char unk139[1];
    unsigned char b140;         /* 140 */
    unsigned char b141;         /* 141 */
    unsigned char b142;         /* 142 */
    char unk143[1];
    unsigned short w144;        /* 144 */
    char unk146[146];
    unsigned char b292;         /* 292 */
    char unk293[83];
} BODY;

/* a part the motion moves (40 bytes, three at 668 in the fighter) */
typedef struct {
    char unk0[8];
    short w8;                   /* 8 */
    char unk10[2];
    short w12;                  /* 12 */
    short w14;                  /* 14 */
    char unk16[1];
    unsigned char b17;          /* 17: in use */
    unsigned char b18;          /* 18 */
    char unk19[2];
    unsigned char b21;          /* 21 */
    char unk22[2];
    unsigned char b24;          /* 24: its command */
    char unk25[15];
} PART;

typedef struct OBJ OBJ;
struct OBJ {
    char unk0[140];
    unsigned char b140;         /* 140 */
    char unk141[79];
    unsigned int l220;         /* 220: the player */
    char unk224[10];
    short w234;                 /* 234: the character */
    char unk236[380];
    ANIM anim;                  /* 616 */
    char unk652[16];
    PART part[3];               /* 668 */
    BODY body;                  /* 788 */
    int fl[3];                 /* 1164: flags */
    int fl2[3];                /* 1176: more flags */
    char unk1188[360];
};

/* a text queued for this frame */
typedef struct {
    int l0;
    int l4;
    short w8;
    short w10;
} TEXT;

/* a sprite queued for this frame */
typedef struct {
    int l0;
    int l4;
    int l8;
    int l12;
    int l16;
} SPR;

typedef struct {
    SPR *l0;
    int l4;
} DRAW;

void func_0015C870(int a, int b, ...);
void func_0014E3F0(int a, int b);
int *func_0018D7C0(unsigned short ch);
unsigned short func_0018ADE0(unsigned int pl);
OBJ *func_0018A010(unsigned int pl);

extern int D_009BDA70;
extern unsigned int D_009B6DC0;
typedef struct {
    char p0[0x78];
    TASK *t[3];                  /* each member's task */
    char p1[0x248 - 0x84];
} PTASK;
extern PTASK teams[];
/* the stage's edges */
typedef struct {
    short left;
    short right;
    char unk4[32];
    short x;                    /* 36: the camera */
    short y;                    /* 38 */
} EDGES;

/* who is at the stage's edges */
typedef struct {
    unsigned int left;
    unsigned int right;
} ATEDGE;

/* the floor */
typedef struct {
    short y; short z;
} FLOOR;

extern EDGES D_009BDB1C;
extern FLOOR D_0092F11A;
char func_0031F480(void);
extern OBJ *player_table[];
extern unsigned short D_00361D00[];
extern unsigned short D_00361CF8[];
extern int (*D_00361DA0[])(short *p, MOVE *m, unsigned char n);
void syMemSet(void *p, int v, int n);
float f_8C095110(short v);
float func_001A0630(int v);
int func_00161010(int a, int b);
extern int (*D_00361D20[])(short *p, void *c, unsigned char n);
void func_0015C5B0(OBJ *o);

unsigned short *func_0018E360(unsigned short ch, int n, unsigned char m);
void func_00193E90(BODY *b);
void func_00193E80(BODY *b);
void func_0012FDF0(unsigned int pl, int on);

int func_0015EFF0(ANIM *a, int *tbl);
int func_0015F340(OBJ *o, int x);

/* the file's variables, in the order they have in RAM (8C217924-8C217998) */
/* what is put down in a frame: how many, then each */
typedef struct {
    unsigned char n;
    TEXT e[4];
} TEXTQ;
typedef struct {
    unsigned char n;
    DRAW e[4];
} DRAWQ;
TEXTQ D_009B44D0;
DRAWQ D_009B44A0;
short D_009B4510;                       /* the shake this frame */
short D_009B4508;
ATEDGE D_009B4528;

/* the next word of a script */
unsigned short func_0015ED00(unsigned short **pp)
{
    unsigned short v;

    v = *(*pp)++;
    return v;
}

void func_0015ED20(ANIM *a)
{
    a->b18[0] = 0;
    a->b18[1] = 0;
    a->b20 = 0;
    a->b21 = 0;
    a->a22[0] = 0;
    a->a22[1] = 0;
    a->a22[2] = 0;
    a->a22[3] = 0;
    a->a22[4] = 0;
    a->a22[5] = 0;
    a->a22[6] = 0;
    a->a22[7] = 0;
    a->a22[8] = 0;
    a->a22[9] = 0;
    a->w14 = 0;
    a->w16 = 0;
    return;
}

void func_0015ED70(ANIM *a)
{
    a->l0 = 0;
    a->l4 = 0;
    a->l8 = 0;
    a->w12 = 0;
    a->b34 = 0;
    a->w32 = 0xFFFF;
    func_0015ED20(a);
    return;
}

/* queue a text */
int func_0015ED90(int a, int b, short c, short d)
{
    unsigned char n;

    n = D_009B44D0.n;
    D_009B44D0.e[n].l0 = a;
    D_009B44D0.e[n].l4 = b;
    D_009B44D0.e[n].w8 = c;
    D_009B44D0.e[n].w10 = d;
    D_009B44D0.n++;
    return 0;
}

int func_0015EE00(OBJ *o)
{
    D_009B44D0.n = 0;
    return 0;
}

/* draw the queued texts */
int func_0015EE10(int *w)
{
    int i;
    TEXT *e;
    unsigned short t1764;
    for (i = 0; i < D_009B44D0.n; i++) {
        e = &D_009B44D0.e[i];
        t1764 = e->l4;
        func_0015C870(t1764, e->l0, e->w8, e->w10);
    }

    D_009B44D0.n = 0;
    return 0;
}

/* queue a sprite */
int func_0015EE90(SPR *a, int b)
{
    unsigned char n;

    n = D_009B44A0.n;
    D_009B44A0.e[n].l0 = a;
    D_009B44A0.e[n].l4 = b;
    D_009B44A0.n++;
    return 0;
}

int func_0015EEE0(OBJ *o)
{
    D_009B44A0.n = 0;
    return 0;
}

/* draw the queued sprites */
int func_0015EEF0(OBJ *o)
{
    int i;
    DRAW *e;

    for (i = 0; i < D_009B44A0.n; i++) {
        e = &D_009B44A0.e[i];
        func_0014E3F0(e->l4, e->l0->l16);
    }
    D_009B44A0.n = 0;
    return 0;
}

/* ask for motion m */
int func_0015EF60(short m, ANIM *a)
{
    a->w12 = m;
    a->l8 |= 8;
    return 0;
}

/* each frame: start the motion asked for, then play */
int func_0015EF80(OBJ *o, int x)
{
    ANIM *a;

    a = &o->anim;
    if (a->l8 & 8) {
        func_0015EFF0(a, func_0018D7C0(o->w234));
    }
    func_0015F340(o, x);
    return 0;
}

/* start motion a->w12 of the character's table */
int func_0015EFF0(ANIM *a, int *tbl)
{
    unsigned short n;
    int p;

    n = *tbl;
    if (!(a->l8 & 0x49200) && n >= a->w12) {
        p = a->w12 * 4;
        p += (int)tbl;
        D_009B44D0.n = 0;
        a->l0 = ((int *)p)[1];
        a->l4 = a->l0;
        a->l8 = a->l8 & (~0x880);
        func_0015ED20(a);
        return 1;
    }
    return -1;
}

int func_0015F070(ANIM *a, int on)
{
    if (on) {
        a->w14 |= 64;
    } else {
        a->w14 &= 64;
    }
    return 0;
}

/* the guard and hold flags from the buttons */
int func_0015F0A0(OBJ *o, ANIM *x)
{
    unsigned short w;
    short w12;
    OBJ *p;
    ANIM *a;
    int l0;

    a = &o->anim;
    w = func_0018ADE0(o->l220);
    if (w & 8192) {
        if (w & 1024) {
            o->fl2[0] &= ~0x04000000;
        } else {
            o->fl2[0] |= 0x04000000;
        }
    } else {
        o->fl2[0] &= ~0x04000000;
    }
    if (o->l220 & 768) {
        w = func_0018ADE0(o->l220);
        if (w & 32) {
            if (w & 4) {
                o->fl2[0] &= ~0x02000000;
            } else {
                o->fl2[0] |= 0x02000000;
            }
        } else {
            o->fl2[0] &= ~0x02000000;
        }
    } else if (o->l220 & 0x01E5BC00) {
        if (!*(short *)&x->w32) {
            o->fl2[0] &= ~0x02000000;
        } else if (!(o->fl2[0] & 0x02000000)) {
            p = func_0018A010(o->l220);
            w = func_0018ADE0(p->l220);
            if (!(w & 32)) {
                o->fl2[0] |= 0x02000000;
            }
        }
    } else {
        o->fl2[0] &= ~0x02000000;
    }
    if (o->l220 & 768) {
        w = func_0018ADE0(o->l220);
    } else if (o->l220 & 0x01E5BC00) {
        p = func_0018A010(o->l220);
        w = func_0018ADE0(p->l220);
        w |= func_0018ADE0(o->l220);
    } else {
        w = 0;
    }
    a->l8 &= ~0x3000;
    if (o->fl2[0] & 0x04000000 && w & 8192) {
        a->l8 |= 0x3000;
    } else if (o->fl2[0] & 0x02000000 && w & 32) {
        a->l8 |= 0x3000;
    } else {
        w = func_0018ADE0(o->l220);
        if (w & 512) {
            if (D_009BDA70 & 3) {
                a->l8 |= 0x3000;
            }
        }
    }
    return 0;
}

/* play a frame of the motion */
int func_0015F340(OBJ *o, int x)
{
    ANIM *a;
    int l16;
    int l12;
    unsigned short *p;
    unsigned int v;
    BODY *b;

    a = &o->anim;
    a->l8 &= ~48;
    func_0015EE00(o);
    func_0015EEE0(o);
    if (!(a->l8 & 0x49200)) {
        if (!(a->l8 & 0x200000)) {
            a->a22[3] &= 114;
            b = &o->body;
            if (a->w32 != 0xFFFF) {
                p = func_0018E360(o->w234, 1, a->w32);
                if (!p) {
                    p = D_00361D00;
                }
                v = p[0];
                b->h[4].b4 = v >> 8;
                b->h[4].b6 = v;
                b->h[4].b5 = 0;
                v = p[1];
                b->h[4].w0 = (char)(unsigned char)(v >> 8);
                b->h[4].w2 = (char)(unsigned char)v;
                b->h[4].w0 <<= 1;
                b->h[4].w2 <<= 1;
                v = p[2];
                b->h[4].b7 = v >> 8;
                b->h[4].b8 = v;
                b->h[4].b9 = a->w32;
            } else if (b->h[4].b9 >= 0) {
                if (b->h[4].b9 <= 3) {
                    a->a22[7] &= 239;
                    b->b138 &= 239;
                }
            }
            if (a->b20 >= a->b21) {
                if (a->l8 & 8) {
                    func_00193E90(&o->body);
                    a->b20 = 0;
                    a->b18[0] = 0;
                    if (a->w14 & 0xC000) {
                        a->b18[0] = 0;
                        a->b18[1]++;
                    }
                    a->l8 &= ~8;
                    a->l8 |= 16;
                    o->fl[2] &= 0xFF81FFFF;
                } else {
                    a->b20 = 0;
                    a->b18[0]++;
                    if (a->w14 & 0xC000) {
                        a->b18[0] = 0;
                        a->b18[1]++;
                    }
                }
                a->l8 |= 32;
                func_0015F6D0(a, func_0018D7C0(o->w234), o->part, o->unk0, &o->body, x, o);
                func_00193E80(&o->body);
            }
            if (a->w32 != 0xFFFF) {
                a->w32 = 0xFFFF;
                a->a22[7] |= 16;
                b->b138 |= a->a22[7] & 16;
            }
            if ((a->b34 ^ a->a22[5]) & 32) {
                if (a->a22[5] & 32) {
                    func_0012FDF0(o->l220, 1);
                } else {
                    func_0012FDF0(o->l220, 0);
                }
            }
            a->b34 = a->a22[5];
            if (a->w14 & 64) {
                a->b20 += 5;
            } else {
                a->b20++;
            }
            if (o->fl[2] & 0x08000000) {
                a->l8 |= 0x200000;
            }
        } else {
            a->l8 &= ~0x200000;
        }
    }
    if (a->w14 & 0xC000 && a->b20 >= a->b21) {
        a->w14 |= 128;
        if ((a->w14 & 0xC000) == 0xC000) {
            a->l8 |= 2176;
        }
    } else {
        a->w14 &= 0xFF7F;
    }
    return 0;
}

/* read the next step of the script: its length, flags, parts, boxes, commands */
int func_0015F6D0(ANIM *a, int *tbl, PART *part, MOVE *mv, BODY *body, int x, OBJ *o2)
{
    unsigned char *p;
    int i;
    int l44;
    int cont;
    unsigned int v;
    unsigned char m;
    char b34;
    short w32;
    int l28;
    PART *e;
    int l20;
    unsigned char s19;
    unsigned char s18;
    short w16;
    short w14;
    short w12;
    unsigned int l8;
    unsigned char b7;
    char b6;
    short w4;
    unsigned short *q;

    a->w14 = 0;
    a->w16 = 0;
    p = (unsigned char *)tbl + a->l0;
    a->b21 = *p++;
    v = *p++;
    a->w14 |= v << 8 & 0xE000;
    if (a->w14 & 8192) {
        a->l4 = a->l0;
    }
    a->a22[0] = *p++;
    a->a22[1] = *p++;
    a->a22[2] = *p++;
    a->a22[3] = *p++;
    a->a22[4] = *p++;
    a->a22[5] = *p++;
    a->a22[6] = *p++;
    a->a22[7] = *p++;
    a->a22[8] = *p++;
    a->a22[9] = *p++;
    m = 1;
    if (a->a22[8] & 16) {
        m |= 2;
    }
    if (a->a22[8] & 32) {
        m |= 4;
    }
    for (i = 0; i < 3; i++) {
        e = &part[i];
        e->b17 = 0;
        if (m & (1 << i)) {
            e->b17 = 1;
            e->b21 = 0;
            v = *(unsigned short *)p;
            p += 2;
            e->b18 = 0;
            e->b18 |= v >> 10 & 3;
            e->b18 |= (v >> 12 & 15) << 4;
            e->w12 = 0;
            e->w12 |= v & 1023;
            if (e->w12 & 512) {
                e->w12 |= 0xFC00;
            }
            v = *(unsigned short *)p;
            p += 2;
            e->w14 = 0;
            e->w14 |= v & 1023;
            if (e->w14 & 512) {
                e->w14 |= 0xFC00;
            }
            e->w14 *= -1;
            v = *(unsigned short *)p;
            p += 2;
            e->b21 |= v >> 10 & 3;
            e->b24 = v >> 12 & 15;
            e->w8 = v & 1023;
        }
    }
    a->w16 = *(unsigned short *)p;
    p += 2;
    for (i = 0; i < 4; i++) {
        if (a->a22[6] & 1 << i) {
            v = func_0015ED00((unsigned short **)&p);
            body->h[i].b4 = v >> 8 & 127;
            body->h[i].b5 = (v >> 15 & 1) << 2;
            body->h[i].b6 = v & 63;
            body->h[i].b5 |= v >> 6 & 3;
            v = *(unsigned short *)p;
            p += 2;
            body->h[i].w0 = (char)(unsigned char)(v >> 8);
            body->h[i].w2 = (char)(unsigned char)v;
            body->h[i].w0 <<= 1;
            body->h[i].w2 <<= 1;
            v = *(unsigned short *)p;
            p += 2;
            body->h[i].b7 = v >> 8;
            body->h[i].b8 = v;
            body->h[i].b9 = -1;
        }
    }
    for (i = 4; i < 6; i++) {
        if (a->a22[6] & 1 << i) {
            v = *(unsigned short *)p;
            p += 2;
            body->h[i].b4 = v >> 8;
            body->h[i].b6 = v;
            body->h[i].b5 = 0;
            v = *(unsigned short *)p;
            p += 2;
            body->h[i].w0 = (char)(unsigned char)(v >> 8);
            body->h[i].w2 = (char)(unsigned char)v;
            body->h[i].w0 <<= 1;
            body->h[i].w2 <<= 1;
            v = *(unsigned short *)p;
            p += 2;
            body->h[i].b7 = v >> 8;
            body->h[i].b8 = v;
            body->h[i].b9 = -1;
        }
    }
    for (i = 0; i < 3; i++) {
        e = &part[i];
        if (e->b17) {
            if (a->l8 & 384) {
                p += D_00361D20[e->b24]((short *)p, &e->b24, 0);
            } else {
                p += D_00361D20[e->b24]((short *)p, &e->b24, 1);
            }
        }
    }
    s18 = (a->w16 & 240) >> 4;
    s19 = (a->w16 >> 0) & 15;
    if (a->l8 & 18432) {
        p += D_00361DA0[s18]((short *)p, mv, 0);
        p += D_00361DA0[s19]((short *)p, mv, 0);
    } else {
        p += D_00361DA0[s18]((short *)p, mv, 1);
        p += D_00361DA0[s19]((short *)p, mv, 2);
    }
    if (a->w16 & 16384) {
        cont = 1;
        while (cont) {
            v = *(unsigned short *)p;
            p += 2;
            w16 = (v & 0xFF00) >> 7;
            w14 = (unsigned char)v << 1;
            v = *(unsigned short *)p;
            p += 2;
            w16 |= (v & 0x8000) >> 15;
            w14 |= (v & 16384) >> 14;
            if (w16 & 256) {
                w16 |= 0xFF00;
            }
            if (w14 & 256) {
                w14 |= 0xFF00;
            }
            func_0015ED90(x, v, w16 << 1, w14 << 1);
            if (v & 8192) {
                cont = 1;
            } else {
                cont = 0;
            }
        }
    }
    if (a->w16 & 0x8000) {
        cont = 1;
        while (cont) {
            l8 = *(unsigned short *)p;
            p += 2;
            v = *(unsigned short *)p;
            p += 2;
            l8 |= v << 16;
            func_0015EE90((SPR *)x, l8);
            if (v & 0x8000) {
                cont = 1;
            } else {
                cont = 0;
            }
        }
    }
    func_0015C5B0(o2);
    b7 = a->a22[0] & 7;
    q = func_0018E360(o2->w234, 0, b7);
    if (!q) {
        q = D_00361CF8;
    }
    v = q[0];
    body->h[6].b4 = v >> 8;
    body->h[6].b6 = 0;
    v = q[1];
    body->h[6].w0 = (char)(unsigned char)(v >> 8);
    body->h[6].w2 = (char)(unsigned char)v;
    body->h[6].w0 <<= 1;
    body->h[6].w2 <<= 1;
    v = q[2];
    body->h[6].b7 = v >> 8;
    body->h[6].b8 = v;
    if (a->w14 & 0xC000) {
        if ((a->w14 & 0xC000) == 0x8000) {
            a->l4 = a->l0;
        }
        a->l0 = a->l4;
    } else {
        a->l0 = p - (unsigned char *)tbl;
    }
    body->b138 = a->a22[7] & 63;
    body->b138 |= a->a22[5] & 192;
    body->b141 = a->a22[5] >> 6 & 3;
    body->b141 |= a->a22[8] >> 4 & 12;
    body->b140 = a->a22[2];
    body->b142 = a->a22[5] & 15;
    if (a->a22[5] & 16) {
        body->w144 |= 8;
    } else {
        body->w144 &= 0xFFF7;
    }
    if (a->a22[9] & 16) {
        body->w144 |= 64;
    } else {
        body->w144 &= 0xFFBF;
    }
    if (o2->fl2[0] & 16384) {
        if (a->a22[3] & 2) {
            o2->fl2[1] &= ~0x20000;
        } else {
            o2->fl2[1] |= 0x20000;
        }
    } else {
        o2->fl2[1] &= ~0x20000;
    }
    if (a->a22[3] & 2) {
        o2->fl2[0] |= 16384;
    } else {
        o2->fl2[0] &= ~16384;
    }
    o2->fl2[1] &= ~0xC00;
    if (a->a22[0] & 128) {
        o2->fl2[1] |= 1024;
    }
    if (a->a22[0] & 8) {
        o2->fl2[1] |= 2048;
    }
    if (a->a22[3] & 64) {
        for (i = 0; i < 6; i++) {
            body->h[i].b5 |= 32;
        }
    } else {
        for (i = 0; i < 6; i++) {
            body->h[i].b5 &= 223;
        }
    }
    if (a->a22[3] & 1) {
        o2->b140 ^= 2;
    }
    return 0;
}

/* whether the motion is over */
int func_001601A0(ANIM *a)
{
    if (a->w14 & 128) {
        return 1;
    }
    return 0;
}

/* whether the motion moved to its next step this frame */
int func_001601B0(ANIM *a)
{
    if (a->l8 & 32) {
        return 1;
    }
    return 0;
}

/* the movement commands of a step: each reads its words and says how many bytes it took */
int func_001609D0(short *p, MOVE *m, unsigned char n)
{
    return 0;
}

/* stop */
int func_001609E0(short *p, MOVE *m, unsigned char n)
{
    switch (n) {
    case 1:
        m->l40 = 0;
        m->l24 = 0;
        m->l32 = 0;
        m->l64 = 0;
        m->l52 = 0;
        m->b48 = 1;
        break;
    case 2:
        m->l44 = 0;
        m->l28 = 0;
        m->l36 = 0;
        m->l68 = 0;
        m->l56 = 0;
        m->b49 = 1;
        break;
    }
    return 0;
}

/* move by so much */
int func_00160A40(short *p, MOVE *m, unsigned char n)
{
    short v;

    v = *p;
    switch (n) {
    case 1:
        m->l40 = v;
        m->l24 = 0;
        m->l32 = 0;
        m->l64 = 0;
        m->l52 = 0;
        m->b48 = 1;
        break;
    case 2:
        m->l44 = v;
        m->l28 = 0;
        m->l36 = 0;
        m->l68 = 0;
        m->l56 = 0;
        m->b49 = 1;
        break;
    }
    return 2;
}

/* move at a speed */
int func_00160AC0(short *p, MOVE *m, unsigned char n)
{
    int v;

    v = *p;
    switch (n) {
    case 1:
        m->l40 = 0;
        m->l24 = v << 8;
        m->l32 = 0;
        m->l64 = 0;
        m->l52 = 0;
        m->b48 = 1;
        break;
    case 2:
        m->l44 = 0;
        m->l28 = v << 8;
        m->l36 = 0;
        m->l68 = 0;
        m->l56 = 0;
        m->b49 = 1;
        break;
    }
    return 2;
}

/* move at a speed, with an acceleration */
int func_00160B30(short *p, MOVE *m, unsigned char n)
{
    int v;
    int a;

    v = *p++;
    a = *p;
    switch (n) {
    case 1:
        m->l40 = 0;
        m->l24 = v << 8;
        m->l32 = a << 4;
        m->l64 = 0;
        m->l52 = 0;
        m->b48 = 1;
        break;
    case 2:
        m->l44 = 0;
        m->l28 = v << 8;
        m->l36 = a << 4;
        m->l68 = 0;
        m->l56 = 0;
        m->b49 = 1;
        break;
    }
    return 4;
}

/* change the acceleration (SNK clears the x term for y too) */
int func_00160BB0(short *p, MOVE *m, unsigned char n)
{
    int a;

    a = *p;
    switch (n) {
    case 1:
        m->l40 = 0;
        m->l32 = a << 4;
        m->l64 = 0;
        m->l52 = 0;
        m->b48 = 1;
        break;
    case 2:
        m->l44 = 0;
        m->l36 = a << 4;
        m->l64 = 0;
        m->l56 = 0;
        m->b49 = 1;
        break;
    }
    return 2;
}

/* move at a speed toward a point */
int func_00160C20(short *p, MOVE *m, unsigned char n)
{
    int v;

    v = *p++;
    switch (n) {
    case 1:
        m->l40 = 0;
        m->l24 = v << 8;
        m->l32 = 0;
        m->l64 = 0;
        m->l52 = (unsigned short)*p << 1;
        m->b48 = 2;
        m->l24 = func_00161010(m->l24, m->l52);
        break;
    case 2:
        m->l44 = 0;
        m->l28 = v << 8;
        m->l36 = 0;
        m->l68 = 0;
        m->l56 = (unsigned short)*p << 1;
        m->b49 = 2;
        m->l28 = func_00161010(m->l28, m->l56);
        break;
    }
    return 4;
}

int func_00160CD0(short *p, MOVE *m, unsigned char n)
{
    short v;

    v = *p++;
    switch (n) {
    case 1:
        m->l40 = 0;
        m->l24 = 0;
        m->l32 = 0;
        m->l64 = v;
        m->l52 = 0;
        m->b48 = 4;
        break;
    case 2:
        m->l44 = 0;
        m->l28 = 0;
        m->l36 = 0;
        m->l68 = v;
        m->l56 = 0;
        m->b49 = 4;
        break;
    }
    return 2;
}

int func_00160D50(short *p, MOVE *m, unsigned char n)
{
    short v;

    v = *p++;
    switch (n) {
    case 1:
        m->l40 = 0;
        m->l24 = 0;
        m->l32 = 0;
        m->l64 = v;
        m->l52 = 0;
        m->b48 = 8;
        break;
    case 2:
        m->l44 = 0;
        m->l28 = 0;
        m->l36 = 0;
        m->l68 = v;
        m->l56 = 0;
        m->b49 = 8;
        break;
    }
    return 2;
}

int func_00160DD0(short *p, MOVE *m, unsigned char n)
{
    short v;

    v = *p++;
    switch (n) {
    case 1:
        m->l40 = v >> 8;
        m->l24 = 0;
        m->l32 = 0;
        m->l64 = 0;
        m->l52 = 0;
        m->b48 = 1;
        break;
    case 2:
        m->l44 = v >> 8;
        m->l28 = 0;
        m->l36 = 0;
        m->l68 = 0;
        m->l56 = 0;
        m->b49 = 1;
        break;
    }
    return 2;
}

int func_00160E50(short *p, MOVE *m, unsigned char n)
{
    int v;
    int d;

    v = *p++;
    d = *p;
    switch (n) {
    case 1:
        m->l40 = 0;
        m->l24 = v << 8;
        m->l32 = 0;
        m->l64 = 0;
        m->l52 = 0;
        m->b48 = 16;
        m->w88 = d >> 8;
        m->l92 = 0;
        break;
    case 2:
        m->l44 = 0;
        m->l28 = v << 8;
        m->l36 = 0;
        m->l68 = 0;
        m->l56 = 0;
        m->b49 = 16;
        m->w90 = d >> 8;
        m->l96 = 0;
        break;
    }
    return 4;
}

int func_00160EE0(short *p, MOVE *m, unsigned char n)
{
    int v;
    int a;
    int d;

    v = *p++;
    a = *p++;
    d = *p;
    switch (n) {
    case 1:
        m->l40 = 0;
        m->l24 = v << 8;
        m->l32 = a << 4;
        m->l64 = 0;
        m->l52 = 0;
        m->b48 = 16;
        m->w88 = d >> 8;
        m->l92 = 0;
        break;
    case 2:
        m->l44 = 0;
        m->l28 = v << 8;
        m->l36 = a << 4;
        m->l68 = 0;
        m->l56 = 0;
        m->b49 = 16;
        m->w90 = d >> 8;
        m->l96 = 0;
        break;
    }
    return 6;
}

/* run one movement command by hand */
int func_00160F80(unsigned char n, unsigned short c, unsigned short a, unsigned short b, MOVE *m)
{
    short buf[2];

    buf[0] = a;
    buf[1] = b;
    D_00361DA0[c & 15](buf, m, n);
    return -1;
}

void func_00160FD0(MOVE *m)
{
    syMemSet(m, 0, 140);
}

/* place the fighter */
void func_00160FE0(MOVE *m, short x, short y)
{
    m->w60 = x;
    m->w62 = y;
    m->w0 = m->w60;
    m->w2 = m->w62;
    m->l72 = 0;
    m->l76 = 0;
    return;
}

/* a * b in 16.16 fixed point */
int func_00161010(int a, int b)
{
    int l8;                     /* an int among longs: SHC then loads b again for each product */
    unsigned int l4;
    unsigned int l0;

    l8 = (a >> 16) * b;
    l4 = (unsigned char)(a >> 8) * b;
    l0 = (unsigned char)a * b;
    return l8 + (l4 >> 8) + (l0 >> 16);
}

/* move the fighter by its speeds */
void func_00161040(MOVE *m, ANIM *a, unsigned char f)
{
    int pos;
    unsigned char d;
    char sgn;
    short w0;

    d = f & 3;
    d ^= f >> 6 & 3;
    if (m->b48 & 16) {
        pos = m->w0 << 16;
        pos += m->l72;
        if (m->w88 < 0) {
            sgn = -1;
        } else {
            sgn = 1;
        }
        if (d & 2) {
            pos += 2 * m->l24 * sgn;
        } else {
            pos -= 2 * m->l24 * sgn;
        }
        m->l92 += m->l24 * sgn;
        if (njAbs(m->w88) < njAbs(m->l92 / 65536)) {
            m->w88 = -m->w88;
        }
        m->l24 += m->l32;
    } else {
        if (d & 2) {
            m->w0 += m->l40 * 2;
        } else {
            m->w0 -= m->l40 * 2;
        }
        m->l40 = 0;
        pos = m->w0 << 16;
        pos += m->l72;
        if (d & 2) {
            pos += m->l24 * 2;
        } else {
            pos -= m->l24 * 2;
        }
        if (m->b48 & 2) {
            m->l24 = func_00161010(m->l24, m->l52);
        } else if (m->b48 & 1) {
            m->l24 += m->l32;
        }
    }
    m->l80 = 0;
    m->l72 = pos % 65536;
    m->w0 = pos / 65536;
    if (pos < 0 && m->l72 > 0) {
        m->l72 -= 65536;
    }
    if (m->b49 & 16) {
        pos = m->w2 << 16;
        pos += m->l76;
        if (m->w90 < 0) {
            sgn = -1;
        } else {
            sgn = 1;
        }
        if (d & 1) {
            pos += 2 * m->l28 * sgn;
        } else {
            pos -= 2 * m->l28 * sgn;
        }
        m->l96 += m->l28 * sgn;
        if (njAbs(m->w90) < njAbs(m->l96 / 65536)) {
            m->w90 = -m->w90;
        }
        m->l28 += m->l36;
    } else {
        if (d & 1) {
            m->w2 += m->l44 * 2;
        } else {
            m->w2 -= m->l44 * 2;
        }
        m->l44 = 0;
        pos = m->w2 << 16;
        pos += m->l76;
        if (d & 1) {
            pos += m->l28 * 2;
        } else {
            pos -= m->l28 * 2;
        }
        if (m->b49 & 2) {
            m->l28 = func_00161010(m->l28, m->l56);
        } else if (m->b49 & 1) {
            m->l28 += m->l36;
        }
    }
    m->l84 = 0;
    m->l76 = pos % 65536;
    m->w2 = pos / 65536;
    if (m->b112) {
        m->l104 = func_00161010(m->l104, m->l116);
    } else {
        m->l104 += m->l108;
    }
}

/* each frame: keep the last place, move, and note where the motion put the fighter */
void func_001614A0(MOVE *m, ANIM *a, unsigned char f)
{
    int l0;

    m->w10 = m->w0;
    m->w12 = m->w2;
    if (!(a->l8 & 0x92400)) {
        func_00161040(m, a, f);
    }
    m->w14 = m->w0;
    m->w16 = m->w2;
    if (m->b48 & 3) {
        m->w60 = m->w0;
    }
    if (m->b49 & 3) {
        m->w62 = m->w2;
    }
    if (!(a->a22[9] & 128)) {
        m->w18 = m->w0;
    }
    if (!(a->a22[9] & 64)) {
        m->w20 = m->w2;
    }
}

/* the fighters held at a point: follow it */
void func_00161570(int x)
{
    unsigned int i;
    OBJ *o;
    MOVE *m;
    ANIM *a;

    for (i = 0; i < D_009B6DC0; i++) {
        o = player_table[i];
        m = (MOVE *)o;
        a = &o->anim;
        if (!(a->l8 & 0x92400)) {
            if (m->b48 & 4) {
                if (o->b140 & 2) {
                    m->w0 = m->w60 + m->l64 * 2;
                } else {
                    m->w0 = m->w60 - m->l64 * 2;
                }
            }
            if (m->b49 & 4) {
                if (o->b140 & 1) {
                    m->w2 = m->w62 + m->l68 * 2;
                } else {
                    m->w2 = m->w62 - m->l68 * 2;
                }
            }
        }
        m->w14 = m->w0;
        m->w16 = m->w2;
    }
}

typedef struct { short w0; short w2; char p4[24]; int l28; char p32[4]; int l36; char p40[40]; int l80; int l84; char p88[52]; unsigned char b140; char p141[79]; unsigned int l220; } FTRPOS;
/* keep the fighters inside the stage and above the floor */
void func_00161680(int x)
{
    int i;
    int j;
    TASK *t;
    FTRPOS *o;
    unsigned char b11;
    unsigned char b10;
    short w8;
    unsigned int l4;
    unsigned int l0;
    i = 0;
    j = 0;
    b10 = 0;
    l4 = 0;
    l0 = 0;
    b11 = func_0031F480();
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            if (teams[i].t[j]) {
                t = teams[i].t[j];
                o = t->work;
                if (!(b11 & 8)) {
                    if (!(o->b140 & 32)) {
                        if (o->w0 <= D_009BDB1C.left) {
                            o->l80 = D_009BDB1C.left - o->w0;
                            o->w0 = D_009BDB1C.left;
                            b10 |= 1;
                            if (!D_009B4528.left) {
                                D_009B4528.left = o->l220;
                            }
                            if (!l4) {
                                l4 = o->l220;
                            }
                        } else if (o->w0 >= D_009BDB1C.right) {
                            o->l80 = D_009BDB1C.right - o->w0;
                            o->w0 = D_009BDB1C.right;
                            b10 |= 2;
                            if (!D_009B4528.right) {
                                D_009B4528.right = o->l220;
                            }
                            if (!l0) {
                                l0 = o->l220;
                            }
                        } else {
                            if (D_009B4528.left == o->l220) {
                                D_009B4528.left = l4;
                            }
                            if (D_009B4528.right == o->l220) {
                                D_009B4528.right = l0;
                            }
                        }
                    }
                }
                if (!(o->b140 & 16)) {
                    if (o->l28 || o->l36) {
                        if (o->w2 >= D_0092F11A.y) {
                            o->l84 = D_0092F11A.y - o->w2;
                            o->w2 = D_0092F11A.y;
                        }
                    }
                }
            }
        }
    }
    if (!(b10 & 1)) {
        D_009B4528.left = 0;
    }
    if (!(b10 & 2)) {
        D_009B4528.right = 0;
    }
}

/* whether each fighter is high: was, and is now */
void func_001618E0(unsigned char x)
{
    int l44;
    int l40;
    int i;
    int j;
    TASK *t;
    OBJ *o;
    int l20;
    int l16;
    char b15;
    char b14;
    short w12;
    int l8;
    int l4;
    int l0;

    i = 0;
    j = 0;
    l0 = 0;
    b15 = func_0031F480();
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            if (((PTASK *)teams)[i].t[j]) {
                t = ((PTASK *)teams)[i].t[j];
                o = t->work;
                if (o->fl[1] & 8192) {
                    o->fl[1] |= 4096;
                } else {
                    o->fl[1] &= ~4096;
                }
                if (((MOVE *)o)->w2 < 672) {
                    o->fl[1] |= 8192;
                } else {
                    o->fl[1] &= ~8192;
                }
            }
        }
    }
}

/* a shake (of the screen or a fighter) */
typedef struct {
    short w0;                   /* 0: frames left */
    short w2;                   /* 2: x */
    short w4;                   /* 4: y */
    char pad6[2];
    int l8;                    /* 8: x now */
    int l12;                   /* 12: y now */
} SHAKE;

void func_001619B0(SHAKE *s)
{
    s->w0 = 0;
    s->w2 = 0;
    s->w4 = 0;
    s->l8 = 0;
    s->l12 = 0;
}

void func_001619D0(SHAKE *s, int k)
{
    switch (k) {
    case 0:
        s->w0 = 20;
        s->w2 = -1;
        s->w4 = 0;
        break;
    case 1:
        s->w0 = 20;
        s->w2 = -1;
        s->w4 = 0;
        break;
    case 2:
        s->w0 = 20;
        s->w2 = -2;
        s->w4 = 0;
        break;
    }
    s->l8 = 0;
    s->l12 = 0;
}

/* a frame of the shake: on every other frame */
void func_00161A40(SHAKE *s)
{
    if (s->w0) {
        if (s->w0 % 2) {
            s->l8 = s->w2;
            s->l12 = s->w4;
        } else {
            s->l8 = 0;
            s->l12 = 0;
        }
        s->w0--;
    } else {
        s->l8 = 0;
        s->l12 = 0;
    }
    return;
}

extern EDGES D_009BDAFC;

/* move every fighter and the camera by the shake */
void func_00161AB0(int x)
{
    unsigned int i;
    OBJ *o;
    MOVE *m;

    if (D_009B4510 != 0 || D_009B4508 != 0) {
        for (i = 0; i < D_009B6DC0; i++) {
            o = player_table[i];
            m = (MOVE *)o;
            m->w0 += D_009B4510;
            m->w2 += D_009B4508;
            m->w18 += D_009B4510;
            m->w20 += D_009B4508;
            m->w14 = m->w0;
            m->w16 = m->w2;
        }
        D_009BDAFC.x += D_009B4510;
        D_009BDAFC.y += D_009B4508;
    }
}

/* the same for the fighters on the ground, then no more shake */
void func_00161BB0(int x)
{
    unsigned int i;
    int l8;
    OBJ *o;
    MOVE *m;

    if (D_009B4510 != 0 || D_009B4508 != 0) {
        for (i = 0; i < D_009B6DC0; i++) {
            o = player_table[i];
            m = (MOVE *)o;
            if (!(o->l220 & 768)) {
                if (!(o->body.b292 & 128)) {
                    m->w0 += D_009B4510;
                    m->w2 += D_009B4508;
                    m->w18 += D_009B4510;
                    m->w20 += D_009B4508;
                    m->w14 = m->w0;
                    m->w16 = m->w2;
                }
            }
        }
    }
    D_009B4510 = 0;
    D_009B4508 = 0;
}

int func_00161CA0(short *p, MOVE *m, unsigned char n)
{
    return 0;
}

/* the part commands */
int func_00161CF0(short *p, TURN *t, unsigned char n)
{
    switch (n) {
    case 1:
        t->f0 = 1.0f;
        t->l8 = 0;
        t->l16 = 0;
        break;
    case 2:
        t->f4 = 1.0f;
        t->l12 = 0;
        t->l20 = 0;
        break;
    }
    return 0;
}

int func_00161DB0(short *p, TURN *t, unsigned char n)
{
    int v[2];

    v[0] = *p++;
    v[1] = *p;
    switch (n) {
    case 1:
        t->l8 = v[0] << 2;
        t->l16 = v[1] << 2;
        break;
    case 2:
        t->l12 = v[0] << 2;
        t->l20 = v[1] << 2;
        break;
    }
    return 4;
}

/* turn by the speeds */
void func_00161E10(TURN *t)
{
    t->f0 += func_001A0630(t->l8);
    t->l8 += t->l16;
    t->f4 += func_001A0630(t->l12);
    t->l12 += t->l20;
}

int func_00161CB0(short *p, TURN *t, unsigned char n)
{
    return 0;
}

int func_00161CC0(short *p, TURN *t, unsigned char n)
{
    return 2;
}

int func_00161CD0(short *p, TURN *t, unsigned char n)
{
    return 4;
}

/* run one part command by hand (SNK writes the second word over the first) */
short func_001601C0(unsigned short c, int a, unsigned int b, unsigned int d, void *t)
{
    unsigned int l4;
    short buf[4];

    buf[0] = a;
    buf[1] = d;
    D_00361D20[c & 15](buf, t, 1);
    return -1;
}

/* the colour commands */
int func_00160210(short *p, COLOR *c, unsigned char n)
{
    return 0;
}

int func_00160220(short *p, COLOR *c, unsigned char n)
{
    if (n == 1) {
        c->b1 = 0;
        c->b2 = 255;
        c->b3 = 255;
        c->b4 = 255;
        c->w14 = 0;
        c->w6 = 0;
        c->w8 = 0;
        c->w10 = 0;
        c->w12 = 0;
    }
    return 0;
}

int func_00160270(short *p, COLOR *c, unsigned char n)
{
    if (n == 1) {
        c->b1 = 1;
        c->b2 = 1;
        c->b3 = 1;
        c->b4 = 255;
        c->w14 = 0;
        c->w6 = 0;
        c->w8 = 0;
        c->w10 = 0;
        c->w12 = 0;
    }
    return 0;
}

int func_001602C0(short *p, COLOR *c, unsigned char n)
{
    if (n == 1) {
        c->b1 = 2;
        c->b2 = 128;
        c->b3 = 128;
        c->b4 = 128;
        c->w14 = 0;
        c->w6 = 0;
        c->w8 = 0;
        c->w10 = 0;
        c->w12 = 0;
    }
    return 0;
}

int func_00160310(short *p, COLOR *c, unsigned char n)
{
    if (n == 1) {
        c->b1 = 3;
        c->b2 = 64;
        c->b3 = 192;
        c->b4 = 192;
        c->w14 = 0;
        c->w6 = -2560;
        c->w8 = 0;
        c->w10 = 0;
        c->w12 = 0;
    }
    return 0;
}

int func_00160360(short *p, COLOR *c, unsigned char n)
{
    short v;

    if (n == 1) {
        v = *p++;
        c->b1 = 1;
        c->b2 = (unsigned short)v >> 8;
        c->b3 = (unsigned short)v >> 0;
        c->b4 = 255;
        c->w14 = 0;
        c->w6 = 0;
        c->w8 = 0;
        c->w10 = 0;
        c->w12 = 0;
    }
    return 2;
}

int func_001603B0(short *p, COLOR *c, unsigned char n)
{
    short v;

    if (n == 1) {
        v = *p++;
        c->b1 = 2;
        c->b2 = (unsigned short)v >> 0;
        c->b3 = (unsigned short)v >> 0;
        c->b4 = c->b3;
        c->w6 = 0;
        c->w8 = 0;
        c->w10 = 0;
        c->w12 = 0;
    }
    return 2;
}

int func_00160400(unsigned short *p, COLOR *c, unsigned char n)
{
    char b6;
    short w4;
    short d;
    unsigned short v;

    if (n == 1) {
        v = *p++;
        d = *p++;
        c->b1 = 3;
        c->b2 = (unsigned short)v >> 8;
        c->b3 = (unsigned short)v >> 0;
        c->w14 = 0;
        c->w6 = d;
        c->w8 = 0;
        c->w10 = 0;
        c->w12 = 0;
        if (c->w6 < 0) {
            c->b4 = c->b3;
        } else {
            c->b4 = c->b2;
        }
    }
    return 4;
}

int func_00160470(short *p, COLOR *c, unsigned char n)
{
    short v;

    if (n == 1) {
        v = *p++;
        c->b1 = 1;
        c->b2 = (unsigned short)v >> 8;
        c->b3 = (unsigned short)v >> 0;
        c->b4 = 255;
        c->w14 = 0;
        v = *p++;
        c->w6 = 0;
        c->w6 = (unsigned short)v >> 5 & 32640;
        if (c->w6 & 1024) {
            c->w6 |= 0xFC00;
        }
        c->w8 = 0;
        c->w8 = (unsigned short)v << 3 & 32640;
        if (c->w8 & 1024) {
            c->w8 |= 0xFC00;
        }
        c->w10 = 0;
        c->w12 = 0;
    }
    return 4;
}

int func_00160520(short *p, COLOR *c, unsigned char n)
{
    unsigned short v;

    if (n == 1) {
        v = *p++;
        c->b1 = 2;
        c->b2 = v;
        c->b3 = v;
        c->b4 = c->b3;
        c->w14 = 0;
        c->w6 = *p++;
        c->w8 = 0;
        c->w10 = 0;
        c->w12 = 0;
    }
    return 4;
}

int func_00160570(short *p, COLOR *c, unsigned char n)
{
    short v;

    if (n == 1) {
        v = *p++;
        c->b1 = 1;
        c->b2 = (unsigned short)v >> 8;
        c->b3 = (unsigned short)v >> 0;
        c->b4 = 255;
        c->w14 = 0;
        v = *p++;
        c->w6 = 0;
        c->w6 = (unsigned short)v >> 5 & 32640;
        if (c->w6 & 1024) {
            c->w6 |= 0xFC00;
        }
        c->w8 = 0;
        c->w8 = (unsigned short)v << 3 & 32640;
        if (c->w8 & 1024) {
            c->w8 |= 0xFC00;
        }
        v = *p++;
        c->w10 = 0;
        c->w10 = (unsigned short)v >> 6 & 16320;
        if (c->w10 & 512) {
            c->w10 |= 0xFE00;
        }
        c->w12 = 0;
        c->w12 = (unsigned short)v << 2 & 16320;
        if (c->w12 & 512) {
            c->w12 |= 0xFE00;
        }
    }
    return 6;
}

int func_00160680(short *p, COLOR *c, unsigned char n)
{
    unsigned short v;

    if (n == 1) {
        v = *p++;
        c->b1 = 2;
        c->b2 = v;
        c->b3 = v;
        c->b4 = c->b3;
        c->w14 = 0;
        c->w6 = *p++;
        c->w8 = 0;
        c->w10 = *p++;
        c->w12 = 0;
    }
    return 6;
}

int func_001606E0(short *p, COLOR *c, unsigned char n)
{
    char b6;
    short w4;
    short w2;
    short v;

    if (n == 1) {
        v = *p++;
        c->b1 = 3;
        c->b2 = (unsigned short)v >> 8;
        c->b3 = (unsigned short)v >> 0;
        c->w14 = 0;
        c->w6 = *p++;
        c->w8 = 0;
        c->w10 = *p++;
        c->w12 = 0;
        if (c->w6 < 0) {
            c->b4 = c->b3;
        } else {
            c->b4 = c->b2;
        }
    }
    return 6;
}

void func_00160750(COLOR *c)
{
    c->b0 = 0;
    c->b1 = 0;
    c->b2 = 255;
    c->b3 = 255;
    c->b4 = 255;
    c->b5 = 255;
    c->w6 = 0;
    c->w8 = 0;
    c->w10 = 0;
    c->w12 = 0;
    c->w14 = 0;
}

/* a frame of the colour: steady, blinking, fading, or bouncing between two levels */
int func_00160790(COLOR *c)
{
    short w6;
    short w4;
    short w2;
    char s1;
    char b0;

    switch (c->b1) {
    case 0:
        c->b4 = 255;
        break;
    case 1:
        if (c->w14 < c->b2) {
            c->b4 = 255;
        } else if (c->w14 < c->b2 + c->b3) {
            c->b4 = 0;
        }
        c->w14++;
        if (c->w14 >= c->b2 + c->b3) {
            c->w14 = 0;
        }
        if (!c->w14) {
            s1 = c->w6 >> 8;
            c->b2 += s1;
            c->w6 += c->w10;
        } else if (!c->w14) {
            s1 = c->w8 >> 8;
            c->b3 += s1;
            c->w8 += c->w12;
        }
        break;
    case 2:
        w2 = c->b4;
        w2 += (char)(c->w6 >> 8);
        c->w6 += c->w10;
        if (w2 > 255) {
            w2 = 255;
        }
        if (w2 < 0) {
            w2 = 0;
        }
        c->b4 = (int)w2;
        break;
    case 3:
        w6 = c->b2;
        w4 = c->b3;
        w2 = c->b4;
        w2 += (char)(c->w6 >> 8);
        c->w6 += c->w10;
        if (w2 < w6) {
            c->w6 *= -1;
            c->w10 *= -1;
            w2 = w6;
        } else if (w2 > w4) {
            c->w6 *= -1;
            c->w10 *= -1;
            w2 = w4;
        }
        c->b4 = (int)w2;
        break;
    }
    return 0;
}

/* the scripts' commands: movement, turn and colour. A fighter's motion uses each table from its
 * start; the stage objects (stobj.c) use the turn and colour ones */
unsigned short D_00361CF8[] = { 0, 20, 1028 };
unsigned short D_00361D00[] = { 9, 0, 0x1230, 265, 2328, 0x1230, 525, 1312, 2576, 781, 1312, 2576, 0 };

int func_00161CC0_2(short *p, TURN *t, int n);

int (*D_00361DA0[])(short *p, MOVE *m, unsigned char n) = {
    func_001609D0, func_001609E0, func_00160A40, func_00160AC0, func_00160B30, func_00160BB0, func_00160C20,
    func_00160CD0, func_00160D50, func_00160DD0, func_00160E50, func_00160EE0, func_00161CA0, func_00161CB0,
    func_00161CC0_2, func_00161CD0
};
int (*D_00361D20[])(short *p, void *c, unsigned char n) = {
    func_00160210, func_00160220, func_00160270, func_001602C0, func_00160310, func_00160360, func_001603B0,
    func_00160400, func_00160470, func_00160520, func_00160570, func_00160680, func_001606E0
};
