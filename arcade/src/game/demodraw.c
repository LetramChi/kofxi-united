/* demodraw.c - drawing a demo's objects: a picture, a box, a circle, and the whole screen
 * @base 8C0E07A0 */
#include "kofxi.h"

typedef struct {
    float x;
    float y;
    float z;
} NJS_POINT3;

/* a textured vertex (Ninja's NJS_TEXTURE_VTX) */
typedef struct {
    float x;
    float y;
    float z;
    float u;
    float v;
    unsigned long col;
} VTX;

typedef struct {
    short w0;                   /* 0: how far the first colour goes, for the second's */
    short w2;
} RATIO;

/* a box's colours */
typedef struct {
    char b0;                    /* 0: it has two */
    char unk1[3];
    long l4;                    /* 4: which way they go, in degrees */
    unsigned char b8;           /* 8: the first */
    unsigned char b9;
    unsigned char b10;
    unsigned char b11;          /* 11: the second */
    unsigned char b12;
    unsigned char b13;
} GRAD;

/* an object of the demo (demoplay.c), as far as drawing it goes */
typedef struct {
    char unk0[25];
    unsigned char b25;          /* 25: its slot, and how near it is */
    char unk26[2];
    unsigned long l28;          /* 28: its picture, from bit 12 */
    char unk32[4];
    float f36;                  /* 36: x */
    float f40;                  /* 40: y */
    float f44;                  /* 44: z */
    RATIO r48;                  /* 48 */
    char unk52[8];
    short w60;                  /* 60: its height */
    short w62;                  /* 62: and width */
    short w64;                  /* 64: its centre */
    short w66;
    char b68;                   /* 68: mirrored */
    char b69;                   /* 69: upside down */
    unsigned short w70;         /* 70: its scale, of 256 */
    unsigned short w72;
    char unk74[2];
    VTX v[4];                   /* 76 */
    unsigned char b172;         /* 172: alpha */
    char unk173[3];
    long l176;                  /* 176: its angle */
    char unk180[12];
    GRAD box;                   /* 192 */
    unsigned char b208[3];      /* 208: a circle's colour */
} DOBJ;

/* a picture's head */
typedef struct {
    char unk0[16];
    short w16;                  /* 16: a tile's width */
    short w18;                  /* 18: and height */
    unsigned char b20;          /* 20: tiles across */
    unsigned char b21;          /* 21: tiles down */
    char unk22[10];
    char tab[4];                /* 32: a byte per eight tiles: they are see-through */
} DPIC;

typedef struct {
    void *textures;
    unsigned long nbTexture;
} NJS_TEXLIST;

/* a picture's textures */
typedef struct {
    NJS_TEXLIST tl;
    unsigned long l8;
} DTEX;

typedef struct {
    char b0;                    /* 0: in use */
    unsigned char b1;           /* 1: its alpha */
} DSLOT;

extern unsigned char g_demo_picture_flags[];     /* each picture's flags: 32 ready, 128 wanted */
extern DTEX g_demo_pictures[];
extern DSLOT g_demo_slots[];
extern unsigned char g_demo_fade_slot;       /* the slot of the screen's fade */

DPIC *demo_picture_data(unsigned short i);
void point_turn(NJS_POINT3 *base, NJS_POINT3 *p, long *ang, NJS_POINT3 *out);
long njSetTexture(NJS_TEXLIST *tl);
void njSetTextureNum(unsigned long n);
void njDrawTextureEx(VTX *p, long n, long trans);
void njDrawPolygon2DExStart(long trans);
void njDrawPolygon2DExSetData(NJS_POLYGON_VTX *p, long n);
void njDrawPolygon2DExEnd(void);
void njPushMatrixEx(void);
void njPopMatrixEx(void);
void njTranslate(float *m, float x, float y, float z);
float cos(float x);
float sin(float x);             /* the library's sin */

void draw_disc(unsigned long col, float s, float x, float y, float z, float r, short n);

