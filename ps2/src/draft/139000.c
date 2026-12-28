/* 0x139000-0x139FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern u8 g_voice_read_step;
extern u8 g_preload_step;

extern s32 object_set_function(s8 *, s32);
extern void order_select_end_wait(s32);
extern void order_select_end();

/* 0x139560 */
void order_select_end_wait(s32 arg0) {
    if ((g_voice_read_step == 0) && (g_preload_step == 0xFF)) {
        object_set_function((s8 *)order_select_end, arg0);
    }
}
