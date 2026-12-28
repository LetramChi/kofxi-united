/* 0x344000-0x344FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s16 a;
    u16 old;
    u16 now;
    u16 hit;
    u16 up;
    u16 last;
    s8 p[0x214];
    u16 k;
    u16 n;
    s8 q[0xA];
} I_344040;

extern I_344040 g_pads_board[];
extern s32 D_003D3F80;
extern s32 D_003D3FC0;
extern s32 D_003D4000;
extern s32 D_003D4040;
extern s32 D_003D4050;
extern s32 D_003D4058;
extern s32 g_fade_level;
extern s32 g_network_state;
extern s32 D_01DE42F8;
extern s32 D_01DE42FC;
extern s32 D_01DE4300;
extern s32 g_network_cursor;
extern s32 g_task_shared;
extern s32 g_network_draw_tasks;
extern s32 D_01DFBEB4;
extern s32 D_01DFBEB8;
extern s8 D_003D4680[];
extern s8 D_003D4770[];
extern s8 D_003D47F0[];
extern s8 D_003D4860[];
extern s8 D_003D4880[];
extern s8 D_003D49D0[];
extern s8 D_004050A0[];
extern s8 g_paused;
extern u16 g_task_count;
extern u8 g_credits_hidden;

extern s32 ps2_ChangeThreadPriority(s32, s32);
extern s32 ps2_GetThreadId();
extern s32 game_reset();
extern s32 tasks_clear();
extern s32 task_set_with_next(s8 *, s8 *);
extern s32 screen_memory_layout(s32);
extern s32 network_message_picture_load(s32);
extern s32 network_menu_files_load();
extern s32 func_001A81E8(s8 *, s32);
extern s32 func_001A8250(s8 *, s32, s32, s32);
extern s32 func_001A82E0(s8 *, s32, s32, s32);
extern s32 func_001A8B30(s32);
extern s32 network_draw_task_set(s8 *, s32);
extern s32 glyphs_length();
extern s32 menu_layer_message_ask();
extern s32 menu_layer_yes_no_ask(s32);
extern s32 menu_layer_lists_reset();
extern s32 menu_text_transition_set(s32, s32);
extern s32 layout_draw(s8 *, s8 *);
extern s32 layout_draw_turned(s8 *, s8 *, s32);
extern s32 menu_choices_draw(s32, s8 *, s8 *);
extern s32 network_draw_tasks_end();
extern s32 network_menu_wheel_reset(s32);
extern s32 network_menu_wheel_angle();
extern s32 network_lists_clear();
extern s32 network_slide_in_then(s8 *);
extern s32 network_fade_in_then(s8 *);
extern s32 network_title_draw(s32, s32, s32);
extern s32 njSetBackColor(s32, s32, s32);
extern s32 task_set_next(s8 *);
extern u16 pads_pressed(s32, s32, s32);
extern u8 menu_cursor_up_down_wrap(u8, u8, u16);
extern void sound_play(s32, s32);
extern void network_settings_card_check();
extern void network_leave_message();
extern void network_settings_load_ask();
extern void main_menu_start_at_network();
extern void active_pad_set(void);
extern void network_background_draw();
extern void network_slide_out_then(void (*)(void));
extern void network_fade_out_then(void (*)(void));
extern void network_message_ask();
extern void network_question_ask(void);
extern void network_hook_none(void);
extern void network_pad_set(u16, s32);
extern void network_leave_to_menu(void);
extern void network_mode_start(void);
extern void network_mode_end(void);
extern void network_top_menu_open(void);
extern void network_top_menu_open_slide(void);
extern void network_top_menu(void);
extern void network_settings_load_start(void);
extern void network_top_menu_draw(void);
extern void network_title_shorten(s8 *);
extern void network_settings_pick_draw(void);
extern void network_settings_question_start(void);
extern void network_settings_question();
extern void network_settings_list_start(void);
extern void network_settings_list_all(void);
extern void network_settings_list_interfaces(void);
extern void network_settings_list_devices(void);
extern void network_settings_list_done();
extern void network_settings_interfaces_get(void);
extern void network_settings_devices_get(void);
extern void network_settings_combine_start();
extern void network_settings_combine_get(void);
extern void network_settings_combine_next();
extern void network_settings_library_wait();
extern void network_setup_program_start(void);
extern void other_program_start(void);

/* 0x344000 */
void network_question_ask(void) {
    menu_layer_message_ask();
    menu_layer_yes_no_ask(g_network_cursor);
}

