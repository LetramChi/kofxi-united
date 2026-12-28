/* 0x331000-0x331FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s16 g_unlocks_new;
extern s32 g_menu_cursor;
extern s32 jtbl_01D11D40;
extern s32 main_menu_column;
extern s8 D_009E8AE9;
extern s8 D_009E8AEA;
extern s8 g_practice_side;
extern s8 g_menu_which;
extern s8 D_01DFBF18;
extern u32 main_menu_row;
extern u8 g_credits_hidden;
extern u8 g_practice_control;
extern u8 g_practice_dummy_action;
extern u8 D_009CB242;
extern u8 g_practice_counter;
extern u8 g_practice_life;
extern u8 D_009CB245;
extern u8 g_practice_gauges;
extern u8 D_009CB247;
extern u8 g_practice_teams;
extern u8 g_practice_stage;
extern u8 D_009CB24A;
extern u8 D_009E8AE0;
extern u8 D_009E8AE1;
extern u8 D_009E8AE2;
extern u8 D_009E8AE3;
extern u8 D_009E8AE4;
extern u8 D_009E8AE5;
extern u8 D_009E8AE6;
extern u8 D_009E8AE7;
extern u8 D_009E8AE8;
extern u8 D_009E95C8;
extern u8 D_009E9740;
extern u8 g_menu_step;

extern void select_begin_mode(void);
extern void stage_free(void);
extern void game_reset_keep_screen(void);
extern void side_join(s8);
extern void card_snapshot_take(void);
extern void key_setting_snapshot_take(void);
extern void menu_pages_setup_play(void);
extern void menu_page_load(s32, s8);
extern void main_menu_mode_start(u8);
extern void option_menu(void);
extern void random_characters_available(void);
extern void gallery_menu(void);
extern void network_leave_to_menu(void);
extern void challenge_menu(void);
extern void challenge_state_clear(void);
extern void task_set(void (*)(void));

/* 0x331460 */
void main_menu_mode_start(u8 n) {
    switch (g_menu_cursor) {
    case 0:

    case 2:

    case 4:

    case 6:
        menu_pages_setup_play();
        game_reset_keep_screen();
        side_join(n);
        g_credits_hidden |= 2;
        g_unlocks_new = 0;
        stage_free();
        key_setting_snapshot_take();
        menu_page_load(0, 9);
        task_set(select_begin_mode);
        break;

    case 1:

    case 3:

    case 5:

    case 8:
        menu_pages_setup_play();
        side_join(0);
        side_join(1);
        g_credits_hidden |= 2;
        g_practice_side = n;
        D_009E8AE0 = g_practice_control;
        D_009E8AE1 = g_practice_dummy_action;
        D_009E8AE2 = D_009CB242;
        D_009E8AE3 = g_practice_counter;
        D_009E8AE4 = g_practice_life;
        D_009E8AE5 = D_009CB245;
        D_009E8AE6 = g_practice_gauges;
        D_009E8AE7 = D_009CB247;
        D_009E8AE8 = g_practice_teams;
        D_009E8AE9 = g_practice_stage;
        D_009E8AEA = D_009CB24A;
        jtbl_01D11D40 = 0;
        D_009E9740 = 0;
        D_009E95C8 = 0;
        stage_free();
        key_setting_snapshot_take();
        task_set(select_begin_mode);
        if (g_menu_cursor == 8) {
            random_characters_available();
            menu_page_load(0, 3);
        } else {
            menu_page_load(0, 9);
        }
        break;

    case 7:
        g_menu_step = 0;
        main_menu_row = 0;
        main_menu_column = 0;
        g_menu_which = 0x13;
        challenge_state_clear();
        D_01DFBF18 = 0;
        key_setting_snapshot_take();
        menu_page_load(0, 9);
        task_set(challenge_menu);
        break;

    case 11:
        g_menu_step = 0;
        main_menu_row = 0;
        main_menu_column = 0;
        g_menu_which = 1;
        card_snapshot_take();
        task_set(option_menu);
        break;

    case 10:
        g_menu_step = 0;
        main_menu_row = 0;
        main_menu_column = 0;
        g_menu_which = 14;
        task_set(gallery_menu);
        break;

    case 12:
        menu_pages_setup_play();
        g_credits_hidden |= 2;
        stage_free();
        key_setting_snapshot_take();
        task_set(network_leave_to_menu);
        break;
    }
}
