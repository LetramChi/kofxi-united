/* font.c - the message font: its palette and texture, the cut tables, the message files
 * @base 8C0C7308 */
#include "kofxi.h"
#include <mathf.h>
#include <stdarg.h>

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

/* a piece of a texture */
typedef struct {
    short x, y;
    short w, h;
} SPRRECT;

/* the game's settings as the font code reads them: 4 is the language (0 for Japanese) */
typedef struct {
    unsigned char b0[4];
    unsigned char b4;           /* 4 */
} SETTINGS;

/* the font's state */
typedef struct {
    float f0;                   /* 0 */
    long l4;                    /* 4 */
    unsigned char b8;           /* 8 */
    char unk9[3];
    struct CUT *cut;            /* 12: the cut table (fontcut24.bin) */
    unsigned long *tbl;         /* 16: the messages: offsets into this file */
    void *p20;                  /* 20 */
} FONT;

/* the cut table: one entry of 6 bytes per character; 4 is its width (entry 0: the font's
 * size, 24) */
typedef struct CUT {
    short w0;                   /* 0 */
    short w2;                   /* 2 */
    short w4;                   /* 4 */
} CUT;

typedef struct TASK {
    long unk[4];
    void *work;                 /* 16 */
    char unk20[8];
    struct TASK *t28;           /* 28: the task that waits on the window */
} TASK;

/* a character placed in a window */
typedef struct {
    unsigned short code;        /* 0 */
    short x;                    /* 2 */
    short y;                    /* 4 */
    unsigned char b6;           /* 6: its colour */
    unsigned char b7;           /* 7 */
    float f8;                   /* 8: its scale */
} GLYPH;

/* what the waiting task keeps */
typedef struct {
    char unk0[184];
    unsigned long l184;         /* 184 */
} WAITER;

/* a message window's work area */
typedef struct {
    short w0;                   /* 0: x */
    short w2;                   /* 2: y */
    short w4;                   /* 4 */
    short w6;                   /* 6 */
    short w8;                   /* 8 */
    short w10;                  /* 10 */
    long l12;                   /* 12 */
    long l16;                   /* 16 */
    long l20;                   /* 20 */
    long l24;                   /* 24 */
    char b28;                   /* 28 */
    char b29;                   /* 29 */
    short w30;                  /* 30 */
    short w32;                  /* 32 */
    short w34;                  /* 34 */
    short w36;                  /* 36 */
    short w38;                  /* 38: the message */
    long l40;                   /* 40 */
    float f44;                  /* 44 */
    short w48;                  /* 48 */
    short clip[4];              /* 50: the window's clip: x, y, width, height */
    short w58;                  /* 58 */
    GLYPH glyph[1];             /* 60 */
} MESSW;

/* the header of the font's texture file: the characters as tiles of one image */
typedef struct PVRH {
    char unk0[12];
    long l12;                   /* 12: where the pixels start */
    short w16;                  /* 16: a tile's width */
    short w18;                  /* 18: and height */
    unsigned char b20;          /* 20: tiles across */
    unsigned char b21;          /* 21: tiles down */
    unsigned short w22;         /* 22: the pixel format: 0, 16 (4 bit), 256 (8 bit) */
    unsigned char b24;          /* 24 */
} PVRH;

/* the message files, one per language */
typedef struct {
    char *e;                    /* 0: English */
    char *j;                    /* 4: Japanese */
    char *s;                    /* 8: Spanish */
} MESNAME;

/* the font loader's work area */
typedef struct {
    char b0;                    /* 0 */
    unsigned char b1;           /* 1: its step */
    char b2;                    /* 2: which message file */
} LOADER;

/* a scrolling message's task: which message, where and how fast */
typedef struct {
    char unk0[4];
    short w4;                   /* 4: the message */
    short w6;                   /* 6: x */
    short w8;                   /* 8: y */
    char unk10[2];
    long l12;                   /* 12: the speed */
    short w16;                  /* 16: frames until the next one */
    short w18;                  /* 18 */
} SCROLL;

/* a textured vertex (Ninja's NJS_TEXTURE_VTX) */
typedef struct {
    float x;
    float y;
    float z;
    float u;
    float v;
    unsigned long col;
} VTX;

/* the screen's state flags */
typedef struct {
    unsigned long l0;           /* 0 */
} SCREEN;

long nuLoadPaletteFile(char *name, NJS_PVPDATA *pvp);
void njSetPaletteMode(unsigned long mode);
void njSetPaletteData(long offset, long count, void *data);
long njSetTexture(NJS_TEXLIST *tl);
void njSetPaletteBankNum(unsigned long bank, long n);
long nuLoadTexture(NJS_TEXLIST *tl);
unsigned long syTmrGetCount(void);
unsigned long syTmrDiffCount(unsigned long a, unsigned long b);
unsigned long syTmrCountToMicro(unsigned long c);
void *f_8C0DDFFC(char *name);
void f_8C0A9C54(void);
void nuLoadTextureReqStop(void);
void syFree(void *p);
void njReleaseTexture(NJS_TEXLIST *tl);
void syMallocStat(long *total, long *largest);
void f_8C079B32(void (*func)(TASK *t), TASK *t);
void f_8C0C77EC(TASK *t);
void f_8C0C7FD4(TASK *t, long i);
void njSetTextureNum(unsigned long n);
void njTextureFilterMode(long mode);
void njPushMatrixEx(void);
void njPopMatrixEx(void);
void f_8C079A54(TASK *t);
TASK *f_8C079918(long func, const char *name, long prio, long size, TASK *parent);
void njSetTextureName(NJS_TEXNAME *texname, void *addr, unsigned long globalIndex, unsigned long attr);
void f_8C0C854C(TASK *t);
void f_8C0C85EC(TASK *t);
void f_8C0C8658(TASK *t);
void f_8C0C8758(long a);
void f_8C0C9634(TASK *t);
void f_8C0A9CB8(void);
char f_8C0C9AB0(char *name, char kind);
char f_8C0C9B82(NJS_TEXLIST *tl, char bank, long n, long a);
void f_8C0C99F4(TASK *t);
char *f_8C0C9EEC(unsigned char k);
char f_8C0A9D9C(long a, long b);
void f_8C0AA340(char *name, char *buf, void **out);
long f_8C0ED4F4(void *src, void **dst, long n);
long f_8C0C9C20(struct PVRH *h, NJS_TEXLIST *tl, char bank, long n, long a);
void *syMalloc(long size);
void f_8C0DE6C2(struct PVRH *h, char bank, long a);
void njSetTextureInfo(void *info, void *tex, long attr, long w, long h);
long nuLoadTextureReq(NJS_TEXLIST *tl);
float f_8C095064(void);
long vsprintf(char *buf, const char *fmt, va_list ap);
void f_8C0C8CA8(long x, long y, char c);
void f_8C0C8F68(long x, long y, char c, float z);
void njUnitMatrix(float *m);
void njScale(float *m, float sx, float sy, float sz);
void njCalcPoint(float *m, float *ps, float *pd);
float njRoundOff(float n);
long rand(void);
void njDrawTexture2DExStart(long trans);
void njDrawTexture2DExSetData(void *p, long n);
void njDrawTexture2DExEnd(void);

