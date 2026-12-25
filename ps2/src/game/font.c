/* font.c - the message font: its palette and texture, the cut tables, the message files
 * From kofxi-atomiswave's src/game/font.c, the same game on another board. */
#include "game/kofxi.h"
#include "game/lib.h"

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
    int l4;                    /* 4 */
    unsigned char b8;           /* 8 */
    char unk9[3];
    struct CUT *cut;            /* 12: the cut table (fontcut24.bin) */
    unsigned int *tbl;         /* 16: the messages: offsets into this file */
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
    int unk[4];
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
    unsigned int l184;         /* 184 */
} WAITER;

/* a message window's work area */
typedef struct {
    short w0;                   /* 0: x */
    short w2;                   /* 2: y */
    short w4;                   /* 4 */
    short w6;                   /* 6 */
    short w8;                   /* 8 */
    short w10;                  /* 10 */
    int l12;                   /* 12 */
    int l16;                   /* 16 */
    int l20;                   /* 20 */
    int l24;                   /* 24 */
    unsigned char b28;          /* 28 */
    char b29;                   /* 29 */
    short w30;                  /* 30 */
    short w32;                  /* 32 */
    short w34;                  /* 34 */
    short w36;                  /* 36 */
    short w38;                  /* 38: the message */
    int l40;                   /* 40 */
    float f44;                  /* 44 */
    short w48;                  /* 48 */
    short clip[4];              /* 50: the window's clip: x, y, width, height */
    short w58;                  /* 58 */
    GLYPH glyph[1];             /* 60 */
} MESSW;

/* the header of the font's texture file: the characters as tiles of one image */
typedef struct PVRH {
    char unk0[12];
    int l12;                   /* 12: where the pixels start */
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
    int l12;                   /* 12: the speed */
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
    unsigned int col;
} VTX;

/* the screen's state flags */
typedef struct {
    unsigned int l0;           /* 0 */
} SCREEN;

int nuLoadPaletteFile(char *name, NJS_PVPDATA *pvp);
void njSetPaletteMode(unsigned int mode);
void njSetPaletteData(int offset, int count, void *data);
int njSetTexture(NJS_TEXLIST *tl);
void njSetPaletteBankNum(unsigned int bank, int n);
int nuLoadTexture(NJS_TEXLIST *tl);
unsigned int syTmrGetCount(void);
unsigned int syTmrDiffCount(unsigned int a, unsigned int b);
unsigned int syTmrCountToMicro(unsigned int c);
void *f_8C0DDFFC(char *name);
void func_00197F80(void);
void nuLoadTextureReqStop(void);
void syFree(void *p);
void njReleaseTexture(NJS_TEXLIST *tl);
void syMallocStat(int *total, int *largest);
void func_00155DA0(void (*func)(TASK *t), TASK *t);
void func_0019AED0(TASK *t);
void f_8C0C7FD4(TASK *t, int i);
void njSetTextureNum(unsigned int n);
void njTextureFilterMode(int mode);
void njPushMatrixEx(void);
void njPopMatrixEx(void);
void func_00155CA0(TASK *t);
TASK *func_00155B50(int func, const char *name, int prio, int size, TASK *parent);
void njSetTextureName(NJS_TEXNAME *texname, void *addr, unsigned int globalIndex, unsigned int attr);
void f_8C0C854C(TASK *t);
void f_8C0C85EC(TASK *t);
void f_8C0C8658(TASK *t);
void func_0019B800(int a);
void func_0019BA00(TASK *t);
void func_00197FF0(void);
char func_0019BF50(char *name, unsigned char kind);
char func_0019C060(NJS_TEXLIST *tl, char bank, int n, int a);
void func_0019BE70(TASK *t);
char *func_0019C400(unsigned char k);
char func_00198080(int a, int b);
void func_00198140(char *name, char *buf, void **out);
int func_00199510(void *src, void **dst, int n);
int func_0019C130(struct PVRH *h, NJS_TEXLIST *tl, char bank, int n, int a);
void *syMalloc(int size);
void func_001785D0(struct PVRH *h, char bank, int a);
void njSetTextureInfo(void *info, void *tex, int attr, int w, int h);
int nuLoadTextureReq(NJS_TEXLIST *tl);
double func_001A04B0(void);
int vsprintf(char *buf, const char *fmt, va_list ap);
void f_8C0C8CA8(int x, int y, char c);
void f_8C0C8F68(int x, int y, char c, float z);
void njUnitMatrix(float *m);
void njScale(float *m, float sx, float sy, float sz);
void njCalcPoint(float *m, float *ps, float *pd);
float njRoundOff(float n);
int rand(void);
void njDrawTexture2DExStart(int trans);
void njDrawTexture2DExSetData(void *p, int n);
void njDrawTexture2DExEnd(void);

