/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* ninja.c - Sega's graphics library (nj*, nu*), as far as the game uses it: matrices, textures and
 * palettes, and the drawing calls, which leave a list of strips that raster.c draws when the frame
 * ends (as the board's chip does: a palette or a texture changed halfway holds for the whole frame).
 *
 * What each call does was read from the library's code in the program: the 2D calls take x and y in
 * pixels and z as 1/w (more is nearer); the 3D ones go through the current matrix. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "system.h"
#include "gfx.h"
#include "text.h"
#include "options.h"
#include "training.h"
#include "point.h"
#include "back.h"
#include "angles.h"

void port_frame_end(void);

/* ---- start and end, and what needs nothing here ---- */
void njInitDevice(void) {}
void njInitSystem(long mode, long a, long b) {}
void njInitVertexBufferEx(void *info) {}
long njCalcVertexBufferSize(void *info) { return 0x1000; }
void njInit3D(void *buf, long n) {}
void njInitTextureEx(void *a, long n, void *b, long m) {}
void nuInitTextureBuffer(void *buf, long n) {}
void njExitTexture(void) {}
void njControl3D(unsigned long flag) {}
void njSetAspect(float x, float y) {}
void njSetConstantAttr(unsigned long and_attr, unsigned long or_attr) {}

/* ---- mathematics; angles go from 0 to 65535 ---- */
#define RAD(a) ((float)((a) & 0xFFFF) * (6.2831853f / 65536.0f))
float njSin(long a) { return port_sin(RAD(a)); }
float njCos(long a) { return port_cos(RAD(a)); }
float njSqrt(float f) { return sqrtf(f); }
float njRoundOff(float f) { return f < 0 ? -(float)(long)(-f + 0.5f) : (float)(long)(f + 0.5f); }
float njRoundUp(float f) { return ceilf(f); }

/* ---- matrices: 16 floats, a point is a row, the moves in 12-14 ---- */
static float stack[32][16];
static int top;
static float *cur(float *m) { return m ? m : stack[top]; }

static void mul(float *m, const float *a)       /* m = a x m */
{
    float r[16];
    int i, j;

    for (i = 0; i < 4; i++)
        for (j = 0; j < 4; j++)
            r[i * 4 + j] = a[i * 4] * m[j] + a[i * 4 + 1] * m[4 + j] + a[i * 4 + 2] * m[8 + j] + a[i * 4 + 3] * m[12 + j];
    memcpy(m, r, sizeof r);
}

static void unit(float *m)
{
    memset(m, 0, 64);
    m[0] = m[5] = m[10] = m[15] = 1.0f;
}

void njUnitMatrix(float *m) { unit(cur(m)); }
void njInitMatrix(void *buf, long n) { top = 0; unit(stack[0]); }
void njPushMatrixEx(void) { if (top < 31) { memcpy(stack[top + 1], stack[top], 64); top++; } }
void njPopMatrixEx(void) { if (top > 0) top--; }

void njTranslate(float *m, float x, float y, float z)
{
    float a[16];
    unit(a); a[12] = x; a[13] = y; a[14] = z;
    mul(cur(m), a);
}

void njScale(float *m, float x, float y, float z)
{
    float a[16];
    unit(a); a[0] = x; a[5] = y; a[10] = z;
    mul(cur(m), a);
}

void njRotateZ(float *m, long ang)
{
    float a[16], s = njSin(ang), c = njCos(ang);
    unit(a); a[0] = c; a[1] = s; a[4] = -s; a[5] = c;
    mul(cur(m), a);
}

void njCalcPoint(float *m, const float *p, float *d)
{
    float x = p[0], y = p[1], z = p[2];
    int i;

    m = cur(m);
    for (i = 0; i < 3; i++) d[i] = x * m[i] + y * m[4 + i] + z * m[8 + i] + m[12 + i];
}

/* the camera looks along -z from its place; the matrix takes it to the origin */
static float dist = 480.0f;

void njSetPerspective(long ang) { dist = 640.0f / (2.0f * tanf(RAD(ang) / 2)); }

void njSetCameraExPosition(const float *p)
{
    unit(stack[top]);
    njTranslate(0, -p[0], -p[1], -p[2]);
}

/* ---- textures ---- */
typedef struct {
    void *filename;                     /* a name, or what is in memory */
    unsigned long attr;
    TEX *tex;                           /* its global index before it is loaded, as Ninja keeps it */
} NJS_TEXNAME;

typedef struct {
    NJS_TEXNAME *textures;
    unsigned long nbTexture;
} NJS_TEXLIST;

typedef struct {
    void *texaddr;
    unsigned long type, depth, format, w, h, size, flags;
    void *surface;
} NJS_TEXINFO;

#define ATTR_MEMORY     0x40000000
#define ATTR_SURFACE    0x08000000
#define ATTR_GLOBALINDEX 0x00800000
#define VRAM            (6 * 1024 * 1024)

static TEX *all;                        /* every texture loaded */
static NJS_TEXLIST *list;
static TEX *now;                        /* the one the drawing uses */
static unsigned long vram_used;
static TEX *gone;                       /* let go by the game, but of the training point */

unsigned long tex_bytes(unsigned long type, unsigned long w, unsigned long h)
{
    unsigned long n = w * h, mm = n;

    if (type & 0xFF00) {
        unsigned long s;
        for (s = w / 2; s; s /= 2) mm += s * s;
    }
    switch (type >> 8 & 0xFF) {
    case 3: return 2048 + n / 4;
    case 4: return 2048 + mm / 4 + 1;
    case 5: return n / 2;
    case 6: return mm / 2 + 1;
    case 7: return n;
    case 8: return mm + 3;
    case 2: case 0x12: return mm * 2 + 6;
    case 0x10: return (w <= 16 ? 16 : w <= 32 ? 32 : 128) * 8 + n / 4;
    default: return n * 2;
    }
}

TEX *tex_all(void) { return all; }

static TEX *by_gix(unsigned long gix)
{
    TEX *t;
    for (t = all; t; t = t->next) if (t->gix == gix) return t;
    return 0;
}

static void drop(TEX *t)
{
    TEX **p;

    for (p = &all; *p; p = &(*p)->next) {
        if (*p == t) {
            *p = t->next;
            vram_used -= t->size;
            if (now == t) now = 0;
            gfx_forget(t);
            if (t->kept) {              /* it may come back */
                t->next = gone;
                gone = t;
                return;
            }
            free(t->raw);
            free(t->pix);
            free(t);
            return;
        }
    }
}

static int alive(const TEX *x)
{
    TEX *t;
    for (t = all; t; t = t->next) if (t == x) return 1;
    return 0;
}

/* a texture of its own index takes the place of the one that had it */
static TEX *create(unsigned long gix, unsigned long type, unsigned long w, unsigned long h)
{
    TEX *t = by_gix(gix);

    if (t && gix != ~0UL) {
        t->refs++;
        if (t->type == type && t->w == w && t->h == h) return t;
        drop(t);
    }
    t = calloc(1, sizeof *t);
    t->gix = gix; t->type = type; t->w = w; t->h = h;
    t->size = tex_bytes(type, w, h);
    t->raw = calloc(1, t->size + 32);
    t->dirty = 1;
    t->bank = -1;                       /* the last colours, until njSetPaletteBankNum: the stages */
    t->next = all; all = t;
    vram_used += t->size;
    return t;
}

/* p is a PVR file (GBIX and PVRT), a palette-less picture described by info, or bare pixels */
static const unsigned char *pvr(const unsigned char *p, unsigned long *type, unsigned long *w, unsigned long *h,
                                unsigned long *gix)
{
    if (!memcmp(p, "GBIX", 4)) {
        if (gix) *gix = *(unsigned long *)(p + 8);
        p += 8 + *(unsigned long *)(p + 4);
    }
    if (memcmp(p, "PVRT", 4)) return 0;
    *type = p[8] | p[9] << 8;
    *w = *(unsigned short *)(p + 12);
    *h = *(unsigned short *)(p + 14);
    return p + 16;
}

static void fill(TEX *t, const void *data)
{
    if (back_on) back_texture(t, 0, t->size);
    memcpy(t->raw, data, t->size);
    t->dirty = 1;
}

static TEX *load_memory(void *p, unsigned long gix)
{
    NJS_TEXINFO *info;
    const unsigned char *d;
    unsigned long type, w, h;
    TEX *t;

    if (!p) return 0;
    if (memcmp(p, "GBIX", 4) && memcmp(p, "PVRT", 4)) {
        info = p;
        p = info->texaddr;
        type = info->type; w = info->w; h = info->h;
        if (!p) {
            return w && h ? create(gix, type, w, h) : 0;
        }
        if (!w) {
            if (!(d = pvr(p, &type, &w, &h, 0))) return 0;
        } else if (!(d = pvr(p, &type, &w, &h, 0))) {
            d = p;
        }
    } else if (!(d = pvr(p, &type, &w, &h, 0))) {
        return 0;
    }
    if (w > 1024 || h > 1024 || !w || !h) return 0;
    t = create(gix, type, w, h);
    fill(t, d);
    return t;
}

void *gdFsOpen(const char *name, void *dir);
long gdFsClose(void *h);
long gdFsRead(void *h, long n, void *buf);
long gdFsGetFileSize(void *h, long *bytes);

static void *read_file(const char *name)
{
    void *h = gdFsOpen(name, 0), *p;
    long n;

    if (!h) return 0;
    gdFsGetFileSize(h, &n);
    n = (n + 2047) / 2048;
    p = malloc(n * 2048);
    gdFsRead(h, n, p);
    gdFsClose(h);
    return p;
}

static int load_one(NJS_TEXNAME *n)
{
    TEX *t;
    unsigned long gix;

    if (n->tex && alive(n->tex)) return 1;
    gix = n->attr & ATTR_GLOBALINDEX ? (unsigned long)n->tex : ~0UL;
    if (n->attr & (ATTR_MEMORY | ATTR_SURFACE)) {
        t = load_memory(n->filename, gix);
    } else {
        char name[64];
        void *p;
        snprintf(name, sizeof name, strchr(n->filename, '.') ? "%s" : "%s.pvr", (char *)n->filename);
        if (!(p = read_file(name))) return 0;
        t = load_memory(p, gix);
        free(p);
    }
    if (!t) return 0;
    n->tex = t;
    return 1;
}

void njSetTextureName(NJS_TEXNAME *n, void *addr, unsigned long gix, unsigned long attr)
{
    n->filename = addr;
    n->attr = attr;
    n->tex = (TEX *)gix;
}

void njSetTextureInfo(NJS_TEXINFO *i, void *tex, unsigned long type, unsigned long w, unsigned long h)
{
    i->texaddr = tex;
    i->type = type;
    i->w = w;
    i->h = h;
}

long nuLoadTexture(NJS_TEXLIST *l)
{
    unsigned long i;
    long r = 1;

    for (i = 0; i < l->nbTexture; i++) if (!load_one(&l->textures[i])) r = -1;
    return r;
}

long nuLoadTextureReq(NJS_TEXLIST *l) { nuLoadTexture(l); return 1; }    /* 1: all of them are in */
void nuLoadTextureReqStop(void) {}
long nuLoadTextureNum(unsigned long n) { return list && n < list->nbTexture ? load_one(&list->textures[n]) : -1; }

static TEX *of(NJS_TEXLIST *l, unsigned long n)
{
    TEX *t;

    if (!l || !l->textures || n >= l->nbTexture) return 0;
    t = l->textures[n].tex;
    return alive(t) ? t : by_gix((unsigned long)t);
}

long njSetTexture(NJS_TEXLIST *l) { list = l; return 1; }
void njSetTextureNum(unsigned long n) { now = of(list, n); }
void njSetTextureNumG(unsigned long gix) { now = by_gix(gix); }

void njReleaseTexture(NJS_TEXLIST *l)
{
    unsigned long i;

    if (!l || !l->textures) return;
    for (i = 0; i < l->nbTexture; i++) {
        TEX *t = l->textures[i].tex;
        if (t && alive(t)) {
            l->textures[i].tex = (TEX *)t->gix;
            drop(t);
        }
    }
}

long njReleaseTextureNum(long n)
{
    TEX *t = of(list, n);

    if (t) {
        list->textures[n].tex = (TEX *)t->gix;
        drop(t);
    }
    return 1;
}

static long reload(TEX *t, const unsigned char *p)
{
    unsigned long type, w, h;
    const unsigned char *d;

    if (!t || !p) return -1;
    if ((!memcmp(p, "GBIX", 4) || !memcmp(p, "PVRT", 4)) && (d = pvr(p, &type, &w, &h, 0)) != 0) p = d;
    fill(t, p);
    return 1;
}

long nuReLoadTextureNum(unsigned long n, void *p, unsigned long attr, unsigned long lod) { return reload(of(list, n), p); }
long nuReLoadTextureNumG(unsigned long gix, void *p, unsigned long attr, unsigned long lod) { return reload(by_gix(gix), p); }

/* some bytes of a texture, from and to main memory */
void njReLoadTexturePartNum(unsigned long n, const void *p, unsigned long off, unsigned long size)
{
    TEX *t = of(list, n);

    if (t && p && off + size <= t->size) {
        if (back_on) back_texture(t, off, size);
        memcpy(t->raw + off, p, size);
        t->dirty = 1;
    }
}

void njReadTexturePartNum(unsigned long n, void *p, unsigned long off, unsigned long size)
{
    TEX *t = of(list, n);

    if (t && p && off + size <= t->size) memcpy(p, t->raw + off, size);
}

/* texture memory left: in all, or in one piece */
unsigned long njCalcTexture(long flag) { return vram_used < VRAM ? VRAM - vram_used : 0; }

/* { type, width, height } */
unsigned long njCalcTextureSize2(unsigned long *s)
{
    return tex_bytes(s[0], ((unsigned short *)s)[2], ((unsigned short *)s)[3]);
}

/* loading in steps: look, make room, fill. 1: it is already in */
long njCheckAttrGlobalIndex(NJS_TEXLIST *l, long n, long *a, long *b)
{
    TEX *t = l->textures[n].tex;

    *a = l->textures[n].attr;
    *b = (long)t;
    return t && alive(t);
}

long njEntryTextureManageNum(NJS_TEXLIST *l, long n, long attr, long gix, unsigned long *s, TEX **man)
{
    TEX *t = create(attr & ATTR_GLOBALINDEX ? (unsigned long)gix : ~0UL, s[0], ((unsigned short *)s)[2], ((unsigned short *)s)[3]);

    l->textures[n].tex = t;
    *man = t;
    return 0;
}

unsigned long port_infos[256 * 9];      /* demoplay.c's NJS_TEXINFOs, that must outlive a function */
long njLoadTextureManageNum(TEX *t, void *p) { return reload(t, p); }
void njReleaseTextureManageNum(TEX *t) { drop(t); }

/* ---- palettes: 1024 colours; a texture's bank counts sixteens ---- */
void njSetPaletteMode(long mode) { gfx_palette_mode = mode & 0xFF; }

void njSetPaletteData(long at, long n, const void *data)
{
    long i;

    for (i = 0; i < n && at + i < 1024; i++) {
        gfx_palette[at + i] = gfx_palette_mode == 6 ? ((unsigned long *)data)[i] : ((unsigned short *)data)[i];
    }
}

void njSetPaletteBankNum(unsigned long n, long bank)
{
    TEX *t = of(list, n);
    if (t) t->bank = bank;
}

/* a PVP file: { mode, bank, first colour, how many } and the colours */
long nuLoadPaletteFile(const char *name, struct { void *data; unsigned short mode; short bank, at, n; } *pvp)
{
    unsigned short *p = read_file(name);

    if (!p) return -1;
    pvp->mode = p[4]; pvp->bank = p[5]; pvp->at = p[6]; pvp->n = p[7];
    memcpy(pvp->data, p + 8, pvp->n * (pvp->mode == 6 ? 4 : 2));
    free(p);
    return 1;
}

/* ---- how the next strips are drawn ---- */
static int filter, clamp, src = 8, dst = 6;

void njTextureFilterMode(long m) { filter = m != 0; }
void njTextureClampMode(long m) { clamp = m != 0; }
void njColorBlendingMode(long target, long mode) { if (target) dst = mode; else src = mode; }
void njSetBackColor(unsigned long a, unsigned long b, unsigned long c) { gfx_back[0] = a; gfx_back[1] = b; gfx_back[2] = c; }

/* the fade mixes every pixel with the fog's colour (black) */
static float fade;
void njExecuteFade(float f) { fade = f; }
void njFadeEnable(void) { gfx_fade = fade; }
void njFadeDisable(void) { gfx_fade = 1.0f; }

static int trans;

static VTX *strip(int n, TEX *t)
{
    return gfx_strip(n, t, trans, src, dst, filter, clamp);
}

/* the vertices the game gives: { x, y, z, colour }, { x, y, z, u, v, colour } and the same with an
 * offset colour after it */
typedef struct { float x, y, z; unsigned long col; } PV;
typedef struct { float x, y, z, u, v; unsigned long col; } TV;
typedef struct { float x, y, z, u, v; unsigned long col, off; } HV;

static int project(const float *p, VTX *v)
{
    float q[3], z;

    njCalcPoint(0, p, q);
    z = -q[2];
    if (z < 1.0f) return 0;
    v->z = 1.0f / z;
    v->x = q[0] * dist * v->z + 320.0f;
    v->y = -q[1] * dist * v->z + 240.0f;
    return 1;
}

#define DRAW(name, T, TEXTURE, U, V, OFF, D3)                                   \
static void name(const T *p, int n)                                             \
{                                                                               \
    VTX *v = strip(n, TEXTURE), *v0 = v;                                        \
    int i, out = 0;                                                             \
    if (!v) return;                                                             \
    for (i = 0; i < n; i++, p++, v++) {                                         \
        if (D3) out |= !project(&p->x, v);                                      \
        else { v->x = p->x; v->y = p->y; v->z = p->z; }                         \
        v->u = U; v->v = V; v->col = p->col; v->off = OFF;                      \
    }                                                                           \
    if (out) gfx_drop(v0);              /* behind the camera */                 \
}
DRAW(poly2, PV, 0, 0, 0, 0, 0)
DRAW(poly3, PV, 0, 0, 0, 0, 1)
DRAW(tex2, TV, now, p->u, p->v, 0, 0)
DRAW(texh2, HV, now, p->u, p->v, p->off, 0)
DRAW(texh3, HV, now, p->u, p->v, p->off, 1)

void njDrawPolygon(const PV *p, long n, long t) { trans = t; poly2(p, n); }
void njDrawPolygon2DExStart(long t) { trans = t; }
void njDrawPolygon2DExSetData(const PV *p, long n) { poly2(p, n); }
void njDrawPolygon2DExEnd(void) {}
void njDrawPolygon3DEx(const PV *p, long n, long t) { trans = t; poly3(p, n); }
void njDrawPolygon3DExStart(long t) { trans = t; }
void njDrawPolygon3DExSetData(const PV *p, long n) { poly3(p, n); }
void njDrawPolygon3DExEnd(void) {}
void njDrawTextureEx(const TV *p, long n, long t) { trans = t; tex2(p, n); }
void njDrawTexture2DExStart(long t) { trans = t; }
void njDrawTexture2DExSetData(const TV *p, long n) { tex2(p, n); }
void njDrawTexture2DExEnd(void) {}
void njDrawTextureHEx(const HV *p, long n, long t) { trans = t; texh2(p, n); }
void njDrawTexture2DHExStart(long t) { trans = t; }
void njDrawTexture2DHExSetData(const HV *p, long n) { texh2(p, n); }
void njDrawTexture2DHExEnd(void) {}
void njDrawTexture3DHEx(const HV *p, long n, long t) { trans = t; texh3(p, n); }

/* a line is a strip of four corners, w to each side */
static float line_w;
static unsigned long line_col;

void njDrawLineExStart(float w, unsigned long col, long t) { line_w = w; line_col = col; trans = t; }
void njDrawLineExEnd(void) {}

static void line(float ax, float ay, float az, float bx, float by, float bz)
{
    float dx = bx - ax, dy = by - ay, d = sqrtf(dx * dx + dy * dy);
    PV v[4];

    if (d == 0) return;
    dx *= line_w / d; dy *= line_w / d;
    v[0].x = ax + dy; v[0].y = ay - dx; v[0].z = az;
    v[1].x = ax - dy; v[1].y = ay + dx; v[1].z = az;
    v[2].x = bx + dy; v[2].y = by - dx; v[2].z = bz;
    v[3].x = bx - dy; v[3].y = by + dx; v[3].z = bz;
    v[0].col = v[1].col = v[2].col = v[3].col = line_col;
    poly2(v, 4);
}

static void lines2(const float *p, float z, long n, int step)
{
    for (; n > 1; n -= step, p += 2 * step) line(p[0], p[1], z, p[2], p[3], z);
}

static void lines3(const float *p, long n, int step)
{
    VTX a, b;

    for (; n > 1; n -= step, p += 3 * step)
        if (project(p, &a) && project(p + 3, &b)) line(a.x, a.y, a.z, b.x, b.y, b.z);
}

void njDrawLine2DExSetList(const float *p, float z, long n) { lines2(p, z, n, 2); }
void njDrawLine2DExSetStrip(const float *p, float z, long n) { lines2(p, z, n, 1); }
void njDrawLine3DExSetList(const float *p, long n) { lines3(p, n, 2); }
void njDrawLine3DExSetStrip(const float *p, long n) { lines3(p, n, 1); }

/* ---- the frame ---- */
void njStartDraw(void) { gfx_begin(); text_begin(); }

long njRender(void)
{
    training_look();
    gfx_end(text_any() || event_shows());       /* what is written over it is written in main memory */
    if (!gfx_skip) {
        text_draw();
        event_draw();
    }
    return 1;
}

long njGetRenderStatus(long id) { return 105; }         /* it is on the screen */
void njWaitVBlank(void) { port_frame_end(); }

void ninja_restart(void)
{
    while (all) drop(all);
    gfx_nothing();                  /* its bars and skies, that have no texture, were seen for a frame on coming back to this version */
    list = 0;
    top = filter = clamp = trans = 0;
    src = 8;
    dst = 6;
    fade = 0;
    gfx_fade = 1.0f;
    gfx_back[0] = gfx_back[1] = gfx_back[2] = 0;
    dist = 480.0f;
    memset(gfx_palette, 0, sizeof gfx_palette);
    gfx_palette_mode = 0;
}

/* ---- the training point ---- */
typedef struct { TEX *t, was; PIECE raw; } KEPT;
typedef struct { int n; KEPT tex[1]; } TEXTURES;        /* in the order of the list */

static const PIECE *piece_of(const TEXTURES *k, const TEX *t, int near)
{
    int i;

    if (!k) return 0;
    if (near < k->n && k->tex[near].t == t) return &k->tex[near].raw;
    for (i = 0; i < k->n; i++) if (k->tex[i].t == t) return &k->tex[i].raw;
    return 0;
}

void ninja_state(PART *part)
{
    part(stack, sizeof stack);
    part(&top, sizeof top);
    part(&list, sizeof list);
    part(&now, sizeof now);
    part(&filter, sizeof filter);
    part(&clamp, sizeof clamp);
    part(&trans, sizeof trans);
    part(&src, sizeof src);
    part(&dst, sizeof dst);
    part(&fade, sizeof fade);
    part(&dist, sizeof dist);
    part(&line_col, sizeof line_col);
    part(&line_w, sizeof line_w);
    part(port_infos, sizeof port_infos);
    part(gfx_palette, sizeof gfx_palette);
    part(&gfx_palette_mode, sizeof gfx_palette_mode);
    part(gfx_back, sizeof gfx_back);
    part(&gfx_fade, sizeof gfx_fade);
}

static void nobody_has(void)            /* those that are gone, once no point has them */
{
    TEX **p = &gone, *t;

    while ((t = *p)) {
        if (t->kept) { p = &t->next; continue; }
        *p = t->next;
        free(t->raw);
        free(t->pix);
        free(t);
    }
}

void ninja_let_go(void *kept, const void *base)
{
    TEXTURES *k = kept;
    int i;

    for (i = 0; i < k->n; i++) {
        piece_free(&k->tex[i].raw, k->tex[i].raw.whole ? 0 : piece_of(base, k->tex[i].t, i));
        k->tex[i].t->kept--;
    }
    free(k);
    nobody_has();
}

void *ninja_keep(const void *base, unsigned long *bytes)
{
    TEXTURES *k;
    TEX *t;
    int n = 0, bad = 0;

    for (t = all; t; t = t->next) n++;
    if (!(k = calloc(1, sizeof *k + n * sizeof k->tex[0]))) return 0;
    for (t = all; t; t = t->next) {
        KEPT *e = &k->tex[k->n];
        e->t = t;
        e->was = *t;
        t->kept++;
        if (bytes) {
            if (!piece_keep(&e->raw, t->raw, t->size, piece_of(base, t, k->n))) bad = 1;
            *bytes += e->raw.bytes;
        }
        k->n++;
        if (bad) break;
    }
    if (!bad) return k;
    ninja_let_go(k, base);
    return 0;
}

void ninja_back(const void *kept)
{
    const TEXTURES *k = kept;
    TEX *t, *left = 0, *next;
    int i;

    for (i = 0; i < k->n; i++) k->tex[i].t->back = 1;
    for (t = all; t; t = next) {        /* those of after: away, or to `gone` if another point has them */
        next = t->next;
        if (!t->back) drop(t);
    }
    all = 0;
    for (t = gone; t; t = next) {
        next = t->next;
        if (!t->back) { t->next = left; left = t; }
    }
    gone = left;
    vram_used = 0;
    for (i = k->n - 1; i >= 0; i--) {
        t = k->tex[i].t;
        t->back = 0;
        t->gix = k->tex[i].was.gix;
        t->bank = k->tex[i].was.bank;
        t->refs = k->tex[i].was.refs;
        if (k->tex[i].raw.n && (k->tex[i].was.dirty || !piece_same(&k->tex[i].raw, t->raw))) {
            piece_back(&k->tex[i].raw, t->raw);
            t->dirty = 1;
        }
        t->next = all;
        all = t;
        vram_used += t->size;
    }
}
