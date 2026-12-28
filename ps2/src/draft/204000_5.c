/* 0x204000-0x204FFF, part 5: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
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
    s32 k0;
    s32 a[5];
    s32 k18;
} G_204890;

extern G_204890 *g_colorset;
extern PIECE_204890 D_00399C80[];
extern PIECE_204890 D_00399F74[];
extern PIECE_204890 D_0039A058[];
extern PIECE_204890 D_0039A100[];
extern POS_204890 g_colorset_places[];
extern s32 D_00399820[];
extern u16 *D_009EB7C8;
extern u8 g_colorset_order[];

extern void colorset_sprite_draw(s32, s32, PIECE_204890 *);
extern void colorset_cursor_draw(void);
extern void colorset_name_plate_draw(void);
extern void colorset_rgb_sliders_draw(u8, u8, u8);

/* 0x204890 */
void colorset_name_plate_draw(void) {
    s32 v;
    s32 *y;
    s8 m = 0;
    PIECE_204890 r;
    POS_204890 *q = &g_colorset_places[27];
    for (v = 0; v < 16; v++) {
        if (D_009EB7C8[(g_colorset_order[g_colorset->k0] * 16) + v] != 0xFFFF) {
            r.page = 1;
            r.u = 0;
            r.v = (v * 16) + 0x28;
            r.w = 0x100;
            r.h = 16;
#ifdef KOFXI_PORT
            r.next = 0; /* never given: what the stack had */
#endif
            colorset_sprite_draw(q->x, D_00399820[m], &r);
            m++;
        }
    }
    if (g_colorset->k18) {
        {
            POS_204890 *p = &g_colorset_places[28];
            colorset_sprite_draw(p->x, p->y, D_0039A058);
        }
        {
            POS_204890 *p = &g_colorset_places[28];
            colorset_sprite_draw(p->x - 0x20, p->y - 0x10, D_0039A100);
        }
    }
    colorset_cursor_draw();
}

/* 0x204D20 */
void colorset_rgb_sliders_draw(u8 h, u8 m, u8 s) {
    colorset_sprite_draw(((POS_204890 *)((s32)(&g_colorset_places[16])))->x + (h * 4), ((POS_204890 *)((s32)(&g_colorset_places[16])))->y,
                  D_00399F74);
    colorset_sprite_draw(((POS_204890 *)((s32)(&g_colorset_places[17])))->x + (m * 4), ((POS_204890 *)((s32)(&g_colorset_places[17])))->y,
                  D_00399F74);
    colorset_sprite_draw(((POS_204890 *)((s32)(&g_colorset_places[18])))->x + (s * 4), ((POS_204890 *)((s32)(&g_colorset_places[18])))->y,
                  D_00399F74);
    colorset_sprite_draw(((POS_204890 *)((s32)(&g_colorset_places[22])))->x, ((POS_204890 *)((s32)(&g_colorset_places[22])))->y,
                  &D_00399C80[h % 10]);
    colorset_sprite_draw(((POS_204890 *)((s32)(&g_colorset_places[19])))->x, ((POS_204890 *)((s32)(&g_colorset_places[19])))->y,
                  &D_00399C80[h / 10]);
    colorset_sprite_draw(((POS_204890 *)((s32)(&g_colorset_places[23])))->x, ((POS_204890 *)((s32)(&g_colorset_places[23])))->y,
                  &D_00399C80[m % 10]);
    colorset_sprite_draw(((POS_204890 *)((s32)(&g_colorset_places[20])))->x, ((POS_204890 *)((s32)(&g_colorset_places[20])))->y,
                  &D_00399C80[m / 10]);
    colorset_sprite_draw(((POS_204890 *)((s32)(&g_colorset_places[24])))->x, ((POS_204890 *)((s32)(&g_colorset_places[24])))->y,
                  &D_00399C80[s % 10]);
    colorset_sprite_draw(((POS_204890 *)((s32)(&g_colorset_places[21])))->x, ((POS_204890 *)((s32)(&g_colorset_places[21])))->y,
                  &D_00399C80[s / 10]);
}
