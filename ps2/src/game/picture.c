/* picture.c - files off the disc whole, textures cut from one file, and drawing with them: maps
 * of tiles, sprites that turn and stretch, the screen's fade
 * From kofxi-atomiswave's src/game/picture.c, the same game on another board. */
#include "game/kofxi.h"

typedef struct {
    int unk[4];
    void *work;                 /* 16 */
} TASK;

typedef struct {
    float x;
    float y;
    float z;
} NJS_POINT3;

typedef struct {
    void *filename;
    unsigned int attr;
    unsigned int texaddr;
} NJS_TEXNAME;

typedef struct {
    NJS_TEXNAME *textures;
    unsigned int nbTexture;
} NJS_TEXLIST;

typedef struct {
    void *palette;
    unsigned short mode;
    short bank;
    short offset;
    short count;
} NJS_PVPDATA;

typedef struct {
    int l[9];
} NJS_TEXINFO;

/* a textured vertex with an offset colour (Ninja's NJS_TEXTUREH_VTX) */
typedef struct {
    float x;
    float y;
    float z;
    float u;
    float v;
    unsigned int col;
    unsigned int bcol;
} TEXTUREH_VTX;

typedef struct {
    float u;
    float v;
} UV;

/* a corner of a flipped sprite: whose u and whose v it takes */
typedef struct {
    int u;
    int v;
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
    int l296;                  /* 296: the open file */
    struct CELL *cells;         /* 300 */
    char unk304[52];
    unsigned char b356;         /* 356: 128 reading, 1 read, 2 no such file, 4 no memory */
} SCREEN;

/* the file's task */
typedef struct {
    char b0;
    char unk1[3];
    char *name;                 /* 4 */
    int unk8;
    void *buf;                  /* 12 */
} READER;

/* a picture cut into tiles */
typedef struct {
    char unk0[8];
    int l8;                    /* 8: where its palette starts */
    int l12;                   /* 12: and its pixels */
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
    int l0;                    /* 0: x and y, 16.16 */
    int l4;
    short w8;                   /* 8: its centre */
    short w10;
    int l12;                   /* 12: its first texture */
    unsigned int l16;          /* 16: its colours */
    unsigned int l20;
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
    int l0;                    /* 0: x and y, 16.16 */
    int l4;
    float z;                    /* 8 */
    short w12;                  /* 12: its centre */
    short w14;
    float sx;                   /* 16: its stretching */
    float sy;                   /* 20 */
    int l24;                   /* 24: its angle, in degrees */
    float f28;                  /* 28: the texture's size */
    unsigned char b32;          /* 32: 128 the pad moves it */
    unsigned char b33;          /* 33: 1 mirrored, 2 upside down */
    short w34;                  /* 34: see-through */
    short w36;                  /* 36: which cut */
    char unk38[2];
    unsigned int l40;          /* 40: its colours */
    unsigned int l44;          /* 44 */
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
    int l20;
    float f24;
    char b28;
    char b29;
    short w30;
    short w32;
    char unk34[2];
    unsigned int l36;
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
    unsigned int l76;          /* 76: the colour */
    int l80;                   /* 80: its frames */
    int l84;                   /* 84: the wait before */
    int l88;                   /* 88: and after */
} FADE;

/* a box that slides somewhere */
typedef struct {
    int l0;                    /* 0: x and y, 16.16 */
    int l4;
    int l8;                    /* 8: where to */
    int l12;
    int l16;                   /* 16: its size */
    int l20;
    unsigned int l24;          /* 24: its colour */
    int l28;                   /* 28: how slowly */
} BOX;

/* a colour going round the four of a table */
typedef struct {
    COLOR c;
    unsigned char b4;           /* 4: the frame */
} CYCLE;

extern int g_texture_request;            /* the texture request under way, or -1 */