extern NJS_TEXNAME g_8C12EF44[1];
extern NJS_TEXNAME g_8C12EF50[1];
extern NJS_TEXLIST g_8C12EF5C;
extern NJS_PVPDATA g_8C12EF64;
extern SETTINGS g_8C369E10;
extern SCREEN g_8C369EA0;
extern char g_8C12EDA4;
extern void *g_8C12EDA0;
extern char g_8C35A398[];
extern MESNAME g_8C12EDA8[];
extern void *g_8C12ED94;
extern void *g_8C12ED98;
extern void *g_8C12ED9C;
extern NJS_PVPDATA g_8C12EDC0;
extern unsigned long g_8C12EF70[];
extern float g_8C12EFA0[4];

/* the file's variables, in the order they have in RAM (8C35BE7C-8C35C128) */
FONT g_8C35BE7C;
NJS_TEXLIST g_8C35BE94;
char g_8C35BE9C;
long g_8C35BEA0;
long g_8C35BEA4;
float g_8C35BEA8;
char g_8C35BEAC;
char g_8C35BEAD;
long g_8C35BEB0;
NJS_TEXNAME g_8C35BEB4;
char g_8C35BEC0[32];
NJS_TEXLIST g_8C35BEE0;
unsigned char g_8C35BEE8[12];           /* nothing refers to it */
void *g_8C35BEF4[4];
char g_8C35BF04[32];
unsigned long g_8C35BF24;
char g_8C35BF28[512];

/* loads the font: its palette into bank 96, its texture (Japanese or not) and its cut table */
void f_8C0C7308(void)
{
    FONT *f;
    SETTINGS *s;
    unsigned long t0;
    unsigned long t1;
    unsigned long t;

    nuLoadPaletteFile("font.pvp", &g_8C12EF64);
    njSetPaletteMode(g_8C12EF64.mode);
    njSetPaletteData(96, g_8C12EF64.count, g_8C35BF04);
    s = &g_8C369E10;
    if (s->b4 == 0) {
        g_8C12EF5C.textures = g_8C12EF44;
    } else {
        g_8C12EF5C.textures = g_8C12EF50;
    }
    g_8C12EF5C.nbTexture = 1;
    t0 = syTmrGetCount();
    t1 = syTmrGetCount();
    t = syTmrDiffCount(t0, t1);
    t = syTmrCountToMicro(t);
    t = (float)t / 1000.0f;
    nuLoadTexture(&g_8C12EF5C);
    njSetTexture(&g_8C12EF5C);
    njSetPaletteBankNum(0, 6);
    f = &g_8C35BE7C;
    if (!s->b4) {
        f->cut = f_8C0DDFFC("fontcut24.bin");
    } else {
        f->cut = f_8C0DDFFC("fontcut24s.bin");
    }
    f->tbl = 0;
    f->f0 = 4.0f;
    f->b8 = 0;
    f->l4 = 1;
}

/* frees what the font and the message files took */
void f_8C0C7488(void)
{
    FONT *f;
    SCREEN *k;

    k = &g_8C369EA0;
    f_8C0A9C54();
    nuLoadTextureReqStop();
    f = &g_8C35BE7C;
    if (f->cut) {
        syFree(f->cut);
        f->cut = 0;
    }
    if (g_8C35BEE0.textures) {
        njReleaseTexture(&g_8C35BEE0);
        syFree(g_8C35BEE0.textures);
        g_8C35BEE0.textures = 0;
        g_8C35BEE0.nbTexture = 0;
    }
    if (g_8C35BEF4[0]) {
        syFree(g_8C35BEF4[0]);
        g_8C35BEF4[0] = 0;
    }
    if (g_8C12ED94) {
        syFree(g_8C12ED94);
        g_8C12ED94 = 0;
    }
    if (g_8C12ED98) {
        syFree(g_8C12ED98);
        g_8C12ED98 = 0;
    }
    if (g_8C12ED9C) {
        syFree(g_8C12ED9C);
        g_8C12ED9C = 0;
    }
}

void f_8C0C7570(void)
{
    FONT *f;

    f = &g_8C35BE7C;
    if (f->p20) {
        syFree(f->p20);
        f->p20 = 0;
    }
}

