/* 0x205000-0x205FFF, part 5: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 p[0x64];
    u8 a;
    u8 b;
    s8 q[2];
    u8 c;
} G_205510;
typedef struct {
    s8 a[6];
    u16 k;
    s8 p[4];
} K_205650;

extern G_205510 *g_colorset;
extern K_205650 pads[];
extern u8 g_active_pad;

extern u8 menu_cursor_left_right_stop(u8, u8, u16);
extern u8 menu_number_left_right(u8, u8, u16);
extern void colorset_color_get(u8 *, u8 *, u8 *, s32, s32);
extern void colorset_color_put(u8, u8, u8, s32, s32);
extern void colorset_color_to_screen(void);
extern void colorset_rgb_edit_all(void);

/* 0x205650 */
void colorset_rgb_edit_all(void) {
    s8 x;
    u8 y;
    u8 z;
    colorset_color_get(&x, &y, &z, g_colorset->b, g_colorset->a + 1);
    x = menu_cursor_left_right_stop(32, x, g_active_pad[pads].k);
    y = menu_number_left_right(32, y, g_active_pad[pads].k);
    z = menu_number_left_right(32, z, g_active_pad[pads].k);
    colorset_color_put(x, y, z, g_colorset->b, g_colorset->a + 1);
    colorset_color_to_screen();
}
