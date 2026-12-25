/* demoscr.c - the demo's scripts: the commands that set its objects up, move them, play their
 * sounds and wait, and the task that runs them ("DEMO_N_TASK")
 * @base 8C0D64FC */
#include "kofxi.h"

typedef struct {
    long unk[4];
    void *work;                 /* 16 */
} TASK;

/* an object of the demo, as far as its script commands read it */
typedef struct {
    TASK *t0;                   /* 0: its task */
    long l4;                    /* 4: its data */
    short *p8;                  /* 8: the script's start */
    short *p12;                 /* 12: where the script is */
    long *l16;                  /* 16: the scripts' offsets */
    long l20;                   /* 20 */
    unsigned char b24;
    unsigned char b25;          /* 25: its slot */
    char unk26[2];
    unsigned long l28;          /* 28: its number, from bit 12 */
    short w32;                  /* 32 */
    char unk34[2];
    float f36;                  /* 36: x */
    float f40;                  /* 40: y */
    char unk44[4];
    short w48;                  /* 48: w */
    short w50;                  /* 50: h */
    short w52;                  /* 52: y */
    short w54;                  /* 54 */
    short w56;                  /* 56: x */
    short w58;                  /* 58 */
    short w60;                  /* 60 */
    short w62;                  /* 62 */
    short w64;                  /* 64 */
    short w66;                  /* 66 */
    unsigned char b68;
    unsigned char b69;
    short w70;                  /* 70 */
    short w72;                  /* 72 */
    char unk74[98];
    char b172;                  /* 172 */
    char unk173[3];
    long l176;                  /* 176 */
    unsigned short w180;        /* 180: frames left to wait */
    char unk182[2];
    long l184;                  /* 184: flags; 4 ends the frame's commands, 64 */
    char b188;
    char b189;                  /* 189 */
    char b190;                  /* 190: its sound */
    char unk191;
    char b192;                  /* 192: a box */
    char unk193[3];
    long l196;                  /* 196: its colour */
    char b200[6];               /* 200: its edges */
    char unk206[2];
    char b208[3];               /* 208: a circle */
    char unk211;
    unsigned short w212;        /* 212: its radius */
} DOBJ;

/* the box and the circle, as their commands fill them */
typedef struct {
    char unk0[4];
    long l4;                    /* 4: the colour */
    char b8;
    char b9;
    char b10;
    char b11;
    char b12;
    char b13;
} DBOX;

typedef struct {
    char b0;
    char b1;
    char b2;
    char unk3;
    unsigned short w4;          /* 4: the radius */
} DCIRCLE;

/* a slot of the demo's objects */
/* a size */
typedef struct {
    short w0;
    short w2;
} DSIZE;

typedef struct {
    char b0;                    /* 0: in use */
    char b1;
} DSLOT;

/* a script command */
typedef short *(*DCMD)(short *p, DOBJ *o);

extern unsigned char g_8C130D70;
extern unsigned char g_8C130D71;
extern long g_8C13076C;
extern char g_8C217545;
extern unsigned char g_8C3697A4[];
/* a picture's textures (demoplay.c) */
typedef struct {
    struct {
        void *textures;
        long nbTexture;
    } tl;
    unsigned long l8;
} DTEX;
extern DTEX g_8C130770[];
extern DCMD g_8C130D74[];
extern TASK *g_8C21764C[];
extern void *g_8C217548[80];

extern unsigned char g_8C27CAA4;

void f_8C0A082E(long a, char b);
char f_8C0A2060(long n, long a);
void f_8C0817D0(void);
void f_8C0A1CB0(long a, char b);
char f_8C0A398E(void);
void f_8C079A54(TASK *t);
void f_8C079850(void);
void f_8C0A0906(void);
void f_8C0D8B84(void);
void f_8C081954(TASK *t);
TASK *f_8C079918(void (*func)(TASK *t), const char *name, long prio, long size, TASK *parent);
void syMemSet(void *p, long c, long n);

/* the file's variables, in the order they have in RAM (8C369688-8C369788) */
DSLOT g_8C369688[64];
char g_8C369708[128];

/* the demo's script commands: each takes where the script is and its object, and gives where
 * the script goes on */

/* back to the start */
short *f_8C0D64FC(short *p, DOBJ *o)
{
    o->p12 = o->p8;
    p = o->p12;
    return p;
}

