/* 0x352000-0x352FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 st;
    s8 p1[0x2B];
    u8 c2C;
    u8 c2D[3];
    u8 c30;
    s8 p31[9];
    s16 h3A;
    s16 h3C;
    s16 h3E;
    s16 h40;
    s16 h42;
    s8 p44;
    u8 c45;
    u8 c46;
    s8 p47;
    u8 c48;
    s8 p49[7];
    void (*fn)(void);
    s8 p54[4];
    f32 z;
} G0_352240;

extern G0_352240 g_challenge;
extern s32 g_round_flags;
extern s32 g_menu_items_in;
extern s32 g_menu_frames;
extern s32 g_curtain_height;
extern s32 main_menu_column;
extern s32 main_menu_row;
extern s32 g_menu_cursor;
extern s8 D_003D9784[];
extern s8 D_003D9790[];
extern s8 D_003D9810[][2];
extern s8 D_003D9811[][2];
extern s8 D_00405580[];
extern u8 D_0092F35A;
extern u8 g_game_settings;
extern u8 D_0092F35C;
extern u8 g_player_side;
extern u8 game_mode;
extern u8 g_menu_flags;
extern u8 g_menu_step;
extern u8 g_menu_which;
extern u8 g_random_taken[];
extern void (*D_003D9870[])(void);

extern s32 menu_part_draw_depth(s8 *, s32, s32, s32);
extern s32 menu_cursor_up_down(s8, s32);
extern s32 menu_cursor_left_right(s8, s32);
extern u16 pads_pressed(s32, s32, u16);
extern u8 random_character_take(void);
extern void *task_start(void *, s8 *, s32, s32, s32);
extern void sound_play(s32, s32);
extern void menu_page_load(s32, s32);
extern void scene3d_moving_show(void);
extern void menu_screen_begin(void);
extern void menu_curtain_task(void);
extern void menu_item_slide_in(void *, s32, s8, s32, s32, s32);
extern void menu_item_slide_in_last(void *, s32, s8, s32, s32, s32);
extern void main_menu_mode_start(u8);
extern void challenge_menu_state_clear(void);
extern void challenge_menu(void);
extern void challenge_menu_list_task(void);
extern void challenge_menu_cursor_task(void);
extern void challenge_title_draw(s32, s32);
extern void challenge_text_open_task(void);
extern void challenge_state_clear(void);
extern void task_main_menu(void);
extern void task_set(void *);

/* 0x352240 */
void challenge_menu(void) {
    s16 k;
    s16 old;
    s16 i;
    s32 n;
    s8 st;
    switch (g_menu_step) {
    case 0:
        menu_screen_begin();
        n = g_challenge.st;
        g_menu_cursor = n;
        main_menu_row = n % 10;
        main_menu_column = n / 10;
        g_menu_step++;
        g_challenge.c48 = 0;
        break;
    case 1:
        if (((g_menu_frames & 3) == 0) && (g_menu_items_in < 6)) {
            switch (g_menu_items_in) {
            case 0:
            case 2:
                menu_item_slide_in(challenge_menu_list_task, 0, g_menu_items_in, -0x280, (g_menu_items_in * 64) + 0x80, 0x50);
                g_menu_items_in++;
                break;
            case 1:
                menu_item_slide_in(challenge_menu_list_task, 1, g_menu_items_in, 0x280, (g_menu_items_in * 64) + 0x80, 0x60);
                g_menu_items_in++;
                break;
            case 3:
                menu_item_slide_in_last(challenge_menu_list_task, 1, g_menu_items_in, 0x280, (g_menu_items_in * 64) + 0x80, 0x60);
                g_menu_items_in++;
                break;
            case 4:
                menu_item_slide_in(challenge_menu_list_task, 0, 4, -0x120, 0x190, 0x60);
                g_menu_items_in++;
            case 5:
                menu_item_slide_in(challenge_menu_list_task, 1, 5, 0x280, 0x190, 0x1E0);
                g_menu_items_in++;
                break;
            }
        }
        g_menu_frames++;
        if ((g_menu_flags & 1) && (g_menu_flags & 2)) {
            g_menu_step++;
            challenge_menu_state_clear();
            task_start(challenge_menu_cursor_task, D_00405580, 0, 0, 0);
        }
        break;
    case 2:
        k = pads_pressed(2, 0, 0);
        old = main_menu_row;
        if (main_menu_column < 4) {
            main_menu_row = (s8)menu_cursor_left_right(main_menu_row, 10);
        }
        if (old == main_menu_row) {
            main_menu_column = (s8)menu_cursor_up_down(main_menu_column, 5);
        }
        g_menu_cursor = main_menu_row + (main_menu_column * 10);
        if (((k & 0x2000) && (g_menu_cursor >= 40)) || (k & 0x4000)) {
            if (k & 0x2000) {
                sound_play(0x126, 0);
            } else {
                sound_play(0x13E, 0);
            }
            g_menu_step = 9;
            g_menu_flags = 0;
        } else if (k & 0x2000) {
            sound_play(0x126, 0);
            menu_page_load(g_menu_cursor, 10);
            task_start(challenge_text_open_task, D_00405580, 0, 0, 0);
            g_challenge.z = 0.95f;
            g_menu_step = 3;
        }
        break;
    case 3:
        k = pads_pressed(2, 0, 0);
        if (k & 0x2000) {
            sound_play(0x126, 0);
            g_player_side = !pads_pressed(0, 0, 0x2000);
            task_start(menu_curtain_task, D_00405580, 0, 0, 0);
            g_curtain_height = 0;
            g_menu_flags = 0;
            g_menu_step = 4;
        } else if (k & 0x4000) {
            sound_play(0x13E, 0);
            g_menu_step = 2;
        } else if (k & 0x200) {
            sound_play(0x126, 0);
            g_menu_step = 5;
            if ((++g_menu_cursor) >= 40) {
                g_menu_cursor = 0;
            }
        } else if (k & 0x100) {
            sound_play(0x126, 0);
            g_menu_step = 5;
            if ((--g_menu_cursor) < 0) {
                g_menu_cursor = 39;
            }
        }
        break;
    case 4:
        if (g_menu_flags & 8) {
            challenge_state_clear();
            st = (g_challenge.st = g_menu_cursor);
            g_game_settings = 1;
            D_0092F35C = 0;
            g_challenge.h3A = 0x63;
            g_challenge.c45 = 5;
            g_challenge.c46 = 5;
            g_menu_cursor = 2;
            D_0092F35A = D_003D9811[st][0];
            g_challenge.c2C = D_003D9810[st][0];
            if (g_challenge.c2C == 0xFD) {
                for (i = 0; i < 0x30; i++) {
                    if ((i >= 0x21) && (i < 0x26)) {
                        g_random_taken[i] = 0;
                    } else {
                        g_random_taken[i] = 0xFF;
                    }
                }
                for (i = 0; i < 3; i++) {
                    g_challenge.c2D[i] = random_character_take();
                }
                g_challenge.c2C = 0;
            }
            if (g_challenge.c2C == 0xFC) {
                g_challenge.c2D[0] = 0;
                g_challenge.c2D[1] = 4;
                g_challenge.c2D[2] = 2;
                g_challenge.c2C = 0;
            }
            if (g_challenge.c2C == 0xF1) {
                g_challenge.c2D[0] = 0x1E;
                g_challenge.c2D[1] = 0x1F;
                g_challenge.c2D[2] = 0x20;
                g_challenge.c2C = 0;
            }
            g_menu_cursor = 0;
            g_challenge.c30 = 3;
            if (D_0092F35A == 1) {
                g_menu_cursor = 2;
                g_challenge.c30 = 1;
            }
            g_challenge.h3C = 0x70;
            g_challenge.h3E = 0x70;
            g_challenge.h40 = 0x70;
            g_challenge.h42 = 0x70;
            g_round_flags = 0;
            g_challenge.fn = D_003D9870[g_challenge.st];
            g_challenge.fn();
            main_menu_mode_start(g_player_side);
            challenge_menu_state_clear();
            g_menu_step = 10;
        }
        break;
    case 5:
        main_menu_row = g_menu_cursor % 10;
        main_menu_column = g_menu_cursor / 10;
        menu_page_load(g_menu_cursor, 10);
        task_start(challenge_text_open_task, D_00405580, 0, 0, 0);
        g_challenge.z = 0.95f;
        g_menu_step = 3;
        break;
    case 9:
        if ((++g_menu_frames) > 30) {
            task_set(task_main_menu);
            g_menu_which = 0;
            g_menu_step = 9;
            main_menu_row = 4;
            main_menu_column = 0;
            game_mode = 0;
            scene3d_moving_show();
            task_set(task_main_menu);
        }
        break;
    }
}

/* 0x352EE0 */
void challenge_title_draw(s32 arg0, s32 arg1) {
    menu_part_draw_depth(D_003D9784, arg0, arg1, -0x57B9);
    menu_part_draw_depth(D_003D9790, arg0 + 0x100, arg1, -0x57B9);
}
