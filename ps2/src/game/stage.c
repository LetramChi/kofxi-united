/* stage.c - the stages: the order they come in, and the stage director with its layers,
 * colours, panels and debug screen; loading a stage's files, the "STAGE DEBUG" screen and the
 * stage's effects (snow, lens flare).
 * From kofxi-atomiswave's src/game/stage.c, the same game on another board. */
#include "game/kofxi.h"
#include "game/lib.h"

float njRandom(void);         /* 0 to 1 */
#define njAbs(n) ((float)game_fabsf((float)(n)))

extern unsigned int D_009BA208[];
extern unsigned short scene;
extern unsigned char sides_in_play;
extern char D_009BD9F8_2;             /* the round of the tournament */

/* a layer of the stage (24 bytes): how far it scrolls with the camera, its lights */
typedef struct {
    float f0;                   /* 0: x scroll */
    float f4;                   /* 4: y scroll */
    float f8;                   /* 8: depth */
    float f12;                  /* 12: a light's first level */
    float f16;                  /* 16: its second level */
    unsigned char b20;          /* 20: steps of the first */
    unsigned char b21;          /* 21: steps of the second */
    unsigned char b22;                   /* 22: in front */
    char unk23[1];
} LAYER;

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

/* where a piece of the stage is drawn */
typedef struct {
    unsigned char b0;           /* 0: flags */
    char unk1[1];
    short w2;                   /* 2: x */
    short w4;                   /* 4: y */
} PLACE;

/* a task of the game's scheduler: its work area at 16 */
typedef struct {
    int unk[4];
    void *work;
} TASK;

/* the stage's flags and its shake: flags 1 redo the layers, 2 hold, 4 shaking, 8 debug,
 * 0x10 shake started this frame */
/* the arcade keeps the flags in front; here they are apart */
typedef struct {
    short dx;                   /* 2 on the arcade: the shake now */
    short dy;                   /* 4 */
    unsigned char b6;           /* 6: the kind of shake */
    unsigned char b7;           /* 7: how long */
    unsigned char b8;           /* 8: frames so far */
    unsigned char b9;           /* 9: frames each way */
    unsigned char b10;          /* 10: frames this way */
    char pad11[1];
    short w12;                  /* 12: how far in x */
    short w14;                  /* 14: in y */
} STAGESHAKE;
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

extern SPOINT D_009BDB3C;           /* the camera's corner */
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
extern CAMERA camera_ptr;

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
    int c[4];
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

/* an object of the stage (712 bytes) */
typedef struct {
    POS pt;                     /* 0: where, how deep */
    char unk8[68];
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
    unsigned int attr;
    unsigned int texaddr;
} NJS_TEXNAME;

typedef struct {
    NJS_TEXNAME *textures;
    unsigned int nbTexture;
} NJS_TEXLIST;

/* Ninja's NJS_TEXINFO */
typedef struct {
    char unk[36];
} NJS_TEXINFO;

/* the file's variables, in the order they have in RAM (8C217998-8C217E48) */
LIMITS D_0092F118;
STAGE D_0092F0FE;
extern unsigned short D_0092F348;
extern STAGESHAKE D_0092EFD8;
unsigned int D_0092F0F0;               /* how many were drawn last time */
/* the stages a slot of the order can take: how many, then their numbers */
char D_0092F320[18];                     /* the stages used so far */
char D_0092F310[8];                     /* the order */
void *g_8C2179EC[8];
NJS_TEXINFO g_8C217A0C[8];
NJS_TEXNAME D_0092F2B0[8];              /* the stage's textures */
LAYER D_0092F130[16];
unsigned char D_0092F120;               /* how many layers */
unsigned int D_0092F0F8;               /* how many objects are in the list */
SOBJ *D_0092EFF0[64];                   /* the objects to draw */
short D_0092EFD0;

NJS_TEXLIST D_0035E7B8 = { D_0092F2B0, 8 };

int rand(void);
int func_00152F00(void);
int func_00152F20(PIECE *r, int i);
int func_001530C0(CQUAD *c, int i);
int func_00153150(TCUT *c, int i);
int func_001531F0(TSIZE *z, int i);
void func_001516D0(TASK *t);
void func_00151CB0(POS *pt, QUAD *q, unsigned char k, float sx, float sy, int z);
int func_00152EE0(void);
int func_00153000(SOREC *r, int i);
void func_0032A880(TASK *t);
void func_0032A010(void *p);
void func_00321C20(SOBJ *o);
unsigned short func_00153370(unsigned short m);
void *func_00153340(unsigned char k);
void func_0032A750(SOBJ *o);
TASK *func_00155B50(void (*func)(TASK *t), const char *name, int prio, int size, TASK *parent);
int func_00152B10(void);
int func_00152CC0(void);
int func_00152C60(void);
int func_00152E00(void);
void func_00151A70(TASK *t);
void func_00151110(TASK *t);
void func_00151820(TASK *t);
void func_00153EC0(TASK *t);
void func_00153930(TASK *t);
void func_001541C0();
void func_00153470(void);
void func_00152930(void);
unsigned short func_00152150(SOBJ *w);
void func_00152220(SOBJ *w);
void njTextureFilterMode(int mode);
void njSetTexture(NJS_TEXLIST *tl);
void njSetTextureNum(int n);
void func_00303D60(VTX *v, int n, int tex, int trans);
void func_003037C0(QUAD *q, int n);
void func_0032A050(SOBJ *o);
void func_00321C80(SOBJ *o, void *p, unsigned char n);
void func_00161E10(TURN *t);
unsigned short func_00142170(SOBJ *o);
unsigned short func_001421F0(SOBJ *o);
void njPrint(int loc, const char *fmt, ...);
void func_001A0560(void);
extern short D_009BDB2C_2;            /* the camera's y */
void *func_00152AE0(unsigned char k);
extern char D_009B4530;             /* the fog: its mode */
extern float D_009B4534;            /* how thick */
extern unsigned char D_009B4538;
void njSetBackColor(unsigned int c0, unsigned int c1, unsigned int c2);
void func_00152350(SOBJ *w);
void func_00152790(SOBJ *w);
float njRoundOff(float f);
int func_00160790(COLOR *c);
void func_00304290(float wd, unsigned int col, int a, float *v, float z, int n);