/* stops the sound of slot n */
short *f_8C0D651E(short *p, DOBJ *o)
{
    p++;
    if (g_8C369708[*p] == -1) {
        p++;
        return p;
    }
    f_8C0A082E(0, g_8C369708[*p]);
    g_8C369708[*p] = -1;
    p++;
    return p;
}

/* marks object n to be freed, unless it is kept */
short *f_8C0D6580(short *p, DOBJ *o)
{
    long n;

    p++;
    n = *p - 1;
    if (!(g_8C3697A4[n] & 32) && !g_8C130770[n].tl.textures) {
        g_8C3697A4[n] |= 4;
    }
    p++;
    return p;
}

/* the object no longer wants freeing */
short *f_8C0D65DC(short *p, DOBJ *o)
{
    long n;

    p++;
    n = (o->l28 >> 12) - 1;
    g_8C3697A4[n] &= 0xFB;
    return p;
}

void f_8C0D6614(DOBJ *o)
{
    o->b189 = f_8C0A398E();
}

/* frees the demo's task */
void f_8C0D6634(void)
{
    if (!g_8C21764C[0]) {
        return;
    }
    f_8C079A54(g_8C21764C[0]);
    g_8C21764C[0] = 0;
}

/* ends the demo */
void f_8C0D6666(void)
{
    long u4;
    long i;

    g_8C27CAA4 = 255;
    g_8C21764C[0] = 0;
    f_8C079850();
    for (i = 0; i < 80; i++) {
        g_8C217548[i] = 0;
    }
    f_8C0A0906();
    f_8C0D8B84();
}

/* runs an object's script up to the command that ends its frame */
short *f_8C0D66D0(DOBJ *o)
{
    short *p;

    p = o->p12;
    for (;;) {
        p = g_8C130D74[*p](p, o);
        if (o->l184 & 4) {
            o->l184 &= ~4;
            break;
        }
    }
    return p;
}

short *f_8C0D672C(short *p, DOBJ *o)
{
    p++;
    o->b25 = *(char *)p;
    p++;
    return p;
}

short *f_8C0D6756(short *p, DOBJ *o)
{
    p++;
    o->w32 = *p;
    p++;
    return p;
}

/* sets an object up from its script */
short *f_8C0D6780(short *p, DOBJ *o)
{
    long i;
    DSIZE *q;

    q = (DSIZE *)&o->w48;
    p++;
    o->l28 = *p << 12;
    p++;
    o->w52 = *p;
    p++;
    o->w54 = *p;
    p++;
    o->w56 = *p;
    p++;
    o->w58 = *p;
    p += 3;
    o->f36 = *p;
    p++;
    o->f40 = *p;
    p++;
    o->w70 = *p;
    p++;
    o->w72 = *p;
    p++;
    o->b172 = *(char *)p;
    p++;
    o->l176 = *p;
    p++;
    o->w64 = *p;
    p++;
    o->w66 = *p;
    p++;
    o->w60 = *p;
    p++;
    o->w62 = *p;
    p++;
    o->b24 = 0;
    o->b68 = 0;
    o->b69 = 0;
    g_8C369688[o->b25].b0 = 0;
    o->l184 &= ~64;
    if (o->b25 == g_8C130D70) {
        g_8C130D70--;
        for (i = 0; i < g_8C130D70; i++) {
            if (g_8C369688[i].b0 == 1) {
                g_8C130D70 = i;
                break;
            }
        }
    }
    g_8C130D71 = 1;
    return p;
}

/* moves the object */
short *f_8C0D693C(short *p, DOBJ *o)
{
    p++;
    o->w56 += *p;
    o->f36 += *p;
    p++;
    o->w52 += *p;
    o->f40 += *p;
    p++;
    return p;
}

short *f_8C0D69A2(short *p, DOBJ *o)
{
    p++;
    o->w70 = *p;
    p++;
    o->w72 = *p;
    p++;
    o->w60 = *p;
    p++;
    o->w62 = *p;
    p++;
    return p;
}

short *f_8C0D69FC(short *p, DOBJ *o)
{
    p++;
    o->b172 = *(char *)p;
    p++;
    g_8C369688[o->b25].b1 = o->b172;
    return p;
}

short *f_8C0D6A42(short *p, DOBJ *o)
{
    p++;
    o->l176 = *p;
    p++;
    return p;
}