/* 0x344030 */
void network_hook_none(void) {
}

/* 0x344040 */
void network_pad_set(u16 k, s32 i) {
    I_344040 *p = &g_pads_board[i];
    p->old = p->now;
    p->now = k;
    p->hit = p->now & (p->old ^ p->now);
    p->up = p->old & (p->old ^ p->now);
    if (p->hit | p->up) {
        p->k = 0x10;
        p->n = 0;
    }
    if (p->n == 0) {
        p->last = p->now;
    } else {
        p->last = 0;
    }
}

/* 0x3441D0 */
void network_leave_to_menu(void) {
    task_set_with_next((s8 *)network_leave_message, (s8 *)network_mode_start);
}

/* 0x3441F0 */
void network_mode_start(void) {
    ps2_ChangeThreadPriority(ps2_GetThreadId(), 0x25);
    network_draw_tasks_end();
    g_paused = 0;
    tasks_clear();
    g_network_draw_tasks = 0;
    D_01DFBEB4 = 0;
    D_01DFBEB8 = 0;
    njSetBackColor(0, 0, 0);
    g_network_state = 1;
    screen_memory_layout(0);
    network_menu_files_load();
    g_fade_level = 0;
    task_set_next((s8 *)network_top_menu_open);
}

/* 0x344290 */
void network_mode_end(void) {
    g_paused = 0;
    tasks_clear();
    g_network_draw_tasks = 0;
    D_01DFBEB4 = 0;
    D_01DFBEB8 = 0;
    g_network_state = 0;
    ps2_ChangeThreadPriority(ps2_GetThreadId(), 0x18);
    game_reset();
    g_fade_level = 0;
    g_credits_hidden |= 2;
    task_set_next((s8 *)main_menu_start_at_network);
}

/* 0x344310 */
void network_top_menu_open(void) {
    g_network_state = 1;
    g_network_cursor = 0;
    network_menu_wheel_reset(1);
    ps2_ChangeThreadPriority(ps2_GetThreadId(), 0x25);
    network_draw_task_set((s8 *)network_background_draw, 0);
    network_draw_task_set((s8 *)network_top_menu_draw, 1);
    network_fade_in_then((s8 *)network_top_menu);
}

/* 0x344380 */
void network_top_menu_open_slide(void) {
    g_network_state = 1;
    g_network_cursor = 0;
    network_menu_wheel_reset(1);
    ps2_ChangeThreadPriority(ps2_GetThreadId(), 0x25);
    network_draw_task_set((s8 *)network_background_draw, 0);
    network_draw_task_set((s8 *)network_top_menu_draw, 1);
    network_slide_in_then((s8 *)network_top_menu);
}

/* 0x3443F0 */
void network_top_menu(void) {
    u16 k;
    k = pads_pressed(2, 2, 0);
    g_network_cursor = menu_cursor_up_down_wrap(4, g_network_cursor, k);
    k = pads_pressed(2, 0, 0);
    if (k & 0x4000) {
        sound_play(0x13E, 0);
        network_fade_out_then(network_mode_end);
    } else if (k & 0x2000) {
        switch (g_network_cursor) {
        case 0:
            sound_play(0x126, 0);
            active_pad_set();
            network_slide_out_then(network_settings_load_start);
            break;
        case 1:
            sound_play(0x126, 0);
            network_fade_out_then(network_setup_program_start);
            break;
        case 2:
            sound_play(0x126, 0);
            network_fade_out_then(other_program_start);
            break;
        case 3:
            sound_play(0x126, 0);
            network_fade_out_then(network_mode_end);
            break;
        }
    }
}

