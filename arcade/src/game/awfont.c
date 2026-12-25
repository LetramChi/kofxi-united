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

extern SETTING g_8C369E10;
extern void *g_8C12ED94;                /* what the message font's loader has read */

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
TASK *f_8C079918(void (*func)(TASK *t), char *name, long prio, long size, TASK *parent);
void f_8C079A54(TASK *t);
unsigned short f_8C07A52A(long port, long kind);
float f_8C095064(void);
void f_8C0A9CB8(void);
char f_8C0C9AB0(char *name, long a);

void f_8C0EF9C4(unsigned char size);
void f_8C0EFAE0(long unk);
short f_8C0EFB54(short c);
void f_8C0EFB8A(short no, unsigned short *dst);
void f_8C0EFCC4(void);
void f_8C0EFCF8(void);
void f_8C0EFE68(void);
void f_8C0EFF18(unsigned short *pal);
void f_8C0EFF5C(unsigned long col, unsigned char no);
void f_8C0EFFFC(unsigned char v, unsigned char which, unsigned char no);
void f_8C0F0184(void);
void f_8C0F033E(void);
short f_8C0F04CC(short c);
short f_8C0F05EC(unsigned char c);
short f_8C0F061C(unsigned char c);
short f_8C0F0658(unsigned char c);
short f_8C0F067A(unsigned char c);
short f_8C0F06A0(short c);
void *f_8C0F0772(char *str, short *dst);
unsigned char f_8C0F0804(char c);
void f_8C0F0858(char *str);
void f_8C0F08A4(float x, float y, float z, unsigned char alpha, long trans, unsigned short size, unsigned long col, unsigned long back, unsigned char flip);
void f_8C0F0BD0(float x, float y, unsigned char digit, unsigned char alpha, unsigned long col, unsigned long back, unsigned char flip);
void f_8C0F0CC0(float x, float y, char *str, unsigned char slot, short first, unsigned char alpha, unsigned long col, unsigned long back, unsigned char flip);
void f_8C0F0D56(float x, float y, char *str, unsigned char slot, short first, unsigned char alpha, unsigned long col, unsigned long back, unsigned char flip);
void f_8C0F0F3A(float x, float y, char *str, unsigned char slot, short first, unsigned char alpha, unsigned long col, unsigned long back, unsigned char flip);
void f_8C0F112E(float x, float y, char *str, unsigned char slot, short first, unsigned char alpha, unsigned long col, unsigned long back, unsigned char flip);
void f_8C0F11C2(float x, float y, char *str, unsigned char slot, short first, unsigned char alpha, unsigned long col, unsigned long back, unsigned char flip);
void f_8C0F13DC(float x, float y, char *str, unsigned char slot, short first, unsigned char alpha, unsigned long col, unsigned long back, unsigned char flip);
void f_8C0F160C(float x, float y, char *str, short first, unsigned char alpha, unsigned long col, unsigned long back, unsigned char flip);
void f_8C0F1690(float x, float y, char *str, short first, unsigned char alpha, unsigned long col, unsigned long back, unsigned char flip);
void f_8C0F187E(short *str);
void f_8C0F1910(float x, float y, char *str, short first, unsigned char alpha, unsigned long col, unsigned long back, unsigned char flip);
void f_8C0F1B0E(char *str, unsigned short *dst);
void f_8C0F1B48(char *str, unsigned short *dst);
void f_8C0F1C58(char *str, unsigned short *dst);
void f_8C0F1D60(void);
void f_8C0F1D84(void);
void f_8C0F1DF4(void);
short *f_8C0F1E88(char *str, short *dst);
short *f_8C0F1F08(short *str);
void f_8C0F1F76(void);
void f_8C0F1F8A(void);
void f_8C0F1FB6(void);
void f_8C0F1FEA(char *str);
void f_8C0F2048(char *str);
void f_8C0F20B8(char *name, unsigned char prio);
void f_8C0F2110(TASK *t);
char f_8C0F21A0(void);
void f_8C0F21DC(unsigned char kind, unsigned char prio);
void f_8C0F231C(TASK *t);
void f_8C0F237C(TASK *t);
void f_8C0F23DC(TASK *t);
void f_8C0F243C(TASK *t);
char f_8C0F249C(NJS_TEXLIST *tl);
void f_8C0F251C(void);
void f_8C0F2624(void);
void f_8C0F27B0(void);
void f_8C0F2934(void);
void f_8C0F2A4C(char *str, unsigned short *dst, NJS_TEXLIST *tl, short first);
void f_8C0F2A94(char *str, unsigned short *dst, NJS_TEXLIST *tl, short first);
void f_8C0F2BB4(char *str, unsigned short *dst, NJS_TEXLIST *tl, short first);
void f_8C0F2CE4(void);
void f_8C0F2D08(void);
void f_8C0F2D78(void);
long f_8C0F2DF4(void);
float f_8C0F2E24(unsigned long since);
void f_8C0F08A4(float x, float y, float z, unsigned char alpha, long trans, unsigned short size, unsigned long col, unsigned long back, unsigned char flip);

