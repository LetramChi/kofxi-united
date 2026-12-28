/* 0x14D000-0x14DFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_0087EAE0;
extern s32 g_music_player;
extern s8 D_00415D18;
extern s8 g_sound_players[];
extern s8 D_00415DC4[];
extern s8 D_0087EAD8;

extern void sound_player_clear(s32);
extern void sound_cut(s32, s32);
extern void sounds_cut_but_menu(void);
extern void sounds_cut_all_players(void);
extern void sounds_cut_all(void);
extern void ADXT_Pause(s32, s32);
extern void sdShotStop(s32);

/* 0x14D080 */
void sound_cut(s32 arg0, s32 arg1) {
    s32 temp_a0;
    s32 temp_s0;

    temp_a0 = arg1 & 0xFF;
    if (temp_a0 < 0x11) {
        temp_s0 = temp_a0 * 0x4180;
        sdShotStop(*(s32 *)(D_00415DC4 + temp_s0));
        *(s8 *)(g_sound_players + temp_s0) = 0;
    }
}

/* 0x14D0E0 */
void sounds_cut_but_menu(void) {
    s32 temp_a0;
    s32 var_s0;
    s8 *temp_a1;

    var_s0 = 0;
    do {
        temp_a1 = g_sound_players + ((var_s0 & 0xFF) * 0x4180);
        temp_a0 = FIELD(temp_a1, s32, 0x4144) & 0xFFF;
        if ((temp_a0 != 0x125) && (temp_a0 != 0x126) && (temp_a0 != 0x13E)) {
            sdShotStop(FIELD(temp_a1, s32, 4));
            sound_player_clear(var_s0);
        }
        var_s0 = (var_s0 + 1) & 0xFF;
    } while (var_s0 < 0xD);
    D_00415D18 = 0;
}

/* 0x14D180 */
void sounds_cut_all_players(void) {
    s32 var_s0;

    var_s0 = 0;
    do {
        sdShotStop(FIELD(g_sound_players + ((var_s0 & 0xFF) * 0x4180), s32, 4));
        sound_player_clear(var_s0);
        var_s0 = (var_s0 + 1) & 0xFF;
    } while (var_s0 < 6);
    D_00415D18 = 0;
}

/* 0x14D1F0 */
void sounds_cut_all(void) {
    s32 temp_v1;
    s32 var_s1;
    s8 *var_s0;

    var_s1 = 0;
    var_s0 = g_sound_players;
    do {
        temp_v1 = FIELD(var_s0, s32, 0x4144) & 0xFFF;
        if ((temp_v1 != 0x125) && (temp_v1 != 0x126) && (temp_v1 != 0x13E)) {
            sdShotStop(FIELD(var_s0, s32, 4));
            sound_player_clear(var_s1 & 0xFF);
        }
        var_s1 += 1;
        var_s0 += 0x4180;
    } while (var_s1 < 0xE);
    D_00415D18 = 0;
    sdShotStop(D_0087EAE0);
    D_0087EAD8 = 0;
    ADXT_Pause(g_music_player, 1);
}
