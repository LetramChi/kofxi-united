/* fdebug.c - the fighters' debug drawing: their boxes, their place and where they face, and
 * the frames of their parts.
 * @base 8C090758 */
#include "kofxi.h"
#include <mathf.h>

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

/* a part of a fighter (40 bytes) */
typedef struct {
    long l0;
    char unk4[4];
    unsigned short w8;
    short w10;
    short w12;                  /* 12: x */
    short w14;                  /* 14: y */
    unsigned char b16;
    unsigned char b17;          /* 17: in use */
    unsigned char b18;
    unsigned char b19;
    unsigned char b20;
    unsigned char b21;
    unsigned char b22;          /* 22: columns */
    unsigned char b23;          /* 23: rows */
    COLOR c24;
} PART;

/* a box of the fighter's body (10 bytes) */
typedef struct {
    short w0;                   /* 0: x */
    short w2;                   /* 2: y */
    unsigned char b4;           /* 4: the kind */
    unsigned char b5;
    unsigned char b6;
    unsigned char b7;           /* 7: half the width */
    unsigned char b8;           /* 8: half the height */
    char b9;
} HIT;

/* what this file reads of a fighter */
typedef struct {
    short w0;                   /* 0: x */
    short w2;                   /* 2: y */
    char unk4[60];
    long l64;                   /* 64: pushed in x */
    long l68;                   /* 68: in y */
    char unk72[68];
    unsigned char b140;         /* 140: flips */
    char unk141[3];
    float f144;                 /* 144: scale x */
    float f148;                 /* 148: scale y */
    char unk152[68];
    unsigned long l220;         /* 220: the player */
    char unk224[10];
    unsigned short w234;        /* 234: the character */
    unsigned short w236;        /* 236 */
    unsigned short w238;        /* 238 */
    char unk240[276];
    unsigned char b516;         /* 516 */
    char unk517[111];
    unsigned short w628;        /* 628: the action */
    char unk630[15];
    unsigned char b645;         /* 645: the boxes in use */
    char unk646[22];
    PART part[3];               /* 668 */
    HIT h[7];                   /* 788 */
} OBJ;

/* a coloured point */
typedef struct {
    float x;
    float y;
    float z;
    unsigned long col;
} PVTX;

/* the camera (stage.c) */
typedef struct {
    short x;
    short y;
    float zoom;
    char unk8[4];
    short y0;
    short y1;
    short x0;
    short x1;
} CAMERA;
extern CAMERA g_8C27CAA8;

/* a value shown next to a fighter */
typedef struct {
    unsigned long col;
    char name[16];
    unsigned char size;         /* 20: hex digits */
    char pad21[3];
    unsigned long val;          /* 24 */
} WATCH;

/* something queued to be drawn (28 bytes) */
typedef struct {
    long l0;
    long l4;
    long l8;
    long l12;
    long l16;
    unsigned short w20;
    short w22;
    unsigned char b24;          /* 24: the kind */
    unsigned char b25;
    char pad26[2];
} QUEUED;
extern long g_8C35A398;

void f_8C0B9538(long x, long y, WATCH *w, long n);
void njPrintColor(unsigned long c);
void njPrint(long loc, const char *fmt, ...);
char f_8C0A9D9C(long a, long b);
void f_8C0AA340(void *a, long *b, long *c);
void njSetPaletteMode(long m);
void njSetPaletteData(long a, long n, long d);
void f_8C0BEB70(long *p);
void f_8C0A9CB8(void);
long f_8C0C8662(void);
void syMemSet(void *d, long v, long n);
void syFree(void *p);
unsigned char f_8C0924B4(void);
void f_8C092788(void);
void f_8C0BE982(short n);
unsigned long njCalcTexture(long f);
void njSetTexture(void *tl);
void njSetTextureNum(unsigned long n);
long nuLoadTextureReq(void *tl);
void nuReLoadTextureNum(unsigned long n, long a, long b, long c);
void njReLoadTexturePartNum(unsigned long n, long a, long b, long c);
float f_8C095064(void);
void njReadTexturePartNum(unsigned long n, long a, long b, long c);
void f_8C0950EE();

/* a part of a texture to read back */
typedef struct {
    void *l0;                   /* 0: its texture list */
    unsigned long l4;           /* 4: which texture */
    long l8;
    long l12;
    long l16;
} PEND;

/* Ninja's NJS_TEXNAME and NJS_TEXLIST */
typedef struct {
    void *filename;
    unsigned long attr;
    unsigned long texaddr;
} NJS_TEXNAME;
typedef struct {
    void *textures;
    unsigned long nbTexture;
} NJS_TEXLIST;

/* where a sprite's pixels come from (fdraw.c's SPRSRC) */
typedef struct {
    unsigned char **l0;
    NJS_TEXLIST *l4;
    long l8;
    unsigned long l12;
    long l16;
    long l20;
    unsigned long col[4];
    unsigned long ocol[4];
    short w56;
    short w58;
    unsigned char b60;
    unsigned char b61;
    char unk62[2];
} SPRSRC;

/* something with textures of its own */
typedef struct {
    float x;
    float y;
    float z;
    float u;
    float v;
    long l20;                   /* 20: its colour */
    long l24;
} CORNER;
typedef struct {
    float x;
    float y;
    float z;
    long col;
} FLATPT;
typedef struct {
    long l0;
    NJS_TEXLIST *l4;
    CORNER v[4];                /* 8 */
    long l120;                  /* 120: sharp pixels if 0 */
    long l124;
    short w128;                 /* 128: the texture it uses */
    char unk130[9];
    unsigned char b139;         /* 139: the kind */
    char unk140;
    unsigned char b141;         /* 141: tiles across */
    unsigned char b142;         /* 142: tiles down */
    char unk143[3];
    unsigned short w146;        /* 146: a tile's width */
    unsigned short w148;        /* 148: a tile's height */
} TEXUSER;
void njExecuteFade(float f);
void njFadeEnable(void);
void njFadeDisable(void);
void njTextureFilterMode(long m);
extern unsigned char g_8C27D388;
extern float g_8C27D38C;
extern short g_8C27CAB8;
extern short g_8C27CAB4;
typedef struct { float x; float y; float z; } NJS_POINT3;
typedef struct { float x; float y; } NJS_POINT2;
void njDrawTexture3DHEx(CORNER *v, long n, long a);
void njDrawTextureHEx(CORNER *v, long n, long a);
void njDrawLineExStart(float w, unsigned long col, long a);
void njDrawLineExEnd(void);
void njDrawLine3DExSetList(NJS_POINT3 *p, long n);
void njDrawLine3DExSetStrip(NJS_POINT3 *p, long n);
void njDrawLine2DExSetList(NJS_POINT2 *p, float z, long n);
void njDrawLine2DExSetStrip(NJS_POINT2 *p, float z, long n);
void njDrawPolygon3DEx(PVTX *v, long n, long a);
void f_8C0E1D52(long a, float s, float x, float y, float z, float w, long k);
void f_8C092FE0(TEXUSER *p);
void f_8C093054(TEXUSER *p);
void f_8C0932D8(CORNER *v, long n, long a, long b);
#define njAbs(n) ((float)fabsf((float)(n)))
typedef struct {
    TEXUSER *l0;
    short w4;
    char pad6[2];
} TEXENT;