unsigned char *g_8C1321B0 = 0;          /* the font's file */
unsigned short g_8C1321B4[4] = { 0x0000, 0xA108, 0xC210, 0x8000 };
long g_8C1321BC = 0;                    /* the palette has changed */
char g_8C1321C0 = 0;                    /* the task has ended */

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
unsigned char g_8C36A4C0;               /* how far the next character is */
unsigned char g_8C36A4C1;               /* and the next line */
DIGITS g_8C36A4C4[1];
LINE18 g_8C36A6B4[24];
LINE184 g_8C36F934[1];
LINE92 g_8C371BC4[2];
char g_8C373E64[386];
char g_8C373FE6[194];
unsigned char g_8C3740A8[4];            /* nothing refers to it */
unsigned short g_8C3740AC[4];           /* the palette */
long g_8C3740B4;                        /* the bytes of a character in the file */
unsigned short g_8C3740B8;              /* its height */
unsigned short g_8C3740BA;              /* the bytes of a row */
unsigned short g_8C3740BC;              /* the texture's size */
long g_8C3740C0;
char g_8C3740C4;

/* choose the font: 16 or 24 dots */
void f_8C0EF9C4(unsigned char size)
{
    SETTING *set;

    set = &g_8C369E10;
    f_8C0EFF18(g_8C1321B4);
    f_8C0EFF5C(-1, 3);
    if (size == 24) {
        g_8C3740BA = 6;
        g_8C3740B8 = 24;
        g_8C3740BC = 32;
        g_8C3740C0 = 32;
        f_8C0F20B8("jch24x24.fon", 4);
        g_8C36A4C1 = 24;
        if (set->b4 == 0) {
            g_8C36A4C0 = 24;
        } else {
            g_8C36A4C0 = 12;
        }
    } else if (size == 16) {
        g_8C3740BA = 4;
        g_8C3740B8 = 16;
        g_8C3740BC = 16;
        g_8C3740C0 = 16;
        f_8C0F20B8("jch16x16.fon", 4);
        g_8C36A4C1 = 16;
        if (set->b4 == 0) {
            g_8C36A4C0 = 16;
        } else {
            g_8C36A4C0 = 9;
        }
    } else {
    }
    g_8C3740B4 = (g_8C3740BA * g_8C3740B8) + 16;
}

/* a button changes the filter of the textures */
void f_8C0EFAE0(long unk)
{
    long unk4[12];
    unsigned short keys;

    keys = 0;
    keys = f_8C07A52A(0, 2);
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
short f_8C0EFB54(short c)
{
    short lo;
    short hi;

    hi = (c >> 8) & 255;
    lo = c & 255;
    return (lo + ((hi - 33) * 94)) - 33;
    return;
}

/* a character, two bits a dot, to the texture */
void f_8C0EFB8A(short no, unsigned short *dst)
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

    src = ((no * g_8C3740B4) + g_8C1321B0) + 16;
    for (i = 0; i < g_8C3740B8; i++) {
        d = dst;
        for (j = 0; j < g_8C3740BA; j++) {
            bits = *src++;
            mask = 192;
            shift = 6;
            for (k = 0; k < 4; k++) {
                pix = (bits & mask) >> shift;
                if (pix-- == 0) {
                    *d = g_8C3740AC[0];
                } else if (pix-- == 0) {
                    *d = g_8C3740AC[1];
                } else if (pix-- == 0) {
                    *d = g_8C3740AC[2];
                } else {
                    *d = g_8C3740AC[3];
                }
                d++;
                mask >>= 2;
                shift -= 2;
            }
        }
        dst += g_8C3740BC;
    }
}

void f_8C0EFCC4(void)
{
    if (g_8C1321B0) {
        syFree(g_8C1321B0);
        g_8C1321B0 = 0;
    }
    if (g_8C12ED94) {
        syFree(g_8C12ED94);
        g_8C12ED94 = 0;
    }
}

