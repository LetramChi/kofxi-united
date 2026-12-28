/* 0x131000-0x131FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_00415608;
extern s32 D_004159C0;
extern s8 g_select_textures[];

extern s32 file_list_free(u32);
extern s32 file_slot_free(s32);
extern s32 njReleaseTexture(s8 *);
extern void select_free(void);

/* 0x131C70 */
void select_free(void) {
    s32 *var_v1;
    u32 var_a0;

    njReleaseTexture(g_select_textures);
    file_slot_free(1);
    var_a0 = 0;
    var_v1 = &D_004159C0;
    do {
        var_a0 += 1;
        *var_v1 = 0;
        var_v1 += 1;
    } while (var_a0 < 0x36U);
    D_00415608 = 0;
    file_list_free(var_a0);
}
