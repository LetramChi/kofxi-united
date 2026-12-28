/* 0x322000-0x322FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s16 g_clip_entries_count;
extern s32 D_01DCF02C;
extern s32 D_01DCF030;

extern void clip_entries_restore(void);

/* 0x322180 */
void clip_entries_restore(void) {
    if (D_01DCF030 < D_01DCF02C) {
        g_clip_entries_count = (s16)D_01DCF02C;
    }
}
