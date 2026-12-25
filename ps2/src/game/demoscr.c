/* demoscr.c - the demo's scripts: the commands that set its objects up, move them, play their
 * sounds and wait, and the task that runs them ("DEMO_N_TASK")
 * From kofxi-atomiswave's src/game/demoscr.c, the same game on another board. */
#include "game/kofxi.h"

typedef struct {
    int unk[4];
    void *work;                 /* 16 */
} TASK;

/* an object of the demo, as far as its script commands read it */
typedef struct {
    TASK *t0;                   /* 0: its task */
    int l4;                    /* 4: its data */
    short *p8;                  /* 8: the script's start */
    short *p12;                 /* 12: where the script is */
    int *l16;                  /* 16: the scripts' offsets */
    int l20;                   /* 20 */
    unsigned char b24;
    unsigned char b25;          /* 25: its slot */
    char unk26[2];
    unsigned int l28;          /* 28: its number, from bit 12 */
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
    unsigned char b172;                  /* 172 */
    char unk173[3];
    int l176;                  /* 176 */
    unsigned short w180;        /* 180: frames left to wait */
    char unk182[2];
    int l184;                  /* 184: flags; 4 ends the frame's commands, 64 */
    unsigned char b188;
    char b189;                  /* 189 */
    char b190;                  /* 190: its sound */
    char unk191;
    char b192;                  /* 192: a box */
    char unk193[3];
    int l196;                  /* 196: its colour */
    char b200[6];               /* 200: its edges */
    char unk206[2];
    char b208[3];               /* 208: a circle */
    char unk211;
    unsigned short w212;        /* 212: its radius */
} DOBJ;