const long g_8C11238C = 256;

/* starts a new object of the demo with script n */
short *f_8C0D6A6E(short *p, DOBJ *o)
{
    TASK *tk;
    DOBJ *w;
    long *tbl;

    p++;
    tk = f_8C079918(f_8C081954, "DEMO_N_TASK", *p, 216, 0);
    syMemSet(tk->work, 0, 216);
    g_8C217548[*p] = tk;
    w = tk->work;
    w->t0 = tk;
    w->l20 = (long)o->t0;
    tbl = o->l16;
    w->l4 = (long)o->l16;
    w->p12 = (short *)(w->l4 + (unsigned short)g_8C11238C);
    w->p12 += *(long *)((short *)tbl + *p * 2);
    w->p12 = w->p12 + 128;
    w->p8 = w->p12;
    p++;
    return p;
}

short *f_8C0D6B40(short *p, DOBJ *o)
{
    p++;
    if (g_8C13076C) {
        f_8C0817D0();
    }
    return p;
}

/* plays sound n as the object's */
short *f_8C0D6B78(short *p, DOBJ *o)
{
    long n;

    p++;
    n = *p;
    o->b190 = f_8C0A2060((unsigned char)n | 0x400, 0);
    p++;
    return p;
}

/* plays sound n in slot n, unless sounds are off */
short *f_8C0D6BC8(short *p, DOBJ *o)
{
    long n;

    p++;
    n = *p;
    if (!g_8C217545) {
        g_8C369708[*p] = f_8C0A2060((unsigned char)n | 0x700, 0);
    }
    p++;
    return p;
}

short *f_8C0D6C28(short *p, DOBJ *o)
{
    long n;

    p++;
    n = *p;
    f_8C0A2060((unsigned char)n | 0x100, 0);
    p++;
    return p;
}

/* ends the object's frame here */
short *f_8C0D6C68(short *p, DOBJ *o)
{
    o->p12 = p;
    o->l184 |= 4;
    return p;
}

short *f_8C0D6C8E(short *p, DOBJ *o)
{
    return p;
}

/* frees the object's slot */
short *f_8C0D6CA4(short *p, DOBJ *o)
{
    long i;

    o->l184 |= 128;
    p++;
    g_8C369688[o->b25].b0 = 0;
    if (o->b25 == g_8C130D70) {
        g_8C130D70--;
        for (i = 0; i < g_8C130D70; i++) {
            if (g_8C369688[i].b0) {
                g_8C130D70 = i;
                break;
            }
        }
    }
    return p;
}

/* sets up an object that draws a box */
short *f_8C0D6D30(short *p, DOBJ *o)
{
    DBOX *r;
    DSIZE *q;
    DSLOT *sl;

    r = (DBOX *)&o->b192;
    q = (DSIZE *)&o->w48;
    p++;
    o->l28 = 0;
    p++;
    o->w52 = *p;
    p++;
    o->w54 = *p;
    p++;
    o->w56 = *p;
    p++;
    o->w58 = *p;
    p++;
    q->w0 = *p;
    p++;
    q->w2 = *p;
    p++;
    o->f36 = *p;
    p++;
    o->f40 = *p;
    p++;
    o->w70 = *p;
    p++;
    o->w72 = *p;
    p++;
    o->b172 = *(char *)p;
    p++;
    r->l4 = *p;
    p++;
    r->b8 = *(char *)p;
    p++;
    r->b9 = *(char *)p;
    p++;
    r->b10 = *(char *)p;
    p++;
    r->b11 = *(char *)p;
    p++;
    r->b12 = *(char *)p;
    p++;
    r->b13 = *(char *)p;
    p++;
    o->l176 = *p;
    p++;
    o->w64 = *p;
    p++;
    o->w66 = *p;
    p++;
    o->w60 = *p;
    p++;
    o->w62 = *p;
    p++;
    o->b24 = 1;
    o->b68 = 0;
    o->b69 = 0;
    o->l184 &= ~64;
    sl = &g_8C369688[o->b25];
    if (o->w60 >= 480 && o->w62 >= 640 && r->b8 == 0 && r->b9 == 0 && r->b10 == 0 &&
        r->b11 == 0 && r->b12 == 0 && r->b13 == 0) {
        sl->b1 = o->b172;
        sl->b0 = 1;
        if (o->b25 > g_8C130D70) {
            g_8C130D70 = o->b25;
        }
    }
    g_8C130D71 = 1;
    return p;
}

