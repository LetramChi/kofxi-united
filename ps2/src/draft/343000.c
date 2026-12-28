/* 0x343000-0x343FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 g_texture_queue_at;
extern s32 g_texture_request;
extern s32 g_network_interface;
extern s32 D_01DDFE40;
extern s32 D_01DDFE48;
extern s32 g_network_slide;
extern s32 D_01DFBE9C;
extern s32 D_01DFBEA0;
extern s32 next_task;
extern s8 D_004050B8[];
extern s8 D_009BD9A8;
extern s8 g_active_pad;
extern s8 D_01DE4380;
extern u16 D_009BEA22;
extern u8 D_01DDFE25;

extern s32 game_reset();
extern s32 tasks_clear();
extern s32 task_set_with_next(s8 *, s32);
extern s32 jis_font_free();
extern s32 pads_clear();
extern s32 draw_list_clear();
extern s32 debug_init();
extern s32 message_windows_clear();
extern s32 character_slots_clear();
extern s32 box_list_clear();
extern s32 file_slots_close();
extern s32 disc_wait_ready();
extern s32 heap_reset();
extern s32 texture_queue_run();
extern s32 menu_layer_message_ask();
extern s32 func_00221A58(s32);
extern s32 func_00260808(s8 *, s32, u16 *, s32 *);
extern s32 texture_queue_mark();
extern s32 fixed_font_load_ok();
extern s32 texture_queue_clear();
extern s32 texture_reads_clear();
extern s32 scene3d_draw_ask();
extern s32 files_forget_all();
extern s32 names_differ(u8 *, u8 *);
extern s32 network_cable_connected(void);
extern s32 network_connected(void);
extern s32 task_set_next(s32);
extern s8 *memset(s8 *, s32, s32);
extern void active_pad_set(void);
extern void network_lists_clear(void);
extern void network_cable_check_reset(void);
extern void network_game_reset(void);
extern void network_background_draw(void);
extern void network_slide_in_wait(void);
extern void network_slide_in_then(s32);
extern void network_slide_out_wait(void);
extern void network_slide_out_then(s32);
extern void network_return_tasks_set(s32, s32);
extern void network_message_ask(void);

/* 0x343000 */
void active_pad_set(void) {
    g_active_pad = !((D_009BEA22 & 0x2000));
}

/* 0x343020 */
s32 names_differ(u8 *a, u8 *b) {
    s32 i;
    for (i = 0; i < 32; i++) {
        if (*a++ != *b++) {
            return 1;
        }
        if (*a == 0 && *b == 0) {
            return 0;
        }
    }
    return 0;
}

/* 0x343080 */
void network_lists_clear(void) {
    memset(&D_01DE4380, 0, 0x9A00);
}

/* 0x3430A0 */
s32 network_cable_connected(void) {
    u16 sp1E;
    s32 sp18;

    sp18 = 2;
    func_00260808(D_004050B8, 6, &sp1E, &sp18);
    if ((sp1E & 1) && (sp1E & 2)) {
        return 1;
    }
    return 0;
}

/* 0x343180 */
s32 network_connected(void) {
    if ((D_01DDFE25 != 0xFF) && (func_00221A58(g_network_interface) != 4)) {
        return 1;
    }
    return 0;
}

/* 0x3431D0 */
void network_cable_check_reset(void) {
    D_01DDFE40 = 0;
    D_01DDFE48 = 0;
}

/* 0x343330 */
void network_game_reset(void) {
    fixed_font_load_ok();
    game_reset();
    message_windows_clear();
    debug_init();
    character_slots_clear();
    tasks_clear();
    box_list_clear();
    draw_list_clear();
    pads_clear();
    jis_font_free();
    file_slots_close();
    disc_wait_ready();
    D_009BD9A8 = 0;
    g_texture_queue_at = -1;
    g_texture_request = -1;
    texture_queue_mark();
    texture_queue_clear();
    texture_reads_clear();
    heap_reset();
    files_forget_all();
}

/* 0x3433F0 */
void network_background_draw(void) {
    scene3d_draw_ask();
    texture_queue_run();
}

/* 0x343420 */
void network_slide_in_wait(void) {
    s32 temp_a0;

    temp_a0 = g_network_slide - 1;
    g_network_slide = temp_a0;
    if (temp_a0 <= 0) {
        task_set_next(next_task);
    }
}

/* 0x343460 */
void network_slide_in_then(s32 arg0) {
    g_network_slide = 0x28;
    task_set_with_next((s8 *)network_slide_in_wait, arg0);
}

/* 0x343540 */
void network_slide_out_wait(void) {
    s32 temp_a0;

    temp_a0 = g_network_slide - 1;
    g_network_slide = temp_a0;
    if (temp_a0 < -0x27) {
        task_set_next(next_task);
    }
}

/* 0x343580 */
void network_slide_out_then(s32 arg0) {
    g_network_slide = 0;
    task_set_with_next((s8 *)network_slide_out_wait, arg0);
}

/* 0x343700 */
void network_return_tasks_set(s32 arg0, s32 arg1) {
    D_01DFBE9C = arg0;
    D_01DFBEA0 = arg1;
}

/* 0x343FF0 */
void network_message_ask(void) {
    menu_layer_message_ask();
}
