/* stage.c - the stages: the order they come in, and the stage director with its layers,
 * colours, panels and debug screen; loading a stage's files, the "STAGE DEBUG" screen and the
 * stage's effects (snow, lens flare).
 * @base 8C085704 */
#include "kofxi.h"
#include <mathf.h>

#define njAbs(n) ((float)fabsf((float)(n)))

extern unsigned long g_8C35AB38[];
extern unsigned short g_8C27CB64;
extern unsigned char g_8C27CB5D;
#ifdef KOFXI_PORT
int training_stage(int drawn);
#endif
extern char g_8C27CA9D;             /* the round of the tournament */

/* a layer of the stage (24 bytes): how far it scrolls with the camera, its lights */
typedef struct {
    float f0;                   /* 0: x scroll */
    float f4;                   /* 4: y scroll */
    float f8;                   /* 8: depth */
    float f12;                  /* 12: a light's first level */
    float f16;                  /* 16: its second level */
    unsigned char b20;          /* 20: steps of the first */
    unsigned char b21;          /* 21: steps of the second */
    char b22;                   /* 22: in front */
    char unk23[1];
} LAYER;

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

/* where a piece of the stage is drawn */
typedef struct {
    unsigned char b0;           /* 0: flags */
    char unk1[1];
    short w2;                   /* 2: x */
    short w4;                   /* 4: y */
} PLACE;

/* a task of the game's scheduler: its work area at 16 */
typedef struct {
    long unk[4];
    void *work;
} TASK;

/* the stage's flags and its shake: flags 1 redo the layers, 2 hold, 4 shaking, 8 debug,
 * 0x10 shake started this frame */
typedef struct {
    unsigned short flags;
    short dx;                   /* 2: the shake now */
    short dy;                   /* 4 */
    unsigned char b6;           /* 6: the kind of shake */
    unsigned char b7;           /* 7: how long */
    unsigned char b8;           /* 8: frames so far */
    unsigned char b9;           /* 9: frames each way */
    unsigned char b10;          /* 10: frames this way */
    char pad11[1];
    short w12;                  /* 12: how far in x */
    short w14;                  /* 14: in y */
} STAGEFLAGS;
/* a point on the stage */
typedef struct {
    unsigned short x;
    unsigned short y;
} POINT;

/* a signed point: the camera's corner can go negative */
typedef struct {
    short x;
    short y;
} SPOINT;

/* where something of the stage sits, and how deep */
typedef struct {
    short x;
    short y;
    float z;
} POS;

/* the stage now: which, its size, its edges, its data */
typedef struct {
    char b0;                    /* 0: the stage */
    char b1;                    /* 1: the stage set by the test menu */
    unsigned short w;           /* 2: width */
    unsigned short h;           /* 4: height */
    short hw;                   /* 6: half the width */
    short hh;                   /* 8: half the height */
    POINT centre;               /* 10 */
    short top;                  /* 14 */
    short bottom;               /* 16 */
    short left;                 /* 18 */
    short right;                /* 20 */
    char pad22[2];
    unsigned char *data;        /* 24 */
    unsigned char *mdata;       /* 28: the objects' motions */
    unsigned char *p32;         /* 32 */
} STAGE;

/* where the fighters can go: motion.c's FLOOR is the second */
typedef struct {
    short top;                  /* 0 */
    short floor;                /* 2 */
    short left;                 /* 4 */
    short right;                /* 6 */
} LIMITS;

extern SPOINT g_8C27CAC4;           /* the camera's corner */
/* the camera */
typedef struct {
    short x;                    /* 0 */
    short y;                    /* 2 */
    float zoom;                 /* 4 */
    char unk8[4];
    short y0;                   /* 12: its edges */
    short y1;                   /* 14 */
    short x0;                   /* 16 */
    short x1;                   /* 18 */
} CAMERA;
extern CAMERA g_8C27CAA8;

/* a piece of the stage as the stage data gives it (20 bytes) */
typedef struct {
    unsigned short w0;          /* 0: the layer */
    short w2;                   /* 2: x */
    short w4;                   /* 4: y */
    unsigned short w6;          /* 6: the colour or the texture */
    unsigned short w8;          /* 8: x scale, in hundredths */
    unsigned short w10;         /* 10: y scale */
    unsigned char b12;          /* 12: how it is placed */
    unsigned char b13;          /* 13: alpha */
    unsigned char b14;          /* 14 */
    unsigned char b15;          /* 15: flags */
    unsigned char b16;          /* 16 */
    unsigned char b17;          /* 17: the piece it is placed on */
    char pad18[2];
} PIECE;

/* a colour quad: its size and corners */
typedef struct {
    unsigned short w0;
    unsigned short w2;
    long c[4];
} CQUAD;

/* where a texture is cut */
typedef struct {
    short w0;                   /* 0: the texture */
    unsigned short w2;          /* 2: x */
    unsigned short w4;          /* 4: y */
    unsigned short w6;          /* 6: w */
    unsigned short w8;          /* 8: h */
    short w10;                  /* 10: flipped */
} TCUT;

/* a texture's size */
typedef struct {
    unsigned short w0;
    unsigned short w2;
} TSIZE;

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

/* an object of the stage as the stage data gives it (16 bytes) */
typedef struct {
    unsigned short w0;          /* 0: the layer */
    short w2;                   /* 2: x */
    short w4;                   /* 4: y */
    unsigned short w6;          /* 6: its motion */
    unsigned short w8;          /* 8 */
    unsigned short w10;         /* 10: the object it is placed on */
    unsigned char b12;          /* 12: flags */
    unsigned char b13;          /* 13: how it is placed */
    unsigned char b14;          /* 14 */
    char pad15[1];
} SOREC;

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

/* an object of the stage (712 bytes) */
typedef struct {
    POS pt;                     /* 0: where, how deep */
    char unk8[68];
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
    char x292[24];              /* 292 */
    SMOT m316[6];               /* 316: its parts */
    char unk556[72];
    unsigned char b628;         /* 628 */
    char unk629[79];
    unsigned char b708;         /* 708 */
    char unk709[3];
} SOBJ;

/* a stage piece's task (240 bytes) */
typedef struct {
    unsigned short w0;          /* 0: the colour or the texture */
    unsigned char b2;           /* 2 */
    unsigned char b3;           /* 3: the layer */
    float f4;                   /* 4: x scale */
    float f8;                   /* 8: y scale */
    QUAD q;                     /* 12 */
    char unk152[12];
    POS pt;                     /* 164: where, how deep */
    char unk172[68];
} SPIECE;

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

/* the stages of each set the stage order draws from: how many, then which; the last row is
 * every stage */
char g_8C12A8B8[9][10] = {
    { 7, 0, 1, 2, 3, 4, 5, 6, 0, 0 },
    { 7, 0, 1, 2, 3, 4, 5, 6, 0, 0 },
    { 7, 0, 1, 2, 3, 4, 5, 6, 0, 0 },
    { 7, 0, 1, 2, 3, 4, 5, 6, 0, 0 },
    { 7, 0, 1, 2, 3, 4, 5, 6, 0, 0 },
    { 7, 0, 1, 2, 3, 4, 5, 6, 0, 0 },
    { 1, 7, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1, 8, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 9, 0, 1, 2, 3, 4, 5, 6, 7, 8 },
};

/* Ninja's NJS_TEXINFO */
typedef struct {
    char unk[36];
} NJS_TEXINFO;

/* the file's variables, in the order they have in RAM (8C217998-8C217E48) */
LIMITS g_8C217998;
STAGE g_8C2179A0;
STAGEFLAGS g_8C2179C4;
unsigned long g_8C2179D4;               /* how many were drawn last time */
/* the stages a slot of the order can take: how many, then their numbers */
char g_8C2179D8[9];                     /* the stages used so far */
char g_8C2179E1[8];                     /* the order */
void *g_8C2179EC[8];
NJS_TEXINFO g_8C217A0C[8];
NJS_TEXNAME g_8C217B2C[8];              /* the stage's textures */
LAYER g_8C217B8C[16];
unsigned char g_8C217D0C[16];           /* nothing refers to it */
unsigned char g_8C217D1C;               /* how many layers */
unsigned char g_8C217D1D[17][2];
unsigned long g_8C217D40;               /* how many objects are in the list */
SOBJ *g_8C217D44[64];                   /* the objects to draw */
short g_8C217E44;

NJS_TEXLIST g_8C12A914 = { g_8C217B2C, 8 };

