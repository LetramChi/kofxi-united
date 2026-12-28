/* awfont.c - the Japanese font of 16 or 24 dots drawn by textures: the font's file, its
 * characters turned into textures, the lines of text of three lengths, and their release
 * @base 8C0EF9C4 */
#include "kofxi.h"

typedef struct TASK {
    void (*func)(struct TASK *t);
    char unk4[12];
    void *work;                 /* 16 */
} TASK;

/* Ninja's textures */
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
    long unk0[9];
} NJS_TEXINFO;

typedef struct {
    float x;
    float y;
    float z;
    float u;
    float v;
    unsigned long col;
    unsigned long back;
} VERTEX;

typedef struct {
    float u;
    float v;
} UV;

typedef struct {
    long u;
    long v;
} CORNER;

typedef struct {
    char c;
    unsigned short wide;
} WIDE;

/* the digits, and lines of 18, 92 and 184 characters: a texture each */
typedef struct {
    NJS_TEXNAME names[10];
    NJS_TEXINFO infos[10];
    NJS_TEXLIST list;
    unsigned short *pix;
    unsigned short *cur;
} DIGITS;

typedef struct {
    NJS_TEXNAME names[18];
    NJS_TEXINFO infos[18];
    NJS_TEXLIST list;
    unsigned short *pix;
    unsigned short *cur;
} LINE18;

typedef struct {
    NJS_TEXNAME names[92];
    NJS_TEXINFO infos[92];
    NJS_TEXLIST list;
    unsigned short *pix;
    unsigned short *cur;
} LINE92;

typedef struct {
    NJS_TEXNAME names[184];
    NJS_TEXINFO infos[184];
    NJS_TEXLIST list;
    unsigned short *pix;
    unsigned short *cur;
} LINE184;

typedef struct {
    char unk0[4];
    char b4;                    /* 4: the language, 0 Japanese */
} SETTING;

/* what the loading tasks work with */
typedef struct {
    unsigned char b0;
    unsigned char b1;           /* 1: its step */
    unsigned char b2;
    unsigned char b3;           /* 3: how many lines */
    unsigned char b4;           /* 4: and how many are done */
} LINES;

typedef struct {
    unsigned char b0;
    unsigned char b1;
    char *l4;                   /* 4: the file */
} LOADER;

extern SETTING g_game_settings;
extern void *g_file_packed;                /* what the message font's loader has read */

int sprintf(char *s, const char *fmt, ...);
long strlen(const char *s);
void njPrint(long loc, const char *fmt, ...);
void njTextureFilterMode(long mode);
void njReleaseTexture(NJS_TEXLIST *tl);
void njSetTexture(NJS_TEXLIST *tl);
void njSetTextureNum(unsigned long n);
void njSetTextureInfo(NJS_TEXINFO *info, unsigned short *tex, long type, long w, long h);
void njSetTextureName(NJS_TEXNAME *name, void *addr, unsigned long index, unsigned long attr);
void njDrawTextureHEx(VERTEX *v, long n, long trans);
long nuLoadTextureReq(NJS_TEXLIST *tl);
void nuReLoadTextureNum(unsigned long n, void *addr, unsigned long attr, unsigned long lod);
void *syCalloc(unsigned long n, unsigned long size);
void syFree(void *p);
unsigned long syTmrGetCount(void);
unsigned long syTmrDiffCount(unsigned long a, unsigned long b);
unsigned long syTmrCountToMicro(unsigned long n);
TASK *task_start(void (*func)(TASK *t), char *name, long prio, long size, TASK *parent);
void task_end(TASK *t);
unsigned short pad_read_board(long port, long kind);
float frame_time_ms(void);
void file_slots_clear(void);
char file_load_step(char *name, long a);

void jis_font_size(unsigned char size);
void jis_font_filter_button(long unk);
short jis_index(short c);
void jis_glyph_draw(short no, unsigned short *dst);
void jis_font_file_free(void);
void jis_font_pixels_free(void);
void jis_palette_convert(void);
void jis_palette_set(unsigned short *pal);
void jis_color_set(unsigned long col, unsigned char no);
void jis_color_change(unsigned char v, unsigned char which, unsigned char no);
void jis_font_free_all(void);
void jis_font_clear(void);
short sjis_to_jis(short c);
short ascii_to_jis_character(unsigned char c);
short digit_to_sjis(unsigned char c);
short digit_to_jis(unsigned char c);
short digit_to_jis_narrow(unsigned char c);
short jis_to_sjis(short c);
void *ascii_to_wide(char *str, short *dst);
unsigned char name_character_ok(char c);
void name_cut(char *str);
void jis_draw_character(float x, float y, float z, unsigned char alpha, long trans, unsigned short size, unsigned long col, unsigned long back, unsigned char flip);
void jis_draw_digit(float x, float y, unsigned char digit, unsigned char alpha, unsigned long col, unsigned long back, unsigned char flip);
void jis_draw_line18(float x, float y, char *str, unsigned char slot, short first, unsigned char alpha, unsigned long col, unsigned long back, unsigned char flip);
void jis_draw_line18_sjis(float x, float y, char *str, unsigned char slot, short first, unsigned char alpha, unsigned long col, unsigned long back, unsigned char flip);
void jis_draw_line18_ascii(float x, float y, char *str, unsigned char slot, short first, unsigned char alpha, unsigned long col, unsigned long back, unsigned char flip);
void jis_draw_line92(float x, float y, char *str, unsigned char slot, short first, unsigned char alpha, unsigned long col, unsigned long back, unsigned char flip);
void jis_draw_line92_sjis(float x, float y, char *str, unsigned char slot, short first, unsigned char alpha, unsigned long col, unsigned long back, unsigned char flip);
void jis_draw_line92_ascii(float x, float y, char *str, unsigned char slot, short first, unsigned char alpha, unsigned long col, unsigned long back, unsigned char flip);
void jis_draw_line184(float x, float y, char *str, short first, unsigned char alpha, unsigned long col, unsigned long back, unsigned char flip);
void jis_draw_line184_sjis(float x, float y, char *str, short first, unsigned char alpha, unsigned long col, unsigned long back, unsigned char flip);
void jis_draw_codes(short *str);
void jis_draw_line184_ascii(float x, float y, char *str, short first, unsigned char alpha, unsigned long col, unsigned long back, unsigned char flip);
void jis_text_pixels(char *str, unsigned short *dst);
void jis_text_pixels_sjis(char *str, unsigned short *dst);
void jis_text_pixels_ascii(char *str, unsigned short *dst);
void jis_digits_pixels(void);
void jis_digits_pixels_wide(void);
void jis_digits_pixels_narrow(void);
short *ascii_to_jis(char *str, short *dst);
short *jis_text_to_sjis(short *str);
void jis_font_free(void);
void jis_text_clear(void);
void jis_text2_clear(void);
void jis_text_copy(char *str);
void jis_text2_copy(char *str);
void jis_font_load(char *name, unsigned char prio);
void jis_font_task(TASK *t);
char jis_font_status(void);
void jis_textures_start(unsigned char kind, unsigned char prio);
void jis_textures_184_task(TASK *t);
void jis_textures_digits_task(TASK *t);
void jis_textures_18_task(TASK *t);
void jis_textures_92_task(TASK *t);
char textures_load_in_time(NJS_TEXLIST *tl);
void jis_digits_make(void);
void jis_lines18_make(void);
void jis_lines92_make(void);
void jis_line184_make(void);
void jis_text_reload(char *str, unsigned short *dst, NJS_TEXLIST *tl, short first);
void jis_text_reload_sjis(char *str, unsigned short *dst, NJS_TEXLIST *tl, short first);
void jis_text_reload_ascii(char *str, unsigned short *dst, NJS_TEXLIST *tl, short first);
void jis_digits_reload(void);
void jis_digits_reload_wide(void);
void jis_digits_reload_narrow(void);
long jis_time_mark(void);
float jis_time_since(unsigned long since);
void jis_draw_character(float x, float y, float z, unsigned char alpha, long trans, unsigned short size, unsigned long col, unsigned long back, unsigned char flip);