WATCH g_8C12AFF4[5] = {
    { 0xFFC0C0C0, "CHAR", 4, { 0 }, 0 },
    { 0xFFC0C0C0, "ACT ", 4, { 0 }, 0 },
    { 0xFFC0C0C0, "COND", 4, { 0 }, 0 },
    { 0xFFC0C0C0, "OCND", 4, { 0 }, 0 },
    { 0xFFC0C0C0, "DCND", 4, { 0 }, 0 },
};

char g_8C12B080 = 0;                /* draw with depth */
NJS_TEXNAME g_8C12B084[1] = {       /* the debug print's font */
    { "BaseFont.pvr", 0x800000, 0 },
};
NJS_TEXLIST g_8C12B090 = { g_8C12B084, 1 };
long g_8C12B098 = 0;                /* the palette being loaded */
long g_8C12B09C = 0;
long g_8C12B0A0 = 0;
long g_8C12B0A4 = -1;               /* the second texture queue's place */
long g_8C12B0A8 = -1;
long g_8C12B0AC = 0;

extern unsigned long g_8C35AB38[];  /* drawing flags */
extern unsigned long g_8C12ABEC[];  /* the colour of each kind of box */
float f_8C08D452(void);
void f_8C093654(float w, unsigned long col, long a, float *pts, float z, long n);
void f_8C0934AE(float w, unsigned long col, long a, float *pts, float z, long n);
void f_8C0937F8(PVTX *v, long n, long a);

/* the file's variables, in the order they have in RAM (8C25B250-8C27CA80) */
unsigned short g_8C25B250;
TEXENT g_8C25B254[256];
unsigned short g_8C25BA54;
unsigned short g_8C25BA56;              /* how many are queued */
unsigned short g_8C25BA58;
QUEUED g_8C25BA5C[4096];
PEND g_8C277A5C[1024];
unsigned short g_8C27CA5C;              /* how many were queued last frame */
unsigned short g_8C27CA5E;
QUEUED g_8C27CA60[1];                   /* the second queue */
unsigned long g_8C27CA7C;               /* texture memory in use */

/* draw a fighter's boxes, a cross where it is and where it was pushed from, arrows for the
 * way it faces, and the frames of its parts in its player's colour */
