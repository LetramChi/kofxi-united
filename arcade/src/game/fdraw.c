/* fdraw.c - drawing the fighters: the list of fighters to draw this frame, their parts, and
 * drawing each one.
 * @base 8C08D738 */
#include "kofxi.h"

typedef struct {
    long unk[4];
    void *work;
} TASK;

/* Ninja's NJS_TEXNAME and NJS_TEXLIST */
typedef struct {
    void *filename;
    unsigned long attr;
    unsigned long texaddr;
} NJS_TEXNAME;

typedef struct {
    NJS_TEXNAME *textures;
    unsigned long nbTexture;
} NJS_TEXLIST;

void njReleaseTexture(NJS_TEXLIST *texlist);
void njExecuteFade(float f);
void njFadeEnable(void);
void njFadeDisable(void);

/* a textured vertex (Ninja's NJS_TEXTURE_VTX, 28 bytes) */
typedef struct {
    float x;
    float y;
    float z;
    float u;
    float v;
    unsigned long col;
    unsigned long ocol;
} VTX;

void njSetTexture(NJS_TEXLIST *tl);
void njSetPaletteBankNum(unsigned long bank, long n);
void njSetTextureNum(unsigned long n);

/* a colour and how it changes (motion.c's COLOR) */
typedef struct {
    unsigned char b0;
    unsigned char b1;
    unsigned char b2;
    unsigned char b3;
    unsigned char b4;
    unsigned char b5;
    short w6;
    short w8;
    short w10;
    short w12;
    short w14;
} COLOR;

/* a part of a fighter (40 bytes; motion.c's PART) */
typedef struct {
    long l0;                    /* 0 */
    char unk4[4];
    unsigned short w8;          /* 8 */
    short w10;                  /* 10 */
    short w12;                  /* 12 */
    short w14;                  /* 14 */
    unsigned char b16;          /* 16 */
    unsigned char b17;          /* 17: in use */
    unsigned char b18;          /* 18 */
    unsigned char b19;          /* 19 */
    unsigned char b20;          /* 20 */
    unsigned char b21;          /* 21 */
    unsigned char b22;          /* 22: columns */
    unsigned char b23;          /* 23: rows */
    COLOR c24;                  /* 24 */
} PART;

/* where a sprite's pixels come from, and its colours (at 156 in the fighter) */
typedef struct {
    unsigned char **l0;         /* 0: its pixels */
    NJS_TEXLIST *l4;            /* 4 */
    char unk8[4];
    unsigned long l12;          /* 12 */
    char unk16[8];
    unsigned long col[4];       /* 24: the four corners' colours */
    unsigned long ocol[4];      /* 40: and offset colours */
    char unk56[5];
    unsigned char b61;          /* 61: in main memory, not in texture memory */
    char unk62[2];
} SPRSRC;

/* a fighter's sprite of a few 8-pixel rows (the hit sparks' strip?) */
typedef struct {
    SPRSRC *l0;                 /* 0 */
    VTX *l4;                    /* 4: its four vertices */
    unsigned long l8;           /* 8 */
    unsigned long l12;          /* 12: its texture */
    char unk16[4];
    unsigned long l20;          /* 20 */
    long l24;                   /* 24: -1, or the next of its own textures */
    short w28;                  /* 28: x */
    short w30;                  /* 30: y */
    char unk32[2];
    short w34;                  /* 34: how many rows, 0 for none */
    unsigned short w36;         /* 36 */
    char unk38[2];
    float f40;                  /* 40: width */
    float f44;                  /* 44: height */
    unsigned char b48;          /* 48: flips */
    char unk49[1];
    short w50;                  /* 50: the fighter's x */
    short w52;                  /* 52: the floor's y */
    unsigned char b54;          /* 54: with a shadow */
    char unk55[1];
    float f56;                  /* 56: the shadow's depth */
} FSPR;

/* what this file reads of a fighter */
typedef struct {
    short x;                    /* 0: x */
    short y;                    /* 2: y */
    float z;                    /* 4: depth */
    char b8;                    /* 8: the kind of thing, for its depth */
    char unk9[39];
    unsigned char b48;          /* 48 */
    unsigned char b49;          /* 49 */
    char unk50[14];
    long push_x;                /* 64: pushed in x */
    long push_y;                /* 68: in y */
    char unk72[68];
    unsigned char flips;        /* 140: flips */
    char unk141[3];
    float scale_x;              /* 144: scale x */
    float scale_y;              /* 148: scale y */
    char unk152[4];
    SPRSRC src;                 /* 156 */
    unsigned long id;           /* 220: the player */
    char unk224[10];
    short chr;                  /* 234: the character */
    char unk236[388];
    unsigned long l624;         /* 624 */
    char unk628[30];
    short w658;                 /* 658 */
    char unk660[4];
    char b664;                  /* 664 */
    char unk665[1];
    unsigned char b666;         /* 666 */
    char unk667[1];
    PART part[3];               /* 668 */
    char unk788[376];
    unsigned long fl[3];        /* 1164: flags */
    unsigned long fl2[3];       /* 1176 */
    char unk1188[76];
    unsigned char round_flags;  /* 1264 */
    char unk1265[271];
    long l1536;                 /* 1536: shaken in x */
    long l1540;                 /* 1540: in y */
} OBJ;

extern unsigned char g_fade_flags;    /* 1: fade the fighters, 2: stop after */
extern float g_fade_level;            /* how much */

