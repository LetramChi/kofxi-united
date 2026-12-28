/* picture.c - files off the disc whole, textures cut from one file, and drawing with them: maps
 * of tiles, sprites that turn and stretch, the screen's fade
 * @base 8C0DDFFC */
#include "kofxi.h"

typedef struct {
    long unk[4];
    void *work;                 /* 16 */
} TASK;

typedef struct {
    float x;
    float y;
    float z;
} NJS_POINT3;

typedef struct {
    void *filename;
    unsigned long attr;
    unsigned long texaddr;
} NJS_TEXNAME;

typedef struct {
    NJS_TEXNAME *textures;
    unsigned long nbTexture;
} NJS_TEXLIST;

typedef struct {
    void *palette;
    unsigned short mode;
    short bank;
    short offset;
    short count;
} NJS_PVPDATA;

typedef struct {
    long l[9];
} NJS_TEXINFO;

/* a textured vertex with an offset colour (Ninja's NJS_TEXTUREH_VTX) */
typedef struct {
    float x;
    float y;
    float z;
    float u;
    float v;
    unsigned long col;
    unsigned long bcol;
} TEXTUREH_VTX;

typedef struct {
    float u;
    float v;
} UV;

/* a corner of a flipped sprite: whose u and whose v it takes */
typedef struct {
    long u;
    long v;
} CORNER;

typedef struct {
    unsigned char b0;
    unsigned char b1;
    unsigned char b2;
    unsigned char b3;
} COLOR;

/* what the drawing shares: a file on its way in, and the sprites' cut table */
typedef struct {
    char unk0[296];
    long l296;                  /* 296: the open file */
    struct CELL *cells;         /* 300 */
    char unk304[52];
    unsigned char b356;         /* 356: 128 reading, 1 read, 2 no such file, 4 no memory */
} SCREEN;

/* the file's task */
typedef struct {
    char b0;
    char unk1[3];
    char *name;                 /* 4 */
    long unk8;
    void *buf;                  /* 12 */
} READER;

/* a picture cut into tiles */
typedef struct {
    char unk0[8];
    long l8;                    /* 8: where its palette starts */
    long l12;                   /* 12: and its pixels */
    short w16;                  /* 16: a tile's width */
    short w18;                  /* 18: and height */
    unsigned char b20;          /* 20: tiles across */
    unsigned char b21;          /* 21: tiles down */
    unsigned short w22;         /* 22: the pixel format: 0, 16 (4 bit), 256 (8 bit) */
    unsigned char b24;          /* 24: the colour format */
    char unk25[7];
    unsigned char tab[4];       /* 32: a bit per tile: it has no holes */
} PVRH;

/* where to draw one */
typedef struct {
    long l0;                    /* 0: x and y, 16.16 */
    long l4;
    short w8;                   /* 8: its centre */
    short w10;
    long l12;                   /* 12: its first texture */
    unsigned long l16;          /* 16: its colours */
    unsigned long l20;
    float f24;                  /* 24: z */
    float f28;                  /* 28: its scale */
    unsigned char b32;
    unsigned char b33;          /* 33: 1 mirrored, 2 upside down */
} PLACE;

/* a sprite's cut in its texture */
typedef struct CELL {
    short x;
    short y;
    short w;
    short h;
} CELL;

typedef struct {
    long l0;                    /* 0: x and y, 16.16 */
    long l4;
    float z;                    /* 8 */
    short w12;                  /* 12: its centre */
    short w14;
    float sx;                   /* 16: its stretching */
    float sy;                   /* 20 */
    long l24;                   /* 24: its angle, in degrees */
    float f28;                  /* 28: the texture's size */
    unsigned char b32;          /* 32: 128 the pad moves it */
    unsigned char b33;          /* 33: 1 mirrored, 2 upside down */
    short w34;                  /* 34: see-through */
    short w36;                  /* 36: which cut */
    char unk38[2];
    unsigned long l40;          /* 40: its colours */
    unsigned long l44;          /* 44 */
    TEXTUREH_VTX v[4];          /* 48 */
    CELL *cells;                /* 160 */
} SPRITE;