void f_8C090758(OBJ *o, float f)
{
    float pts[10];
    short x;
    short y;
    long i;
    long bx;
    long by;
    float z;
    PART *part;
    PVTX pv[5];
    unsigned long col[4] = { 0x80FF0000, 0x8000FF00, 0x80FF0000, 0x8000FF00 };
    unsigned long pl;
    short py;
    short px;
    short dx;
    short dy;

    if (g_8C35AB38[0] & 2048) {
        x = o->w0;
        y = o->w2;
        for (i = 0; i < 4; i++) {
            if (o->b645 & (1 << i)) {
                if (o->b140 & 2) {
                    bx = x + o->h[i].w0 * o->f144;
                } else {
                    bx = x - o->h[i].w0 * o->f144;
                }
                if (o->b140 & 1) {
                    by = y + o->h[i].w2 * o->f148;
                } else {
                    by = y - o->h[i].w2 * o->f148;
                }
                pts[0] = bx - o->h[i].b7 * o->f144;
                pts[2] = bx - o->h[i].b7 * o->f144;
                pts[4] = bx + o->h[i].b7 * o->f144;
                pts[6] = bx + o->h[i].b7 * o->f144;
                pts[8] = bx - o->h[i].b7 * o->f144;
                pts[1] = by - o->h[i].b8 * o->f148;
                pts[3] = by + o->h[i].b8 * o->f148;
                pts[5] = by + o->h[i].b8 * o->f148;
                pts[7] = by - o->h[i].b8 * o->f148;
                pts[9] = by - o->h[i].b8 * o->f148;
                z = f_8C08D452();
                f_8C093654(1.0f, g_8C12ABEC[o->h[i].b4], 0, pts, z, 5);
            }
        }
        for (i = 4; i < 6; i++) {
            if (o->b645 & (1 << i)) {
                if (o->b140 & 2) {
                    bx = x + o->h[i].w0 * o->f144;
                } else {
                    bx = x - o->h[i].w0 * o->f144;
                }
                if (o->b140 & 1) {
                    by = y + o->h[i].w2 * o->f148;
                } else {
                    by = y - o->h[i].w2 * o->f148;
                }
                pts[0] = bx - o->h[i].b7 * o->f144;
                pts[2] = bx - o->h[i].b7 * o->f144;
                pts[4] = bx + o->h[i].b7 * o->f144;
                pts[6] = bx + o->h[i].b7 * o->f144;
                pts[8] = bx - o->h[i].b7 * o->f144;
                pts[1] = by - o->h[i].b8 * o->f148;
                pts[3] = by + o->h[i].b8 * o->f148;
                pts[5] = by + o->h[i].b8 * o->f148;
                pts[7] = by - o->h[i].b8 * o->f148;
                pts[9] = by - o->h[i].b8 * o->f148;
                z = f_8C08D452();
                f_8C093654(1.0f, 0xFFFF00, 0, pts, z, 5);
            }
        }
        i = 6;
        if (o->b140 & 2) {
            bx = x + o->h[i].w0 * o->f144;
        } else {
            bx = x - o->h[i].w0 * o->f144;
        }
        if (o->b140 & 1) {
            by = y + o->h[i].w2 * o->f148;
        } else {
            by = y - o->h[i].w2 * o->f148;
        }
        pts[0] = bx - o->h[i].b7 * o->f144;
        pts[2] = bx - o->h[i].b7 * o->f144;
        pts[4] = bx + o->h[i].b7 * o->f144;
        pts[6] = bx + o->h[i].b7 * o->f144;
        pts[8] = bx - o->h[i].b7 * o->f144;
        pts[1] = by - o->h[i].b8 * o->f148;
        pts[3] = by + o->h[i].b8 * o->f148;
        pts[5] = by + o->h[i].b8 * o->f148;
        pts[7] = by - o->h[i].b8 * o->f148;
        pts[9] = by - o->h[i].b8 * o->f148;
        z = f_8C08D452();
        f_8C093654(1.0f, 0xFFFFFF, 0, pts, z, 5);
    }
    if (g_8C35AB38[0] & 1024) {
        if (o->l64 || o->l68) {
            if (o->b140 & 2) {
                x = o->w0 + o->l64 * o->f144;
            } else {
                x = o->w0 - o->l64 * o->f144;
            }
            if (o->b140 & 1) {
                y = o->w2 + o->l68 * o->f148;
            } else {
                y = o->w2 - o->l68 * o->f148;
            }
            pts[0] = x - 8;
            pts[1] = y;
            pts[2] = x + 8;
            pts[3] = y;
            pts[4] = x;
            pts[5] = y - 8;
            pts[6] = x;
            pts[7] = y + 8;
            z = f_8C08D452();
            f_8C0934AE(1.0f, 0xFF00, 0, pts, z, 4);
        }
        x = o->w0;
        y = o->w2;
        pts[0] = x - 8;
        pts[1] = y;
        pts[2] = x + 8;
        pts[3] = y;
        pts[4] = x;
        pts[5] = y - 8;
        pts[6] = x;
        pts[7] = y + 8;
        z = f_8C08D452();
        f_8C0934AE(1.0f, 0xFF0000, 0, pts, z, 4);
        if (o->l220 & 0x01E0BF00) {
            if (o->b140 & 2) {
                pts[0] = x + 8;
                pts[1] = y + 8;
                pts[2] = x + 8;
                pts[3] = y - 8;
                pts[4] = x + 16;
                pts[5] = y;
                pts[6] = pts[0];
                pts[7] = pts[1];
                z = f_8C08D452();
                f_8C093654(1.0f, 0xFF0000, 0, pts, z, 4);
            } else {
                pts[0] = x - 8;
                pts[1] = y + 8;
                pts[2] = x - 8;
                pts[3] = y - 8;
                pts[4] = x - 16;
                pts[5] = y;
                pts[6] = pts[0];
                pts[7] = pts[1];
                z = f_8C08D452();
                f_8C093654(1.0f, 0xFF0000, 0, pts, z, 4);
            }
            if (o->b140 & 1) {
                pts[0] = x - 8;
                pts[1] = y + 8;
                pts[2] = x + 8;
                pts[3] = y + 8;
                pts[4] = x;
                pts[5] = y + 16;
                pts[6] = pts[0];
                pts[7] = pts[1];
                z = f_8C08D452();
                f_8C093654(1.0f, 0xFF0000, 0, pts, z, 4);
            } else {
                pts[0] = x - 8;
                pts[1] = y - 8;
                pts[2] = x + 8;
                pts[3] = y - 8;
                pts[4] = x;
                pts[5] = y - 16;
                pts[6] = pts[0];
                pts[7] = pts[1];
                z = f_8C08D452();
                f_8C093654(1.0f, 0xFF0000, 0, pts, z, 4);
            }
        }
    }
    if (g_8C35AB38[1] & 2) {
        pl = (o->l220 & 12) >> 2;
        part = &o->part[0];
        for (i = 0; i < 2; i++) {
            if (part->b17) {
                if (o->b140 & 2) {
                    px = x - (short)(part->w12 * o->f144);
                    dx = -(short)(o->f144 * 8.0f);
                } else {
                    px = x + (short)(part->w12 * o->f144);
                    dx = o->f144 * 8.0f;
                }
                if (o->b140 & 1) {
                    py = y - (short)(part->w14 * o->f148);
                    dy = -(short)(o->f148 * 8.0f);
                } else {
                    py = y + (short)(part->w14 * o->f148);
                    dy = o->f148 * 8.0f;
                }
                pv[0].x = px;
                pv[0].y = py;
                pv[0].z = f_8C08D452();
                pv[0].col = col[pl];
                pv[1].x = px;
                pv[1].y = py + dy * part->b23;
                pv[1].z = pv[0].z;
                pv[1].col = pv[0].col;
                pv[2].x = px + dx * part->b22;
                pv[2].y = py;
                pv[2].z = pv[0].z;
                pv[2].col = pv[0].col;
                pv[3].x = px + dx * part->b22;
                pv[3].y = py + dy * part->b23;
                pv[3].z = pv[0].z;
                pv[3].col = pv[0].col;
                f_8C0937F8(pv, 4, 1);
            }
            part++;
        }
    }
}

/* show a fighter's character, action and conditions next to it */
void f_8C091B36(OBJ *o)
{
    long i;
    long l16;
    long l12;
    long l8;
    long px;
    long py;

    if (!(g_8C35AB38[1] & 256)) {
        return;
    }
    if (o->l220 & 0x01E0BF00) {
        px = (float)(o->w0 - g_8C27CAA8.x0) / (float)(g_8C27CAA8.x1 - g_8C27CAA8.x0) * 640.0f / 8.0f;
        py = (float)(o->w2 - g_8C27CAA8.y0) / (float)(g_8C27CAA8.y1 - g_8C27CAA8.y0) * 480.0f / 8.0f;
        py -= 4;
        i = 0;
        g_8C12AFF4[i++].val = o->w234;
        g_8C12AFF4[i++].val = o->w628;
        g_8C12AFF4[i++].val = o->w236;
        g_8C12AFF4[i++].val = o->w238;
        g_8C12AFF4[i++].val = o->b516;
        f_8C0B9538(px, py, g_8C12AFF4, 5);
        for (i = 0; i < sizeof(g_8C12AFF4) / sizeof(g_8C12AFF4[0]); i++) {
            njPrintColor(g_8C12AFF4[i].col);
            switch (g_8C12AFF4[i].size) {
            case 2:
                njPrint((px + 5) << 16 | (py + i), "%02XH", g_8C12AFF4[i].val);
                break;
            case 4:
                njPrint((px + 5) << 16 | (py + i), "%04XH", g_8C12AFF4[i].val);
                break;
            case 8:
                njPrint((px + 5) << 16 | (py + i), "%08XH", g_8C12AFF4[i].val);
                break;
            }
        }
    }
}

