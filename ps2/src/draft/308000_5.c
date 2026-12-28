/* 0x308000-0x308FFF, part 5: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s8 *D_01D347BC;
extern s8 g_scene3d_lists[];

extern s32 scene3d_object_find(s8 *, s8 *);
extern s32 scene3d_id_find(s8 *, s32);
extern s8 *scene3d_name_find(s8 *, s8 *);
extern void scene3d_events_link(void);

/* 0x308AD0 */
void scene3d_events_link(void) {
    s8 *temp_a1;
    s8 *var_s0;

    var_s0 = D_01D347BC;
    if (var_s0 != NULL) {
        do {
            temp_a1 = FIELD((s32)var_s0, s8 *, 8);
            if (FIELD(temp_a1, s32, 0x28) == 3) {
                FIELD(FIELD(var_s0, s8 *, 8), s32, 0x20) =
                    scene3d_id_find(g_scene3d_lists, FIELD(FIELD(scene3d_name_find(g_scene3d_lists, temp_a1), s8 *, 8), s32, 0x60));
            } else {
                FIELD(FIELD(var_s0, s8 *, 8), s32, 0x20) = scene3d_object_find(g_scene3d_lists, temp_a1);
            }
            var_s0 = FIELD(var_s0, s8 *, 4);
        } while (var_s0 != NULL);
    }
}
