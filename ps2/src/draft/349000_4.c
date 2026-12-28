/* 0x349000-0x349FFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 r[0x220];
    s8 n[4];
} Q_3477D0;

extern Q_3477D0 *g_lobby_ids;
extern s32 g_network_cursor;
extern s32 g_task_shared;
extern s32 D_01DFBE88;
extern u16 g_task_wait;

extern s32 pads_pressed(s32, s32, s32);
extern s32 name_in_list_index(s32, s8 *);
extern void sound_play(s32, s32);
extern void network_message_picture_load(s32);
extern void network_draw_task_set(void (*)(void), s32);
extern void network_return_tasks_set(void (*)(void), void (*)(void));
extern void network_message_ask(void);
extern void keyboard_open(void);
extern void friends_add_ask(void);
extern void friends_add_answer(void);
extern void friends_add_error_button(void);
extern void friends_add_do(void);
extern void friends_list_return(void);
extern void task_set_next(void (*)(void));

/* 0x349D80 */
void friends_add_answer(void) {
    s32 k;
    u16 e = pads_pressed(3, 0, 0);
    if (e & 0xA0) {
        sound_play(0x125, 0);
        g_network_cursor = !g_network_cursor;
    }
    if (e & 0x2000) {
        sound_play(0x126, 0);
        if (g_network_cursor == 0) {
            switch (D_01DFBE88) {
            case 1:
                k = name_in_list_index(0, g_lobby_ids->n);
                break;
            case 2:
                k = name_in_list_index(1, g_lobby_ids->n);
                break;
            }
            if (k == -1) {
                task_set_next(friends_add_do);
                friends_add_do();
            } else {
                network_message_picture_load(0x45);
                network_draw_task_set(network_message_ask, 1);
                task_set_next(friends_add_error_button);
            }
        } else {
            network_return_tasks_set(friends_add_ask, friends_list_return);
            g_task_shared = g_task_wait;
            task_set_next(keyboard_open);
        }
    }
}
