/* 0x312000-0x312FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 a;
    s8 *b;
    s32 c;
    s8 *d;
    s32 e;
    s32 f[3];
} B_3122F0;
typedef struct {
    s32 a[0x44];
    u32 z;
    void (*f)(void);
} E_312A30;

extern E_312A30 g_draws[];
extern s32 *D_01D50990;
extern s32 D_01D4D920;
extern s32 g_command_list_ask;
extern s32 g_command_list_page;
extern s32 g_draws_count;
extern s32 g_network_cursor;
extern s8 D_003C08E0[];
extern s8 D_003C08F0[];
extern s8 D_004037D0[];
extern s8 D_00403D78[];
extern s8 D_01DA4380[];
extern s8 D_70000000[];
extern s8 D_70000060[];
extern u8 g_command_list_chosen;

extern f32 sine_degrees(s32);
extern f32 cosine_degrees(s32);
extern s32 sound_play(s32, s32);
extern s32 pads_pressed(s32, s32, s32);
extern s32 patch_message_picture_load(s32);
extern s32 network_draw_task_set(s8 *, s32);
extern s32 menu_layer_message_ask();
extern s32 menu_layer_please_wait_ask();
extern s32 menu_layer_yes_no_ask(s32);
extern s32 func_002736D8(B_3122F0 *, s32, s32, s32, s32);
extern s32 func_00273A80();
extern s32 command_list_page_exists(u8, u8);
extern s32 size_power_of_two(s32);
extern s32 network_connected();
extern s32 task_set_next(s8 *);
extern s8 *syMalloc(s32);
extern void sceGsSyncPath(s32, s32);
extern void sceGsSetDefLoadImage(void *, s16, s32, s32, s32, s32, s32, s32);
extern void sceGsExecLoadImage(void *, void *);
extern void ps2_FlushCache(s32);
extern void disc_file_read(s8 *, void *);
extern void command_list_page_next(void);
extern void command_list_draw_ask(void);
extern void patch_library_start(void);
extern void patch_message_draw(void);
extern void patch_question_draw(void);
extern void patch_please_wait_draw(void);
extern void patch_check_start(void);
extern void patch_check_begin();
extern void patch_check_done(void);
extern void patch_error_button(void);
extern void patch_retry_answer();
extern void fixed_font_file_load(void);
extern void textured_sprite_texture_set(s32, s32);
extern void textured_sprite_add(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32);
extern void textured_sprite_draw(void);
extern void textured_sprite_draw_large(void);
extern void network_line_cut_message();
extern void lobby_login_start();
extern void syFree(void *);

/* 0x312100 */
s32 command_list_page_exists(u8 a, u8 b) {
    s32 *p = D_01D50990;
    p += (a * D_01D4D920) + b;
    return (*p) != (-1);
}

/* 0x312140 */
void command_list_page_next(void) {
    if (g_command_list_page == D_01D4D920 - 1) {
        g_command_list_page = 0;
        return;
    }
    g_command_list_page++;
    if (command_list_page_exists(g_command_list_chosen, g_command_list_page) == 0) {
        g_command_list_page = 0;
    }
}

/* 0x3122A0 */
void command_list_draw_ask(void) {
    g_command_list_ask = 1;
}

/* 0x3122F0 */
void patch_library_start(void) {
    B_3122F0 b;
    b.a = 1;
    b.d = D_003C08F0;
    b.e = 0x10000;
    b.b = D_003C08E0;
    b.c = 8;
    if (func_002736D8(&b, 0x23, 0, 0, 0)) {
        *(s32 *)1 = 1;
    }
}

/* 0x312360 */
void patch_message_draw(void) {
    menu_layer_message_ask();
}

/* 0x312370 */
void patch_question_draw(void) {
    menu_layer_message_ask();
    menu_layer_yes_no_ask(g_network_cursor);
}

/* 0x3123A0 */
void patch_please_wait_draw(void) {
    menu_layer_message_ask();
    menu_layer_please_wait_ask();
}

/* 0x3123D0 */
void patch_check_start(void) {
    patch_message_picture_load(1);
    network_draw_task_set((s8 *)patch_message_draw, 1);
    task_set_next((s8 *)patch_check_begin);
}

/* 0x3125A0 */
void patch_check_done(void) {
    func_00273A80();
    task_set_next((s8 *)lobby_login_start);
}

/* 0x312790 */
void patch_error_button(void) {
    if (pads_pressed(3, 0, 0x2000) != 0) {
        sound_play(0x126, 0);
        if (network_connected() != 0) {
            task_set_next((s8 *)network_line_cut_message);
        } else {
            patch_message_picture_load(2);
            g_network_cursor = 1;
            network_draw_task_set((s8 *)patch_question_draw, 1);
            task_set_next((s8 *)patch_retry_answer);
        }
    }
}

/* 0x3128D0 */
f32 sine_degrees(s32 arg0) {
    return *(f32 *)(D_004037D0 + (((s32)(arg0 + 0x7FFF + 0xCA1) % 360) * 4));
}

/* 0x312900 */
f32 cosine_degrees(s32 arg0) {
    return *(f32 *)(D_004037D0 + (((s32)(arg0 + 0x7FFF + 0xCFB) % 360) * 4));
}

/* 0x312930 */
void fixed_font_file_load(void) {
    s8 *p = syMalloc(0x10000);
    disc_file_read(D_00403D78, p);
    sceGsSetDefLoadImage(D_70000060, 0x3EA0, 8, 0x14, 0, 0, 0x100, 0x100);
    ps2_FlushCache(0);
    sceGsExecLoadImage(D_70000060, p);
    sceGsSyncPath(0, 0);
    sceGsSetDefLoadImage(D_70000000, 0x3F20, 1, 2, 0, 0, 8, 2);
    ps2_FlushCache(0);
    sceGsExecLoadImage(D_70000000, p + 0x8000);
    sceGsSyncPath(0, 0);
    syFree(p);
}

/* 0x312A10 */
void textured_sprite_texture_set(s32 arg0, s32 arg1) {
    *(s32 *)(D_01DA4380 + (arg0 * 4)) = arg1;
}

/* 0x312A30 */
void textured_sprite_add(s32 x, s32 y, s32 w, s32 h, s32 a, s32 b, s32 c, s32 d, s32 e, s32 g, s32 k, s32 l, f32 z) {
    E_312A30 *p;
    if (g_draws_count >= 400) {
        *(s32 *)1 = 1;
    }
    p = &g_draws[g_draws_count++];
    p->z = (u32)(1000.0f * z) + 0x80000000;
    p->a[0] = x;
    p->a[3] = w;
    p->a[4] = h;
    p->a[5] = a;
    p->a[6] = b;
    p->a[7] = c;
    p->a[1] = y;
    p->a[2] = 0;
    p->a[8] = d;
    p->a[9] = e;
    p->a[10] = g;
    p->a[11] = k;
    p->a[12] = l;
    if (g == 0) {
        p->f = textured_sprite_draw;
    } else {
        p->f = textured_sprite_draw_large;
    }
}

/* 0x312C20 */
s32 size_power_of_two(s32 n) {
    if (n == 0x100) {
        return 8;
    }
    if (n == 0x80) {
        return 7;
    }
    if (n == 0x200) {
        return 9;
    }
    if (n == 0x40) {
        return 6;
    }
    if (n == 0x20) {
        return 5;
    }
    if (n == 0x10) {
        return 4;
    }
    if (n == 8) {
        return 2;
    }
    *(s32 *)1 = 1;
}
