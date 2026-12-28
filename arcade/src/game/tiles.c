/* tiles.c - pictures in tiles that change: up to 32 of them wait here for their palettes and
 * textures to be loaded again; and a line of text in the message font. Nothing calls either
 * @base 8C0E00C0 */
#include <stdarg.h>

typedef struct {
    float x;
    float y;
    float z;
} NJS_POINT3;

typedef struct {
    void *textures;
    unsigned long nbTexture;
} NJS_TEXLIST;

typedef struct {
    void *palette;
    unsigned short mode;
    short bank;
    short offset;
    short count;
} NJS_PVPDATA;

/* a textured vertex (Ninja's NJS_TEXTURE_VTX) */
typedef struct {
    float x;
    float y;
    float z;
    float u;
    float v;
    unsigned long col;
} VTX;

/* a picture cut into tiles (picture.c) */
typedef struct {
    char unk0[8];
    long l8;                    /* 8: where its palette starts */
    long l12;                   /* 12: and its pixels */
    short w16;                  /* 16: a tile's width */
    short w18;                  /* 18: and height */
    unsigned char b20;          /* 20: tiles across */
    unsigned char b21;          /* 21: tiles down */
    unsigned short w22;         /* 22: the pixel format */
    unsigned char b24;          /* 24: the colour format */
} PVRH;

/* where it is drawn */
typedef struct {
    char unk0[12];
    long l12;                   /* 12: its first texture */
    char unk16[16];
    unsigned char b32;          /* 32: its palette's bank */
} PLACE;

/* one waiting */
typedef struct {
    PVRH *h;                    /* 0 */
    PLACE *p;                   /* 4 */
    NJS_TEXLIST *tl;            /* 8 */
    long n;                     /* 12: its textures */
    unsigned char b16;          /* 16: 1 its textures, 2 its palette, 128 all of it for the first time */
} WAIT;

typedef struct {
    WAIT w[32];
    short w640;                 /* 640: which of its two sets of textures */
    unsigned char b642;         /* 642: how many wait */
} QUEUE;

extern QUEUE g_8C36A008;
extern NJS_TEXLIST g_fixed_font;

void njSetPaletteMode(unsigned long mode);
void njSetPaletteData(long offset, long count, void *data);
long nuReLoadTextureNumG(unsigned long gix, void *addr, unsigned long attr, unsigned long lod);
void *picture_textures_now(PVRH *h, NJS_TEXLIST *tl, unsigned char bank, long id, long n);
long njSetTexture(NJS_TEXLIST *tl);
void njSetTextureNum(unsigned long n);
void njPushMatrixEx(void);
void njPopMatrixEx(void);
void njUnitMatrix(float *m);
void njScale(float *m, float sx, float sy, float sz);
void njCalcPoint(float *m, NJS_POINT3 *ps, NJS_POINT3 *pd);
void njDrawTexture2DExStart(long trans);
void njDrawTexture2DExSetData(VTX *p, long n);
void njDrawTexture2DExEnd(void);
long vsprintf(char *buf, const char *fmt, va_list ap);

void alpha_character(long x, long y, char c, unsigned char alpha);

/* a frame begins */
void tiles_frame(void)
{
    QUEUE *k = &g_8C36A008;

    k->b642 = 0;
    k->w640 = (k->w640 + 1) & 1;
}

long tiles_add(PLACE *p, PVRH *h, NJS_TEXLIST *tl, unsigned char kind, long n)
{
    long r = 0;
    WAIT *w;
    QUEUE *k = &g_8C36A008;

    if (k->b642 < 32) {
        w = &k->w[k->b642];
        w->h = h;
        w->p = p;
        w->b16 = kind;
        w->n = n;
        w->tl = tl;
        k->b642++;
        r = 1;
    }
    return r;
}