/* a message window starts */
void f_8C0C75A0(TASK *t)
{
    MESSW *w;
    FONT *f;
    SCREEN *k;
    CUT *c;
    long u;

    w = t->work;
    w->l40 = 0;
    w->w8 = w->w4 = w->w0;
    w->w10 = w->w6 = w->w2;
    w->b28 = 7;
    w->b29 = 0;
    w->f44 = 1.0f;
    w->w32 = 0;
    w->w30 = 2;
    w->w34 = 2;
    w->w36 = 0;
    w->w48 = 24;
    w->w58 = 0;
    w->l12 = w->l16 = 0;
    w->l20 = w->l24 = 0;
    w->clip[0] = 0;
    w->clip[1] = 0;
    w->clip[2] = 640;
    w->clip[3] = 480;
    f = &g_8C35BE7C;
    c = f->cut;
    if (c->w4 != 24) {
        w->w30 >>= 1;
        w->w34 >>= 1;
    }
    k = &g_8C369EA0;
    k->l0 &= ~0x8000;
    k->l0 &= ~0x80000000;
    k->l0 &= ~0x80000000;
    f_8C079B32(f_8C0C77EC, t);
}

/* the same for another kind of window */
void f_8C0C76CC(TASK *t)
{
    MESSW *w;
    FONT *f;
    SCREEN *k;
    CUT *c;
    long u;

    syMallocStat(&g_8C35BEA0, &g_8C35BEA4);
    w = t->work;
    w->l40 = 0;
    w->w8 = w->w4 = w->w0;
    w->w10 = w->w6 = w->w2;
    w->b28 = 7;
    w->b29 = 0;
    w->f44 = 1.0f;
    w->w32 = 0;
    w->w30 = 2;
    w->w34 = 2;
    w->w36 = 0;
    w->w48 = 24;
    w->w58 = 0;
    w->l12 = w->l16 = 0;
    if (w->l20 + w->l24) {
        w->w30 = 0;
    }
    f = &g_8C35BE7C;
    c = f->cut;
    if (c->w4 != 24) {
        w->w30 >>= 1;
        w->w34 >>= 1;
    }
    k = &g_8C369EA0;
    k->l0 &= 0x7FFF7FFF;
    k->l0 &= ~0x80000000;
    f_8C079B32(f_8C0C77EC, t);
}

/* a message window each frame: reads its text up to the next pause, then draws it */
void f_8C0C77EC(TASK *t)
{
    MESSW *w;
    GLYPH *ch;
    long i;
    long gone;
    unsigned short *msg;
    CUT *cut;
    FONT *f;
    WAITER *wt;
    unsigned long *tbl;
    SCREEN *k;
    long go;
    short j;
    short width;
    unsigned short code;
    unsigned short n;

    w = t->work;
    f = &g_8C35BE7C;
    k = &g_8C369EA0;
    if (k->l0 & 0x8000) {
        w->w32 = 0;
        w->w30 = 0;
    }
    switch (w->b29) {
    case 0:
        do {
            ch = &w->glyph[w->l40];
            cut = f->cut;
            tbl = f->tbl;
            i = tbl[w->w38] >> 1;
            msg = (unsigned short *)f->tbl + i;
            ch->code = msg[w->w36];
            switch (ch->code & 0xF000) {
            case 0:
                ch->x = w->w0;
                ch->y = w->w2;
                ch->b6 = w->b28;
                ch->b7 = f->b8;
                ch->f8 = w->f44;
                w->w0 += cut[ch->code].w4 * w->f44;
                w->w36++;
                w->l40++;
                w->w32 = w->w30;
                if (w->w32) {
                    f->b8 |= 1;
                    w->b29 = 1;
                }
                break;
            case 0x1000:
                f->b8 |= 1;
                w->b29 = 2;
                break;
            case 0x2000:
                w->w0 = w->w4;
                w->w2 += w->w48;
                w->w36++;
                if (w->w58 & 3) {
                    j = w->w36;
                    n = 0;
                    go = 1;
                    while (go) {
                        code = msg[j];
                        switch (code & 0xF000) {
                        case 0:
                            n++;
                            j++;
                            break;
                        case 0x2000:
                        case 0x1000:
                        case 0x3000:
                            go = 0;
                            break;
                        default:
                            j++;
                            break;
                        }
                    }
                    if (w->w58 & 2) {
                        width = w->w48 / 2;
                    } else {
                        width = w->w48;
                    }
                    w->w0 = w->clip[0] + w->clip[2] / 2 - n * width / 2;
                }
                break;
            case 0x3000:
                w->w0 = w->w4;
                w->w2 = w->w6;
                w->l40 = 0;
                w->w36++;
                break;
            case 0x4000:
                w->b28 = *(char *)ch;
                w->w36++;
                break;
            case 0x5000:
                w->w30 = ch->code & 0xFFF;
                w->w36++;
                break;
            case 0x6000:
                w->w32 = ch->code & 0xFFF;
                w->w36++;
                f->b8 |= 1;
                w->b29 = 1;
                break;
            case 0x7000:
                f->b8 &= ~2;
                if (ch->code & 1) {
                    f->b8 |= 2;
                }
                w->w36++;
                break;
            case 0x8000:
                w->w36++;
                w->w0 = w->w4 = ch->code & 0xFFF;
                w->w2 = w->w6 = msg[w->w36++];
                break;
            case 0x9000:
                w->f44 = ch->code & 15;
                w->w36++;
                break;
            case 0xA000:
                if (ch->code & 1) {
                    w->b28 = 7;
                }
                if (ch->code & 2) {
                    w->w30 = w->w34;
                }
                if (ch->code & 4) {
                    f->b8 &= ~2;
                }
                if (ch->b7 & 8) {
                    w->f44 = 1.0f;
                }
                if (ch->b7 & 16) {
                    w->w0 = w->w4 = w->w8;
                    w->w2 = w->w6 = w->w10;
                }
                w->w36++;
                break;
            case 0xB000:
                w->w36++;
                break;
            case 0xC000:
                w->w34 = ch->code & 0xFFF;
                w->w30 = w->w34;
                w->w36++;
                break;
            case 0xD000:
                j = w->w36;
                j++;
                n = 0;
                go = 1;
                while (go) {
                    code = msg[j];
                    switch (code & 0xF000) {
                    case 0:
                        n++;
                        j++;
                        break;
                    case 0x2000:
                    case 0x1000:
                    case 0x3000:
                        go = 0;
                        break;
                    default:
                        j++;
                        break;
                    }
                }
                if (ch->code & 1) {
                    width = w->w48 / 2;
                    w->w58 |= 2;
                } else {
                    width = w->w48;
                    w->w58 |= 1;
                }
                w->w0 = w->clip[0] + w->clip[2] / 2 - n * width / 2;
                w->w36++;
                break;
            case 0xE000:
                k->l0 |= 0x10000;
                w->w36++;
                break;
            }
        } while (!(f->b8 & 1));
        break;
    case 1:
        w->w32--;
        if (w->w32 <= 0) {
            w->b29 = 0;
            f->b8 &= ~1;
        }
        break;
    case 2:
        if (t->t28) {
            wt = t->t28->work;
            wt->l184 |= 2;
            w->b29 = 3;
        }
        k->l0 |= 0x80000000;
        break;
    case 3:
        break;
    }
    njSetTexture(&g_8C35BEE0);
    njSetTextureNum(0);
    njTextureFilterMode(0);
    njPushMatrixEx();
    for (i = 0; i != w->l40; i++) {
        f_8C0C7FD4(t, i);
    }
    njPopMatrixEx();
    gone = 0;
    if (w->l12) {
        if (w->l12 > 0) {
            if (w->w0 + (short)((unsigned long)w->l12 >> 16) > w->clip[0] + w->clip[2] + w->w48) {
                gone = 1;
            }
        } else {
            if (w->w0 + (short)((unsigned long)w->l12 >> 16) < w->clip[0] - w->w48) {
                gone = 1;
            }
        }
    }
    if (w->l16) {
        if (w->l16 > 0) {
            if (w->w2 + (short)((unsigned long)w->l16 >> 16) > w->clip[1] + w->clip[3]) {
                gone = 1;
            }
        } else {
            if (w->w2 + (short)((unsigned long)w->l16 >> 16) < w->clip[1] - w->w48) {
                gone = 1;
            }
        }
    }
    if (gone) {
        f_8C079A54(t);
    }
    w->l12 += w->l20;
    w->l16 += w->l24;
}