void f_8C0EFCF8(void)
{
    unsigned char i;

    for (i = 0; i < 1; i++) {
        if (g_8C36A4C4[i].pix) {
            syFree(g_8C36A4C4[i].pix);
            g_8C36A4C4[i].pix = 0;
        }
    }
    for (i = 0; i < 24; i++) {
        if (g_8C36A6B4[i].pix) {
            syFree(g_8C36A6B4[i].pix);
            g_8C36A6B4[i].pix = 0;
        }
    }
    for (i = 0; i < 1; i++) {
        if (g_8C36F934[i].pix) {
            syFree(g_8C36F934[i].pix);
            g_8C36F934[i].pix = 0;
        }
    }
    for (i = 0; i < 2; i++) {
        if (g_8C371BC4[i].pix) {
            syFree(g_8C371BC4[i].pix);
            g_8C371BC4[i].pix = 0;
        }
    }
}

/* the palette from 565 to 1555 */
void f_8C0EFE68(void)
{
    unsigned short c;
    unsigned short r;
    unsigned short g;
    unsigned short b;
    unsigned char i;

    for (i = 0; i < 4; i++) {
        c = g_8C3740AC[i];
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
        g_8C3740AC[i] = c;
    }
}

void f_8C0EFF18(unsigned short *pal)
{
    unsigned char i;

    for (i = 0; i < 4; i++) {
        g_8C3740AC[i] = *pal;
        pal++;
    }
}

void f_8C0EFF5C(unsigned long col, unsigned char no)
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
    g_8C3740AC[no] = c;
    g_8C1321BC = 1;
}

/* change one component of a colour */
void f_8C0EFFFC(unsigned char v, unsigned char which, unsigned char no)
{
    unsigned short c;
    unsigned short a;
    unsigned short r;
    unsigned short g;
    unsigned short b;

    c = 0;
    r = g_8C3740AC[no] >> 10;
    g = g_8C3740AC[no] >> 5;
    b = g_8C3740AC[no];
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
    g_8C3740AC[no] = c;
    g_8C1321BC = 1;
}

/* let everything go */
void f_8C0F0184(void)
{
    unsigned char i;

    for (i = 0; i < 1; i++) {
        if (g_8C36A4C4[i].list.textures) {
            njReleaseTexture(&g_8C36A4C4[i].list);
            g_8C36A4C4[i].list.textures = 0;
            g_8C36A4C4[i].list.nbTexture = 0;
        }
    }
    for (i = 0; i < 1; i++) {
        if (g_8C36F934[i].list.textures) {
            njReleaseTexture(&g_8C36F934[i].list);
            g_8C36F934[i].list.textures = 0;
            g_8C36F934[i].list.nbTexture = 0;
        }
    }
    for (i = 0; i < 24; i++) {
        if (g_8C36A6B4[i].list.textures) {
            njReleaseTexture(&g_8C36A6B4[i].list);
            g_8C36A6B4[i].list.textures = 0;
            g_8C36A6B4[i].list.nbTexture = 0;
        }
    }
    for (i = 0; i < 2; i++) {
        if (g_8C371BC4[i].list.textures) {
            njReleaseTexture(&g_8C371BC4[i].list);
            g_8C371BC4[i].list.textures = 0;
            g_8C371BC4[i].list.nbTexture = 0;
        }
    }
    f_8C0EFCC4();
    f_8C0EFCF8();
}

void f_8C0F033E(void)
{
    unsigned char i;

    g_8C1321B0 = 0;
    g_8C12ED94 = 0;
    for (i = 0; i < 1; i++) {
        g_8C36A4C4[i].pix = 0;
        g_8C36A4C4[i].list.textures = 0;
        g_8C36A4C4[i].list.nbTexture = 0;
    }
    for (i = 0; i < 1; i++) {
        g_8C36F934[i].pix = 0;
        g_8C36F934[i].list.textures = 0;
        g_8C36F934[i].list.nbTexture = 0;
    }
    for (i = 0; i < 24; i++) {
        g_8C36A6B4[i].pix = 0;
        g_8C36A6B4[i].list.textures = 0;
        g_8C36A6B4[i].list.nbTexture = 0;
    }
    for (i = 0; i < 2; i++) {
        g_8C371BC4[i].pix = 0;
        g_8C371BC4[i].list.textures = 0;
        g_8C371BC4[i].list.nbTexture = 0;
    }
}

/* Shift JIS to JIS */
short f_8C0F04CC(short c)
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

short f_8C0F05EC(unsigned char c)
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

short f_8C0F061C(unsigned char c)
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

short f_8C0F0658(unsigned char c)
{
    short r;

    r = 0;
    r = c + 9008;
    return r;
    return;
}

short f_8C0F067A(unsigned char c)
{
    short r;

    r = 0;
    r = c + 10544;
    return r;
    return;
}