/* a sprite as a table has it */
typedef struct {
    short w0;
    short w2;
    float f4;
    short w8;
    short w10;
    float f12;
    float f16;
    long l20;
    float f24;
    char b28;
    char b29;
    short w30;
    short w32;
    char unk34[2];
    unsigned long l36;
} SPRDATA;

/* how much of a cell to show: where each corner is in it, and its size on the screen */
typedef struct {
    UV p[5];
} PORTION;

/* the fade's task */
typedef struct {
    unsigned char b0;           /* 0: its step */
    unsigned char b1;           /* 1: 1 out of the colour, 2 into it */
    NJS_POLYGON_VTX v[4];       /* 4 */
    float f68;                  /* 68: how much colour */
    float f72;                  /* 72: and what it changes by */
    unsigned long l76;          /* 76: the colour */
    long l80;                   /* 80: its frames */
    long l84;                   /* 84: the wait before */
    long l88;                   /* 88: and after */
} FADE;

/* a box that slides somewhere */
typedef struct {
    long l0;                    /* 0: x and y, 16.16 */
    long l4;
    long l8;                    /* 8: where to */
    long l12;
    long l16;                   /* 16: its size */
    long l20;
    unsigned long l24;          /* 24: its colour */
    long l28;                   /* 28: how slowly */
} BOX;

/* a colour going round the four of a table */
typedef struct {
    COLOR c;
    unsigned char b4;           /* 4: the frame */
} CYCLE;

extern long g_texture_request;            /* the texture request under way, or -1 */

long gdFsOpen(char *name, void *dir);
long gdFsClose(long fh);
long gdFsGetFileSize(long fh, long *size);
long gdFsSeek(long fh, long off, long whence);
long gdFsRead(long fh, long nsct, void *buf);
long gdFsReqRd32(long fh, long size, void *buf);
long gdFsGetStat(long fh);
void *syMalloc(unsigned long size);
void syFree(void *p);
void njSetPaletteMode(unsigned long mode);
void njSetPaletteData(long offset, long count, void *data);
void njSetPaletteBankNum(unsigned long n, long bank);
void njSetTextureInfo(NJS_TEXINFO *info, void *tex, long attr, long w, long h);
void njSetTextureName(NJS_TEXNAME *name, void *addr, unsigned long gix, unsigned long attr);
long njSetTexture(NJS_TEXLIST *tl);
void njSetTextureNum(unsigned long n);
void njSetTextureNumG(unsigned long gix);
long nuLoadTextureNum(unsigned long n);
long nuLoadTextureReq(NJS_TEXLIST *tl);
void njTextureFilterMode(long mode);
void njDrawTexture2DHExStart(long trans);
void njDrawTexture2DHExSetData(TEXTUREH_VTX *p, long n);
void njDrawTexture2DHExEnd(void);
void njDrawPolygon2DExStart(long trans);
void njDrawPolygon2DExSetData(NJS_POLYGON_VTX *p, long n);
void njDrawPolygon2DExEnd(void);
void njPrint(long loc, const char *fmt, ...);
void njPushMatrixEx(void);
void njPopMatrixEx(void);
void njUnitMatrix(float *m);
void njScale(float *m, float sx, float sy, float sz);
void njRotateZ(float *m, long ang);
void njCalcPoint(float *m, NJS_POINT3 *ps, NJS_POINT3 *pd);
TASK *task_start(void (*func)(TASK *t), const char *name, long prio, long size, TASK *parent);
void task_end(TASK *t);
void task_set(void (*func)(TASK *t), TASK *t);
float frame_time_ms(void);
void *unpack_lz(void *src);

void picture_read_task(TASK *t);
void screen_fade_first(TASK *t);
void screen_fade_task(TASK *t);
void sliding_box_task(TASK *t);

