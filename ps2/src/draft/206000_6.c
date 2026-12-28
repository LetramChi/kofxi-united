/* 0x206000-0x206FFF, part 6: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    void *f;
    unsigned int a;
    unsigned int t;
} NJS_TEXNAME_206DF0;
typedef struct {
    NJS_TEXNAME_206DF0 *textures;
    unsigned int nbTexture;
} NJS_TEXLIST_206DF0;
typedef struct {
    float x;
    float y;
    float z;
    float u;
    float v;
    unsigned int col;
    unsigned int ocol;
} VTX_206DF0;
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
} COLOR_206DF0;
typedef struct {
    int l0;
    char unk4[4];
    unsigned short w8;
    unsigned short w10;
    short w12;
    short w14;
    unsigned char b16;
    unsigned char b17;
    unsigned char b18;
    unsigned char b19;
    unsigned char b20;
    unsigned char b21;
    unsigned char b22;
    unsigned char b23;
    COLOR_206DF0 c24;
} PART_206DF0;
typedef struct {
    unsigned char **l0;
    NJS_TEXLIST_206DF0 *l4;
    char unk8[4];
    unsigned int l12;
    char unk16[8];
    unsigned int col[4];
    unsigned int ocol[4];
    char unk56[5];
    unsigned char b61;
    char unk62[2];
} SPRSRC_206DF0;
typedef struct {
    SPRSRC_206DF0 *l0;
    VTX_206DF0 *l4;
    unsigned int l8;
    unsigned int l12;
    char unk16[4];
    unsigned int l20;
    int l24;
    short w28;
    short w30;
    char unk32[2];
    short w34;
    unsigned short w36;
    char unk38[2];
    float f40;
    float f44;
    unsigned char b48;
    char unk49[1];
    short w50;
    short w52;
    unsigned char b54;
    char unk55[1];
    float f56;
} FSPR_206DF0;
typedef struct {
    short x;
    short y;
    float z;
    char b8;
    char unk9[39];
    unsigned char b48;
    unsigned char b49;
    char unk50[14];
    int push_x;
    int push_y;
    char unk72[68];
    unsigned char flips;
    char unk141[3];
    float scale_x;
    float scale_y;
    char unk152[4];
    SPRSRC_206DF0 src;
    unsigned int id;
    char unk224[10];
    unsigned short chr;
    char unk236[388];
    unsigned int l624;
    char unk628[30];
    unsigned short w658;
    char unk660[4];
    unsigned char b664;
    char unk665[1];
    unsigned char b666;
    char unk667[1];
    PART_206DF0 part[3];
    char unk788[376];
    unsigned int fl[3];
    unsigned int fl2[3];
    char unk1188[76];
    unsigned char round_flags;
    char unk1265[271];
    int l1536;
    int l1540;
} OBJ_206DF0;
typedef struct {
    s32 cur;
    s32 p;
    s32 st;
    s32 all;
    s32 p2;
    s32 x;
    s32 y;
    s32 two;
    s32 h20;
    s8 q[0xC];
    s32 z30;
    s8 qb[0x28];
    s32 z5C;
    u8 a60;
    u8 a61;
    u8 a62;
    u8 a63;
    u8 a64;
    u8 a65;
    u8 a66;
    u8 a67;
    s8 q2[4];
    u16 u6C;
    u16 pal[0x25B];
    u8 t[1];
} S_206DF0;

extern S_206DF0 *g_colorset;
extern s32 D_01C09BE0;
extern s32 D_01C09BE4;
extern u16 *D_01C09BF0;
extern u16 g_character_palettes[][512];
extern u8 g_colorset_order[];
extern u8 g_menu_which;

extern float depth_next_or(unsigned int a, unsigned char b, float z0);
extern int color_frame(COLOR_206DF0 *c);
extern u32 *character_parts(u16);
extern void *character_data(unsigned short ch);
extern void *memcpy(void *, void *, u32);
extern void *memset(void *, s32, u32);
extern void fighter_color_choose(OBJ_206DF0 *o);
extern void func_0019F2C0(int m);
extern void colorset_cell_draw(s32, s32, s32, s32, s32, s32);
extern void colorset_cell_draw_large(s32, s32, s32, s32, s32, s32);
extern void colorset_fighter_draw(OBJ_206DF0 *);
extern void texture_users_clear_all(void);
extern void cell_palette_send(void *, s32);
extern void cell_picture_send(s32, s32, void *, void *);

/* 0x206DF0 */
void colorset_fighter_draw(OBJ_206DF0 *o) {
    short x;
    void *tex;
    short y;
    int rows;
    unsigned char *p;
    float sx;
    PART_206DF0 *part;
    short y0;
    float sy;
    float k;
    unsigned int *tbl;
    unsigned int v;
    unsigned int l112;
    short x0;
    unsigned short filt;
    long i;
    u16 *pal;
    sx = o->scale_x;
    sy = o->scale_y;
    k = 1.0f;
    if (g_colorset->y) {
        k = 0.5f;
    }
    if (g_menu_which == 5) {
        x = D_01C09BE0;
        y = D_01C09BE4;
    } else {
        x = o->x;
        y = o->y;
    }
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
    fighter_color_choose(o);
    if (!(o->l624 & 4)) {
        func_0019F2C0(0x18000);
        o->b666 &= ~1;
        for (i = 0; i < 3; i++) {
            if ((o->id & 0x180000) && i) {
                continue;
            }
            if (part->b17 && part->b16) {
                switch ((part->b18 >> 4) & 15) {
                case 0:
                    o->z = depth_next_or(o->id, o->b8, o->z);
                    break;
                case 1:
                    depth_next_or(o->id, 1, o->z);
                    break;
                case 2:
                    depth_next_or(o->id, 2, o->z);
                    break;
                case 3:
                    depth_next_or(o->id, 3, o->z);
                    break;
                case 4:
                    depth_next_or(o->id, 4, o->z);
                    break;
                case 5:
                    depth_next_or(o->id, 5, o->z);
                    break;
                case 6:
                    depth_next_or(o->id, 6, o->z);
                    break;
                }
                tbl = character_parts(o->chr);
                if (tbl[0] <= part->w8) {
                    part->w8 = 0;
                }
                l112 = tbl[part->w8 + 1];
                p = ((unsigned char *)character_parts(o->chr)) + l112;
                v = *((unsigned int *)p);
                part->b19 = v;
                part->b20 = v >> 8;
                filt = (v >> 16) & 255;
                rows = (unsigned int)((unsigned char)(v >> 24));
                part->b22 = filt;
                part->b23 = rows;
                if (g_menu_which == 5) {
                    memcpy(g_colorset->pal, D_01C09BF0 + ((o->chr * 0xC00) + (part->b19 * 16)), 0x20);
                } else if (g_colorset->x) {
                    memset(g_colorset->pal, 0, 0x20);
                    if (part->b19 == g_colorset->t[g_colorset->a65 + (g_colorset->z5C * 16)]) {
                        g_colorset->pal[g_colorset->a64 + 1] = 0xFFFF;
                    }
                } else {
                    memcpy(g_colorset->pal,
                           &g_character_palettes[g_colorset_order[g_colorset->cur]][(g_colorset->h20 * 256) + (part->b19 * 16)], 0x20);
                }
                pal = g_colorset->pal;
                l112 = part->c24.b5;
                l112 = (l112 != 255) ? (l112) : (part->c24.b4);
                if (g_colorset->z30) {
                    l112 = 255;
                }
                if (!(o->l624 & 0x49200)) {
                    if (!(o->l624 & 0x200000)) {
                        color_frame(&part->c24);
                    }
                }
                v = (unsigned char)(part->b21 ^ o->flips);
                if (v & 2) {
                    x0 = x - ((short)(part->w12 * sx));
                } else {
                    x0 = x + ((short)(part->w12 * sx));
                }
                if (v & 1) {
                    y0 = y - ((short)(part->w14 * sy));
                } else {
                    y0 = y + ((short)(part->w14 * sy));
                }
                tex = *((void **)character_data(o->chr));
                if (v & 2) {
                    x0 -= sx * (((unsigned short)filt) * 8);
                }
                if (v & 1) {
                    y0 -= sy * (((unsigned short)rows) * 8);
                }
                texture_users_clear_all();
                cell_palette_send(pal, 0);
                cell_picture_send((unsigned short)filt, (unsigned short)rows, p + 4, tex);
                if (g_menu_which == 5) {
                    colorset_cell_draw_large(x0, y0, (unsigned short)filt, (unsigned short)rows, l112, v);
                } else {
                    colorset_cell_draw(D_01C09BE0 + (x0 * k), D_01C09BE4 + (y0 * k), (unsigned short)filt,
                                  (unsigned short)rows, l112, v);
                }
            }
            part++;
        }
    }
}