/* the colour of each kind of box, for the debug drawing */
unsigned long g_8C12ABEC[256] = {
    0x000000, 0x00FFFF, 0x00FFFF, 0x00FFFF, 0x00FFFF, 0x0080FF, 0x0080FF, 0x00FFFF,
    0x00FFFF, 0x00FFFF, 0x00FFFF, 0x0080FF, 0x0080FF, 0x0080FF, 0x0080FF, 0x00FF00,
    0x00FF00, 0x00FF00, 0x00FF00, 0x00FF00, 0x00FF00, 0x00FF00, 0x00FF00, 0x00FF00,
    0x00FF00, 0x00FF00, 0x00FF00, 0x00FF00, 0xFF80FF, 0xFF80FF, 0xFF80FF, 0xFF80FF,
    0xFF0000, 0xFF0000, 0xFF0000, 0xFF0000, 0xFF0000, 0xFF0000, 0xFF0000, 0xFF0000,
    0xFF0000, 0xFF0000, 0xFF0000, 0xFF0000, 0xFF0000, 0xFF0000, 0xFF0000, 0xFF0000,
    0xFF0000, 0xFF0000, 0xFF0000, 0xFF0000, 0xFF0000, 0xFF0000, 0xFF0000, 0xFF0000,
    0xFF0000, 0xFF0000, 0xFF0000, 0xFF0000, 0xFF0000, 0xFF0000, 0xFF0000, 0xFF0000,
    0xFF0000, 0xFF0000, 0xFF0000, 0xFF0000, 0xFF0000, 0xFF0000, 0xFF0000, 0xFF0000,
    0xFF0000, 0xFF0000, 0xFF0000, 0xFF0000, 0xFF0000, 0xFF0000, 0xFF0000, 0xFF0000,
    0xFF0000, 0xFF0000, 0xFF0000, 0xFF0000, 0xFF0000, 0xFF0000, 0xFF0000, 0xFF0000,
    0xFF0000, 0xFF0000, 0xFF0000, 0xFF0000, 0xFF0000, 0xFF0000, 0xFF0000, 0xFF0000,
    0xFF0000, 0x00FFFF, 0x00FFFF, 0x00FFFF, 0x00FFFF, 0x0080FF, 0x0080FF, 0x000000,
    0x000000, 0x000000, 0x000000, 0x000000, 0x000000, 0x000000, 0x8080C0, 0xFF8040,
    0x408080, 0x408080, 0x408080, 0x408080, 0x408080, 0x408080, 0x408080, 0x408080,
    0x408080, 0x408080, 0x408080, 0x408080, 0x408080, 0x408080, 0x408080, 0x408080,
    0xFF80C0, 0xFF80C0, 0xFF80C0, 0xFF80C0, 0x000000, 0x000000, 0x000000, 0x000000,
    0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00,
    0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00,
    0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00,
    0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00,
    0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00,
    0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00,
    0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00,
    0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00,
    0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00,
    0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00,
    0xFFFF00, 0xFFFF00, 0xFFFF00, 0xFFFF00, 0x000000, 0x000000, 0x000000, 0x000000,
    0x000000, 0x000000, 0x000000, 0x000000, 0x000000, 0x000000, 0x000000, 0x000000,
    0x000000, 0x000000, 0x000000, 0x000000, 0x000000, 0x000000, 0x000000, 0x000000,
    0x000000, 0x000000, 0x000000, 0x000000, 0x000000, 0x000000, 0x000000, 0x000000,
    0x000000, 0x000000, 0x000000, 0x000000, 0x000000, 0x000000, 0x000000, 0x000000,
};

/* the file's variables, in the order they have in RAM (8C217FCC-8C25B250) */
unsigned long g_draw_list_count;               /* fighters in the list */
OBJ *g_draw_list[128];                   /* the fighters to draw this frame */
NJS_TEXNAME g_8C2181D0[1024];
char g_8C21B1D0[36];
unsigned long g_sprite_texture_next;
unsigned long g_8C21B1F8;
unsigned long g_pixel_blocks_count;
unsigned char g_pixel_blocks[262208];       /* 32-byte blocks of pixels to send this frame */
long g_8C25B240;
long g_8C25B244;
long g_8C25B248;
long g_8C25B24C;

/* the fighters' textures */
NJS_TEXLIST g_common_textures = { g_8C2181D0, 1024 };
void halt();
void depth_flag_clear(void);
void draw_textured(VTX *v, long n, unsigned long t, long a);
unsigned char shadow_alpha(short y);
extern NJS_TEXLIST g_effect_textures;
void syMemCopy32(void *d, void *s, long n);
void texture_read_add(NJS_TEXLIST *t, unsigned long a, unsigned long d, unsigned long o, long n);
void texture_queue_add2(NJS_TEXLIST *t, unsigned long tex, long b, long a, long n);
int abs(int);
void fighter_color_choose(OBJ *o);
void njTextureClampMode(long m);
void njTextureFilterMode(long m);
unsigned long *character_parts(short ch);
TASK *member_task_of(unsigned long pl);
unsigned short fighter_color_row(OBJ *o, PART *p, char a, short b);
long color_frame(COLOR *c);
float depth_next_or(unsigned long a, unsigned char b, float z0);
unsigned long sprite_send_rows(FSPR *s, SPRSRC *x);
long sprite_is_visible(long a, long b, long c, long d);
void sprite_send_and_draw(FSPR *s, SPRSRC *x, long c, long bank);
void sprite_draw(FSPR *s, long bank);
extern unsigned long g_debug_bits[];  /* drawing flags */
/* the shadows: which way they fall, how long they are */
typedef struct {
    unsigned char mode;
    float len;
} SHADOW;
extern SHADOW g_fog;
long fighter_draw(OBJ *o);
void color_clear(COLOR *c);
long part_clear(PART *p);

/* whether a player number is not one of the slots' */
long id_is_not_a_slot(unsigned long a)
{
    switch (a & ~255) {
    case 0x100:
    case 0x200:
    case 0x400:
    case 0x800:
    case 0x1000:
    case 0x2000:
    case 0x8000:
    case 0x200000:
    case 0x400000:
    case 0x800000:
    case 0x1000000:
    case 0x80000:
    case 0x100000:
    case 0x10000:
    case 0x20000:
    case 0x40000:
    case 0x4000:
        return 0;
    default:
        return 1;
    }
}