extern char D_0092F340;            /* the stage */

extern unsigned char D_0092F35B;
extern char D_0035E660[8][18];
extern char D_0035E710[8][18];
void func_00154190();

extern int D_009BDA20;

extern POINT D_0092F108;
extern char D_0092F338;
extern unsigned char D_009CB249;
extern unsigned char D_009E9780;
void func_00350D10(void);
#ifdef KOFXI_PORT
int training_stage(int drawn);          /* port/src/only.c */
#endif

extern int D_009BDB30;
extern int D_009BDB2C;
extern int D_0092EF68;
void func_0031B310(void *v, int b, int tex, int n);

void func_0031DF90(void *w, float z0, float z1);

/* draw the stage order: one stage of each set, none twice */
void func_001507E0(void)
{
    int i;
    int j;
    int r;
    int n;
    int k;
    int idx;

    for (i = 0; i <= 17; i++) {
        D_0092F320[i] = 0;
    }
    for (j = 0; j < 8; j++) {
        n = D_0035E660[j][0];
        if (D_0092F35B == 1) {
            n = D_0035E710[j][0];
        }
        r = (short)(njRandom() * n);
        for (i = 0; i <= n; i++) {
            idx = (r + i) % n;
            k = D_0035E660[j][idx + 1];
            if (D_0092F35B == 1) {
                k = D_0035E710[j][idx + 1];
            }
            if (!D_0092F320[k]) {
                D_0092F320[k] = 1;
                D_0092F310[j] = k;
                break;
            }
        }
    }
    return;
}

/* the stage of this round */
void func_00150940(void)
{
    int l8;
    int l4;
    int l0;

    D_0092EFD0 = 0;
    if (D_009E9780 == 13) {
        func_00350D10();
        return;
    }
    if (D_009BA208[0] & 0x100000) {
        D_0092F340 = D_0092F338;
    } else if (D_009E9780 == 8) {
        if (D_009CB249 == 17) {
            D_0092F340 = (int)(17.0 * rand() / 2147483648.0);
        } else {
            D_0092F340 = D_009CB249;
        }
    } else if (D_009E9780 == 7) {
        D_0092F340 = rand() % 9;
    } else if (scene == 258) {
        if (D_0092F35B == 1) {
            D_0092F340 = rand() % 7;
        } else {
            D_0092F340 = rand() % 15;
        }
        if (D_0092F340 >= 7) {
            D_0092F340 += 2;
        }
    } else if ((sides_in_play & 3) == 3) {
        if (D_0092F35B == 1) {
            D_0092F340 = rand() % 7;
        } else {
            D_0092F340 = (int)(17.0 * rand() / 2147483648.0);
        }
    } else if (D_009BD9F8_2 >= 8) {
        D_0092F340 = D_0092F310[0];
    } else {
        D_0092F340 = D_0092F310[D_009BD9F8_2];
    }
#ifdef KOFXI_PORT
    /* the port's option, but not in the demo, the challenges, PRACTICE, that has its own, nor where SNK's switch says which */
    if (scene != 258 && D_009E9780 != 7 && D_009E9780 != 8 && !(D_009BA208[0] & 0x100000)) {
        D_0092F340 = training_stage(D_0092F340);
    }
#endif
    return;
}

/* the next step of a light's ramp */
float func_00150BA0(unsigned char k, char second)
{
    unsigned char n;
    float f;

    f = 0.0f;
    if (second) {
        n = D_0092F130[k].b21;
        f = n * 0.01f + D_0092F130[k].f16;
        D_0092F130[k].b21++;
    } else {
        n = D_0092F130[k].b20;
        f = n * 0.01f + D_0092F130[k].f12;
        D_0092F130[k].b20++;
    }
    return f;
}

/* start the stage: the camera, the stage task, and the snow or the lens flare */
void func_00150CC0(void)
{
    TASK *t;
    TASK *fx;
    int l4;
    void *w;

    D_0092F348 = 0;
    if (D_0092F340 < 9) {
        D_009BDA20 = 0;
        func_00152B10();
        func_00152CC0();
        D_009BDB3C.x = D_0092F108.x + -320;
        D_009BDB3C.y = D_0092F108.y + -240;
        func_00152C60();
        func_00152E00();
        t = func_00155B50(func_00151A70, "", 39, 4, 0);
        func_00151110(t);
        func_00151820(t);
        if (D_0092F340 == 3) {
            fx = func_00155B50(func_00153EC0, "Snow", 39, 2008, 0);
            if (fx) {
                w = fx->work;
                func_001541C0(w);
            }
        }
        if (D_0092F340 == 4) {
            fx = func_00155B50(func_00153930, "LensFlare", 39, 0, 0);
        }
    } else {
        D_009BDA20 = 1;
        func_00152B10();
        func_00152CC0();
        D_009BDB3C.x = D_0092F108.x + -320;
        D_009BDB3C.y = D_0092F108.y + -240;
        func_00155B50(func_00151A70, "", 39, 4, 0);
        func_00155B50(func_00154190, " ", 39, 0, 0);
    }
}

/* the texture corners of a quad: (x0, y0) to (x0 + x1, y0 + y1) of a w x h texture */
void func_00150E70(VTX *v, float x0, float y0, float x1, float y1, float w, float h)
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
void func_00150EE0(VTX *v, int c0, int c1, int c2, int c3, unsigned short a)
{
    v->col = c0 | (a & 255) << 24;
    v->ocol = 0;
    v++;
    v->col = c1 | (a & 255) << 24;
    v->ocol = 0;
    v++;
    v->col = c2 | (a & 255) << 24;
    v->ocol = 0;
    v++;
    v->col = c3 | (a & 255) << 24;
    v->ocol = 0;
}