int rand(void);
int f_8C087530(void);
long f_8C0875F8(PIECE *r, long i);
long f_8C087800(CQUAD *c, long i);
long f_8C0878B0(TCUT *c, long i);
long f_8C08796C(TSIZE *z, long i);
void f_8C08617C(TASK *t);
void f_8C08660C(POS *pt, QUAD *q, unsigned char k, float sx, float sy, long z);
int f_8C08750C(void);
long f_8C087710(SOREC *r, long i);
void f_8C08B190(TASK *t);
void f_8C089DA8(void *p);
void f_8C08AC88(SOBJ *o);
short f_8C087ADC(unsigned short m);
void *f_8C087A96(unsigned char k);
void f_8C08AF10(SOBJ *o);
TASK *f_8C079918(void (*func)(TASK *t), const char *name, long prio, long size, TASK *parent);
int f_8C08721C(void);
int f_8C087390(void);
int f_8C08733C(void);
int f_8C087404(void);
void f_8C0864CA(TASK *t);
void f_8C085D20(TASK *t);
void f_8C0861D0(TASK *t);
void f_8C089950(TASK *t);
void f_8C089194(TASK *t);
void f_8C089C5A();
void f_8C087BE8(void);
void f_8C08709E(void);
unsigned short f_8C086998(SOBJ *w);
void f_8C086A8A(SOBJ *w);
void njTextureFilterMode(long mode);
void njSetTexture(NJS_TEXLIST *tl);
void njSetTextureNum(long n);
void f_8C0932D8(VTX *v, long n, long tex, long trans);
void f_8C092CFC(QUAD *q, long n);
void f_8C089DFA(SOBJ *o);
void f_8C08AD16(SOBJ *o, void *p, unsigned char n);
void f_8C084D66(TURN *t);
unsigned short f_8C0966B2(SOBJ *o);
unsigned short f_8C096722(SOBJ *o);
void njPrint(long loc, const char *fmt, ...);
void f_8C0950EE(void);
extern short g_8C27CAB4;            /* the camera's y */
void *f_8C0871D4(unsigned char k);
extern char g_8C35AB2C;             /* the fog: its mode */
extern float g_8C35AB30;            /* how thick */
extern char g_8C35AB34;
void njSetBackColor(unsigned long c0, unsigned long c1, unsigned long c2);
void f_8C086B6C(SOBJ *w);
void f_8C086EFC(SOBJ *w);
float njRoundOff(float f);
long f_8C08552E(COLOR *c);
void f_8C0934AE(float wd, unsigned long col, long a, float *v, float z, long n);

/* draw the stage order: one stage of each set, none twice */
void f_8C085704(void)
{
    long i;
    long j;
    long r;
    long n;
    long k;

    for (i = 0; i <= 9; i++) {
        g_8C2179D8[i] = 0;
    }
    for (j = 0; j < 8; j++) {
        n = g_8C12A8B8[j][0];
        r = (short)((float)rand() * n * (1.0f / 32768.0f));
        for (i = 0; i <= n; i++) {
            k = g_8C12A8B8[j][(r + i) % n + 1];
            if (!g_8C2179D8[k]) {
                g_8C2179D8[k] = 1;
                g_8C2179E1[j] = k;
                break;
            }
        }
    }
    return;
}

/* the stage of this round */
void f_8C0857F4(void)
{
    long l8;
    long l4;
    long l0;

    g_8C217E44 = 0;
    if (g_8C35AB38[0] & 0x100000) {
        g_8C2179A0.b0 = g_8C2179A0.b1;
    } else if (g_8C27CB64 == 258) {
        g_8C2179A0.b0 = rand() * (7.0f / 32768.0f);
    } else if ((g_8C27CB5D & 3) == 3) {
        g_8C2179A0.b0 = rand() * (7.0f / 32768.0f);
    } else if (g_8C27CA9D >= 8) {
        g_8C2179A0.b0 = g_8C2179E1[0];
    } else {
        g_8C2179A0.b0 = g_8C2179E1[g_8C27CA9D];
    }
#ifdef KOFXI_PORT
    if (g_8C27CB64 != 258) {            /* the port's option, but not in the demo */
        g_8C2179A0.b0 = training_stage(g_8C2179A0.b0);
    }
#endif
    return;
}

/* the next step of a light's ramp */
float f_8C0858C4(unsigned char k, char second)
{
    unsigned char n;
    float f;

    f = 0.0f;
    if (second) {
        n = g_8C217B8C[k].b21;
        f = n * 0.01f + g_8C217B8C[k].f16;
        g_8C217B8C[k].b21++;
    } else {
        n = g_8C217B8C[k].b20;
        f = n * 0.01f + g_8C217B8C[k].f12;
        g_8C217B8C[k].b20++;
    }
    return f;
}

/* start the stage: the camera, the stage task, and the snow or the lens flare */
void f_8C0859A4(void)
{
    TASK *t;
    TASK *fx;
    long l4;
    void *w;

    g_8C2179C4.flags = 0;
    f_8C08721C();
    f_8C087390();
    g_8C27CAC4.x = g_8C2179A0.centre.x + -320;
    g_8C27CAC4.y = g_8C2179A0.centre.y + -240;
    f_8C08733C();
    f_8C087404();
    t = f_8C079918(f_8C0864CA, "", 39, 4, 0);
    f_8C085D20(t);
    f_8C0861D0(t);
    if (g_8C2179A0.b0 == 3) {
        fx = f_8C079918(f_8C089950, "Snow", 39, 2008, 0);
        if (fx) {
            w = fx->work;
            f_8C089C5A(w);
        }
    }
    if (g_8C2179A0.b0 == 4) {
        fx = f_8C079918(f_8C089194, "LensFlare", 39, 0, 0);
    }
}

/* the texture corners of a quad: (x0, y0) to (x0 + x1, y0 + y1) of a w x h texture */
void f_8C085AA4(VTX *v, float x0, float y0, float x1, float y1, float w, float h)
{
    float u0;
    float v0;
    float u1;
    float v1;

    u0 = x0 / w;
    u1 = x1 / w + u0;
    v0 = y0 / h;
    v1 = y1 / h + v0;
    v->u = u0;
    v->v = v0;
    v->col = -1;
    v->ocol = 0;
    v++;
    v->u = u0;
    v->v = v1;
    v->col = -1;
    v->ocol = 0;
    v++;
    v->u = u1;
    v->v = v0;
    v->col = -1;
    v->ocol = 0;
    v++;
    v->u = u1;
    v->v = v1;
    v->col = -1;
    v->ocol = 0;
}

/* the colours of a quad's corners, with one alpha */
void f_8C085B90(VTX *v, long c0, long c1, long c2, long c3, unsigned short a)
{
    v->col = (a & 255) << 24 | c0;
    v->ocol = 0;
    v++;
    v->col = (a & 255) << 24 | c1;
    v->ocol = 0;
    v++;
    v->col = (a & 255) << 24 | c2;
    v->ocol = 0;
    v++;
    v->col = (a & 255) << 24 | c3;
    v->ocol = 0;
}

/* where a piece of layer k is on the screen */
void f_8C085C10(long k, PLACE *p, PLACE *q, POS *out)
{
    short w6;
    short w4;
    short w2;
    short w0;

    w6 = g_8C2179A0.centre.x - g_8C2179A0.centre.x * g_8C217B8C[k].f0;
    w4 = g_8C2179A0.centre.y - g_8C2179A0.centre.y * g_8C217B8C[k].f4;
    if (p->b0 & 8) {
        w2 = p->w2 - w6;
    } else if (p->b0 & 4) {
        w2 = w6 + p->w2;
    } else {
        w2 = p->w2;
    }
    if (p->b0 & 1) {
        w0 = p->w4 - w4;
    } else if (p->b0 & 2) {
        w0 = p->w4 + w4;
    } else {
        w0 = p->w4;
    }
    out->x = w2 + q->w2;
    out->y = w0 + q->w4;
}

/* make the tasks of the stage's pieces: colour quads and textured panels */
void f_8C085D20(TASK *t)
{
    long i;
    long l120;
    TASK *tk;
    PLACE p108;
    PLACE p100;
    PIECE r80;
    PIECE r60;
    SPIECE *w;
    QUAD *q;
    long l48;
    CQUAD c28;
    TCUT s16;
    unsigned char n;
    char pad12[3];
    long l8;
    long l4;
    TSIZE s0;

    n = f_8C087530();
    for (i = 0; i < n; i++) {
        f_8C0875F8(&r80, i);
        if (r80.b15 & 32) {
            continue;
        }
        if (r80.b15 & 1) {
            tk = f_8C079918(f_8C08617C, "STAGE COLOR", 39, 240, t);
        } else {
            tk = f_8C079918(f_8C08617C, "STAGE PANEL", 39, 240, t);
        }
        if (tk) {
            w = tk->work;
            w->b3 = r80.w0;
            w->w0 = r80.w6;
            if (g_8C217B8C[w->b3].b22) {
                w->pt.z = -f_8C0858C4(w->b3, 0) + 11.8000002f;
            } else {
                w->pt.z = -f_8C0858C4(w->b3, 0) + 2.6f;
            }
            w->f4 = r80.w8 / 100;
            w->f8 = r80.w10 / 100;
            w->b2 = 0;
            q = &w->q;
            q->p4 = &g_8C12A914;
            q->l120 = 0;
            switch ((r80.b15 & 12) >> 2) {
            case 0:
                q->l120 = 0;
                break;
            case 1:
                q->l120 = 0;
                break;
            case 2:
                q->l120 = 8192;
                break;
            case 3:
                q->l120 = 0;
                break;
            }
            q->w134 = 0;
            q->w134 = 0;
            if (r80.b14 & 128) {
                q->l124 = 1;
            } else {
                q->l124 = 0;
            }
            q->b138 = r80.b16 & 3;
            if (r80.b15 & 2) {
                f_8C0875F8(&r60, r80.b17);
                p108.b0 = r60.b12;
                p108.w2 = r60.w2;
                p108.w4 = r60.w4;
                p100.b0 = r80.b12;
                p100.w2 = r80.w2;
                p100.w4 = r80.w4;
                f_8C085C10(r60.w0, &p108, &p100, &w->pt);
            } else {
                p108.b0 = r80.b12;
                p108.w2 = r80.w2;
                p108.w4 = r80.w4;
                p100.b0 = 0;
                p100.w2 = 0;
                p100.w4 = 0;
                f_8C085C10(w->b3, &p108, &p100, &w->pt);
            }
            if (r80.b15 & 1) {
                f_8C087800(&c28, r80.w6);
                q->w130 = c28.w0;
                q->w132 = c28.w2;
                q->b139 = 1;
                q->w128 = 0;
                f_8C085AA4(q->vtx, 0.0f, 0.0f, c28.w0, c28.w2, c28.w0, c28.w2);
                f_8C085B90(q->vtx, c28.c[0], c28.c[1], c28.c[2], c28.c[3], r80.b13);
            } else {
                f_8C0878B0(&s16, r80.w6);
                f_8C08796C(&s0, s16.w0);
                q->w130 = s16.w6;
                q->w132 = s16.w8;
                q->b139 = 0;
                q->w128 = s16.w0;
                f_8C085AA4(q->vtx, s16.w2, s16.w4, s16.w6, s16.w8, s0.w0, s0.w2);
                f_8C085B90(q->vtx, 0xFFFFFF, 0xFFFFFF, 0xFFFFFF, 0xFFFFFF, r80.b13);
            }
        }
    }
}