/* draws the window's character i as a textured quad */
void f_8C0C7FD4(TASK *t, long i)
{
    MESSW *w;
    GLYPH *ch;
    CUT *c;
    FONT *f;
    VTX v[4];
    VTX *p;
    float m[16];
    float in[3];
    float out[3];
    long j;
    float jit;

    w = t->work;
    f = &g_8C35BE7C;
    ch = &w->glyph[i];
    c = f->cut;
    c = c + ch->code;
    p = &v[0];
    p->x = 0.0f;
    p->y = 0.0f;
    p->z = g_8C35BEA8;
    p->u = c->w0 / 1024.0f;
    p->v = c->w2 / 1024.0f;
    p->col = g_8C12EF70[ch->b6];
    p = &v[1];
    p->x = 0.0f;
    p->y = w->w48;
    p->z = g_8C35BEA8;
    p->u = v[0].u;
    p->v = (c->w2 + w->w48) / 1024.0f;
    p->col = g_8C12EF70[ch->b6];
    p = &v[2];
    p->x = c->w4;
    p->y = 0.0f;
    p->z = g_8C35BEA8;
    p->u = (c->w0 + c->w4) / 1024.0f;
    p->v = v[0].v;
    p->col = g_8C12EF70[ch->b6];
    p = &v[3];
    p->x = v[2].x;
    p->y = w->w48;
    p->z = g_8C35BEA8;
    p->u = v[2].u;
    p->v = v[1].v;
    p->col = g_8C12EF70[ch->b6];
    if (ch->b7 & 2) {
        jit = g_8C12EFA0[rand() & 3];
        for (j = 0; j < 4; j++) {
            p = &v[j];
            p->x += jit;
            p->y += jit;
            p->x = njRoundOff(p->x);
            p->y = njRoundOff(p->y);
        }
    }
    for (j = 0; j < 4; j++) {
        p = &v[j];
        in[0] = p->x;
        in[1] = p->y;
        in[2] = p->z;
        njUnitMatrix(m);
        njScale(m, ch->f8, ch->f8, 1.0f);
        njCalcPoint(m, in, out);
        p->x = out[0] + ch->x + (short)(w->l12 >> 16);
        p->y = out[1] + ch->y + (short)(w->l16 >> 16);
        p->z = out[2];
    }
    njDrawTexture2DExStart(f->l4);
    njDrawTexture2DExSetData(v, 4);
    njDrawTexture2DExEnd();
}

/* opens a message window: kind 0 shows message msg at x, y; kind 1 scrolls the messages from
 * msg on at speed */
TASK *f_8C0C83F4(char kind, long prio, short msg, short x, short y, long speed, TASK *parent)
{
    TASK *n;
    MESSW *w;
    SCROLL *sc;
    SCREEN *k;
    unsigned long *tbl;
    short j;
    unsigned long *b;
    unsigned long *a;
    unsigned long u;
    unsigned long off;

    k = &g_8C369EA0;
    k->l0 &= ~0x10000;
    switch (kind) {
    case 0:
    default:
        n = f_8C079918((long)f_8C0C75A0, "", prio, 1596, parent);
        w = n->work;
        w->w0 = x;
        w->w2 = y;
        w->w38 = msg;
        break;
    case 1:
        n = f_8C079918((long)f_8C0C854C, "", prio, 20, parent);
        sc = n->work;
        sc->w6 = x;
        sc->w8 = y;
        sc->w4 = 0;
        sc->l12 = speed;
        u = fabsf((float)speed);
        sc->w16 = 0x180000 / u;
        sc->w18 = sc->w16;
        j = msg;
        tbl = g_8C35BE7C.tbl;
        a = tbl;
        b = tbl;
        off = a[j] >> 1;
        g_8C35BE7C.tbl = (unsigned long *)((unsigned short *)b + (unsigned short)off);
        break;
    }
    return n;
}

