/* 0x18D000-0x18DFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 g_reaction_table;
extern s32 g_reaction_scripts;
extern s32 g_throw_scripts;
extern s32 D_009BBBF0;
extern s32 D_009BBBF8;
extern s32 g_motions;
extern s8 D_009BDBBC[];

extern s32 common_data_load(void);
extern s32 motions_load(void);
extern s32 sound_tables_load(void);
extern s32 damage_flags_owner(s8 *);
extern s32 file_part(s32, s32);

/* 0x18D640 */
s32 common_data_load(void) {
    g_reaction_table = file_part(5, 6);
    g_throw_scripts = file_part(5, 7);
    g_reaction_scripts = file_part(5, 8);
    D_009BBBF8 = file_part(5, 9);
    D_009BBBF0 = file_part(5, 0xA);
    return 1;
}

/* 0x18D6C0 */
s32 motions_load(void) {
    g_motions = file_part(5, 5);
    return 1;
}

/* 0x18D6F0 */
s32 sound_tables_load(void) {
    return 1;
}

/* 0x18DE80 */
s32 damage_flags_owner(s8 *arg0) {
    s32 var_v0;

    var_v0 = FIELD(arg0, s32, 0xDC);
    if (var_v0 & 0xC00) {
        var_v0 = FIELD(FIELD(*(s32 *)(D_009BDBBC + (((u32)(var_v0 & 0xC) >> 2) * 0x248)), s8 *, 0x10), s32, 0xDC);
    }
    return var_v0;
}