/* JIS to Shift JIS */
short f_8C0F06A0(short c)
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
void *f_8C0F0772(char *str, short *dst)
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

unsigned char f_8C0F0804(char c)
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

void f_8C0F0858(char *str)
{
    unsigned char i;

    i = 0;
    for (i = 0; i < 16; i++) {
        if (f_8C0F0804(*str)) {
            str++;
        } else {
            *str = 0;
            break;
        }
    }
}

/* one character: the picture in texture memory, plain, reversed or turned */
void f_8C0F08A4(float x, float y, float z, unsigned char alpha, long trans, unsigned short size, unsigned long col, unsigned long back, unsigned char flip)
{
    VERTEX v[4];
    VERTEX *p;
    UV uv[4];
    CORNER *q;
    long i;

    uv[0].u = 0.0f;
    uv[0].v = 0.0f;
    uv[1].u = 0.0f;
    uv[1].v = (float)size / (float)g_8C3740BC;
    uv[2].u = (float)size / (float)g_8C3740BC;
    uv[2].v = 0.0f;
    uv[3].u = (float)size / (float)g_8C3740BC;
    uv[3].v = (float)size / (float)g_8C3740BC;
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
void f_8C0F0BD0(float x, float y, unsigned char digit, unsigned char alpha, unsigned long col, unsigned long back, unsigned char flip)
{
    unsigned char i;
    long unk0[2];

    g_8C36A4C4[0].cur = g_8C36A4C4[0].pix;
    njSetTexture(&g_8C36A4C4[0].list);
    njSetTextureNum(0);
    for (i = 0; i < 10; i++) {
        if (i == digit) {
            break;
        }
        g_8C36A4C4[0].cur += g_8C3740BC * g_8C3740C0;
    }
    njSetTextureNum(digit);
    f_8C0F08A4(x, y, 17.0f, alpha, 1, g_8C36A4C1, col, back, flip);
}

/* a line of up to 18 characters */
void f_8C0F0CC0(float x, float y, char *str, unsigned char slot, short first, unsigned char alpha, unsigned long col, unsigned long back, unsigned char flip)
{
    SETTING *set;

    set = &g_8C369E10;
    if (set->b4 == 0) {
        f_8C0F0D56(x, y, str, slot, first, alpha, col, back, flip);
    } else {
        f_8C0F0F3A(x, y, str, slot, first, alpha, col, back, flip);
    }
}

void f_8C0F0D56(float x, float y, char *str, unsigned char slot, short first, unsigned char alpha, unsigned long col, unsigned long back, unsigned char flip)
{
    long n;
    long unk84;
    short *p;
    unsigned char k;
    char buf[38];
    long unk4[9];
    float left;

    left = x;
    njSetTexture(&g_8C36A6B4[slot].list);
    n = 0;
    k = 0;
    g_8C36A6B4[slot].cur = g_8C36A6B4[slot].pix;
    sprintf(buf, "%s", str);
    *(buf + strlen(buf) + 1) = 0;
    p = (short *)buf;
    while (*p != 0) {
        while (*p == 2573 || *p == 3338) {
            x = left;
            y += (float)g_8C36A4C1;
            k = 0;
            p++;
        }
        g_8C36A6B4[slot].cur += g_8C3740BC * g_8C3740C0;
        njSetTextureNum((first + n));
        f_8C0F08A4(((float)((k * g_8C36A4C0)) + x), y, 17.0f, alpha, 1, g_8C36A4C1, col, back, flip);
        n++;
        k++;
        p++;
    }
}

void f_8C0F0F3A(float x, float y, char *str, unsigned char slot, short first, unsigned char alpha, unsigned long col, unsigned long back, unsigned char flip)
{
    long n;
    long unk84;
    short *p;
    unsigned char k;
    char buf[38];
    short wide[18];
    float left;

    left = x;
    njSetTexture(&g_8C36A6B4[slot].list);
    n = 0;
    k = 0;
    g_8C36A6B4[slot].cur = g_8C36A6B4[slot].pix;
    sprintf(buf, "%s", str);
    *(buf + strlen(buf) + 1) = 0;
    p = f_8C0F1E88(buf, wide);
    while (*p != 0) {
        while (*p == 2573 || *p == 3338) {
            x = left;
            y += (float)g_8C36A4C1;
            k = 0;
            p++;
        }
        g_8C36A6B4[slot].cur += g_8C3740BC * g_8C3740C0;
        njSetTextureNum((first + n));
        f_8C0F08A4(((float)((k * g_8C36A4C0)) + x), y, 17.0f, alpha, 1, g_8C36A4C1, col, back, flip);
        n++;
        k++;
        p++;
    }
}

/* one of up to 92 */
void f_8C0F112E(float x, float y, char *str, unsigned char slot, short first, unsigned char alpha, unsigned long col, unsigned long back, unsigned char flip)
{
    SETTING *set;

    set = &g_8C369E10;
    if (set->b4 == 0) {
        f_8C0F11C2(x, y, str, slot, first, alpha, col, back, flip);
    } else {
        f_8C0F13DC(x, y, str, slot, first, alpha, col, back, flip);
    }
}

void f_8C0F11C2(float x, float y, char *str, unsigned char slot, short first, unsigned char alpha, unsigned long col, unsigned long back, unsigned char flip)
{
    long n;
    long unk204;
    short *p;
    unsigned char k;
    char buf[194];
    float left;

    left = x;
    njSetTexture(&g_8C371BC4[slot].list);
    n = 0;
    k = 0;
    g_8C371BC4[slot].cur = g_8C371BC4[slot].pix;
    sprintf(buf, "%s", str);
    *(buf + strlen(buf) + 1) = 0;
    p = (short *)buf;
    while (*p != 0) {
        while (*p == 2573 || *p == 3338) {
            x = left;
            y += (float)g_8C36A4C1;
            k = 0;
            p++;
        }
        g_8C371BC4[slot].cur += g_8C3740BC * g_8C3740C0;
        njSetTextureNum((first + n));
        f_8C0F08A4(((float)((k * g_8C36A4C0)) + x), y, 17.0f, alpha, 1, g_8C36A4C1, col, back, flip);
        n++;
        k++;
        p++;
    }
}

void f_8C0F13DC(float x, float y, char *str, unsigned char slot, short first, unsigned char alpha, unsigned long col, unsigned long back, unsigned char flip)
{
    long n;
    long unk400;
    short *p;
    unsigned char k;
    char buf[194];
    short wide[98];
    float left;

    left = x;
    njSetTexture(&g_8C371BC4[slot].list);
    n = 0;
    k = 0;
    g_8C371BC4[slot].cur = g_8C371BC4[slot].pix;
    sprintf(buf, "%s", str);
    *(buf + strlen(buf) + 1) = 0;
    p = f_8C0F1E88(buf, wide);
    while (*p != 0) {
        while (*p == 2573 || *p == 3338) {
            x = left;
            y += (float)g_8C36A4C1;
            k = 0;
            p++;
        }
        g_8C371BC4[slot].cur += g_8C3740BC * g_8C3740C0;
        njSetTextureNum((first + n));
        f_8C0F08A4(((float)((k * g_8C36A4C0)) + x), y, 17.0f, alpha, 1, g_8C36A4C1, col, back, flip);
        n++;
        k++;
        p++;
    }
}

/* one of up to 184 */
void f_8C0F160C(float x, float y, char *str, short first, unsigned char alpha, unsigned long col, unsigned long back, unsigned char flip)
{
    SETTING *set;

    set = &g_8C369E10;
    if (set->b4 == 0) {
        f_8C0F1690(x, y, str, first, alpha, col, back, flip);
    } else {
        f_8C0F1910(x, y, str, first, alpha, col, back, flip);
    }
}

void f_8C0F1690(float x, float y, char *str, short first, unsigned char alpha, unsigned long col, unsigned long back, unsigned char flip)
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
    njSetTexture(&g_8C36F934[0].list);
    n = 0;
    k = 0;
    g_8C36F934[0].cur = g_8C36F934[0].pix;
    sprintf(buf, "%s", str);
    *(buf + strlen(buf) + 1) = 0;
    p = (short *)buf;
    while (*p != 0) {
        while (*p == 2573 || *p == 3338) {
            x = left;
            y += (float)g_8C36A4C1;
            k = 0;
            p++;
        }
        g_8C36F934[0].cur += g_8C3740BC * g_8C3740C0;
        njSetTextureNum((first + n));
        f_8C0F08A4(((float)((k * g_8C36A4C0)) + x), y, 17.0f, alpha, 1, g_8C36A4C1, col, back, flip);
        n++;
        k++;
        p++;
    }
}