/* a scrolling message shows its next line in a window of its own */
void f_8C0C854C(TASK *t)
{
    MESSW *w;
    SCROLL *sc;
    TASK *n;

    sc = t->work;
    n = f_8C079918((long)f_8C0C76CC, "MESS TASK SCR", 57, 1596, 0);
    w = n->work;
    w->w0 = sc->w6;
    w->w2 = sc->w8;
    w->l20 = 0;
    w->l24 = sc->l12;
    w->clip[0] = 0;
    w->clip[1] = 0;
    w->clip[2] = 640;
    w->clip[3] = 480;
    w->w38 = sc->w4;
    f_8C079B32(f_8C0C85EC, t);
}

void f_8C0C85EC(TASK *t)
{
    SCROLL *sc;
    SCREEN *k;

    k = &g_8C369EA0;
    sc = t->work;
    sc->w16--;
    if (sc->w16 <= 0) {
        sc->w4++;
        sc->w16 = sc->w18;
        f_8C079B32(f_8C0C854C, t);
    }
    if (k->l0 & 0x10000) {
        f_8C079B32(f_8C0C8658, t);
    }
}

void f_8C0C8658(TASK *t)
{
}

/* loads the fixed font (fix.pvr) */
long f_8C0C8662(void)
{
    long r;

    g_8C35BE94.textures = &g_8C35BEB4;
    g_8C35BE94.nbTexture = 1;
    njSetTextureName(&g_8C35BEB4, "fix.pvr", 0, 0x800000);
    r = nuLoadTexture(&g_8C35BE94);
    r |= njSetTexture(&g_8C35BE94);
    njSetTextureNum(0);
    njSetPaletteBankNum(0, 0);
    return r;
}

long f_8C0C86E4(void)
{
    long r;

    r = nuLoadPaletteFile("fix.pvp", &g_8C12EDC0);
    njSetPaletteMode(g_8C12EDC0.mode);
    njSetPaletteData(0, g_8C12EDC0.count, g_8C35BEC0);
    f_8C0C8758(-1);
    return r;
}

void f_8C0C8748(void)
{
    njReleaseTexture(&g_8C35BE94);
}

void f_8C0C8758(long a)
{
    g_8C35BEB0 = a;
}

/* prints with the fixed font, in cells of 16 dots: x and y are cells */
long f_8C0C8774(long x, ...)
{
    va_list ap;
    char buf[128];
    char *fmt;
    long len;
    long i;
    long y;
    long x0;

    x0 = x;
    va_start(ap, x);
    y = va_arg(ap, long);
    fmt = va_arg(ap, char *);
    len = vsprintf(buf, fmt, ap);
    njSetTexture(&g_8C35BE94);
    njSetTextureNum(0);
    njPushMatrixEx();
    njDrawTexture2DExStart(1);
    for (i = 0; i < len; i++) {
        if (buf[i] == '\n') {
            y++;
            x = x0;
        } else {
            f_8C0C8CA8(x * 16, y * 16, buf[i]);
            x++;
        }
    }
    njDrawTexture2DExEnd();
    njPopMatrixEx();
    return len;
}

/* the same, scaled: x in cells, then s (the scale) and the step between characters */
long f_8C0C88E4(long x, ...)
{
    va_list ap;
    char buf[128];
    char *fmt;
    long len;
    long i;
    long y;
    long x16;
    long adv;
    float sc;

    x16 = x * 16;
    va_start(ap, x);
    y = va_arg(ap, long);
    sc = va_arg(ap, float);
    adv = va_arg(ap, long);
    fmt = va_arg(ap, char *);
    len = vsprintf(buf, fmt, ap);
    njSetTexture(&g_8C35BE94);
    njSetTextureNum(0);
    x = x16;
    njPushMatrixEx();
    njDrawTexture2DExStart(1);
    for (i = 0; i < len; i++) {
        if (buf[i] == '\n') {
            y++;
            x = x16;
        } else {
            f_8C0C8F68(x, y * 16, buf[i], sc);
            x += adv;
        }
    }
    njDrawTexture2DExEnd();
    njPopMatrixEx();
    return len;
}

/* the same in dots: x and y on the screen, a new line 16 dots down */
long f_8C0C8ACC(long x, ...)
{
    va_list ap;
    char buf[128];
    char *fmt;
    long len;
    long i;
    long y;
    long x0;
    long adv;
    float sc;

    x0 = x;
    va_start(ap, x);
    y = va_arg(ap, long);
    sc = va_arg(ap, float);
    adv = va_arg(ap, long);
    fmt = va_arg(ap, char *);
    len = vsprintf(buf, fmt, ap);
    njSetTexture(&g_8C35BE94);
    njSetTextureNum(0);
    x = x0;
    njPushMatrixEx();
    njDrawTexture2DExStart(1);
    for (i = 0; i < len; i++) {
        if (buf[i] == '\n') {
            y += 16;
            x = x0;
        } else {
            f_8C0C8F68(x, y, buf[i], sc);
            x += adv;
        }
    }
    njDrawTexture2DExEnd();
    njPopMatrixEx();
    return len;
}

