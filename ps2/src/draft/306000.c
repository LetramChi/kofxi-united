/* 0x306000-0x306FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u16 x;
    u16 y;
    s8 t[40];
} L_305A00;

extern L_305A00 D_00403430[];
extern f32 D_01DFBF28;
extern s32 g_round_end_wait;
extern s32 g_menu_cursor;
extern s32 D_01DDE8E0;
extern s32 g_question_answer;
extern s32 g_pause_cursor;
extern s32 main_menu_column;
extern s32 main_menu_row;
extern s8 D_00403598[];
extern s8 D_004035A0[];
extern s8 g_challenge;
extern s8 main_menu_modes[][6];
extern u16 g_unlocks_new;
extern u8 g_name_entry_wanted;
extern u8 D_009BDA59;
extern u8 g_credits_hidden;
extern u8 g_pause_side;
extern u8 g_menu_flags;
extern u8 g_menu_step;
extern u8 game_mode;

extern s32 pads_pressed(s32, s32, s32);
extern s32 key_setting_changed(void);
extern s32 menu_button_alone_of(s32, s8);
extern s8 menu_cursor_up_down_of(s8, s32, s8);
extern void *task_start(void (*)(void), void *, s32, s32, s32);
extern void sounds_cut_all(void);
extern void sound_play(s32, s32);
extern void tasks_clear(void);
extern void task_set_with_next(void (*)(void), void (*)(void));
extern void players_reset(void);
extern void scene_number_set(s32);
extern void players_all_out(void);
extern void player_state0(s32);
extern void game_variables_reset(void);
extern void heap_reset(void);
extern void autosave_start(void);
extern void menu_page_load(s32, s32);
extern void menu_pages_forget(void);
extern void pause_end(void);
extern void pause_function_set(void (*)(void));
extern void pause_menu_challenge(void);
extern void pause_quit_to_menu(void);
extern void pause_quit_challenge(void);
extern void main_menu_cursor_to_mode(void);
extern void command_list_open_from_pause(void);
extern void files_forget_all(void);
extern void main_menu_start_keep_cursor(void);
extern void key_setting_menu_from_pause(void);
extern void menu_text_draw(s32, s32, s8 *, s32);
extern void menu_yes_no_draw(s32, s32, s32);
extern void pause_yes_no_draw_high(void);
extern void sides_buttons_and_streaks_clear(void);
extern void challenge_text_pause_task(void);
extern void challenge_menu_back(void);
extern void challenge_retry(void);
extern void unlock_pictures_show(void);
extern void njSetBackColor(s32, s32, s32);
extern void task_set(void (*)(void));

/* 0x3061F0 */
void pause_menu_challenge(void) {
    s16 k;
    s16 i;
    if (g_round_end_wait > 0) {
        g_round_end_wait = 300;
    }
    if (pads_pressed(g_pause_side, 0, 8)) {
        menu_page_load(0, 9);
        pause_end();
        return;
    }
    k = pads_pressed(g_pause_side, 0, 0);
    if (g_menu_step == 0) {
        if (pads_pressed(g_pause_side, 1, 0x6000) == 0) {
            g_pause_cursor = menu_cursor_up_down_of(g_pause_cursor, 6, g_pause_side + 1);
        }
        if (menu_button_alone_of(0x2000, g_pause_side + 1) && g_pause_cursor == 0) {
            pause_end();
        } else if (menu_button_alone_of(0x4000, g_pause_side + 1)) {
            sound_play(0x13E, 0);
            pause_end();
        } else if (menu_button_alone_of(0x2000, g_pause_side + 1)) {
            sound_play(0x126, 0);
            switch (g_pause_cursor) {
            case 1:
                pause_function_set(command_list_open_from_pause);
                break;
            case 2:
                g_menu_cursor = 0;
                g_menu_step = 0;
                pause_function_set(key_setting_menu_from_pause);
                break;
            case 3:
                menu_pages_forget();
                menu_page_load(g_challenge, 11);
                task_start(challenge_text_pause_task, D_004035A0, 0, 0, 0);
                g_menu_flags = 0;
                D_01DFBF28 = 0.95f;
                g_menu_step = 1;
                return;
            case 4:
            case 5:
                g_menu_step = 2;
                g_question_answer = 0;
                break;
            }
        }
    } else if (g_menu_step == 1) {
        if ((g_menu_flags & 2) && (menu_button_alone_of(0x2000, g_pause_side + 1) || menu_button_alone_of(0x4000, g_pause_side + 1))) {
            menu_pages_forget();
            menu_page_load(0, 9);
            g_menu_step = 0;
        }
        return;
    } else {
        if (k & 0xA0) {
            sound_play(0x125, 0);
            g_question_answer = !g_question_answer;
        } else if (menu_button_alone_of(0x2000, g_pause_side + 1)) {
            if (g_question_answer == 1) {
                if (g_pause_cursor == 4) {
                    sound_play(0x126, 0);
                    pause_function_set(challenge_retry);
                } else {
                    sound_play(0x126, 0);
                    pause_function_set(pause_quit_challenge);
                }
            } else {
                sound_play(0x13E, 0);
                g_menu_step = 0;
            }
        } else if (menu_button_alone_of(0x4000, g_pause_side + 1)) {
            sound_play(0x13E, 0);
            g_menu_step = 0;
        }
        menu_yes_no_draw(0xF8, 0x110, g_question_answer);
    }
    for (i = 0; i < 6; i++) {
        D_01DDE8E0 = g_pause_cursor != i;
        menu_text_draw(D_00403430[i].x, D_00403430[i].y, ((L_305A00 *)(s32)D_00403430)[i].t, D_01DDE8E0);
        if (g_pause_cursor == i) {
            menu_text_draw(D_00403430[i].x - 18, D_00403430[i].y, D_00403598, 0);
        }
    }
}