long f_8C091D88(void *a)
{
    if (f_8C0A9D9C(0, 0) == -1) {
        f_8C0AA340(a, &g_8C35A398, &g_8C12B098);
    }
    if (f_8C0A9D9C(0, 0) != -2) {
        if (g_8C12B098) {
            njSetPaletteMode(0);
            njSetPaletteData(608, 160, g_8C12B098);
            f_8C0BEB70(&g_8C12B098);
            f_8C0A9CB8();
            return 1;
        } else {
            f_8C0A9CB8();
            return -1;
        }
    }
    return 0;
}

void f_8C091E38(void)
{
    g_8C27CA5C = g_8C25BA56;
    g_8C27CA5E = g_8C25BA58;
}

long f_8C091E4C(void)
{
    if (f_8C0C8662() < 0) {
        return -1;
    }
    return 0;
}

long f_8C091E82(void)
{
    if (g_8C12B0A4 == -1) {
        return 1;
    }
    return 0;
}

/* empty the queue */
void f_8C091EA0(void)
{
    long i;
    QUEUED *q;

    g_8C25BA56 = 0;
    g_8C25BA58 = 0;
    g_8C12B0A4 = -1;
    for (i = 0; i < 4096; i++) {
        q = &g_8C25BA5C[i];
        syMemSet(q, 0, 28);
        q->w22 = 255;
    }
}

void f_8C091F0C(void)
{
    long l0;

    if (g_8C12B0A4 == -1) {
        g_8C25BA58 = 0;
    }
}

/* queue something of kind 0 */
long f_8C091F22(long a)
{
    long n;

    n = g_8C25BA56;
    if (n == 4096) {
        return -1;
    }
    g_8C25BA5C[n].l0 = a;
    g_8C25BA5C[n].b24 = 0;
    g_8C25BA5C[n].w20 = 0;
    g_8C25BA5C[n].l4 = 0;
    g_8C25BA5C[n].l12 = 0;
    g_8C25BA5C[n].l16 = 0;
    g_8C25BA5C[n].l8 = 0;
    g_8C25BA56++;
    return 0;
}

/* of kind 16 */
long f_8C091FE4(long a, long b, unsigned char c)
{
    long n;

    n = g_8C25BA56;
    if (n == 4096) {
        return -1;
    }
    g_8C25BA5C[n].l0 = a;
    g_8C25BA5C[n].b24 = 16;
    g_8C25BA5C[n].w20 = 0;
    g_8C25BA5C[n].l4 = 0;
    g_8C25BA5C[n].l12 = 0;
    g_8C25BA5C[n].l16 = 0;
    g_8C25BA5C[n].l8 = b;
    g_8C25BA5C[n].b25 = c;
    g_8C25BA56++;
    return 0;
}

/* of kind 32 */
long f_8C0920B8(long a, short b)
{
    long n;

    n = g_8C25BA56;
    if (n == 4096) {
        return -1;
    }
    g_8C25BA5C[n].l0 = a;
    g_8C25BA5C[n].b24 = 32;
    g_8C25BA5C[n].w20 = 0;
    g_8C25BA5C[n].l4 = 0;
    g_8C25BA5C[n].l12 = 0;
    g_8C25BA5C[n].l16 = 0;
    g_8C25BA5C[n].l8 = 0;
    g_8C25BA5C[n].b25 = 0;
    g_8C25BA5C[n].w22 = b;
    g_8C25BA56++;
    return 0;
}

/* free what last frame's queue left behind */
void f_8C0921A0(void)
{
    long i;
    long j;
    void **p;

    for (i = 0; i < g_8C27CA5C; i++) {
        if (g_8C25BA5C[i].b24 & 16) {
            p = (void **)g_8C25BA5C[i].l8;
            for (j = 0; j < g_8C25BA5C[i].b25; j++) {
                if (*p) {
                    syFree(*p);
                    *p = 0;
                }
                p++;
            }
        }
        if (g_8C25BA5C[i].b24 & 32) {
            f_8C0BE982(g_8C25BA5C[i].w22);
        }
    }
    for (i = 0; i < g_8C27CA5E; i++) {
        if (g_8C25BA5C[i].b24 & 16) {
            p = (void **)g_8C25BA5C[i].l8;
            for (j = 0; j < g_8C25BA5C[i].b25; j++) {
                if (*p) {
                    syFree(*p);
                    *p = 0;
                }
                p++;
            }
        }
        if (g_8C25BA5C[i].b24 & 32) {
            f_8C0BE982(g_8C25BA5C[i].w22);
        }
    }
}

/* of kind 1 */
long f_8C092324(long a, short b, long c, long d, long e)
{
    long n;

    n = g_8C25BA56;
    if (n == 4096) {
        return -1;
    }
    g_8C25BA5C[n].l0 = a;
    g_8C25BA5C[n].b24 = 1;
    g_8C25BA5C[n].w20 = b;
    g_8C25BA5C[n].l4 = c;
    g_8C25BA5C[n].l12 = d;
    g_8C25BA5C[n].l16 = e;
    g_8C25BA5C[n].l8 = 0;
    g_8C25BA56++;
    return 0;
}

/* of kind 2 */
long f_8C0923EC(long a, short b, long c, long d, long e)
{
    long n;

    n = g_8C25BA56;
    if (n == 4096) {
        return -1;
    }
    g_8C25BA5C[n].l0 = a;
    g_8C25BA5C[n].b24 = 2;
    g_8C25BA5C[n].w20 = b;
    g_8C25BA5C[n].l4 = c;
    g_8C25BA5C[n].l12 = d;
    g_8C25BA5C[n].l16 = e;
    g_8C25BA5C[n].l8 = 0;
    g_8C25BA56++;
    return 0;
}

