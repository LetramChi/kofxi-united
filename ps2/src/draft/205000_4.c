/* 0x205000-0x205FFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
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
    u16 k;
    s8 p[10];
} K_205510;

extern G_205510 *g_colorset;
extern K_205510 D_009BEA26[];
extern u8 g_active_pad;

extern u8 menu_cursor_left_right_wrap(s8, u8, u16);
extern void colorset_color_get(u8 *, u8 *, u8 *, s32, u32);
extern void colorset_color_put(u8, u8, u8, s32, s32);
extern void colorset_color_to_screen(void);
extern void colorset_rgb_edit(void);

/* 0x205510 */
void colorset_rgb_edit(void) {
    s8 x;
    s8 y;
    s8 z;
    colorset_color_get(&x, &y, &z, g_colorset->b, g_colorset->a + 1);
    switch (g_colorset->c) {
    case 0:
        x = menu_cursor_left_right_wrap(32, x, D_009BEA26[(s32)g_active_pad].k);
        break;

    case 1:
        y = menu_cursor_left_right_wrap(32, y, (*(g_active_pad + D_009BEA26)).k);
        break;

    case 2:
        z = menu_cursor_left_right_wrap(32, z, (*(g_active_pad + D_009BEA26)).k);
        break;
    }

    colorset_color_put(x, y, z, g_colorset->b, g_colorset->a + 1);
    colorset_color_to_screen();
}
