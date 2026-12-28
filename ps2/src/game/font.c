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
void *picture_read(char *name);
void file_slots_close(void);
void nuLoadTextureReqStop(void);
void syFree(void *p);
void njReleaseTexture(NJS_TEXLIST *tl);
void syMallocStat(int *total, int *largest);
void object_set_function(void (*func)(TASK *t), TASK *t);
void message_window_task(TASK *t);
void message_draw_character(TASK *t, int i);
void njSetTextureNum(unsigned int n);
void njTextureFilterMode(int mode);
void njPushMatrixEx(void);
void njPopMatrixEx(void);
void task_end(TASK *t);
TASK *task_start(int func, const char *name, int prio, int size, TASK *parent);
void njSetTextureName(NJS_TEXNAME *texname, void *addr, unsigned int globalIndex, unsigned int attr);
void message_scroll_line(TASK *t);
void message_scroll_wait(TASK *t);
void message_scroll_end(TASK *t);
void fixed_font_color(int a);
void message_font_task(TASK *t);
void file_slots_clear(void);
char file_load_step(char *name, unsigned char kind);
char message_font_textures(NJS_TEXLIST *tl, char bank, int n, int a);
void messages_task(TASK *t);
char *message_file_name(unsigned char k);
char file_slots_status(int a, int b);
void file_load(char *name, char *buf, void **out);
int unpack_in_time(void *src, void **dst, int n);
int message_font_make(struct PVRH *h, NJS_TEXLIST *tl, char bank, int n, int a);
void *syMalloc(int size);
void picture_palette(struct PVRH *h, char bank, int a);
void njSetTextureInfo(void *info, void *tex, int attr, int w, int h);
int nuLoadTextureReq(NJS_TEXLIST *tl);
double frame_time_ms(void);
int vsprintf(char *buf, const char *fmt, va_list ap);
void fixed_font_character(int x, int y, char c);
void fixed_font_character_depth(int x, int y, char c, float z);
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
extern SETTINGS g_game_settings_as2;
extern SCREEN g_screen;
extern char g_messages_status;
extern void *g_message_font_infos;
extern char g_file_slots[];
extern MESNAME D_00366090[];
extern void *g_file_packed;
extern void *g_file_unpacked;
extern void *g_message_font_names;
extern NJS_PVPDATA D_003660A8;
extern unsigned int g_8C12EF70[];
extern float g_8C12EFA0[4];

/* the file's variables, in the order they have in RAM (8C35BE7C-8C35C128) */
FONT g_font;
NJS_TEXLIST g_fixed_font;
unsigned char D_009BD578;
float g_message_depth_as2;
char g_message_step;
char g_message_font_step;
int g_fixed_font_color;
NJS_TEXNAME g_8C35BEB4;
char D_009BD540[32];
NJS_TEXLIST g_message_font_as2;
void *g_message_font_files[4];

void message_text_add(int font, int n, TASK *t, float z);
extern struct { int unk0[2]; int l8; } *g_message_font;
extern float g_message_depth;

void fixed_font_queue(int x, int y, char *text);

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
    if (g_message_font_as2.textures) {
        njReleaseTexture(&g_message_font_as2);
        syFree(g_message_font_as2.textures);
        g_message_font_as2.textures = 0;
        g_message_font_as2.nbTexture = 0;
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
    object_set_function(message_window_task, t);
}

/* a message window each frame: reads its text up to the next pause, then draws it */
void message_window_task(TASK *t)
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
    message_text_add(g_message_font->l8, w->l40, t, g_message_depth);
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
        task_end(t);
    }
    w->l12 += w->l20;
    w->l16 += w->l24;
}

void fixed_font_file_load(void);
/* loads the fixed font (fix.pvr) */
int fixed_font_load(void)
{
    int r;
    fixed_font_file_load();
    return r;
}

int fixed_font_palette(void)
{
    int r;

    r = nuLoadPaletteFile("fix.pvp", &D_003660A8);
    njSetPaletteMode(D_003660A8.mode);
    njSetPaletteData(0, D_003660A8.count, D_009BD540);
    fixed_font_color(-1);
    return r;
}

#ifdef NON_MATCHING
/* probably 0x350940, not matching yet */
void fixed_font_free(void)
{
    njReleaseTexture(&g_fixed_font);
}
#endif

void fixed_font_color(int a)
{
    g_fixed_font_color = a;
}

/* prints with the fixed font, in cells of 16 dots: x and y are cells */
int fixed_font_print(int x, ...)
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
    fixed_font_queue(x, y, buf);
    return n;
}

