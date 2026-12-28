/* 0x205000-0x205FFF, part 7: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 p[3];
    s32 kC;
    s8 q[0x4EB];
    u8 a4FB;
    u8 a4FC;
    u8 a4FD;
    u8 a4FE;
    s8 r;
    u8 a500;
    u8 a501;
} G__205D60;

extern G__205D60 *g_colorset;

extern void colorset_range_mark_set(u8, u8);

/* 0x205D60 */
void colorset_range_mark_set(u8 a, u8 b) {
    s32 same = (a == g_colorset->a500) && (b == g_colorset->a501);
    if (g_colorset->kC) {
        g_colorset->a4FB = 0;
        g_colorset->a4FD = 0xE;
        if (g_colorset->a501 < b) {
            g_colorset->a4FC = g_colorset->a501;
            g_colorset->a4FE = b;
        } else {
            g_colorset->a4FC = b;
            g_colorset->a4FE = g_colorset->a501;
        }
    } else if (same) {
        g_colorset->a4FB = (g_colorset->a4FD = g_colorset->a500);
        g_colorset->a4FC = (g_colorset->a4FE = g_colorset->a501);
    } else {
        if (g_colorset->a500 < a) {
            g_colorset->a4FB = g_colorset->a500;
            g_colorset->a4FD = a;
        } else {
            g_colorset->a4FB = a;
            g_colorset->a4FD = g_colorset->a500;
        }
        if (g_colorset->a501 < b) {
            g_colorset->a4FC = g_colorset->a501;
            g_colorset->a4FE = b;
        } else {
            g_colorset->a4FC = b;
            g_colorset->a4FE = g_colorset->a501;
        }
    }
}