unsigned char *g_jis_font_file = 0;          /* the font's file */
unsigned short g_8C1321B4[4] = { 0x0000, 0xA108, 0xC210, 0x8000 };
long g_8C1321BC = 0;                    /* the palette has changed */
char g_jis_task_done = 0;                    /* the task has ended */

/* ASCII characters and their wide form in Shift JIS (the first byte is the low one) */
WIDE g_8C1321C2[64] = {
    { 32, 0x4081 }, { 33, 0x4981 }, { 34, 0x6881 }, { 35, 0x9481 }, { 36, 0x9081 }, { 37, 0x9381 },
    { 38, 0x9581 }, { 39, 0x4081 }, { 40, 0x6981 }, { 41, 0x6A81 }, { 42, 0x9681 }, { 43, 0x7B81 },
    { 44, 0x4181 }, { 45, 0x7C81 }, { 46, 0x4281 }, { 47, 0x5E81 }, { 48, 0x4F82 }, { 49, 0x5082 },
    { 50, 0x5182 }, { 51, 0x5282 }, { 52, 0x5382 }, { 53, 0x5482 }, { 54, 0x5582 }, { 55, 0x5682 },
    { 56, 0x5782 }, { 57, 0x5882 }, { 58, 0x4681 }, { 59, 0x4781 }, { 60, 0x8381 }, { 61, 0x8181 },
    { 62, 0x8481 }, { 63, 0x4881 }, { 64, 0x9781 }, { 65, 0x6082 }, { 66, 0x6182 }, { 67, 0x6282 },
    { 68, 0x6382 }, { 69, 0x6482 }, { 70, 0x6582 }, { 71, 0x6682 }, { 72, 0x6782 }, { 73, 0x6882 },
    { 74, 0x6982 }, { 75, 0x6A82 }, { 76, 0x6B82 }, { 77, 0x6C82 }, { 78, 0x6D82 }, { 79, 0x6E82 },
    { 80, 0x6F82 }, { 81, 0x7082 }, { 82, 0x7182 }, { 83, 0x7282 }, { 84, 0x7382 }, { 85, 0x7482 },
    { 86, 0x7582 }, { 87, 0x7682 }, { 88, 0x7782 }, { 89, 0x7882 }, { 90, 0x7982 }, { 91, 0x6D81 },
    { 92, 0x8F81 }, { 93, 0x6E81 }, { 94, 0x4F81 }, { 95, 0x5181 },
};

/* the corner of the texture for each corner of the picture, four ways */
CORNER g_8C1322C4[16] = {
    { 0, 0 }, { 1, 1 }, { 2, 2 }, { 3, 3 },
    { 2, 0 }, { 3, 1 }, { 0, 2 }, { 1, 3 },
    { 0, 1 }, { 1, 0 }, { 2, 3 }, { 3, 2 },
    { 3, 3 }, { 2, 2 }, { 1, 1 }, { 0, 0 },
};
long g_8C132344 = 0;
long g_8C132348 = 0;                    /* the textures are filtered */

/* the file's variables, in the order they have in RAM (8C36A4C0-8C3740C8) */
unsigned char g_jis_step_x;               /* how far the next character is */
unsigned char g_jis_step_y;               /* and the next line */
DIGITS g_jis_digits[1];
LINE18 g_jis_lines18[24];
LINE184 g_jis_line184[1];
LINE92 g_jis_lines92[2];
char g_8C373E64[386];
char g_8C373FE6[194];
unsigned char g_8C3740A8[4];            /* nothing refers to it */
unsigned short g_jis_palette[4];           /* the palette */
long g_8C3740B4;                        /* the bytes of a character in the file */
unsigned short g_8C3740B8;              /* its height */
unsigned short g_8C3740BA;              /* the bytes of a row */
unsigned short g_jis_texture_size;              /* the texture's size */
long g_jis_pixel_bytes;
char g_8C3740C4;

/* choose the font: 16 or 24 dots */
void jis_font_size(unsigned char size)
{
    SETTING *set;

    set = &g_game_settings;
    jis_palette_set(g_8C1321B4);
    jis_color_set(-1, 3);
    if (size == 24) {
        g_8C3740BA = 6;
        g_8C3740B8 = 24;
        g_jis_texture_size = 32;
        g_jis_pixel_bytes = 32;
        jis_font_load("jch24x24.fon", 4);
        g_jis_step_y = 24;
        if (set->b4 == 0) {
            g_jis_step_x = 24;
        } else {
            g_jis_step_x = 12;
        }
    } else if (size == 16) {
        g_8C3740BA = 4;
        g_8C3740B8 = 16;
        g_jis_texture_size = 16;
        g_jis_pixel_bytes = 16;
        jis_font_load("jch16x16.fon", 4);
        g_jis_step_y = 16;
        if (set->b4 == 0) {
            g_jis_step_x = 16;
        } else {
            g_jis_step_x = 9;
        }
    } else {
    }
    g_8C3740B4 = (g_8C3740BA * g_8C3740B8) + 16;
}