void common_textures_free(void)
{
    njReleaseTexture(&g_common_textures);
}

/* empty the list */
void draw_list_clear(void)
{
    long i;

    g_sprite_texture_next = 0;
    g_8C21B1F8 = 0;
    g_pixel_blocks_count = 0;
    g_draw_list_count = 0;
    for (i = 0; i < 128; i++) {
        g_draw_list[i] = 0;
    }
    g_8C25B240 = 0;
    g_8C25B244 = 0;
    g_8C25B248 = 0;
    g_8C25B24C = 0;
}

/* put a fighter in the list */
void draw_list_add(OBJ *o)
{
    long l0;

    if (o) {
        if (g_draw_list_count < 128) {
            if (id_is_not_a_slot(o->id)) {
                halt();
            }
            g_draw_list[g_draw_list_count] = o;
            g_draw_list_count++;
        } else {
            halt();
        }
    } else {
        halt();
    }
}

/* draw the fighters in the list, and empty it */
void draw_list_draw(void)
{
    unsigned long i;
    long l68;
    OBJ *o;
    float m[16];

    for (i = 0; i < g_draw_list_count; i++) {
        o = g_draw_list[i];
        if (!o->id) {
            halt();
        }
        if (g_fade_flags & 1) {
            njExecuteFade(g_fade_level);
            njFadeEnable();
        }
        fighter_draw(o);
        if (g_fade_flags & 2) {
            njFadeDisable();
        }
    }
    g_8C21B1F8 = g_sprite_texture_next;
    g_pixel_blocks_count = 0;
    g_draw_list_count = 0;
    depth_flag_clear();
}

/* set up n parts */
long parts_clear(PART *p, long n)
{
    long i;
    PART *q;

    q = p;
    for (i = 0; i < n; i++) {
        part_clear(q);
        color_clear(&q->c24);
        q++;
    }
    return 0;
}

long part_clear(PART *p)
{
    p->b16 = 1;
    p->b17 = 0;
    p->w8 = 0xFFFF;
    p->b18 = 0;
    p->w10 = 0;
    p->w12 = 0;
    p->w14 = 0;
    p->b19 = 0;
    p->b20 = 0;
    p->b21 = 0;
    p->l0 = 0;
    p->c24.b0 = 0;
    p->c24.b1 = 0;
    p->c24.b2 = 0;
    p->c24.b3 = 0;
    p->c24.b4 = 255;
    p->c24.w14 = 0;
    return 0;
}

/* copy a part */
long part_copy(PART *d, PART *s)
{
    d->b17 = s->b17;
    d->w8 = s->w8;
    d->b18 = s->b18;
    d->w10 = s->w10;
    d->w12 = s->w12;
    d->w14 = s->w14;
    d->b19 = s->b19;
    d->b20 = s->b20;
    d->b21 = s->b21;
    d->l0 = s->l0;
    d->c24.b0 = s->c24.b0;
    d->c24.b1 = s->c24.b1;
    d->c24.b2 = s->c24.b2;
    d->c24.b3 = s->c24.b3;
    d->c24.b4 = s->c24.b4;
    d->c24.w14 = s->c24.w14;
    return 0;
}

