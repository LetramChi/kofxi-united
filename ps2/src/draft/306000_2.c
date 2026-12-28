/* 0x306000-0x306FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 g_round_end_wait;
extern s32 g_question_answer;
extern s8 D_004035A8[];
extern u8 g_pause_side;

extern s32 sounds_cut_all();
extern s32 tasks_clear();
extern s32 players_reset();
extern s32 players_all_out();
extern s32 game_variables_reset();
extern s32 heap_reset();
extern s32 pause_end();
extern s32 files_forget_all();
extern s32 main_menu_start();
extern s32 menu_button_alone_of(s32, s8);
extern s32 waiting_game_quit();
extern u16 pads_pressed(s32, s32, s32);
extern void sound_play(s32, s32);
extern void menu_quad_add(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void pause_function_set(void (*)(void));
extern void pause_retry_ask(void);
extern void pause_quit_network(void);
extern void pause_quit_challenge(void);
extern void menu_text_draw_centered(s32, s32, s8 *, s32);
extern void menu_yes_no_draw_column(s32, s32, s32);
extern void challenge_retry_all(void);

/* 0x3066E0 */
void pause_retry_ask(void) {
    if (g_round_end_wait > 0) {
        g_round_end_wait = 300;
    }
    if ((s16)pads_pressed(g_pause_side, 0, 0) & 0xA0) {
        sound_play(0x125, 0);
        g_question_answer = !g_question_answer;
    } else if (menu_button_alone_of(0x2000, g_pause_side + 1)) {
        sound_play(0x126, 0);
        if (g_question_answer == 1) {
            pause_function_set(challenge_retry_all);
        } else {
            pause_function_set(pause_quit_challenge);
        }
    }
    menu_quad_add(-0x60, -0x60, -2, 0x300, 0x240, 0, 0, 0x20, 0x20, 0xFF, 0, 1);
    menu_text_draw_centered(0x140, 0xA4, D_004035A8, 0);
    menu_yes_no_draw_column(0x140, 0xC8, g_question_answer);
}

/* 0x306E50 */
void pause_quit_network(void) {
    tasks_clear();
    sounds_cut_all();
    game_variables_reset();
    heap_reset();
    files_forget_all();
    main_menu_start();
    players_all_out();
    players_reset();
    pause_end();
    waiting_game_quit();
}
