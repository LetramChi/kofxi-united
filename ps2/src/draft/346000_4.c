/* 0x346000-0x346FFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 g_fade_level;
extern s32 g_network_state;
extern s32 D_01DFBDC8;
extern s32 g_task_count;
extern s32 g_network_draw_tasks;
extern s32 D_01DFBEB4;
extern s32 D_01DFBEB8;
extern s8 *g_network_interface;
extern s8 D_004051A0[];
extern u32 D_009E9590;
extern u32 D_009E9598;
extern u8 D_003D4420[];
extern u8 g_paused;
extern u8 D_01DDFF88[];
extern u8 D_01DE00E0[];
extern u8 D_01DE1158[];
extern u8 D_01DE21D0[];
extern u8 D_01DE3248[];
extern void *g_network_socket;
extern void *g_lobby_socket;
extern void *g_lobby_server;

extern s32 scePrintf(s8 *, ...);
extern s32 network_modules_unload();
extern s32 lobby_socket_state(void *);
extern s32 func_00224050(void *);
extern s32 network_cable_connected(void);
extern s32 task_set_next(s8 *);
extern u32 func_00221A58();
extern void music_stop(void);
extern void sounds_cut_all(void);
extern void game_reset(void);
extern void tasks_clear(void);
extern void task_set_with_next(void (*)(void), void (*)(void));
extern void screen_memory_layout(s32);
extern void network_menu_files_load(void);
extern void network_draw_task_set(void (*)(void), s32);
extern void func_0021EDA0(void);
extern void func_002ECCB0(void);
extern void network_draw_tasks_end(void);
extern void network_cable_check_reset(void);
extern void network_background_draw(void);
extern void network_top_menu_open_slide();
extern void network_failure_message(void);
extern void network_interface_down_wait(void);
extern void network_down_to_top_menu(void);
extern void network_lost_message(void);
extern void network_server_closed_message(void);
extern void network_failure_next(void);
extern void network_failure(s32);
extern void network_failure_hook_none(void);
extern void lobby_disconnect_poll(void);
extern void njSetBackColor(s32, s32, s32);

/* 0x346420 */
void network_interface_down_wait(void) {
    u32 temp_v0;

    temp_v0 = func_00221A58(g_network_interface);
    if ((8 == (s32)temp_v0) || (temp_v0 == 7)) {
        network_down_to_top_menu();
    }
}

/* 0x346460 */
void network_down_to_top_menu(void) {
    network_modules_unload();
    task_set_next((s8 *)network_top_menu_open_slide);
}

/* 0x346C60 */
void network_failure(s32 a) {
    g_network_state = 1;
    game_reset();
    D_01DFBDC8 = 0;
    network_draw_tasks_end();
    g_paused = 0;
    tasks_clear();
    g_network_draw_tasks = 0;
    D_01DFBEB4 = 0;
    D_01DFBEB8 = 0;
    njSetBackColor(0, 0, 0);
    network_failure_hook_none();
    sounds_cut_all();
    music_stop();
    screen_memory_layout(0);
    network_cable_check_reset();
    network_menu_files_load();
    g_fade_level = 0;
    network_draw_task_set(network_background_draw, 0);
    scePrintf(D_004051A0, a);
    if (a == 0) {
        func_00224050(D_01DE00E0);
        func_00224050(D_01DE1158);
        func_00224050(D_01DE21D0);
        func_00224050(D_01DE3248);
        g_task_count = 0;
        task_set_with_next(network_failure_next, network_failure_message);
    } else if (a == 1) {
        func_00224050(D_01DE00E0);
        func_00224050(D_01DE1158);
        func_00224050(D_01DE21D0);
        func_00224050(D_01DE3248);
        g_task_count = 0;
        task_set_with_next(network_failure_next, network_failure_message);
    } else if (a == 9) {
        func_0021EDA0();
        func_002ECCB0();
        *((u16 *)(&g_task_count)) = a;
        if (network_cable_connected() == 0) {
            if (D_009E9598) {
                D_009E9598--;
            }
            if (D_009E9590 < 10) {
                D_009E9590++;
            }
            task_set_with_next(network_failure_next, network_server_closed_message);
            return;
        }
        if (lobby_socket_state(D_01DDFF88) > 0) {
            g_lobby_socket = D_01DDFF88;
            g_lobby_server = D_003D4420;
            g_network_socket = D_01DE21D0;
            task_set_with_next(lobby_disconnect_poll, network_server_closed_message);
        } else {
            task_set_with_next(network_failure_next, network_server_closed_message);
        }
        return;
    } else {
        func_0021EDA0();
        *((u16 *)(&g_task_count)) = a;
        task_set_with_next(network_failure_next, network_lost_message);
    }
}