/* draw a sprite, and its shadow on the floor */
void sprite_draw(FSPR *s, long bank)
{
    float u0;
    float v0;
    float u1;
    float v1;
    struct { short y[4]; short x[4]; } q;
    short hw;
    short hh;
    struct { short y[4]; short x[4]; } sh;
    short w194;
    short floor;
    short fy;
    unsigned long col = 0;
    VTX *v;
    VTX vt[4];
    float z;
    float tbl[16] = {
        0.0625f, 0.125f, 0.1875f, 0.25f, 0.3125f, 0.375f, 0.4375f, 0.5f,
        0.5625f, 0.625f, 0.6875f, 0.75f, 0.8125f, 0.875f, 0.9375f, 1.0f
    };

    if (s->w34) {
        njSetTexture(&g_common_textures);
        njSetPaletteBankNum(s->l12, bank);
        njSetTextureNum(s->l12);
        u0 = 0.0f;
        u1 = 1.0f;
        v0 = 0.0f;
        v1 = tbl[s->w34 - 1];
        hw = s->f40 * 8.0f;
        hh = s->f44 * s->w34 * 8.0f;
        if (s->b48 & 2) {
            q.x[0] = s->w28;
            q.x[1] = q.x[0];
            q.x[2] = s->w28 - hw;
            q.x[3] = q.x[2];
        } else {
            q.x[0] = s->w28;
            q.x[1] = q.x[0];
            q.x[2] = s->w28 + hw;
            q.x[3] = q.x[2];
        }
        if (s->b48 & 1) {
            q.y[0] = s->w30;
            q.y[1] = s->w30 - hh;
            q.y[2] = q.y[0];
            q.y[3] = q.y[1];
        } else {
            q.y[0] = s->w30;
            q.y[1] = s->w30 + hh;
            q.y[2] = q.y[0];
            q.y[3] = q.y[1];
        }
        v = s->l4;
        v->x = q.x[0];
        v->y = q.y[0];
        v->u = u0;
        v->v = v0;
        v++;
        v->x = q.x[1];
        v->y = q.y[1];
        v->u = u0;
        v->v = v1;
        v++;
        v->x = q.x[2];
        v->y = q.y[2];
        v->u = u1;
        v->v = v0;
        v++;
        v->x = q.x[3];
        v->y = q.y[3];
        v->u = u1;
        v->v = v1;
        if (g_debug_bits[0] & 0x80000000) {
            draw_textured(s->l4, 4, 0, 0);
        } else {
            draw_textured(s->l4, 4, s->l0->l12, 0);
        }
        if (s->b54) {
            sh.x[0] = q.x[0];
            sh.x[1] = q.x[1];
            sh.x[2] = q.x[2];
            sh.x[3] = q.x[3];
            fy = s->w52;
            floor = 672 - s->w52;
            z = s->f56;
            switch (g_fog.mode) {
            case 0:
            case 2:
                sh.y[0] = (float)q.y[0] + (fy - q.y[0]) - (fy - q.y[0]) * g_fog.len + floor;
                sh.y[1] = (float)q.y[1] + (fy - q.y[1]) - (fy - q.y[1]) * g_fog.len + floor;
                sh.y[2] = (float)q.y[2] + (fy - q.y[2]) - (fy - q.y[2]) * g_fog.len + floor;
                sh.y[3] = (float)q.y[3] + (fy - q.y[3]) - (fy - q.y[3]) * g_fog.len + floor;
                break;
            case 1:
            case 3:
                sh.y[0] = (float)q.y[0] + (fy - q.y[0]) + (fy - q.y[0]) * g_fog.len + floor;
                sh.y[1] = (float)q.y[1] + (fy - q.y[1]) + (fy - q.y[1]) * g_fog.len + floor;
                sh.y[2] = (float)q.y[2] + (fy - q.y[2]) + (fy - q.y[2]) * g_fog.len + floor;
                sh.y[3] = (float)q.y[3] + (fy - q.y[3]) + (fy - q.y[3]) * g_fog.len + floor;
                break;
            }
            switch (g_fog.mode) {
            case 0:
            case 1:
                col = (unsigned char)shadow_alpha(s->w52) << 24;
                break;
            case 2:
            case 3:
                col = (unsigned char)shadow_alpha(s->w52) << 24 | 0xFFFFFF;
                break;
            }
            v = vt;
            v->x = sh.x[0];
            v->y = sh.y[0];
            v->z = z;
            v->ocol = 0;
            v->col = col;
            v->u = u0;
            v->v = v0;
            v++;
            v->x = sh.x[1];
            v->y = sh.y[1];
            v->z = z;
            v->ocol = 0;
            v->col = col;
            v->u = u0;
            v->v = v1;
            v++;
            v->x = sh.x[2];
            v->y = sh.y[2];
            v->z = z;
            v->ocol = 0;
            v->col = col;
            v->u = u1;
            v->v = v0;
            v++;
            v->x = sh.x[3];
            v->y = sh.y[3];
            v->z = z;
            v->ocol = 0;
            v->col = col;
            v->u = u1;
            v->v = v1;
            if (g_debug_bits[0] & 0x80000000) {
                draw_textured(vt, 4, 0, 0);
            } else {
                draw_textured(vt, 4, s->l0->l12, 0);
            }
        }
    }
}

/* send a sprite's rows of pixels, from main memory or from texture memory */
unsigned long sprite_send_rows(FSPR *s, SPRSRC *x)
{
    unsigned long a;
    unsigned long off;
    unsigned char *src;
    unsigned long r;
    unsigned long *d;
    long i;

    r = s->l12;
    if (x->b61) {
        if (s->l24 == -1) {
            off = s->l12 << 5;
            if (*x->l0) {
                src = *x->l0 + off;
                d = (unsigned long *)((unsigned long)(g_pixel_blocks + 31) & ~31);
                d += g_pixel_blocks_count << 3;
                if (s->l12) {
                    syMemCopy32(d, src, 1);
                    g_pixel_blocks_count++;
                } else {
                    for (i = 0; i < s->w36; i++) {
                        syMemCopy32(d, src, 1);
                        g_pixel_blocks_count++;
                        d += 8;
                    }
                }
            }
        }
    } else {
        njSetTexture(&g_effect_textures);
        a = s->l12 >> 4;
        off = (s->l12 & 15) << 5;
        d = (unsigned long *)((unsigned long)(g_pixel_blocks + 31) & ~31);
        d += g_pixel_blocks_count << 3;
        if (s->l12) {
            texture_read_add(&g_effect_textures, a, (unsigned long)d, off, 32);
            g_pixel_blocks_count++;
        } else {
            for (i = 0; i < s->w36; i++) {
                texture_read_add(&g_effect_textures, a, (unsigned long)d, off, 32);
                g_pixel_blocks_count++;
                d += 8;
            }
        }
    }
    return r;
}

/* the texture a sprite uses this frame */
unsigned long sprite_texture(SPRSRC *x, long b, FSPR *s)
{
    unsigned long r;

    if (x->b61) {
        if (s->l24 != -1) {
            r = s->l24 + s->l20;
            s->l24++;
            if ((unsigned long)s->l24 >= 1024) {
                s->l24 = 0;
            }
        } else {
            r = g_sprite_texture_next;
            texture_queue_add2(x->l4, r, b, 0, s->w34 << 5);
            g_sprite_texture_next++;
            if (g_sprite_texture_next >= 1024) {
                g_sprite_texture_next = 0;
            }
        }
    } else {
        r = g_sprite_texture_next;
        texture_queue_add2(&g_common_textures, r, b, 0, s->w34 << 5);
        g_sprite_texture_next++;
        if (g_sprite_texture_next >= 1024) {
            g_sprite_texture_next = 0;
        }
    }
    if (s->w36) {
        s->w34--;
        s->w36 = 0;
    }
    return r;
}

long sprite_is_visible(long a, long b, long c, long d)
{
    long l12;
    long l8;
    long l4;
    unsigned long n;

    return 1;
skip:
    if (n >= abs(d / 2) + 240) {
        return 0;
    }
    return 1;
}

/* send a sprite's pixels and draw it */
void sprite_send_and_draw(FSPR *s, SPRSRC *x, long c, long bank)
{
    if (s->w34 > 0 && s->w34 < 16) {
        s->l12 = 0;
        s->w36 = 1;
        sprite_send_rows(s, x);
        s->w34 += s->w36;
    }
    s->l12 = sprite_texture(x, c, s);
    sprite_draw(s, bank);
    return;
}