/* the codes of a string, to see them */
void f_8C0F187E(short *str)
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

void f_8C0F1910(float x, float y, char *str, short first, unsigned char alpha, unsigned long col, unsigned long back, unsigned char flip)
{
    long unk788;
    long n;
    short *p;
    unsigned char k;
    char buf[386];
    short wide[194];
    float left;

    left = x;
    njSetTexture(&g_8C36F934[0].list);
    n = 0;
    k = 0;
    g_8C36F934[0].cur = g_8C36F934[0].pix;
    sprintf(buf, "%s", str);
    *(buf + strlen(buf) + 1) = 0;
    p = f_8C0F1E88(buf, wide);
    while (*p != 0) {
        while (*p == 2573 || *p == 3338) {
            x = left;
            y += (float)g_8C36A4C1;
            k = 0;
            p++;
        }
        g_8C36F934[0].cur += g_8C3740BC * g_8C3740C0;
        njSetTextureNum((first + n));
        f_8C0F08A4(((float)((k * g_8C36A4C0)) + x), y, 17.0f, alpha, 1, g_8C36A4C1, col, back, flip);
        n++;
        k++;
        p++;
    }
}

void f_8C0F1B0E(char *str, unsigned short *dst)
{
    SETTING *set;

    set = &g_8C369E10;
    if (set->b4 == 0) {
        f_8C0F1B48(str, dst);
    } else {
        f_8C0F1C58(str, dst);
    }
}