/* the corners' places in the texture: as they are, mirrored, upside down and both */
UV g_8C131C28[16] = {
    { 0.0f, 0.0f }, { 0.0f, 1.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f },
    { 1.0f, 0.0f }, { 1.0f, 1.0f }, { 0.0f, 0.0f }, { 0.0f, 1.0f },
    { 0.0f, 1.0f }, { 0.0f, 0.0f }, { 1.0f, 1.0f }, { 1.0f, 0.0f },
    { 1.0f, 1.0f }, { 1.0f, 0.0f }, { 0.0f, 1.0f }, { 0.0f, 0.0f },
};

CORNER g_8C131CA8[16] = {
    { 0, 0 }, { 1, 1 }, { 2, 2 }, { 3, 3 },
    { 2, 0 }, { 3, 1 }, { 0, 2 }, { 1, 3 },
    { 0, 1 }, { 1, 0 }, { 2, 3 }, { 3, 2 },
    { 3, 3 }, { 2, 2 }, { 1, 1 }, { 0, 0 },
};

COLOR g_8C131D28[4] = {
    { 255, 59, 98, 255 }, { 255, 157, 0, 255 }, { 100, 176, 106, 255 }, { 0, 178, 215, 255 },
};

/* the file's variables, in the order they have in RAM (8C369EA0-8C36A294) */
SCREEN g_screen;
unsigned long g_8C36A008[161];
CYCLE g_8C36A28C;

/* a whole file, read at once */
void *picture_read(char *name)
{
    long fh;
    void *buf = 0;
    long size;

    fh = gdFsOpen(name, 0);
    if (fh) {
        gdFsGetFileSize(fh, &size);
        size = (size + 2047) >> 11;
        buf = syMalloc(size * 2048);
        if (buf) {
            gdFsSeek(fh, 0, 0);
            gdFsRead(fh, size, buf);
        }
        gdFsClose(fh);
    }
    return buf;
}

/* and unpacked */
void *picture_read_unpacked(char *name)
{
    void *src;
    void *r;

    src = picture_read(name);
    r = unpack_lz(src);
    syFree(src);
    return r;
}

/* a whole file, while the game goes on */
void *picture_read_behind(char *name)
{
    READER *w;
    SCREEN *k = &g_screen;
    void *buf = 0;
    long size;

    if (!(k->b356 & 128)) {
        k->b356 = 0;
        k->l296 = gdFsOpen(name, 0);
        if (!k->l296) {
            k->b356 |= 2;
        } else {
            gdFsGetFileSize(k->l296, &size);
            size = (size + 2047) >> 11;
            buf = syMalloc(size * 2048);
            if (!buf) {
                gdFsClose(k->l296);
                k->l296 = 0;
                k->b356 |= 4;
            } else {
                k->b356 |= 128;
                gdFsSeek(k->l296, 0, 0);
                gdFsReqRd32(k->l296, size * 2048, buf);
                w = task_start(picture_read_task, "", 1, 16, 0)->work;
                w->b0 = 0;
                w->name = name;
                w->buf = buf;
            }
        }
    }
    return buf;
}

void picture_read_task(TASK *t)
{
    READER *w = t->work;
    SCREEN *k = &g_screen;

    switch (gdFsGetStat(k->l296)) {
    case 1:
        gdFsClose(k->l296);
        k->l296 = 0;
        k->b356 |= 1;
        k->b356 &= 127;
        task_end(t);
        break;
    case 2:
        break;
    case 0:
    case 5:
    default:
        break;
    }
}

