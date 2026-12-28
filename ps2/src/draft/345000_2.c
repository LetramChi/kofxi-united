/* 0x345000-0x345FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s16 g_task_count;
extern s32 D_003D4040;
extern s32 g_network_interface;
extern s32 D_003D41CC;
extern s32 D_003D41D0;
extern s32 g_network_cursor;
extern s8 D_00405110[];
extern s8 D_01DDEB00[];
extern u16 *D_003D4050;
extern u16 *D_003D4058;

extern s32 task_set_with_next(s8 *, s8 *);
extern s32 network_message_picture_load(s32);
extern s32 network_draw_task_set(s8 *, s32);
extern s32 network_interface_state(void);
extern s32 memcpy(s8 *, s32, s32);
extern s32 strcmp(s32, s8 *);
extern s32 task_set_next(s8 *);
extern void network_modules_unload(void);
extern void func_002215D8(s32, void *, s32, s32);
extern void func_00221AF0(s32, s32);
extern void func_00224AE8(s32, s32);
extern void network_background_draw();
extern void network_message_ask();
extern void network_button_then_next();
extern void network_settings_question_start();
extern void network_settings_pick_open();
extern void network_settings_pick_check(void);
extern void network_card_error_show();
extern void network_format_refused(void);
extern void network_state_wait_change(s32 (*)(void), s32, s32, s32);
extern void network_state_wait_of(s32 (*)(void), s32, s16, s16, u64);
extern void network_connect_message(void);
extern void network_connect_poll(void);
extern void network_connect_up_poll(void);
extern void network_failure(s32);

/* 0x345570 */
void network_settings_pick_check(void) {
    if (*D_003D4050 == 0xFFFF) {
        g_task_count = 0x28;
        task_set_with_next((s8 *)network_card_error_show, (s8 *)network_settings_pick_open);
        return;
    }
    if (*D_003D4058 == 0xFFFF) {
        g_task_count = 0x29;
        task_set_with_next((s8 *)network_card_error_show, (s8 *)network_settings_pick_open);
        return;
    }
    if (strcmp(D_003D4040 + (g_network_cursor * 0x1340) + 0xF00, D_00405110) != 0) {
        g_task_count = 0x2A;
        task_set_with_next((s8 *)network_card_error_show, (s8 *)network_settings_pick_open);
        return;
    }
    memcpy(D_01DDEB00, D_003D4040 + (g_network_cursor * 0x1340), 0x1340);
    task_set_next((s8 *)network_connect_message);
}

/* 0x345AE0 */
void network_format_refused(void) {
    network_message_picture_load(0x31);
    network_draw_task_set((s8 *)network_message_ask, 1);
    task_set_with_next((s8 *)network_button_then_next, (s8 *)network_settings_question_start);
}

/* 0x345E00 */
void network_connect_message(void) {
    network_message_picture_load(0x12);
    network_draw_task_set((s8 *)network_background_draw, 0);
    network_draw_task_set((s8 *)network_message_ask, 1);
    task_set_next((s8 *)network_connect_poll);
}

/* 0x345E50 */
void network_connect_poll(void) {
    s32 r = network_interface_state();
    switch (r) {
    case 0:
    case 8:
    case 7:
        network_modules_unload();
        func_00221AF0(g_network_interface, 3600);
        func_00224AE8(g_network_interface, 0);
        network_state_wait_change(network_interface_state, r, 3600, 0);
        break;
    case 1:
    case 6:
        func_002215D8(g_network_interface, D_01DDEB00, D_003D41D0, D_003D41CC);
        network_state_wait_of(network_interface_state, r, 3600, 0, (u32)network_connect_up_poll);
        break;
    case -1:
        network_failure(0);
        break;
    }
}
