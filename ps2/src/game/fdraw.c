/* fdraw.c - drawing the fighters: the list of fighters to draw this frame, their parts, and
 * drawing each one.
 * From kofxi-atomiswave's src/game/fdraw.c, the same game on another board. */
#include "game/kofxi.h"

typedef struct {
    int unk[4];
    void *work;
} TASK;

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

void njReleaseTexture(NJS_TEXLIST *texlist);
void njExecuteFade();
void njFadeEnable(void);
void njFadeDisable(void);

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

void njSetTexture(NJS_TEXLIST *tl);
void njSetPaletteBankNum(unsigned int bank, int n);
void njSetTextureNum(unsigned int n);

/* a colour and how it changes (motion.c's COLOR) */
typedef struct {
    unsigned char b0;
    unsigned char b1;
    unsigned char b2;
    unsigned char b3;
    unsigned char b4;
    unsigned char b5;
    short w6;
    short w8;
    short w10;
    short w12;
    short w14;
} COLOR;

/* a part of a fighter (40 bytes; motion.c's PART) */
typedef struct {
    int l0;                    /* 0 */
    char unk4[4];
    unsigned short w8;          /* 8 */
    unsigned short w10;                  /* 10 */
    short w12;                  /* 12 */
    short w14;                  /* 14 */
    unsigned char b16;          /* 16 */
    unsigned char b17;          /* 17: in use */
    unsigned char b18;          /* 18 */
    unsigned char b19;          /* 19 */
    unsigned char b20;          /* 20 */
    unsigned char b21;          /* 21 */
    unsigned char b22;          /* 22: columns */
    unsigned char b23;          /* 23: rows */
    COLOR c24;                  /* 24 */
} PART;

/* where a sprite's pixels come from, and its colours (at 156 in the fighter) */
typedef struct {
    unsigned char **l0;         /* 0: its pixels */
    NJS_TEXLIST *l4;            /* 4 */
    char unk8[4];
    unsigned int l12;          /* 12 */
    char unk16[8];
    unsigned int col[4];       /* 24: the four corners' colours */
    unsigned int ocol[4];      /* 40: and offset colours */
    char unk56[5];
    unsigned char b61;          /* 61: in main memory, not in texture memory */
    char unk62[2];
} SPRSRC;

/* a fighter's sprite of a few 8-pixel rows (the hit sparks' strip?) */
typedef struct {
    SPRSRC *l0;                 /* 0 */
    VTX *l4;                    /* 4: its four vertices */
    unsigned int l8;           /* 8 */
    unsigned int l12;          /* 12: its texture */
    char unk16[4];
    unsigned int l20;          /* 20 */
    int l24;                   /* 24: -1, or the next of its own textures */
    short w28;                  /* 28: x */
    short w30;                  /* 30: y */
    char unk32[2];
    short w34;                  /* 34: how many rows, 0 for none */
    unsigned short w36;         /* 36 */
    char unk38[2];
    float f40;                  /* 40: width */
    float f44;                  /* 44: height */
    unsigned char b48;          /* 48: flips */
    char unk49[1];
    short w50;                  /* 50: the fighter's x */
    short w52;                  /* 52: the floor's y */
    unsigned char b54;          /* 54: with a shadow */
    char unk55[1];
    float f56;                  /* 56: the shadow's depth */
} FSPR;

/* what this file reads of a fighter */
typedef struct {
    short w0;                   /* 0: x */
    short w2;                   /* 2: y */
    float f4;                   /* 4: depth */
    char b8;                    /* 8: the kind of thing, for its depth */
    char unk9[39];
    unsigned char b48;          /* 48 */
    unsigned char b49;          /* 49 */
    char unk50[14];
    int l64;                   /* 64: pushed in x */
    int l68;                   /* 68: in y */
    char unk72[68];
    unsigned char b140;         /* 140: flips */
    char unk141[3];
    float f144;                 /* 144: scale x */
    float f148;                 /* 148: scale y */
    char unk152[4];
    SPRSRC src;                 /* 156 */
    unsigned int l220;         /* 220: the player */
    char unk224[10];
    unsigned short w234;        /* 234: the character */
    char unk236[388];
    unsigned int l624;         /* 624 */
    char unk628[30];
    unsigned short w658;        /* 658 */
    char unk660[4];
    unsigned char b664;         /* 664 */
    char unk665[1];
    unsigned char b666;         /* 666 */
    char unk667[1];
    PART part[3];               /* 668 */
    char unk788[376];
    unsigned int fl[3];        /* 1164: flags */
    unsigned int fl2[3];       /* 1176 */
    char unk1188[76];
    unsigned char b1264;        /* 1264 */
    char unk1265[271];
    int l1536;                 /* 1536: shaken in x */
    int l1540;                 /* 1540: in y */
} OBJ;

