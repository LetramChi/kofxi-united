/* The memory card code before the network modes (0x300E50-): questions and a check of the card. Working names. */

#include "game/mcard.h"

extern int D_009E97B0;
extern unsigned char g_paused;
extern int g_network_draw_tasks[3];
extern void main_menu_start_at_network(void);
extern void network_background_draw(void);
extern void network_mode_start(void);
extern void tasks_clear(void);
extern void task_end(int);
extern void njSetBackColor(int, int, int);
extern void network_draw_task_set(TaskFn, int);

void network_draw_tasks_end(void);
void network_settings_save_card_check(void);

/* 0x300E50: message 0x1F until a button, or with D_009E97B0 message 0x17 asked; then 0x32FBA0 */
void network_leave_message(void) {
    screen_memory_layout(2);
    if (D_009E97B0 == 0) {
        card_wait_any_button(0x1F, TASK(main_menu_start_at_network));
    } else {
        card_ask_yes_first(0x17, 0, TASK(main_menu_start_at_network));
    }
}

/* 0x300EB0 */
void network_settings_load_ask(void) {
    network_draw_tasks_end();
    g_paused = 0;
    tasks_clear();
    g_network_draw_tasks[0] = 0;
    g_network_draw_tasks[1] = 0;
    g_network_draw_tasks[2] = 0;
    njSetBackColor(0, 0, 0);
    screen_memory_layout(2);
    network_draw_task_set(network_background_draw, 0);
    card_ask_pad1(0x19, 0, TASK(network_mode_start));
}

/* 0x300F30: frees what the three entries of g_network_draw_tasks hold */
void network_draw_tasks_end(void) {
    int i;

    for (i = 0; i < 3; i++) {
        if (g_network_draw_tasks[i]) {
            task_end(g_network_draw_tasks[i]);
            g_network_draw_tasks[i] = 0;
        }
    }
}

/* 0x300F90: the card screen and a check of the card in slot 1; a card changed asks (0x25) */
void network_settings_save_card_check(void) {
    int type;
    int format;
    int result;
    int tries = 0;

    screen_memory_layout(2);
    g_soft_reset_off = 1;
    for (;;) {
        sceMcGetInfo(0, 0, &type, 0, &format);
        sceMcSync(0, 0, &result);
        if (type != 2) {
            D_01CB0C20 = 1;
            card_wait_button(0x10, TASK(card_screen_end_to_settings_pick));
            return;
        }
        switch (result) {
        case -1:
            if (D_01CB0C20) {
                card_ask(0x25, TASK(network_settings_save_card_check), TASK(card_screen_end_to_network));
                return;
            }
            D_01CB0C20 = 1;
        case 0:
            if (format == 0) {
                if (++tries < 5) {
                    continue;
                }
                task_set_next(card_screen_end);
                return;
            }
            task_set_next(card_screen_end);
            return;
        case -2:
            if (D_01CB0C20) {
                card_ask(0x25, TASK(card_screen_end), TASK(card_screen_end_to_network));
            } else {
                D_01CB0C20 = 1;
                continue;
            }
            return;
        default:
            task_set_next(card_screen_end);
            return;
        }
    }
}