/* a picture in tiles, set of textures n of it */
void draw_picture_tiles(PVRH *h, PLACE *p, long set, long n, long holes)
{
    long k = 0;
    long base;
    long trans;
    long j;
    long i;
    float x;
    float y;
    float dx;
    float dy;
    float w;
    float ht;
    UV *uv;
    TEXTUREH_VTX vtx[4];
    TEXTUREH_VTX *v;

    base = p->l12 + (set & 1) * n;
    w = h->w16 * p->f28;
    ht = h->w18 * p->f28;
    i = (p->b33 & 3) * 4;
    for (j = 0; j < 4; j++) {
        uv = &g_8C131C28[i++];
        v = &vtx[j];
        v->z = p->f24;
        v->col = p->l16;
        v->bcol = p->l20;
        v->u = uv->u;
        v->v = uv->v;
    }
    y = (p->l4 >> 16) - p->w10 * p->f28;
    dy = h->w18;
    if (p->b33 & 2) {
        dy = -h->w18;
        y += h->w18 * (h->b21 - 1);
    }
    for (i = 0; i < h->b21; i++) {
        x = (p->l0 >> 16) - p->w8 * p->f28;
        dx = h->w16;
        if (p->b33 & 1) {
            dx = -h->w16;
            x += h->w16 * (h->b20 - 1);
        }
        for (j = 0; j < h->b20; j++) {
            v = &vtx[0];
            v->x = x;
            v->y = y;
            v = &vtx[1];
            v->x = x;
            v->y = y + ht;
            v = &vtx[2];
            v->x = x + w;
            v->y = y;
            v = &vtx[3];
            v->x = x + w;
            v->y = y + ht;
            trans = 1;
            if (!((h->tab[k / 8] << (k % 8)) & 128) && holes) {
                trans = 0;
            }
            njSetTextureNumG(k + base);
            njDrawTexture2DHExStart(trans);
            njDrawTexture2DHExSetData(vtx, 4);
            njDrawTexture2DHExEnd();
            x += dx * p->f28;
            k++;
        }
        y += dy * p->f28;
    }
}

/* a picture's palette into a bank */
void picture_palette(PVRH *h, unsigned char bank, short off)
{
    NJS_PVPDATA pal;
    NJS_PVPDATA *q = &pal;

    if (h->w22) {
        njSetPaletteMode(h->b24);
        q->palette = (char *)h + h->l8;
        q->mode = h->b24;
        q->bank = bank;
        q->offset = off;
        q->count = h->w22;
        njSetPaletteData(q->bank * 16, q->count, q->palette);
    }
}

/* every tile's texture, now */
NJS_TEXNAME *picture_textures_now(PVRH *h, NJS_TEXLIST *tl, unsigned char bank, long id, long n)
{
    unsigned long i;
    unsigned long size;
    long attr;
    NJS_TEXNAME *names;
    NJS_TEXINFO info;
    char *ptr;

    names = syMalloc(h->b20 * h->b21 * 12);
    if (names) {
        picture_palette(h, bank, 0);
        tl->textures = names;
        tl->nbTexture = h->b20 * h->b21;
        if (h->w16 == h->w18) {
            attr = h->b24 | 256;
        } else {
            attr = h->b24 | 2304;
        }
        switch (h->w22) {
        case 0:
            size = h->w16 * h->w18 * 2;
            break;
        case 16:
            attr |= 1280;
            size = h->w16 * h->w18;
            break;
        case 256:
            attr |= 1792;
            size = h->w16 * h->w18;
            break;
        }
        njSetTexture(tl);
        for (i = 0; i < tl->nbTexture; i++) {
            ptr = (char *)h + h->l12 + i * size;
            njSetTextureInfo(&info, ptr, attr, h->w16, h->w18);
            njSetTextureName(&names[i], &info, (long)i + id + n, 0x40800000);
            nuLoadTextureNum(i);
            if (h->w22) {
                njSetPaletteBankNum(i, bank);
            }
        }
    }
    return names;
}