/* a stage piece's task: draw it unless the stage is hidden */
void f_8C08617C(TASK *t)
{
    long l52;
    long l48;
    long l44;
    long l40;
    long l36;
    long l32;
    long l28;
    long l24;
    float f20;
    float f16;
    long l12;
    long l8;
    SPIECE *w;
    long l0;

    f20 = 0.0f;
    f16 = 0.0f;
    if (!(g_8C2179C4.flags & 2)) {
        w = t->work;
        f_8C08660C(&w->pt, &w->q, w->b3, w->f4, w->f8, 0);
    }
}

/* make the tasks of the stage's objects */
void f_8C0861D0(TASK *t)
{
    SOBJ *w;
    unsigned char n;
    long l72;
    unsigned short i;
    TASK *tk;
    PLACE p56;
    PLACE p48;
    SOREC r32;
    SOREC r16;
    QUAD *q;
    long l8;
    long l4;
    long l0;

    l72 = 0;
    n = f_8C08750C();
    for (i = 0; i < n; i++) {
        f_8C087710(&r32, i);
        if (!(r32.b12 & 2)) {
            l72 = (long)(tk = f_8C079918(f_8C08B190, "", 39, 712, t));
            w = tk->work;
            w->b121 = r32.w0;
            f_8C089DA8(w->x292);
            f_8C08AC88(w);
            w->b708 = r32.b14;
            if (r32.b12 & 1) {
                f_8C087710(&r16, r32.w10);
                p56.b0 = r16.b13;
                p56.w2 = r16.w2;
                p56.w4 = r16.w4;
                p48.b0 = r32.b13;
                p48.w2 = r32.w2;
                p48.w4 = r32.w4;
                f_8C085C10(r16.w0, &p56, &p48, &w->pt);
            } else {
                p56.b0 = r32.b13;
                p56.w2 = r32.w2;
                p56.w4 = r32.w4;
                p48.b0 = 0;
                p48.w2 = 0;
                p48.w4 = 0;
                f_8C085C10(w->b121, &p56, &p48, &w->pt);
            }
            w->l112 = 0;
            w->l116 = 0;
            w->w132 = r32.w6;
            w->w134 = f_8C087ADC(w->w132);
            w->w136 = 0xFFFF;
            f_8C08AF10(w);
            f_8C086A00(w->m316);
            if (g_8C217B8C[w->b121].b22) {
                w->pt.z = -f_8C0858C4(w->b121, 1) + 11.8000002f;
            } else {
                w->pt.z = -f_8C0858C4(w->b121, 1) + 2.6f;
            }
            w->b120 = r32.w8;
            w->f124 = 1.0f;
            w->f128 = 1.0f;
            w->t76.f0 = 1.0f;
            w->t76.f4 = 1.0f;
            q = &w->q;
            q->l120 = 0;
            q->p4 = &g_8C12A914;
            q->l124 = 1;
            q->b138 = 0;
            q->w134 = 0;
            q->w136 = 0;
        }
    }
    return;
}

/* the stage task: redo the layers when asked, then draw */
void f_8C0864CA(TASK *t)
{
    if (g_8C2179C4.flags & 1) {
        if (!(g_8C2179C4.flags & 2)) {
            f_8C08733C();
        }
        g_8C2179C4.flags &= 0xFFFE;
    }
    if (g_8C2179C4.flags & 8) {
        f_8C087BE8();
    }
    f_8C08709E();
}

/* where layer k sits on the screen: x, or y when y is set */
short f_8C08651C(long k, long y)
{
    long l40;
    long l36;
    long l32;
    long l28;
    float cx;
    float cy;
    long l16;
    long l12;
    float sx;
    float sy;
    short px;
    short py;

    cx = g_8C27CAC4.x;
    cy = g_8C27CAC4.y;
    sx = (g_8C27CAA8.x - cx) / cx;
    sy = (g_8C27CAA8.y - cy) / cy;
    px = sx * (g_8C2179A0.centre.x - g_8C2179A0.centre.x * g_8C217B8C[k].f0);
    py = sy * (g_8C2179A0.centre.y - g_8C2179A0.centre.y * g_8C217B8C[k].f4);
    if (y) {
        return py;
    } else {
        return px;
    }
}

/* draw a quad of the stage at pt, scaled by sx and sy, moving with layer k */
void f_8C08660C(POS *pt, QUAD *q, unsigned char k, float sx, float sy, long tex)
{
    float x;
    float y;
    float w;
    float h;
    float cx;
    float cy;
    long l16;
    long l12;
    float scx;
    float scy;
    short ox;
    short oy;

    cx = g_8C27CAC4.x;
    cy = g_8C27CAC4.y;
    scx = (g_8C27CAA8.x - cx) / cx;
    scy = (g_8C27CAA8.y - cy) / cy;
    ox = scx * (g_8C2179A0.centre.x - g_8C2179A0.centre.x * g_8C217B8C[k].f0);
    oy = scy * (g_8C2179A0.centre.y - g_8C2179A0.centre.y * g_8C217B8C[k].f4);
    x = pt->x + q->w134 + ox + g_8C2179C4.dx;
    y = pt->y + q->w136 + oy + g_8C2179C4.dy;
    w = q->w130 * sx;
    h = q->w132 * sy;
    if (q->b138 & 2) {
        q->vtx[0].x = x;
        q->vtx[1].x = x;
        q->vtx[2].x = x - w;
        q->vtx[3].x = x - w;
    } else {
        q->vtx[0].x = x;
        q->vtx[1].x = x;
        q->vtx[2].x = x + w;
        q->vtx[3].x = x + w;
    }
    if (q->b138 & 1) {
        q->vtx[0].y = y;
        q->vtx[1].y = y - h;
        q->vtx[2].y = y;
        q->vtx[3].y = y - h;
    } else {
        q->vtx[0].y = y;
        q->vtx[1].y = y + h;
        q->vtx[2].y = y;
        q->vtx[3].y = y + h;
    }
    q->vtx[0].z = pt->z;
    q->vtx[1].z = pt->z;
    q->vtx[2].z = pt->z;
    q->vtx[3].z = pt->z;
    if (tex) {
        njTextureFilterMode(q->l120);
        njSetTexture(q->p4);
        njSetTextureNum(q->w128);
        f_8C0932D8(q->vtx, 4, q->l124, 0);
    } else {
        f_8C092CFC(q, 0);
    }
    return;
}

/* an object's task: move it and put it in the list */
void f_8C086920(SOBJ *w)
{
    if (!(g_8C2179C4.flags & 2)) {
        f_8C089DFA(w);
        f_8C08AD16(w, w->x292, w->b120);
        f_8C084D66(&w->t76);
        w->f124 = w->t76.f0;
        w->f128 = w->t76.f4;
        f_8C086998(w);
        f_8C086A8A(w);
    }
}

/* where an object is off the screen: 8 when not in x, 16 when not in y */
unsigned short f_8C086998(SOBJ *w)
{
    unsigned short m;
    short s0;

    m = 0;
    m = f_8C0966B2(w) | f_8C096722(w);
    if (!(m & 0xF0)) {
        w->b628 |= 8;
    }
    if (!(m & 15)) {
        w->b628 |= 16;
    }
    return m;
}

/* clear an object's motion */
int f_8C086A00(SMOT *m)
{
    m->b0 = 0;
    m->w2 = 0;
    m->l4 = 0;
    m->w8 = 0xFFFF;
    m->w12 = 0;
    m->w14 = 0;
    m->w16 = 0;
    m->b18 = 0;
    m->b19 = 0;
    m->b20 = 0;
    m->c22.b0 = 0;
    m->c22.b1 = 0;
    m->c22.b2 = 0;
    m->c22.b3 = 0;
    m->c22.b4 = 255;
    m->c22.w14 = 0;
    return 0;
}

/* put an object in the list to draw */
void f_8C086A8A(SOBJ *w)
{
    if (g_8C217D40 < sizeof(g_8C217D44) / sizeof(g_8C217D44[0])) {
        g_8C217D44[g_8C217D40] = w;
        g_8C217D40++;
    } else {
        njPrint(LOC(15, 5), "Stage Buff Over Err");
        f_8C0950EE();
    }
}

/* empty the list of objects */
void f_8C086AE8(void)
{
    unsigned long i;

    g_8C217D40 = 0;
    for (i = 0; i < sizeof(g_8C217D44) / sizeof(g_8C217D44[0]); i++) {
        g_8C217D44[i] = 0;
    }
}

/* draw the objects in the list, then empty it */
void f_8C086B16(void)
{
    unsigned long i;

    for (i = 0; i < g_8C217D40; i++) {
        f_8C086B6C(g_8C217D44[i]);
    }
    g_8C2179D4 = g_8C217D40;
    g_8C217D40 = 0;
}

