/* 0x205000-0x205FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 p[0x5C];
    s32 pg;
    s8 q[5];
    u8 at;
    s8 r[0x4BE];
    u8 t[1][16];
} G_2052E0;

extern G_2052E0 *g_colorset;
extern s8 *D_009EB7D0;

extern s32 colorset_swizzle_color(u8, s32);
extern void colorset_color_get_rgba(s32 *, u8, s32);
extern void colorset_line_to_screen(void);

/* 0x2052E0 */
void colorset_line_to_screen(void) {
    s32 i, v;
    for (i = 0; i < 15; i++) {
        s32 *p;
        s32 k;
        colorset_color_get_rgba(&v, (&g_colorset->t[0][g_colorset->at])[g_colorset->pg * 16], i + 1);
        p = (s32 *)(D_009EB7D0 + 0x20400);
        k = colorset_swizzle_color((&g_colorset->t[0][g_colorset->at])[g_colorset->pg * 16], i + 1);
        p += k;
        *p = v;
    }
}