/* or as they fit in what is left of the frame; 0 until they are all in */
NJS_TEXNAME *picture_textures_in_time(PVRH *h, NJS_TEXLIST *tl, unsigned char bank, long id, long n)
{
    unsigned long i;
    unsigned long size;
    long attr;
    NJS_TEXNAME *names;
    NJS_TEXINFO info;
    char *ptr;
    unsigned long cnt;
    long r;

    if (g_texture_request == -1) {
        names = syMalloc(h->b20 * h->b21 * 12);
        if (names) {
            picture_palette(h, bank, 0);
            tl->textures = names;
            tl->nbTexture = h->b20 * h->b21;
            if (h->w16 == h->w18) {
                attr = h->b24 | 256;
            } else {
                attr = h->b24 | 2304;
            }
            switch (h->w22) {
            case 0:
                size = h->w16 * h->w18 * 2;
                break;
            case 16:
                attr |= 1280;
                size = h->w16 * h->w18;
                break;
            case 256:
                attr |= 1792;
                size = h->w16 * h->w18;
                break;
            }
            njSetTexture(tl);
            for (i = 0; i < tl->nbTexture; i++) {
                ptr = (char *)h + h->l12 + i * size;
                njSetTextureInfo(&info, ptr, attr, h->w16, h->w18);
                njSetTextureName(&names[i], &info, (long)i + id + n, 0x40800000);
                if (h->w22) {
                    njSetPaletteBankNum(i, bank);
                }
            }
            g_texture_request = 0;
        } else {
            return 0;
        }
    }
    if (g_texture_request != -1) {
        r = 0;
        while ((cnt = frame_time_ms()) < 14) {
            r = nuLoadTextureReq(tl);
            if (r == -1) {
                r = nuLoadTextureReq(tl);
            }
            if (r == 1) {
                break;
            }
        }
        if (!r) {
            g_texture_request = 0;
            return 0;
        } else {
            g_texture_request = -1;
            return names;
        }
    }
    return 0;
}

/* a sprite's corners, about its centre, and their places in the texture */
void spr_corners(SPRITE *o)
{
    TEXTUREH_VTX *v;
    CELL *c;
    long n;

    n = o->w36;
    c = &o->cells[n];
    v = &o->v[0];
    v->x = -o->w12;
    v->y = -o->w14;
    v->z = o->z;
    v->col = o->l40;
    v->bcol = o->l44;
    v->u = c->x / o->f28;
    v->v = c->y / o->f28;
    v = &o->v[1];
    v->x = -o->w12;
    v->y = c->h - o->w14;
    v->z = o->z;
    v->col = o->l40;
    v->bcol = o->l44;
    v->u = c->x / o->f28;
    v->v = (c->y + c->h) / o->f28;
    v = &o->v[2];
    v->x = c->w - o->w12;
    v->y = -o->w14;
    v->z = o->z;
    v->col = o->l40;
    v->bcol = o->l44;
    v->u = (c->x + c->w) / o->f28;
    v->v = c->y / o->f28;
    v = &o->v[3];
    v->x = c->w - o->w12;
    v->y = c->h - o->w14;
    v->z = o->z;
    v->col = o->l40;
    v->bcol = o->l44;
    v->u = (c->x + c->w) / o->f28;
    v->v = (c->y + c->h) / o->f28;
}

/* a sprite from its table */
void spr_from_table(SPRITE *o, SPRDATA *d, CELL *cells)
{
    o->l0 = d->w0 << 16;
    o->l4 = d->w2 << 16;
    o->z = d->f4;
    o->w12 = d->w8;
    o->w14 = d->w10;
    o->sx = d->f12;
    o->sy = d->f16;
    o->f28 = d->f24;
    o->b32 = d->b28;
    o->b33 = d->b29;
    o->w34 = d->w30;
    o->w36 = d->w32;
    o->l40 = d->l36;
    o->l44 = 0;
    o->l24 = d->l20;
    o->cells = cells;
    spr_corners(o);
}

