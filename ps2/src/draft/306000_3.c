/* 0x306000-0x306FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u16 x;
    u16 y;
    s8 t[40];
} L_305A00;

extern L_305A00 D_00403350[];
extern L_305A00 D_00403540[];
extern s32 g_round_end_wait;
extern s32 g_menu_cursor;
extern s32 D_01DDE8E0;
extern s32 g_question_answer;
extern s32 g_pause_cursor;
extern s8 D_00403598[];
extern u8 g_stage_number;
extern u8 g_pause_side;
extern u8 g_menu_step;

extern s32 team_clear(s8);
extern s32 pads_pressed(s32, s32, s32);
extern s32 menu_button_alone_of(u16, s8);
extern s8 menu_cursor_up_down_of(s8, s8, s8);
extern void select_start(s8 *);
extern void sounds_cut_all(void);
extern void sound_play(s32, s32);
extern void tasks_clear(void);
extern void pause_end(void);
extern void pause_function_set(void (*)(void));
extern void pause_menu_story(void);
extern void pause_quit_to_menu(void);
extern void command_list_open_from_pause(void);
extern void key_setting_menu_from_pause(void);
extern void menu_text_draw(s32, s32, s8 *, s8);
extern void pause_yes_no_draw_low(void);
extern void task_set(void (*)());

/* 0x306830 */
void pause_menu_story(void) {
    s16 k;
    if (g_round_end_wait > 0) {
        g_round_end_wait = 300;
    }
    if (pads_pressed(g_pause_side, 0, 8)) {
        pause_end();
        return;
    }
    for (k = 0; k < 5; k++) {
        menu_text_draw(D_00403350[k].x, D_00403350[k].y, (((s8 *)D_00403350) + (k * 0x2C)) + 4,
                      D_01DDE8E0 = g_pause_cursor != k);
        if (g_pause_cursor == k) {
            menu_text_draw(D_00403350[k].x - 0x12, D_00403350[k].y, D_00403598, 0);
        }
    }
    menu_text_draw((*(D_00403540 + g_pause_side)).x, (*(D_00403540 + g_pause_side)).y, (*(D_00403540 + g_pause_side)).t, 2);
    k = pads_pressed(g_pause_side, 0, 0);
    if (g_menu_step == 0) {
        if (!pads_pressed(g_pause_side, 1, 0x6000)) {
            g_pause_cursor = menu_cursor_up_down_of(g_pause_cursor, 5, g_pause_side + 1);
        }
        if (menu_button_alone_of(0x2000, g_pause_side + 1) && (g_pause_cursor == 0)) {
            pause_end();
            return;
        }
        if (menu_button_alone_of(0x4000, g_pause_side + 1)) {
            sound_play(0x13E, 0);
            pause_end();
            return;
        }
        if (menu_button_alone_of(0x2000, g_pause_side + 1)) {
            sound_play(0x126, 0);
            switch (g_pause_cursor) {
            case 1:
                g_question_answer = 0;
                g_menu_step = 1;
                break;
            case 2:
                pause_function_set(command_list_open_from_pause);
                break;
            case 3:
                g_menu_cursor = 0;
                g_menu_step = 0;
                pause_function_set(key_setting_menu_from_pause);
                break;
            case 4:
                g_menu_step = 1;
                g_question_answer = 0;
                break;
            }
        }
    } else {
        if (k & 0xA0) {
            sound_play(0x125, 0);
            g_question_answer = !g_question_answer;
        } else if (menu_button_alone_of(0x2000, g_pause_side + 1)) {
            if (g_question_answer == 1) {
                sound_play(0x126, 0);
                if (g_pause_cursor == 1) {
                    pause_end();
                    tasks_clear();
                    sounds_cut_all();
                    team_clear(0);
                    team_clear(1);
                    g_stage_number = 0;
                    task_set(select_start);
                } else {
                    pause_function_set(pause_quit_to_menu);
                }
            } else {
                sound_play(0x13E, 0);
                g_menu_step = 0;
            }
        } else if (menu_button_alone_of(0x4000, g_pause_side + 1)) {
            sound_play(0x13E, 0);
            g_menu_step = 0;
        }
        pause_yes_no_draw_low();
    }
}
