/* 0x137000-0x137FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_00415930;
extern s32 D_00415934;
extern s32 D_00415938;
extern s32 D_0041593C;
extern s32 D_00415940;
extern s32 D_00415944;
extern s32 D_00415948;
extern s8 D_0035D838[];

extern s32 music_stop();
extern s32 sounds_cut_all();
extern s32 tasks_clear();
extern s32 file_list_free();
extern s32 file_slot_free(s32);
extern s32 njReleaseTexture(s8 *);
extern void leader_select_free(void);

/* 0x1370B0 */
void leader_select_free(void) {
    tasks_clear();
    sounds_cut_all();
    music_stop();
    njReleaseTexture(D_0035D838);
    file_slot_free(2);
    D_00415930 = 0;
    D_00415934 = 0;
    D_00415938 = 0;
    D_0041593C = 0;
    D_00415940 = 0;
    D_00415944 = 0;
    D_00415948 = 0;
    file_list_free();
}
