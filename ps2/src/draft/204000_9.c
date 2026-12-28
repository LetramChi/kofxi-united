/* 0x204000-0x204FFF, part 9: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u16 page;
    u16 u;
    u16 v;
    u16 w;
    u16 h;
    u16 next;
} PIECE_204890;
typedef struct {
    u16 x;
    u16 y;
} POS_204890;
typedef struct {
    s8 q[0x64];
    u8 k64;
    u8 k65;
    s8 r[2];
    u8 k68;
} G_204FA0;

extern G_204FA0 *g_colorset;
extern PIECE_204890 D_00399F80[];
extern POS_204890 g_colorset_places[];

extern void colorset_color_get(u8 *, u8 *, u8 *, s32, s32);
extern void colorset_sprite_draw(s32, s32, PIECE_204890 *);
extern void colorset_hsv_sliders_draw(s8);

/* 0x204FA0 */
void colorset_hsv_sliders_draw(s8 all) {
    u8 h;
    u8 m;
    u8 s;
    colorset_color_get(&h, &m, &s, g_colorset->k65, g_colorset->k64 + 1);
    if (all) {
        {
            POS_204890 *p = &g_colorset_places[16];
            colorset_sprite_draw(p->x + (h * 4), p->y, D_00399F80);
        }
        {
            POS_204890 *p = &g_colorset_places[17];
            colorset_sprite_draw(p->x + (m * 4), p->y, D_00399F80);
        }
        {
            POS_204890 *p = &g_colorset_places[18];
            colorset_sprite_draw(p->x + (s * 4), p->y, D_00399F80);
        }
    }
    if (!all) {
        switch (g_colorset->k68) {
        case 0: {
            POS_204890 *p = &g_colorset_places[16];
            colorset_sprite_draw(p->x + (h * 4), p->y, D_00399F80);
        } break;
        case 1: {
            POS_204890 *p = &g_colorset_places[17];
            colorset_sprite_draw(p->x + (m * 4), p->y, D_00399F80);
        } break;
        case 2: {
            POS_204890 *p = &g_colorset_places[18];
            colorset_sprite_draw(p->x + (s * 4), p->y, D_00399F80);
        } break;
        }
    }
}