/* a picture; 0 until it has been loaded */
long demo_draw_picture(DOBJ *w)
{
    float u0 = 0.0f;
    float v0 = 0.0f;
    float u1 = 1.0f;
    float v1 = 1.0f;
    float z;
    long idx;
    unsigned long col = 0xFFFFFF;
    long k = 0;
    long nx;
    long ny;
    long i;
    long j;
    long n;
    unsigned char c;
    long x;
    long y;
    long xx;
    long y2;
    long tw;
    long th;
    long rot = 0;
    long ox;
    long oy;
    DPIC *pic = 0;
    long ang[3];
    NJS_POINT3 base;
    NJS_POINT3 p[4];
    NJS_POINT3 *out[4];
    VTX v[4];
    NJS_TEXLIST *tl;

    idx = (w->l28 >> 12) - 1;
    g_demo_picture_flags[idx] |= 128;
    if (!(g_demo_picture_flags[idx] & 32)) {
        return 0;
    }
    if (w->b25 < g_demo_fade_slot) {
        if (g_demo_slots[g_demo_fade_slot].b0) {
            c = 255 - g_demo_slots[g_demo_fade_slot].b1;
            col = (c << 16) | (c << 8) | c;
        }
    }
    pic = demo_picture_data(idx);
    if (!pic) {
        return 1;
    }
    ox = (w->w64 * w->w70) >> 8;
    tw = (pic->w16 * w->w70) >> 8;
    x = (long)w->f36 - ox;
    oy = (w->w66 * w->w72) >> 8;
    th = (pic->w18 * w->w72) >> 8;
    y = (long)w->f40 - oy;
    if (x > 640 || x + w->w62 < 0) {
        return 1;
    }
    if (y > 480 || y + w->w60 < 0) {
        return 1;
    }
    if (w->b172 == 0) {
        return 1;
    }
    if (w->w70 == 0 || w->w72 == 0) {
        return 1;
    }
    ny = pic->b21;
    nx = pic->b20;
    tl = &g_demo_pictures[idx].tl;
    col |= w->b172 << 24;
    w->v[0].col = col;
    w->v[1].col = col;
    w->v[2].col = col;
    w->v[3].col = col;
    w->v[0].u = u0;
    w->v[1].u = u0;
    w->v[2].u = u1;
    w->v[3].u = u1;
    w->v[0].v = v0;
    w->v[1].v = v1;
    w->v[2].v = v0;
    w->v[3].v = v1;
    z = (w->b25 + 200) * 0.01f;
    w->f44 = z;
    w->v[0].z = z;
    w->v[1].z = z;
    w->v[2].z = z;
    w->v[3].z = z;
    ang[0] = 0;
    ang[1] = 0;
    ang[2] = w->l176;
    if (w->b68) {
        x += w->w62;
        tw = -tw;
    }
    if (w->b69) {
        y += w->w60;
        th = -th;
    }
    base.x = w->f36;
    base.y = w->f40;
    base.z = w->f44;
    v[0] = w->v[0];
    v[1] = w->v[1];
    v[2] = w->v[2];
    v[3] = w->v[3];
    rot = w->l176 != 0;
    njSetTexture(tl);
    for (j = 0; j < ny; j++) {
        y2 = y + th;
        if (!rot) {
            if (th > 0) {
                if (y2 < 0 || y > 480) {
                    k += nx;
                    y += th;
                    continue;
                }
            } else {
                if (y < 0 || y2 > 480) {
                    k += nx;
                    y += th;
                    continue;
                }
            }
        }
        xx = x;
        for (i = 0; i < nx; i++) {
            v[0].x = xx;
            v[0].y = y;
            v[1].x = v[0].x;
            v[1].y = y2;
            v[2].x = v[0].x + tw;
            v[2].y = y;
            v[3].x = v[2].x;
            v[3].y = y2;
            xx += tw;
            if (rot) {
                for (n = 0; n < 4; n++) {
                    p[n] = *(NJS_POINT3 *)&v[n];
                    out[n] = (NJS_POINT3 *)&v[n];
                    point_turn(&base, &p[n], ang, out[n]);
                }
            } else {
                if (tw > 0) {
                    if (v[2].x < 0.0f || v[0].x > 640.0f) {
                        k++;
                        continue;
                    }
                } else {
                    if (v[0].x < 0.0f || v[2].x > 640.0f) {
                        k++;
                        continue;
                    }
                }
            }
            njSetTextureNum(k);
            njDrawTextureEx(v, 4, pic->tab[k >> 3] || w->b172 < 255);
            k++;
        }
        y += th;
    }
    return 1;
}