/* a sprite, turned, stretched and flipped */
void spr_draw(SPRITE *o, NJS_TEXLIST *tl)
{
    TEXTUREH_VTX vtx[4];
    TEXTUREH_VTX *v;
    NJS_POINT3 a;
    NJS_POINT3 b;
    NJS_POINT3 *pa;
    NJS_POINT3 *pb;
    float m[16];
    long j;
    long i;
    float x;
    float y;
    CORNER *c;
    SX_BUTTONS *pad;

    if (o->b32 & 128) {
        pad = sxInputGetPlayer(0);
        if (pad->on & 1) {
            o->l4 -= 0x8000;
        }
        if (pad->on & 2) {
            o->l4 += 0x8000;
        }
        if (pad->on & 4) {
            o->l0 -= 0x8000;
        }
        if (pad->on & 8) {
            o->l0 += 0x8000;
        }
        njPrint(LOC(10, 10), "X %d / Y %d", o->l0 >> 16, o->l4 >> 16);
    }
    pa = &a;
    pb = &b;
    i = (o->b33 & 3) * 4;
    x = o->l0 >> 16;
    y = o->l4 >> 16;
    njPushMatrixEx();
    for (j = 0; j < 4; j++) {
        v = &o->v[j];
        pa->x = v->x;
        pa->y = v->y;
        pa->z = v->z;
        njUnitMatrix(m);
        njScale(m, o->sx, o->sy, 1.0f);
        njRotateZ(m, o->l24 * 182.04445f);
        njCalcPoint(m, pa, pb);
        v = &vtx[j];
        v->x = pb->x + x;
        v->y = pb->y + y;
        v->z = pb->z;
        v->col = o->l40;
        v->bcol = o->l44;
        c = &g_8C131CA8[i++];
        v->u = o->v[c->u].u;
        v->v = o->v[c->v].v;
    }
    njPopMatrixEx();
    njSetTexture(tl);
    njSetTextureNum(0);
    njTextureFilterMode(0);
    njDrawTexture2DHExStart(o->w34);
    njDrawTexture2DHExSetData(vtx, 4);
    njDrawTexture2DHExEnd();
}

void portion_uv(PORTION *p, unsigned char i, float x, float y);
void portion_size(PORTION *p, float w, float h);

/* the whole of a cell */
void portion_whole(PORTION *p)
{
    portion_uv(p, 0, 0.0f, 0.0f);
    portion_uv(p, 1, 0.0f, 0.0f);
    portion_uv(p, 2, 0.0f, 0.0f);
    portion_uv(p, 3, 0.0f, 0.0f);
    portion_size(p, 1.0f, 1.0f);
}

void portion_uv(PORTION *p, unsigned char i, float x, float y)
{
    if (i < 4) {
        p->p[i].u = x;
        p->p[i].v = y;
    }
}

void portion_size(PORTION *p, float w, float h)
{
    p->p[4].u = w;
    p->p[4].v = h;
}

/* a cell of a texture, or the portion of it asked for */
void draw_cell_portion(CELL *c, NJS_TEXLIST *tl, float x, float y, unsigned char flip, long trans, float z,
                float tw, float th, unsigned long col, unsigned long bcol, PORTION s)
{
    TEXTUREH_VTX vtx[4];
    TEXTUREH_VTX *v;
    float y0;
    float x0;
    UV uv[4];
    CORNER *k;
    long j;
    long i;

    uv[0].u = c->x / tw + s.p[0].u * (c->w / tw);
    uv[0].v = c->y / th + s.p[0].v * (c->h / th);
    uv[1].u = c->x / tw + s.p[1].u * (c->w / tw);
    if (s.p[1].v) {
        uv[1].v = c->y / th + s.p[1].v * (c->h / th);
    } else {
        uv[1].v = (c->y + c->h) / th;
    }
    if (s.p[2].u) {
        uv[2].u = c->x / tw + s.p[2].u * (c->w / tw);
    } else {
        uv[2].u = (c->x + c->w) / tw;
    }
    uv[2].v = c->y / th + s.p[2].v * (c->h / th);
    if (s.p[3].u) {
        uv[3].u = c->x / tw + s.p[3].u * (c->w / tw);
    } else {
        uv[3].u = (c->x + c->w) / tw;
    }
    if (s.p[3].v) {
        uv[3].v = c->y / th + s.p[3].v * (c->h / th);
    } else {
        uv[3].v = (c->y + c->h) / th;
    }
    i = flip * 4;
    x0 = x + c->w / 2.0f;
    y0 = y + c->h / 2.0f;
    v = &vtx[0];
    v->x = x0 - c->w * s.p[4].u / 2.0f;
    v->y = y0 - c->h * s.p[4].v / 2.0f;
    v = &vtx[1];
    v->x = x0 - c->w * s.p[4].u / 2.0f;
    v->y = y0 + c->h * s.p[4].v / 2.0f;
    v = &vtx[2];
    v->x = x0 + c->w * s.p[4].u / 2.0f;
    v->y = y0 - c->h * s.p[4].v / 2.0f;
    v = &vtx[3];
    v->x = x0 + c->w * s.p[4].u / 2.0f;
    v->y = y0 + c->h * s.p[4].v / 2.0f;
    for (j = 0; j < 4; j++) {
        v = &vtx[j];
        k = &g_8C131CA8[i++];
        v->z = z;
        v->col = col;
        v->bcol = bcol;
        v->u = uv[k->u].u;
        v->v = uv[k->v].v;
    }
    njSetTexture(tl);
    njSetTextureNum(0);
    njDrawTexture2DHExStart(trans);
    njDrawTexture2DHExSetData(vtx, 4);
    njDrawTexture2DHExEnd();
}

