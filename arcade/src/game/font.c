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
void *picture_read(char *name);
void file_slots_close(void);
void nuLoadTextureReqStop(void);
void syFree(void *p);
void njReleaseTexture(NJS_TEXLIST *tl);
void syMallocStat(long *total, long *largest);
void task_set(void (*func)(TASK *t), TASK *t);
void message_window_task(TASK *t);
void message_draw_character(TASK *t, long i);
void njSetTextureNum(unsigned long n);
void njTextureFilterMode(long mode);
void njPushMatrixEx(void);
void njPopMatrixEx(void);
void task_end(TASK *t);
TASK *task_start(long func, const char *name, long prio, long size, TASK *parent);
void njSetTextureName(NJS_TEXNAME *texname, void *addr, unsigned long globalIndex, unsigned long attr);
void message_scroll_line(TASK *t);
void message_scroll_wait(TASK *t);
void message_scroll_end(TASK *t);
void fixed_font_color(long a);
void message_font_task(TASK *t);
void file_slots_clear(void);
char file_load_step(char *name, char kind);
char message_font_textures(NJS_TEXLIST *tl, char bank, long n, long a);
void messages_task(TASK *t);
char *message_file_name(unsigned char k);
char file_slots_status(long a, long b);
void file_load(char *name, char *buf, void **out);
long unpack_in_time(void *src, void **dst, long n);
long message_font_make(struct PVRH *h, NJS_TEXLIST *tl, char bank, long n, long a);
void *syMalloc(long size);
void picture_palette(struct PVRH *h, char bank, long a);
void njSetTextureInfo(void *info, void *tex, long attr, long w, long h);
long nuLoadTextureReq(NJS_TEXLIST *tl);
float frame_time_ms(void);
long vsprintf(char *buf, const char *fmt, va_list ap);
void fixed_font_character(long x, long y, char c);
void fixed_font_character_depth(long x, long y, char c, float z);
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
extern NJS_TEXLIST g_font_textures;
extern NJS_PVPDATA g_8C12EF64;
extern SETTINGS g_game_settings;
extern SCREEN g_screen;
extern char g_messages_status;
extern void *g_message_font_infos;
extern char g_file_slots[];
extern MESNAME g_8C12EDA8[];
extern void *g_file_packed;
extern void *g_file_unpacked;
extern void *g_message_font_names;
extern NJS_PVPDATA g_8C12EDC0;
extern unsigned long g_8C12EF70[];
extern float g_8C12EFA0[4];

/* the file's variables, in the order they have in RAM (8C35BE7C-8C35C128) */
FONT g_font;
NJS_TEXLIST g_fixed_font;
char g_8C35BE9C;
long g_8C35BEA0;
long g_8C35BEA4;
float g_message_depth;
char g_message_step;
char g_message_font_step;
long g_fixed_font_color;
NJS_TEXNAME g_8C35BEB4;
char g_8C35BEC0[32];
NJS_TEXLIST g_message_font;
unsigned char g_8C35BEE8[12];           /* nothing refers to it */
void *g_message_font_files[4];
char g_8C35BF04[32];
unsigned long g_round_flags;
char g_8C35BF28[512];

/* loads the font: its palette into bank 96, its texture (Japanese or not) and its cut table */
void font_load(void)
{
    FONT *f;
    SETTINGS *s;
    unsigned long t0;
    unsigned long t1;
    unsigned long t;

    nuLoadPaletteFile("font.pvp", &g_8C12EF64);
    njSetPaletteMode(g_8C12EF64.mode);
    njSetPaletteData(96, g_8C12EF64.count, g_8C35BF04);
    s = &g_game_settings;
    if (s->b4 == 0) {
        g_font_textures.textures = g_8C12EF44;
    } else {
        g_font_textures.textures = g_8C12EF50;
    }
    g_font_textures.nbTexture = 1;
    t0 = syTmrGetCount();
    t1 = syTmrGetCount();
    t = syTmrDiffCount(t0, t1);
    t = syTmrCountToMicro(t);
    t = (float)t / 1000.0f;
    nuLoadTexture(&g_font_textures);
    njSetTexture(&g_font_textures);
    njSetPaletteBankNum(0, 6);
    f = &g_font;
    if (!s->b4) {
        f->cut = picture_read("fontcut24.bin");
    } else {
        f->cut = picture_read("fontcut24s.bin");
    }
    f->tbl = 0;
    f->f0 = 4.0f;
    f->b8 = 0;
    f->l4 = 1;
}