/* a button changes the filter of the textures */
void jis_font_filter_button(long unk)
{
    long unk4[12];
    unsigned short keys;

    keys = 0;
    keys = pad_read_board(0, 2);
    if (keys & 256) {
        if (g_8C132348 ^= 1) {
            njTextureFilterMode(8192);
        } else {
            njTextureFilterMode(0);
        }
    }
    if (g_8C132348) {
        njTextureFilterMode(8192);
    } else {
        njTextureFilterMode(0);
    }
}

/* the place of a JIS character in the font */
short jis_index(short c)
{
    short lo;
    short hi;

    hi = (c >> 8) & 255;
    lo = c & 255;
    return (lo + ((hi - 33) * 94)) - 33;
    return;
}

/* a character, two bits a dot, to the texture */
void jis_glyph_draw(short no, unsigned short *dst)
{
    unsigned char *src;
    unsigned char bits;
    long j;
    long i;
    unsigned short *d;
    long mask;
    long shift;
    long pix;
    long k;

    src = ((no * g_8C3740B4) + g_jis_font_file) + 16;
    for (i = 0; i < g_8C3740B8; i++) {
        d = dst;
        for (j = 0; j < g_8C3740BA; j++) {
            bits = *src++;
            mask = 192;
            shift = 6;
            for (k = 0; k < 4; k++) {
                pix = (bits & mask) >> shift;
                if (pix-- == 0) {
                    *d = g_jis_palette[0];
                } else if (pix-- == 0) {
                    *d = g_jis_palette[1];
                } else if (pix-- == 0) {
                    *d = g_jis_palette[2];
                } else {
                    *d = g_jis_palette[3];
                }
                d++;
                mask >>= 2;
                shift -= 2;
            }
        }
        dst += g_jis_texture_size;
    }
}

void jis_font_file_free(void)
{
    if (g_jis_font_file) {
        syFree(g_jis_font_file);
        g_jis_font_file = 0;
    }
    if (g_file_packed) {
        syFree(g_file_packed);
        g_file_packed = 0;
    }
}

void jis_font_pixels_free(void)
{
    unsigned char i;

    for (i = 0; i < 1; i++) {
        if (g_jis_digits[i].pix) {
            syFree(g_jis_digits[i].pix);
            g_jis_digits[i].pix = 0;
        }
    }
    for (i = 0; i < 24; i++) {
        if (g_jis_lines18[i].pix) {
            syFree(g_jis_lines18[i].pix);
            g_jis_lines18[i].pix = 0;
        }
    }
    for (i = 0; i < 1; i++) {
        if (g_jis_line184[i].pix) {
            syFree(g_jis_line184[i].pix);
            g_jis_line184[i].pix = 0;
        }
    }
    for (i = 0; i < 2; i++) {
        if (g_jis_lines92[i].pix) {
            syFree(g_jis_lines92[i].pix);
            g_jis_lines92[i].pix = 0;
        }
    }
}

/* the palette from 565 to 1555 */
void jis_palette_convert(void)
{
    unsigned short c;
    unsigned short r;
    unsigned short g;
    unsigned short b;
    unsigned char i;

    for (i = 0; i < 4; i++) {
        c = g_jis_palette[i];
        r = c >> 11;
        g = (c >> 6) & 31;
        b = c & 31;
        r &= 31;
        g &= 31;
        b &= 31;
        c = (r << 10) | (g << 5) | b;
        if (i == 0) {
            c &= 32767;
        } else {
            c |= 32768;
        }
        g_jis_palette[i] = c;
    }
}

void jis_palette_set(unsigned short *pal)
{
    unsigned char i;

    for (i = 0; i < 4; i++) {
        g_jis_palette[i] = *pal;
        pal++;
    }
}

void jis_color_set(unsigned long col, unsigned char no)
{
    unsigned short c;
    unsigned short a;
    unsigned short r;
    unsigned short g;
    unsigned short b;
    long unk0;

    c = 0;
    a = col >> 24;
    r = col >> 19;
    g = col >> 11;
    b = col >> 3;
    a &= 255;
    r &= 31;
    g &= 31;
    b &= 31;
    c = (r << 10) | (g << 5) | b;
    if (no) {
        c |= 32768;
    }
    g_jis_palette[no] = c;
    g_8C1321BC = 1;
}

/* change one component of a colour */
void jis_color_change(unsigned char v, unsigned char which, unsigned char no)
{
    unsigned short c;
    unsigned short a;
    unsigned short r;
    unsigned short g;
    unsigned short b;

    c = 0;
    r = g_jis_palette[no] >> 10;
    g = g_jis_palette[no] >> 5;
    b = g_jis_palette[no];
    r &= 31;
    g &= 31;
    b &= 31;
    if (no) {
        a = 32768;
    } else {
        a = 0;
    }
    switch (which) {
    case 0:
        if (no) {
            a = 32768;
        } else {
            a = 0;
        }
        c = (r << 10) | (g << 5) | a | b;
        break;
    case 1:
        r = v >> 3;
        r &= 31;
        c = (r << 10) | (g << 5) | a | b;
        break;
    case 2:
        g = v >> 3;
        g &= 31;
        c = (r << 10) | (g << 5) | a | b;
        break;
    case 3:
        b = v >> 3;
        b &= 31;
        c = (r << 10) | (g << 5) | a | b;
        break;
    }
    g_jis_palette[no] = c;
    g_8C1321BC = 1;
}