void draw_cell(CELL *c, NJS_TEXLIST *tl, float x, float y, unsigned char flip, long trans, float z,
                float size, unsigned long col, unsigned long bcol)
{
    PORTION s;

    portion_whole(&s);
    draw_cell_portion(c, tl, x, y, flip, trans, z, size, size, col, bcol, s);
}

void draw_cell_scaled(CELL *c, NJS_TEXLIST *tl, float x, float y, unsigned char flip, long trans, float z,
                float tw, float th, unsigned long col, unsigned long bcol)
{
    PORTION s;

    portion_whole(&s);
    draw_cell_portion(c, tl, x, y, flip, trans, z, tw, th, col, bcol, s);
}

/* a sprite said all at once */
void spr_draw_now(short n, float z, long x, long y, short cx, float size, float sx, float sy, short cy,
                unsigned long col, unsigned long bcol, long ang, char pad, char flip, short trans,
                long unk, NJS_TEXLIST *tl)
{
    SPRITE spr;
    SPRITE *o;
    SCREEN *k = &g_screen;

    o = &spr;
    o->z = z;
    o->l0 = x;
    o->l4 = y;
    o->w12 = cx;
    o->w14 = cy;
    o->sx = sx;
    o->sy = sy;
    o->l24 = ang;
    o->f28 = size;
    o->b32 = pad;
    o->b33 = flip;
    o->w34 = trans;
    o->w36 = n;
    o->l40 = col;
    o->l44 = bcol;
    o->cells = k->cells;
    spr_corners(o);
    spr_draw(o, tl);
}

/* a 16.16 a step nearer to where it goes; 1 when it is there */
long slide_towards(long to, long *p, long n)
{
    long a;
    long b;
    long r;

    a = to >> 16;
    b = *p >> 16;
    if (a != b) {
        *p += ((a - b) << 16) / n;
        r = 0;
    } else {
        *p = to;
        r = 1;
    }
    return r;
}

/* a colour in its four bytes */
void color_split(unsigned long c, COLOR *o)
{
    o->b0 = c >> 16;
    o->b1 = c >> 8;
    o->b2 = c;
    o->b3 = c >> 24;
}

/* the colour that goes round, n frames from each to the next */
void color_cycle(unsigned char n)
{
    CYCLE *k = &g_8C36A28C;
    COLOR *t;
    long f;
    long a;
    long b;

    f = k->b4 % n;
    a = k->b4 / n;
    b = a + 1;
    if (b > 3) {
        b = 0;
    }
    t = &g_8C131D28[a];
    k->c.b0 = t->b0 - f * (t->b0 - g_8C131D28[b].b0) / n;
    k->c.b1 = t->b1 - f * (t->b1 - g_8C131D28[b].b1) / n;
    k->c.b2 = t->b2 - f * (t->b2 - g_8C131D28[b].b2) / n;
    k->c.b3 = t->b3 - f * (t->b3 - g_8C131D28[b].b3) / n;
    if (++k->b4 >= n * 4) {
        k->b4 = 0;
    }
}