extern unsigned char D_009BD9C8;    /* 1: fade the fighters, 2: stop after */
extern float D_009BD9C0;            /* how much */

/* the file's variables, in the order they have in RAM (8C217FCC-8C25B250) */
unsigned int D_009B6DC0;               /* fighters in the list */
OBJ *player_table[128];                   /* the fighters to draw this frame */
NJS_TEXNAME D_009B6DD0[1024];
unsigned int D_009B9E00;
unsigned int D_009B9DF8;
unsigned int D_009B6DC8;
unsigned char g_8C21B200[262208];       /* 32-byte blocks of pixels to send this frame */
int D_009B6BB8;
int D_009B6BB0;
int D_009B6BA8;
int D_009B6BA0;

/* the fighters' textures */
NJS_TEXLIST D_003636E8 = { D_009B6DD0, 1024 };
void func_001A0560();
void func_0012FFF0(void);
void func_00303D60(VTX *v, int n, unsigned int t, int a);
unsigned char func_00162D30(short y);
extern NJS_TEXLIST D_003D0A18;
void syMemCopy32(void *d, void *s, int n);
void f_8C092ABA(NJS_TEXLIST *t, unsigned int a, unsigned int d, unsigned int o, int n);
void f_8C0923EC(NJS_TEXLIST *t, unsigned int tex, int b, int a, int n);
int abs(int);
void func_0012EEF0(OBJ *o);
void func_0019F2C0(int m);
void njTextureFilterMode(int m);
unsigned int *func_0018D780(unsigned short ch);
TASK *func_00189F20(unsigned int pl);
int func_0012EFD0(OBJ *o, PART *p, unsigned char a, unsigned short b);
int func_00160790(COLOR *c);
float func_0012FB50(unsigned int a, unsigned char b, float z0);
unsigned int f_8C08E400(FSPR *s, SPRSRC *x);
int f_8C08E690(int a, int b, int c, int d);
void f_8C08E6E4(FSPR *s, SPRSRC *x, int c, int bank);
void f_8C08DB72(FSPR *s, int bank);
extern unsigned int D_009BA208[];  /* drawing flags */
/* the shadows: which way they fall, how long they are */
typedef struct {
    unsigned char mode;
    float len;
} SHADOW;
extern SHADOW D_009B4530;
int func_00173C20(OBJ *o);
void func_00160750(COLOR *c);
int func_00173B30(PART *p);

/* whether a player number is not one of the slots' */
int func_001737A0(unsigned int a)
{
    switch (a & ~255) {
    case 0x100:
    case 0x200:
    case 0x400:
    case 0x800:
    case 0x1000:
    case 0x2000:
    case 0x8000:
    case 0x200000:
    case 0x400000:
    case 0x800000:
    case 0x1000000:
    case 0x80000:
    case 0x100000:
    case 0x10000:
    case 0x20000:
    case 0x40000:
    case 0x4000:
        return 0;
    default:
        return 1;
    }
}

void func_00173890(void)
{
    njReleaseTexture(&D_003636E8);
}

/* empty the list */
void func_001738A0(void)
{
    int i;

    D_009B9E00 = 0;
    D_009B9DF8 = 0;
    D_009B6DC8 = 0;
    D_009B6DC0 = 0;
    for (i = 0; i < 128; i++) {
        player_table[i] = 0;
    }
    D_009B6BB8 = 0;
    D_009B6BB0 = 0;
    D_009B6BA8 = 0;
    D_009B6BA0 = 0;
}

/* put a fighter in the list */
void func_00173920(OBJ *o)
{
    int l0;

    if (o) {
        if (D_009B6DC0 < 128) {
            if (func_001737A0(o->l220)) {
                func_001A0560();
            }
            player_table[D_009B6DC0] = o;
            D_009B6DC0++;
        } else {
            func_001A0560();
        }
    } else {
        func_001A0560();
    }
}