/* where a piece of layer k is on the screen */
void func_00150F20(int k, PLACE *p, PLACE *q, POS *out)
{
    short w6;
    short w4;
    short w2;
    short w0;

    w6 = D_0092F108.x - D_0092F108.x * D_0092F130[k].f0;
    w4 = D_0092F108.y - D_0092F108.y * D_0092F130[k].f4;
    if (p->b0 & 8) {
        w2 = p->w2 - w6;
    } else if (p->b0 & 4) {
        w2 = p->w2 + w6;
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
void func_00151110(TASK *t)
{
    int i;
    int l120;
    TASK *tk;
    PLACE p108;
    PLACE p100;
    PIECE r80;
    PIECE r60;
    SPIECE *w;
    QUAD *q;
    int l48;
    CQUAD c28;
    TCUT s16;
    unsigned char n;
    char pad12[3];
    int l8;
    int l4;
    TSIZE s0;

    n = func_00152F00();
    for (i = 0; i < n; i++) {
        func_00152F20(&r80, i);
        if (r80.b15 & 32) {
            continue;
        }
        if (r80.b15 & 1) {
            tk = func_00155B50(func_001516D0, "STAGE COLOR", 39, 240, t);
        } else {
            tk = func_00155B50(func_001516D0, "STAGE PANEL", 39, 240, t);
        }
        if (tk) {
            w = tk->work;
            w->b3 = r80.w0;
            w->w0 = r80.w6;
            if (D_0092F130[w->b3].b22) {
                w->pt.z = -func_00150BA0(w->b3, 0) + 11.8000002f;
            } else {
                w->pt.z = -func_00150BA0(w->b3, 0) + 2.6f;
            }
            w->f4 = r80.w8 / 100;
            w->f8 = r80.w10 / 100;
            w->b2 = 0;
            q = &w->q;
            q->p4 = &D_0035E7B8;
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
                func_00152F20(&r60, r80.b17);
                p108.b0 = r60.b12;
                p108.w2 = r60.w2;
                p108.w4 = r60.w4;
                p100.b0 = r80.b12;
                p100.w2 = r80.w2;
                p100.w4 = r80.w4;
                func_00150F20(r60.w0, &p108, &p100, &w->pt);
            } else {
                p108.b0 = r80.b12;
                p108.w2 = r80.w2;
                p108.w4 = r80.w4;
                p100.b0 = 0;
                p100.w2 = 0;
                p100.w4 = 0;
                func_00150F20(w->b3, &p108, &p100, &w->pt);
            }
            if (r80.b15 & 1) {
                func_001530C0(&c28, r80.w6);
                q->w130 = c28.w0;
                q->w132 = c28.w2;
                q->b139 = 1;
                q->w128 = 0;
                func_00150E70(q->vtx, 0.0f, 0.0f, c28.w0, c28.w2, c28.w0, c28.w2);
                func_00150EE0(q->vtx, c28.c[0], c28.c[1], c28.c[2], c28.c[3], r80.b13);
            } else {
                func_00153150(&s16, r80.w6);
                func_001531F0(&s0, s16.w0);
                q->w130 = s16.w6;
                q->w132 = s16.w8;
                q->b139 = 0;
                q->w128 = s16.w0;
                func_00150E70(q->vtx, s16.w2, s16.w4, s16.w6, s16.w8, s0.w0, s0.w2);
                func_00150EE0(q->vtx, 0xFFFFFF, 0xFFFFFF, 0xFFFFFF, 0xFFFFFF, r80.b13);
            }
        }
    }
}

/* a stage piece's task: draw it unless the stage is hidden */
void func_001516D0(TASK *t)
{
    SPIECE *w;

    if (D_0092F348 & 2) {
        return;
    }
    w = t->work;
    if (D_0092F340 == 7) {
        if ((short)w->w0 == 0x35) {
            w->pt.x = 0x41;
            w->pt.y = 0x1B1;
        }
#ifndef KOFXI_PORT      /* a line of the background was left bare beside the mirrored half (Vans) */
        if ((short)w->w0 == 0x41 && w->pt.x == 0x600) {
            w->pt.x = 0x5FF;
        }
        if ((short)w->w0 == 0x42 && w->pt.x == 0x400) {
            w->pt.x = 0x3FF;
        }
    } else if (D_0092F340 == 8) {
        if ((short)w->w0 == 3 && w->pt.x == 0x400) {
            w->pt.x = 0x3FF;
        }
        if ((short)w->w0 == 4 && w->pt.x == 0x400) {
            w->pt.x = 0x3FF;
        }
        if ((short)w->w0 == 6 && w->pt.x == 0x400) {
            w->pt.x = 0x3FF;
        }
#endif
    }
    func_00151CB0(&w->pt, &w->q, w->b3, w->f4, w->f8, 0);
}

/* make the tasks of the stage's objects */
void func_00151820(TASK *t)
{
    SOBJ *w;
    unsigned char n;
    int l72;
    unsigned short i;
    TASK *tk;
    PLACE p56;
    PLACE p48;
    SOREC r32;
    SOREC r16;
    QUAD *q;
    int l8;
    int l4;
    int l0;

    l72 = 0;
    n = func_00152EE0();
    for (i = 0; i < n; i++) {
        func_00153000(&r32, i);
        if (!(r32.b12 & 2)) {
            l72 = (int)(tk = func_00155B50(func_0032A880, "", 39, 712, t));
            w = tk->work;
            w->b121 = r32.w0;
            func_0032A010(w->x292);
            func_00321C20(w);
            w->b708 = r32.b14;
            if (r32.b12 & 1) {
                func_00153000(&r16, r32.w10);
                p56.b0 = r16.b13;
                p56.w2 = r16.w2;
                p56.w4 = r16.w4;
                p48.b0 = r32.b13;
                p48.w2 = r32.w2;
                p48.w4 = r32.w4;
                func_00150F20(r16.w0, &p56, &p48, &w->pt);
            } else {
                p56.b0 = r32.b13;
                p56.w2 = r32.w2;
                p56.w4 = r32.w4;
                p48.b0 = 0;
                p48.w2 = 0;
                p48.w4 = 0;
                func_00150F20(w->b121, &p56, &p48, &w->pt);
            }
            w->l112 = 0;
            w->l116 = 0;
            w->w132 = r32.w6;
            w->w134 = func_00153370(w->w132);
            w->w136 = 0xFFFF;
            func_0032A750(w);
            func_001521D0(w->m316);
            if (D_0092F130[w->b121].b22) {
                w->pt.z = -func_00150BA0(w->b121, 1) + 11.8000002f;
            } else {
                w->pt.z = -func_00150BA0(w->b121, 1) + 2.6f;
            }
            w->b120 = r32.w8;
            w->f124 = 1.0f;
            w->f128 = 1.0f;
            w->t76.f0 = 1.0f;
            w->t76.f4 = 1.0f;
            q = &w->q;
            q->l120 = 0;
            q->p4 = &D_0035E7B8;
            q->l124 = 1;
            q->b138 = 0;
            q->w134 = 0;
            q->w136 = 0;
        }
    }
    return;
}

/* the stage task: redo the layers when asked, then draw */
void func_00151A70(TASK *t)
{
    if (D_0092F348 & 1) {
        if (!(D_0092F348 & 2)) {
            func_00152C60();
        }
        D_0092F348 &= 0xFFFE;
    }
    if (D_0092F348 & 8) {
        func_00153470();
    }
    func_00152930();
}

/* where layer k sits on the screen: x, or y when y is set */
short func_00151AF0(int k, int y)
{
    int l40;
    int l36;
    int l32;
    int l28;
    float cx;
    float cy;
    int l16;
    int l12;
    float sx;
    float sy;
    short px;
    short py;

    cx = D_009BDB3C.x;
    cy = D_009BDB3C.y;
    sx = (camera_ptr.x - cx) / cx;
    sy = (camera_ptr.y - cy) / cy;
    px = sx * (D_0092F108.x - D_0092F108.x * D_0092F130[k].f0);
    py = sy * (D_0092F108.y - D_0092F108.y * D_0092F130[k].f4);
    if (y) {
        return py;
    } else {
        return px;
    }
}

/* draw a quad of the stage at pt, scaled by sx and sy, moving with layer k */
void func_00151CB0(POS *pt, QUAD *q, unsigned char k, float sx, float sy, int tex)
{
    float x;
    float y;
    float w;
    float h;
    float cx;
    float cy;
    int l16;
    int l12;
    float scx;
    float scy;
    short ox;
    short oy;

    cx = D_009BDB3C.x;
    cy = D_009BDB3C.y;
    scx = (camera_ptr.x - cx) / cx;
    scy = (camera_ptr.y - cy) / cy;
    ox = scx * (D_0092F108.x - D_0092F108.x * D_0092F130[k].f0);
    oy = scy * (D_0092F108.y - D_0092F108.y * D_0092F130[k].f4);
    x = D_0092EFD8.dx + (pt->x + (q->w134 + ox));
    y = D_0092EFD8.dy + (pt->y + (q->w136 + oy));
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
    q->vtx[0].x -= (short)D_009BDB30 + 320;
    q->vtx[0].y -= (short)D_009BDB2C + 240;
    q->vtx[1].x -= (short)D_009BDB30 + 320;
    q->vtx[1].y -= (short)D_009BDB2C + 240;
    q->vtx[2].x -= (short)D_009BDB30 + 320;
    q->vtx[2].y -= (short)D_009BDB2C + 240;
    q->vtx[3].x -= (short)D_009BDB30 + 320;
    q->vtx[3].y -= (short)D_009BDB2C + 240;
    func_0031B310(q->vtx, q->b139, D_0092EF68, q->w128 + 1);
    return;
}

/* an object's task: move it and put it in the list */
void func_001520E0(SOBJ *w)
{
    if (!(D_0092F348 & 2)) {
        func_0032A050(w);
        func_00321C80(w, w->x292, w->b120);
        func_00161E10(&w->t76);
        w->f124 = w->t76.f0;
        w->f128 = w->t76.f4;
        func_00152150(w);
        func_00152220(w);
    }
}

/* where an object is off the screen: 8 when not in x, 16 when not in y */
unsigned short func_00152150(SOBJ *w)
{
    unsigned short m;
    short s0;

    m = 0;
    m = func_00142170(w) | func_001421F0(w);
    if (!(m & 0xF0)) {
        w->b628 |= 8;
    }
    if (!(m & 15)) {
        w->b628 |= 16;
    }
    return m;
}

/* clear an object's motion */
int func_001521D0(SMOT *m)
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
void func_00152220(SOBJ *w)
{
    if (D_0092F0F8 < sizeof(D_0092EFF0) / sizeof(D_0092EFF0[0])) {
        D_0092EFF0[D_0092F0F8] = w;
        D_0092F0F8++;
    } else {
        njPrint(LOC(15, 5), "Stage Buff Over Err");
        func_001A0560();
    }
}

/* empty the list of objects */
void func_00152290(void)
{
    unsigned int i;

    D_0092F0F8 = 0;
    for (i = 0; i < sizeof(D_0092EFF0) / sizeof(D_0092EFF0[0]); i++) {
        D_0092EFF0[i] = 0;
    }
}

/* draw the objects in the list, then empty it */
void func_001522E0(void)
{
    unsigned int i;

    for (i = 0; i < D_0092F0F8; i++) {
        func_00152350(D_0092EFF0[i]);
    }
    D_0092F0F0 = D_0092F0F8;
    D_0092F0F8 = 0;
}

/* draw an object: each part in use, then the object itself */
void func_00152350(SOBJ *w)
{
    float f100;
    float f96;
    int l92;
    SMOT *m;
    QUAD *q;
    TCUT tc;
    TSIZE ts;
    int l64;
    int l60;
    float v[12];
    short x;
    short y;
    int l20;
    int l16;
    int l12;
    int l8;
    int l4;
    int i;

    f100 = 0.0f;
    f96 = 0.0f;
    q = &w->q;
    if (D_009BA208[0] & 1024) {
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
        func_00304290(1.0f, 0xFF00FF, 0, v, w->pt.z + 0.00100000005f, 4);
    }
    for (i = 0; i < 6; i++) {
        q->p4 = &D_0035E7B8;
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
            func_00153150(&tc, m->w8);
            func_001531F0(&ts, tc.w0);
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
            func_00150E70(q->vtx, tc.w2, tc.w4, tc.w6, tc.w8, ts.w0, ts.w2);
            func_00160790(&m->c22);
            func_00150EE0(q->vtx, 0xFFFFFF, 0xFFFFFF, 0xFFFFFF, 0xFFFFFF, m->c22.b4);
            func_00152790(w);
        }
    }
}

