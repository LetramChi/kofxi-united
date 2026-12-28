/* 0x30D000-0x30DFFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 scene3d_object_hide(s8 *, s32, s32, u32);
extern s32 scene3d_event_end(s8 *, s32, s32, u32);
extern void scene3d_events_frame(s8 *);

/* 0x30D3F0 */
void scene3d_events_frame(s8 *arg0) {
    s32 temp_a2;
    u32 temp_a0;
    u32 temp_a3;
    u32 temp_v1;
    s8 *temp_a0_2;
    s8 *var_s0;

    var_s0 = FIELD(arg0, s8 *, 0x1C);
    if (var_s0 != NULL) {
        do {
            temp_a0 = FIELD((u32)var_s0, u32, 0xC);
            if (temp_a0 != -1U) {
                temp_v1 = temp_a0 + 1;
                temp_a0_2 = FIELD(var_s0, s8 *, 8);
                FIELD((s32)var_s0, u32, 0xC) = temp_v1;
                temp_a3 = FIELD(temp_a0_2, u32, 0x24);
                if (temp_v1 >= temp_a3) {
                    temp_a2 = FIELD(temp_a0_2, s32, 0x28);
                    if (temp_a2 == 3) {
                        scene3d_event_end(arg0, FIELD(temp_a0_2, s32, 0x20), temp_a2, temp_a3);
                    } else {
                        scene3d_object_hide(arg0, FIELD(temp_a0_2, s32, 0x20), temp_a2, temp_a3);
                    }
                    FIELD(var_s0, u32, 0xC) = -1U;
                }
            }
            var_s0 = FIELD(var_s0, s8 *, 4);
        } while (var_s0 != NULL);
    }
}
