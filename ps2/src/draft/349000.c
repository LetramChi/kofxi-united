/* 0x349000-0x349FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 g_network_cursor;
extern s32 D_01DFBE88;
extern s32 D_01DFBE9C;
extern s32 D_01DFBEA0;
extern s32 g_network_draw_tasks;
extern s32 D_01DFBEB4;
extern s32 D_01DFBEB8;
extern s8 D_003D64C0[];
extern s8 D_003D6610[];
extern s8 D_003D6700[];
extern s8 g_paused;

extern s32 tasks_clear();
extern s32 task_set_with_next(s32, s32);
extern s32 network_draw_task_set(s8 *, s32);
extern s32 menu_layer_lists_reset();
extern s32 layout_draw(s8 *, s8 *);
extern s32 menu_choices_draw(s32, s8 *, s8 *);
extern s32 network_slide_in_then(s8 *);
extern u16 pads_pressed(s32, s32, s32);
extern u8 menu_cursor_up_down_wrap(u8, u8, u16);
extern void sound_play(s32, s32);
extern void network_slide_out_then(void (*)(void));
extern void network_option_reopen();
extern void network_option_leave(void);
extern void friends_menu_draw(void);
extern void friends_menu_open(void);
extern void friends_menu_back(void);
extern void friends_menu(void);
extern void friends_menu_leave(void);
extern void friends_list_draw();
extern void refused_list_draw();
extern void friends_list_open(void);
extern void friends_list_show(void);
extern void friends_list_show_delete(void);
extern void friends_list_pick();
extern void friends_list_page();
extern void player_search_start(void);
extern void task_set_next(s8 *);

/* 0x349160 */
void network_option_leave(void) {
    g_paused = 0;
    tasks_clear();
    g_network_draw_tasks = 0;
    D_01DFBEB4 = 0;
    D_01DFBEB8 = 0;
    task_set_with_next(D_01DFBE9C, D_01DFBEA0);
}

/* 0x3491B0 */
void friends_menu_draw(void) {
    menu_layer_lists_reset();
    menu_choices_draw(g_network_cursor, D_003D64C0, D_003D6700);
    layout_draw(D_003D64C0, D_003D6610);
}

/* 0x349200 */
void friends_menu_open(void) {
    g_network_cursor = 0;
    network_draw_task_set((s8 *)friends_menu_draw, 1);
    network_slide_in_then((s8 *)friends_menu);
}

/* 0x349240 */
void friends_menu_back(void) {
    g_network_cursor = D_01DFBE88;
    network_draw_task_set((s8 *)friends_menu_draw, 1);
    network_slide_in_then((s8 *)friends_menu);
}

/* 0x349280 */
void friends_menu(void) {
    u16 k = pads_pressed(3, 2, 0);
    g_network_cursor = menu_cursor_up_down_wrap(3, g_network_cursor, k);
    if (k & 0x4000) {
        sound_play(0x13E, 0);
        network_slide_out_then(friends_menu_leave);
    } else if (k & 0x2000) {
        sound_play(0x126, 0);
        switch (g_network_cursor) {
        case 0:
            D_01DFBE88 = 0;
            network_slide_out_then(player_search_start);
            break;
        case 1:
            D_01DFBE88 = 1;
            network_slide_out_then(friends_list_open);
            break;
        case 2:
            D_01DFBE88 = 2;
            network_slide_out_then(friends_list_open);
            break;
        }
    }
}

/* 0x349390 */
void friends_menu_leave(void) {
    g_network_cursor = 4;
    task_set_next((s8 *)network_option_reopen);
}

/* 0x349970 */
void friends_list_show(void) {
    if (D_01DFBE88 == 1) {
        network_draw_task_set((s8 *)friends_list_draw, 1);
    } else {
        network_draw_task_set((s8 *)refused_list_draw, 1);
    }
    network_slide_in_then((s8 *)friends_list_pick);
}

/* 0x3499D0 */
void friends_list_show_delete(void) {
    if (D_01DFBE88 == 1) {
        network_draw_task_set((s8 *)friends_list_draw, 1);
    } else {
        network_draw_task_set((s8 *)refused_list_draw, 1);
    }
    network_slide_in_then((s8 *)friends_list_page);
}
