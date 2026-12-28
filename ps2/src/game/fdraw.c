/* fdraw.c - drawing the fighters: the list of fighters to draw this frame, their parts, and
 * drawing each one.
 * From kofxi-atomiswave's src/game/fdraw.c, the same game on another board. */
#include "game/kofxi.h"

typedef struct {
    int unk[4];
    void *work;
} TASK;

/* Ninja's NJS_TEXNAME and NJS_TEXLIST */
typedef struct {
    void *filename;
    unsigned int attr;
    unsigned int texaddr;
} NJS_TEXNAME;

typedef struct {
    NJS_TEXNAME *textures;
    unsigned int nbTexture;
} NJS_TEXLIST;

void njReleaseTexture(NJS_TEXLIST *texlist);
void njExecuteFade();
void njFadeEnable(void);
void njFadeDisable(void);

/* a textured vertex (Ninja's NJS_TEXTURE_VTX, 28 bytes) */
typedef struct {
    float x;
    float y;
    float z;
    float u;
    float v;
    unsigned int col;
    unsigned int ocol;
} VTX;

void njSetTexture(NJS_TEXLIST *tl);
void njSetPaletteBankNum(unsigned int bank, int n);
void njSetTextureNum(unsigned int n);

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
    int l0;                    /* 0 */
    char unk4[4];
    unsigned short w8;          /* 8 */
    unsigned short w10;                  /* 10 */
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
    unsigned int l12;          /* 12 */
    char unk16[8];
    unsigned int col[4];       /* 24: the four corners' colours */
    unsigned int ocol[4];      /* 40: and offset colours */
    char unk56[5];
    unsigned char b61;          /* 61: in main memory, not in texture memory */
    char unk62[2];
} SPRSRC;

/* a fighter's sprite of a few 8-pixel rows (the hit sparks' strip?) */
typedef struct {
    SPRSRC *l0;                 /* 0 */
    VTX *l4;                    /* 4: its four vertices */
    unsigned int l8;           /* 8 */
    unsigned int l12;          /* 12: its texture */
    char unk16[4];
    unsigned int l20;          /* 20 */
    int l24;                   /* 24: -1, or the next of its own textures */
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
    int push_x;                /* 64: pushed in x */
    int push_y;                /* 68: in y */
    char unk72[68];
    unsigned char flips;        /* 140: flips */
    char unk141[3];
    float scale_x;              /* 144: scale x */
    float scale_y;              /* 148: scale y */
    char unk152[4];
    SPRSRC src;                 /* 156 */
    unsigned int id;           /* 220: the player */
    char unk224[10];
    unsigned short chr;         /* 234: the character */
    char unk236[388];
    unsigned int l624;         /* 624 */
    char unk628[30];
    unsigned short w658;        /* 658 */
    char unk660[4];
    unsigned char b664;         /* 664 */
    char unk665[1];
    unsigned char b666;         /* 666 */
    char unk667[1];
    PART part[3];               /* 668 */
    char unk788[376];
    unsigned int fl[3];        /* 1164: flags */
    unsigned int fl2[3];       /* 1176 */
    char unk1188[76];
    unsigned char round_flags;  /* 1264 */
    char unk1265[271];
    int l1536;                 /* 1536: shaken in x */
    int l1540;                 /* 1540: in y */
} OBJ;

extern unsigned char g_fade_flags;    /* 1: fade the fighters, 2: stop after */
extern float g_fade_level;            /* how much */

/* the file's variables, in the order they have in RAM (8C217FCC-8C25B250) */
unsigned int g_draw_list_count;               /* fighters in the list */
OBJ *player_table[128];                   /* the fighters to draw this frame */
NJS_TEXNAME D_009B6DD0[1024];
unsigned int g_sprite_texture_next;
unsigned int D_009B9DF8;
unsigned int g_pixel_blocks_count;
unsigned char g_8C21B200[262208];       /* 32-byte blocks of pixels to send this frame */
int D_009B6BB8;
int D_009B6BB0;
int D_009B6BA8;
int D_009B6BA0;

/* the fighters' textures */
NJS_TEXLIST g_common_textures = { D_009B6DD0, 1024 };
void halt();
void depth_flag_clear(void);
void draw_textured(VTX *v, int n, unsigned int t, int a);
unsigned char shadow_alpha(short y);
extern NJS_TEXLIST g_effect_textures;
void syMemCopy32(void *d, void *s, int n);
void texture_read_add(NJS_TEXLIST *t, unsigned int a, unsigned int d, unsigned int o, int n);
void texture_queue_add2(NJS_TEXLIST *t, unsigned int tex, int b, int a, int n);
int abs(int);
void fighter_color_choose(OBJ *o);
void func_0019F2C0(int m);
void njTextureFilterMode(int m);
unsigned int *character_parts(unsigned short ch);
TASK *member_task_of(unsigned int pl);
int fighter_color_row(OBJ *o, PART *p, unsigned char a, unsigned short b);
int color_frame(COLOR *c);
float depth_next_or(unsigned int a, unsigned char b, float z0);
unsigned int sprite_send_rows(FSPR *s, SPRSRC *x);
int sprite_is_visible(int a, int b, int c, int d);
void sprite_send_and_draw(FSPR *s, SPRSRC *x, int c, int bank);
void sprite_draw(FSPR *s, int bank);
extern unsigned int g_debug_bits[];  /* drawing flags */
/* the shadows: which way they fall, how long they are */
typedef struct {
    unsigned char mode;
    float len;
} SHADOW;
extern SHADOW g_fog;
int fighter_parts_draw(OBJ *o);
void color_clear(COLOR *c);
int part_clear(PART *p);

