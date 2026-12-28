/* 0x305000-0x305FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern char D_00403298[];
extern int D_009BD590;
extern int D_01D11D40;
extern int g_question_answer;
extern int g_pause_cursor;
extern unsigned char g_command_play_mode;
extern unsigned char D_009E95C8;
extern unsigned char g_pause_side;
extern unsigned char g_paused;
extern unsigned char g_practice_side;
extern unsigned char g_menu_step;
extern unsigned char D_01DFBEDB;
extern unsigned char game_mode;
extern unsigned char sides_in_play;
extern unsigned short D_009BEA22;
extern unsigned short D_009BEA2E;

extern /* opens the menu of a paused game, the one that goes with the mode */ void pause_menu_open(void);
extern int pads_pressed(int, int, int);
extern void sounds_cut_but_menu(void);
extern void task_start(void (*)(void *), char *, int, int, int);
extern void pause_function_set(void (*)(void *));
extern void pause_menu_versus(void *);
extern void pause_menu_arcade(void *);
extern void pause_menu_challenge(void *);
extern void pause_menu_story(void *);
extern void command_list_open(void *);
extern void pause_shade_start(void);
extern void pause_menu_practice(void *);
extern void practice_setting_open(int);
extern void command_play_countdown_task(void *);
extern void command_edit_menu(void *);

/* 0x3054D0 */
/* opens the menu of a paused game, the one that goes with the mode */
void pause_menu_open(void) {
    if (game_mode != 8) {
        sounds_cut_but_menu();
    }
    if ((D_009BD590 == 0) && (!g_paused)) {
        g_paused = 1;
        if (game_mode == 8) {
            if (D_009E95C8) {
                g_paused = 0;
            }
            switch (g_command_play_mode) {
            case 0:
                if ((!pads_pressed(g_practice_side, 0, 8)) && D_01D11D40) {
                    g_paused = 0;
                }
                practice_setting_open(0);
                pause_function_set(pause_menu_practice);
                break;
            case 9:
                pause_function_set(command_edit_menu);
                g_menu_step = 0;
                break;
            case 1:
                sounds_cut_but_menu();
                g_pause_side = 0;
                pause_function_set(command_list_open);
                break;
            case 2:
                sounds_cut_but_menu();
                g_pause_side = 1;
                pause_function_set(command_list_open);
                break;
            case 7:
                g_pause_side = 0;
                g_question_answer = 0;
                g_paused = 0;
                task_start(command_play_countdown_task, D_00403298, 0, 0, 0);
                D_009BD590 = 1;
                break;
            case 8:
                g_pause_side = 1;
                g_question_answer = 0;
                g_paused = 0;
                task_start(command_play_countdown_task, D_00403298, 0, 0, 0);
                D_009BD590 = 1;
                break;
            default:
                practice_setting_open(0);
                pause_function_set(pause_menu_practice);
                break;
            }
        } else {
            switch (g_command_play_mode) {
            case 1:
                g_pause_side = 0;
                pause_function_set(command_list_open);
                return;
            case 2:
                g_pause_side = 1;
                pause_function_set(command_list_open);
                return;
            default:
                g_pause_side = 0;
                switch (game_mode) {
                case 14:
                    if (D_009BEA2E == 8) {
                        g_pause_side = 1;
                    }
                    pause_function_set(pause_menu_versus);
                    break;
                case 1:
                case 3:
                case 5:
                    if (pads_pressed(1, 0, 8)) {
                        g_pause_side = 1;
                    }
                    pause_function_set(pause_menu_story);
                    break;
                case 7:
                    if (D_01DFBEDB) {
                        g_paused = 0;
                        return;
                    }
                    if (pads_pressed(1, 0, 8)) {
                        g_pause_side = 1;
                    }
                    pause_function_set(pause_menu_challenge);
                    break;
                default:
                    if (pads_pressed(1, 0, 8) && (sides_in_play & 2)) {
                        g_pause_side = 1;
                    }
                    pause_function_set(pause_menu_arcade);
                    break;
                }
                break;
            }
            g_question_answer = 0;
            g_pause_cursor = 0;
            g_menu_step = 0;
            pause_shade_start();
        }
        D_009BEA22 &= ~8;
        D_009BEA2E &= ~8;
    }
}