/* let everything go */
void jis_font_free_all(void)
{
    unsigned char i;

    for (i = 0; i < 1; i++) {
        if (g_jis_digits[i].list.textures) {
            njReleaseTexture(&g_jis_digits[i].list);
            g_jis_digits[i].list.textures = 0;
            g_jis_digits[i].list.nbTexture = 0;
        }
    }
    for (i = 0; i < 1; i++) {
        if (g_jis_line184[i].list.textures) {
            njReleaseTexture(&g_jis_line184[i].list);
            g_jis_line184[i].list.textures = 0;
            g_jis_line184[i].list.nbTexture = 0;
        }
    }
    for (i = 0; i < 24; i++) {
        if (g_jis_lines18[i].list.textures) {
            njReleaseTexture(&g_jis_lines18[i].list);
            g_jis_lines18[i].list.textures = 0;
            g_jis_lines18[i].list.nbTexture = 0;
        }
    }
    for (i = 0; i < 2; i++) {
        if (g_jis_lines92[i].list.textures) {
            njReleaseTexture(&g_jis_lines92[i].list);
            g_jis_lines92[i].list.textures = 0;
            g_jis_lines92[i].list.nbTexture = 0;
        }
    }
    jis_font_file_free();
    jis_font_pixels_free();
}

void jis_font_clear(void)
{
    unsigned char i;

    g_jis_font_file = 0;
    g_file_packed = 0;
    for (i = 0; i < 1; i++) {
        g_jis_digits[i].pix = 0;
        g_jis_digits[i].list.textures = 0;
        g_jis_digits[i].list.nbTexture = 0;
    }
    for (i = 0; i < 1; i++) {
        g_jis_line184[i].pix = 0;
        g_jis_line184[i].list.textures = 0;
        g_jis_line184[i].list.nbTexture = 0;
    }
    for (i = 0; i < 24; i++) {
        g_jis_lines18[i].pix = 0;
        g_jis_lines18[i].list.textures = 0;
        g_jis_lines18[i].list.nbTexture = 0;
    }
    for (i = 0; i < 2; i++) {
        g_jis_lines92[i].pix = 0;
        g_jis_lines92[i].list.textures = 0;
        g_jis_lines92[i].list.nbTexture = 0;
    }
}

/* Shift JIS to JIS */
short sjis_to_jis(short c)
{
    short r;
    unsigned char hi;
    unsigned char lo;
    unsigned char odd;

    r = 0;
    lo = c;
    hi = c >> 8;
    if (hi >= 64 && hi <= 126) {
    } else if (hi >= 128 && hi <= 158) {
        hi--;
    } else if (hi >= 159 && hi <= 252) {
    }
    if (hi >= 64 && hi <= 157) {
        hi -= 31;
        odd = 0;
    } else if (hi >= 159 && hi <= 252) {
        hi -= 126;
        odd = 1;
    }
    if (lo >= 129 && lo <= 159) {
        lo -= 129;
    } else if (lo >= 224 && lo <= 255) {
        lo -= 193;
    }
    lo <<= 1;
    lo |= odd;
    lo += 33;
    r = hi | (lo << 8);
    return r;
    return;
}

short ascii_to_jis_character(unsigned char c)
{
    short r;
    unsigned char hi;
    unsigned char lo;

    r = 0;
    lo = 41;
    hi = c;
    r = hi | (lo << 8);
    return r;
    return;
}

short digit_to_sjis(unsigned char c)
{
    short r;
    unsigned char hi;
    unsigned char lo;

    r = 0;
    hi = 130;
    lo = 79;
    lo += c;
    r = hi | (lo << 8);
    return r;
    return;
}

short digit_to_jis(unsigned char c)
{
    short r;

    r = 0;
    r = c + 9008;
    return r;
    return;
}

short digit_to_jis_narrow(unsigned char c)
{
    short r;

    r = 0;
    r = c + 10544;
    return r;
    return;
}

/* JIS to Shift JIS */
short jis_to_sjis(short c)
{
    short r;
    unsigned char lo;
    unsigned char hi;
    unsigned char odd;

    r = 0;
    hi = c >> 8;
    lo = c;
    hi -= 33;
    odd = hi & 1;
    hi = hi >> 1;
    if (hi >= 0 && hi <= 30) {
        hi += 129;
    } else if (hi >= 31 && hi <= 46) {
        hi += 193;
    }
    if (odd == 0) {
        lo += 31;
        if (lo >= 64 && lo <= 126) {
        } else if (lo >= 127 && lo <= 157) {
            lo++;
        }
    } else if (odd == 1) {
        lo += 126;
    }
    r = hi | (lo << 8);
    return r;
    return;
}

/* ASCII to its wide form */
void *ascii_to_wide(char *str, short *dst)
{
    short *start;
    unsigned char i;
    unsigned char k;

    start = dst;
    k = 0;
    i = 0;
    for (i = 0; i < 16; i++) {
        if (*str == 0) {
            break;
        }
        for (k = 0; k < 64; k++) {
            if (*str == g_8C1321C2[k].c) {
                *dst = g_8C1321C2[k].wide;
                str++;
                dst++;
                break;
            }
        }
    }
    return start;
}

unsigned char name_character_ok(char c)
{
    unsigned char found;
    unsigned char i;

    found = 0;
    i = 0;
    for (i = 0; i < 64; i++) {
        if (g_8C1321C2[i].c == c) {
            found = 1;
            break;
        }
    }
    return found;
    return;
}

void name_cut(char *str)
{
    unsigned char i;

    i = 0;
    for (i = 0; i < 16; i++) {
        if (name_character_ok(*str)) {
            str++;
        } else {
            *str = 0;
            break;
        }
    }
}

/* one character: the picture in texture memory, plain, reversed or turned */
void jis_draw_character(float x, float y, float z, unsigned char alpha, long trans, unsigned short size, unsigned long col, unsigned long back, unsigned char flip)
{
    VERTEX v[4];
    VERTEX *p;
    UV uv[4];
    CORNER *q;
    long i;

    uv[0].u = 0.0f;
    uv[0].v = 0.0f;
    uv[1].u = 0.0f;
    uv[1].v = (float)size / (float)g_jis_texture_size;
    uv[2].u = (float)size / (float)g_jis_texture_size;
    uv[2].v = 0.0f;
    uv[3].u = (float)size / (float)g_jis_texture_size;
    uv[3].v = (float)size / (float)g_jis_texture_size;
    i = flip * 4;
    p = v;
    q = &g_8C1322C4[i++];
    col &= 0xFFFFFF;
    p->x = x;
    p->y = y;
    p->z = z;
    p->u = uv[q->u].u;
    p->v = uv[q->v].v;
    p->col = (alpha << 24) | col;
    p->back = back;
    p++;
    q++;
    p->x = v[0].x;
    p->y = v[0].y + (float)size;
    p->z = z;
    p->u = uv[q->u].u;
    p->v = uv[q->v].v;
    p->col = (alpha << 24) | col;
    p->back = back;
    p++;
    q++;
    p->x = v[0].x + (float)size;
    p->y = v[0].y;
    p->z = z;
    p->u = uv[q->u].u;
    p->v = uv[q->v].v;
    p->col = (alpha << 24) | col;
    p->back = back;
    p++;
    q++;
    p->x = v[0].x + (float)size;
    p->y = v[0].y + (float)size;
    p->z = z;
    p->u = uv[q->u].u;
    p->v = uv[q->v].v;
    p->col = (alpha << 24) | col;
    p->back = back;
    njDrawTextureHEx(v, 4, trans);
}

