/* 0x30D000-0x30DFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 scene3d_nodes_animate(s32);
extern s32 scene3d_mesh_keys_frame(s32);
extern s32 scene3d_textures_change_frame(s32);
extern s32 scene3d_textures_scroll_frame(s32);
extern s32 scene3d_uv_move_frame(s32);
extern s32 scene3d_events_frame();
extern void scene3d_tree_hide(s32, s8 *, s32);
extern void scene3d_object_hide(s32, s8 *, s32, s32);
extern void scene3d_animate(s32);

/* 0x30D380 */
void scene3d_object_hide(s32 arg0, s8 *arg1, s32 arg2, s32 arg3) {
    s8 *temp_a1;
    s8 *temp_t2;

    temp_t2 = FIELD(arg1, s8 *, 0x10);
    FIELD(temp_t2, s32, 0x24) = (s32)(FIELD(temp_t2, s32, 0x24) | 0x10000000);
    if (arg2 == 2) {
        temp_a1 = FIELD(arg1, s8 *, 8);
        if (temp_a1 != NULL) {
            scene3d_tree_hide(arg0, temp_a1, arg3);
        }
    }
}

/* 0x30D4A0 */
void scene3d_animate(s32 arg0) {
    scene3d_events_frame();
    scene3d_nodes_animate(arg0);
    scene3d_mesh_keys_frame(arg0);
    scene3d_textures_change_frame(arg0);
    scene3d_textures_scroll_frame(arg0);
    scene3d_uv_move_frame(arg0);
}
