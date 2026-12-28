/* 0x320000-0x320FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 a;
    u8 chr;
    u8 c[2];
    u8 d;
    u8 e[3];
    u8 f[24];
} M_13B460;
typedef struct {
    s8 q[0x14C];
    M_13B460 m[7];
    s8 r[0x1C];
} T_13B460;

extern M_13B460 *g_loading_members[];
extern T_13B460 teams[];
extern s16 D_01DCF370;
extern s32 g_round_flags;
extern s32 D_01DC0388;
extern s32 g_loading_tasks[];
extern s8 D_003D0C60[];
extern s8 g_stage_loaded;
extern s8 g_round_files_step;
extern u8 g_hud_load_step;
extern u8 g_character_effects_step;
extern u8 D_01DC03E8[];

extern s32 round_files_load_now(void);
extern s32 file_slot_free(s32);
extern s32 njReleaseTexture(s8 *);
extern void attribute_palette_load(void);
extern void team_voices_load(void);
extern void stage_voice_load(s8);
extern void sounds_cut_all(void);
extern void stage_of_round(void);
extern void stage_load(void);
extern void stage_effects_clear(void);
extern void round_pose_reset(void);
extern void links_clear(void);
extern void character_slots_clear(void);
extern void common_data_load(void);
extern void motions_load(void);
extern void hud_files_load_now(void);
extern void file_slots_clear(void);
extern void join_forbidden_by_mode(void);
extern void heap_stat_print(void);
extern void character_size(s32);
extern void next_stage_picture_reset(void);
extern void effect_textures_free(void);
extern void round_files_reset(void);
extern void fighters_files_load_now(void *);
extern void movies_clear(void);
extern void clips_reset(void);
extern void palettes_file_load(void);

/* 0x3208A0 */
void effect_textures_free(void) {
    file_slot_free(3);
    njReleaseTexture(D_003D0C60);
}

/* 0x3208D0 */
void round_files_reset(void) {
    g_round_files_step = 0;
    g_round_flags &= ~4;
}

/* 0x320D60 */
s32 round_files_load_now(void) {
    s32 i, j, k;
    movies_clear();
    clips_reset();
    links_clear();
    round_pose_reset();
    stage_effects_clear();
    file_slots_clear();
    character_slots_clear();
    stage_of_round();
    next_stage_picture_reset();
    D_01DCF370 = 0;
    g_hud_load_step = 0;
    D_01DC03E8[0] = 0;
    g_character_effects_step = 0;
    D_01DC0388 = 1;
    sounds_cut_all();
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            k = j + i * 3;
            g_loading_tasks[k] = k;
            g_loading_members[k] = &teams[i].m[j];
            character_size(teams[i].m[j].chr);
        }
    }
    join_forbidden_by_mode();
    stage_load();
    stage_voice_load(g_stage_loaded);
    team_voices_load();
    palettes_file_load();
    hud_files_load_now();
    motions_load();
    attribute_palette_load();
    common_data_load();
    fighters_files_load_now(D_01DC03E8);
    D_01DC0388 = 0;
    heap_stat_print();
    return 1;
}