/* one character of the fixed font (16 by 16 dots, 16 to a row of fix.pvr) at x, y */
void f_8C0C8CA8(long x, long y, char c)
{
    long cu;
    long cv;
    long i;
    VTX v[4];
    float m[16];
    float in[3];
    float out[3];

    c -= 32;
    cu = (c & 15) * 16;
    cv = (c >> 4) * 16;
    v[0].x = x;
    v[0].y = y;
    v[0].z = 17.0f;
    v[0].u = cu / 512.0f;
    v[0].v = cv / 512.0f;
    v[0].col = g_8C35BEB0;
    v[1].x = x;
    v[1].y = y + 16;
    v[1].z = 17.0f;
    v[1].u = cu / 512.0f;
    v[1].v = (cv + 16) / 512.0f;
    v[1].col = g_8C35BEB0;
    v[2].x = x + 16;
    v[2].y = y;
    v[2].z = 17.0f;
    v[2].u = (cu + 16) / 512.0f;
    v[2].v = cv / 512.0f;
    v[2].col = g_8C35BEB0;
    v[3].x = x + 16;
    v[3].y = y + 16;
    v[3].z = 17.0f;
    v[3].u = (cu + 16) / 512.0f;
    v[3].v = (cv + 16) / 512.0f;
    v[3].col = g_8C35BEB0;
    for (i = 0; i < 4; i++) {
        in[0] = v[i].x;
        in[1] = v[i].y;
        in[2] = v[i].z;
        njUnitMatrix(m);
        njScale(m, 1.0f, 1.0f, 1.0f);
        njCalcPoint(m, in, out);
        v[i].x = out[0];
        v[i].y = out[1];
        v[i].z = out[2];
    }
    njDrawTexture2DExSetData(v, 4);
}

/* the same at depth z */
void f_8C0C8F68(long x, long y, char c, float z)
{
    long cu;
    long cv;
    long i;
    VTX v[4];
    float m[16];
    float in[3];
    float out[3];

    c -= 32;
    cu = (c & 15) * 16;
    cv = (c >> 4) * 16;
    v[0].x = x;
    v[0].y = y;
    v[0].z = z;
    v[0].u = cu / 512.0f;
    v[0].v = cv / 512.0f;
    v[0].col = g_8C35BEB0;
    v[1].x = x;
    v[1].y = y + 16;
    v[1].z = z;
    v[1].u = cu / 512.0f;
    v[1].v = (cv + 16) / 512.0f;
    v[1].col = g_8C35BEB0;
    v[2].x = x + 16;
    v[2].y = y;
    v[2].z = z;
    v[2].u = (cu + 16) / 512.0f;
    v[2].v = cv / 512.0f;
    v[2].col = g_8C35BEB0;
    v[3].x = x + 16;
    v[3].y = y + 16;
    v[3].z = z;
    v[3].u = (cu + 16) / 512.0f;
    v[3].v = (cv + 16) / 512.0f;
    v[3].col = g_8C35BEB0;
    for (i = 0; i < 4; i++) {
        in[0] = v[i].x;
        in[1] = v[i].y;
        in[2] = v[i].z;
        njUnitMatrix(m);
        njScale(m, 1.0f, 1.0f, 1.0f);
        njCalcPoint(m, in, out);
        v[i].x = out[0];
        v[i].y = out[1];
        v[i].z = out[2];
    }
    njDrawTexture2DExSetData(v, 4);
}

/* draws the part (u, v)-(w, h) of the message font's texture (ts dots wide) at x, y */
void f_8C0C9230(long x, long y, long u, long v, long w, long h, long z, long ts)
{
    long u1;
    long u2;
    long i;
    VTX q[4];
    float m[16];
    float in[3];
    float out[3];

    njSetTexture(&g_8C35BEE0);
    njSetTextureNum(0);
    njTextureFilterMode(0);
    njPushMatrixEx();
    q[0].x = x;
    q[0].y = y;
    q[0].z = z;
    q[0].u = (float)u / ts;
    q[0].v = (float)v / ts;
    q[0].col = g_8C35BEB0;
    q[1].x = x;
    q[1].y = y - v + h;
    q[1].z = z;
    q[1].u = (float)u / ts;
    q[1].v = (float)h / ts;
    q[1].col = g_8C35BEB0;
    q[2].x = x - u + w;
    q[2].y = y;
    q[2].z = z;
    q[2].u = (float)w / ts;
    q[2].v = (float)v / ts;
    q[2].col = g_8C35BEB0;
    q[3].x = x - u + w;
    q[3].y = y - v + h;
    q[3].z = z;
    q[3].u = (float)w / ts;
    q[3].v = (float)h / ts;
    q[3].col = g_8C35BEB0;
    for (i = 0; i < 4; i++) {
        in[0] = q[i].x;
        in[1] = q[i].y;
        in[2] = q[i].z;
        njUnitMatrix(m);
        njScale(m, 1.0f, 1.0f, 1.0f);
        njCalcPoint(m, in, out);
        q[i].x = out[0];
        q[i].y = out[1];
        q[i].z = out[2];
    }
    njDrawTexture2DExStart(1);
    njDrawTexture2DExSetData(q, 4);
    njDrawTexture2DExEnd();
    njPopMatrixEx();
}

/* starts loading the message font */
void f_8C0C9590(void)
{
    TASK *n;
    unsigned char *p;
    unsigned char i;

    g_8C35BEA8 = 15.0f;
    g_8C12EDA4 = 0;
    for (i = 0; i < 4; i++) {
        g_8C35BEF4[i] = 0;
    }
    n = f_8C079918((long)f_8C0C9634, "MES FONT LOAD", 4, 3, 0);
    if (n) {
        p = n->work;
        p[1] = 0;
        p[0] = 0;
    } else {
        g_8C12EDA4 = -1;
    }
}

/* the task that loads the message font, a step each frame: the texture (font24.lz or
 * font24s.lz), then its cut table */
