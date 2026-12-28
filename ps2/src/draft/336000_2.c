/* 0x336000-0x336FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[0x214];
    s32 v214;
    s8 b[0x27C];
    s32 v494;
} O_336FE0;

extern s16 save_unlock_mask;
extern s32 D_009BD590;
extern s32 g_frame_count;
extern s32 g_round_flags;
extern s32 D_01DDE8D8;
extern s32 main_menu_column;
extern s32 main_menu_row;
extern s8 D_004049E8[];
extern s8 D_009BEC40[];
extern s8 D_009CB290[];
extern s8 g_menu_step;
extern s8 save_challenges[];
extern s8 save_gallery[];
extern u8 g_practice_control;
extern u8 g_practice_dummy_action;
extern u8 D_009CB242;
extern u8 g_practice_life;
extern u8 g_paused;
extern u8 game_mode;

extern s32 cpu_change_possible(O_336FE0 *, s32);
extern s32 disc_file_read(s8 *, s32);
extern s32 game_setting_defaults();
extern s32 display_setting_defaults();
extern s32 sound_setting_defaults();
extern s32 practice_setting_defaults();
extern s32 practice_dummy_frame(O_336FE0 *);
extern s32 memcpy(s8 *, s32, s32);
extern s32 memset(s8 *, s32, s32);
extern s32 syFree(s32);
extern s32 syMalloc(s32);
extern u8 change_when_hit_allowed(O_336FE0 *, s32);
extern void cpu_guard_always(O_336FE0 *);
extern void cpu_step_normal(s32, O_336FE0 *);
extern void colorset_start(s32);
extern void colorset_open_from_menu(s32);
extern void settings_defaults(void);
extern void practice_dummy_move(O_336FE0 *);

/* 0x336500 */
void colorset_open_from_menu(s32 arg0) {
    g_menu_step = 0;
    main_menu_row = 0;
    main_menu_column = 0;
    colorset_start(arg0);
}

/* 0x336D50 */
void settings_defaults(void) {
    s32 temp_v0;

    game_setting_defaults();
    display_setting_defaults();
    sound_setting_defaults();
    practice_setting_defaults();
    memset(save_gallery, 0, 0x4A);
    memset(D_009BEC40, 0, 6);
    memset(save_challenges, 0, 0x2A);
    save_unlock_mask = 0;
    temp_v0 = syMalloc(0x20000);
    disc_file_read(D_004049E8, temp_v0);
    memcpy(D_009CB290, temp_v0, 0x1CC24);
    syFree(temp_v0);
}

/* 0x336FE0 */
s32 practice_dummy_frame(O_336FE0 *o) {
    if (game_mode != 8) {
        return 1;
    }
    if (g_paused || D_009BD590) {
        return 0;
    }
    if (g_practice_control == 0) {
        if (g_practice_dummy_action == 11) {
            return 1;
        }
    } else {
        return 1;
    }
    practice_dummy_move(o);
    if (D_009CB242 == 7) {
        return 1;
    }
    switch (g_practice_life) {
    case 1:
        switch (g_practice_dummy_action) {
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            break;
        default:
            if (g_round_flags & 4) {
                cpu_guard_always(o);
            }
            break;
        }
        break;
    case 3:
        cpu_guard_always(o);
        break;
    case 5:
    case 6:
        if (!(o->v494 & 0x400)) {
            cpu_guard_always(o);
        }
        break;
    case 2:
        if (D_01DDE8D8 > 0) {
            D_01DDE8D8--;
            cpu_guard_always(o);
        }
        break;
    case 7:
        if (o->v494 & 1) {
            if (g_frame_count & 1) {
                if (change_when_hit_allowed(o, 0) != 0xFF && cpu_change_possible(o, 0)) {
                    o->v214 = 1;
                    cpu_step_normal(9, o);
                }
            } else {
                if (change_when_hit_allowed(o, 1) != 0xFF && cpu_change_possible(o, 1)) {
                    o->v214 = 1;
                    cpu_step_normal(10, o);
                }
            }
        }
        break;
    case 0:
    case 4:
        break;
    }
    return 0;
}