/* draw a fighter: each of its three parts is a grid of 8x8 cells, read from the character's
 * table in one of ten packings, sent in strips of up to 16 and drawn */
long fighter_draw(OBJ *o)
{
    unsigned char w;
    unsigned char h;
    char pad324[2];
    FSPR spr;
    PART *part;
    unsigned long *tbl;
    unsigned short cols;
    unsigned short rows;
    unsigned long tex;
    short cy;
    short y0;
    short cx;
    short x0;
    short dx;
    short dy;
    long l232;
    unsigned long l228;
    VTX vt[4];
    unsigned long l112;
    float z;
    long l104;
    unsigned short filt;
    unsigned short kind;
    unsigned long bank;
    long row;
    long col;
    long i;
    long l80;
    unsigned long k;
    unsigned char *p;
    unsigned char *p2;
    long l64;
    long l60;
    long l56;
    long l52;
    long l48;
    long l44;
    unsigned long bits;
    float sx;
    float sy;
    SPRSRC *src;
    long l24;
    long l20;
    unsigned long v;
    TASK *pt;
    OBJ *po;
    unsigned char *d;
    short x;
    short y;

    w = 8;
    h = 8;
    pt = 0;
    po = 0;
    sx = o->scale_x;
    sy = o->scale_y;
    x = o->x;
    y = o->y;
    if (o->b48 & 8) {
        if (o->flips & 2) {
            x += o->push_x * sx;
        } else {
            x -= o->push_x * sx;
        }
    }
    if (o->b49 & 8) {
        if (o->flips & 1) {
            y += o->push_y * sy;
        } else {
            y -= o->push_y * sy;
        }
    }
    if (o->flips & 2) {
        x += o->l1536 * sx;
    } else {
        x -= o->l1536 * sx;
    }
    if (o->flips & 1) {
        y += o->l1540 * sy;
    } else {
        y -= o->l1540 * sy;
    }
    l20 = 0;
    part = o->part;
    src = &o->src;
    spr.l4 = vt;
    spr.l0 = src;
    spr.f40 = sx;
    spr.f44 = sy;
    fighter_color_choose(o);
    if (!(o->l624 & 4)) {
        njTextureClampMode(0x18000);
        o->b666 &= ~1;
        for (i = 0; i < 3; i++) {
            if ((o->id & 0x180000) && i) {
                continue;
            }
            if (part->b17 && part->b16) {
                kind = (part->b18 >> 4) & 15;
                filt = part->b18 & 3;
                switch (kind) {
                case 0:
                    o->z = depth_next_or(o->id, o->b8, o->z);
                    z = o->z;
                    break;
                case 1:
                    z = depth_next_or(o->id, 1, o->z);
                    break;
                case 2:
                    z = depth_next_or(o->id, 2, o->z);
                    break;
                case 3:
                    z = depth_next_or(o->id, 3, o->z);
                    break;
                case 4:
                    z = depth_next_or(o->id, 4, o->z);
                    break;
                case 5:
                    z = depth_next_or(o->id, 5, o->z);
                    break;
                case 6:
                    z = depth_next_or(o->id, 6, o->z);
                    break;
                }
                vt[0].z = z;
                vt[1].z = vt[0].z;
                vt[2].z = vt[0].z;
                vt[3].z = vt[0].z;
                switch (filt) {
                case 3:
                case 0:
                    l104 = o->id & ~255;
                    switch (l104) {
                    case 0x100:
                    case 0x200:
                    case 0x80000:
                    case 0x100000:
                        njTextureFilterMode(0x2000);
                        break;
                    case 0x800:
                    case 0x1000:
                    case 0x2000:
                    case 0x8000:
                    case 0x200000:
                    case 0x400000:
                    case 0x800000:
                    case 0x1000000:
                    case 0x400:
                    case 0x10000:
                    case 0x20000:
                    case 0x40000:
                    case 0x4000:
                        njTextureFilterMode(0);
                        break;
                    default:
                        halt();
                        break;
                    }
                    break;
                case 1:
                    njTextureFilterMode(0);
                    break;
                case 2:
                    njTextureFilterMode(0x2000);
                    break;
                }
                tbl = character_parts(o->chr);
                if (tbl[0] <= part->w8) {
                    part->w8 = 0;
                }
                l112 = tbl[part->w8 + 1];
                p = (unsigned char *)character_parts(o->chr) + l112;
                part->l0 = g_sprite_texture_next;
                if (src->b61) {
                    spr.l20 = 0;
                    spr.l24 = -1;
                    if (o->id & 0x80000) {
                        pt = member_task_of(o->id);
                        po = pt->work;
                        spr.l24 = po->part[i].l0;
                    }
                }
                v = *(unsigned long *)p;
                p += 4;
                part->b19 = v;
                part->b20 = v >> 8;
                cols = (unsigned char)(v >> 16);
                rows = (unsigned char)(v >> 24);
                part->b22 = cols;
                part->b23 = rows;
                bank = fighter_color_row(o, part, o->b664, o->w658);
                vt[0].ocol = src->ocol[0];
                vt[1].ocol = src->ocol[1];
                vt[2].ocol = src->ocol[2];
                vt[3].ocol = src->ocol[3];
                if (part->c24.b5 != 255) {
                    vt[0].col = src->col[0] + (part->c24.b5 << 24);
                    vt[1].col = src->col[1] + (part->c24.b5 << 24);
                    vt[2].col = src->col[2] + (part->c24.b5 << 24);
                    vt[3].col = src->col[3] + (part->c24.b5 << 24);
                } else {
                    vt[0].col = src->col[0] + (part->c24.b4 << 24);
                    vt[1].col = src->col[1] + (part->c24.b4 << 24);
                    vt[2].col = src->col[2] + (part->c24.b4 << 24);
                    vt[3].col = src->col[3] + (part->c24.b4 << 24);
                }
                if (!(o->l624 & 0x49200)) {
                    if (!(o->l624 & 0x200000)) {
                        color_frame(&part->c24);
                    }
                }
                if (o->id & 0x70000) {
                    vt[0].col = -1;
                    vt[1].col = -1;
                    vt[2].col = -1;
                    vt[3].col = -1;
                    vt[0].ocol = 0;
                    vt[1].ocol = 0;
                    vt[2].ocol = 0;
                    vt[3].ocol = 0;
                }
                spr.l8 = part->w8;
                spr.b48 = part->b21 ^ o->flips;
                if (spr.b48 & 2) {
                    x0 = x - (short)(part->w12 * sx);
                    dx = -(short)(w * sx);
                } else {
                    x0 = x + (short)(part->w12 * sx);
                    dx = w * sx;
                }
                if (spr.b48 & 1) {
                    y0 = y - (short)(part->w14 * sy);
                    dy = -(short)(h * sy);
                } else {
                    y0 = y + (short)(part->w14 * sy);
                    dy = h * sy;
                }
                spr.b54 = 1;
                spr.w50 = o->x;
                spr.w52 = o->y;
                spr.f56 = depth_next_or(o->id, 8, o->z);
                if (!(o->id & 768)) {
                    spr.b54 = 0;
                } else if (o->fl[0] & 0x8000) {
                    spr.b54 = 0;
                } else if (o->round_flags & 128) {
                    spr.b54 = 0;
                } else if (i) {
                    spr.b54 = 0;
                } else if (part->c24.b4 == 0) {
                    spr.b54 = 0;
                } else if (o->y != 672) {
                    spr.b54 = 0;
                } else if (o->fl2[0] & 256) {
                    spr.b54 = 0;
                }
                switch (part->b20) {
                case 0:
                    tex = *(unsigned long *)p;
                    p += 4;
                    cx = x0;
                    njSetTextureNum(0);
                    l232 = sprite_is_visible(x0, y0, cols * dx, rows * dy);
                    if (l232) {
                        for (row = 0; row < cols; row++) {
                            bits = *(unsigned long *)p;
                            p += 4;
                            cy = y0;
                            spr.w34 = 0;
                            spr.w36 = 0;
                            d = (unsigned char *)((unsigned long)(g_pixel_blocks + 31) & ~31);
                            d += g_pixel_blocks_count << 5;
                            for (col = 0; col < rows; col++) {
                                if (!bits) {
                                    break;
                                }
                                if (bits & 1) {
                                    if (!spr.w34) {
                                        spr.w28 = cx;
                                        spr.w30 = cy;
                                    }
                                    if (spr.w36) {
                                        spr.l12 = 0;
                                        sprite_send_rows(&spr, src);
                                        spr.w34 += spr.w36;
                                        spr.w36 = 0;
                                    }
                                    spr.l12 = tex;
                                    sprite_send_rows(&spr, src);
                                    tex++;
                                    spr.w34++;
                                } else {
                                    if (spr.w34) {
                                        spr.w36++;
                                    }
                                }
                                bits >>= 1;
                                cy += dy;
                                if (spr.w34 + spr.w36 >= 16) {
                                    sprite_send_and_draw(&spr, src, (long)d, bank);
                                    spr.w34 = 0;
                                    spr.w36 = 0;
                                    d = (unsigned char *)((unsigned long)(g_pixel_blocks + 31) & ~31);
                                    d += g_pixel_blocks_count << 5;
                                }
                            }
                            sprite_send_and_draw(&spr, src, (long)d, bank);
                            cx += dx;
                        }
                    }
                    break;
                case 1:
                    tex = *(unsigned long *)p;
                    p += 4;
                    cx = x0;
                    njSetTextureNum(0);
                    l232 = sprite_is_visible(x0, y0, cols * dx, rows * dy);
                    if (l232) {
                        for (row = 0; row < cols; row++) {
                            bits = *(unsigned short *)p;
                            p += 2;
                            cy = y0;
                            spr.w34 = 0;
                            spr.w36 = 0;
                            d = (unsigned char *)((unsigned long)(g_pixel_blocks + 31) & ~31);
                            d += g_pixel_blocks_count << 5;
                            for (col = 0; col < rows; col++) {
                                if (!bits) {
                                    break;
                                }
                                if (bits & 1) {
                                    if (!spr.w34) {
                                        spr.w28 = cx;
                                        spr.w30 = cy;
                                    }
                                    if (spr.w36) {
                                        spr.l12 = 0;
                                        sprite_send_rows(&spr, src);
                                        spr.w34 += spr.w36;
                                        spr.w36 = 0;
                                    }
                                    spr.l12 = tex;
                                    sprite_send_rows(&spr, src);
                                    spr.w34++;
                                    tex++;
                                } else {
                                    if (spr.w34) {
                                        spr.w36++;
                                    }
                                }
                                bits >>= 1;
                                cy += dy;
                            }
                            sprite_send_and_draw(&spr, src, (long)d, bank);
                            cx += dx;
                        }
                    }
                    break;
                case 2:
                    cx = x0;
                    l232 = sprite_is_visible(x0, y0, cols * dx, rows * dy);
                    if (l232) {
                        for (row = 0; row < cols; row++) {
                            cy = y0;
                            spr.w34 = 0;
                            spr.w36 = 0;
                            d = (unsigned char *)((unsigned long)(g_pixel_blocks + 31) & ~31);
                            d += g_pixel_blocks_count << 5;
                            for (col = 0; col < rows; col++) {
                                if (!spr.w34) {
                                    spr.w28 = cx;
                                    spr.w30 = cy;
                                    if (col + 16 < rows) {
                                        l228 = 16;
                                    } else {
                                        l228 = rows - col;
                                    }
                                    l232 = sprite_is_visible(cx, cy, dx, dy * l228);
                                    if (!l232) {
                                        for (k = 0; k < l228; k++) {
                                            tex = *(unsigned long *)p;
                                            p += 4;
                                            cy += dy;
                                        }
                                        col += l228 - 1;
                                        continue;
                                    }
                                }
                                tex = *(unsigned long *)p;
                                p += 4;
                                spr.l12 = tex;
                                if (spr.l12) {
                                    spr.w36 = 0;
                                    sprite_send_rows(&spr, src);
                                    spr.w34++;
                                } else {
                                    if (spr.w34) {
                                        spr.w36 = 16;
                                    }
                                }
                                if (spr.w34 + spr.w36 >= 16) {
                                    sprite_send_and_draw(&spr, src, (long)d, bank);
                                    spr.w34 = 0;
                                    spr.w36 = 0;
                                    d = (unsigned char *)((unsigned long)(g_pixel_blocks + 31) & ~31);
                                    d += g_pixel_blocks_count << 5;
                                }
                                cy += dy;
                            }
                            sprite_send_and_draw(&spr, src, (long)d, bank);
                            cx += dx;
                        }
                    }
                    break;
                case 3:
                    cx = x0;
                    tex = *(unsigned long *)p;
                    p += 4;
                    for (row = 0; row < cols; row++) {
                        cy = y0;
                        spr.w34 = 0;
                        spr.w36 = 1;
                        d = (unsigned char *)((unsigned long)(g_pixel_blocks + 31) & ~31);
                        d += g_pixel_blocks_count << 5;
                        for (col = 0; col < rows; col++) {
                            if (!spr.w34) {
                                spr.w28 = cx;
                                spr.w30 = cy;
                            }
                            spr.l12 = *(unsigned short *)p + tex;
                            p += 2;
                            if (spr.l12) {
                                spr.w36 = 0;
                            } else {
                                spr.w36 = 1;
                            }
                            spr.w28 = cx;
                            spr.w30 = cy;
                            sprite_send_rows(&spr, src);
                            spr.w34++;
                            cy += dy;
                            if (spr.w34 + spr.w36 >= 16) {
                                sprite_send_and_draw(&spr, src, (long)d, bank);
                                spr.w34 = 0;
                                spr.w36 = 0;
                                d = (unsigned char *)((unsigned long)(g_pixel_blocks + 31) & ~31);
                                d += g_pixel_blocks_count << 5;
                            }
                        }
                        sprite_send_and_draw(&spr, src, (long)d, bank);
                        cx += dx;
                    }
                    break;
                case 5:
                    cx = x0;
                    p2 = p + cols * 4;
                    for (row = 0; row < cols; row++) {
                        bits = *(unsigned long *)p;
                        p += 4;
                        cy = y0;
                        spr.w34 = 0;
                        spr.w36 = 0;
                        d = (unsigned char *)((unsigned long)(g_pixel_blocks + 31) & ~31);
                        d += g_pixel_blocks_count << 5;
                        for (col = 0; col < rows; col++) {
                            if (!bits) {
                                break;
                            }
                            if (bits & 1) {
                                if (!spr.w34) {
                                    spr.w28 = cx;
                                    spr.w30 = cy;
                                }
                                if (spr.w36) {
                                    spr.l12 = 0;
                                    sprite_send_rows(&spr, src);
                                    spr.w34 += spr.w36;
                                    spr.w36 = 0;
                                }
                                tex = *(unsigned long *)p2;
                                p2 += 4;
                                spr.l12 = tex;
                                sprite_send_rows(&spr, src);
                                spr.w34++;
                            } else {
                                if (spr.w34) {
                                    spr.w36++;
                                }
                            }
                            bits >>= 1;
                            cy += dy;
                            if (spr.w34 + spr.w36 >= 16) {
                                sprite_send_and_draw(&spr, src, (long)d, bank);
                                spr.w34 = 0;
                                spr.w36 = 0;
                                d = (unsigned char *)((unsigned long)(g_pixel_blocks + 31) & ~31);
                                d += g_pixel_blocks_count << 5;
                            }
                        }
                        sprite_send_and_draw(&spr, src, (long)d, bank);
                        cx += dx;
                    }
                    break;
                case 6:
                    cx = x0;
                    p2 = p + ((cols + 1) >> 1) * 4;
                    for (row = 0; row < cols; row++) {
                        bits = *(unsigned short *)p;
                        p += 2;
                        cy = y0;
                        spr.w34 = 0;
                        spr.w36 = 0;
                        d = (unsigned char *)((unsigned long)(g_pixel_blocks + 31) & ~31);
                        d += g_pixel_blocks_count << 5;
                        for (col = 0; col < rows; col++) {
                            if (!bits) {
                                break;
                            }
                            if (bits & 1) {
                                if (!spr.w34) {
                                    spr.w28 = cx;
                                    spr.w30 = cy;
                                }
                                if (spr.w36) {
                                    spr.l12 = 0;
                                    sprite_send_rows(&spr, src);
                                    spr.w34 += spr.w36;
                                    spr.w36 = 0;
                                }
                                tex = *(unsigned long *)p2;
                                p2 += 4;
                                spr.l12 = tex;
                                sprite_send_rows(&spr, src);
                                spr.w34++;
                            } else {
                                if (spr.w34) {
                                    spr.w36++;
                                }
                            }
                            bits >>= 1;
                            cy += dy;
                        }
                        sprite_send_and_draw(&spr, src, (long)d, bank);
                        cx += dx;
                    }
                    break;
                case 7:
                    tex = *(unsigned long *)p;
                    p += 4;
                    p2 = p + cols * 4;
                    cx = x0;
                    for (row = 0; row < cols; row++) {
                        bits = *(unsigned long *)p;
                        p += 4;
                        cy = y0;
                        spr.w34 = 0;
                        spr.w36 = 0;
                        d = (unsigned char *)((unsigned long)(g_pixel_blocks + 31) & ~31);
                        d += g_pixel_blocks_count << 5;
                        for (col = 0; col < rows; col++) {
                            if (!bits) {
                                break;
                            }
                            if (bits & 1) {
                                if (!spr.w34) {
                                    spr.w28 = cx;
                                    spr.w30 = cy;
                                }
                                if (spr.w36) {
                                    spr.l12 = 0;
                                    sprite_send_rows(&spr, src);
                                    spr.w34 += spr.w36;
                                    spr.w36 = 0;
                                }
                                spr.l12 = *(unsigned short *)p2 + tex;
                                p2 += 2;
                                sprite_send_rows(&spr, src);
                                spr.w34++;
                            } else {
                                if (spr.w34) {
                                    spr.w36++;
                                }
                            }
                            bits >>= 1;
                            cy += dy;
                            if (spr.w34 + spr.w36 >= 16) {
                                sprite_send_and_draw(&spr, src, (long)d, bank);
                                spr.w34 = 0;
                                spr.w36 = 0;
                                d = (unsigned char *)((unsigned long)(g_pixel_blocks + 31) & ~31);
                                d += g_pixel_blocks_count << 5;
                            }
                        }
                        sprite_send_and_draw(&spr, src, (long)d, bank);
                        cx += dx;
                    }
                    break;
                case 8:
                    tex = *(unsigned long *)p;
                    p += 4;
                    p2 = p + ((cols + 1) >> 1) * 4;
                    cx = x0;
                    for (row = 0; row < cols; row++) {
                        bits = *(unsigned short *)p;
                        p += 2;
                        cy = y0;
                        spr.w34 = 0;
                        spr.w36 = 0;
                        d = (unsigned char *)((unsigned long)(g_pixel_blocks + 31) & ~31);
                        d += g_pixel_blocks_count << 5;
                        for (col = 0; col < rows; col++) {
                            if (!bits) {
                                break;
                            }
                            if (bits & 1) {
                                if (!spr.w34) {
                                    spr.w28 = cx;
                                    spr.w30 = cy;
                                }
                                if (spr.w36) {
                                    spr.l12 = 0;
                                    sprite_send_rows(&spr, src);
                                    spr.w34 += spr.w36;
                                    spr.w36 = 0;
                                }
                                spr.l12 = *(unsigned short *)p2 + tex;
                                p2 += 2;
                                sprite_send_rows(&spr, src);
                                spr.w34++;
                            } else {
                                if (spr.w34) {
                                    spr.w36++;
                                }
                            }
                            bits >>= 1;
                            cy += dy;
                        }
                        sprite_send_and_draw(&spr, src, (long)d, bank);
                        cx += dx;
                    }
                    break;
                case 9:
                    tex = *(unsigned long *)p;
                    p += 4;
                    p2 = p + cols * 4;
                    cx = x0;
                    for (row = 0; row < cols; row++) {
                        bits = *(unsigned long *)p;
                        p += 4;
                        cy = y0;
                        spr.w34 = 0;
                        spr.w36 = 0;
                        d = (unsigned char *)((unsigned long)(g_pixel_blocks + 31) & ~31);
                        d += g_pixel_blocks_count << 5;
                        for (col = 0; col < rows; col++) {
                            if (!bits) {
                                break;
                            }
                            if (bits & 1) {
                                if (!spr.w34) {
                                    spr.w28 = cx;
                                    spr.w30 = cy;
                                }
                                if (spr.w36) {
                                    spr.l12 = 0;
                                    sprite_send_rows(&spr, src);
                                    spr.w34 += spr.w36;
                                    spr.w36 = 0;
                                }
                                spr.l12 = *p2++ + tex;
                                sprite_send_rows(&spr, src);
                                spr.w34++;
                            } else {
                                if (spr.w34) {
                                    spr.w36++;
                                }
                            }
                            bits >>= 1;
                            cy += dy;
                            if (spr.w34 + spr.w36 >= 16) {
                                sprite_send_and_draw(&spr, src, (long)d, bank);
                                spr.w34 = 0;
                                spr.w36 = 0;
                                d = (unsigned char *)((unsigned long)(g_pixel_blocks + 31) & ~31);
                                d += g_pixel_blocks_count << 5;
                            }
                        }
                        sprite_send_and_draw(&spr, src, (long)d, bank);
                        cx += dx;
                    }
                    break;
                case 10:
                    tex = *(unsigned long *)p;
                    p += 4;
                    p2 = p + ((cols + 1) >> 1) * 4;
                    cx = x0;
                    for (row = 0; row < cols; row++) {
                        bits = *(unsigned short *)p;
                        p += 2;
                        cy = y0;
                        spr.w34 = 0;
                        spr.w36 = 0;
                        d = (unsigned char *)((unsigned long)(g_pixel_blocks + 31) & ~31);
                        d += g_pixel_blocks_count << 5;
                        for (col = 0; col < rows; col++) {
                            if (!bits) {
                                break;
                            }
                            if (bits & 1) {
                                if (!spr.w34) {
                                    spr.w28 = cx;
                                    spr.w30 = cy;
                                }
                                if (spr.w36) {
                                    spr.l12 = 0;
                                    sprite_send_rows(&spr, src);
                                    spr.w34 += spr.w36;
                                    spr.w36 = 0;
                                }
                                spr.l12 = *p2++ + tex;
                                sprite_send_rows(&spr, src);
                                spr.w34++;
                            } else {
                                if (spr.w34) {
                                    spr.w36++;
                                }
                            }
                            bits >>= 1;
                            cy += dy;
                        }
                        sprite_send_and_draw(&spr, src, (long)d, bank);
                        cx += dx;
                    }
                    break;
                }
            }
            part++;
        }
    }
    return 1;
}