void f_8C0C9634(TASK *t)
{
    LOADER *p;
    FONT *f;
    SETTINGS *s;
    SCREEN *k;
    long u[3];                  /* never used; the ROM's frame has them */

    k = &g_8C369EA0;
    p = t->work;
    f = &g_8C35BE7C;
    switch (p->b1) {
    case 0:
        s = &g_8C369E10;
        if (s->b4 == 0) {
            p->b1 = 32;
        } else {
            p->b1 = 48;
        }
        break;
    case 32:
        f_8C0A9CB8();
        g_8C35BEAC = 0;
        g_8C12ED94 = 0;
        g_8C12ED98 = 0;
        p->b1 = 33;
    case 33:
        g_8C35BEAC = f_8C0C9AB0("font24.lz", 0);
        if (g_8C35BEAC == 1) {
            p->b1 = 34;
        }
        break;
    case 34:
        f_8C0A9CB8();
        g_8C35BEAD = 0;
        g_8C12ED9C = 0;
        g_8C12EDA0 = 0;
        g_8C35BE9C = 0;
        *(&p->b1) = 35;
    case 35:
        g_8C35BEAD = f_8C0C9B82(&g_8C35BEE0, 6, 16, 0);
        if (g_8C35BEAD == 1) {
            g_8C35BEF4[0] = g_8C12ED98;
            g_8C12ED98 = 0;
            syFree(g_8C35BEF4[0]);
            g_8C35BEF4[0] = 0;
            njSetTexture(&g_8C35BEE0);
            njSetPaletteBankNum(0, 6);
            p->b1 = 64;
        }
        break;
    case 48:
        f_8C0A9CB8();
        g_8C35BEAC = 0;
        g_8C12ED94 = 0;
        g_8C12ED98 = 0;
        p->b1 = 49;
    case 49:
        g_8C35BEAC = f_8C0C9AB0("font24s.lz", 0);
        if (g_8C35BEAC == 1) {
            p->b1 = 50;
        }
        break;
    case 50:
        f_8C0A9CB8();
        g_8C35BEAD = 0;
        g_8C12ED9C = 0;
        g_8C12EDA0 = 0;
        g_8C35BE9C = 0;
        *(&p->b1) = 51;
    case 51:
        g_8C35BEAD = f_8C0C9B82(&g_8C35BEE0, 6, 16, 0);
        if (g_8C35BEAD == 1) {
            g_8C35BEF4[0] = g_8C12ED98;
            g_8C12ED98 = 0;
            syFree(g_8C35BEF4[0]);
            g_8C35BEF4[0] = 0;
            njSetTexture(&g_8C35BEE0);
            njSetPaletteBankNum(0, 6);
            p->b1 = 80;
        }
        break;
    case 64:
        f_8C0A9CB8();
        g_8C35BEAC = 0;
        g_8C12ED94 = 0;
        g_8C12ED98 = 0;
        p->b1 = 65;
    case 65:
        g_8C35BEAC = f_8C0C9AB0("fontcut24.bin", 1);
        if (g_8C35BEAC == 1) {
            f->cut = g_8C12ED94;
            g_8C12ED94 = 0;
            f->f0 = 4.0f;
            f->b8 = 0;
            f->l4 = 1;
            g_8C12EDA4 = 1;
            f_8C079A54(t);
        }
        break;
    case 80:
        f_8C0A9CB8();
        g_8C35BEAC = 0;
        g_8C12ED94 = 0;
        g_8C12ED98 = 0;
        p->b1 = 81;
    case 81:
        g_8C35BEAC = f_8C0C9AB0("fontcut24s.bin", 1);
        if (g_8C35BEAC == 1) {
            f->cut = g_8C12ED94;
            g_8C12ED94 = 0;
            f->f0 = 4.0f;
            f->b8 = 0;
            f->l4 = 1;
            g_8C12EDA4 = 1;
            f_8C079A54(t);
        }
        break;
    }
}

/* starts loading message file k */
void f_8C0C99A0(char k)
{
    long u0;
    LOADER *p;
    long u1;

    g_8C12EDA4 = 0;
    p = f_8C079918((long)f_8C0C99F4, "MES DATA LOAD", 4, 3, 0)->work;
    p->b1 = 0;
    p->b0 = 0;
    p->b2 = k;
}

void f_8C0C99F4(TASK *t)
{
    LOADER *p;
    FONT *f;
    SETTINGS *s;
    SCREEN *k;
    long u[2];
    char *name;

    k = &g_8C369EA0;
    p = t->work;
    f = &g_8C35BE7C;
    switch (p->b1) {
    case 0:
        f_8C0A9CB8();
        g_8C35BEAC = 0;
        g_8C12ED94 = 0;
        g_8C12ED98 = 0;
        p->b1 = 1;
    case 1:
        name = f_8C0C9EEC(p->b2);
        g_8C35BEAC = f_8C0C9AB0(name, 1);
        if (g_8C35BEAC == 1) {
            g_8C35BE7C.tbl = g_8C12ED94;
            g_8C12ED94 = 0;
            g_8C35BE7C.p20 = g_8C35BE7C.tbl;
            g_8C12EDA4 = 1;
            f_8C079A54(t);
        }
    }
}

/* reads a file in steps: 1 once it is in (unpacked unless kind is 1) */
char f_8C0C9AB0(char *name, char kind)
{
    char r;
    char x;

    x = 0;
    r = f_8C0A9D9C(0, 0);
    if (r == -1) {
        g_8C12ED94 = 0;
        g_8C12ED98 = 0;
        f_8C0AA340(name, g_8C35A398, &g_8C12ED94);
    }
    r = f_8C0A9D9C(0, 0);
    if (r == -6) {
        if (kind == 0) {
            if (f_8C0ED4F4(g_8C12ED94, &g_8C12ED98, 10000)) {
                f_8C0A9CB8();
                if (g_8C12ED94) {
                    syFree(g_8C12ED94);
                    g_8C12ED94 = 0;
                }
                return 1;
            }
        } else {
            f_8C0A9CB8();
            return 1;
        }
    }
    return 0;
}

char f_8C0C9B82(NJS_TEXLIST *tl, char bank, long n, long a)
{
    long u;

    if (f_8C0A9D9C(0, 0) == -1) {
        if (f_8C0C9C20((PVRH *)g_8C12ED98, tl, bank, n, a)) {
            return 1;
        }
    }
    return 0;
}

