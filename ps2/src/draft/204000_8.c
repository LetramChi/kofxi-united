/* 0x204000-0x204FFF, part 8: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 p[0x64];
    u8 a;
    u8 b;
} G_204F50;

extern G_204F50 *g_colorset;

extern void colorset_color_get(u8 *, u8 *, u8 *, s32, s32);
extern void colorset_rgb_sliders_draw(u8, u8, u8);
extern void colorset_color_sliders_draw(void);

/* 0x204F50 */
void colorset_color_sliders_draw(void) {
    u8 x, y, z;
    colorset_color_get(&x, &y, &z, g_colorset->b, g_colorset->a + 1);
    colorset_rgb_sliders_draw(x, y, z);
}
