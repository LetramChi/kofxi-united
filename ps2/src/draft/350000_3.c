/* 0x350000-0x350FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s8 d[0x48];
} B_343740;

extern f32 g_fade_level;
extern s32 g_room;
extern s32 g_network_state;
extern s32 g_lobby_socket;
extern s32 g_network_draw_tasks;
extern s32 D_01DFBEB4;
extern s32 D_01DFBEB8;
extern s8 D_004052F0[];
extern s8 D_004053C0[];
extern u8 g_paused;
extern u8 D_01DFBEA9;

extern s32 scePrintf(s8 *);
extern s32 network_failure(s32);
extern s32 task_set_next(s8 *);
extern void *memset(void *, s32, u32);
extern void music_stop(void);
extern void sounds_cut_all(void);
extern void tasks_clear(void);
extern void screen_memory_layout(s32);
extern void network_menu_files_load(void);
extern void network_draw_task_set(void (*)(void), s32);
extern void lobby_packet_send(s32, s32, void *, s32);
extern void network_draw_tasks_end(void);
extern void network_background_draw(void);
extern void network_failure_hook_none(void);
extern void lobby_reply_wait_then(void (*)(void));
extern void room_list_ask_first(void);
extern void room_entered(void);
extern void room_reply_start();
extern void waiting_game_quit_do(void);
extern void waiting_game_leave_room(void);
extern void match_timed_out(void);
extern void njSetBackColor(s32, s32, s32);

/* 0x350470 */
void room_entered(void) {
    scePrintf(D_004052F0);
    g_network_state = 0x10000;
    task_set_next((s8 *)room_reply_start);
}

/* 0x3505E0 */
void waiting_game_quit_do(void) {
    B_343740 b;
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
    network_menu_files_load();
    g_fade_level = 0.0f;
    network_draw_task_set(network_background_draw, 0);
    memset(&b, 0, 0x54);
    b.a = g_room;
    b.b = 1;
    b.c = 1;
    lobby_packet_send(g_lobby_socket, 0x1140, &b, 0x54);
    if (D_01DFBEA9) {
        lobby_reply_wait_then(waiting_game_leave_room);
    } else {
        lobby_reply_wait_then(room_list_ask_first);
    }
}

/* 0x350D90 */
void match_timed_out(void) {
    scePrintf(D_004053C0);
    network_failure(9);
}
