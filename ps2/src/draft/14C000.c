/* 0x14C000-0x14CFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 on;
    s8 p[0x413F];
    s32 a;
    s32 b;
    s16 c;
    s8 q[11];
    u8 d;
    s8 r[2];
    s32 e;
    s8 s[0x24];
} V_14CA70;
typedef struct {
    u8 a;
    u8 chr;
    u8 b[30];
} M_14CCB0;
typedef struct {
    s8 p[3];
    u8 last;
    s8 q[6];
    u8 on;
    s8 r[0x141];
    M_14CCB0 m[7];
    s8 t[0x1C];
} T_14CCB0;

extern T_14CCB0 teams[];
extern V_14CA70 g_sound_players[];
extern s32 D_00415D90;
extern s32 g_music_player;
extern s8 D_0035E058;
extern s8 D_0035E0B0[];
extern s8 D_0035E350;
extern s8 D_003DCF10[];
extern s8 g_stage_loaded;
extern u8 D_0035E068;
extern u8 D_0035E380[];
extern u8 D_00415D10;
extern u8 g_sides_playing;
extern u8 D_009BDC9D[][0x248];
extern u8 g_music_arranged;
extern u8 g_music_volume;
extern u8 sides_in_play;

extern s32 side_voice_read_poll(s32, s32);
extern s32 team_voices_read_poll();
extern s32 sound_settings_apply();
extern s32 sound_players_frame();
extern s32 func_001B3FA8();
extern s32 printf(s8 *);
extern u8 music_side_for_stage(void);
extern void music_volume_set(u8);
extern void sound_main_frame(void);
extern void sound_player_clear(u8);
extern void sound_test_music_play(s64);
extern void music_play(s32);
extern void ADXT_SetOutVol(s32, s32);

/* 0x14C0C0 */
void music_volume_set(u8 arg0) {
    D_0035E058 = arg0;
    if ((g_music_arranged != 0) && (arg0 > 36)) {
        D_00415D90 = *(s32 *)(D_0035E0B0 + ((g_music_volume & 7) * 4));
    }
    ADXT_SetOutVol(g_music_player, D_00415D90);
}

/* 0x14C6E0 */
void sound_main_frame(void) {
    side_voice_read_poll(0, 0);
    team_voices_read_poll();
    sound_settings_apply();
    if ((sound_players_frame() & 0xFF) != 0xE) {
        printf(D_003DCF10);
    }
    if (D_00415D10 != 0) {
        D_00415D10 -= 1;
    }
    func_001B3FA8();
}

/* 0x14CA70 */
void sound_player_clear(u8 i) {
    g_sound_players[i].on = 0;
    g_sound_players[i].a = 0;
    g_sound_players[i].b = 0;
    g_sound_players[i].c = 0;
    g_sound_players[i].e = 0;
    g_sound_players[i].d = 0;
}

/* 0x14CAF0 */
void sound_test_music_play(s64 arg0) {
    u8 temp_a0 = arg0 & 0x3F;
    D_0035E068 = temp_a0;
    temp_a0 = temp_a0[&D_0035E350];
    music_play(temp_a0 | 0x400);
}

/* 0x14CCB0 */
u8 music_side_for_stage(void) {
    s32 i;
    s32 side = 1;
    u8 a, b, c;
    u8 *p;
    if ((sides_in_play & 3) == 3) {
        for (i = 0; i < 4; i++) {
            if (teams[i].on == 1 && g_sides_playing & 1 << i) {
                side = i;
                break;
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (teams[i].on != 1) {
                side = i;
                break;
            }
        }
    }
    p = D_009BDC9D[side];
    a = p[0];
    b = p[32];
    c = p[64];
    if (g_stage_loaded == 15 || g_stage_loaded == 16) {
        if (a == 0x12 || b == 0x12 || c == 0x12) {
            return 0x25;
        }
        if (a == 8 || b == 8 || c == 8) {
            return 0x29;
        }
    }
    return D_0035E380[p[teams[side].last * 32]];
}