void f_8C0F1B48(char *str, unsigned short *dst)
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
        c = f_8C0F04CC(*p);
        no = f_8C0EFB54(c);
        f_8C0EFB8A(no, d);
        d += g_8C3740BC * g_8C3740C0;
        p++;
    }
}

void f_8C0F1C58(char *str, unsigned short *dst)
{
    short no;
    short *p;
    char buf[386];
    short wide[194];
    unsigned short *d;

    d = dst;
    sprintf(buf, "%s", str);
    *(buf + strlen(str) + 1) = 0;
    p = f_8C0F1E88(buf, wide);
    while (*p != 0) {
        while (*p == 2573 || *p == 3338) {
            p++;
        }
        no = f_8C0EFB54(*p);
        f_8C0EFB8A(no, d);
        d += g_8C3740BC * g_8C3740C0;
        p++;
    }
}

void f_8C0F1D60(void)
{
    SETTING *set;

    set = &g_8C369E10;
    if (set->b4 == 0) {
        f_8C0F1D84();
    } else {
        f_8C0F1DF4();
    }
}

void f_8C0F1D84(void)
{
    unsigned char i;
    short c;
    short no;
    long unk4;
    unsigned short *d;

    d = g_8C36A4C4[0].pix;
    for (i = 0; i < 10; i++) {
        c = f_8C0F0658(i);
        no = f_8C0EFB54(c);
        f_8C0EFB8A(no, d);
        d += g_8C3740BC * g_8C3740C0;
    }
}

void f_8C0F1DF4(void)
{
    unsigned char i;
    short c;
    short no;
    long unk4;
    unsigned short *d;

    d = g_8C36A4C4[0].pix;
    for (i = 0; i < 10; i++) {
        c = f_8C0F067A(i);
        no = f_8C0EFB54(c);
        f_8C0EFB8A(no, d);
        d += g_8C3740BC * g_8C3740C0;
    }
}

/* ASCII to half-width JIS, the line ends as they are */
short *f_8C0F1E88(char *str, short *dst)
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
        c = f_8C0F05EC(*str);
        *dst = c;
        str++;
        dst++;
    }
    *dst = 0;
    return start;
    return;
}

short *f_8C0F1F08(short *str)
{
    short *start;
    short c;

    c = 0;
    start = str;
    while (*str != 0) {
        while (*str == 2573 || *str == 3338) {
            str++;
        }
        *str = f_8C0F06A0(*str);
        str++;
    }
    return start;
    return;
}

void f_8C0F1F76(void)
{
    long unk0;

    f_8C0F1F8A();
    f_8C0F1FB6();
}

void f_8C0F1F8A(void)
{
    unsigned short i;

    for (i = 0; i < 386; i++) {
        g_8C373E64[i] = 0;
    }
}

void f_8C0F1FB6(void)
{
    unsigned short i;

    for (i = 0; i < 194; i++) {
        g_8C373FE6[i] = 0;
    }
}

void f_8C0F1FEA(char *str)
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

void f_8C0F2048(char *str)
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
void f_8C0F20B8(char *name, unsigned char prio)
{
    long unk4;
    LOADER *w;

    g_8C1321C0 = 0;
    w = f_8C079918(f_8C0F2110, "AWF DATA LOAD", prio, 8, 0)->work;
    w->b1 = 0;
    w->b0 = 0;
    w->l4 = name;
}