/* frees what the font and the message files took */
void fonts_free(void)
{
    FONT *f;
    SCREEN *k;

    k = &g_screen;
    file_slots_close();
    nuLoadTextureReqStop();
    f = &g_font;
    if (f->cut) {
        syFree(f->cut);
        f->cut = 0;
    }
    if (g_message_font.textures) {
        njReleaseTexture(&g_message_font);
        syFree(g_message_font.textures);
        g_message_font.textures = 0;
        g_message_font.nbTexture = 0;
    }
    if (g_message_font_files[0]) {
        syFree(g_message_font_files[0]);
        g_message_font_files[0] = 0;
    }
    if (g_file_packed) {
        syFree(g_file_packed);
        g_file_packed = 0;
    }
    if (g_file_unpacked) {
        syFree(g_file_unpacked);
        g_file_unpacked = 0;
    }
    if (g_message_font_names) {
        syFree(g_message_font_names);
        g_message_font_names = 0;
    }
}

void font_free(void)
{
    FONT *f;

    f = &g_font;
    if (f->p20) {
        syFree(f->p20);
        f->p20 = 0;
    }
}

/* a message window starts */
void message_window_start(TASK *t)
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
    f = &g_font;
    c = f->cut;
    if (c->w4 != 24) {
        w->w30 >>= 1;
        w->w34 >>= 1;
    }
    k = &g_screen;
    k->l0 &= ~0x8000;
    k->l0 &= ~0x80000000;
    k->l0 &= ~0x80000000;
    task_set(message_window_task, t);
}

/* the same for another kind of window */
void message_scroll_start(TASK *t)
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
    f = &g_font;
    c = f->cut;
    if (c->w4 != 24) {
        w->w30 >>= 1;
        w->w34 >>= 1;
    }
    k = &g_screen;
    k->l0 &= 0x7FFF7FFF;
    k->l0 &= ~0x80000000;
    task_set(message_window_task, t);
}

/* a message window each frame: reads its text up to the next pause, then draws it */
void message_window_task(TASK *t)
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
    f = &g_font;
    k = &g_screen;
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
    njSetTexture(&g_message_font);
    njSetTextureNum(0);
    njTextureFilterMode(0);
    njPushMatrixEx();
    for (i = 0; i != w->l40; i++) {
        message_draw_character(t, i);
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
        task_end(t);
    }
    w->l12 += w->l20;
    w->l16 += w->l24;
}

/* draws the window's character i as a textured quad */
void message_draw_character(TASK *t, long i)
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
    f = &g_font;
    ch = &w->glyph[i];
    c = f->cut;
    c = c + ch->code;
    p = &v[0];
    p->x = 0.0f;
    p->y = 0.0f;
    p->z = g_message_depth;
    p->u = c->w0 / 1024.0f;
    p->v = c->w2 / 1024.0f;
    p->col = g_8C12EF70[ch->b6];
    p = &v[1];
    p->x = 0.0f;
    p->y = w->w48;
    p->z = g_message_depth;
    p->u = v[0].u;
    p->v = (c->w2 + w->w48) / 1024.0f;
    p->col = g_8C12EF70[ch->b6];
    p = &v[2];
    p->x = c->w4;
    p->y = 0.0f;
    p->z = g_message_depth;
    p->u = (c->w0 + c->w4) / 1024.0f;
    p->v = v[0].v;
    p->col = g_8C12EF70[ch->b6];
    p = &v[3];
    p->x = v[2].x;
    p->y = w->w48;
    p->z = g_message_depth;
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
TASK *message_open(char kind, long prio, short msg, short x, short y, long speed, TASK *parent)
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

    k = &g_screen;
    k->l0 &= ~0x10000;
    switch (kind) {
    case 0:
    default:
        n = task_start((long)message_window_start, "", prio, 1596, parent);
        w = n->work;
        w->w0 = x;
        w->w2 = y;
        w->w38 = msg;
        break;
    case 1:
        n = task_start((long)message_scroll_line, "", prio, 20, parent);
        sc = n->work;
        sc->w6 = x;
        sc->w8 = y;
        sc->w4 = 0;
        sc->l12 = speed;
        u = fabsf((float)speed);
        sc->w16 = 0x180000 / u;
        sc->w18 = sc->w16;
        j = msg;
        tbl = g_font.tbl;
        a = tbl;
        b = tbl;
        off = a[j] >> 1;
        g_font.tbl = (unsigned long *)((unsigned short *)b + (unsigned short)off);
        break;
    }
    return n;
}

