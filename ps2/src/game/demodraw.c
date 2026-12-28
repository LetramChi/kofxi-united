/* demodraw.c - drawing a demo's objects: a picture, a box, a circle, and the whole screen
 * From kofxi-atomiswave's src/game/demodraw.c, the same game on another board. */
#include "game/kofxi.h"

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
    unsigned int col;
} VTX;

typedef struct {
    short w0;                   /* 0: how far the first colour goes, for the second's */
    short w2;
} RATIO;

/* a box's colours */
typedef struct {
    unsigned char b0;           /* 0: it has two */
    char unk1[3];
    int l4;                    /* 4: which way they go, in degrees */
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
    unsigned int l28;          /* 28: its picture, from bit 12 */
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
    unsigned char b68;                   /* 68: mirrored */
    unsigned char b69;                   /* 69: upside down */
    unsigned short w70;         /* 70: its scale, of 256 */
    unsigned short w72;
    char unk74[2];
    VTX v[4];                   /* 76 */
    unsigned char b172;         /* 172: alpha */
    char unk173[3];
    int l176;                  /* 176: its angle */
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
    unsigned int nbTexture;
} NJS_TEXLIST;

/* a picture's textures */
typedef struct {
    NJS_TEXLIST tl;
    unsigned int l8;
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
void point_turn(NJS_POINT3 *base, NJS_POINT3 *p, int *ang, NJS_POINT3 *out);
int njSetTexture(NJS_TEXLIST *tl);
void njSetTextureNum(unsigned int n);
void njDrawTextureEx(VTX *p, int n, int trans);
void njDrawPolygon2DExStart(int trans);
void njDrawPolygon2DExSetData(NJS_POLYGON_VTX *p, int n);
void njDrawPolygon2DExEnd(void);
void njPushMatrixEx(void);
void njPopMatrixEx(void);
void njTranslate(float *m, float x, float y, float z);
float cos(float x);
float sin(float x);             /* the library's sin */

void circle_add(unsigned int col, float s, float x, float y, float z, float r, short n);

/* a picture; 0 until it has been loaded */
extern void textured_sprite_add(DPIC *pic, unsigned int col, int x, int y, int flip, short w, short h, unsigned short sx, unsigned short sy, int ang, unsigned int cx, unsigned int cy, float z);
int demo_picture_fade_draw(DOBJ *w)
{
    unsigned int col = 0xFFFFFF;
    int x;
    float cy;
    DPIC *pic;
    float cx;
    float z;
    int y;
    unsigned char c;
    int sx;
    int sy;
    int hh;
    int flip;
    int ww;
    int idx;

    idx = (w->l28 >> 12) - 1;
    g_demo_picture_flags[idx] |= 128;
    if (!(g_demo_picture_flags[idx] & 32)) {
        return 0;
    }
    if (w->b25 < g_demo_fade_slot) {
        if (g_demo_slots[g_demo_fade_slot].b0) {
            c = 255 - g_demo_slots[g_demo_fade_slot].b1;
            col = c | (c << 16 | c << 8);
        }
    }
    pic = demo_picture_data(idx);
    if (!pic) {
        return 1;
    }
    cx = w->f36;
    cy = w->f40;
    sx = w->w70;
    sy = w->w72;
    x = (int)cx - ((w->w64 * sx) >> 8);
    y = (int)cy - ((w->w66 * sy) >> 8);
    if (x > 640 || x + (ww = w->w62) < 0) {
        return 1;
    }
    if (y > 480 || y + (hh = w->w60) < 0) {
        return 1;
    }
    if (w->b172 == 0) {
        return 1;
    }
    if (sx == 0 || sy == 0) {
        return 1;
    }
    flip = 0;
    col |= w->b172 << 24;
    z = 0.01 * (w->b25 + 200);
    if (*(unsigned char *)&w->b68) {
        flip |= 1;
    }
    if (*(unsigned char *)&w->b69) {
        flip |= 2;
    }
    textured_sprite_add(pic, col, x, y, flip, ww, hh, sx, sy, w->l176, (unsigned int)cx, (unsigned int)cy, z);
    return 1;
}

/* a box, of one colour or going from one to another */
void njDrawPolygon2DExSetData_as2(void *v, int n);
/* a box, of one colour or going from one to another */
void demo_draw_box(DOBJ *w)
{
    NJS_POLYGON_VTX vtx[4];
    GRAD *g;
    RATIO *q;
    int ang[3];
    NJS_POINT3 base;
    NJS_POINT3 p[4];
    NJS_POINT3 *out[4];
    float z;
    float t;
    float s;
    int rot = 0;
    int dir = 0;
    unsigned short r1;
    unsigned short g1;
    unsigned short b1;
    unsigned short r2;
    unsigned short g2;
    unsigned short b2;
    int i;
    int ox;
    int oy;
    int x;
    int y;
    int y2;
    int x2;
    unsigned int col;
    unsigned int col2;
    unsigned int alpha;
    float f = 1.0f;

    if (g_demo_slots[w->b25].b0 == 1 && w->b25 == g_demo_fade_slot && w->b172 != 255) {
        return;
    }
    g = &w->box;
    q = &w->r48;
    z = (float)(w->b25 + 200) * 0.01;
    w->f44 = z;
    vtx[0].z = z;
    vtx[1].z = z;
    vtx[2].z = z;
    vtx[3].z = z;
    ox = (w->w64 * w->w70) >> 8;
    oy = (w->w66 * w->w72) >> 8;
    x = (int)w->f36 - ox;
    y = (int)w->f40 - oy;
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
            col = alpha | ((unsigned int)(g->b8 * f) << 16) | ((unsigned int)(g->b9 * f) << 8) | (unsigned int)(g->b10 * f);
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
                col2 = alpha | ((unsigned int)(g->b11 * f) << 16) | ((unsigned int)(g->b12 * f) << 8) | (unsigned int)(g->b13 * f);
            }
        }
        switch (dir) {
        case 0:
            vtx[2].col = col2;
            vtx[3].col = col2;
            break;
        case 45:
            r1 = g->b8 * t + g->b11 * s;
            g1 = g->b9 * t + g->b9 * s;
            b1 = g->b13 * t + g->b13 * s;
            r2 = g->b8 * s + g->b11 * t;
            g2 = g->b9 * t + g->b9 * s;
            b2 = g->b13 * t + g->b13 * s;
            vtx[1].col = alpha | ((r1 & 255) << 16) | ((g1 & 255) << 8) | (b1 & 255);
            vtx[2].col = alpha | ((r2 & 255) << 16) | ((g2 & 255) << 8) | (b2 & 255);
            break;
        case 90:
            vtx[1].col = col2;
            vtx[3].col = col2;
            break;
        case 135:
            r1 = g->b8 * t + g->b11 * s;
            g1 = g->b9 * t + g->b9 * s;
            b1 = g->b13 * t + g->b13 * s;
            r2 = g->b8 * s + g->b11 * t;
            g2 = g->b9 * t + g->b9 * s;
            b2 = g->b13 * t + g->b13 * s;
            vtx[0].col = alpha | ((r2 & 255) << 16) | ((g2 & 255) << 8) | (b2 & 255);
            vtx[1].col = col2;
            vtx[3].col = alpha | ((r1 & 255) << 16) | ((g1 & 255) << 8) | (b1 & 255);
            break;
        case 180:
            vtx[0].col = col2;
            vtx[1].col = col2;
            break;
        case 225:
            r1 = g->b8 * t + g->b11 * s;
            g1 = g->b9 * t + g->b9 * s;
            b1 = g->b13 * t + g->b13 * s;
            r2 = g->b8 * s + g->b11 * t;
            g2 = g->b9 * t + g->b9 * s;
            b2 = g->b13 * t + g->b13 * s;
            vtx[0].col = col2;
            vtx[1].col = alpha | ((r2 & 255) << 16) | ((g2 & 255) << 8) | (b2 & 255);
            vtx[2].col = alpha | ((r1 & 255) << 16) | ((g1 & 255) << 8) | (b1 & 255);
            break;
        case 270:
            vtx[0].col = col2;
            vtx[2].col = col2;
            break;
        case 315:
            r1 = g->b8 * t + g->b11 * s;
            g1 = g->b9 * t + g->b9 * s;
            b1 = g->b13 * t + g->b13 * s;
            r2 = g->b8 * s + g->b11 * t;
            g2 = g->b9 * t + g->b9 * s;
            b2 = g->b13 * t + g->b13 * s;
            vtx[0].col = alpha | ((r1 & 255) << 16) | ((g1 & 255) << 8) | (b1 & 255);
            vtx[2].col = col2;
            vtx[3].col = alpha | ((r2 & 255) << 16) | ((g2 & 255) << 8) | (b2 & 255);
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
    njDrawPolygon2DExSetData_as2(vtx, 4);
}

