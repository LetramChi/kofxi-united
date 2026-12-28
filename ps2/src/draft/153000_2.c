/* 0x153000-0x153FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 g_stage_file;
extern s32 D_0092EF68;
extern s32 D_0092EF70;
extern s32 D_0092EF78;
extern s32 D_0092EF80;
extern s32 D_0092EF88;
extern s32 g_effect_files[4];
extern s8 g_stage_textures[];
extern s8 D_0035E7C0[];
extern s8 g_stage_loaded;
extern void *g_scene3d_file;

extern s32 stage_picture_file_load();
extern s32 stage_3d_file_load();
extern void stage_load(void);
extern void stage_free(void);
extern void sound_tables_free(s32);
extern void scene3d_free(void);
extern void file_slot_free(s32);
extern void njReleaseTexture(void *);
extern void syFree(void *);

/* 0x153830 */
void stage_load(void) {
    if (g_stage_loaded < 9) {
        stage_picture_file_load();
        return;
    }
    stage_3d_file_load();
}

/* 0x153870 */
void stage_free(void) {
    s32 i;
    file_slot_free(4);
    for (i = 0; i < ((sizeof(g_effect_files)) / 4); i++) {
        g_effect_files[i] = 0;
    }
    D_0092EF68 = 0;
    g_stage_file = 0;
    D_0092EF70 = 0;
    D_0092EF88 = 0;
    D_0092EF80 = 0;
    D_0092EF78 = 0;
    sound_tables_free(2);
    njReleaseTexture(g_stage_textures);
    njReleaseTexture(D_0035E7C0);
    if (g_scene3d_file) {
        syFree(g_scene3d_file);
    }
    g_scene3d_file = 0;
    scene3d_free();
}
