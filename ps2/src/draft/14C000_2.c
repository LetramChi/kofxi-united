/* 0x14C000-0x14CFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern int D_0035E080[];
extern int D_0035E0B0[];
extern int D_00415D90;
extern int g_music_player;
extern s8 g_sound_players[];
extern unsigned char D_0035E058;
extern unsigned char D_00415D88;
extern unsigned char D_00415D98;
extern unsigned char g_options_sound;
extern unsigned char g_music_arranged;
extern unsigned char g_music_volume;

extern /* the sound's settings: stereo or not, and the music's volume */ void sound_settings_apply(void);
extern s32 sound_player_if_free(u32);
extern void ADXT_SetOutVol(int, long);
extern void func_001BBB70(int);

/* 0x14C130 */
/* the sound's settings: stereo or not, and the music's volume */
void sound_settings_apply(void) {
    int k;
    if (g_options_sound != D_00415D98) {
        if (!g_options_sound) {
            func_001BBB70(0);
        } else {
            func_001BBB70(1);
        }
        D_00415D98 = g_options_sound;
    }
    if (g_music_arranged) {
        if (D_0035E058 < 37) {
            k = g_music_volume & 7;
            D_00415D90 = D_0035E080[k];
        } else {
            k = g_music_volume & 7;
            D_00415D90 = D_0035E0B0[k];
        }
    } else {
        k = g_music_volume & 7;
        D_00415D90 = D_0035E0B0[k];
    }
    if (D_00415D88 != k) {
        D_00415D88 = k;
        if (g_music_arranged) {
            if (D_0035E058 < 37) {
                D_00415D90 = *(D_00415D88 + D_0035E080);
            } else {
                D_00415D90 = *(D_00415D88 + D_0035E0B0);
            }
        } else {
            D_00415D90 = *(D_0035E0B0 + D_00415D88);
        }
        ADXT_SetOutVol(g_music_player, D_00415D90);
    }
}

/* 0x14CEF0 */
s32 sound_player_if_free(u32 arg0) {
    if ((*((u8 *)(g_sound_players + ((arg0 & 0xFF) * 0x4180)))) == 0) {
        arg0 = arg0;
        return arg0;
    }
    return 0xFF;
}