extern NJS_TEXNAME g_8C12EF44[1];
extern NJS_TEXNAME g_8C12EF50[1];
extern NJS_TEXLIST g_8C12EF5C;
extern NJS_PVPDATA g_8C12EF64;
extern SETTINGS D_0092F35B_2;
extern SCREEN D_009BAE00;
extern char D_009BD4F8;
extern void *D_009BD4F0;
extern char D_009BD430[];
extern MESNAME D_00366090[];
extern void *D_009BD4D8;
extern void *D_009BD4E0;
extern void *D_009BD4E8;
extern NJS_PVPDATA D_003660A8;
extern unsigned int g_8C12EF70[];
extern float g_8C12EFA0[4];

/* the file's variables, in the order they have in RAM (8C35BE7C-8C35C128) */
FONT D_009BD500;
NJS_TEXLIST D_009BD538;
unsigned char D_009BD578;
float D_009BD580_2;
char D_009BD570;
char D_009BD568;
int D_009BD560;
NJS_TEXNAME g_8C35BEB4;
char D_009BD540[32];
NJS_TEXLIST D_009BD530_2;
void *D_009BD520[4];

void func_0031C880(int font, int n, TASK *t, float z);
extern struct { int unk0[2]; int l8; } *D_009BD530;
extern float D_009BD580;

void func_0031EF60(int x, int y, char *text);

/* frees what the font and the message files took */
void func_0019ACB0(void)
{
    FONT *f;
    SCREEN *k;

    k = &D_009BAE00;
    func_00197F80();
    nuLoadTextureReqStop();
    f = &D_009BD500;
    if (f->cut) {
        syFree(f->cut);
        f->cut = 0;
    }
    if (D_009BD530_2.textures) {
        njReleaseTexture(&D_009BD530_2);
        syFree(D_009BD530_2.textures);
        D_009BD530_2.textures = 0;
        D_009BD530_2.nbTexture = 0;
    }
    if (D_009BD520[0]) {
        syFree(D_009BD520[0]);
        D_009BD520[0] = 0;
    }
    if (D_009BD4D8) {
        syFree(D_009BD4D8);
        D_009BD4D8 = 0;
    }
    if (D_009BD4E0) {
        syFree(D_009BD4E0);
        D_009BD4E0 = 0;
    }
    if (D_009BD4E8) {
        syFree(D_009BD4E8);
        D_009BD4E8 = 0;
    }
}

void func_0019ADB0(void)
{
    FONT *f;

    f = &D_009BD500;
    if (f->p20) {
        syFree(f->p20);
        f->p20 = 0;
    }
}

/* a message window starts */
void func_0019ADF0(TASK *t)
{
    MESSW *w;
    FONT *f;
    SCREEN *k;
    CUT *c;
    int u;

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
    f = &D_009BD500;
    c = f->cut;
    if (c->w4 != 24) {
        w->w30 >>= 1;
        w->w34 >>= 1;
    }
    k = &D_009BAE00;
    k->l0 &= ~0x8000;
    k->l0 &= ~0x80000000;
    k->l0 &= ~0x80000000;
    func_00155DA0(func_0019AED0, t);
}