/* draw an object: each part in use, then the object itself */
void f_8C086B6C(SOBJ *w)
{
    float f100;
    float f96;
    long l92;
    SMOT *m;
    QUAD *q;
    TCUT tc;
    TSIZE ts;
    long l64;
    long l60;
    float v[8];
    short x;
    short y;
    long l20;
    long l16;
    long l12;
    long l8;
    long l4;
    long i;

    f100 = 0.0f;
    f96 = 0.0f;
    q = &w->q;
    if (g_8C35AB38[0] & 1024) {
        x = w->pt.x;
        y = w->pt.y;
        v[0] = x - 8;
        v[1] = y;
        v[2] = x + 8;
        v[3] = y;
        v[4] = x;
        v[5] = y - 8;
        v[6] = x;
        v[7] = y + 8;
        f_8C0934AE(1.0f, 0xFF00FF, 0, v, w->pt.z + 0.00100000005f, 4);
    }
    for (i = 0; i < 6; i++) {
        q->p4 = &g_8C12A914;
        q->l124 = 1;
        m = &w->m316[i];
        if (m->b0) {
            q->b138 = m->b20 ^ w->b120;
            if (q->b138 & 2) {
                q->w134 = -(short)njRoundOff(m->w14 * w->f124);
            } else {
                q->w134 = njRoundOff(m->w14 * w->f124);
            }
            if (q->b138 & 1) {
                q->w136 = -(short)njRoundOff(m->w16 * w->f128);
            } else {
                q->w136 = njRoundOff(m->w16 * w->f128);
            }
            f_8C0878B0(&tc, m->w8);
            f_8C08796C(&ts, tc.w0);
            q->l120 = 0;
            switch (m->b21) {
            case 0:
                q->l120 = 0;
                break;
            case 1:
                q->l120 = 0;
                break;
            case 2:
                q->l120 = 8192;
                break;
            case 3:
                q->l120 = 0;
                break;
            }
            q->w130 = tc.w6;
            q->w132 = tc.w8;
            q->b139 = 0;
            q->w128 = tc.w0;
            f_8C085AA4(q->vtx, tc.w2, tc.w4, tc.w6, tc.w8, ts.w0, ts.w2);
            f_8C08552E(&m->c22);
            f_8C085B90(q->vtx, 0xFFFFFF, 0xFFFFFF, 0xFFFFFF, 0xFFFFFF, m->c22.b4);
            f_8C086EFC(w);
        }
    }
}

/* draw an object's quad */
void f_8C086EFC(SOBJ *w)
{
    char l32[36];
    float f28;
    float f24;
    float f20;
    float f16;
    char l0[16];

    f28 = 0.0f;
    f24 = 0.0f;
    f20 = 0.0f;
    f16 = 0.0f;
    f_8C08660C(&w->pt, &w->q, w->b121, w->f124, w->f128, 1);
}

/* hold the stage (0) or let it go (1), and redo the layers */
void f_8C086F54(long m)
{
    switch (m) {
    case 1:
        g_8C2179C4.flags &= 0xFFFD;
        break;
    case 0:
        g_8C2179C4.flags |= 2;
        break;
    }
    g_8C2179C4.flags |= 1;
    return;
}

/* reset a quad's texture and placing */
void f_8C086F9C(QUAD *q)
{
    q->l120 = 0;
    q->p4 = &g_8C12A914;
    q->l124 = 1;
    q->b138 = 0;
    q->w134 = 0;
    q->w136 = 0;
}

/* start a shake of the stage: small, middle or big */
void f_8C086FE0(long k)
{
    g_8C2179C4.flags |= 20;
    switch (k) {
    case 0:
        g_8C2179C4.b9 = 1;
        g_8C2179C4.w12 = 0;
        g_8C2179C4.w14 = 4;
        g_8C2179C4.b7 = 20;
        g_8C2179C4.b6 = 1;
        break;
    case 1:
        g_8C2179C4.b9 = 1;
        g_8C2179C4.w12 = 0;
        g_8C2179C4.w14 = 8;
        g_8C2179C4.b7 = 20;
        g_8C2179C4.b6 = 2;
        break;
    case 2:
        g_8C2179C4.b9 = 1;
        g_8C2179C4.w12 = 0;
        g_8C2179C4.w14 = 12;
        g_8C2179C4.b7 = 20;
        g_8C2179C4.b6 = 3;
        break;
    }
    g_8C2179C4.b10 = 0;
    g_8C2179C4.b8 = 0;
    return;
}

/* a frame of the shake */
void f_8C08709E(void)
{
    if (g_8C2179C4.flags & 4) {
        if (g_8C2179C4.b10 >= g_8C2179C4.b9) {
            g_8C2179C4.b10 = 0;
            g_8C2179C4.w12 = -g_8C2179C4.w12;
            g_8C2179C4.w14 = -g_8C2179C4.w14;
            if (g_8C27CAB4 >= g_8C2179A0.h + -512) {
                g_8C2179C4.dx = g_8C2179C4.w12;
                g_8C2179C4.dy = g_8C2179C4.w14 + njAbs(g_8C2179C4.w14);
            } else {
                g_8C2179C4.dx = g_8C2179C4.w12;
                g_8C2179C4.dy = g_8C2179C4.w14 - njAbs(g_8C2179C4.w14);
            }
        }
        g_8C2179C4.b10++;
        g_8C2179C4.b8++;
        if (g_8C2179C4.b8 >= g_8C2179C4.b7) {
            g_8C2179C4.flags &= 0xFFFB;
            g_8C2179C4.b6 = 0;
        }
    } else {
        g_8C2179C4.dx = 0;
        g_8C2179C4.dy = 0;
        g_8C2179C4.b6 = 0;
    }
    g_8C2179C4.flags &= 0xFFEF;
    return;
}

/* block k of the stage's data: a table of offsets at its start */
void *f_8C0871D4(unsigned char k)
{
    unsigned char *b;
    unsigned char *p;
    unsigned short off;
    short s0;

    b = g_8C2179A0.data;
    if (b) {
        p = b + k * 2;
        off = *(unsigned short *)p;
        p = b + off;
        return p;
    } else {
        return 0;
    }
}

/* the stage's size, and where the fighters can go */
int f_8C08721C(void)
{
    unsigned short *p;
    long l8;
    long l4;
    long l0;

    p = f_8C0871D4(2);
    g_8C2179A0.w = *p++;
    g_8C2179A0.h = *p++;
    if (g_8C2179A0.w <= 0) {
        g_8C2179A0.w = 1526;
    }
    if (g_8C2179A0.h <= 0) {
        g_8C2179A0.h = 704;
    }
    g_8C2179A0.hw = g_8C2179A0.w / 2;
    g_8C2179A0.hh = g_8C2179A0.h / 2;
    g_8C2179A0.centre.x = g_8C2179A0.w / 2;
    g_8C2179A0.centre.y = g_8C2179A0.h + -240;
    g_8C2179A0.left = 0;
    g_8C2179A0.right = g_8C2179A0.w;
    g_8C2179A0.top = 0;
    g_8C2179A0.bottom = g_8C2179A0.h;
    g_8C217998.top = g_8C2179A0.top;
    g_8C217998.floor = g_8C2179A0.bottom - 32;
    g_8C217998.left = g_8C2179A0.left + 32;
    g_8C217998.right = g_8C2179A0.right - 32;
    return 0;
}

/* the colour behind the stage */
int f_8C08733C(void)
{
    unsigned long *p;
    unsigned long c2;
    unsigned long c1;
    unsigned long c0;

    p = f_8C0871D4(3);
    c0 = *p++;
    c1 = *p++;
    c2 = *p++;
    njSetBackColor(c0, c1, c2);
    return 0;
}

/* the stage's fog */
int f_8C087390(void)
{
    unsigned char *p;
    unsigned short *q;
    unsigned long v;

    p = f_8C0871D4(3);
    q = (unsigned short *)(p += 12);
    g_8C35AB2C = *q++;
    v = *q;
    g_8C35AB30 = ((v >> 8) & 255) / 100.0f;
    g_8C35AB34 = v;
    return 0;
}

/* the stage's layers: how they scroll, how deep, their lights */
int f_8C087404(void)
{
    unsigned short w;
    unsigned short *p;
    float *q;
    long i;
    long l4;
    LAYER *l;

    p = f_8C0871D4(7);
    g_8C217D1C = *p++;
    for (i = 0; i < g_8C217D1C; i++) {
        l = &g_8C217B8C[i];
        q = (float *)p;
        l->f0 = *q++;
        l->f4 = *q++;
        p = (unsigned short *)q;
        w = *p++;
        l->f8 = w & 0x7FFF;
        l->b22 = (w >> 15) & 1;
        w = *p++;
        l->f16 = (w & 255) * 0.01f;
        l->f12 = ((w >> 8) & 255) * 0.01f;
        l->b20 = 0;
        l->b21 = 0;
    }
    return 0;
}

/* how many objects the stage has */
int f_8C08750C(void)
{
    unsigned short *p;

    p = f_8C0871D4(11);
    return *p;
}

/* how many pieces the stage has */
int f_8C087530(void)
{
    unsigned short *p;

    p = f_8C0871D4(10);
    return *p;
}

/* how many records block 4 has */
int f_8C087550(void)
{
    unsigned short *p;

    p = f_8C0871D4(4);
    return *p;
}

/* record i of block 4 (16 bytes each) */
unsigned short *f_8C087570(long i)
{
    unsigned short n;
    unsigned short *p;

    p = f_8C0871D4(4);
    n = *p++;
    if (n >= i) {
        p += i * 8;
    }
    return p;
}

/* record i of block 5 (16 bytes each) */
unsigned short *f_8C0875B4(long i)
{
    unsigned short n;
    unsigned short *p;

    p = f_8C0871D4(5);
    n = *p++;
    if (n >= i) {
        p += i * 8;
    }
    return p;
}