/* whether a player number is not one of the slots' */
int id_is_not_a_slot(unsigned int a)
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
    int i;

    g_sprite_texture_next = 0;
    D_009B9DF8 = 0;
    g_pixel_blocks_count = 0;
    g_draw_list_count = 0;
    for (i = 0; i < 128; i++) {
        player_table[i] = 0;
    }
    D_009B6BB8 = 0;
    D_009B6BB0 = 0;
    D_009B6BA8 = 0;
    D_009B6BA0 = 0;
}

/* put a fighter in the list */
void draw_list_add(OBJ *o)
{
    int l0;

    if (o) {
        if (g_draw_list_count < 128) {
            if (id_is_not_a_slot(o->id)) {
                halt();
            }
            player_table[g_draw_list_count] = o;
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
    unsigned int i;
    int l68;
    OBJ *o;
    float m[16];

    for (i = 0; i < g_draw_list_count; i++) {
        o = player_table[i];
        if (!o->id) {
            halt();
        }
        if (g_fade_flags & 1) {
            njExecuteFade(g_fade_level);
            njFadeEnable();
        }
        fighter_parts_draw(o);
        if (g_fade_flags & 2) {
            njFadeDisable();
        }
    }
    D_009B9DF8 = g_sprite_texture_next;
    g_pixel_blocks_count = 0;
    g_draw_list_count = 0;
    depth_flag_clear();
}

/* set up n parts */
int parts_clear(PART *p, int n)
{
    int i;
    PART *q;

    q = p;
    for (i = 0; i < n; i++) {
        part_clear(q);
        color_clear(&q->c24);
        q++;
    }
    return 0;
}

int part_clear(PART *p)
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
int part_copy(PART *d, PART *s)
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

/* draw a fighter: each of its three parts is a grid of 8x8 cells, read from the character's
 * table in one of ten packings, sent in strips of up to 16 and drawn */
extern void fighter_part_add(short x, short y, unsigned char kind, float sx, float sy, float z, unsigned short cols, unsigned short rows, unsigned char flip, unsigned int bank, void *tex, void *p, FSPR *s, int mode, unsigned char b, int alpha, unsigned int ocol);
extern void *character_data(unsigned short ch);
extern short g_view_left;
extern short g_view_top;
/* draw a fighter: each of its three parts is a grid of 8x8 cells, read from the character's
 * table in one of ten packings */
int fighter_parts_draw(OBJ *o)
{
    short x;
    float z;
    void *tex;
    FSPR spr;
    short y;
    int rows;
    unsigned char *p;
    VTX vt[4];
    unsigned int bank;
    unsigned int ocol;
    float sx;
    PART *part;
    short y0;
    int alpha;
    float sy;
    unsigned int *tbl;
    unsigned short kind;
    unsigned int v;
    int mode;
    unsigned int l112;
    short x0;
    SPRSRC *src;
    unsigned short filt;
    int cols;
    long i;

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
    part = o->part;
    src = &o->src;
    spr.l4 = vt;
    spr.l0 = src;
    spr.f40 = sx;
    spr.f44 = sy;
    fighter_color_choose(o);
    if (!(o->l624 & 4)) {
        func_0019F2C0(0x18000);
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
                switch (filt) {
                case 3:
                case 0:
                    switch (o->id & ~255) {
                    case 0x100:
                    case 0x200:
                    case 0x80000:
                    case 0x100000:
                        mode = 0x2000;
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
                        mode = 0;
                        break;
                    default:
                        halt();
                        break;
                    }
                    break;
                case 1:
                    mode = 0;
                    break;
                case 2:
                    mode = 0x2000;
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
                        spr.l24 = ((OBJ *)member_task_of(o->id)->work)->part[i].l0;
                    }
                }
                v = *(unsigned int *)p;
part->b19 = v;
part->b20 = (unsigned char)(v >> 8);
filt = (unsigned short)(v >> 16) & 255;
cols = filt;
rows = (unsigned int)(unsigned char)(v >> 24);
part->b22 = cols;
part->b23 = rows;
                bank = fighter_color_row(o, part, o->b664, o->w658);
                ocol = src->ocol[0];
alpha = part->c24.b5;
 alpha = alpha != 255 ? alpha : part->c24.b4;
                if (!(o->l624 & 0x49200)) {
                    if (!(o->l624 & 0x200000)) {
                        color_frame(&part->c24);
                    }
                }
                if (o->id & 0x70000) {
                    alpha = 255;
                    ocol = 0;
                }
                spr.l8 = part->w8;
                spr.b48 = part->b21 ^ o->flips;
                if (spr.b48 & 2) {
                    x0 = x - (short)(part->w12 * sx);
                } else {
                    x0 = x + (short)(part->w12 * sx);
                }
                if (spr.b48 & 1) {
                    y0 = y - (short)(part->w14 * sy);
                } else {
                    y0 = y + (short)(part->w14 * sy);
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
                tex = *(void **)character_data(o->chr);
                if (spr.b48 & 2) {
                    x0 -= sx * ((unsigned short)cols * 8);
                }
                if (spr.b48 & 1) {
                    y0 -= sy * ((unsigned short)rows * 8);
                }
                x0 -= g_view_left;
                y0 -= g_view_top;
                fighter_part_add(x0, y0, part->b20, sx, sy, z, cols, rows, spr.b48, bank, tex, p + 4, &spr, mode, src->b61, alpha, ocol);
            }
            part++;
        }
    }
}