/* a message window each frame: reads its text up to the next pause, then draws it */
void func_0019AED0(TASK *t)
{
    MESSW *w;
    GLYPH *ch;
    int i;
    int gone;
    unsigned short *msg;
    CUT *cut;
    FONT *f;
    WAITER *wt;
    unsigned int *tbl;
    SCREEN *k;
    int go;
    short j;
    short width;
    unsigned short code;
    unsigned short n;

    w = t->work;
    f = &D_009BD500;
    k = &D_009BAE00;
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
                w->b28 = ch->code;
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
    func_0031C880(D_009BD530->l8, w->l40, t, D_009BD580);
    gone = 0;
    if (w->l12) {
        if (w->l12 > 0) {
            if (w->w0 + (w->l12 >> 16) > w->clip[0] + w->clip[2] + w->w48) {
                gone = 1;
            }
        } else {
            if (w->w0 + (w->l12 >> 16) < w->clip[0] - w->w48) {
                gone = 1;
            }
        }
    }
    if (w->l16) {
        if (w->l16 > 0) {
            if (w->w2 + (w->l16 >> 16) > w->clip[1] + w->clip[3]) {
                gone = 1;
            }
        } else {
            if (w->w2 + (w->l16 >> 16) < w->clip[1] - w->w48) {
                gone = 1;
            }
        }
    }
    if (gone) {
        func_00155CA0(t);
    }
    w->l12 += w->l20;
    w->l16 += w->l24;
}

void func_00312930(void);
/* loads the fixed font (fix.pvr) */
int func_0019B760(void)
{
    int r;
    func_00312930();
    return r;
}

int func_0019B790(void)
{
    int r;

    r = nuLoadPaletteFile("fix.pvp", &D_003660A8);
    njSetPaletteMode(D_003660A8.mode);
    njSetPaletteData(0, D_003660A8.count, D_009BD540);
    func_0019B800(-1);
    return r;
}

#ifdef NON_MATCHING
/* probably 0x350940, not matching yet */
void f_8C0C8748(void)
{
    njReleaseTexture(&D_009BD538);
}
#endif

void func_0019B800(int a)
{
    D_009BD560 = a;
}

/* prints with the fixed font, in cells of 16 dots: x and y are cells */
int func_0019B810(int x, ...)
{
    char buf[128];
    va_list ap;
    char *f;
    int n;
    int y;
    va_start(ap, x);
    y = va_arg(ap, int);
    f = va_arg(ap, char *);
    n = vsprintf(buf, f, ap);
    func_0031EF60(x, y, buf);
    return n;
}

/* the same, scaled: x in cells, then s (the scale) and the step between characters */
int func_0019B8C0(int x, ...)
{
    char buf[128];
    va_list ap;
    char *f;
    int n;
    int y;
    va_start(ap, x);
    y = va_arg(ap, int);
    va_arg(ap, int);
    va_arg(ap, int);
    f = va_arg(ap, char *);
    n = vsprintf(buf, f, ap);
    func_0031EF60(x, y, buf);
    return n;
}

/* starts loading the message font */
void func_0019B970(void)
{
    TASK *n;
    unsigned char *p;
    unsigned char i;

    D_009BD580_2 = 15.0f;
    D_009BD4F8 = 0;
    for (i = 0; i < 4; i++) {
        D_009BD520[i] = 0;
    }
    n = func_00155B50((int)func_0019BA00, "MES FONT LOAD", 4, 3, 0);
    if (n) {
        p = n->work;
        p[1] = 0;
        p[0] = 0;
    } else {
        D_009BD4F8 = -1;
    }
}

/* the task that loads the message font, a step each frame: the texture (font24.lz or
 * font24s.lz), then its cut table */