/* piece i of the stage, unpacked */
long f_8C0875F8(PIECE *r, long i)
{
    unsigned short w;
    unsigned short n;
    unsigned short *p;

    p = f_8C0871D4(10);
    n = *p++;
    if (n >= i) {
        p += i * 7;
        w = *p++;
        r->w0 = w & 31;
        r->b12 = (w >> 12) & 15;
        r->w2 = *p++;
        r->w4 = *p++;
        w = *p++;
        r->w6 = (unsigned char)w;
        r->b16 = (w >> 8) & 3;
        r->b15 = (w >> 10) & 63;
        r->w8 = *p++;
        r->w10 = *p++;
        w = *p++;
        r->b13 = w;
        r->b14 = (w >> 8) & 128;
        r->b17 = (w >> 8) & 127;
        return 0;
    } else {
        return -1;
    }
}

/* object i of the stage, unpacked */
long f_8C087710(SOREC *r, long i)
{
    unsigned short w;
    unsigned short n;
    unsigned short *p;

    p = f_8C0871D4(11);
    n = *p++;
    if (n >= i) {
        p += i * 5;
        w = *p++;
        r->w0 = w & 31;
        r->b13 = (w >> 12) & 15;
        r->b14 = (w >> 10) & 3;
        r->w2 = *p++;
        r->w4 = *p++;
        w = *p++;
        r->w6 = w & 16383;
        r->w8 = (w >> 14) & 3;
        w = *p++;
        r->w10 = w & 16383;
        r->b12 = (w >> 14) & 3;
        return 0;
    } else {
        return -1;
    }
}

/* colour quad i of the stage: its size and corners */
long f_8C087800(CQUAD *c, long i)
{
    unsigned short n;
    unsigned short *p;
    unsigned long *q;

    p = f_8C0871D4(9);
    n = *p++;
    if (n >= i) {
        p += i * 10;
        c->w0 = *p++;
        c->w2 = *p++;
        q = (unsigned long *)p;
        c->c[0] = *q++;
        c->c[1] = *q++;
        c->c[2] = *q++;
        c->c[3] = *q++;
        return 0;
    } else {
        return -1;
    }
}

/* texture cut i of the stage */
long f_8C0878B0(TCUT *c, long i)
{
    unsigned short w;
    unsigned short n;
    unsigned short *p;

    p = f_8C0871D4(8);
    n = *p++;
    if (n >= i) {
        p += i * 5;
        c->w0 = *p++;
        c->w2 = *p++;
        c->w4 = *p++;
        c->w6 = *p++;
        c->w8 = *p++;
        c->w10 = (c->w0 & 0x8000) >> 15;
        c->w0 &= 32767;
        return 0;
    } else {
        return -1;
    }
}

/* the size of texture i of the stage */
long f_8C08796C(TSIZE *z, long i)
{
    unsigned short w;
    unsigned short n;
    unsigned short *p;

    p = f_8C0871D4(6);
    n = *p++;
    if (n >= i) {
        p += i * 2;
        z->w0 = *p++;
        z->w2 = *p++;
        return 0;
    } else {
        return -1;
    }
}

/* whether pt is inside one of the stage's floors for fighter k, m above it */
long f_8C0879D6(long k, SPOINT *pt, long m)
{
    unsigned short w;
    unsigned short n;
    unsigned short *p;
    unsigned short x[2];
    unsigned short y[2];
    long i;

    p = f_8C0871D4(1);
    n = *p++;
    for (i = 0; i < n; i++) {
        x[0] = *p++;
        x[1] = *p++;
        y[0] = *p++;
        y[1] = *p++;
        if (x[0] <= pt->x && pt->x <= x[1] && pt->y >= g_8C2179A0.h - y[k] - m) {
            return 1;
        }
    }
    return 0;
}

/* block k of the objects' motion data: a table of offsets at its start */
void *f_8C087A96(unsigned char k)
{
    unsigned char *b;
    unsigned char *p;
    unsigned short off;
    short s0;

    b = g_8C2179A0.mdata;
    if (b) {
        p = b + k * 2;
        off = *(unsigned short *)p;
        p = b + off;
        return p;
    } else {
        return 0;
    }
}

/* the motion of an object's set m: one of its four, at random, skipping the empty ones */
short f_8C087ADC(unsigned short m)
{
    unsigned short n;
    unsigned short *p;
    short k;
    long i;
    unsigned short r;

    r = 0;
    p = f_8C087A96(0);
    n = *p++;
    if (n >= m) {
        p += m * 4;
        k = rand() * (4.0f / 32768.0f);
        for (i = 0; i < 4; i++) {
            r = p[(k + i) % 4];
            if (r != 0xFFFF) {
                break;
            }
        }
        return r;
    } else {
        return 0;
    }
}

/* entry m of the motion data's second block */
long f_8C087B98(unsigned short m)
{
    long l16;
    long l12;
    long l8;
    unsigned short r;
    unsigned short n;
    unsigned short *p;

    p = f_8C087A96(1);
    n = *p++;
    if (n >= m) {
        r = p[m];
        return r;
    } else {
        return -1;
    }
}

/* what this file reads of the object a fighter holds */
typedef struct {
    char unk0[32];
    short w32;                  /* 32 */
} HELD;

/* what this file reads of a fighter */
typedef struct {
    short w0;                   /* 0: x */
    char unk2[8];
    short w10;                  /* 10 */
    char unk12[2];
    short w14;                  /* 14 */
    char unk16[2];
    short w18;                  /* 18 */
    char unk20[40];
    short w60;                  /* 60 */
    char unk62[158];
    unsigned long l220;         /* 220: state flags */
    char unk224[856];
    unsigned char b1080;        /* 1080 */
    char unk1081[419];
    HELD *p1500;                /* 1500 */
} FIGHTER;

/* a snowflake (20 bytes) */
typedef struct {
    float x;                    /* 0 */
    float y;                    /* 4 */
    float z;                    /* 8: near or far */
    float dy;                   /* 12: how fast it falls */
    unsigned char b16;          /* 16: its size */
    char pad17[3];
} FLAKE;

/* the snow's work area */
typedef struct {
    FLAKE f[50];
} SNOW;

/* the snowstorm's work area (2008 bytes) */
typedef struct {
    FLAKE f[100];
    float wind;                 /* 2000 */
    long timer;                 /* 2004: frames until the wind changes */
} STORM;

extern short g_8C27CAD2;            /* how far the stage moved this frame */

void njColorBlendingMode(long target, long mode);
void f_8C079B32(void (*func)(TASK *t), TASK *t);
void f_8C079B50(TASK *t);
void f_8C07A156(const char *name);
unsigned short f_8C07A52A(long port, long which);
void f_8C0B9354(void);
void f_8C060B48(void);
void f_8C095854(void);
void f_8C079850(void);
void f_8C0A0906(void);
void f_8C0A9C54(void);
void f_8C060FF2(void);
void f_8C061084(unsigned short first, unsigned short last, float z0, float dz);
void f_8C0DB690(void);
void f_8C087E48(TASK *t);
void f_8C087F40(TASK *t);
void f_8C087F6C(TASK *t);
void f_8C087F86(TASK *t);
void f_8C0880B8(void);
void f_8C0880F8(void);
short f_8C0886AC(void);
void f_8C0859A4(void);
void f_8C088010(TASK *t);
void f_8C0DB580(void);
void f_8C093654(float wd, unsigned long col, long a, float *v, float z, long n);
void f_8C0A2038(void);
void f_8C060E54(void);
void f_8C08900C(void);
extern unsigned long g_8C18929C[8]; /* the debug pad: 0 held, 2 repeated, 6 pressed */
extern char g_8C12B080;
extern float g_8C131A98;            /* the 3D camera */
extern float g_8C131A9C;
extern float g_8C131AA0;
void f_8C0C8758(unsigned long col);
void f_8C0C8774(long x, ...);
int sprintf(char *s, const char *fmt, ...);
unsigned long *f_8C0E9498(char *name, long a, long b);
char f_8C0E9478(void);
unsigned long *f_8C0EBEEC(unsigned long *p);
void f_8C0BEB70(unsigned long **pp);
long f_8C091E82(void);
void f_8C091F22(NJS_TEXLIST *tl);
void njSetPaletteMode(long mode);
void njSetPaletteData(long offset, long count, void *data);
void njSetTextureInfo(NJS_TEXINFO *info, void *tex, long type, long w, long h);
void njSetTextureName(NJS_TEXNAME *name, void *addr, unsigned long index, unsigned long attr);
void f_8C060D00(long data, long start, NJS_TEXLIST *tl, long slot, long count);
long f_8C0BC214(const char *dir, char *name, long n);
void f_8C0A9CB8(void);
int f_8C087550(void);
void f_8C0937F8(NJS_POLYGON_VTX *v, long n, long trans);
void f_8C0BEA54(long n);
void njReleaseTexture(NJS_TEXLIST *tl);
unsigned long *f_8C0BD75E(char *name);
void nuLoadTexture(NJS_TEXLIST *tl);

/* the debug flags: 4 and 8 keep the fighters in place as the stage moves */
char g_8C12A91C = 0;               /* the layer picked on the debug screen */
unsigned char g_8C12A91D = 0;

/* the effects' textures */
char *g_8C12A920[4] = { "TAMA1.lz", "WA1.lz", "NIJI1.lz", "TAMA2.lz" };

/* the file's variables, in the order they have in RAM (8C217E48-8C217F20) */
NJS_TEXNAME g_8C217E48[4];              /* the effects' textures */
NJS_TEXINFO g_8C217E78[4];
unsigned long *g_8C217F08[4];           /* the effects' files */
unsigned long *g_8C217F18;              /* the stage's data file */
unsigned long *g_8C217F1C;              /* the file being loaded */