/* draw the fighters in the list, and empty it */
void func_001739C0(void)
{
    unsigned int i;
    int l68;
    OBJ *o;
    float m[16];

    for (i = 0; i < D_009B6DC0; i++) {
        o = player_table[i];
        if (!o->l220) {
            func_001A0560();
        }
        if (D_009BD9C8 & 1) {
            njExecuteFade(D_009BD9C0);
            njFadeEnable();
        }
        func_00173C20(o);
        if (D_009BD9C8 & 2) {
            njFadeDisable();
        }
    }
    D_009B9DF8 = D_009B9E00;
    D_009B6DC8 = 0;
    D_009B6DC0 = 0;
    func_0012FFF0();
}

/* set up n parts */
int func_00173AC0(PART *p, int n)
{
    int i;
    PART *q;

    q = p;
    for (i = 0; i < n; i++) {
        func_00173B30(q);
        func_00160750(&q->c24);
        q++;
    }
    return 0;
}

int func_00173B30(PART *p)
{
    p->b16 = 1;
    p->b17 = 0;
    p->w8 = 0xFFFF;
    p->b18 = 0;
    p->w10 = 0;
    p->w12 = 0;
    p->w14 = 0;
    p->b19 = 0;
    p->b20 = 0;
    p->b21 = 0;
    p->l0 = 0;
    p->c24.b0 = 0;
    p->c24.b1 = 0;
    p->c24.b2 = 0;
    p->c24.b3 = 0;
    p->c24.b4 = 255;
    p->c24.w14 = 0;
    return 0;
}

/* copy a part */
int func_00173B90(PART *d, PART *s)
{
    d->b17 = s->b17;
    d->w8 = s->w8;
    d->b18 = s->b18;
    d->w10 = s->w10;
    d->w12 = s->w12;
    d->w14 = s->w14;
    d->b19 = s->b19;
    d->b20 = s->b20;
    d->b21 = s->b21;
    d->l0 = s->l0;
    d->c24.b0 = s->c24.b0;
    d->c24.b1 = s->c24.b1;
    d->c24.b2 = s->c24.b2;
    d->c24.b3 = s->c24.b3;
    d->c24.b4 = s->c24.b4;
    d->c24.w14 = s->c24.w14;
    return 0;
}

/* draw a fighter: each of its three parts is a grid of 8x8 cells, read from the character's
 * table in one of ten packings, sent in strips of up to 16 and drawn */
extern void func_0031C510(short x, short y, unsigned char kind, float sx, float sy, float z, unsigned short cols, unsigned short rows, unsigned char flip, unsigned int bank, void *tex, void *p, FSPR *s, int mode, unsigned char b, int alpha, unsigned int ocol);
extern void *func_0018DA90(unsigned short ch);
extern short D_009BDB30;
extern short D_009BDB2C;
/* draw a fighter: each of its three parts is a grid of 8x8 cells, read from the character's
 * table in one of ten packings */
