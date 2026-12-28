/* 0x352000-0x352FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
    u8 z;
} R_302AE0;

extern R_302AE0 D_003D9724;
extern R_302AE0 D_003D9730;
extern R_302AE0 D_003D973C;
extern R_302AE0 D_003D976C;
extern f32 D_01DFBF28;
extern s32 D_01DDE7C0;
extern s32 g_curtain_height;
extern s32 g_menu_cursor;
extern s8 D_003D9660[];
extern s8 D_003D9678[];
extern s8 D_003D9688[];
extern s8 D_003D96A0[];
extern s8 D_003D96C0[];
extern s8 D_003D96E0[];
extern s8 D_00405528[];
extern u32 g_menu_items_in;
extern u32 g_menu_frames;
extern u8 g_progressive;
extern u8 g_menu_flags;
extern u8 g_menu_step;

extern s32 sceDevctl(s8 *, s32, s32, s32, s32, s32);
extern s32 program_change_wait_set();
extern s32 program_change_wait_step();
extern s32 task_set_next(s8 *);
extern void func_0010FEC8(void);
extern void func_00117510(s8 *, s32, s8 *);
extern void func_0011CD60(void);
extern void sound_libraries_close(void);
extern void task_end(void *);
extern void menu_part_draw(R_302AE0 *, s32, s32);
extern void menu_part_draw_sized(R_302AE0 *, s32, s32, s32, s32, s32, s32);
extern void menu_part_draw_depth(R_302AE0 *, s32, s32, s32);
extern void menu_quad_add_turned(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void network_setup_program_wait(void);
extern void network_setup_program_run(void);
extern void other_program_start(void);
extern void other_program_wait(void);
extern void other_program_run(void);
extern void challenge_menu_state_clear(void);
extern void challenge_menu_cursor_task(void *);
extern void challenge_text_open_task(void *);

/* 0x352000 */
void network_setup_program_wait(void) {
    if (program_change_wait_step() != 0) {
        task_set_next((s8 *)network_setup_program_run);
    }
}

/* 0x352030 */
void network_setup_program_run(void) {
    while (*(volatile s32 *)0x1000A000 & 0x100) {
    }
    sound_libraries_close();
    func_0011CD60();
    while (sceDevctl(D_00405528, 0x4402, 0, 0, 0, 0) < 0) {
    }
    func_0010FEC8();
    if (g_progressive) {
        func_00117510(D_003D9660, 3, D_003D9688);
    } else {
        func_00117510(D_003D9660, 3, D_003D9678);
    }
}

/* 0x3520F0 */
void other_program_start(void) {
    program_change_wait_set();
    task_set_next((s8 *)other_program_wait);
}

/* 0x352120 */
void other_program_wait(void) {
    if (program_change_wait_step() != 0) {
        task_set_next((s8 *)other_program_run);
    }
}

/* 0x352150 */
void other_program_run(void) {
    while (*(volatile s32 *)0x1000A000 & 0x100) {
    }
    sound_libraries_close();
    func_0011CD60();
    while (sceDevctl(D_00405528, 0x4402, 0, 0, 0, 0) < 0) {
    }
    func_0010FEC8();
    if (g_progressive) {
        func_00117510(D_003D96A0, 5, D_003D96E0);
    } else {
        func_00117510(D_003D96A0, 5, D_003D96C0);
    }
}

/* 0x352210 */
void challenge_menu_state_clear(void) {
    g_menu_flags = 0;
    g_menu_frames = 0;
    g_menu_items_in = 0;
    D_01DDE7C0 = 1;
    g_curtain_height = 0;
}

/* 0x352DC0 */
void challenge_menu_cursor_task(void *t) {
    s32 x, y;
    if (!(g_menu_step <= 4 || g_menu_step == 5)) {
        task_end(t);
        return;
    }
    if (g_menu_cursor >= 40) {
        menu_part_draw_depth(&D_003D9724, 0x1E0, 0x190, -0x57D7);
        menu_part_draw_sized(&D_003D9730, 0x200, 0x190, -0x57D7, 0x40, 0x20, 0xFF);
        menu_part_draw_depth(&D_003D973C, 0x240, 0x190, -0x57D7);
    } else {
        x = g_menu_cursor % 10 * 48 + 0x40;
        y = g_menu_cursor / 10 * 64 + 0x70;
        if (g_menu_cursor / 10 == 1 || g_menu_cursor / 10 == 3) {
            x += 16;
        }
        menu_part_draw(&D_003D976C, x, y);
    }
}

/* 0x352F40 */
void challenge_text_open_task(void *t) {
    s32 w;
    s32 h;
    s32 yy;
    s32 x;
    s32 y;
    f32 k;
    if (g_menu_step <= 2 || g_menu_step > 4) {
        task_end(t);
        return;
    }
    if (D_01DFBF28 >= 0.05f) {
        D_01DFBF28 = D_01DFBF28 - 0.05f;
    } else {
        g_menu_flags = 2;
        D_01DFBF28 = 0;
    }
    k = 1.0f - D_01DFBF28;
    h = 192.0f * k;
    w = 512.0f * k;
    y = 0xF0 - w / 2;
    yy = y - 16;
    x = 0x140 - h / 2;
    menu_quad_add_turned(x, yy, -0x57CD, h, w, 0x20, 0, 0xC0, 0x200, 0xD0, 0, 2, 0x5A);
    menu_quad_add_turned(x, yy, -0x57CD, h, w, 0x20, 0, 0xC0, 0x200, 0xFF, 0, 3, 0x5A);
}