/* 0 while the messages load, 1 once they are in, -1 on an error */
char f_8C0C9BE6(void)
{
    char r;

    switch (g_8C12EDA4) {
    case 0:
        r = 0;
        break;
    case 1:
        r = 1;
        break;
    default:
        r = -1;
    }
    return r;
}

/* makes the font's texture list from its file: one texture per tile, then asks for them to be
 * loaded; returns the texture names, or 0 */
long f_8C0C9C20(PVRH *h, NJS_TEXLIST *tl, char bank, long n, long a)
{
    unsigned long i;
    unsigned long size;
    long attr;
    char *ptr;
    unsigned long cnt;
    long r;

    if (g_8C35BE9C == 0) {
        g_8C35BE9C = 1;
        if (!g_8C12EDA0) {
            g_8C12EDA0 = syMalloc(h->b20 * h->b21 * 12);
        }
        if (!g_8C12ED9C) {
            g_8C12ED9C = syMalloc(h->b20 * h->b21 * 36);
        }
        if (g_8C12EDA0) {
        f_8C0DE6C2(h, bank, 0);
        tl->textures = g_8C12EDA0;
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
            ptr = (char *)h + h->l12 + size * i;
            njSetTextureInfo((char *)g_8C12ED9C + i * 36, ptr, attr, h->w16, h->w18);
            njSetTextureName((NJS_TEXNAME *)g_8C12EDA0 + i, (char *)g_8C12ED9C + i * 36, (long)i + n + a, 0x40800000);
            if (h->w22) {
            }
        }
        } else {
            return 0;
        }
    }
    r = 0;
    while ((cnt = f_8C095064()) < 14) {
        r = nuLoadTextureReq(tl);
        if (r == -1) {
            r = nuLoadTextureReq(tl);
        }
        if (r == 1) {
            break;
        }
    }
    if (!r) {
        return 0;
    } else if (g_8C12ED9C) {
        syFree(g_8C12ED9C);
        g_8C12ED9C = 0;
    }
    return (long)g_8C12EDA0;
}

/* the name of message file k in the game's language */
char *f_8C0C9EEC(unsigned char k)
{
    SETTINGS *s;
    char *r;

l1:
    s = &g_8C369E10;
    switch (s->b4) {
    case 0:
        r = g_8C12EDA8[k].j;
        break;
    case 1:
        r = g_8C12EDA8[k].e;
        break;
    case 2:
        r = g_8C12EDA8[k].s;
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    default:
        r = g_8C12EDA8[k].e;
        break;
    }
    return r;
}

void f_8C0C9F94(float z)
{
    g_8C35BEA8 = z;
}

/* the data */
void *g_8C12ED94 = 0;
void *g_8C12ED98 = 0;
void *g_8C12ED9C = 0;
void *g_8C12EDA0 = 0;
char g_8C12EDA4 = 0;
MESNAME g_8C12EDA8[] = {
    { "meswine.mes", "meswinj.mes", "meswins.mes" },
    { "ed_mes_e.mes", "ed_mes_j.mes", "ed_mes_s.mes" }
};
NJS_PVPDATA g_8C12EDC0 = { g_8C35BEC0, 0, 0, 0, 16 };
SPRRECT g_8C12EDCC[47] = {
    { 0, 64, 16, 16 }, { 16, 64, 16, 16 }, { 32, 64, 16, 16 }, { 0, 80, 16, 16 },
    { 16, 80, 16, 16 }, { 32, 80, 16, 16 }, { 48, 80, 16, 16 }, { 64, 80, 16, 16 },
    { 80, 80, 16, 16 }, { 96, 80, 16, 16 }, { 112, 80, 16, 16 }, { 0, 96, 96, 24 },
    { 104, 96, 72, 24 }, { 184, 96, 40, 24 }, { 144, 120, 48, 24 }, { 232, 96, 16, 24 },
    { 0, 120, 136, 24 }, { 0, 144, 104, 24 }, { 112, 144, 104, 24 }, { 0, 168, 88, 24 },
    { 0, 192, 16, 24 }, { 16, 192, 16, 24 }, { 32, 192, 16, 24 }, { 48, 192, 16, 24 },
    { 64, 192, 16, 24 }, { 80, 192, 16, 24 }, { 96, 192, 16, 24 }, { 112, 192, 16, 24 },
    { 128, 192, 16, 24 }, { 144, 192, 16, 24 }, { 0, 224, 72, 16 }, { 72, 224, 16, 16 },
    { 88, 224, 16, 16 }, { 104, 224, 16, 16 }, { 120, 224, 16, 16 }, { 136, 224, 16, 16 },
    { 152, 224, 16, 16 }, { 168, 224, 16, 16 }, { 184, 224, 16, 16 }, { 200, 224, 16, 16 },
    { 216, 224, 16, 16 }, { 232, 224, 16, 16 }, { 136, 72, 80, 24 }, { 88, 168, 128, 24 },
    { 160, 192, 88, 24 }, { 0, 240, 16, 16 }, { 0, 384, 104, 16 }
};
NJS_TEXNAME g_8C12EF44[1] = { { "font24.pvr", 1, 16 } };
NJS_TEXNAME g_8C12EF50[1] = { { "font24s.pvr", 1, 16 } };
NJS_TEXLIST g_8C12EF5C = { g_8C12EF44, 1 };
NJS_PVPDATA g_8C12EF64 = { g_8C35BF04, 0, 0, 0, 0 };
unsigned long g_8C12EF70[] = {
    0xFF000000, 0xFF0000FF, 0xFF00FF00, 0xFF00FFFF, 0xFFFF0000, 0xFFFF00FF, 0xFFFFFF00,
    0xFFFFFFFF, 0xCFFFFFFF, 0x9FFFFFFF, 0x6FFFFFFF, 0x3FFFFFFF
};
float g_8C12EFA0[4] = { 1.0f, -1.0f, 0.0f, 0.0f };
NJS_PVPDATA g_8C12EFB0 = { g_8C35BF28, 0, 0, 0, 0 };