/* the same, scaled: x in cells, then s (the scale) and the step between characters */
int fixed_font_print_scaled(int x, ...)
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
    fixed_font_queue(x, y, buf);
    return n;
}

/* starts loading the message font */
void message_font_load(void)
{
    TASK *n;
    unsigned char *p;
    unsigned char i;

    g_message_depth_as2 = 15.0f;
    g_messages_status = 0;
    for (i = 0; i < 4; i++) {
        g_message_font_files[i] = 0;
    }
    n = task_start((int)message_font_task, "MES FONT LOAD", 4, 3, 0);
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
    int u[3];
    k = &g_screen;
    p = t->work;
    f = &g_font;
    switch (p->b1) {
    case 0:
        s = &g_game_settings_as2;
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
        g_message_step = file_load_step("FONT24.LZ", 0);
        if (g_message_step == 1) {
            p->b1 = 34;
        }
        break;

    case 34:
        file_slots_clear();
        g_message_font_step = 0;
        g_message_font_names = 0;
        g_message_font_infos = 0;
        D_009BD578 = 0;
        *(&p->b1) = 35;

    case 35:
        g_message_font_step = message_font_textures(&g_message_font_as2, 6, 16, 0);
        if (g_message_font_step == 1) {
            g_message_font_files[0] = g_file_unpacked;
            g_file_unpacked = 0;
            njSetTexture(&g_message_font_as2);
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
        D_009BD578 = 0;
        *(&p->b1) = 51;

    case 51:
        g_message_font_step = message_font_textures(&g_message_font_as2, 6, 16, 0);
        if (g_message_font_step == 1) {
            g_message_font_files[0] = g_file_unpacked;
            g_file_unpacked = 0;
#ifndef KOFXI_PORT      /* the letters are still drawn from there (Vans): freed with the task, as the Japanese ones */
            syFree(g_message_font_files[0]);
            g_message_font_files[0] = 0;
#endif
            njSetTexture(&g_message_font_as2);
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
        g_message_step = file_load_step("FONTCUT.BIN", 1);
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
        g_message_step = file_load_step("", 1);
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
    int u0;
    LOADER *p;
    int u1;

    g_messages_status = 0;
    p = task_start((int)messages_task, "MES DATA LOAD", 4, 3, 0)->work;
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
    int u[2];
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
char file_load_step(char *name, unsigned char kind)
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

char message_font_textures(NJS_TEXLIST *tl, char bank, int n, int a)
{
    int u;

    if (file_slots_status(0, 0) == -1) {
        if (message_font_make((PVRH *)g_file_unpacked, tl, bank, n, a)) {
            return 1;
        }
    }
    return 0;
}

/* makes the font's texture list from its file: one texture per tile, then asks for them to be
 * loaded; returns the texture names, or 0 */
int message_font_make(PVRH *h, NJS_TEXLIST *tl, char bank, int n, int a)
{
    unsigned int i;
    unsigned int size;
    int attr;
    char *ptr;
    int cnt;
    int r;

    if (D_009BD578 == 0) {
        D_009BD578 = 1;
        if (!g_message_font_infos) {
            g_message_font_infos = syMalloc(h->b20 * 12 * h->b21);
        }
        if (!g_message_font_names) {
            g_message_font_names = syMalloc(h->b20 * 36 * h->b21);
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
            njSetTextureName((NJS_TEXNAME *)g_message_font_infos + i, (char *)g_message_font_names + i * 36, (int)i + (n + a), 0x40800000);
        }
        tl->textures->texaddr = (int)h;
        } else {
            return 0;
        }
    }
    r = 0;
    while ((unsigned int)frame_time_ms() < 14) {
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
    return (int)g_message_font_infos;
}

/* the name of message file k in the game's language */
char *message_file_name(unsigned char k)
{
    SETTINGS *s;
    char *r;

l1:
    s = &g_game_settings_as2;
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

void message_font_depth(float z)
{
    g_message_depth_as2 = z;
}

/* the data */
void *g_file_packed = 0;
void *g_file_unpacked = 0;
void *g_message_font_names = 0;
void *g_message_font_infos = 0;
char g_messages_status = 0;
MESNAME D_00366090[] = {
    { "MESWINE.MES", "MESWINJ.MES", "MESWINS.MES" },
    { "ED_MES_E.MES", "ED_MES_J.MES", "ED_MES_S.MES" }
};
NJS_PVPDATA D_003660A8 = { D_009BD540, 0, 0, 0, 16 };