void func_0019BA00(TASK *t)
{
    LOADER *p;
    FONT *f;
    SETTINGS *s;
    SCREEN *k;
    int u[3];
    k = &D_009BAE00;
    p = t->work;
    f = &D_009BD500;
    switch (p->b1) {
    case 0:
        s = &D_0092F35B_2;
        if (s->b4 == 0) {
            p->b1 = 32;
        } else {
            p->b1 = 48;
        }
        break;

    case 32:
        func_00197FF0();
        D_009BD570 = 0;
        D_009BD4D8 = 0;
        D_009BD4E0 = 0;
        p->b1 = 33;

    case 33:
        D_009BD570 = func_0019BF50("FONT24.LZ", 0);
        if (D_009BD570 == 1) {
            p->b1 = 34;
        }
        break;

    case 34:
        func_00197FF0();
        D_009BD568 = 0;
        D_009BD4E8 = 0;
        D_009BD4F0 = 0;
        D_009BD578 = 0;
        *(&p->b1) = 35;

    case 35:
        D_009BD568 = func_0019C060(&D_009BD530_2, 6, 16, 0);
        if (D_009BD568 == 1) {
            D_009BD520[0] = D_009BD4E0;
            D_009BD4E0 = 0;
            njSetTexture(&D_009BD530_2);
            njSetPaletteBankNum(0, 6);
            p->b1 = 64;
        }
        break;

    case 48:
        func_00197FF0();
        D_009BD570 = 0;
        D_009BD4D8 = 0;
        D_009BD4E0 = 0;
        p->b1 = 49;

    case 49:
        D_009BD570 = func_0019BF50("font24s.lz", 0);
        if (D_009BD570 == 1) {
            p->b1 = 50;
        }
        break;

    case 50:
        func_00197FF0();
        D_009BD568 = 0;
        D_009BD4E8 = 0;
        D_009BD4F0 = 0;
        D_009BD578 = 0;
        *(&p->b1) = 51;

    case 51:
        D_009BD568 = func_0019C060(&D_009BD530_2, 6, 16, 0);
        if (D_009BD568 == 1) {
            D_009BD520[0] = D_009BD4E0;
            D_009BD4E0 = 0;
#ifndef KOFXI_PORT      /* the letters are still drawn from there (Vans): freed with the task, as the Japanese ones */
            syFree(D_009BD520[0]);
            D_009BD520[0] = 0;
#endif
            njSetTexture(&D_009BD530_2);
            njSetPaletteBankNum(0, 6);
            p->b1 = 80;
        }
        break;

    case 64:
        func_00197FF0();
        D_009BD570 = 0;
        D_009BD4D8 = 0;
        D_009BD4E0 = 0;
        p->b1 = 65;

    case 65:
        D_009BD570 = func_0019BF50("FONTCUT.BIN", 1);
        if (D_009BD570 == 1) {
            f->cut = D_009BD4D8;
            D_009BD4D8 = 0;
            f->f0 = 4.0f;
            f->b8 = 0;
            f->l4 = 1;
            D_009BD4F8 = 1;
            func_00155CA0(t);
        }
        break;

    case 80:
        func_00197FF0();
        D_009BD570 = 0;
        D_009BD4D8 = 0;
        D_009BD4E0 = 0;
        p->b1 = 81;

    case 81:
        D_009BD570 = func_0019BF50("", 1);
        if (D_009BD570 == 1) {
            f->cut = D_009BD4D8;
            D_009BD4D8 = 0;
            f->f0 = 4.0f;
            f->b8 = 0;
            f->l4 = 1;
            D_009BD4F8 = 1;
            func_00155CA0(t);
        }
        break;
    }
}

/* starts loading message file k */
void func_0019BE10(char k)
{
    int u0;
    LOADER *p;
    int u1;

    D_009BD4F8 = 0;
    p = func_00155B50((int)func_0019BE70, "MES DATA LOAD", 4, 3, 0)->work;
    p->b1 = 0;
    p->b0 = 0;
    p->b2 = k;
}

void func_0019BE70(TASK *t)
{
    LOADER *p;
    FONT *f;
    SETTINGS *s;
    SCREEN *k;
    int u[2];
    char *name;

    k = &D_009BAE00;
    p = t->work;
    f = &D_009BD500;
    switch (p->b1) {
    case 0:
        func_00197FF0();
        D_009BD570 = 0;
        D_009BD4D8 = 0;
        D_009BD4E0 = 0;
        p->b1 = 1;
    case 1:
        name = func_0019C400(p->b2);
        D_009BD570 = func_0019BF50(name, 1);
        if (D_009BD570 == 1) {
            D_009BD500.tbl = D_009BD4D8;
            D_009BD4D8 = 0;
            D_009BD500.p20 = D_009BD500.tbl;
            D_009BD4F8 = 1;
            func_00155CA0(t);
        }
    }
}