/* AWF DATA LOAD */
void f_8C0F2110(TASK *t)
{
    LOADER *w;

    w = t->work;
    switch (w->b1) {
    case 0:
        f_8C0A9CB8();
        g_8C3740C4 = 0;
        g_8C12ED94 = 0;
        w->b1 = 1;
    case 1:
        g_8C3740C4 = f_8C0C9AB0(w->l4, 1);
        if (g_8C3740C4 == 1) {
            g_8C1321B0 = g_8C12ED94;
            g_8C12ED94 = 0;
            g_8C1321C0 = 1;
            f_8C079A54(t);
        }
        break;
    }
}

/* 1 when it is done */
char f_8C0F21A0(void)
{
    char r;

    switch (g_8C1321C0) {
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
void f_8C0F21DC(unsigned char kind, unsigned char prio)
{
    long unk4;
    LINES *w;

    g_8C1321C0 = 0;
    switch (kind) {
    case 0:
        w = f_8C079918(f_8C0F23DC, "AWF DATA TRANS", prio, 5, 0)->work;
        w->b2 = 0;
        w->b4 = 0;
        w->b3 = 24;
        f_8C0F2624();
        break;
    case 1:
        w = f_8C079918(f_8C0F243C, "AWF DATA TRANS", prio, 5, 0)->work;
        w->b2 = 1;
        w->b4 = 0;
        w->b3 = 2;
        f_8C0F27B0();
        break;
    case 2:
        w = f_8C079918(f_8C0F231C, "AWF DATA TRANS", prio, 5, 0)->work;
        w->b2 = 2;
        w->b4 = 0;
        w->b3 = 1;
        f_8C0F2934();
        break;
    case 3:
        w = f_8C079918(f_8C0F237C, "AWF DATA TRANS", prio, 5, 0)->work;
        w->b2 = 3;
        w->b4 = 0;
        w->b3 = 1;
        f_8C0F251C();
        break;
    }
    w->b1 = 0;
    w->b0 = 0;
}

void f_8C0F231C(TASK *t)
{
    LINES *w;

    w = t->work;
    if (f_8C0F249C(&g_8C36F934[w->b4].list)) {
        w->b4++;
        if (w->b4 >= w->b3) {
            g_8C1321C0 = 1;
            f_8C079A54(t);
        }
    }
}

void f_8C0F237C(TASK *t)
{
    LINES *w;

    w = t->work;
    if (f_8C0F249C(&g_8C36A4C4[w->b4].list)) {
        w->b4++;
        if (w->b4 >= w->b3) {
            g_8C1321C0 = 1;
            f_8C079A54(t);
        }
    }
}

void f_8C0F23DC(TASK *t)
{
    LINES *w;

    w = t->work;
    if (f_8C0F249C(&g_8C36A6B4[w->b4].list)) {
        w->b4++;
        if (w->b4 >= w->b3) {
            g_8C1321C0 = 1;
            f_8C079A54(t);
        }
    }
}

void f_8C0F243C(TASK *t)
{
    LINES *w;

    w = t->work;
    if (f_8C0F249C(&g_8C371BC4[w->b4].list)) {
        w->b4++;
        if (w->b4 >= w->b3) {
            g_8C1321C0 = 1;
            f_8C079A54(t);
        }
    }
}

/* load textures while there is time in the frame: 1 when all are */
char f_8C0F249C(NJS_TEXLIST *tl)
{
    long unk8[5];
    unsigned long used;
    long r;

    r = 0;
    while ((used = (unsigned long)f_8C095064()) < 14) {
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

void f_8C0F251C(void)
{
    unsigned short *d;
    long i;
    long unk0;

    g_8C36A4C4[0].pix = syCalloc(1, g_8C3740BC * 20u * g_8C3740C0);
    d = g_8C36A4C4[0].pix;
    g_8C36A4C4[0].list.textures = &g_8C36A4C4[0].names[0];
    g_8C36A4C4[0].list.nbTexture = 10;
    for (i = 0; i < 10; i++) {
        njSetTextureInfo(&g_8C36A4C4[0].infos[i], d, 2304, g_8C3740BC, g_8C3740C0);
        njSetTextureName(&g_8C36A4C4[0].names[i], &g_8C36A4C4[0].infos[i], (i + 1280), 0x40800000);
        d += g_8C3740BC * g_8C3740C0;
    }
}

void f_8C0F2624(void)
{
    unsigned short *d;
    long k;
    long i;
    long unk0;

    for (k = 0; k < 24; k++) {
        g_8C36A6B4[k].pix = syCalloc(1, g_8C3740BC * 36u * g_8C3740C0);
        d = g_8C36A6B4[k].pix;
        g_8C36A6B4[k].list.textures = &g_8C36A6B4[k].names[0];
        g_8C36A6B4[k].list.nbTexture = 18;
        njSetTexture(&g_8C36A6B4[k].list);
        for (i = 0; i < 18; i++) {
            njSetTextureInfo(&g_8C36A6B4[k].infos[i], d, 2304, g_8C3740BC, g_8C3740C0);
            njSetTextureName(&g_8C36A6B4[k].names[i], &g_8C36A6B4[k].infos[i], ((k * 18 + i) + 1536), 0x40800000);
            d += g_8C3740BC * g_8C3740C0;
        }
    }
}

void f_8C0F27B0(void)
{
    unsigned short *d;
    long k;
    long i;
    long unk0;

    for (k = 0; k < 2; k++) {
        g_8C371BC4[k].pix = syCalloc(1, g_8C3740BC * 184u * g_8C3740C0);
        d = g_8C371BC4[k].pix;
        g_8C371BC4[k].list.textures = &g_8C371BC4[k].names[0];
        g_8C371BC4[k].list.nbTexture = 92;
        njSetTexture(&g_8C371BC4[k].list);
        for (i = 0; i < 92; i++) {
            njSetTextureInfo(&g_8C371BC4[k].infos[i], d, 2304, g_8C3740BC, g_8C3740C0);
            njSetTextureName(&g_8C371BC4[k].names[i], &g_8C371BC4[k].infos[i], (((k * 92) + i) + 2048), 0x40800000);
            d += g_8C3740BC * g_8C3740C0;
        }
    }
}

void f_8C0F2934(void)
{
    unsigned short *d;
    long k;
    long i;
    long unk0;

    g_8C36F934[0].pix = syCalloc(1, g_8C3740BC * 368u * g_8C3740C0);
    d = g_8C36F934[0].pix;
    g_8C36F934[0].list.textures = &g_8C36F934[0].names[0];
    g_8C36F934[0].list.nbTexture = 184;
    for (i = 0; i < 184; i++) {
        njSetTextureInfo(&g_8C36F934[0].infos[i], d, 2304, g_8C3740BC, g_8C3740C0);
        njSetTextureName(&g_8C36F934[0].names[i], &g_8C36F934[0].infos[i], (((k * 184) + i) + 5376), 0x40800000);
        d += g_8C3740BC * g_8C3740C0;
    }
}

/* put new characters in textures already sent */
void f_8C0F2A4C(char *str, unsigned short *dst, NJS_TEXLIST *tl, short first)
{
    SETTING *set;

    set = &g_8C369E10;
    if (set->b4 == 0) {
        f_8C0F2A94(str, dst, tl, first);
    } else {
        f_8C0F2BB4(str, dst, tl, first);
    }
}

void f_8C0F2A94(char *str, unsigned short *dst, NJS_TEXLIST *tl, short first)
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
        d += g_8C3740BC * g_8C3740C0;
        n++;
        p++;
    }
}

void f_8C0F2BB4(char *str, unsigned short *dst, NJS_TEXLIST *tl, short first)
{
    long n;
    short *p;
    char buf[386];
    short wide[194];
    unsigned short *d;

    d = dst;
    sprintf(buf, "%s", str);
    *(buf + strlen(str) + 1) = 0;
    p = f_8C0F1E88(buf, wide);
    njSetTexture(tl);
    n = 0;
    while (*p != 0) {
        while (*p == 2573 || *p == 3338) {
            p++;
        }
        nuReLoadTextureNum((first + n), d, 0x40000000, 0);
        d += g_8C3740BC * g_8C3740C0;
        n++;
        p++;
    }
}

void f_8C0F2CE4(void)
{
    SETTING *set;

    set = &g_8C369E10;
    if (set->b4 == 0) {
        f_8C0F2D08();
    } else {
        f_8C0F2D78();
    }
}

void f_8C0F2D08(void)
{
    unsigned char i;
    unsigned short *d;

    d = g_8C36A4C4[0].pix;
    njSetTexture(&g_8C36A4C4[0].list);
    for (i = 0; i < 10; i++) {
        nuReLoadTextureNum(i, d, 0x40000000, 0);
        d += g_8C3740BC * g_8C3740C0;
    }
}

void f_8C0F2D78(void)
{
    unsigned char i;
    unsigned short *d;

    d = g_8C36A4C4[0].pix;
    njSetTexture(&g_8C36A4C4[0].list);
    for (i = 0; i < 10; i++) {
        nuReLoadTextureNum(i, d, 0x40000000, 0);
        d += g_8C3740BC * g_8C3740C0;
    }
}

long f_8C0F2DF4(void)
{
    long now;

    now = syTmrGetCount();
    return now;
    return;
}

/* milliseconds since then */
float f_8C0F2E24(unsigned long since)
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