NJS_TEXLIST g_8C12A930 = { g_8C217E48, 4 };

unsigned long g_8C12A938 = 0xFFFFFFFF;    /* the debug screen's colour */
unsigned char g_8C12A93C = 0;               /* the director is running */
char g_8C12A93D = 0;                /* leave the debug screen */
long g_8C12A940 = 0;

/* the lens flare: where each of its seven pieces sits on the line from the sun to the screen's
 * centre, and how big */
float g_8C12A944[7] = { 0.65f, 0.74000001f, 0.84f, 0.85000003f, 0.9f, 0.97000003f, 1.0f };
float g_8C12A960[7] = { 0.80000002f, 0.60000003f, 0.7f, 0.40000001f, 0.5f, 1.0f, 1.0f };
/* the flare's ends: 0-1 the start of its line, 2-3 where it goes, 4-5 the sun */
long g_8C12A97C[6] = { 320, 180, 480, 240, 1536, -352 };

/* how bright the flare is as the camera moves: -1 takes the mean of the two around it */
typedef struct {
    short x;
    short a;
} FLAREKEY;

FLAREKEY g_8C12A994[10] = {
    { 0, 0 }, { 320, 0 }, { 466, -1 }, { 655, 219 }, { 671, 25 },
    { 735, 219 }, { 751, 25 }, { 752, 219 }, { 896, -1 }, { 1536, 255 },
};
long g_8C12A9BC = 9;

/* the debug screen's background: a quad over the whole screen */
void f_8C087BE8(void)
{
    NJS_POLYGON_VTX v[4];

    njColorBlendingMode(0, 5);
    njColorBlendingMode(1, 11);
    v[0].x = 0.0f;
    v[0].y = 0.0f;
    v[0].z = 2.65f;
    v[0].col = g_8C12A938;
    v[1].x = 0.0f;
    v[1].y = 480.0f;
    v[1].z = 2.65f;
    v[1].col = g_8C12A938;
    v[2].x = 640.0f;
    v[2].y = 0.0f;
    v[2].z = 2.65f;
    v[2].col = g_8C12A938;
    v[3].x = 640.0f;
    v[3].y = 480.0f;
    v[3].z = 2.65f;
    v[3].col = g_8C12A938;
    njDrawPolygon(v, 4, 1);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
}

/* keep a fighter where it is on the screen while the debug screen moves the stage */
void f_8C087CAA(FIGHTER *o)
{
    HELD *p;
    long l0;

    if (o->l220 & 0x8300) {
        if (g_8C12A91D & 4) {
            o->w0 -= g_8C27CAD2;
            o->w18 = o->w0;
            o->w60 = o->w0;
            o->w10 = o->w0;
            o->w14 = o->w0;
        }
    } else if (o->l220 & 0x40000) {
        p = o->p1500;
        if (g_8C12A91D & 8) {
            o->w0 -= g_8C27CAD2;
            o->w18 = o->w0;
            o->w60 = o->w0;
            o->w10 = o->w0;
            o->w14 = o->w0;
        }
    } else if (g_8C12A91D & 8) {
        if (!(o->b1080 & 128)) {
            p = o->p1500;
            if (p->w32) {
                o->w0 -= g_8C27CAD2;
                o->w18 = o->w0;
                o->w60 = o->w0;
                o->w10 = o->w0;
                o->w14 = o->w0;
            }
        }
    }
}

/* the director's task while running: open the debug screen with a button */
void f_8C087DD4(TASK *t)
{
    unsigned long b;

    njSetBackColor(0, 0xFFFF00, 0);
    b = f_8C07A52A(0, 2);
    f_8C0B9354();
    if (b & 0x3F00) {
        f_8C060B48();
        f_8C07A156("STAGE DEBUG");
        f_8C079B32(f_8C087E48, t);
    }
}

/* the debug screen: reset the scheduler and the sprites, start the director */
void f_8C087E48(TASK *t)
{
    f_8C095854();
    f_8C079850();
    f_8C0A0906();
    f_8C0A9C54();
    g_8C12A93C = 0;
    g_8C12A93D = 0;
    f_8C060FF2();
    f_8C061084(1, 5, 3.0f, 0.01f);
    f_8C061084(6, 100, 15.0f, 0.01f);
    f_8C061084(256, 300, 2.6f, 0.0001f);
    f_8C0DB690();
    f_8C079918(f_8C087F86, "Stage Director", 15, 4, 0)->work;
    f_8C07A156("STAGE DEBUG");
    f_8C079B32(f_8C087F40, t);
}

/* wait until the debug screen is left */
void f_8C087F40(TASK *t)
{
    if (g_8C12A93D) {
        f_8C079B32(f_8C087F6C, t);
    }
}

/* leave the debug screen */
void f_8C087F6C(TASK *t)
{
    f_8C0880B8();
    f_8C079B50(t);
}

/* the director: load the stage set by the menu, then run it */
void f_8C087F86(TASK *t)
{
    switch (g_8C12A93C) {
    case 0:
        g_8C2179A0.b0 = g_8C2179A0.b1;
        g_8C217E44 = 0;
        g_8C12A93C++;
    case 1:
        if (f_8C0886AC()) {
            g_8C12A93C++;
        }
        break;
    case 2:
        f_8C0859A4();
        f_8C079B32(f_8C088010, t);
        break;
    }
}

/* a frame of the debug screen: its menu, then the camera's frame in red */
void f_8C088010(TASK *t)
{
    float v[10];

    f_8C0880F8();
    f_8C0DB580();
    v[0] = g_8C27CAA8.x0;
    v[2] = v[0];
    v[4] = g_8C27CAA8.x1;
    v[6] = v[4];
    v[8] = v[0];
    v[1] = g_8C27CAA8.y0;
    v[3] = g_8C27CAA8.y1;
    v[5] = v[3];
    v[7] = v[1];
    v[9] = v[1];
    f_8C093654(1.0f, 0xFF0000, 0, v, 3.0f, 5);
}

/* stop the stage */
void f_8C0880B8(void)
{
    f_8C079850();
    f_8C0A0906();
    f_8C0A2038();
    f_8C0A9C54();
    f_8C060E54();
    f_8C08900C();
}

/* the debug screen's menu: move the camera, switch layers, move the 3D camera */
void f_8C0880F8(void)
{
    long i;
    short s138;
    unsigned char d;
    char buf[129];
    long page;
    long sel;

    page = 0;
    if (g_8C18929C[0] & 0x20000000) {
        page = 1;
        sel = 0;
    }
    if (g_8C18929C[0] & 0x08000000) {
        page = 2;
        sel = 1;
    }
    if (g_8C18929C[0] & 64) {
        page = 3;
    }
    d = 1;
    if (g_8C18929C[0] & 0x40000000) {
        d = 8;
    }
    if (g_8C18929C[0] & 0x80000000) {
        d = 16;
    }
    if (g_8C18929C[1] & 1) {
        d = 32;
    }
    if (g_8C18929C[1] & 2) {
        d = 48;
    }
    if (g_8C18929C[1] & 4) {
        d = 52;
    }
    if (g_8C18929C[6] & 256) {
        g_8C12B080 ^= 1;
        g_8C12B080 &= 1;
    }
    switch (page) {
    case 0:
        if (g_8C18929C[2] & 0x40000) {
            g_8C27CAA8.y -= d;
        }
        if (g_8C18929C[2] & 0x20000) {
            g_8C27CAA8.y += d;
        }
        if (g_8C18929C[2] & 0x10000) {
            g_8C27CAA8.x -= d;
        }
        if (g_8C18929C[2] & 0x8000) {
            g_8C27CAA8.x += d;
        }
        if (g_8C27CAA8.zoom * 640.0f >= g_8C2179A0.w) {
            g_8C27CAA8.zoom = g_8C2179A0.w / 640;
        }
        if (g_8C27CAA8.zoom * 480.0f >= g_8C2179A0.h) {
            g_8C27CAA8.zoom = g_8C2179A0.h / 480;
        }
        if (g_8C27CAA8.x <= 0) {
            g_8C27CAA8.x = 0;
        }
        if (g_8C27CAA8.x >= g_8C2179A0.w - 640) {
            g_8C27CAA8.x = g_8C2179A0.w - 640;
        }
        if (g_8C27CAA8.y <= 0) {
            g_8C27CAA8.y = 0;
        }
        if (g_8C27CAA8.y >= g_8C2179A0.h - 480) {
            g_8C27CAA8.y = g_8C2179A0.h - 480;
        }
        f_8C0DB580();
        break;
    case 1:
    case 2:
        if (g_8C18929C[7] & 0x40000) {
            if (--g_8C12A91C < 0) {
                g_8C12A91C = g_8C217D1C - 1;
            }
        }
        if (g_8C18929C[7] & 0x20000) {
            g_8C12A91C++;
            if (g_8C12A91C >= g_8C217D1C) {
                g_8C12A91C = 0;
            }
        }
        if (g_8C18929C[7] & 0x10000) {
            g_8C217D1D[g_8C12A91C][sel] ^= 1;
        }
        if (g_8C18929C[7] & 0x8000) {
            g_8C217D1D[g_8C12A91C][sel] ^= 1;
        }
        if (sel == 0) {
            f_8C0C8774(5, 4, "PANEL");
        } else {
            f_8C0C8774(5, 4, "ACTER");
        }
        for (i = 0; i < g_8C217D1C; i++) {
            if (g_8C12A91C == i) {
                f_8C0C8758(0xFFFF0000);
            } else {
                f_8C0C8758(-1);
            }
            if (g_8C217D1D[i][sel] & 1) {
                f_8C0C8774(5, i + 5, "LAYER%02d:OFF", i);
            } else {
                f_8C0C8774(5, i + 5, "LAYER%02d:ON", i);
            }
        }
        f_8C0C8758(-1);
        f_8C0C8774(5, i + 5, "ACTER:%d", g_8C2179D4);
        break;
    case 3:
        if (g_8C18929C[2] & 0x40000) {
            g_8C131A9C -= d;
        }
        if (g_8C18929C[2] & 0x20000) {
            g_8C131A9C += d;
        }
        if (g_8C18929C[2] & 0x10000) {
            g_8C131A98 -= d;
        }
        if (g_8C18929C[2] & 0x8000) {
            g_8C131A98 += d;
        }
        if (g_8C18929C[2] & 2048) {
            g_8C131AA0 -= d * 10;
        }
        if (g_8C18929C[2] & 16384) {
            g_8C131AA0 += d * 10;
        }
        if (g_8C18929C[1] & 256) {
            g_8C131A98 = 320.0f;
            g_8C131A9C = 240.0f;
            g_8C131AA0 = 540.0f;
        }
        f_8C0C8774(5, 4, "CAMERA");
        sprintf(buf, "%d-%d", g_8C27CAA8.x, g_8C27CAA8.y);
        f_8C0C8774(5, 5, buf);
        break;
    }
}