/* a digit */
void jis_draw_digit(float x, float y, unsigned char digit, unsigned char alpha, unsigned long col, unsigned long back, unsigned char flip)
{
    unsigned char i;
    long unk0[2];

    g_jis_digits[0].cur = g_jis_digits[0].pix;
    njSetTexture(&g_jis_digits[0].list);
    njSetTextureNum(0);
    for (i = 0; i < 10; i++) {
        if (i == digit) {
            break;
        }
        g_jis_digits[0].cur += g_jis_texture_size * g_jis_pixel_bytes;
    }
    njSetTextureNum(digit);
    jis_draw_character(x, y, 17.0f, alpha, 1, g_jis_step_y, col, back, flip);
}

/* a line of up to 18 characters */
void jis_draw_line18(float x, float y, char *str, unsigned char slot, short first, unsigned char alpha, unsigned long col, unsigned long back, unsigned char flip)
{
    SETTING *set;

    set = &g_game_settings;
    if (set->b4 == 0) {
        jis_draw_line18_sjis(x, y, str, slot, first, alpha, col, back, flip);
    } else {
        jis_draw_line18_ascii(x, y, str, slot, first, alpha, col, back, flip);
    }
}

void jis_draw_line18_sjis(float x, float y, char *str, unsigned char slot, short first, unsigned char alpha, unsigned long col, unsigned long back, unsigned char flip)
{
    long n;
    long unk84;
    short *p;
    unsigned char k;
    char buf[38];
    long unk4[9];
    float left;

    left = x;
    njSetTexture(&g_jis_lines18[slot].list);
    n = 0;
    k = 0;
    g_jis_lines18[slot].cur = g_jis_lines18[slot].pix;
    sprintf(buf, "%s", str);
    *(buf + strlen(buf) + 1) = 0;
    p = (short *)buf;
    while (*p != 0) {
        while (*p == 2573 || *p == 3338) {
            x = left;
            y += (float)g_jis_step_y;
            k = 0;
            p++;
        }
        g_jis_lines18[slot].cur += g_jis_texture_size * g_jis_pixel_bytes;
        njSetTextureNum((first + n));
        jis_draw_character(((float)((k * g_jis_step_x)) + x), y, 17.0f, alpha, 1, g_jis_step_y, col, back, flip);
        n++;
        k++;
        p++;
    }
}

void jis_draw_line18_ascii(float x, float y, char *str, unsigned char slot, short first, unsigned char alpha, unsigned long col, unsigned long back, unsigned char flip)
{
    long n;
    long unk84;
    short *p;
    unsigned char k;
    char buf[38];
    short wide[18];
    float left;

    left = x;
    njSetTexture(&g_jis_lines18[slot].list);
    n = 0;
    k = 0;
    g_jis_lines18[slot].cur = g_jis_lines18[slot].pix;
    sprintf(buf, "%s", str);
    *(buf + strlen(buf) + 1) = 0;
    p = ascii_to_jis(buf, wide);
    while (*p != 0) {
        while (*p == 2573 || *p == 3338) {
            x = left;
            y += (float)g_jis_step_y;
            k = 0;
            p++;
        }
        g_jis_lines18[slot].cur += g_jis_texture_size * g_jis_pixel_bytes;
        njSetTextureNum((first + n));
        jis_draw_character(((float)((k * g_jis_step_x)) + x), y, 17.0f, alpha, 1, g_jis_step_y, col, back, flip);
        n++;
        k++;
        p++;
    }
}

/* one of up to 92 */
void jis_draw_line92(float x, float y, char *str, unsigned char slot, short first, unsigned char alpha, unsigned long col, unsigned long back, unsigned char flip)
{
    SETTING *set;

    set = &g_game_settings;
    if (set->b4 == 0) {
        jis_draw_line92_sjis(x, y, str, slot, first, alpha, col, back, flip);
    } else {
        jis_draw_line92_ascii(x, y, str, slot, first, alpha, col, back, flip);
    }
}

void jis_draw_line92_sjis(float x, float y, char *str, unsigned char slot, short first, unsigned char alpha, unsigned long col, unsigned long back, unsigned char flip)
{
    long n;
    long unk204;
    short *p;
    unsigned char k;
    char buf[194];
    float left;

    left = x;
    njSetTexture(&g_jis_lines92[slot].list);
    n = 0;
    k = 0;
    g_jis_lines92[slot].cur = g_jis_lines92[slot].pix;
    sprintf(buf, "%s", str);
    *(buf + strlen(buf) + 1) = 0;
    p = (short *)buf;
    while (*p != 0) {
        while (*p == 2573 || *p == 3338) {
            x = left;
            y += (float)g_jis_step_y;
            k = 0;
            p++;
        }
        g_jis_lines92[slot].cur += g_jis_texture_size * g_jis_pixel_bytes;
        njSetTextureNum((first + n));
        jis_draw_character(((float)((k * g_jis_step_x)) + x), y, 17.0f, alpha, 1, g_jis_step_y, col, back, flip);
        n++;
        k++;
        p++;
    }
}