/* the box and the circle, as their commands fill them */
typedef struct {
    char unk0[4];
    int l4;                    /* 4: the colour */
    unsigned char b8;
    unsigned char b9;
    unsigned char b10;
    unsigned char b11;
    unsigned char b12;
    unsigned char b13;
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

extern unsigned char D_009BB570;
extern unsigned char D_009BB578;
extern int D_009BAF68;
extern char D_009BA218;
extern unsigned char D_009BAC60[];
/* a picture's textures (demoplay.c) */
typedef struct {
    struct {
        void *textures;
        int nbTexture;
    } tl;
    unsigned int l8;
} DTEX;
extern DTEX D_009BAF70[];
extern DCMD D_00363810[];
extern TASK *D_009BA344[];
extern void *D_009BA240[80];

extern unsigned char D_009BD9D0;

void func_0014D080(int a, unsigned char b);
char func_0014E3F0(int n, int a);
void func_001765D0(void);
void func_0014E250(int a, unsigned char b);
char func_0018A160(void);
void func_00155CA0(TASK *t);
void func_00155A10(void);
void func_0014D1F0(void);
void func_00177DE0(void);
void func_00176760(TASK *t);
TASK *func_00155B50(void (*func)(TASK *t), const char *name, int prio, int size, TASK *parent);
void syMemSet(void *p, int c, int n);

/* the file's variables, in the order they have in RAM (8C369688-8C369788) */
DSLOT D_009BB580[64];
char D_009BB600[128];

/* the demo's script commands: each takes where the script is and its object, and gives where
 * the script goes on */

unsigned char func_0018BAC0(void);

/* back to the start */
short *func_0017A420(short *p, DOBJ *o)
{
    o->p12 = o->p8;
    p = o->p12;
    return p;
}

/* stops the sound of slot n */
short *func_0017A430(short *p, DOBJ *o)
{
    p++;
    if (D_009BB600[*p] == -1) {
        p++;
        return p;
    }
    func_0014D080(0, D_009BB600[*p]);
    D_009BB600[*p] = -1;
    p++;
    return p;
}

/* marks object n to be freed, unless it is kept */
short *func_0017A4A0(short *p, DOBJ *o)
{
    int n;

    p++;
    n = *p - 1;
    if (!(D_009BAC60[n] & 32) && !D_009BAF70[n].tl.textures) {
        D_009BAC60[n] |= 4;
    }
    p++;
    return p;
}

/* the object no longer wants freeing */
short *func_0017A500(short *p, DOBJ *o)
{
    int n;

    p++;
    n = (o->l28 >> 12) - 1;
    D_009BAC60[n] &= 0xFB;
    return p;
}

void func_0017A530(DOBJ *o)
{
    o->b189 = func_0018A160();
    if (o->b188 == 12) {
        o->b189 = func_0018BAC0();
    } else {
        o->b189 = func_0018A160();
    }
}

/* frees the demo's task */
void func_0017A590(void)
{
    if (!D_009BA344[0]) {
        return;
    }
    func_00155CA0(D_009BA344[0]);
    D_009BA344[0] = 0;
}

/* ends the demo */
void func_0017A5D0(void)
{
    int u4;
    int i;

    D_009BD9D0 = 255;
    D_009BA344[0] = 0;
    func_00155A10();
    for (i = 0; i < 80; i++) {
        D_009BA240[i] = 0;
    }
    func_0014D1F0();
    func_00177DE0();
}

/* runs an object's script up to the command that ends its frame */
short *func_0017A650(DOBJ *o)
{
    short *p;

    p = o->p12;
    for (;;) {
        p = D_00363810[*p](p, o);
        if (o->l184 & 4) {
            o->l184 &= ~4;
            break;
        }
    }
    return p;
}

short *func_0017A6C0(short *p, DOBJ *o)
{
    p++;
    o->b25 = *p;
    p++;
    return p;
}

short *func_0017A6D0(short *p, DOBJ *o)
{
    p++;
    o->w32 = *p;
    p++;
    return p;
}

/* sets an object up from its script */
short *func_0017A6E0(short *p, DOBJ *o)
{
    int i;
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
    o->b172 = *p;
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
    D_009BB580[o->b25].b0 = 0;
    o->l184 &= ~64;
    if (o->b25 == D_009BB570) {
        D_009BB570--;
        for (i = 0; i < D_009BB570; i++) {
            if (D_009BB580[i].b0 == 1) {
                D_009BB570 = i;
                break;
            }
        }
    }
    D_009BB578 = 1;
    return p;
}

/* moves the object */
short *func_0017A820(short *p, DOBJ *o)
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

short *func_0017A880(short *p, DOBJ *o)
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

short *func_0017A8B0(short *p, DOBJ *o)
{
    p++;
    o->b172 = *p;
    p++;
    D_009BB580[o->b25].b1 = o->b172;
    return p;
}

short *func_0017A8E0(short *p, DOBJ *o)
{
    p++;
    o->l176 = *p;
    p++;
    return p;
}

const int g_8C11238C = 256;

/* starts a new object of the demo with script n */
short *func_0017A8F0(short *p, DOBJ *o)
{
    TASK *tk;
    DOBJ *w;
    int *tbl;

    p++;
    tk = func_00155B50(func_00176760, "DEMO_N_TASK", *p, 216, 0);
    syMemSet(tk->work, 0, 216);
    D_009BA240[*p] = tk;
    w = tk->work;
    w->t0 = tk;
    w->l20 = (int)o->t0;
    tbl = o->l16;
    w->l4 = (int)o->l16;
    w->p12 = (short *)(w->l4 + (unsigned short)g_8C11238C);
    w->p12 += *(int *)((short *)tbl + *p * 2);
    w->p12 = w->p12 + 128;
    w->p8 = w->p12;
    p++;
    return p;
}

short *func_0017A9C0(short *p, DOBJ *o)
{
    p++;
    if (D_009BAF68) {
        func_001765D0();
    }
    return p;
}

/* plays sound n as the object's */
short *func_0017AA00(short *p, DOBJ *o)
{
    int n;

    p++;
    n = *p;
    o->b190 = func_0014E3F0((unsigned char)n | 0x400, 0);
    p++;
    return p;
}

/* plays sound n in slot n, unless sounds are off */
short *func_0017AA50(short *p, DOBJ *o)
{
    int n;

    p++;
    n = *p;
    if (!D_009BA218) {
        D_009BB600[*p] = func_0014E3F0((unsigned char)n | 0x700, 0);
    }
    p++;
    return p;
}

short *func_0017AAB0(short *p, DOBJ *o)
{
    int n;

    p++;
    n = *p;
    func_0014E3F0((unsigned char)n | 0x100, 0);
    p++;
    return p;
}

/* ends the object's frame here */
short *func_0017AAF0(short *p, DOBJ *o)
{
    o->p12 = p;
    o->l184 |= 4;
    return p;
}

short *func_0017AB10(short *p, DOBJ *o)
{
    return p;
}

/* frees the object's slot */
short *func_0017AB20(short *p, DOBJ *o)
{
    int i;

    o->l184 |= 128;
    p++;
    D_009BB580[o->b25].b0 = 0;
    if (o->b25 == D_009BB570) {
        D_009BB570--;
        for (i = 0; i < D_009BB570; i++) {
            if (D_009BB580[i].b0) {
                D_009BB570 = i;
                break;
            }
        }
    }
    return p;
}

/* sets up an object that draws a box */
short *func_0017ABB0(short *p, DOBJ *o)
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
    o->b172 = *p;
    p++;
    r->l4 = *p;
    p++;
    r->b8 = *p;
    p++;
    r->b9 = *p;
    p++;
    r->b10 = *p;
    p++;
    r->b11 = *p;
    p++;
    r->b12 = *p;
    p++;
    r->b13 = *(short *)p;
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
    sl = &D_009BB580[o->b25];
    if (o->w60 >= 480 && o->w62 >= 640 && r->b8 == 0 && r->b9 == 0 && r->b10 == 0 &&
        r->b11 == 0 && r->b12 == 0 && r->b13 == 0) {
        sl->b1 = o->b172;
        sl->b0 = 1;
        if (o->b25 > D_009BB570) {
            D_009BB570 = o->b25;
        }
    }
    D_009BB578 = 1;
    return p;
}