/* load the stage, a step a frame: its data, its textures and palette, the effects' textures,
 * its sounds. 1 when done */
short f_8C0886AC(void)
{
    char name[32];
    long i;
    long l28;
    unsigned long *base;
    unsigned long count;
    unsigned long entry;
    unsigned long kind;
    unsigned long off;
    unsigned long *p;
    long n;

    n = 0;
    switch (g_8C217E44) {
    case 0:
        sprintf(name, "ST_%02X_DT.pk", g_8C2179A0.b0);
        g_8C217F18 = f_8C0E9498(name, 254, 13200);
        g_8C217E44++;
        break;
    case 1:
        if (f_8C0E9478() != 1) {
            break;
        }
        base = g_8C217F18;
        count = *base;
        for (i = 0; i < count; i++) {
            entry = (base + i)[1];
            kind = (entry >> 24) & 255;
            off = entry & 0xFFFFFF;
            switch (kind) {
            case 0:
                g_8C2179A0.data = (unsigned char *)base + off;
                break;
            case 1:
                g_8C2179A0.mdata = (unsigned char *)base + off;
                break;
            case 2:
                g_8C2179A0.p32 = (unsigned char *)base + off;
                break;
                break;      /* a second break in SNK's source: no code, but SHC's registers move on */
            case 3:
                f_8C060D00((long)base, 3, &g_8C12A914, 1, 256);
                break;
            default:
                break;
            }
        }
        g_8C217E44++;
        break;
    case 2:
        sprintf(name, "ST_%02X_GP.lz", g_8C2179A0.b0);
        g_8C217F1C = f_8C0E9498(name, 254, 13200);
        g_8C217E44++;
        break;
    case 3:
        if (f_8C0E9478() != 1) {
            break;
        }
        p = g_8C217F1C;
        g_8C217F1C = f_8C0EBEEC(p);
        f_8C0BEB70(&p);
        g_8C217E44++;
        break;
    case 4:
        base = g_8C217F1C;
        count = *base;
        entry = base[1];
        kind = (entry >> 24) & 255;
        off = entry & 0xFFFFFF;
        p = (unsigned long *)((unsigned char *)base + off);
        njSetPaletteMode(0);
        njSetPaletteData(768, 256, (unsigned char *)p + 16);
        for (i = 1; i < count; i++) {
            entry = (base + i)[1];
            kind = (entry >> 24) & 255;
            off = entry & 0xFFFFFF;
            g_8C2179EC[n] = (unsigned char *)base + off;
            njSetTextureInfo(&g_8C217A0C[n], g_8C2179EC[n], 0, 0, 0);
            njSetTextureName(&g_8C217B2C[n], &g_8C217A0C[n], i + 32, 0x40800000);
            n++;
        }
        g_8C12A914.nbTexture = f_8C087550();
        f_8C091F22(&g_8C12A914);
        g_8C217E44++;
        break;
    case 5:
        if (!f_8C091E82()) {
            break;
        }
        f_8C0BEB70(&g_8C217F1C);
        g_8C217E44++;
        break;
    case 6:
        sprintf(name, "ST_EFF_GP.lz");
        g_8C217F1C = f_8C0E9498(name, 254, 13200);
        g_8C217E44++;
        break;
    case 7:
        if (f_8C0E9478() != 1) {
            break;
        }
        p = g_8C217F1C;
        g_8C217F1C = f_8C0EBEEC(p);
        f_8C0BEB70(&p);
        g_8C217E44++;
        break;
    case 8:
        base = g_8C217F1C;
        count = *base;
        for (i = 0; i < count; i++) {
            entry = (base + i)[1];
            kind = (entry >> 24) & 255;
            off = entry & 0xFFFFFF;
            g_8C2179EC[i] = (unsigned char *)base + off;
            njSetTextureInfo(&g_8C217E78[i], g_8C2179EC[i], 0, 0, 0);
            njSetTextureName(&g_8C217E48[i], &g_8C217E78[i], i + 160, 0x40800000);
        }
        g_8C12A930.nbTexture = 4;
        f_8C091F22(&g_8C12A930);
        g_8C217E44++;
        break;
    case 9:
        if (!f_8C091E82()) {
            break;
        }
        f_8C0BEB70(&g_8C217F1C);
        g_8C217E44++;
        break;
    case 10:
        sprintf(name, "ST%02x_SE", g_8C2179A0.b0);
        if (f_8C0BC214("", name, 2)) {
            g_8C217E44++;
            f_8C0A9CB8();
        }
        break;
    case 11:
        return 1;
    }
    return 0;
}

/* load stage k all at once */
long f_8C088C24(long k)
{
    char name[64];
    long i;
    long l24;
    unsigned long *base;
    unsigned long count;
    unsigned long entry;
    unsigned long kind;
    unsigned long off;
    unsigned long *p;

    sprintf(name, "ST_%02X_DT.pk", k);
    g_8C217F18 = f_8C0BD75E(name);
    base = g_8C217F18;
    count = *base;
    for (i = 0; i < count; i++) {
        entry = (base + i)[1];
        kind = (entry >> 24) & 255;
        off = entry & 0xFFFFFF;
        switch (kind) {
        case 0:
            g_8C2179A0.data = (unsigned char *)base + off;
            break;
        case 1:
            g_8C2179A0.mdata = (unsigned char *)base + off;
            break;
        case 2:
            g_8C2179A0.p32 = (unsigned char *)base + off;
            break;
            break;          /* the same second break */
        case 3:
            f_8C060D00((long)base, 3, &g_8C12A914, 1, 256);
            break;
        default:
            break;
        }
    }
    sprintf(name, "ST_%02X_GP.lz", k);
    p = f_8C0BD75E(name);
    g_8C217F1C = f_8C0EBEEC(p);
    f_8C0BEB70(&p);
    for (i = 0; i < sizeof(g_8C12A920) / sizeof(g_8C12A920[0]); i++) {
        p = f_8C0BD75E(g_8C12A920[i]);
        g_8C217F08[i] = f_8C0EBEEC(p);
        f_8C0BEB70(&p);
    }
    return 1;
}

/* set up the textures loaded by f_8C088C24 */
long f_8C088DC2(void)
{
    long l36;
    TSIZE ts;
    long i;
    unsigned long *base;
    unsigned long off;
    long l16;
    long n;
    unsigned long count;
    unsigned long entry;
    unsigned long kind;

    n = 0;
    base = g_8C217F1C;
    count = *base;
    for (i = 1; i < count; i++) {
        entry = (base + i)[1];
        kind = (entry >> 24) & 255;
        off = entry & 0xFFFFFF;
        g_8C2179EC[n] = (unsigned char *)base + off;
        f_8C08796C(&ts, n);
        njSetTextureInfo(&g_8C217A0C[n], g_8C2179EC[n], 0, 0, 0);
        njSetTextureName(&g_8C217B2C[n], &g_8C217A0C[n], i + 32, 0x40800000);
        n++;
    }
    g_8C12A914.nbTexture = f_8C087550();
    nuLoadTexture(&g_8C12A914);
    for (i = 0; i < sizeof(g_8C217F08) / sizeof(g_8C217F08[0]); i++) {
        njSetTextureInfo(&g_8C217E78[i], g_8C217F08[i], 0, 0, 0);
        njSetTextureName(&g_8C217E48[i], &g_8C217E78[i], i + 160, 0x40800000);
    }
    g_8C12A930.nbTexture = 4;
    nuLoadTexture(&g_8C12A930);
    for (i = 0; i < sizeof(g_8C217F08) / sizeof(g_8C217F08[0]); i++) {
        f_8C0BEB70(&g_8C217F08[i]);
    }
    return 1;
}

/* the stage's palette, from the texture file */
long f_8C088FA0(void)
{
    long l28;
    long l24;
    unsigned long *base;
    unsigned long count;
    unsigned long entry;
    unsigned long kind;
    unsigned long off;
    unsigned char *p;

    base = g_8C217F1C;
    count = *base;
    entry = base[1];
    kind = (entry >> 24) & 255;
    off = entry & 0xFFFFFF;
    p = (unsigned char *)base + off;
    njSetPaletteMode(0);
    njSetPaletteData(768, 256, p + 16);
    return 1;
}