/* the screen from a colour or into it, in n frames */
TASK *screen_fade_start(long n, unsigned char kind, unsigned long col, long before, long after)
{
    TASK *t;
    FADE *w;

    t = task_start(screen_fade_first, "", 1, 92, 0);
    w = t->work;
    w->b0 = 0;
    w->b1 = kind;
    w->l76 = col;
    w->l80 = n;
    w->l84 = before;
    w->l88 = after;
    return t;
}

void screen_fade_first(TASK *t)
{
    FADE *w = t->work;
    NJS_POLYGON_VTX *p;

    p = &w->v[0];
    p->x = 0.0f;
    p->y = 0.0f;
    p->z = 8.0f;
    p = &w->v[1];
    p->x = 0.0f;
    p->y = 480.0f;
    p->z = 8.0f;
    p = &w->v[2];
    p->x = 640.0f;
    p->y = 0.0f;
    p->z = 8.0f;
    p = &w->v[3];
    p->x = 640.0f;
    p->y = 480.0f;
    p->z = 8.0f;
    switch (w->b1) {
    case 1:
        w->f68 = 255.0f;
        w->f72 = -(255.0f / w->l80);
        w->b0 = 0;
        task_set(screen_fade_task, t);
        break;
    case 2:
        w->f68 = 0.0f;
        w->f72 = 255.0f / w->l80;
        w->b0 = 0;
        task_set(screen_fade_task, t);
        break;
    default:
        task_end(t);
        break;
    }
}

void screen_fade_task(TASK *t)
{
    FADE *w = t->work;
    unsigned long col;
    long i;
    NJS_POLYGON_VTX *p;

    switch (w->b0) {
    case 0:
        w->l84--;
        if (w->l84 < 0) {
            w->b0 = 1;
        }
        break;
    case 1:
        w->f68 += w->f72;
        w->l80--;
        if (w->l80 <= 0) {
            if (w->b1 == 1) {
                w->f68 = 0.0f;
            } else {
                w->f68 = 255.0f;
            }
            w->b0 = 2;
        }
        break;
    case 2:
        w->l88--;
        if (w->l88 < 0) {
            task_end(t);
        }
        break;
    }
    col = (w->l76 & 0xFFFFFF) | ((long)w->f68 << 24);
    for (i = 0; i < 4; i++) {
        p = &w->v[i];
        p->col = col;
    }
    njDrawPolygon2DExStart(1);
    njDrawPolygon2DExSetData(w->v, 4);
    njDrawPolygon2DExEnd();
}

/* a box from one place to another */
TASK *sliding_box_start(short x, short y, short tx, short ty, long w, long h, unsigned long col, short n,
                 TASK *parent)
{
    TASK *t;
    BOX *o;

    t = task_start(sliding_box_task, "", 10, 32, parent);
    o = t->work;
    o->l0 = x << 16;
    o->l4 = y << 16;
    o->l8 = tx << 16;
    o->l12 = ty << 16;
    o->l16 = w;
    o->l20 = h;
    o->l24 = col;
    o->l28 = n;
    return t;
}

void sliding_box_task(TASK *t)
{
    BOX *w = t->work;
    NJS_POLYGON_VTX v[4];
    NJS_POLYGON_VTX *p;
    long x;
    long y;

    x = w->l0 >> 16;
    y = w->l4 >> 16;
    p = &v[0];
    p->x = x;
    p->y = y;
    p->z = 16.0f;
    p->col = w->l24;
    p = &v[1];
    p->x = x;
    p->y = y + w->l20;
    p->z = 16.0f;
    p->col = w->l24;
    p = &v[2];
    p->x = x + w->l16;
    p->y = y;
    p->z = 16.0f;
    p->col = w->l24;
    p = &v[3];
    p->x = x + w->l16;
    p->y = y + w->l20;
    p->z = 16.0f;
    p->col = w->l24;
    njDrawPolygon2DExStart(0);
    njDrawPolygon2DExSetData(v, 4);
    njDrawPolygon2DExEnd();
    slide_towards(w->l8, &w->l0, w->l28);
    slide_towards(w->l12, &w->l4, w->l28);
}
