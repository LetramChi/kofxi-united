/* 0x309000-0x309FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_01D21E28;
extern s32 g_scene3d_file;
extern s32 D_01D31E58;
extern s8 g_scene3d_palette_packets[];
extern s8 g_scene3d_texture_packets[];
extern s8 D_01D339A0[];
extern s8 g_scene3d_palettes[];
extern s8 g_scene3d_textures[];
extern s8 g_scene3d_lists[];
extern u32 D_01D31E68;

extern /* n points of four floats times a matrix, seen in perspective (Sony's VU0 sample, in assembler) */
       /* clang-format off */
asm void scene3d_points_to_screen_float();
extern s32 sceGsSyncPath(s32, s32);
extern s32 sceGsExecLoadImage(s8 *, s32);
extern s32 ps2_FlushCache(s32);
extern s32 scene3d_lists_clear();
extern s32 scene3d_scene_clear();
extern s32 scene3d_objects_read(s32 *);
extern s32 scene3d_materials_read(s32 *);
extern s32 scene3d_skins_read(s32 *);
extern s32 scene3d_motions_read(s32 *);
extern s32 scene3d_uv_motions_read(s32 *);
extern s32 scene3d_scrolled_textures_read(s32 *);
extern s32 scene3d_color_motions_read(s32 *);
extern s32 scene3d_events_read(s32 *);
extern s32 scene3d_textures_read(s32 *);
extern s32 scene3d_objects_materials_link();
extern s32 scene3d_skins_link();
extern s32 scene3d_motions_link();
extern s32 scene3d_uv_motions_link();
extern s32 scene3d_scrolled_textures_copy();
extern s32 scene3d_color_motions_link();
extern s32 scene3d_events_link();
extern s32 scene3d_packets_make();
extern s32 scene3d_scene_read(s32 *);
extern s32 scene3d_textures_send();
extern s32 scene3d_rest_matrices(s8 *);
extern s32 scene3d_base_matrices(s8 *);
extern void scene3d_build(void);
extern void scene3d_free(void);
extern void scene3d_texture_use(s8 *);

/* 0x309630 */
void scene3d_build(void) {
    s32 sp1C;

    scene3d_lists_clear();
    scene3d_scene_clear();
    sp1C = g_scene3d_file;
    scene3d_objects_read(&sp1C);
    scene3d_materials_read(&sp1C);
    scene3d_skins_read(&sp1C);
    scene3d_motions_read(&sp1C);
    scene3d_uv_motions_read(&sp1C);
    scene3d_scrolled_textures_read(&sp1C);
    scene3d_color_motions_read(&sp1C);
    scene3d_events_read(&sp1C);
    scene3d_scene_read(&sp1C);
    scene3d_textures_read(&sp1C);
    scene3d_objects_materials_link();
    scene3d_skins_link();
    scene3d_motions_link();
    scene3d_uv_motions_link();
    scene3d_scrolled_textures_copy();
    scene3d_color_motions_link();
    scene3d_events_link();
    scene3d_textures_send();
    scene3d_packets_make();
    scene3d_rest_matrices(g_scene3d_lists);
    scene3d_base_matrices(g_scene3d_lists);
}

/* 0x309730 */
void scene3d_free(void) {
    D_01D31E58 = 0;
}

/* 0x309770 */
void scene3d_texture_use(s8 *arg0) {
    s32 *temp_s0;
    s32 temp_s0_2;
    s32 temp_s0_3;
    s32 temp_s1;
    u32 temp_s2;

    temp_s2 = FIELD(arg0, u32, 0x60);
    if ((temp_s2 != -1U) && (temp_s2 >= 7U) && (temp_s2 != D_01D31E68)) {
        temp_s1 = temp_s2 * 4;
        temp_s0 = D_01D339A0 + temp_s1;
        if (*temp_s0 != 0) {
            ps2_FlushCache(0);
            temp_s0_3 = temp_s2 * 0x60;
            sceGsExecLoadImage(g_scene3d_texture_packets + temp_s0_3, *temp_s0);
            sceGsSyncPath(0, 0);
            sceGsExecLoadImage(g_scene3d_palette_packets + temp_s0_3, *(s32 *)(g_scene3d_palettes + temp_s1));
        } else {
            ps2_FlushCache(0);
            temp_s0_2 = temp_s2 * 0x60;
            sceGsExecLoadImage(g_scene3d_texture_packets + temp_s0_2, *(s32 *)(g_scene3d_textures + temp_s1));
            sceGsSyncPath(0, 0);
            sceGsExecLoadImage(g_scene3d_palette_packets + temp_s0_2, *(s32 *)(g_scene3d_palettes + temp_s1));
        }
        D_01D31E68 = temp_s2;
        D_01D21E28 += 1;
    }
}

/* 0x309D70 */
/* n points of four floats times a matrix, seen in perspective (Sony's VU0 sample code, in assembler) */
/* clang-format off */
asm void scene3d_points_to_screen_float(void) { .set noreorder
    lqc2 vf4, 0(a1)
    lqc2 vf5, 0x10(a1)
    lqc2 vf6, 0x20(a1)
    lqc2 vf7, 0x30(a1)
L309D80:
    lqc2 vf8, 0(a2)
    vmulax.xyzw ACC, vf4, vf8x
    vmadday.xyzw ACC, vf5, vf8y
    vmaddaz.xyzw ACC, vf6, vf8z
    vmaddw.xyzw vf9, vf7, vf8w
    vdiv Q, vf0w, vf9w
    vwaitq
    vmulq.xyz vf9, vf9, Q
    sqc2 vf9, 0(a0)
    addi a3, a3, -1
    addi a2, a2, 0x10
    bne zero, a3, L309D80
    addi a0, a0, 0x10
    jr ra
    nop
}