/* 0x306D50 */
void pause_quit_to_menu(void) {
    tasks_clear();
    sounds_cut_all();
    heap_reset();
    files_forget_all();
    players_all_out();
    players_reset();
    sides_buttons_and_streaks_clear();
    g_credits_hidden |= 2;
    g_name_entry_wanted = 0;
    D_009BDA59 = 0;
    heap_reset();
    files_forget_all();
    player_state0(0);
    player_state0(1);
    pause_end();
    pause_yes_no_draw_high();
    players_all_out();
    scene_number_set(0x202);
    main_menu_cursor_to_mode();
    game_variables_reset();
    njSetBackColor(0, 0, 0);
    if (key_setting_changed()) {
        task_set_with_next(autosave_start, main_menu_start_keep_cursor);
    } else {
        main_menu_start_keep_cursor();
    }
}

/* 0x306EC0 */
void pause_quit_challenge(void) {
    tasks_clear();
    sounds_cut_all();
    heap_reset();
    files_forget_all();
    players_all_out();
    players_reset();
    sides_buttons_and_streaks_clear();
    g_credits_hidden |= 2;
    g_name_entry_wanted = 0;
    D_009BDA59 = 0;
    heap_reset();
    files_forget_all();
    player_state0(0);
    player_state0(1);
    scene_number_set(0x202);
    main_menu_cursor_to_mode();
    game_variables_reset();
    njSetBackColor(0, 0, 0);
    game_mode = 7;
    if (g_unlocks_new) {
        task_set(unlock_pictures_show);
        return;
    }
    if (key_setting_changed()) {
        task_set_with_next(autosave_start, challenge_menu_back);
    } else {
        task_set(challenge_menu_back);
    }
}

/* 0x306FE0 */
void main_menu_cursor_to_mode(void) {
    s32 i, j;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 6; j++) {
            if (game_mode == main_menu_modes[i][j]) {
                main_menu_row = j;
                main_menu_column = i;
                return;
            }
        }
    }
}