/* the ones waiting for any of this */
void tiles_do(unsigned long kind)
{
    NJS_PVPDATA pal;
    NJS_PVPDATA *q = &pal;
    WAIT *w;
    PVRH *h;
    PLACE *p;
    QUEUE *k = &g_8C36A008;
    long i;
    long j;
    long n;

    for (i = 0; i < k->b642; i++) {
        w = &k->w[i];
        h = w->h;
        p = w->p;
        if (kind & 2) {
            if (w->b16 & 2) {
            q->palette = (char *)w->h + h->l8;
                q->mode = h->b24;
                q->bank = p->b32;
                q->offset = 0;
                q->count = h->w22;
                njSetPaletteMode(q->mode);
                njSetPaletteData(q->bank * 16, q->count, q->palette);
            }
        }
        if (kind & 1) {
            if (w->b16 & 1) {
            n = k->w640 * w->n + p->l12;
                for (j = 0; j < h->b20 * h->b21; j++) {
                    nuReLoadTextureNumG(n + j, (char *)w->h + h->l12 + h->w16 * h->w18 * j, 0x40000000, 0);
                }
            }
        }
        if ((kind & 128) && (w->b16 & 128)) {
            picture_textures_now(h, w->tl, p->b32, p->l12, w->n);
        }
    }
}

/* prints with alpha, at x, y (which the caller passes like the format and its arguments) */
long alpha_print(unsigned char alpha, long x, ...)
{
    va_list ap;
    char buf[128];
    char *fmt;
    long n;
    long i;
    long y;
    long x0;

    x0 = x;
    va_start(ap, alpha);
    va_start(ap, x);
    y = va_arg(ap, long);
    fmt = va_arg(ap, char *);
    n = vsprintf(buf, fmt, ap);
    njSetTexture(&g_fixed_font);
    njSetTextureNum(0);
    njPushMatrixEx();
    for (i = 0; i < n; i++) {
        if (buf[i] == '\n') {
            y += 16;
            x = x0;
        } else {
            alpha_character(x, y, buf[i], alpha);
            x += 16;
        }
    }
    njPopMatrixEx();
    return n;
}

void alpha_character(long x, long y, char c, unsigned char alpha)
{
    long u;
    long v;
    long i;
    VTX vtx[4];
    float m[16];
    NJS_POINT3 p;
    NJS_POINT3 q;

    c -= 32;
    u = (c & 15) * 16 + 256;
    v = (c >> 4) * 16;
    vtx[0].x = x;
    vtx[0].y = y;
    vtx[0].z = 15.0f;
    vtx[0].u = u / 512.0f;
    vtx[0].v = v / 512.0f;
    vtx[0].col = (alpha << 24) | 0xFFFFFF;
    vtx[1].x = x;
    vtx[1].y = y + 16;
    vtx[1].z = 15.0f;
    vtx[1].u = u / 512.0f;
    vtx[1].v = (v + 16) / 512.0f;
    vtx[1].col = (alpha << 24) | 0xFFFFFF;
    vtx[2].x = x + 16;
    vtx[2].y = y;
    vtx[2].z = 15.0f;
    vtx[2].u = (u + 16) / 512.0f;
    vtx[2].v = v / 512.0f;
    vtx[2].col = (alpha << 24) | 0xFFFFFF;
    vtx[3].x = x + 16;
    vtx[3].y = y + 16;
    vtx[3].z = 15.0f;
    vtx[3].u = (u + 16) / 512.0f;
    vtx[3].v = (v + 16) / 512.0f;
    vtx[3].col = (alpha << 24) | 0xFFFFFF;
    for (i = 0; i < 4; i++) {
        p.x = vtx[i].x;
        p.y = vtx[i].y;
        p.z = vtx[i].z;
        njUnitMatrix(m);
        njScale(m, 1.0f, 1.0f, 1.0f);
        njCalcPoint(m, &p, &q);
        vtx[i].x = q.x;
        vtx[i].y = q.y;
        vtx[i].z = q.z;
    }
    njDrawTexture2DExStart(1);
    njDrawTexture2DExSetData(vtx, 4);
    njDrawTexture2DExEnd();
}