/* a scrolling message shows its next line in a window of its own */
void message_scroll_line(TASK *t)
{
    MESSW *w;
    SCROLL *sc;
    TASK *n;

    sc = t->work;
    n = task_start((long)message_scroll_start, "MESS TASK SCR", 57, 1596, 0);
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
    task_set(message_scroll_wait, t);
}

void message_scroll_wait(TASK *t)
{
    SCROLL *sc;
    SCREEN *k;

    k = &g_screen;
    sc = t->work;
    sc->w16--;
    if (sc->w16 <= 0) {
        sc->w4++;
        sc->w16 = sc->w18;
        task_set(message_scroll_line, t);
    }
    if (k->l0 & 0x10000) {
        task_set(message_scroll_end, t);
    }
}

void message_scroll_end(TASK *t)
{
}

/* loads the fixed font (fix.pvr) */
long fixed_font_load(void)
{
    long r;

    g_fixed_font.textures = &g_8C35BEB4;
    g_fixed_font.nbTexture = 1;
    njSetTextureName(&g_8C35BEB4, "fix.pvr", 0, 0x800000);
    r = nuLoadTexture(&g_fixed_font);
    r |= njSetTexture(&g_fixed_font);
    njSetTextureNum(0);
    njSetPaletteBankNum(0, 0);
    return r;
}

long fixed_font_palette(void)
{
    long r;

    r = nuLoadPaletteFile("fix.pvp", &g_8C12EDC0);
    njSetPaletteMode(g_8C12EDC0.mode);
    njSetPaletteData(0, g_8C12EDC0.count, g_8C35BEC0);
    fixed_font_color(-1);
    return r;
}

void fixed_font_free(void)
{
    njReleaseTexture(&g_fixed_font);
}

void fixed_font_color(long a)
{
    g_fixed_font_color = a;
}

/* prints with the fixed font, in cells of 16 dots: x and y are cells */
long fixed_font_print(long x, ...)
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
    njSetTexture(&g_fixed_font);
    njSetTextureNum(0);
    njPushMatrixEx();
    njDrawTexture2DExStart(1);
    for (i = 0; i < len; i++) {
        if (buf[i] == '\n') {
            y++;
            x = x0;
        } else {
            fixed_font_character(x * 16, y * 16, buf[i]);
            x++;
        }
    }
    njDrawTexture2DExEnd();
    njPopMatrixEx();
    return len;
}

/* the same, scaled: x in cells, then s (the scale) and the step between characters */
long fixed_font_print_scaled(long x, ...)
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
    njSetTexture(&g_fixed_font);
    njSetTextureNum(0);
    x = x16;
    njPushMatrixEx();
    njDrawTexture2DExStart(1);
    for (i = 0; i < len; i++) {
        if (buf[i] == '\n') {
            y++;
            x = x16;
        } else {
            fixed_font_character_depth(x, y * 16, buf[i], sc);
            x += adv;
        }
    }
    njDrawTexture2DExEnd();
    njPopMatrixEx();
    return len;
}

/* the same in dots: x and y on the screen, a new line 16 dots down */
long fixed_font_print_at(long x, ...)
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
    njSetTexture(&g_fixed_font);
    njSetTextureNum(0);
    x = x0;
    njPushMatrixEx();
    njDrawTexture2DExStart(1);
    for (i = 0; i < len; i++) {
        if (buf[i] == '\n') {
            y += 16;
            x = x0;
        } else {
            fixed_font_character_depth(x, y, buf[i], sc);
            x += adv;
        }
    }
    njDrawTexture2DExEnd();
    njPopMatrixEx();
    return len;
}