/* do what is queued, loading textures while there is time left in the frame; returns 1 once
 * the queue is empty */
unsigned char f_8C0924B4(void)
{
    long i;
    long j;
    long n;
    void **p;
    long l16;
    long kind;
    long done;
    unsigned short t;
    short w4;
    unsigned long mem;

    n = g_8C25BA56;
    if (g_8C12B0A4 == -1) {
        g_8C12B0A4 = 0;
    }
    for (i = g_8C12B0A4; i < n; i++) {
        done = 1;
        switch (kind = g_8C25BA5C[i].b24 & 15) {
        case 0:
            done = 0;
            mem = njCalcTexture(0);
            njSetTexture((void *)g_8C25BA5C[i].l0);
            while ((t = f_8C095064()) < 13) {
                done = nuLoadTextureReq((void *)g_8C25BA5C[i].l0);
                if (done == -1) {
                    done = nuLoadTextureReq((void *)g_8C25BA5C[i].l0);
                }
                if (done == 1) {
                    break;
                }
                if (mem == g_8C27CA7C) {
                    break;
                }
            }
            g_8C27CA7C = mem;
            break;
        case 1:
            njSetTexture((void *)g_8C25BA5C[i].l0);
            njSetTextureNum(0);
            nuReLoadTextureNum(g_8C25BA5C[i].w20, g_8C25BA5C[i].l4, g_8C25BA5C[i].l12, g_8C25BA5C[i].l16);
            break;
        case 2:
            njSetTexture((void *)g_8C25BA5C[i].l0);
            njSetTextureNum(0);
            njReLoadTexturePartNum(g_8C25BA5C[i].w20, g_8C25BA5C[i].l4, g_8C25BA5C[i].l12, g_8C25BA5C[i].l16);
            break;
        }
        if (!done) {
            break;
        }
        if (g_8C25BA5C[i].b24 & 16) {
            p = (void **)g_8C25BA5C[i].l8;
            for (j = 0; j < g_8C25BA5C[i].b25; j++) {
                if (*p) {
                    syFree(*p);
                    *p = 0;
                }
                p++;
            }
        }
        if (g_8C25BA5C[i].b24 & 32) {
            f_8C0BE982(g_8C25BA5C[i].w22);
        }
    }
    if (i >= n) {
        g_8C12B0A4 = -1;
        g_8C25BA56 = 0;
        return 1;
    } else {
        g_8C12B0A4 = i;
        return 0;
    }
}
/* the same for the second queue, once the first is empty */
void f_8C092788(void)
{
    long i;
    long j;
    long n;
    void **p;
    long l16;
    long kind;
    long done;
    unsigned short t;
    short w4;
    unsigned long mem;

    if (g_8C25BA56) {
        return;
    }
    n = g_8C25BA58;
    if (g_8C12B0A4 == -1) {
        g_8C12B0A4 = 0;
    }
    for (i = g_8C12B0A4; i < n; i++) {
        done = 1;
        switch (kind = g_8C27CA60[i].b24 & 15) {
        case 0:
            done = 0;
            mem = njCalcTexture(0);
            njSetTexture((void *)g_8C27CA60[i].l0);
            while ((t = f_8C095064()) < 13) {
                done = nuLoadTextureReq((void *)g_8C27CA60[i].l0);
                if (done == -1) {
                    done = nuLoadTextureReq((void *)g_8C27CA60[i].l0);
                }
                if (done == 1) {
                    break;
                }
                if (mem == g_8C27CA7C) {
                    break;
                }
            }
            g_8C27CA7C = mem;
            break;
        case 1:
            njSetTexture((void *)g_8C27CA60[i].l0);
            njSetTextureNum(0);
            nuReLoadTextureNum(g_8C27CA60[i].w20, g_8C27CA60[i].l4, g_8C27CA60[i].l12, g_8C27CA60[i].l16);
            break;
        case 2:
            njSetTexture((void *)g_8C25BA5C[i].l0);    /* the first queue's: SNK's slip */
            njSetTextureNum(0);
            njReLoadTexturePartNum(g_8C27CA60[i].w20, g_8C27CA60[i].l4, g_8C27CA60[i].l12, g_8C27CA60[i].l16);
            break;
        }
        if (!done) {
            break;
        }
        if (g_8C27CA60[i].b24 & 16) {
            p = (void **)g_8C27CA60[i].l8;
            for (j = 0; j < g_8C27CA60[i].b25; j++) {
                if (*p) {
                    syFree(*p);
                    *p = 0;
                }
                p++;
            }
        }
        if (g_8C27CA60[i].b24 & 32) {
            f_8C0BE982(g_8C27CA60[i].w22);
        }
    }
    if (i >= n) {
        g_8C12B0A4 = -1;
        g_8C25BA58 = 0;
    } else {
        g_8C12B0A4 = i;
    }
}

void f_8C092A46(void)
{
    if (f_8C0924B4()) {
        f_8C092788();
    }
}

void f_8C092A60(void)
{
    long i;
    PEND *p;

    g_8C25B250 = 0;
    p = g_8C277A5C;
    for (i = 0; i < 1024; i++) {
        p->l0 = 0;
        p->l4 = 0;
        p->l16 = 0;
        p->l8 = 0;
        p->l12 = 0;
    }
}

void f_8C092AB0(void)
{
    g_8C25B250 = 0;
}

/* note a part of a texture to read back at the end of the frame */
long f_8C092ABA(void *tl, unsigned long tex, long d, long off, long n)
{
    long k;

    k = g_8C25B250;
    if (k >= 1024) {
        f_8C0950EE();
    } else {
        g_8C277A5C[k].l0 = tl;
        g_8C277A5C[k].l4 = tex;
        g_8C277A5C[k].l16 = d;
        g_8C277A5C[k].l8 = off;
        g_8C277A5C[k].l12 = n;
        g_8C25B250++;
    }
    if (tex >= 0x40000) {
        f_8C0950EE();
    }
    return 0;
}

