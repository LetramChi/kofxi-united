/* 0x206000-0x206FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 a;
    s32 p;
    s32 st;
    s32 all;
    s32 p2;
    s32 x;
    s32 y;
    s32 two;
    s32 p3;
    s32 v;
    s8 q[0x10];
    s32 z38;
    s32 p4;
    s32 z40;
    s8 r[0x1D];
    u8 a61;
    u8 a62;
    u8 a63;
    u8 a64;
    u8 a65;
    u8 a66;
    u8 a67;
    s8 s[0x488];
    u8 f0;
} G_206530;
typedef struct {
    u16 x;
    u16 y;
} POS_204890;

extern G_206530 *g_colorset;
extern POS_204890 D_0039A1D4;
extern s32 D_00399820[];
extern s32 D_00399860[];
extern s8 D_00399EFC[];
extern s8 D_0039A064[];
extern u32 g_frame_count;

extern void colorset_sprite_draw(s32, s32, void *);
extern void colorset_color_sliders_draw(s32);
extern void colorset_hsv_sliders_draw(s32);
extern void colorset_sliders_task(void);

/* 0x206530 */
void colorset_sliders_task(void) {
    s32 *t;
    s32 x, i;
    u8 a, b;
    if (g_colorset->f0 == 0) {
        return;
    }
    colorset_sprite_draw(((POS_204890 *)(s32)&D_0039A1D4)->x, ((POS_204890 *)(s32)&D_0039A1D4)->y, D_0039A064);
    colorset_color_sliders_draw(0);
    if (g_colorset->f0 == 2) {
        colorset_hsv_sliders_draw(g_colorset->v);
    }
    if (g_colorset->two) {
        a = g_colorset->a66;
        b = g_colorset->a67;
        x = 0x3E;
        t = D_00399860;
    } else {
        a = g_colorset->a64;
        b = g_colorset->a65;
        x = 0x150;
        t = D_00399820;
    }
    if (g_colorset->all) {
        for (i = 0; i < 15; i++, x += 16) {
            colorset_sprite_draw(x, t[b], D_00399EFC);
        }
    } else if (g_frame_count % 30 * 255 / 30 > 0x88) {
        colorset_sprite_draw(x + a * 16, t[b], D_00399EFC);
    }
}