/* one character of the fixed font (16 by 16 dots, 16 to a row of fix.pvr) at x, y */
void fixed_font_character(long x, long y, char c)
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
    v[0].col = g_fixed_font_color;
    v[1].x = x;
    v[1].y = y + 16;
    v[1].z = 17.0f;
    v[1].u = cu / 512.0f;
    v[1].v = (cv + 16) / 512.0f;
    v[1].col = g_fixed_font_color;
    v[2].x = x + 16;
    v[2].y = y;
    v[2].z = 17.0f;
    v[2].u = (cu + 16) / 512.0f;
    v[2].v = cv / 512.0f;
    v[2].col = g_fixed_font_color;
    v[3].x = x + 16;
    v[3].y = y + 16;
    v[3].z = 17.0f;
    v[3].u = (cu + 16) / 512.0f;
    v[3].v = (cv + 16) / 512.0f;
    v[3].col = g_fixed_font_color;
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
void fixed_font_character_depth(long x, long y, char c, float z)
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
    v[0].col = g_fixed_font_color;
    v[1].x = x;
    v[1].y = y + 16;
    v[1].z = z;
    v[1].u = cu / 512.0f;
    v[1].v = (cv + 16) / 512.0f;
    v[1].col = g_fixed_font_color;
    v[2].x = x + 16;
    v[2].y = y;
    v[2].z = z;
    v[2].u = (cu + 16) / 512.0f;
    v[2].v = cv / 512.0f;
    v[2].col = g_fixed_font_color;
    v[3].x = x + 16;
    v[3].y = y + 16;
    v[3].z = z;
    v[3].u = (cu + 16) / 512.0f;
    v[3].v = (cv + 16) / 512.0f;
    v[3].col = g_fixed_font_color;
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
void message_font_draw_part(long x, long y, long u, long v, long w, long h, long z, long ts)
{
    long u1;
    long u2;
    long i;
    VTX q[4];
    float m[16];
    float in[3];
    float out[3];

    njSetTexture(&g_message_font);
    njSetTextureNum(0);
    njTextureFilterMode(0);
    njPushMatrixEx();
    q[0].x = x;
    q[0].y = y;
    q[0].z = z;
    q[0].u = (float)u / ts;
    q[0].v = (float)v / ts;
    q[0].col = g_fixed_font_color;
    q[1].x = x;
    q[1].y = y - v + h;
    q[1].z = z;
    q[1].u = (float)u / ts;
    q[1].v = (float)h / ts;
    q[1].col = g_fixed_font_color;
    q[2].x = x - u + w;
    q[2].y = y;
    q[2].z = z;
    q[2].u = (float)w / ts;
    q[2].v = (float)v / ts;
    q[2].col = g_fixed_font_color;
    q[3].x = x - u + w;
    q[3].y = y - v + h;
    q[3].z = z;
    q[3].u = (float)w / ts;
    q[3].v = (float)h / ts;
    q[3].col = g_fixed_font_color;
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
void message_font_load(void)
{
    TASK *n;
    unsigned char *p;
    unsigned char i;

    g_message_depth = 15.0f;
    g_messages_status = 0;
    for (i = 0; i < 4; i++) {
        g_message_font_files[i] = 0;
    }
    n = task_start((long)message_font_task, "MES FONT LOAD", 4, 3, 0);
    if (n) {
        p = n->work;
        p[1] = 0;
        p[0] = 0;
    } else {
        g_messages_status = -1;
    }
}

/* the task that loads the message font, a step each frame: the texture (font24.lz or
 * font24s.lz), then its cut table */
void message_font_task(TASK *t)
{
    LOADER *p;
    FONT *f;
    SETTINGS *s;
    SCREEN *k;
    long u[3];                  /* never used; the ROM's frame has them */

    k = &g_screen;
    p = t->work;
    f = &g_font;
    switch (p->b1) {
    case 0:
        s = &g_game_settings;
        if (s->b4 == 0) {
            p->b1 = 32;
        } else {
            p->b1 = 48;
        }
        break;
    case 32:
        file_slots_clear();
        g_message_step = 0;
        g_file_packed = 0;
        g_file_unpacked = 0;
        p->b1 = 33;
    case 33:
        g_message_step = file_load_step("font24.lz", 0);
        if (g_message_step == 1) {
            p->b1 = 34;
        }
        break;
    case 34:
        file_slots_clear();
        g_message_font_step = 0;
        g_message_font_names = 0;
        g_message_font_infos = 0;
        g_8C35BE9C = 0;
        *(&p->b1) = 35;
    case 35:
        g_message_font_step = message_font_textures(&g_message_font, 6, 16, 0);
        if (g_message_font_step == 1) {
            g_message_font_files[0] = g_file_unpacked;
            g_file_unpacked = 0;
            syFree(g_message_font_files[0]);
            g_message_font_files[0] = 0;
            njSetTexture(&g_message_font);
            njSetPaletteBankNum(0, 6);
            p->b1 = 64;
        }
        break;
    case 48:
        file_slots_clear();
        g_message_step = 0;
        g_file_packed = 0;
        g_file_unpacked = 0;
        p->b1 = 49;
    case 49:
        g_message_step = file_load_step("font24s.lz", 0);
        if (g_message_step == 1) {
            p->b1 = 50;
        }
        break;
    case 50:
        file_slots_clear();
        g_message_font_step = 0;
        g_message_font_names = 0;
        g_message_font_infos = 0;
        g_8C35BE9C = 0;
        *(&p->b1) = 51;
    case 51:
        g_message_font_step = message_font_textures(&g_message_font, 6, 16, 0);
        if (g_message_font_step == 1) {
            g_message_font_files[0] = g_file_unpacked;
            g_file_unpacked = 0;
            syFree(g_message_font_files[0]);
            g_message_font_files[0] = 0;
            njSetTexture(&g_message_font);
            njSetPaletteBankNum(0, 6);
            p->b1 = 80;
        }
        break;
    case 64:
        file_slots_clear();
        g_message_step = 0;
        g_file_packed = 0;
        g_file_unpacked = 0;
        p->b1 = 65;
    case 65:
        g_message_step = file_load_step("fontcut24.bin", 1);
        if (g_message_step == 1) {
            f->cut = g_file_packed;
            g_file_packed = 0;
            f->f0 = 4.0f;
            f->b8 = 0;
            f->l4 = 1;
            g_messages_status = 1;
            task_end(t);
        }
        break;
    case 80:
        file_slots_clear();
        g_message_step = 0;
        g_file_packed = 0;
        g_file_unpacked = 0;
        p->b1 = 81;
    case 81:
        g_message_step = file_load_step("fontcut24s.bin", 1);
        if (g_message_step == 1) {
            f->cut = g_file_packed;
            g_file_packed = 0;
            f->f0 = 4.0f;
            f->b8 = 0;
            f->l4 = 1;
            g_messages_status = 1;
            task_end(t);
        }
        break;
    }
}

/* starts loading message file k */
void messages_load(char k)
{
    long u0;
    LOADER *p;
    long u1;

    g_messages_status = 0;
    p = task_start((long)messages_task, "MES DATA LOAD", 4, 3, 0)->work;
    p->b1 = 0;
    p->b0 = 0;
    p->b2 = k;
}

void messages_task(TASK *t)
{
    LOADER *p;
    FONT *f;
    SETTINGS *s;
    SCREEN *k;
    long u[2];
    char *name;

    k = &g_screen;
    p = t->work;
    f = &g_font;
    switch (p->b1) {
    case 0:
        file_slots_clear();
        g_message_step = 0;
        g_file_packed = 0;
        g_file_unpacked = 0;
        p->b1 = 1;
    case 1:
        name = message_file_name(p->b2);
        g_message_step = file_load_step(name, 1);
        if (g_message_step == 1) {
            g_font.tbl = g_file_packed;
            g_file_packed = 0;
            g_font.p20 = g_font.tbl;
            g_messages_status = 1;
            task_end(t);
        }
    }
}

/* reads a file in steps: 1 once it is in (unpacked unless kind is 1) */
char file_load_step(char *name, char kind)
{
    char r;
    char x;

    x = 0;
    r = file_slots_status(0, 0);
    if (r == -1) {
        g_file_packed = 0;
        g_file_unpacked = 0;
        file_load(name, g_file_slots, &g_file_packed);
    }
    r = file_slots_status(0, 0);
    if (r == -6) {
        if (kind == 0) {
            if (unpack_in_time(g_file_packed, &g_file_unpacked, 10000)) {
                file_slots_clear();
                if (g_file_packed) {
                    syFree(g_file_packed);
                    g_file_packed = 0;
                }
                return 1;
            }
        } else {
            file_slots_clear();
            return 1;
        }
    }
    return 0;
}

char message_font_textures(NJS_TEXLIST *tl, char bank, long n, long a)
{
    long u;

    if (file_slots_status(0, 0) == -1) {
        if (message_font_make((PVRH *)g_file_unpacked, tl, bank, n, a)) {
            return 1;
        }
    }
    return 0;
}

/* 0 while the messages load, 1 once they are in, -1 on an error */
char messages_are_loaded(void)
{
    char r;

    switch (g_messages_status) {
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
long message_font_make(PVRH *h, NJS_TEXLIST *tl, char bank, long n, long a)
{
    unsigned long i;
    unsigned long size;
    long attr;
    char *ptr;
    unsigned long cnt;
    long r;

    if (g_8C35BE9C == 0) {
        g_8C35BE9C = 1;
        if (!g_message_font_infos) {
            g_message_font_infos = syMalloc(h->b20 * h->b21 * 12);
        }
        if (!g_message_font_names) {
            g_message_font_names = syMalloc(h->b20 * h->b21 * 36);
        }
        if (g_message_font_infos) {
        picture_palette(h, bank, 0);
        tl->textures = g_message_font_infos;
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
            njSetTextureInfo((char *)g_message_font_names + i * 36, ptr, attr, h->w16, h->w18);
            njSetTextureName((NJS_TEXNAME *)g_message_font_infos + i, (char *)g_message_font_names + i * 36, (long)i + n + a, 0x40800000);
            if (h->w22) {
            }
        }
        } else {
            return 0;
        }
    }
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
        return 0;
    } else if (g_message_font_names) {
        syFree(g_message_font_names);
        g_message_font_names = 0;
    }
    return (long)g_message_font_infos;
}

/* the name of message file k in the game's language */
char *message_file_name(unsigned char k)
{
    SETTINGS *s;
    char *r;

l1:
    s = &g_game_settings;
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

void message_font_depth(float z)
{
    g_message_depth = z;
}

/* the data */
void *g_file_packed = 0;
void *g_file_unpacked = 0;
void *g_message_font_names = 0;
void *g_message_font_infos = 0;
char g_messages_status = 0;
MESNAME g_8C12EDA8[] = {
    { "meswine.mes", "meswinj.mes", "meswins.mes" },
    { "ed_mes_e.mes", "ed_mes_j.mes", "ed_mes_s.mes" }
};
NJS_PVPDATA g_8C12EDC0 = { g_8C35BEC0, 0, 0, 0, 16 };
SPRRECT g_font_cells[47] = {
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
NJS_TEXLIST g_font_textures = { g_8C12EF44, 1 };
NJS_PVPDATA g_8C12EF64 = { g_8C35BF04, 0, 0, 0, 0 };
unsigned long g_8C12EF70[] = {
    0xFF000000, 0xFF0000FF, 0xFF00FF00, 0xFF00FFFF, 0xFFFF0000, 0xFFFF00FF, 0xFFFFFF00,
    0xFFFFFFFF, 0xCFFFFFFF, 0x9FFFFFFF, 0x6FFFFFFF, 0x3FFFFFFF
};
float g_8C12EFA0[4] = { 1.0f, -1.0f, 0.0f, 0.0f };
NJS_PVPDATA g_8C12EFB0 = { g_8C35BF28, 0, 0, 0, 0 };