int func_00173C20(OBJ *o)
{
    short x;
    float z;
    void *tex;
    FSPR spr;
    short y;
    int rows;
    unsigned char *p;
    VTX vt[4];
    unsigned int bank;
    unsigned int ocol;
    float sx;
    PART *part;
    short y0;
    int alpha;
    float sy;
    unsigned int *tbl;
    unsigned short kind;
    unsigned int v;
    int mode;
    unsigned int l112;
    short x0;
    SPRSRC *src;
    unsigned short filt;
    int cols;
    long i;

    sx = o->f144;
    sy = o->f148;
    x = o->w0;
    y = o->w2;
    if (o->b48 & 8) {
        if (o->b140 & 2) {
            x += o->l64 * sx;
        } else {
            x -= o->l64 * sx;
        }
    }
    if (o->b49 & 8) {
        if (o->b140 & 1) {
            y += o->l68 * sy;
        } else {
            y -= o->l68 * sy;
        }
    }
    if (o->b140 & 2) {
        x += o->l1536 * sx;
    } else {
        x -= o->l1536 * sx;
    }
    if (o->b140 & 1) {
        y += o->l1540 * sy;
    } else {
        y -= o->l1540 * sy;
    }
    part = o->part;
    src = &o->src;
    spr.l4 = vt;
    spr.l0 = src;
    spr.f40 = sx;
    spr.f44 = sy;
    func_0012EEF0(o);
    if (!(o->l624 & 4)) {
        func_0019F2C0(0x18000);
        o->b666 &= ~1;
        for (i = 0; i < 3; i++) {
            if ((o->l220 & 0x180000) && i) {
                continue;
            }
            if (part->b17 && part->b16) {
                kind = (part->b18 >> 4) & 15;
                filt = part->b18 & 3;
                switch (kind) {
                case 0:
                    o->f4 = func_0012FB50(o->l220, o->b8, o->f4);
                    z = o->f4;
                    break;
                case 1:
                    z = func_0012FB50(o->l220, 1, o->f4);
                    break;
                case 2:
                    z = func_0012FB50(o->l220, 2, o->f4);
                    break;
                case 3:
                    z = func_0012FB50(o->l220, 3, o->f4);
                    break;
                case 4:
                    z = func_0012FB50(o->l220, 4, o->f4);
                    break;
                case 5:
                    z = func_0012FB50(o->l220, 5, o->f4);
                    break;
                case 6:
                    z = func_0012FB50(o->l220, 6, o->f4);
                    break;
                }
                switch (filt) {
                case 3:
                case 0:
                    switch (o->l220 & ~255) {
                    case 0x100:
                    case 0x200:
                    case 0x80000:
                    case 0x100000:
                        mode = 0x2000;
                        break;
                    case 0x800:
                    case 0x1000:
                    case 0x2000:
                    case 0x8000:
                    case 0x200000:
                    case 0x400000:
                    case 0x800000:
                    case 0x1000000:
                    case 0x400:
                    case 0x10000:
                    case 0x20000:
                    case 0x40000:
                    case 0x4000:
                        mode = 0;
                        break;
                    default:
                        func_001A0560();
                        break;
                    }
                    break;
                case 1:
                    mode = 0;
                    break;
                case 2:
                    mode = 0x2000;
                    break;
                }
                tbl = func_0018D780(o->w234);
                if (tbl[0] <= part->w8) {
                    part->w8 = 0;
                }
                l112 = tbl[part->w8 + 1];
                p = (unsigned char *)func_0018D780(o->w234) + l112;
                part->l0 = D_009B9E00;
                if (src->b61) {
                    spr.l20 = 0;
                    spr.l24 = -1;
                    if (o->l220 & 0x80000) {
                        spr.l24 = ((OBJ *)func_00189F20(o->l220)->work)->part[i].l0;
                    }
                }
                v = *(unsigned int *)p;
part->b19 = v;
part->b20 = (unsigned char)(v >> 8);
filt = (unsigned short)(v >> 16) & 255;
cols = filt;
rows = (unsigned int)(unsigned char)(v >> 24);
part->b22 = cols;
part->b23 = rows;
                bank = func_0012EFD0(o, part, o->b664, o->w658);
                ocol = src->ocol[0];
alpha = part->c24.b5;
 alpha = alpha != 255 ? alpha : part->c24.b4;
                if (!(o->l624 & 0x49200)) {
                    if (!(o->l624 & 0x200000)) {
                        func_00160790(&part->c24);
                    }
                }
                if (o->l220 & 0x70000) {
                    alpha = 255;
                    ocol = 0;
                }
                spr.l8 = part->w8;
                spr.b48 = part->b21 ^ o->b140;
                if (spr.b48 & 2) {
                    x0 = x - (short)(part->w12 * sx);
                } else {
                    x0 = x + (short)(part->w12 * sx);
                }
                if (spr.b48 & 1) {
                    y0 = y - (short)(part->w14 * sy);
                } else {
                    y0 = y + (short)(part->w14 * sy);
                }
                spr.b54 = 1;
                spr.w50 = o->w0;
                spr.w52 = o->w2;
                spr.f56 = func_0012FB50(o->l220, 8, o->f4);
                if (!(o->l220 & 768)) {
                    spr.b54 = 0;
                } else if (o->fl[0] & 0x8000) {
                    spr.b54 = 0;
                } else if (o->b1264 & 128) {
                    spr.b54 = 0;
                } else if (i) {
                    spr.b54 = 0;
                } else if (part->c24.b4 == 0) {
                    spr.b54 = 0;
                } else if (o->w2 != 672) {
                    spr.b54 = 0;
                } else if (o->fl2[0] & 256) {
                    spr.b54 = 0;
                }
                tex = *(void **)func_0018DA90(o->w234);
                if (spr.b48 & 2) {
                    x0 -= sx * ((unsigned short)cols * 8);
                }
                if (spr.b48 & 1) {
                    y0 -= sy * ((unsigned short)rows * 8);
                }
                x0 -= D_009BDB30;
                y0 -= D_009BDB2C;
                func_0031C510(x0, y0, part->b20, sx, sy, z, cols, rows, spr.b48, bank, tex, p + 4, &spr, mode, src->b61, alpha, ocol);
            }
            part++;
        }
    }
}