/* reads a file in steps: 1 once it is in (unpacked unless kind is 1) */
char func_0019BF50(char *name, unsigned char kind)
{
    char r;
    char x;

    x = 0;
    r = func_00198080(0, 0);
    if (r == -1) {
        D_009BD4D8 = 0;
        D_009BD4E0 = 0;
        func_00198140(name, D_009BD430, &D_009BD4D8);
    }
    r = func_00198080(0, 0);
    if (r == -6) {
        if (kind == 0) {
            if (func_00199510(D_009BD4D8, &D_009BD4E0, 10000)) {
                func_00197FF0();
                if (D_009BD4D8) {
                    syFree(D_009BD4D8);
                    D_009BD4D8 = 0;
                }
                return 1;
            }
        } else {
            func_00197FF0();
            return 1;
        }
    }
    return 0;
}

char func_0019C060(NJS_TEXLIST *tl, char bank, int n, int a)
{
    int u;

    if (func_00198080(0, 0) == -1) {
        if (func_0019C130((PVRH *)D_009BD4E0, tl, bank, n, a)) {
            return 1;
        }
    }
    return 0;
}

/* makes the font's texture list from its file: one texture per tile, then asks for them to be
 * loaded; returns the texture names, or 0 */
int func_0019C130(PVRH *h, NJS_TEXLIST *tl, char bank, int n, int a)
{
    unsigned int i;
    unsigned int size;
    int attr;
    char *ptr;
    int cnt;
    int r;

    if (D_009BD578 == 0) {
        D_009BD578 = 1;
        if (!D_009BD4F0) {
            D_009BD4F0 = syMalloc(h->b20 * 12 * h->b21);
        }
        if (!D_009BD4E8) {
            D_009BD4E8 = syMalloc(h->b20 * 36 * h->b21);
        }
        if (D_009BD4F0) {
        func_001785D0(h, bank, 0);
        tl->textures = D_009BD4F0;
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
            njSetTextureInfo((char *)D_009BD4E8 + i * 36, ptr, attr, h->w16, h->w18);
            njSetTextureName((NJS_TEXNAME *)D_009BD4F0 + i, (char *)D_009BD4E8 + i * 36, (int)i + (n + a), 0x40800000);
        }
        tl->textures->texaddr = (int)h;
        } else {
            return 0;
        }
    }
    r = 0;
    while ((unsigned int)func_001A04B0() < 14) {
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
    } else if (D_009BD4E8) {
        syFree(D_009BD4E8);
        D_009BD4E8 = 0;
    }
    return (int)D_009BD4F0;
}

/* the name of message file k in the game's language */
char *func_0019C400(unsigned char k)
{
    SETTINGS *s;
    char *r;

l1:
    s = &D_0092F35B_2;
    switch (s->b4) {
    case 0:
        r = D_00366090[k].j;
        break;
    case 1:
        r = D_00366090[k].e;
        break;
    case 2:
        r = D_00366090[k].s;
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    default:
        r = D_00366090[k].e;
        break;
    }
    return r;
}

void func_0019C4D0(float z)
{
    D_009BD580_2 = z;
}

/* the data */
void *D_009BD4D8 = 0;
void *D_009BD4E0 = 0;
void *D_009BD4E8 = 0;
void *D_009BD4F0 = 0;
char D_009BD4F8 = 0;
MESNAME D_00366090[] = {
    { "MESWINE.MES", "MESWINJ.MES", "MESWINS.MES" },
    { "ED_MES_E.MES", "ED_MES_J.MES", "ED_MES_S.MES" }
};
NJS_PVPDATA D_003660A8 = { D_009BD540, 0, 0, 0, 16 };
