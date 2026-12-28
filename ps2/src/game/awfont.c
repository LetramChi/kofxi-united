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

extern SETTING g_game_settings_as2;
extern void *g_file_packed;                /* what the message font's loader has read */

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
TASK *task_start(void (*func)(TASK *t), char *name, int prio, int size, TASK *parent);
void task_end(TASK *t);
unsigned short pad_read_board(int port, int kind);
double frame_time_ms(void);
void file_slots_clear(void);
char file_load_step(char *name, unsigned char a);

void jis_font_size(unsigned char size);
void jis_font_filter_button(int unk);
short jis_index(short c);
void jis_glyph_draw(short no, unsigned short *dst);
void jis_font_file_free(void);
void jis_font_pixels_free(void);
void jis_palette_convert(void);
void jis_palette_set(unsigned short *pal);
void jis_color_set(unsigned int col, unsigned char no);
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
void jis_draw_character(float x, float y, float z, unsigned char alpha, int trans, unsigned short size, unsigned int col, unsigned int back, unsigned char flip);
void jis_draw_digit(float x, float y, unsigned char digit, unsigned char alpha, unsigned int col, unsigned int back, unsigned char flip);
void jis_draw_line18(float x, float y, char *str, unsigned char slot, short first, unsigned char alpha, unsigned int col, unsigned int back, unsigned char flip);
void awfont_line_sjis(float x, float y, char *str, unsigned char slot, short first, unsigned char alpha, unsigned int col, unsigned int back, unsigned char flip);
void awfont_line_ascii(float x, float y, char *str, unsigned char slot, short first, unsigned char alpha, unsigned int col, unsigned int back, unsigned char flip);
void jis_draw_line92(float x, float y, char *str, unsigned char slot, short first, unsigned char alpha, unsigned int col, unsigned int back, unsigned char flip);
void jis_draw_line92_sjis(float x, float y, char *str, unsigned char slot, short first, unsigned char alpha, unsigned int col, unsigned int back, unsigned char flip);
void jis_draw_line92_ascii(float x, float y, char *str, unsigned char slot, short first, unsigned char alpha, unsigned int col, unsigned int back, unsigned char flip);
void jis_draw_line184(float x, float y, char *str, short first, unsigned char alpha, unsigned int col, unsigned int back, unsigned char flip);
void jis_draw_line184_sjis(float x, float y, char *str, short first, unsigned char alpha, unsigned int col, unsigned int back, unsigned char flip);
void jis_draw_codes(short *str);
void jis_draw_line184_ascii(float x, float y, char *str, short first, unsigned char alpha, unsigned int col, unsigned int back, unsigned char flip);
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
char messages_are_loaded(void);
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
int jis_time_mark(void);
float jis_time_since(unsigned int since);
void jis_draw_character(float x, float y, float z, unsigned char alpha, int trans, unsigned short size, unsigned int col, unsigned int back, unsigned char flip);
char g_messages_status_as2 = 0;                    /* the task has ended */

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
void jis_draw_line18(float x, float y, char *str, unsigned char slot, short first, unsigned char alpha, unsigned int col, unsigned int back, unsigned char flip)
{
    SETTING *set;

    set = &g_game_settings_as2;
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
void jis_draw_line92(float x, float y, char *str, unsigned char slot, short first, unsigned char alpha, unsigned int col, unsigned int back, unsigned char flip)
{
    SETTING *set;

    set = &g_game_settings_as2;
    if (set->b4 == 0) {
        jis_draw_line92_sjis(x, y, str, slot, first, alpha, col, back, flip);
    } else {
        jis_draw_line92_ascii(x, y, str, slot, first, alpha, col, back, flip);
    }
}
#endif

#ifdef NON_MATCHING
/* probably 0x153830, not matching yet */
/* one of up to 184 */
void jis_draw_line184(float x, float y, char *str, short first, unsigned char alpha, unsigned int col, unsigned int back, unsigned char flip)
{
    SETTING *set;

    set = &g_game_settings_as2;
    if (set->b4 == 0) {
        jis_draw_line184_sjis(x, y, str, first, alpha, col, back, flip);
    } else {
        jis_draw_line184_ascii(x, y, str, first, alpha, col, back, flip);
    }
}
#endif

#ifdef NON_MATCHING
/* probably 0x153830, not matching yet */
void jis_text_pixels(char *str, unsigned short *dst)
{
    SETTING *set;

    set = &g_game_settings_as2;
    if (set->b4 == 0) {
        jis_text_pixels_sjis(str, dst);
    } else {
        jis_text_pixels_ascii(str, dst);
    }
}
#endif

#ifdef NON_MATCHING
/* probably 0x153830, not matching yet */
void jis_digits_pixels(void)
{
    SETTING *set;

    set = &g_game_settings_as2;
    if (set->b4 == 0) {
        jis_digits_pixels_wide();
    } else {
        jis_digits_pixels_narrow();
    }
}
#endif

void jis_font_free(void)
{
    int unk0;
    jis_text_clear();
    jis_text2_clear();
}

void jis_text_clear(void)
{
    unsigned short i;

    for (i = 0; i < 386; i++) {
        D_009B4610[i] = 0;
    }
}

void jis_text2_clear(void)
{
    unsigned short i;

    for (i = 0; i < 194; i++) {
        D_009B4540[i] = 0;
    }
}

/* 1 when it is done */
char messages_are_loaded(void)
{
    char r;

    switch (g_messages_status_as2) {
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
void jis_text_reload(char *str, unsigned short *dst, NJS_TEXLIST *tl, short first)
{
    SETTING *set;

    set = &g_game_settings_as2;
    if (set->b4 == 0) {
        jis_text_reload_sjis(str, dst, tl, first);
    } else {
        jis_text_reload_ascii(str, dst, tl, first);
    }
}
#endif

#ifdef NON_MATCHING
/* probably 0x153830, not matching yet */
void jis_digits_reload(void)
{
    SETTING *set;

    set = &g_game_settings_as2;
    if (set->b4 == 0) {
        jis_digits_reload_wide();
    } else {
        jis_digits_reload_narrow();
    }
}
#endif
