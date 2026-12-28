/* 0x345000-0x345FFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 g_network_interface;
extern s32 g_network_cursor;
extern void (*g_task_shared)(void);
extern void (*D_01DFBE84)(void);

extern s32 pads_pressed(s32, s32, s32);
extern s32 network_interface_state(void);
extern s32 sceMcGetInfo(s32, s32, s32 *, s32 *, s32 *);
extern s32 sceMcSync(s32, s32, s32 *);
extern void sound_play(s32, s32);
extern void task_set_with_next(void (*)(void), void (*)(void));
extern void network_message_picture_load(s32);
extern void network_draw_task_set(void (*)(void), s32);
extern void func_00221660(s32);
extern void network_message_ask(void);
extern void network_button_then_next(void);
extern void network_settings_question_start(void);
extern void network_format_answer(void);
extern void network_state_wait_change(s32 (*)(void), s32, s32, s32);
extern void network_connect_up_poll(void);
extern void network_socket_1_open(void);
extern void network_failure(s32);
extern void task_set_next(void (*)(void));

/* 0x345850 */
void network_format_answer(void) {
    s32 type, fmt, res;
    u16 e;
    sceMcGetInfo(0, 0, &type, 0, &fmt);
    sceMcSync(0, 0, &res);
    if (!(type == 2 && res != -1)) {
        network_message_picture_load(0x39);
        network_draw_task_set(network_message_ask, 1);
        task_set_with_next(network_button_then_next, network_settings_question_start);
        return;
    }
    e = pads_pressed(3, 0, 0);
    if (e & 0xA0) {
        g_network_cursor = !g_network_cursor;
    }
    if (e & 0x2000) {
        if (g_network_cursor == 0) {
            sound_play(0x126, 0);
            task_set_next(g_task_shared);
        } else {
            sound_play(0x13E, 0);
            task_set_next(D_01DFBE84);
        }
    }
}

/* 0x345F70 */
void network_connect_up_poll(void) {
    s32 r = network_interface_state();
    switch (r) {
    case 1:
    case 6:
    case 7:
        network_failure(0);
        break;
    case 2:
        func_00221660(g_network_interface);
        network_state_wait_change(network_interface_state, r, 3600, 0);
        break;
    case 3:
        network_state_wait_change(network_interface_state, r, 3600, 0);
        break;
    case 4:
        task_set_next(network_socket_1_open);
        break;
    case -1:
        network_failure(0);
        break;
    }
}
