/* 0x205000-0x205FFF, part 6: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[8];
    s32 on;
    s32 c;
    s8 b[12];
    s32 k;
    s8 d[0x45];
    u8 at;
    s8 e[0x493];
    u8 f[9];
} G_205C80;

extern G_205C80 *g_colorset;
extern u8 g_colorset_order[];

extern void colorset_marks_set(u8, u8, u8, u8);

/* 0x205C80 */
void colorset_marks_set(u8 a, u8 b, u8 c, u8 d) {
    g_colorset->f[0] = g_colorset_order[a];
    g_colorset->f[1] = g_colorset->k ? g_colorset->at : b;
    g_colorset->f[4] = c;
    g_colorset->f[2] = c;
    g_colorset->f[7] = c;
    g_colorset->f[5] = d;
    g_colorset->f[3] = d;
    g_colorset->f[8] = d;
    g_colorset->f[6] = g_colorset->k != 0;
    if (g_colorset->c) {
        g_colorset->f[2] = 0;
        g_colorset->f[4] = 14;
    }
    g_colorset->on = 1;
}