/* read them back */
void f_8C092B80(void)
{
    long i;
    long n;

    n = g_8C25B250;
    for (i = 0; i < n; i++) {
        njSetTexture(g_8C277A5C[i].l0);
        njReadTexturePartNum(g_8C277A5C[i].l4, g_8C277A5C[i].l16, g_8C277A5C[i].l8, g_8C277A5C[i].l12);
    }
    g_8C25B250 = 0;
}

/* set up where a sprite's pixels come from */
void f_8C092C28(SPRSRC *x)
{
    long i;

    *&x->b60 = 0;
    x->l20 = 0;
    x->w56 = 0;
    x->w58 = 0;
    x->l16 = 0;
    x->b61 = 1;
    x->l8 = 8192;
    x->l12 = 1;
    x->l0 = 0;
    x->l4 = 0;
    for (i = 0; i < 4; i++) {
        x->col[i] = 0xFFFFFF;
        x->ocol[i] = 0;
    }
}

void f_8C092CB0(void)
{
    long i;
    TEXENT *p;

    p = g_8C25B254;
    for (i = 0; i < 256; i++) {
        p->l0 = 0;
        p->w4 = 0;
        p++;
    }
    g_8C25BA54 = 0;
}

long f_8C092CFC(TEXUSER *x, short b)
{
    if (g_8C25BA54 < 256) {
        if (x->l4->nbTexture > x->w128) {
            g_8C25B254[g_8C25BA54].l0 = x;
            g_8C25B254[g_8C25BA54].w4 = b;
            g_8C25BA54++;
            return 1;
        }
    }
    return 0;
}

long f_8C092D70(TEXUSER *x)
{
    long i;

    if (x->l4->nbTexture > x->w128) {
        for (i = 0; i < 256; i++) {
            if (g_8C25B254[i].l0 == x) {
                g_8C25B254[i].l0 = 0;
                g_8C25B254[g_8C25BA54].w4 = 0;
                break;
            }
        }
        return 1;
    }
    return 0;
}

/* draw everything that was put down this frame */
void f_8C092DEE(void)
{
    long i;
    long j;
    long unused;
    PVTX pt[4];
    TEXUSER *p;

    if (g_8C27D388 & 2) {
        njExecuteFade(g_8C27D38C);
        njFadeEnable();
    }
    for (i = 0; i < g_8C25BA54; i++) {
        p = g_8C25B254[i].l0;
        if (p == 0) {
            continue;
        }
        switch (p->b139) {
        case 0:
            if (p->l120 == 0) {
                njTextureFilterMode(0);
            } else {
                njTextureFilterMode(0x2000);
            }
            njSetTexture(p->l4);
            njSetTextureNum(p->w128);
            f_8C0932D8(p->v, 4, p->l124, 0);
            break;
        case 1:
            for (j = 0; j < 4; j++) {
                pt[j].x = p->v[j].x;
                pt[j].y = p->v[j].y;
                pt[j].z = p->v[j].z;
                pt[j].col = p->v[j].l20;
            }
            f_8C0937F8(pt, 4, p->l124);
            break;
        case 2:
            f_8C092FE0(p);
            break;
        case 3:
            f_8C093054(p);
            break;
        }
    }
    if (g_8C27D388 & 2) {
        njFadeDisable();
    }
}

/* a round one */
void f_8C092FE0(TEXUSER *p)
{
    float x;
    float y;

    x = p->v[0].x - (float)g_8C27CAB8;
    y = p->v[0].y - (float)g_8C27CAB4;
    f_8C0E1D52(p->v[0].l20, 1.0f, x, y, p->v[0].z, njAbs(p->v[0].x - p->v[2].x) / 2.0f, 56);
}

/* one made of tiles: the same four corners, moved along */
void f_8C093054(TEXUSER *p)
{
    long unused;
    CORNER v[4];
    long unused2;
    long col;
    long row;
    long w;
    long h;
    long tex;
    float z;

    z = 0.0f;
    tex = p->w128;
    v[0].x = p->v[0].x;
    v[0].y = p->v[0].y;
    v[0].z = p->v[0].z;
    v[1].x = p->v[1].x;
    v[1].y = p->v[1].y;
    v[1].z = p->v[1].z;
    v[2].x = p->v[2].x;
    v[2].y = p->v[2].y;
    v[2].z = p->v[2].z;
    v[3].x = p->v[3].x;
    v[3].y = p->v[3].y;
    v[3].z = p->v[3].z;
    w = p->w146;
    h = p->w148;
    for (row = 0; row < p->b142; row++) {
        for (col = 0; col < p->b141; col++) {
            njSetTextureNum(tex);
            p->v[0].x = v[0].x + (float)(w * col);
            p->v[0].y = v[0].y + (float)(h * row);
            p->v[0].z = v[0].z + z;
            p->v[1].x = v[1].x + (float)(w * col);
            p->v[1].y = v[1].y + (float)(h * row);
            p->v[1].z = v[1].z + z;
            p->v[2].x = v[2].x + (float)(w * col);
            p->v[2].y = v[2].y + (float)(h * row);
            p->v[2].z = v[2].z + z;
            p->v[3].x = v[3].x + (float)(w * col);
            p->v[3].y = v[3].y + (float)(h * row);
            p->v[3].z = v[3].z + z;
            f_8C0932D8(p->v, 4, p->l124, 0);
            z += 9.99999975e-05f;
            tex++;
        }
    }
    return;
}

/* a textured shape, from the stage's coordinates to the screen's */
void f_8C0932D8(CORNER *v, long n, long a, long b)
{
    long i;
    CORNER buf[4];
    CORNER *q;

    q = buf;
    if (g_8C12B080) {
        for (i = 0; i < n; i++) {
            q->x = v->x - (float)g_8C27CAB8;
            q->y = -v->y + (float)g_8C27CAB4 + 480.0f;
            q->z = v->z;
            q->u = v->u;
            q->v = v->v;
            q->l20 = v->l20;
            q->l24 = v->l24;
            v++;
            q++;
        }
        njDrawTexture3DHEx(buf, n, a);
    } else {
        for (i = 0; i < n; i++) {
            q->x = v->x - (float)g_8C27CAB8;
            q->y = v->y - (float)g_8C27CAB4;
            q->z = v->z;
            q->u = v->u;
            q->v = v->v;
            q->l20 = v->l20;
            q->l24 = v->l24;
            v++;
            q++;
        }
        njDrawTextureHEx(buf, n, a);
    }
    return;
}