/* sets up an object that draws a circle */
short *f_8C0D6FA4(short *p, DOBJ *o)
{
    DCIRCLE *r;
    DSIZE *q;

    r = (DCIRCLE *)o->b208;
    q = (DSIZE *)&o->w48;
    p++;
    o->l28 = 0;
    p++;
    o->w52 = *p;
    p++;
    o->w54 = *p;
    p++;
    o->w56 = *p;
    p++;
    o->w58 = *p;
    p++;
    o->w48 = *p;
    p++;
    o->w50 = *p;
    p += 3;
    o->w70 = *p;
    p++;
    o->w72 = *p;
    p++;
    o->b172 = *(char *)p;
    p++;
    r->b0 = *(char *)p;
    p++;
    r->b1 = *(char *)p;
    p++;
    r->b2 = *(char *)p;
    p++;
    o->w60 = *p;
    p++;
    o->w62 = *p;
    p++;
    o->b24 = 2;
    o->b68 = 0;
    o->b69 = 0;
    r->w4 = o->w50 >> 1;
    o->f36 = o->w56 + r->w4;
    o->f40 = o->w52 + r->w4;
    o->l184 &= ~64;
    g_8C130D71 = 1;
    return p;
}

short *f_8C0D712E(short *p, DOBJ *o)
{
    p++;
    o->b68 = *(char *)p;
    p++;
    return p;
}

short *f_8C0D7158(short *p, DOBJ *o)
{
    p++;
    o->b69 = *(char *)p;
    p++;
    return p;
}

short *f_8C0D7182(short *p, DOBJ *o)
{
    p++;
    o->b192 = *(char *)p;
    p++;
    return p;
}

short *f_8C0D71AE(short *p, DOBJ *o)
{
    p += 2;
    return p;
}

/* keeps the object */
short *f_8C0D71C8(short *p, DOBJ *o)
{
    long n;

    p++;
    n = (o->l28 >> 12) - 1;
    g_8C3697A4[n] |= 2;
    return p;
}

short *f_8C0D7200(short *p, DOBJ *o)
{
    long n;

    p++;
    n = *p - 1;
    g_8C3697A4[n] |= 1;
    g_8C3697A4[n] &= 0x7F;
    p++;
    return p;
}

/* waits n frames */
short *f_8C0D7248(short *p, DOBJ *o)
{
    if (!(o->l184 & 16)) {
        o->w180 = p[1];
        o->l184 |= 16;
    }
    if (o->w180 == 1) {
        p += 2;
        o->l184 &= ~16;
        o->l184 |= 4;
        o->p12 = p;
        return p;
    }
    o->w180--;
    o->l184 |= 4;
    o->p12 = p;
    return p;
}

/* clears the demo's slots and sounds */
void f_8C0D72D6(void)
{
    long i;

    for (i = 0; i < 80; i++) {
        g_8C369688[i].b0 = 0;
    }
    for (i = 0; i < 128; i++) {
        g_8C369708[i] = -1;
    }
    g_8C130D70 = 0;
    g_8C130D71 = 0;
}

/* stops the object's sound */
short *f_8C0D7330(short *p, DOBJ *o)
{
    p++;
    f_8C0A1CB0(1, o->b190);
    return p;
}

/* the data */
long g_8C13076C = 0;
DTEX g_8C130770[128] = { 0 };
unsigned char g_8C130D70 = 0;
unsigned char g_8C130D71 = 0;
DCMD g_8C130D74[] = {
    f_8C0D7248, f_8C0D672C, f_8C0D6756, f_8C0D6780, f_8C0D693C, f_8C0D69A2, f_8C0D69FC,
    f_8C0D6A42, f_8C0D6A6E, f_8C0D6B40, f_8C0D6B78, f_8C0D6C68, f_8C0D6C8E, f_8C0D6C8E,
    f_8C0D6CA4, f_8C0D6D30, f_8C0D6FA4, f_8C0D712E, f_8C0D7158, f_8C0D7182, f_8C0D71AE,
    f_8C0D7200, f_8C0D71C8, f_8C0D6BC8, f_8C0D6580, f_8C0D65DC, f_8C0D6C28, f_8C0D651E,
    f_8C0D7330, f_8C0D64FC
};
