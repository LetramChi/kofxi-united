/* 0x14C000-0x14CFFF, part 5: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 g_music_player;
extern s8 D_00415CE8;
extern u8 D_0035E058;
extern u8 D_0035E068;

extern void music_stop(void);
extern void ADXT_SetOutVol(s32, s32);
extern void ADXT_Pause(s32, s32);

/* 0x14CC60 */
void music_stop(void) {
    ADXT_SetOutVol(g_music_player, -0x3E7);
    ADXT_Pause(g_music_player, 1);
    D_00415CE8 = 0;
    D_0035E058 = 0xFF;
    D_0035E068 = 0xFF;
}
