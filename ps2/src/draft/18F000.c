/* 0x18F000-0x18FFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 g_reaction_table;
extern s32 g_reaction_scripts;
extern s32 g_throw_scripts;
extern s32 D_009BBBF0;
extern s32 D_009BBBF8;
extern s32 g_motions;
extern s32 D_009BCEE0[];
extern s32 D_009BCEF8;
extern s32 D_009BCF04;
extern s32 D_009BCF10;
extern s32 D_009BCF1C;
extern s8 D_00364290[];
extern s8 D_003642A0[];
extern s8 D_003642B0[];
extern u8 g_hud_load_step;

extern s32 hud_files_load_step(void);
extern s32 hud_files_load_now(void);
extern s32 textures_are_loaded(void);
extern s32 file_part(s32, s32);
extern void character_tables_clear(void);
extern void file_list_clear(void);
extern void file_slots_clear(void);
extern void texture_queue_add(void *);
extern void movie_add(s32, s32, void *, void *, void *, s32, s32);

/* 0x18F3E0 */
void character_tables_clear(void) {
    g_motions = 0;
    g_reaction_table = 0;
    g_throw_scripts = 0;
    g_reaction_scripts = 0;
    D_009BBBF8 = 0;
    D_009BBBF0 = 0;
}

/* 0x18F5F0 */
s32 hud_files_load_step(void) {
    s32 i;
    switch (g_hud_load_step) {
    case 0:
        for (i = 0; i < 4; i++) {
            D_009BCEE0[i] = file_part(5, i + 1);
        }
        g_hud_load_step = 0x20;
        break;
    case 0x20:
        D_009BCEF8 = D_009BCEE0[0];
        D_009BCF04 = D_009BCEE0[1];
        D_009BCF10 = D_009BCEE0[2];
        D_009BCF1C = D_009BCEE0[3];
        g_hud_load_step = 0x21;
    case 0x21:
        texture_queue_add(D_00364290);
        g_hud_load_step = 0x22;
        break;
    case 0x22:
        if (textures_are_loaded()) {
            file_list_clear();
            file_slots_clear();
            g_hud_load_step = 0x30;
        }
        break;
    case 0x30:
        movie_add(file_part(5, 0), 0, D_00364290, D_003642A0, D_003642B0, 2, 0);
        file_list_clear();
        g_hud_load_step = 0x40;
        break;
    case 0x40:
        return 1;
    }
    return 0;
}

/* 0x18F790 */
s32 hud_files_load_now(void) {
    s32 i;
    for (i = 0; i < 4; i++) {
        D_009BCEE0[i] = file_part(5, i + 1);
    }
    D_009BCEF8 = D_009BCEE0[0];
    D_009BCF04 = D_009BCEE0[1];
    D_009BCF10 = D_009BCEE0[2];
    D_009BCF1C = D_009BCEE0[3];
    texture_queue_add(D_00364290);
    file_list_clear();
    movie_add(file_part(5, 0), 0, D_00364290, D_003642A0, D_003642B0, 2, 0);
    file_list_clear();
    return 1;
}