/* sets up an object that draws a circle */
short *func_0017AD60(short *p, DOBJ *o)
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
    o->b172 = *p;
    p++;
    r->b0 = *p;
    p++;
    r->b1 = *p;
    p++;
    r->b2 = *p;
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
    D_009BB578 = 1;
    return p;
}

short *func_0017AE50(short *p, DOBJ *o)
{
    p++;
    o->b68 = *p;
    p++;
    return p;
}

short *func_0017AE60(short *p, DOBJ *o)
{
    p++;
    o->b69 = *p;
    p++;
    return p;
}

short *func_0017AE70(short *p, DOBJ *o)
{
    p++;
    o->b192 = *p;
    p++;
    return p;
}

short *func_0017AE80(short *p, DOBJ *o)
{
    p += 2;
    return p;
}

/* keeps the object */
short *func_0017AE90(short *p, DOBJ *o)
{
    int n;

    p++;
    n = (o->l28 >> 12) - 1;
    D_009BAC60[n] |= 2;
    return p;
}

short *func_0017AEC0(short *p, DOBJ *o)
{
    int n;

    p++;
    n = *p - 1;
    D_009BAC60[n] |= 1;
    D_009BAC60[n] &= 0x7F;
    p++;
    return p;
}

/* waits n frames */
short *func_0017AF00(short *p, DOBJ *o)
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
void func_0017AF80(void)
{
    int i;

    for (i = 0; i < 80; i++) {
        D_009BB580[i].b0 = 0;
    }
    for (i = 0; i < 128; i++) {
        D_009BB600[i] = -1;
    }
    D_009BB570 = 0;
    D_009BB578 = 0;
}

/* stops the object's sound */
short *func_0017B010(short *p, DOBJ *o)
{
    p++;
    func_0014E250(1, o->b190);
    return p;
}

/* the data */
int D_009BAF68 = 0;
DTEX D_009BAF70[128] = { 0 };
unsigned char D_009BB570 = 0;
unsigned char D_009BB578 = 0;
DCMD D_00363810[] = {
    func_0017AF00, func_0017A6C0, func_0017A6D0, func_0017A6E0, func_0017A820, func_0017A880, func_0017A8B0,
    func_0017A8E0, func_0017A8F0, func_0017A9C0, func_0017AA00, func_0017AAF0, func_0017AB10, func_0017AB10,
    func_0017AB20, func_0017ABB0, func_0017AD60, func_0017AE50, func_0017AE60, func_0017AE70, func_0017AE80,
    func_0017AEC0, func_0017AE90, func_0017AA50, func_0017A4A0, func_0017A500, func_0017AAB0, func_0017A430,
    func_0017B010, func_0017A420
};