/* free the stage's files and textures */
void f_8C08900C(void)
{
    unsigned long i;

    for (i = 0; i < sizeof(g_8C217F08) / sizeof(g_8C217F08[0]); i++) {
        f_8C0BEB70(&g_8C217F08[i]);
    }
    f_8C0BEB70(&g_8C217F1C);
    f_8C0BEB70(&g_8C217F18);
    g_8C217F18 = 0;
    g_8C2179A0.data = 0;
    g_8C2179A0.mdata = 0;
    g_8C2179A0.p32 = 0;
    f_8C0BEA54(2);
    njReleaseTexture(&g_8C12A914);
    njReleaseTexture(&g_8C12A930);
}

/* a quad of four colours */
void f_8C0890A8(long x, long y, long w, long h, float z, unsigned long c0, unsigned long c1,
                unsigned long c2, unsigned long c3)
{
    NJS_POLYGON_VTX v[4];

    v[0].x = x;
    v[0].y = y;
    v[0].z = z;
    v[0].col = c0;
    v[1].x = x;
    v[1].y = y + h;
    v[1].z = z;
    v[1].col = c1;
    v[2].x = x + w;
    v[2].y = y;
    v[2].z = z;
    v[2].col = c2;
    v[3].x = x + w;
    v[3].y = y + h;
    v[3].z = z;
    v[3].col = c3;
    f_8C0937F8(v, 4, 1);
}

/* the lens flare's task */
void f_8C089194(TASK *t)
{
    long i;
    char unk292[908];
    long x0;
    long y0;
    long px;
    long py;
    long dx;
    long dy;
    long cx;
    long cy;
    VTX v[4];
    VTX *vp;
    long tex[7] = { 0, 0, 0, 3, 0, 1, 2 };
    float uv[4][4] = {
        { 0.0f, 0.0f, 64.0f, 64.0f },
        { 0.0f, 136.0f, 128.0f, 128.0f },
        { 136.0f, 0.0f, 128.0f, 128.0f },
        { 0.0f, 0.0f, 64.0f, 64.0f },
    };
    float u0;
    float v0;
    float u1;
    float v1;
    short sx[4];
    short sy[4];
    short w;
    short h;
    float z;
    float f;
    unsigned char a;
    unsigned long col;

    z = 11.8000002f;
    if (g_8C2179C4.flags & 2) {
        return;
    }
    x0 = g_8C12A97C[4];
    y0 = g_8C12A97C[5];
    px = (float)(g_8C12A97C[2] - g_8C12A97C[0]) * (g_8C27CAA8.x0 / 896.0f) + (g_8C27CAA8.x0 + g_8C12A97C[0]);
    py = (float)(g_8C12A97C[3] - g_8C12A97C[1]) * (g_8C27CAA8.x0 / 896.0f) + (g_8C27CAA8.y0 + g_8C12A97C[1]);
    for (i = 1; i < 10; i++) {
        if (g_8C27CAA8.x <= g_8C12A994[i].x) {
            f = (float)(g_8C27CAA8.x - g_8C12A994[i - 1].x) /
                (float)(g_8C12A994[i].x - g_8C12A994[i - 1].x);
            if (g_8C12A994[i].a < 0) {
                a = ((g_8C12A994 + 1)[i].a - g_8C12A994[i - 1].a) * f + g_8C12A994[i - 1].a;
            } else {
                a = g_8C12A994[i].a;
            }
            break;
        }
    }
    dx = px - x0;
    dy = py - y0;
    col = (a << 24) | 0xFFFFFF;
    njSetTexture(&g_8C12A930);
    njTextureFilterMode(8192);
    u0 = 0.0f;
    u1 = 1.0f;
    v0 = 0.0f;
    v1 = 1.0f;
    for (i = 0; i < 7; i++) {
        cx = x0 + g_8C12A944[i] * dx;
        cy = y0 + g_8C12A944[i] * dy;
        z += 0.01f;
        w = g_8C12A960[i] * uv[tex[i]][2];
        h = g_8C12A960[i] * uv[tex[i]][3];
        sx[0] = cx - w / 2;
        sx[1] = sx[0];
        sx[2] = cx + w / 2;
        sx[3] = sx[2];
        sy[0] = cy - h / 2;
        sy[1] = cy + h / 2;
        sy[2] = sy[0];
        sy[3] = sy[1];
        vp = v;
        vp->x = sx[0];
        vp->y = sy[0];
        vp->z = z;
        vp->u = u0;
        vp->v = v0;
        vp->col = col;
        vp->ocol = 0;
        vp++;
        vp->x = sx[1];
        vp->y = sy[1];
        vp->z = z;
        vp->u = u0;
        vp->v = v1;
        vp->col = col;
        vp->ocol = 0;
        vp++;
        vp->x = sx[2];
        vp->y = sy[2];
        vp->z = z;
        vp->u = u1;
        vp->v = v0;
        vp->col = col;
        vp->ocol = 0;
        vp++;
        vp->x = sx[3];
        vp->y = sy[3];
        vp->z = z;
        vp->u = u1;
        vp->v = v1;
        vp->col = col;
        vp->ocol = 0;
        njSetTextureNum(tex[i]);
        f_8C0932D8(v, 4, 1, 0);
    }
}

/* the snow's falling flakes: move them, put them back on top when they reach the bottom */
void f_8C089708(TASK *t)
{
    long i;
    SNOW *w;
    FLAKE *f;

    w = t->work;
    if (g_8C2179C4.flags & 2) {
        return;
    }
    for (i = 0; i < 50; i++) {
        f = &w->f[i];
        if (!(g_8C2179C4.flags & 32)) {
            f->y += f->dy;
            if (f->y >= 704.0f) {
                f->y = g_8C27CAA8.y0;
                f->x = rand() * (1390.0f / 32768.0f);
                if ((long)(rand() * (5.0f / 32768.0f)) & 1) {
                    f->z = 2.6f;
                } else {
                    f->z = 11.8000002f;
                }
            }
        }
        if (f->z == 11.8000002f) {
            f_8C0890A8(f->x, f->y, 1, 10, f->z, 0x20FFFFFF, 0x80FFFFFF, 0x20FFFFFF, 0x80FFFFFF);
        } else {
            f_8C0890A8(f->x, f->y, 1, 10, f->z, 0x10FFFFFF, 0x30FFFFFF, 0x10FFFFFF, 0x30FFFFFF);
        }
    }
}

/* scatter the snow's flakes */
void f_8C089876(SNOW *w)
{
    long i;
    FLAKE *f;

    for (i = 0; i < 50; i++) {
        f = &w->f[i];
        f->y = rand() * (704.0f / 32768.0f);
        f->x = rand() * (1390.0f / 32768.0f);
        if ((long)(rand() * (5.0f / 32768.0f)) & 1) {
            f->z = 2.6f;
        } else {
            f->z = 11.8000002f;
        }
        f->dy = rand() * (32.0f / 32768.0f) + 8.0f;
    }
}

/* the snowstorm's task: a wind that changes now and then, and flakes of three sizes */
void f_8C089950(TASK *t)
{
    long i;
    STORM *w;
    FLAKE *f;

    w = t->work;
    if (g_8C2179C4.flags & 2) {
        return;
    }
    if (!w->timer--) {
        w->wind = -(rand() * (10.0f / 32768.0f));
        w->timer = rand() * (300.0f / 32768.0f);
    }
    for (i = 0; i < 100; i++) {
        f = &w->f[i];
        if (!(g_8C2179C4.flags & 32)) {
            f->y += f->dy;
            f->x += w->wind;
            if (i >= 70) {
                if (f->y >= 704.0f || f->x < 0.0f) {
                    f->y = g_8C27CAA8.y0 + rand() * (480.0f / 32768.0f);
                    f->x = g_8C27CAA8.x1 + rand() * (160.0f / 32768.0f);
                    if ((long)(rand() * (5.0f / 32768.0f)) & 1) {
                        f->z = 2.6f;
                    } else {
                        f->z = 11.8000002f;
                    }
                }
            } else if (f->y >= 704.0f || f->x < 0.0f || f->x > 1536.0f) {
                f->y = g_8C27CAA8.y0;
                f->x = rand() * (1536.0f / 32768.0f);
                if ((long)(rand() * (5.0f / 32768.0f)) & 1) {
                    f->z = 2.6f;
                } else {
                    f->z = 11.8000002f;
                }
            }
        }
        switch (f->b16) {
        case 0:
            f_8C0890A8(f->x, f->y, 1, 1, f->z, -1, -1, -1, -1);
            break;
        case 1:
            f_8C0890A8(f->x, f->y, 2, 2, f->z, -1, -1, -1, -1);
            break;
        case 2:
            f_8C0890A8(f->x, f->y, 2, 2, f->z, -1, -1, -1, -1);
            break;
        default:
            f_8C0890A8(f->x, f->y, 1, 1, f->z, -1, -1, -1, -1);
            break;
        }
    }
}

/* scatter the snowstorm's flakes */
void f_8C089C5A(STORM *w)
{
    long i;
    FLAKE *f;

    w->wind = 0.0f;
    w->timer = 180;
    for (i = 0; i < 100; i++) {
        f = &w->f[i];
        f->y = rand() * (704.0f / 32768.0f);
        f->x = rand() * (1536.0f / 32768.0f);
        if ((long)(rand() * (5.0f / 32768.0f)) & 1) {
            f->z = 2.6f;
        } else {
            f->z = 11.8000002f;
        }
        f->dy = rand() * (2.0f / 32768.0f) + 0.5f;
        f->b16 = rand() * (3.0f / 32768.0f);
    }
}