/* draw an object's quad */
void func_00152790(SOBJ *w)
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
    func_00151CB0(&w->pt, &w->q, w->b121, w->f124, w->f128, 1);
}

/* hold the stage (0) or let it go (1), and redo the layers */
void func_001527B0(int m)
{
    switch (m) {
    case 1:
        D_0092F348 &= 0xFFFD;
        break;
    case 0:
        D_0092F348 |= 2;
        break;
    }
    D_0092F348 |= 1;
    return;
}

/* reset a quad's texture and placing */
void func_00152810(QUAD *q)
{
    q->l120 = 0;
    q->p4 = &D_0035E7B8;
    q->l124 = 1;
    q->b138 = 0;
    q->w134 = 0;
    q->w136 = 0;
}

/* start a shake of the stage: small, middle or big */
void func_00152840(int k)
{
    D_0092F348 |= 20;
    switch (k) {
    case 0:
        D_0092EFD8.b9 = 1;
        D_0092EFD8.w12 = 0;
        D_0092EFD8.w14 = 4;
        D_0092EFD8.b7 = 20;
        D_0092EFD8.b6 = 1;
        break;
    case 1:
        D_0092EFD8.b9 = 1;
        D_0092EFD8.w12 = 0;
        D_0092EFD8.w14 = 8;
        D_0092EFD8.b7 = 20;
        D_0092EFD8.b6 = 2;
        break;
    case 2:
        D_0092EFD8.b9 = 1;
        D_0092EFD8.w12 = 0;
        D_0092EFD8.w14 = 12;
        D_0092EFD8.b7 = 20;
        D_0092EFD8.b6 = 3;
        break;
    }
    D_0092EFD8.b10 = 0;
    D_0092EFD8.b8 = 0;
    return;
}

