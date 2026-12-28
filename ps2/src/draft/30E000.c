/* 0x30E000-0x30EFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 object_set_function(s8 *, s32);
extern void round_restart_next_frame(s32);
extern void round_restart();

/* 0x30E8C0 */
void round_restart_next_frame(s32 arg0) {
    object_set_function((s8 *)round_restart, arg0);
}