/* a circle */
/* a circle */
void demo_draw_circle(DOBJ *w)
{
    unsigned short r;
    unsigned int col;
    float z;

    z = ((float)(w->b25 + 200)) * 0.01;
    r = w->r48.w2 >> 1;
    r = (r * w->w70) >> 8;
    col = 0xFF000000;
    col |= (w->b208[0] & 255) << 16;
    col |= (w->b208[1] & 255) << 8;
    col |= w->b208[2] & 255;
    circle_add(col, 1.0f, w->f36, w->f40, z, r, 56);
}

/* a circle of n sides, its alpha times s, in fans of three */
typedef struct {
    unsigned int col;
    float x;
    float y;
    float r;
    int n;
    char unk20[252];
    int z;
    void (*draw)(void);
} CIRCLE;
extern int g_draws_count;
extern CIRCLE g_draws[];
extern void circle_draw(void);
void circle_add(unsigned int col, float s, float x, float y, float z, float r, short n)
{
    CIRCLE *p;

    if (x + r >= 0.0f && x - r <= 640.0f && y + r >= 0.0f && y - r <= 480.0f) {
        p = &g_draws[g_draws_count++];
        p->z = (unsigned int)(z * 1000.0f) + 0x80000000;
        p->col = (col & 0xFFFFFF) | ((unsigned int)(s * 255.0f) << 24);
        p->x = x;
        p->y = y;
        p->r = r;
        p->n = (short)n;
        p->draw = circle_draw;
    }
}

/* the whole screen in a colour */
void draw_full_screen(unsigned int col)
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
    njDrawPolygon2DExSetData(v, 4);
}

/* in white, so much of it */
void screen_fade_white(int alpha)
{
    if (alpha > 255) {
        alpha = 255;
    }
    draw_full_screen((alpha << 24) | 0xFFFFFF);
}

/* and in black */
void screen_fade_black(int alpha)
{
    if (alpha > 255) {
        alpha = 255;
    }
    draw_full_screen(alpha << 24);
}