/* a frame of the shake */
void func_00152930(void)
{
    if (D_0092F348 & 4) {
        if (D_0092EFD8.b10 >= D_0092EFD8.b9) {
            D_0092EFD8.b10 = 0;
            D_0092EFD8.w12 = -D_0092EFD8.w12;
            D_0092EFD8.w14 = -D_0092EFD8.w14;
            if (D_009BDB2C_2 >= D_0092F0FE.h + -512) {
                D_0092EFD8.dx = D_0092EFD8.w12;
                D_0092EFD8.dy = D_0092EFD8.w14 + njAbs(D_0092EFD8.w14);
            } else {
                D_0092EFD8.dx = D_0092EFD8.w12;
                D_0092EFD8.dy = D_0092EFD8.w14 - njAbs(D_0092EFD8.w14);
            }
        }
        D_0092EFD8.b10++;
        D_0092EFD8.b8++;
        if (D_0092EFD8.b8 >= D_0092EFD8.b7) {
            D_0092F348 &= 0xFFFB;
            D_0092EFD8.b6 = 0;
        }
    } else {
        D_0092EFD8.dx = 0;
        D_0092EFD8.dy = 0;
        D_0092EFD8.b6 = 0;
    }
    D_0092F348 &= 0xFFEF;
    return;
}

extern STAGE D_0092EF70;

