/* 0x321000-0x321FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s8 *g_loading_members;
extern s8 *D_01DC03C4;
extern s8 *D_01DC03C8;
extern s8 *D_01DC03CC;
extern s8 *D_01DC03D0;
extern s8 *D_01DC03D4;
extern u8 g_loading_tasks;
extern u8 D_01DC03A4;
extern u8 D_01DC03A8;
extern u8 D_01DC03AC;
extern u8 D_01DC03B0;
extern u8 D_01DC03B4;

extern s32 character_file_load_now(s32);
extern s32 fighters_files_load_now(void);
extern s32 member_files_load_now(s8 *, s32);
extern s32 effects_character_load_now(s32);
extern s32 texture_hook_none(void);
extern void common_sounds_load(u8);

/* 0x3211F0 */
s32 fighters_files_load_now(void) {
    effects_character_load_now(0x30);
    common_sounds_load(2U);
    character_file_load_now(0x31);
    member_files_load_now(g_loading_members, (s32)g_loading_tasks);
    member_files_load_now(D_01DC03C4, (s32)D_01DC03A4);
    member_files_load_now(D_01DC03C8, (s32)D_01DC03A8);
    member_files_load_now(D_01DC03CC, (s32)D_01DC03AC);
    member_files_load_now(D_01DC03D0, (s32)D_01DC03B0);
    member_files_load_now(D_01DC03D4, (s32)D_01DC03B4);
    return 1;
}

/* 0x321640 */
s32 texture_hook_none(void) {
    return 0;
}