/* 0x344530 */
void network_settings_load_start(void) {
    task_set_with_next((s8 *)network_settings_load_ask, (s8 *)network_settings_card_check);
}

/* 0x344550 */
void network_top_menu_draw(void) {
    s32 temp_s0;

    temp_s0 = network_menu_wheel_angle();
    menu_layer_lists_reset();
    menu_choices_draw(g_network_cursor, D_003D4680, D_003D47F0);
    layout_draw(D_003D4680, D_003D4770);
    layout_draw_turned(D_003D4680, D_003D4860, temp_s0);
}

/* 0x3446D0 */
void network_title_shorten(s8 *arg0) {
    if (glyphs_length() > 64) {
        FIELD(arg0, s16, 0x7C) = 0x11A;
        FIELD(arg0, s16, 0x7E) = 0x11A;
        FIELD(arg0, u16, 0x80) = 0xFFFF;
    }
}

/* 0x3447D0 */
void network_settings_pick_draw(void) {
    menu_layer_lists_reset();
    layout_draw(D_003D4880, D_003D49D0);
    menu_text_transition_set(5, 0);
    network_title_draw(0x40, 0xC0, D_003D4050);
    network_title_draw(0x40, 0x130, D_003D4058);
}

/* 0x344840 */
void network_settings_question_start(void) {
    network_draw_tasks_end();
    g_paused = 0;
    tasks_clear();
    g_network_draw_tasks = 0;
    D_01DFBEB4 = 0;
    D_01DFBEB8 = 0;
    njSetBackColor(0, 0, 0);
    network_message_picture_load(0x22);
    network_draw_task_set((s8 *)network_background_draw, 0);
    network_draw_task_set((s8 *)network_question_ask, 1);
    g_network_cursor = 0;
    task_set_next((s8 *)network_settings_question);
}

/* 0x344990 */
void network_settings_list_start(void) {
    network_message_picture_load(0x23);
    network_draw_task_set((s8 *)network_message_ask, 1);
    network_lists_clear();
    g_network_cursor = 0;
    func_001A8B30(0x1000);
    task_set_with_next((s8 *)network_settings_library_wait, (s8 *)network_settings_list_all);
}

/* 0x3449F0 */
void network_settings_list_all(void) {
    func_001A81E8(D_004050A0, 0);
    task_set_with_next((s8 *)network_settings_library_wait, (s8 *)network_settings_list_interfaces);
}

/* 0x344A30 */
void network_settings_list_interfaces(void) {
    D_01DE42F8 = g_task_shared;
    func_001A81E8(D_004050A0, 1);
    task_set_with_next((s8 *)network_settings_library_wait, (s8 *)network_settings_list_devices);
}

/* 0x344A80 */
void network_settings_list_devices(void) {
    D_01DE42FC = g_task_shared;
    func_001A81E8(D_004050A0, 2);
    task_set_with_next((s8 *)network_settings_library_wait, (s8 *)network_settings_list_done);
}

/* 0x344BD0 */
void network_settings_interfaces_get(void) {
    func_001A8250(D_004050A0, 1, D_003D3FC0, D_01DE42FC);
    task_set_with_next((s8 *)network_settings_library_wait, (s8 *)network_settings_devices_get);
}

/* 0x344C20 */
void network_settings_devices_get(void) {
    func_001A8250(D_004050A0, 2, D_003D4000, D_01DE4300);
    task_set_with_next((s8 *)network_settings_library_wait, (s8 *)network_settings_combine_start);
}

/* 0x344CA0 */
void network_settings_combine_get(void) {
    func_001A82E0(D_004050A0, 0, D_003D3F80 + (g_task_count * 0x240) + 0x108, D_003D4040 + (g_task_count * 0x1340));
    task_set_with_next((s8 *)network_settings_library_wait, (s8 *)network_settings_combine_next);
}