/* loose lines */
void f_8C0934AE(float w, unsigned long col, long a, float *pts, float z, long n)
{
    NJS_POINT3 p3[16];
    NJS_POINT2 p2[16];
    NJS_POINT2 *p;
    long i;

    njDrawLineExStart(w, col, a);
    if (g_8C12B080) {
        p = (NJS_POINT2 *)pts;
        for (i = 0; i < n; i++) {
            p3[i].x = p->x - (float)g_8C27CAB8;
            p3[i].y = -p->y + (float)g_8C27CAB4 + 480.0f;
            p3[i].z = z;
            p++;
        }
        njDrawLine3DExSetList(p3, n);
    } else {
        p = (NJS_POINT2 *)pts;
        for (i = 0; i < n; i++) {
            p2[i].x = p->x - (float)g_8C27CAB8;
            p2[i].y = p->y - (float)g_8C27CAB4;
            p++;
        }
        njDrawLine2DExSetList(p2, z, n);
    }
    njDrawLineExEnd();
}

/* a line through all of them */
void f_8C093654(float w, unsigned long col, long a, float *pts, float z, long n)
{
    NJS_POINT3 p3[16];
    NJS_POINT2 p2[16];
    NJS_POINT2 *p;
    long i;

    njDrawLineExStart(w, col, a);
    if (g_8C12B080) {
        p = (NJS_POINT2 *)pts;
        for (i = 0; i < n; i++) {
            p3[i].x = p->x - (float)g_8C27CAB8;
            p3[i].y = -p->y + (float)g_8C27CAB4 + 480.0f;
            p3[i].z = z;
            p++;
        }
        njDrawLine3DExSetStrip(p3, n);
    } else {
        p = (NJS_POINT2 *)pts;
        for (i = 0; i < n; i++) {
            p2[i].x = p->x - (float)g_8C27CAB8;
            p2[i].y = p->y - (float)g_8C27CAB4;
            p++;
        }
        njDrawLine2DExSetStrip(p2, z, n);
    }
    njDrawLineExEnd();
}

/* a flat shape */
void f_8C0937F8(PVTX *v, long n, long a)
{
    PVTX *p;
    PVTX buf[56];
    long i;

    if (g_8C12B080) {
        p = v;
        for (i = 0; i < n; i++) {
            buf[i].x = p->x - (float)g_8C27CAB8;
            buf[i].y = -p->y + (float)g_8C27CAB4 + 480.0f;
            buf[i].z = p->z;
            buf[i].col = p->col;
            p++;
        }
        njDrawPolygon3DEx(buf, n, a);
    } else {
        p = v;
        for (i = 0; i < n; i++) {
            buf[i].x = p->x - (float)g_8C27CAB8;
            buf[i].y = p->y - (float)g_8C27CAB4;
            buf[i].z = p->z;
            buf[i].col = p->col;
            p++;
        }
        njDrawPolygon((NJS_POLYGON_VTX *)buf, n, a);
    }
}

long f_8C0939B0(SPRSRC *x, NJS_TEXLIST *tl, unsigned char **src)
{
    f_8C092C28(x);
    x->l4 = tl;
    x->l0 = src;
    return 0;
}

/* one colour for its four corners */
void f_8C0939DE(SPRSRC *x, unsigned long col, unsigned long ocol)
{
    long i;

    for (i = 0; i < 4; i++) {
        x->col[i] = col;
        x->ocol[i] = ocol;
    }
}

unsigned char **f_8C0BCA62(short n);
extern NJS_TEXLIST g_8C12AFEC;
extern NJS_TEXLIST g_8C12F154;

#define SRC_CASES_A \
    case 0x100: case 0x200: case 0x400: case 0x800: case 0x1000: case 0x2000: case 0x8000: \
    case 0x200000: case 0x400000: case 0x800000: case 0x1000000: case 0x80000: case 0x100000
#define SRC_CASES_B \
    case 0x10000: case 0x20000: case 0x40000

/* set up a sprite's source for one kind of thing */
long f_8C093A22(unsigned long kind, short n, SPRSRC *x)
{
    long i;
    unsigned long k;
    unsigned char **r;

    k = kind & 0xFFFFFF00;
    switch (k) {
    SRC_CASES_A:
        r = f_8C0BCA62(n);
        x->l0 = r;
        break;
    SRC_CASES_B:
        x->l0 = 0;
        break;
    case 0x4000:
        x->l0 = 0;
        break;
    default:
        break;
    }
    switch (k) {
    SRC_CASES_A:
        x->l4 = &g_8C12AFEC;
        break;
    SRC_CASES_B:
        x->l4 = &g_8C12F154;
        break;
    case 0x4000:
        x->l4 = 0;
        break;
    default:
        break;
    }
    switch (k) {
    case 0x100: case 0x200:
        x->l8 = 0x2000;
        break;
    case 0x400: case 0x800: case 0x200000: case 0x400000:
        x->l8 = 0x2000;
        break;
    case 0x1000: case 0x2000: case 0x800000: case 0x1000000:
        x->l8 = 0x2000;
        break;
    case 0x4000:
        x->l8 = 0x2000;
        break;
    case 0x8000: case 0x10000: case 0x20000: case 0x40000:
        x->l8 = 0x2000;
        break;
    case 0x80000:
        x->l8 = 0x2000;
        break;
    case 0x100000:
        x->l8 = 0x2000;
        break;
    default:
        f_8C0950EE();
        break;
    }
    x->l12 = 1;
    for (i = 0; i < 4; i++) {
        x->col[i] = 0xFFFFFF;
    }
    x->l16 = 0;
    x->w56 = 0;
    x->w58 = 0;
    x->b60 = 0;
    switch (k) {
    SRC_CASES_A:
        x->b61 = 1;
        break;
    SRC_CASES_B:
        x->b61 = 0;
        break;
    case 0x4000:
        x->b61 = 0;
        break;
    default:
        break;
    }
    x->l20 = 0xA5A5F00F;
    return 0;
}