int gdFsOpen(char *name, void *dir);
int ADXF_Close(int fh);
int gdFsGetFileSize(int fh, int *size);
int gdFsSeek(int fh, int off, int whence);
int gdFsRead(int fh, int nsct, void *buf);
int gdFsReqRd32(int fh, int size, void *buf);
int gdFsGetStat(int fh);
void *syMalloc(unsigned int size);
void syFree(void *p);
void njSetPaletteMode(unsigned int mode);
void njSetPaletteData(int offset, int count, void *data);
void njSetPaletteBankNum(unsigned int n, int bank);
void njSetTextureInfo(NJS_TEXINFO *info, void *tex, int attr, int w, int h);
void njSetTextureName(NJS_TEXNAME *name, void *addr, unsigned int gix, unsigned int attr);
int njSetTexture(NJS_TEXLIST *tl);
void njSetTextureNum(unsigned int n);
void njSetTextureNumG(unsigned int gix);
int nuLoadTextureNum(unsigned int n);
int nuLoadTextureReq(NJS_TEXLIST *tl);
void njTextureFilterMode(int mode);
void njDrawTexture2DHExStart(int trans);
void njDrawTexture2DHExSetData(TEXTUREH_VTX *p, int n);
void njDrawTexture2DHExEnd(void);
void njDrawPolygon2DExStart(int trans);
void njDrawPolygon2DExSetData(NJS_POLYGON_VTX *p, int n);
void njDrawPolygon2DExEnd(void);
void njPrint(int loc, const char *fmt, ...);
void njPushMatrixEx(void);
void njPopMatrixEx(void);
void njUnitMatrix(float *m);
void njScale(float *m, float sx, float sy, float sz);
void njRotateZ(float *m, int ang);
void njCalcPoint(float *m, NJS_POINT3 *ps, NJS_POINT3 *pd);
TASK *task_start(void (*func)(TASK *t), const char *name, int prio, int size, TASK *parent);
void task_end(TASK *t);
void object_set_function(void (*func)(TASK *t), TASK *t);
double frame_time_ms(void);
void *unpack_lz(void *src);

void picture_read_task(TASK *t);
void screen_fade_first(TASK *t);
void screen_fade_task(TASK *t);
void sliding_box_task(TASK *t);

extern CORNER g_8C131CA8[16];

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
extern void scaled_sprite_add(unsigned int tex, int k, int col, int bcol, int x, int y, int flip, int cx, int cy, int cw, int ch, int m, float z, float w, float h);
extern void plain_sprite_add(int tw, int th, int col, int bcol, int x, int y, int flip, int cx, int cy, int cw, int ch, float z, float w, float h);
void demo_picture_draw_scaled(CELL *c, NJS_TEXLIST *tl, float x, float y, unsigned char flip, int trans, float z,
                float tw, float th, unsigned int col, unsigned int bcol, PORTION s)
{
    if (tl->textures) {
        scaled_sprite_add(tl->textures->texaddr, 0, col, bcol, x, y, flip, c->x, c->y, c->w, c->h, 0, z, s.p[4].u, s.p[4].v);
    } else {
        plain_sprite_add((unsigned int)tw, (unsigned int)th, col, bcol, x, y, flip, c->x, c->y, c->w, c->h, z, s.p[4].u, s.p[4].v);
    }
}

void demo_picture_draw_scaled(CELL *c, NJS_TEXLIST *tl, float x, float y, unsigned char flip, int trans, float z, float tw, float th, unsigned int col, unsigned int bcol, PORTION s);

void draw_cell(CELL *c, NJS_TEXLIST *tl, float x, float y, unsigned char flip, int trans, float z,
                float size, unsigned int col, unsigned int bcol)
{
    PORTION s;

    portion_whole(&s);
    demo_picture_draw_scaled(c, tl, x, y, flip, trans, z, size, size, col, bcol, s);
}

/* a 16.16 a step nearer to where it goes; 1 when it is there */
int slide_towards(int to, int *p, int n)
{
    int a;
    int b;
    int r;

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

#ifdef KOFXI_PORT
/* a cell at another size, from its corner: the game's own way does it from the middle */
void port_cell_scaled(CELL *c, NJS_TEXLIST *tl, float x, float y, float z, int col, float times)
{
    PORTION s;

    portion_whole(&s);
    portion_size(&s, times, times);
    x += c->w * (times - 1.0f) * 0.5f, y += c->h * (times - 1.0f) * 0.5f;
    demo_picture_draw_scaled(c, tl, x, y, 0, 1, z, 512.0f, 512.0f, col, 0, s);
}
#endif