void jis_draw_line92_ascii(float x, float y, char *str, unsigned char slot, short first, unsigned char alpha, unsigned long col, unsigned long back, unsigned char flip)
{
    long n;
    long unk400;
    short *p;
    unsigned char k;
    char buf[194];
    short wide[98];
    float left;

    left = x;
    njSetTexture(&g_jis_lines92[slot].list);
    n = 0;
    k = 0;
    g_jis_lines92[slot].cur = g_jis_lines92[slot].pix;
    sprintf(buf, "%s", str);
    *(buf + strlen(buf) + 1) = 0;
    p = ascii_to_jis(buf, wide);
    while (*p != 0) {
        while (*p == 2573 || *p == 3338) {
            x = left;
            y += (float)g_jis_step_y;
            k = 0;
            p++;
        }
        g_jis_lines92[slot].cur += g_jis_texture_size * g_jis_pixel_bytes;
        njSetTextureNum((first + n));
        jis_draw_character(((float)((k * g_jis_step_x)) + x), y, 17.0f, alpha, 1, g_jis_step_y, col, back, flip);
        n++;
        k++;
        p++;
    }
}

/* one of up to 184 */
void jis_draw_line184(float x, float y, char *str, short first, unsigned char alpha, unsigned long col, unsigned long back, unsigned char flip)
{
    SETTING *set;

    set = &g_game_settings;
    if (set->b4 == 0) {
        jis_draw_line184_sjis(x, y, str, first, alpha, col, back, flip);
    } else {
        jis_draw_line184_ascii(x, y, str, first, alpha, col, back, flip);
    }
}

void jis_draw_line184_sjis(float x, float y, char *str, short first, unsigned char alpha, unsigned long col, unsigned long back, unsigned char flip)
{
    long unk796;
    long n;
    long unk784[2];
    short *p;
    unsigned char k;
    char buf[386];
    long unk4[97];
    float left;

    left = x;
    njSetTexture(&g_jis_line184[0].list);
    n = 0;
    k = 0;
    g_jis_line184[0].cur = g_jis_line184[0].pix;
    sprintf(buf, "%s", str);
    *(buf + strlen(buf) + 1) = 0;
    p = (short *)buf;
    while (*p != 0) {
        while (*p == 2573 || *p == 3338) {
            x = left;
            y += (float)g_jis_step_y;
            k = 0;
            p++;
        }
        g_jis_line184[0].cur += g_jis_texture_size * g_jis_pixel_bytes;
        njSetTextureNum((first + n));
        jis_draw_character(((float)((k * g_jis_step_x)) + x), y, 17.0f, alpha, 1, g_jis_step_y, col, back, flip);
        n++;
        k++;
        p++;
    }
}

/* the codes of a string, to see them */
void jis_draw_codes(short *str)
{
    short *p;
    unsigned short c;
    long left;
    long x;
    long y;

    p = str;
    x = 1;
    y = 48;
    left = x;
    while (*p != 0) {
        while (*p == 2573 || *p == 3338) {
            x = left;
            y++;
            p++;
        }
        c = *p;
        njPrint(((x << 16) | y), "%4X", c);
        p++;
        x += 5;
    }
}

void jis_draw_line184_ascii(float x, float y, char *str, short first, unsigned char alpha, unsigned long col, unsigned long back, unsigned char flip)
{
    long unk788;
    long n;
    short *p;
    unsigned char k;
    char buf[386];
    short wide[194];
    float left;

    left = x;
    njSetTexture(&g_jis_line184[0].list);
    n = 0;
    k = 0;
    g_jis_line184[0].cur = g_jis_line184[0].pix;
    sprintf(buf, "%s", str);
    *(buf + strlen(buf) + 1) = 0;
    p = ascii_to_jis(buf, wide);
    while (*p != 0) {
        while (*p == 2573 || *p == 3338) {
            x = left;
            y += (float)g_jis_step_y;
            k = 0;
            p++;
        }
        g_jis_line184[0].cur += g_jis_texture_size * g_jis_pixel_bytes;
        njSetTextureNum((first + n));
        jis_draw_character(((float)((k * g_jis_step_x)) + x), y, 17.0f, alpha, 1, g_jis_step_y, col, back, flip);
        n++;
        k++;
        p++;
    }
}

void jis_text_pixels(char *str, unsigned short *dst)
{
    SETTING *set;

    set = &g_game_settings;
    if (set->b4 == 0) {
        jis_text_pixels_sjis(str, dst);
    } else {
        jis_text_pixels_ascii(str, dst);
    }
}

void jis_text_pixels_sjis(char *str, unsigned short *dst)
{
    short no;
    short c;
    short *p;
    char buf[386];
    long unk4[97];
    unsigned short *d;

    d = dst;
    sprintf(buf, "%s", str);
    *(buf + strlen(str) + 1) = 0;
    p = (short *)buf;
    while (*p != 0) {
        while (*p == 2573 || *p == 3338) {
            p++;
        }
        c = sjis_to_jis(*p);
        no = jis_index(c);
        jis_glyph_draw(no, d);
        d += g_jis_texture_size * g_jis_pixel_bytes;
        p++;
    }
}

void jis_text_pixels_ascii(char *str, unsigned short *dst)
{
    short no;
    short *p;
    char buf[386];
    short wide[194];
    unsigned short *d;

    d = dst;
    sprintf(buf, "%s", str);
    *(buf + strlen(str) + 1) = 0;
    p = ascii_to_jis(buf, wide);
    while (*p != 0) {
        while (*p == 2573 || *p == 3338) {
            p++;
        }
        no = jis_index(*p);
        jis_glyph_draw(no, d);
        d += g_jis_texture_size * g_jis_pixel_bytes;
        p++;
    }
}

void jis_digits_pixels(void)
{
    SETTING *set;

    set = &g_game_settings;
    if (set->b4 == 0) {
        jis_digits_pixels_wide();
    } else {
        jis_digits_pixels_narrow();
    }
}

void jis_digits_pixels_wide(void)
{
    unsigned char i;
    short c;
    short no;
    long unk4;
    unsigned short *d;

    d = g_jis_digits[0].pix;
    for (i = 0; i < 10; i++) {
        c = digit_to_jis(i);
        no = jis_index(c);
        jis_glyph_draw(no, d);
        d += g_jis_texture_size * g_jis_pixel_bytes;
    }
}

void jis_digits_pixels_narrow(void)
{
    unsigned char i;
    short c;
    short no;
    long unk4;
    unsigned short *d;

    d = g_jis_digits[0].pix;
    for (i = 0; i < 10; i++) {
        c = digit_to_jis_narrow(i);
        no = jis_index(c);
        jis_glyph_draw(no, d);
        d += g_jis_texture_size * g_jis_pixel_bytes;
    }
}