/* the same from another source, checking that it is one of that kind */
long f_8C093E18(unsigned long kind, short n, SPRSRC *x, SPRSRC *src)
{
    long i;
    unsigned long k;
    unsigned char **r;

    k = kind & 0xFFFFFF00;
    x->l0 = src->l0;
    x->l4 = src->l4;
    switch (k) {
    case 0x100: case 0x200:
        x->l8 = 0x2000;
        break;
    case 0x400: case 0x800: case 0x200000: case 0x400000:
        x->l8 = 0x2000;
        break;
    case 0x1000: case 0x2000: case 0x800000: case 0x1000000:
        x->l8 = 0x2000;
        break;
    case 0x4000:
        x->l8 = 0x2000;
        break;
    case 0x8000: case 0x10000: case 0x20000: case 0x40000:
        x->l8 = 0x2000;
        break;
    case 0x80000:
        x->l8 = 0x2000;
        break;
    case 0x100000:
        x->l8 = 0x2000;
        break;
    default:
        f_8C0950EE();
        break;
    }
    x->l12 = src->l12;
    for (i = 0; i < 4; i++) {
        x->col[i] = src->col[i];
        x->ocol[i] = src->ocol[i];
    }
    x->l16 = src->l16;
    x->w56 = src->w56;
    x->w58 = src->w58;
    x->b60 = src->b60;
    x->b61 = src->b61;
    switch (k) {
    SRC_CASES_A:
        if (x->l4 != &g_8C12AFEC) {
            f_8C0950EE();
        }
        break;
    SRC_CASES_B:
        if (x->l4 != &g_8C12F154) {
            f_8C0950EE();
        }
        break;
    case 0x4000:
        break;
    default:
        f_8C0950EE();
        break;
    }
    switch (k) {
    SRC_CASES_A:
        r = f_8C0BCA62(n);
        if (x->l0 != r) {
            f_8C0950EE();
        }
        break;
    SRC_CASES_B:
        if (x->l0 != 0) {
            f_8C0950EE();
        }
        break;
    case 0x4000:
        break;
    default:
        f_8C0950EE();
        break;
    }
    x->l20 = 0xA5A5F00F;
    return 0;
}

/* a piece of a picture: where it is, what part of its texture it shows, and how it is turned */
typedef struct {
    unsigned short tex;         /* 0 */
    short x;                    /* 2 */
    short y;                    /* 4 */
    float z;                    /* 8 */
    unsigned short u;           /* 12: where it starts in the texture */
    unsigned short v;
    unsigned short w;           /* 16: its size */
    unsigned short h;
    unsigned char flip;         /* 20 */
    float sx;                   /* 24: its scale */
    float sy;
    unsigned short tw;          /* 32: the texture's size */
    unsigned short th;
    unsigned long col[4];       /* 36 */
    unsigned long ocol[4];      /* 52 */
    NJS_POINT3 centre;          /* 68: what it turns around */
    long ax;                    /* 80: how it is turned */
    long ay;
    long az;
    long filter;                /* 92 */
} PIECE;
void f_8C0D130C(NJS_POINT3 *c, NJS_POINT3 *p, long *ang, NJS_POINT3 *out);

/* draw the pieces of a picture */
void f_8C0941BC(PIECE *a, unsigned long n, short ox, short oy, float z)
{
    CORNER v[4];
    unsigned long i;
    long j;
    long x;
    long y;
    long w;
    long h;
    float fu;
    float fv;
    float u1;
    float v1;
    float u0;
    float v0;
    float tw;
    float th;
    unsigned char flip;
    NJS_POINT3 unused;
    NJS_POINT3 c;
    NJS_POINT3 p;
    long ang[3];
    NJS_POINT3 out;

    for (i = 0; i < n; i++) {
        switch (a[i].filter) {
        case 0:
            njTextureFilterMode(0);
            break;
        case 0x2000:
            njTextureFilterMode(0x2000);
            break;
        case 0x4000:
            njTextureFilterMode(0x4000);
            break;
        case 0x6000:
            njTextureFilterMode(0x6000);
            break;
        }
        v[0].z = z + a[i].z;
        v[1].z = z + a[i].z;
        v[2].z = z + a[i].z;
        v[3].z = z + a[i].z;
        njSetTextureNum(a[i].tex);
        x = ox + a[i].x;
        y = oy + a[i].y;
        w = a[i].w;
        h = a[i].h;
        fu = (float)a[i].u;
        fv = (float)a[i].v;
        v[0].l20 = a[i].col[0];
        v[1].l20 = a[i].col[1];
        v[2].l20 = a[i].col[2];
        v[3].l20 = a[i].col[3];
        v[0].l24 = a[i].ocol[0];
        v[1].l24 = a[i].ocol[1];
        v[2].l24 = a[i].ocol[2];
        v[3].l24 = a[i].ocol[3];
        v[0].x = (float)x;
        v[0].y = (float)y;
        v[1].x = (float)x;
        v[1].y = (float)y + (float)h * a[i].sy;
        v[2].x = (float)x + (float)w * a[i].sx;
        v[2].y = (float)y;
        v[3].x = (float)x + (float)w * a[i].sx;
        v[3].y = (float)y + (float)h * a[i].sy;
        tw = (float)a[i].tw;
        th = (float)a[i].th;
        u0 = fu / tw;
        u1 = (float)w / tw + u0;
        v0 = fv / th;
        v1 = (float)h / th + v0;
        flip = a[i].flip;
        if (flip & 1) {
            v[0].u = u1;
            v[1].u = u1;
            v[2].u = u0;
            v[3].u = u0;
            v[0].v = v0;
            v[1].v = v1;
            v[2].v = v0;
            v[3].v = v1;
        } else {
            v[0].u = u0;
            v[1].u = u0;
            v[2].u = u1;
            v[3].u = u1;
            v[0].v = v0;
            v[1].v = v1;
            v[2].v = v0;
            v[3].v = v1;
        }
        c.x = a[i].centre.x + (float)x;
        c.y = a[i].centre.y + (float)y;
        c.z = a[i].centre.z + 0.0f;
        for (j = 0; j < 4; j++) {
            p.x = v[j].x;
            p.y = v[j].y;
            p.z = v[j].z;
            ang[0] = a[i].ax;
            ang[1] = a[i].ay;
            ang[2] = a[i].az;
            f_8C0D130C(&c, &p, ang, &out);
            v[j].x = out.x;
            v[j].y = out.y;
        }
        njDrawTextureHEx(v, 4, 1);
    }
}