/* a box, of one colour or going from one to another */
void demo_draw_box(DOBJ *w)
{
    NJS_POLYGON_VTX vtx[4];
    GRAD *g;
    RATIO *q;
    long ang[3];
    NJS_POINT3 base;
    NJS_POINT3 p[4];
    NJS_POINT3 *out[4];
    float z;
    float t;
    float s;
    long rot = 0;
    long dir = 0;
    unsigned short r1;
    unsigned short g1;
    unsigned short b1;
    unsigned short r2;
    unsigned short g2;
    unsigned short b2;
    long i;
    long ox;
    long oy;
    long x;
    long y;
    long y2;
    long x2;
    unsigned long col;
    unsigned long col2;
    unsigned long alpha;
    float f = 1.0f;

    if (g_demo_slots[w->b25].b0 == 1 && w->b25 == g_demo_fade_slot && w->b172 != 255) {
        return;
    }
    g = &w->box;
    q = &w->r48;
    z = (w->b25 + 200) * 0.01f;
    w->f44 = z;
    vtx[0].z = z;
    vtx[1].z = z;
    vtx[2].z = z;
    vtx[3].z = z;
    ox = (w->w64 * w->w70) >> 8;
    oy = (w->w66 * w->w72) >> 8;
    x = (long)w->f36 - ox;
    y = (long)w->f40 - oy;
    x2 = x + w->w62;
    y2 = y + w->w60;
    if (x2 < 0 || x > 640) {
        return;
    }
    if (y2 < 0 || y > 480) {
        return;
    }
    if (w->b172 == 0) {
        return;
    }
    rot = w->l176;
    dir = g->l4;
    t = q->w0 / (q->w0 + q->w2);
    s = 1.0f - t;
    alpha = w->b172 << 24;
    col = alpha | (g->b8 << 16) | (g->b9 << 8) | g->b10;
    if (w->b25 < g_demo_fade_slot) {
        if (g_demo_slots[g_demo_fade_slot].b0 == 1) {
            f = (255 - g_demo_slots[g_demo_fade_slot].b1) / 255.0f;
            col = alpha | ((unsigned long)(g->b8 * f) << 16) | ((unsigned long)(g->b9 * f) << 8) | (unsigned long)(g->b10 * f);
        }
    }
    vtx[0].col = col;
    vtx[1].col = col;
    vtx[2].col = col;
    vtx[3].col = col;
    if (g->b0) {
        col2 = alpha | (g->b11 << 16) | (g->b12 << 8) | g->b13;
        if (w->b25 < g_demo_fade_slot) {
            if (g_demo_slots[g_demo_fade_slot].b0 == 1) {
                col2 = alpha | ((unsigned long)(g->b11 * f) << 16) | ((unsigned long)(g->b12 * f) << 8) | (unsigned long)(g->b13 * f);
            }
        }
        switch (dir) {
        case 0:
            vtx[2].col = col2;
            vtx[3].col = col2;
            break;
        case 45:
            r1 = g->b8 * t + g->b11 * s;
            r1 &= 255;
            g1 = g->b9 * t + g->b9 * s;
            g1 &= 255;
            b1 = g->b13 * t + g->b13 * s;
            b1 &= 255;
            r2 = g->b8 * s + g->b11 * t;
            r2 &= 255;
            g2 = g->b9 * s + g->b9 * t;
            g2 &= 255;
            b2 = g->b13 * s + g->b13 * t;
            b2 &= 255;
            vtx[1].col = (r1 << 16) | (g1 << 8) | b1 | alpha;
            vtx[2].col = (r2 << 16) | (g2 << 8) | b2 | alpha;
            break;
        case 90:
            vtx[1].col = col2;
            vtx[3].col = col2;
            break;
        case 135:
            r1 = g->b8 * t + g->b11 * s;
            r1 &= 255;
            g1 = g->b9 * t + g->b9 * s;
            g1 &= 255;
            b1 = g->b13 * t + g->b13 * s;
            b1 &= 255;
            r2 = g->b8 * s + g->b11 * t;
            r2 &= 255;
            g2 = g->b9 * s + g->b9 * t;
            g2 &= 255;
            b2 = g->b13 * s + g->b13 * t;
            b2 &= 255;
            vtx[0].col = (r2 << 16) | (g2 << 8) | b2 | alpha;
            vtx[1].col = col2;
            vtx[3].col = (r1 << 16) | (g1 << 8) | b1 | alpha;
            break;
        case 180:
            vtx[0].col = col2;
            vtx[1].col = col2;
            break;
        case 225:
            r1 = g->b8 * t + g->b11 * s;
            r1 &= 255;
            g1 = g->b9 * t + g->b9 * s;
            g1 &= 255;
            b1 = g->b13 * t + g->b13 * s;
            b1 &= 255;
            r2 = g->b8 * s + g->b11 * t;
            r2 &= 255;
            g2 = g->b9 * s + g->b9 * t;
            g2 &= 255;
            b2 = g->b13 * s + g->b13 * t;
            b2 &= 255;
            vtx[0].col = col2;
            vtx[1].col = (r2 << 16) | (g2 << 8) | b2 | alpha;
            vtx[2].col = (r1 << 16) | (g1 << 8) | b1 | alpha;
            break;
        case 270:
            vtx[0].col = col2;
            vtx[2].col = col2;
            break;
        case 315:
            r1 = g->b8 * t + g->b11 * s;
            r1 &= 255;
            g1 = g->b9 * t + g->b9 * s;
            g1 &= 255;
            b1 = g->b13 * t + g->b13 * s;
            b1 &= 255;
            r2 = g->b8 * s + g->b11 * t;
            r2 &= 255;
            g2 = g->b9 * s + g->b9 * t;
            g2 &= 255;
            b2 = g->b13 * s + g->b13 * t;
            b2 &= 255;
            vtx[0].col = (r1 << 16) | (g1 << 8) | b1 | alpha;
            vtx[2].col = col2;
            vtx[3].col = (r2 << 16) | (g2 << 8) | b2 | alpha;
            break;
        }
    }
    ang[0] = 0;
    ang[1] = 0;
    ang[2] = rot;
    if (w->b68) {
        x2 = x;
        x += w->w62;
    }
    if (w->b69) {
        y2 = y;
        y += w->w60;
    }
    vtx[0].x = x;
    vtx[0].y = y;
    vtx[1].x = x;
    vtx[1].y = y2;
    vtx[2].x = x2;
    vtx[2].y = y;
    vtx[3].x = x2;
    vtx[3].y = y2;
    if (rot) {
        base.x = w->f36;
        base.y = w->f40;
        base.z = w->f44;
        for (i = 0; i < 4; i++) {
            p[i].x = vtx[i].x;
            p[i].y = vtx[i].y;
            p[i].z = z;
            out[i] = (NJS_POINT3 *)&vtx[i];
            point_turn(&base, &p[i], ang, out[i]);
        }
    }
    njDrawPolygon(vtx, 4, w->b172 != 255);
}