/* block k of the stage's data: a table of offsets at its start */
void *func_00152AE0(unsigned char k)
{
    unsigned char *b;
    unsigned char *p;
    unsigned short off;
    short s0;

    b = D_0092EF70.data;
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
int func_00152B10(void)
{
    unsigned short *p;
    int l8;
    int l4;
    int l0;

    if (D_0092F340 < 9) {
        p = func_00152AE0(2);
        D_0092F0FE.w = *p++;
        D_0092F0FE.h = *p++;
    } else {
        D_0092F0FE.w = 1536;
        D_0092F0FE.h = 704;
    }
    if (D_0092F0FE.w <= 0) {
        D_0092F0FE.w = 1526;
    }
    if (D_0092F0FE.h <= 0) {
        D_0092F0FE.h = 704;
    }
    D_0092F0FE.hw = D_0092F0FE.w / 2;
    D_0092F0FE.hh = D_0092F0FE.h / 2;
    D_0092F108.x = D_0092F0FE.w / 2;
    D_0092F108.y = D_0092F0FE.h + -240;
    D_0092F0FE.left = 0;
    D_0092F0FE.right = D_0092F0FE.w;
    D_0092F0FE.top = 0;
    D_0092F0FE.bottom = D_0092F0FE.h;
    D_0092F118.top = D_0092F0FE.top;
    D_0092F118.floor = D_0092F0FE.bottom - 32;
    D_0092F118.left = D_0092F0FE.left + 32;
    D_0092F118.right = D_0092F0FE.right - 32;
    return 0;
}

/* the colour behind the stage */
int func_00152C60(void)
{
    unsigned int *p;
    unsigned int c2;
    unsigned int c1;
    unsigned int c0;

    if (D_0092F340 < 9) {
        p = func_00152AE0(3);
        c0 = *p++;
        c1 = *p++;
        c2 = *p++;
        njSetBackColor(c0, c1, c2);
    } else {
        njSetBackColor(0, 0, 0);
    }
    return 0;
}

/* the stage's fog */
int func_00152CC0(void)
{
    unsigned char *p;
    unsigned short *q;
    unsigned int v;

    if (D_0092F340 < 9) {
        p = func_00152AE0(3);
        q = (unsigned short *)(p += 12);
        D_009B4530 = *q++;
        v = *q;
        D_009B4534 = ((v >> 8) & 255) / 100.0f;
        D_009B4538 = v;
    } else {
        switch (D_0092F340 - 9) {
        case 4:
            D_009B4530 = 3;
            D_009B4534 = 0.9f;
            D_009B4538 = 125;
            break;
        case 5:
            D_009B4530 = 1;
            D_009B4534 = 0.9f;
            D_009B4538 = 200;
            break;
        default:
            D_009B4530 = 1;
            D_009B4534 = 0.4f;
            D_009B4538 = 200;
            break;
        }
    }
    return 0;
}

/* the stage's layers: how they scroll, how deep, their lights */
int func_00152E00(void)
{
    unsigned short w;
    unsigned short *p;
    float *q;
    int i;
    int l4;
    LAYER *l;

    p = func_00152AE0(7);
    D_0092F120 = *p++;
    for (i = 0; i < D_0092F120; i++) {
        l = &D_0092F130[i];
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
int func_00152EE0(void)
{
    unsigned short *p;

    p = func_00152AE0(11);
    return *p;
}

/* how many pieces the stage has */
int func_00152F00(void)
{
    unsigned short *p;

    p = func_00152AE0(10);
    return *p;
}

/* piece i of the stage, unpacked */
int func_00152F20(PIECE *r, int i)
{
    unsigned short w;
    unsigned short n;
    unsigned short *p;

    p = func_00152AE0(10);
    n = *p++;
    if (n >= i) {
        p += i * 7;
        w = *p++;
        r->w0 = w & 31;
        r->b12 = (w >> 12) & 15;
        r->w2 = *(short *)p++;
        r->w4 = *(short *)p++;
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
int func_00153000(SOREC *r, int i)
{
    unsigned short w;
    unsigned short n;
    short *p;

    p = func_00152AE0(11);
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
int func_001530C0(CQUAD *c, int i)
{
    unsigned short n;
    unsigned short *p;
    unsigned int *q;

    p = func_00152AE0(9);
    n = *p++;
    if (n >= i) {
        p += i * 10;
        c->w0 = *p++;
        c->w2 = *p++;
        q = (unsigned int *)p;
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
int func_00153150(TCUT *c, int i)
{
    unsigned short w;
    unsigned short n;
    unsigned short *p;

    p = func_00152AE0(8);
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
int func_001531F0(TSIZE *z, int i)
{
    unsigned short w;
    unsigned short n;
    unsigned short *p;

    p = func_00152AE0(6);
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
int func_00153260(unsigned int k, SPOINT *pt, int m)
{
    unsigned short w;
    unsigned short n;
    unsigned short x[2];
    unsigned short y[2];
    int i;
    unsigned short *p;

    p = func_00152AE0(1);
    n = *p++;
    for (i = 0; i < n; i++) {
        x[0] = *p++;
        x[1] = *p++;
        y[0] = *p++;
        y[1] = *p++;
        if (x[0] <= pt->x && pt->x <= x[1] && pt->y >= D_0092F0FE.h - y[k] - m) {
            return 1;
        }
    }
    return 0;
}

extern STAGE D_0092EF64;

/* block k of the objects' motion data: a table of offsets at its start */
void *func_00153340(unsigned char k)
{
    unsigned char *b;
    unsigned char *p;
    unsigned short off;
    short s0;

    b = D_0092EF64.mdata;
    if (b) {
        p = b + k * 2;
        off = *(unsigned short *)p;
        p = b + off;
        return p;
    } else {
        return 0;
    }
}

float func_0019F230(void);

/* the motion of an object's set m: one of its four, at random, skipping the empty ones */
unsigned short func_00153370(unsigned short m)
{
    unsigned short n;
    unsigned short *p;
    short k;
    int i;
    unsigned short r;

    r = 0;
    p = func_00153340(0);
    n = *p++;
    if (n >= m) {
        p += m * 4;
        k = func_0019F230() * 4.0f;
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
int func_00153420(unsigned short m)
{
    int l16;
    int l12;
    int l8;
    unsigned short r;
    unsigned short n;
    unsigned short *p;

    p = func_00153340(1);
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
    unsigned int l220;         /* 220: state flags */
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
    int timer;                 /* 2004: frames until the wind changes */
} STORM;

extern short D_009BDB4A;            /* how far the stage moved this frame */

void njColorBlendingMode(int target, int mode);
void func_00155DA0(void (*func)(TASK *t), TASK *t);
void func_00155DC0(TASK *t);
void func_00156390(const char *name);
unsigned short func_00171CB0(int port, int which);
void func_00175EE0(void);
void func_00322030(void);
void func_001A0D40(void);
void func_00155A10(void);
void func_0014D1F0(void);
void func_00197F80(void);
void func_00322B60(void);
void func_00322C00(unsigned short first, unsigned short last, float z0, float dz);
void func_0031F610(void);
void f_8C087E48(TASK *t);
void func_00134930_3(TASK *t);
void func_00134960_2(TASK *t);
void f_8C087F86(TASK *t);
void func_001940F0_2(void);
void f_8C0880F8(void);
short func_00153830(void);
void func_00150CC0(void);
void f_8C088010(TASK *t);
void func_0031F4C0(void);
void func_003046E0(float wd, unsigned int col, int a, float *v, float z, int n);
void func_0014CC60(void);
void func_00322A70(void);
void func_00153870(void);
extern unsigned int g_8C18929C[8]; /* the debug pad: 0 held, 2 repeated, 6 pressed */
extern char D_01D11500;
extern float D_003D0998;            /* the 3D camera */
extern float D_003D09A0;
extern float D_003D09A8;
void func_0019B800(unsigned int col);
void func_0019B810(int x, ...);
int sprintf(char *s, const char *fmt, ...);
unsigned int *f_8C0E9498(char *name, int a, int b);
char func_00163DE0(void);
unsigned int *func_001983B0(unsigned int *p);
void func_0018F420(unsigned int **pp);
int func_003036A0(void);
void func_003036D0(NJS_TEXLIST *tl);
void njSetPaletteMode(int mode);
void njSetPaletteData(int offset, int count, void *data);
void njSetTextureInfo(NJS_TEXINFO *info, void *tex, int type, int w, int h);
void njSetTextureName(NJS_TEXNAME *name, void *addr, unsigned int index, unsigned int attr);
void func_003225E0(int data, int start, NJS_TEXLIST *tl, int slot, int count);
int func_0018D6F0(const char *dir, char *name, int n);
void func_00197FF0(void);
int f_8C087550(void);
void func_00304B30(NJS_POLYGON_VTX *v, int n, int trans);
void func_0018F2B0(int n);
void njReleaseTexture(NJS_TEXLIST *tl);
unsigned int *func_0018E750(char *name);
void nuLoadTexture(NJS_TEXLIST *tl);
unsigned char D_0092EF50 = 0;

/* the file's variables, in the order they have in RAM (8C217E48-8C217F20) */
NJS_TEXNAME g_8C217E48[4];              /* the effects' textures */
NJS_TEXINFO g_8C217E78[4];
unsigned int *g_8C217F08[4];           /* the effects' files */
unsigned int *g_8C217F18;              /* the stage's data file */
unsigned int *g_8C217F1C;              /* the file being loaded */

extern NJS_TEXLIST g_8C12A930;

unsigned int D_0035E7C8 = 0xFFFFFFFF;    /* the debug screen's colour */

/* the lens flare: where each of its seven pieces sits on the line from the sun to the screen's
 * centre, and how big */
extern float g_8C12A944[7];
extern float g_8C12A960[7];
/* the flare's ends: 0-1 the start of its line, 2-3 where it goes, 4-5 the sun */
extern int g_8C12A97C[6];

/* how bright the flare is as the camera moves: -1 takes the mean of the two around it */
typedef struct {
    short x;
    short a;
} FLAREKEY;

extern FLAREKEY g_8C12A994[10];
extern NJS_TEXLIST D_0035E7C0;
extern float D_0035E7D0[7];
extern float D_0035E7F0[7];
extern int D_0035E810[6];
extern FLAREKEY D_0035E830[10];
extern int D_0092EF60;

/* the debug screen's background: a quad over the whole screen */
void func_00153470(void)
{
    NJS_POLYGON_VTX v[4];

    njColorBlendingMode(0, 5);
    njColorBlendingMode(1, 11);
    v[0].x = 0.0f;
    v[0].y = 0.0f;
    v[0].z = 2.6499999f;
    v[0].col = D_0035E7C8;
    v[1].x = 0.0f;
    v[1].y = 480.0f;
    v[1].z = 2.6499999f;
    v[1].col = D_0035E7C8;
    v[2].x = 640.0f;
    v[2].y = 0.0f;
    v[2].z = 2.6499999f;
    v[2].col = D_0035E7C8;
    v[3].x = 640.0f;
    v[3].y = 480.0f;
    v[3].z = 2.6499999f;
    v[3].col = D_0035E7C8;
    njDrawPolygon(v, 4, 1);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
}

/* keep a fighter where it is on the screen while the debug screen moves the stage */
void func_00153520(FIGHTER *o)
{
    HELD *p;
    int l0;

    if (o->l220 & 0x8300) {
        if (D_0092EF50 & 4) {
            o->w0 -= D_009BDB4A;
            o->w18 = o->w0;
            o->w60 = o->w0;
            o->w10 = o->w0;
            o->w14 = o->w0;
        }
    } else if (o->l220 & 0x40000) {
        p = o->p1500;
        if (D_0092EF50 & 8) {
            o->w0 -= D_009BDB4A;
            o->w18 = o->w0;
            o->w60 = o->w0;
            o->w10 = o->w0;
            o->w14 = o->w0;
        }
    } else if (D_0092EF50 & 8) {
        if (!(o->b1080 & 128)) {
            p = o->p1500;
            if (p->w32) {
                o->w0 -= D_009BDB4A;
                o->w18 = o->w0;
                o->w60 = o->w0;
                o->w10 = o->w0;
                o->w14 = o->w0;
            }
        }
    }
}

#ifdef NON_MATCHING
/* 0x153830, not matching yet */
/* load the stage, a step a frame: its data, its textures and palette, the effects' textures,
 * its sounds. 1 when done */
short func_00153830(void)
{
    char name[32];
    int i;
    int l28;
    unsigned int *base;
    unsigned int count;
    unsigned int entry;
    unsigned int kind;
    unsigned int off;
    unsigned int *p;
    int n;

    n = 0;
    switch (D_0092EFD0) {
    case 0:
        sprintf(name, "ST_%02X_DT.pk", D_0092F340);
        g_8C217F18 = f_8C0E9498(name, 254, 13200);
        D_0092EFD0++;
        break;
    case 1:
        if (func_00163DE0() != 1) {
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
                D_0092F0FE.data = (unsigned char *)base + off;
                break;
            case 1:
                D_0092F0FE.mdata = (unsigned char *)base + off;
                break;
            case 2:
                D_0092F0FE.p32 = (unsigned char *)base + off;
                break;
                break;      /* a second break in SNK's source: no code, but SHC's registers move on */
            case 3:
                func_003225E0((int)base, 3, &D_0035E7B8, 1, 256);
                break;
            default:
                break;
            }
        }
        D_0092EFD0++;
        break;
    case 2:
        sprintf(name, "ST_%02X_GP.lz", D_0092F340);
        g_8C217F1C = f_8C0E9498(name, 254, 13200);
        D_0092EFD0++;
        break;
    case 3:
        if (func_00163DE0() != 1) {
            break;
        }
        p = g_8C217F1C;
        g_8C217F1C = func_001983B0(p);
        func_0018F420(&p);
        D_0092EFD0++;
        break;
    case 4:
        base = g_8C217F1C;
        count = *base;
        entry = base[1];
        kind = (entry >> 24) & 255;
        off = entry & 0xFFFFFF;
        p = (unsigned int *)((unsigned char *)base + off);
        njSetPaletteMode(0);
        njSetPaletteData(768, 256, (unsigned char *)p + 16);
        for (i = 1; i < count; i++) {
            entry = (base + i)[1];
            kind = (entry >> 24) & 255;
            off = entry & 0xFFFFFF;
            g_8C2179EC[n] = (unsigned char *)base + off;
            njSetTextureInfo(&g_8C217A0C[n], g_8C2179EC[n], 0, 0, 0);
            njSetTextureName(&D_0092F2B0[n], &g_8C217A0C[n], i + 32, 0x40800000);
            n++;
        }
        D_0035E7B8.nbTexture = f_8C087550();
        func_003036D0(&D_0035E7B8);
        D_0092EFD0++;
        break;
    case 5:
        if (!func_003036A0()) {
            break;
        }
        func_0018F420(&g_8C217F1C);
        D_0092EFD0++;
        break;
    case 6:
        sprintf(name, "ST_EFF_GP.lz");
        g_8C217F1C = f_8C0E9498(name, 254, 13200);
        D_0092EFD0++;
        break;
    case 7:
        if (func_00163DE0() != 1) {
            break;
        }
        p = g_8C217F1C;
        g_8C217F1C = func_001983B0(p);
        func_0018F420(&p);
        D_0092EFD0++;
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
        func_003036D0(&g_8C12A930);
        D_0092EFD0++;
        break;
    case 9:
        if (!func_003036A0()) {
            break;
        }
        func_0018F420(&g_8C217F1C);
        D_0092EFD0++;
        break;
    case 10:
        sprintf(name, "ST%02x_SE", D_0092F340);
        if (func_0018D6F0("", name, 2)) {
            D_0092EFD0++;
            func_00197FF0();
        }
        break;
    case 11:
        return 1;
    }
    return 0;
}
#endif


/* the lens flare's task */
/* the lens flare's task */
void func_00153930(TASK *t)
{
    int i;
    int x0;
    int y0;
    int px;
    int py;
    int dx;
    int dy;
    int cx;
    int cy;
    VTX v[4];
    VTX *vp;
    int tex[7] = { 0, 0, 0, 3, 0, 1, 2 };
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
    unsigned int col;

    z = 11.8000002f;
    if (D_0092F348 & 2) {
        return;
    }
    x0 = D_0035E810[4];
    y0 = D_0035E810[5];
    px = (float)(D_0035E810[2] - D_0035E810[0]) * (camera_ptr.x0 / 896.0f) + (camera_ptr.x0 + D_0035E810[0]);
    py = (float)(D_0035E810[3] - D_0035E810[1]) * (camera_ptr.x0 / 896.0f) + (camera_ptr.y0 + D_0035E810[1]);
    for (i = 1; i < 10; i++) {
        if (camera_ptr.x <= D_0035E830[i].x) {
            f = (float)(camera_ptr.x - D_0035E830[i - 1].x) /
                (float)(D_0035E830[i].x - D_0035E830[i - 1].x);
            if (D_0035E830[i].a < 0) {
                a = ((D_0035E830 + 1)[i].a - D_0035E830[i - 1].a) * f + D_0035E830[i - 1].a;
            } else {
                a = D_0035E830[i].a;
            }
            break;
        }
    }
    dx = px - x0;
    dy = py - y0;
    col = (a << 24) | 0xFFFFFF;
    njSetTexture(&D_0035E7C0);
    njTextureFilterMode(8192);
    u0 = 0.0f;
    u1 = 1.0f;
    v0 = 0.0f;
    v1 = 1.0f;
    for (i = 0; i < 7; i++) {
        cx = x0 + D_0035E7D0[i] * dx;
        cy = y0 + D_0035E7D0[i] * dy;
        z += 0.01f;
        w = D_0035E7F0[i] * uv[tex[i]][2];
        h = D_0035E7F0[i] * uv[tex[i]][3];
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
        v[0].x -= camera_ptr.x0 + 320;
        v[0].y -= camera_ptr.y0 + 240;
        v[1].x -= camera_ptr.x0 + 320;
        v[1].y -= camera_ptr.y0 + 240;
        v[2].x -= camera_ptr.x0 + 320;
        v[2].y -= camera_ptr.y0 + 240;
        v[3].x -= camera_ptr.x0 + 320;
        v[3].y -= camera_ptr.y0 + 240;
        func_0031B310(v, 0, D_0092EF60, tex[i]);
    }
}

/* the snowstorm's task: a wind that changes now and then, and flakes of three sizes */
void func_00153EC0(TASK *t)
{
    int i;
    STORM *w;
    FLAKE *f;

    w = t->work;
    if (D_0092F348 & 2) {
        return;
    }
    if (!w->timer--) {
        w->wind = func_0019F230() * -10.0f;
        w->timer = func_0019F230() * 5.0f * 60.0f;
    }
    for (i = 0; i < 100; i++) {
        f = &w->f[i];
        if (!(D_0092F348 & 32)) {
            f->y += f->dy;
            f->x += w->wind;
            if (i >= 70) {
                if (f->y >= 704.0f || f->x < 0.0f) {
                    f->y = camera_ptr.y0 + func_0019F230() * 480.0f;
                    f->x = camera_ptr.x1 + func_0019F230() * 160.0f;
                    if ((int)(func_0019F230() * 5.0f) & 1) {
                        f->z = 2.6f;
                    } else {
                        f->z = 11.8000002f;
                    }
                }
            } else if (f->y >= 704.0f || f->x < 0.0f || f->x > 1536.0f) {
                f->y = camera_ptr.y0;
                f->x = func_0019F230() * 1536.0f;
                if ((int)(func_0019F230() * 5.0f) & 1) {
                    f->z = 2.6f;
                } else {
                    f->z = 11.8000002f;
                }
            }
        }
    }
    func_0031DF90(w, 2.6f, 11.8f);
}

/* scatter the snowstorm's flakes */
void func_001541C0(STORM *w)
{
    int i;
    FLAKE *f;

    w->wind = 0.0f;
    w->timer = 180;
    for (i = 0; i < 100; i++) {
        f = &w->f[i];
        f->y = func_0019F230() * 704.0f;
        f->x = func_0019F230() * 1536.0f;
        if ((int)(func_0019F230() * 5.0f) & 1) {
            f->z = 2.6f;
        } else {
            f->z = 11.8000002f;
        }
        f->dy = func_0019F230() * 2.0f + 0.5f;
        f->b16 = func_0019F230() * 3.0f;
    }
}