/* ASCII to half-width JIS, the line ends as they are */
short *ascii_to_jis(char *str, short *dst)
{
    short *start;
    short c;

    c = 0;
    start = dst;
    while (*str != 0) {
        while (*str == 10 || *str == 13) {
            *dst = 2573;
            dst++;
            str += 2;
        }
        c = ascii_to_jis_character(*str);
        *dst = c;
        str++;
        dst++;
    }
    *dst = 0;
    return start;
    return;
}

short *jis_text_to_sjis(short *str)
{
    short *start;
    short c;

    c = 0;
    start = str;
    while (*str != 0) {
        while (*str == 2573 || *str == 3338) {
            str++;
        }
        *str = jis_to_sjis(*str);
        str++;
    }
    return start;
    return;
}

void jis_font_free(void)
{
    long unk0;

    jis_text_clear();
    jis_text2_clear();
}

void jis_text_clear(void)
{
    unsigned short i;

    for (i = 0; i < 386; i++) {
        g_8C373E64[i] = 0;
    }
}

void jis_text2_clear(void)
{
    unsigned short i;

    for (i = 0; i < 194; i++) {
        g_8C373FE6[i] = 0;
    }
}

void jis_text_copy(char *str)
{
    unsigned short i;

    i = 0;
    while (*str != 0) {
        g_8C373E64[i] = *str;
        str++;
        i++;
        if (i >= 384) {
            g_8C373E64[i] = 0;
            g_8C373E64[i + 1] = 0;
            break;
        }
    }
}

void jis_text2_copy(char *str)
{
    unsigned short i;

    i = 0;
    while (*str != 0) {
        g_8C373FE6[i] = *str;
        str++;
        i++;
        if (i >= 192) {
            g_8C373FE6[i] = 0;
            g_8C373FE6[i + 1] = 0;
            break;
        }
    }
}

/* load the font in a task */
void jis_font_load(char *name, unsigned char prio)
{
    long unk4;
    LOADER *w;

    g_jis_task_done = 0;
    w = task_start(jis_font_task, "AWF DATA LOAD", prio, 8, 0)->work;
    w->b1 = 0;
    w->b0 = 0;
    w->l4 = name;
}

/* AWF DATA LOAD */
void jis_font_task(TASK *t)
{
    LOADER *w;

    w = t->work;
    switch (w->b1) {
    case 0:
        file_slots_clear();
        g_8C3740C4 = 0;
        g_file_packed = 0;
        w->b1 = 1;
    case 1:
        g_8C3740C4 = file_load_step(w->l4, 1);
        if (g_8C3740C4 == 1) {
            g_jis_font_file = g_file_packed;
            g_file_packed = 0;
            g_jis_task_done = 1;
            task_end(t);
        }
        break;
    }
}

/* 1 when it is done */
char jis_font_status(void)
{
    char r;

    switch (g_jis_task_done) {
    case 0:
        r = 0;
        break;
    case 1:
        r = 1;
        break;
    default:
        r = -1;
        break;
    }
    return r;
    return;
}

/* send the textures of one kind of line in a task */
void jis_textures_start(unsigned char kind, unsigned char prio)
{
    long unk4;
    LINES *w;

    g_jis_task_done = 0;
    switch (kind) {
    case 0:
        w = task_start(jis_textures_18_task, "AWF DATA TRANS", prio, 5, 0)->work;
        w->b2 = 0;
        w->b4 = 0;
        w->b3 = 24;
        jis_lines18_make();
        break;
    case 1:
        w = task_start(jis_textures_92_task, "AWF DATA TRANS", prio, 5, 0)->work;
        w->b2 = 1;
        w->b4 = 0;
        w->b3 = 2;
        jis_lines92_make();
        break;
    case 2:
        w = task_start(jis_textures_184_task, "AWF DATA TRANS", prio, 5, 0)->work;
        w->b2 = 2;
        w->b4 = 0;
        w->b3 = 1;
        jis_line184_make();
        break;
    case 3:
        w = task_start(jis_textures_digits_task, "AWF DATA TRANS", prio, 5, 0)->work;
        w->b2 = 3;
        w->b4 = 0;
        w->b3 = 1;
        jis_digits_make();
        break;
    }
    w->b1 = 0;
    w->b0 = 0;
}

void jis_textures_184_task(TASK *t)
{
    LINES *w;

    w = t->work;
    if (textures_load_in_time(&g_jis_line184[w->b4].list)) {
        w->b4++;
        if (w->b4 >= w->b3) {
            g_jis_task_done = 1;
            task_end(t);
        }
    }
}

void jis_textures_digits_task(TASK *t)
{
    LINES *w;

    w = t->work;
    if (textures_load_in_time(&g_jis_digits[w->b4].list)) {
        w->b4++;
        if (w->b4 >= w->b3) {
            g_jis_task_done = 1;
            task_end(t);
        }
    }
}

void jis_textures_18_task(TASK *t)
{
    LINES *w;

    w = t->work;
    if (textures_load_in_time(&g_jis_lines18[w->b4].list)) {
        w->b4++;
        if (w->b4 >= w->b3) {
            g_jis_task_done = 1;
            task_end(t);
        }
    }
}

void jis_textures_92_task(TASK *t)
{
    LINES *w;

    w = t->work;
    if (textures_load_in_time(&g_jis_lines92[w->b4].list)) {
        w->b4++;
        if (w->b4 >= w->b3) {
            g_jis_task_done = 1;
            task_end(t);
        }
    }
}

/* load textures while there is time in the frame: 1 when all are */
char textures_load_in_time(NJS_TEXLIST *tl)
{
    long unk8[5];
    unsigned long used;
    long r;

    r = 0;
    while ((used = (unsigned long)frame_time_ms()) < 14) {
        r = nuLoadTextureReq(tl);
        if (r == -1) {
            r = nuLoadTextureReq(tl);
        }
        if (r == 1) {
            break;
        }
    }
    if (r == 0) {
        return 0;
    }
    return 1;
    return;
}