/* a circle */
void demo_draw_circle(DOBJ *w)
{
    unsigned short r;
    unsigned long col;
    float z;

    z = (w->b25 + 200) * 0.01f;
    r = w->r48.w2 >> 1;
    r = (r * w->w70) >> 8;
    col = 0xFF000000;
    col |= (w->b208[0] & 255) << 16;
    col |= (w->b208[1] & 255) << 8;
    col |= (w->b208[2] & 255);
    draw_disc(col, 1.0f, w->f36, w->f40, z, r, 56);
}

/* a circle of n sides, its alpha times s, in fans of three */
void draw_disc(unsigned long col, float s, float x, float y, float z, float r, short n)
{
    float pi = 3.14159275f;
    float step;
    float a;
    short rest;
    short cnt;
    short i;
    short k;
    unsigned char alpha;
    unsigned long c;
    NJS_POLYGON_VTX v[5];

    rest = n % 3;
    cnt = n / 3.0f;
    step = pi * 2.0f / n;
    alpha = col >> 24;
    alpha = alpha * s;
    k = 0;
    njPushMatrixEx();
    njTranslate(0, 0.0f, 0.0f, 0.0f);
    c = (alpha << 24) | (col & 0xFFFFFF);
    njDrawPolygon2DExStart(0);
    for (i = 0; i < cnt; i++) {
        a = k * step;
        v[0].x = x + cos(a) * r;
        v[0].y = y + sin(a) * r;
        v[0].z = z;
        v[0].col = c;
        k++;
        a = k * step;
        v[1].x = x + cos(a) * r;
        v[1].y = y + sin(a) * r;
        v[1].z = z;
        v[1].col = c;
        k++;
        v[2].x = x;
        v[2].y = y;
        v[2].z = z;
        v[2].col = c;
        a = k * step;
        v[3].x = x + cos(a) * r;
        v[3].y = y + sin(a) * r;
        v[3].z = z;
        v[3].col = c;
        k++;
        a = k * step;
        v[4].x = x + cos(a) * r;
        v[4].y = y + sin(a) * r;
        v[4].z = z;
        v[4].col = c;
        njDrawPolygon2DExSetData(v, 5);
    }
    if (rest == 1) {
        a = k * step;
        v[0].x = x + cos(a) * r;
        v[0].y = y + sin(a) * r;
        v[0].z = z;
        v[0].col = c;
        k++;
        a = k * step;
        v[1].x = x + cos(a) * r;
        v[1].y = y + sin(a) * r;
        v[1].z = z;
        v[1].col = c;
        k++;
        v[2].x = x;
        v[2].y = y;
        v[2].z = z;
        v[2].col = c;
        njDrawPolygon2DExSetData(v, 3);
    } else if (rest == 2) {
        a = k * step;
        v[0].x = x + cos(a) * r;
        v[0].y = y + sin(a) * r;
        v[0].z = z;
        v[0].col = c;
        k++;
        a = k * step;
        v[1].x = x + cos(a) * r;
        v[1].y = y + sin(a) * r;
        v[1].z = z;
        v[1].col = c;
        k++;
        v[2].x = x;
        v[2].y = y;
        v[2].z = z;
        v[2].col = c;
        a = k * step;
        v[3].x = x + cos(a) * r;
        v[3].y = y + sin(a) * r;
        v[3].z = z;
        v[3].col = c;
        k++;
        njDrawPolygon2DExSetData(v, 4);
    }
    njDrawPolygon2DExEnd();
    njPopMatrixEx();
}

/* the whole screen in a colour */
void draw_full_screen(unsigned long col)
{
    NJS_POLYGON_VTX v[4];

    v[0].col = col;
    v[1].col = col;
    v[2].col = col;
    v[3].col = col;
    v[0].x = 0.0f;
    v[0].y = 0.0f;
    v[0].z = 16.0f;
    v[1].x = 0.0f;
    v[1].y = 480.0f;
    v[1].z = 16.0f;
    v[2].x = 640.0f;
    v[2].y = 0.0f;
    v[2].z = 16.0f;
    v[3].x = 640.0f;
    v[3].y = 480.0f;
    v[3].z = 16.0f;
    njDrawPolygon2DExStart(1);
    njDrawPolygon2DExSetData(v, 4);
    njDrawPolygon2DExEnd();
}

/* in white, so much of it */
void screen_fade_white(long alpha)
{
    if (alpha > 255) {
        alpha = 255;
    }
    draw_full_screen((alpha << 24) | 0xFFFFFF);
}

/* and in black */
void screen_fade_black(long alpha)
{
    if (alpha > 255) {
        alpha = 255;
    }
    draw_full_screen(alpha << 24);
}
