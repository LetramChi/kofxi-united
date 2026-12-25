/* awfont.c - the Japanese font of 16 or 24 dots drawn by textures: the font's file, its
 * characters turned into textures, the lines of text of three lengths, and their release
 * From kofxi-atomiswave's src/game/awfont.c, the same game on another board. */
#include "game/kofxi.h"

typedef struct TASK {
    void (*func)(struct TASK *t);
    char unk4[12];
    void *work;                 /* 16 */
} TASK;

/* Ninja's textures */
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
    int unk0[9];
} NJS_TEXINFO;

typedef struct {
    float x;
    float y;
    float z;
    float u;
    float v;
    unsigned int col;
    unsigned int back;
} VERTEX;

typedef struct {
    float u;
    float v;
} UV;

typedef struct {
    int u;
    int v;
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

extern SETTING D_0092F35B_2;
extern void *D_009BD4D8;                /* what the message font's loader has read */

int sprintf(char *s, const char *fmt, ...);
int strlen(const char *s);
void njPrint(int loc, const char *fmt, ...);
void njTextureFilterMode(int mode);
void njReleaseTexture(NJS_TEXLIST *tl);
void njSetTexture(NJS_TEXLIST *tl);
void njSetTextureNum(unsigned int n);
void njSetTextureInfo(NJS_TEXINFO *info, unsigned short *tex, int type, int w, int h);
void njSetTextureName(NJS_TEXNAME *name, void *addr, unsigned int index, unsigned int attr);
void njDrawTextureHEx(VERTEX *v, int n, int trans);
int nuLoadTextureReq(NJS_TEXLIST *tl);
void nuReLoadTextureNum(unsigned int n, void *addr, unsigned int attr, unsigned int lod);
void *syCalloc(unsigned int n, unsigned int size);
void syFree(void *p);
unsigned int syTmrGetCount(void);
unsigned int syTmrDiffCount(unsigned int a, unsigned int b);
unsigned int syTmrCountToMicro(unsigned int n);
TASK *func_00155B50(void (*func)(TASK *t), char *name, int prio, int size, TASK *parent);
void func_00155CA0(TASK *t);
unsigned short func_00171CB0(int port, int kind);
double func_001A04B0(void);
void func_00197FF0(void);
char func_0019BF50(char *name, unsigned char a);

void f_8C0EF9C4(unsigned char size);
void f_8C0EFAE0(int unk);
short f_8C0EFB54(short c);
void f_8C0EFB8A(short no, unsigned short *dst);
void f_8C0EFCC4(void);
void f_8C0EFCF8(void);
void f_8C0EFE68(void);
void f_8C0EFF18(unsigned short *pal);
void f_8C0EFF5C(unsigned int col, unsigned char no);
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
void f_8C0F08A4(float x, float y, float z, unsigned char alpha, int trans, unsigned short size, unsigned int col, unsigned int back, unsigned char flip);
void f_8C0F0BD0(float x, float y, unsigned char digit, unsigned char alpha, unsigned int col, unsigned int back, unsigned char flip);
void f_8C0F0CC0(float x, float y, char *str, unsigned char slot, short first, unsigned char alpha, unsigned int col, unsigned int back, unsigned char flip);
void awfont_line_sjis(float x, float y, char *str, unsigned char slot, short first, unsigned char alpha, unsigned int col, unsigned int back, unsigned char flip);
void awfont_line_ascii(float x, float y, char *str, unsigned char slot, short first, unsigned char alpha, unsigned int col, unsigned int back, unsigned char flip);
void f_8C0F112E(float x, float y, char *str, unsigned char slot, short first, unsigned char alpha, unsigned int col, unsigned int back, unsigned char flip);
void f_8C0F11C2(float x, float y, char *str, unsigned char slot, short first, unsigned char alpha, unsigned int col, unsigned int back, unsigned char flip);
void f_8C0F13DC(float x, float y, char *str, unsigned char slot, short first, unsigned char alpha, unsigned int col, unsigned int back, unsigned char flip);
void f_8C0F160C(float x, float y, char *str, short first, unsigned char alpha, unsigned int col, unsigned int back, unsigned char flip);
void f_8C0F1690(float x, float y, char *str, short first, unsigned char alpha, unsigned int col, unsigned int back, unsigned char flip);
void f_8C0F187E(short *str);
void f_8C0F1910(float x, float y, char *str, short first, unsigned char alpha, unsigned int col, unsigned int back, unsigned char flip);
void f_8C0F1B0E(char *str, unsigned short *dst);
void f_8C0F1B48(char *str, unsigned short *dst);
void f_8C0F1C58(char *str, unsigned short *dst);
void f_8C0F1D60(void);
void f_8C0F1D84(void);
void f_8C0F1DF4(void);
short *f_8C0F1E88(char *str, short *dst);
short *f_8C0F1F08(short *str);
void func_00163C50(void);
void func_00163C80(void);
void func_00163CE0(void);
void f_8C0F1FEA(char *str);
void f_8C0F2048(char *str);
void f_8C0F20B8(char *name, unsigned char prio);
void f_8C0F2110(TASK *t);
char func_0019C100(void);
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
int f_8C0F2DF4(void);
float f_8C0F2E24(unsigned int since);
void f_8C0F08A4(float x, float y, float z, unsigned char alpha, int trans, unsigned short size, unsigned int col, unsigned int back, unsigned char flip);
char D_009BD4F8_2 = 0;                    /* the task has ended */

/* the file's variables, in the order they have in RAM (8C36A4C0-8C3740C8) */
unsigned char g_8C36A4C0;               /* how far the next character is */
unsigned char g_8C36A4C1;               /* and the next line */
LINE18 g_8C36A6B4[24];
char D_009B4610[386];
char D_009B4540[194];
unsigned short g_8C3740BC;              /* the texture's size */
int g_8C3740C0;

#ifdef NON_MATCHING
/* probably 0x153830, not matching yet */
/* a line of up to 18 characters */
void f_8C0F0CC0(float x, float y, char *str, unsigned char slot, short first, unsigned char alpha, unsigned int col, unsigned int back, unsigned char flip)
{
    SETTING *set;

    set = &D_0092F35B_2;
    if ((unsigned short)set->b4 == 0) {
        awfont_line_sjis(x, y, str, slot, first, alpha, col, back, flip);
    } else {
        awfont_line_ascii(x, y, str, slot, first, alpha, col, back, flip);
    }
}
#endif



#ifdef NON_MATCHING
/* probably 0x153830, not matching yet */
/* one of up to 92 */
void f_8C0F112E(float x, float y, char *str, unsigned char slot, short first, unsigned char alpha, unsigned int col, unsigned int back, unsigned char flip)
{
    SETTING *set;

    set = &D_0092F35B_2;
    if (set->b4 == 0) {
        f_8C0F11C2(x, y, str, slot, first, alpha, col, back, flip);
    } else {
        f_8C0F13DC(x, y, str, slot, first, alpha, col, back, flip);
    }
}
#endif

#ifdef NON_MATCHING
/* probably 0x153830, not matching yet */
/* one of up to 184 */
void f_8C0F160C(float x, float y, char *str, short first, unsigned char alpha, unsigned int col, unsigned int back, unsigned char flip)
{
    SETTING *set;

    set = &D_0092F35B_2;
    if (set->b4 == 0) {
        f_8C0F1690(x, y, str, first, alpha, col, back, flip);
    } else {
        f_8C0F1910(x, y, str, first, alpha, col, back, flip);
    }
}
#endif

#ifdef NON_MATCHING
/* probably 0x153830, not matching yet */
void f_8C0F1B0E(char *str, unsigned short *dst)
{
    SETTING *set;

    set = &D_0092F35B_2;
    if (set->b4 == 0) {
        f_8C0F1B48(str, dst);
    } else {
        f_8C0F1C58(str, dst);
    }
}
#endif

#ifdef NON_MATCHING
/* probably 0x153830, not matching yet */
void f_8C0F1D60(void)
{
    SETTING *set;

    set = &D_0092F35B_2;
    if (set->b4 == 0) {
        f_8C0F1D84();
    } else {
        f_8C0F1DF4();
    }
}
#endif

void func_00163C50(void)
{
    int unk0;
    func_00163C80();
    func_00163CE0();
}

void func_00163C80(void)
{
    unsigned short i;

    for (i = 0; i < 386; i++) {
        D_009B4610[i] = 0;
    }
}

void func_00163CE0(void)
{
    unsigned short i;

    for (i = 0; i < 194; i++) {
        D_009B4540[i] = 0;
    }
}

/* 1 when it is done */
char func_0019C100(void)
{
    char r;

    switch (D_009BD4F8_2) {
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

#ifdef NON_MATCHING
/* probably 0x153830, not matching yet */
/* put new characters in textures already sent */
void f_8C0F2A4C(char *str, unsigned short *dst, NJS_TEXLIST *tl, short first)
{
    SETTING *set;

    set = &D_0092F35B_2;
    if (set->b4 == 0) {
        f_8C0F2A94(str, dst, tl, first);
    } else {
        f_8C0F2BB4(str, dst, tl, first);
    }
}
#endif

#ifdef NON_MATCHING
/* probably 0x153830, not matching yet */
void f_8C0F2CE4(void)
{
    SETTING *set;

    set = &D_0092F35B_2;
    if (set->b4 == 0) {
        f_8C0F2D08();
    } else {
        f_8C0F2D78();
    }
}
#endif