void jis_digits_make(void)
{
    unsigned short *d;
    long i;
    long unk0;

    g_jis_digits[0].pix = syCalloc(1, g_jis_texture_size * 20u * g_jis_pixel_bytes);
    d = g_jis_digits[0].pix;
    g_jis_digits[0].list.textures = &g_jis_digits[0].names[0];
    g_jis_digits[0].list.nbTexture = 10;
    for (i = 0; i < 10; i++) {
        njSetTextureInfo(&g_jis_digits[0].infos[i], d, 2304, g_jis_texture_size, g_jis_pixel_bytes);
        njSetTextureName(&g_jis_digits[0].names[i], &g_jis_digits[0].infos[i], (i + 1280), 0x40800000);
        d += g_jis_texture_size * g_jis_pixel_bytes;
    }
}

void jis_lines18_make(void)
{
    unsigned short *d;
    long k;
    long i;
    long unk0;

    for (k = 0; k < 24; k++) {
        g_jis_lines18[k].pix = syCalloc(1, g_jis_texture_size * 36u * g_jis_pixel_bytes);
        d = g_jis_lines18[k].pix;
        g_jis_lines18[k].list.textures = &g_jis_lines18[k].names[0];
        g_jis_lines18[k].list.nbTexture = 18;
        njSetTexture(&g_jis_lines18[k].list);
        for (i = 0; i < 18; i++) {
            njSetTextureInfo(&g_jis_lines18[k].infos[i], d, 2304, g_jis_texture_size, g_jis_pixel_bytes);
            njSetTextureName(&g_jis_lines18[k].names[i], &g_jis_lines18[k].infos[i], ((k * 18 + i) + 1536), 0x40800000);
            d += g_jis_texture_size * g_jis_pixel_bytes;
        }
    }
}

void jis_lines92_make(void)
{
    unsigned short *d;
    long k;
    long i;
    long unk0;

    for (k = 0; k < 2; k++) {
        g_jis_lines92[k].pix = syCalloc(1, g_jis_texture_size * 184u * g_jis_pixel_bytes);
        d = g_jis_lines92[k].pix;
        g_jis_lines92[k].list.textures = &g_jis_lines92[k].names[0];
        g_jis_lines92[k].list.nbTexture = 92;
        njSetTexture(&g_jis_lines92[k].list);
        for (i = 0; i < 92; i++) {
            njSetTextureInfo(&g_jis_lines92[k].infos[i], d, 2304, g_jis_texture_size, g_jis_pixel_bytes);
            njSetTextureName(&g_jis_lines92[k].names[i], &g_jis_lines92[k].infos[i], (((k * 92) + i) + 2048), 0x40800000);
            d += g_jis_texture_size * g_jis_pixel_bytes;
        }
    }
}

void jis_line184_make(void)
{
    unsigned short *d;
    long k;
    long i;
    long unk0;

    g_jis_line184[0].pix = syCalloc(1, g_jis_texture_size * 368u * g_jis_pixel_bytes);
    d = g_jis_line184[0].pix;
    g_jis_line184[0].list.textures = &g_jis_line184[0].names[0];
    g_jis_line184[0].list.nbTexture = 184;
    for (i = 0; i < 184; i++) {
        njSetTextureInfo(&g_jis_line184[0].infos[i], d, 2304, g_jis_texture_size, g_jis_pixel_bytes);
        njSetTextureName(&g_jis_line184[0].names[i], &g_jis_line184[0].infos[i], (((k * 184) + i) + 5376), 0x40800000);
        d += g_jis_texture_size * g_jis_pixel_bytes;
    }
}

/* put new characters in textures already sent */
void jis_text_reload(char *str, unsigned short *dst, NJS_TEXLIST *tl, short first)
{
    SETTING *set;

    set = &g_game_settings;
    if (set->b4 == 0) {
        jis_text_reload_sjis(str, dst, tl, first);
    } else {
        jis_text_reload_ascii(str, dst, tl, first);
    }
}

void jis_text_reload_sjis(char *str, unsigned short *dst, NJS_TEXLIST *tl, short first)
{
    long n;
    short *p;
    char buf[386];
    unsigned short *d;

    d = dst;
    sprintf(buf, "%s", str);
    *(buf + strlen(str) + 1) = 0;
    p = (short *)buf;
    njSetTexture(tl);
    n = 0;
    while (*p != 0) {
        while (*p == 2573 || *p == 3338) {
            p++;
        }
        nuReLoadTextureNum((first + n), d, 0x40000000, 0);
        d += g_jis_texture_size * g_jis_pixel_bytes;
        n++;
        p++;
    }
}

void jis_text_reload_ascii(char *str, unsigned short *dst, NJS_TEXLIST *tl, short first)
{
    long n;
    short *p;
    char buf[386];
    short wide[194];
    unsigned short *d;

    d = dst;
    sprintf(buf, "%s", str);
    *(buf + strlen(str) + 1) = 0;
    p = ascii_to_jis(buf, wide);
    njSetTexture(tl);
    n = 0;
    while (*p != 0) {
        while (*p == 2573 || *p == 3338) {
            p++;
        }
        nuReLoadTextureNum((first + n), d, 0x40000000, 0);
        d += g_jis_texture_size * g_jis_pixel_bytes;
        n++;
        p++;
    }
}

void jis_digits_reload(void)
{
    SETTING *set;

    set = &g_game_settings;
    if (set->b4 == 0) {
        jis_digits_reload_wide();
    } else {
        jis_digits_reload_narrow();
    }
}

void jis_digits_reload_wide(void)
{
    unsigned char i;
    unsigned short *d;

    d = g_jis_digits[0].pix;
    njSetTexture(&g_jis_digits[0].list);
    for (i = 0; i < 10; i++) {
        nuReLoadTextureNum(i, d, 0x40000000, 0);
        d += g_jis_texture_size * g_jis_pixel_bytes;
    }
}

void jis_digits_reload_narrow(void)
{
    unsigned char i;
    unsigned short *d;

    d = g_jis_digits[0].pix;
    njSetTexture(&g_jis_digits[0].list);
    for (i = 0; i < 10; i++) {
        nuReLoadTextureNum(i, d, 0x40000000, 0);
        d += g_jis_texture_size * g_jis_pixel_bytes;
    }
}

long jis_time_mark(void)
{
    long now;

    now = syTmrGetCount();
    return now;
    return;
}

/* milliseconds since then */
float jis_time_since(unsigned long since)
{
    unsigned long now;
    unsigned long us;
    float ms;

    now = syTmrGetCount();
    us = syTmrDiffCount(since, now);
    us = syTmrCountToMicro(us);
    ms = (float)us / 1000.0f;
    return ms;
    return;
}
