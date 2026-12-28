/* 0x31F000-0x31FFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef int __attribute__((mode(TI))) s128_1A0F90;

extern s32 D_009BE470;
extern s32 g_dma_gif;
extern s32 g_soft_reset_off;
extern s32 D_01DA2A20[];
extern s32 D_01DA2A40[];
extern s32 D_01DA2A80[];
extern u64 D_01DA2A30[];
extern u8 g_credits_hidden;
extern u8 g_paused;
extern u8 progressive_asked;

extern s32 attribute_colors_turn();
extern s32 sound_main_frame();
extern s32 stage_objects_draw();
extern s32 sides_join_frame();
extern s32 objects_run();
extern s32 task_run_current();
extern s32 pads_frame();
extern s32 pads_release();
extern s32 draw_list_draw();
extern s32 credits_and_start_draw();
extern s32 texture_users_clear();
extern s32 draw_frame();
extern s32 pause_function_run();
extern void sceDmaSend(s32, void *);
extern void ps2_FlushCache(s32);
extern void high_scores_clear(void);
extern void buttons_default(void);
extern void game_reset(void);
extern void tasks_clear(void);
extern void task_setup_current(void (*)(void), s32, s32, s32, s32);
extern void task_set_with_next(void (*)(void), void (*)(void));
extern void jis_font_free(void);
extern void pads_clear(void);
extern void draw_list_clear(void);
extern void debug_init(void);
extern void message_windows_clear(void);
extern void coin_demo2_start(void);
extern void character_slots_clear(void);
extern void box_list_clear(void);
extern void boot_card_check_start(void);
extern void menu_load_start(void);
extern void progressive_ask_start(void);
extern void fixed_font_load_ok(void);
extern void gs_registers_default(f32);
extern void boot_game_start(void);
extern void game_frame(void);
extern void network_mode_start(void);
extern void game_options_default(void);
extern void progressive_check(void);
extern void task_card_check(void);
extern void task_logos(void);
#ifdef KOFXI_PORT
extern int port_to_menu;
extern void main_menu_start(void);
#endif

/* 0x31F0A0 */
void gs_registers_default(f32 f) {
    *(s128_1A0F90 *)D_01DA2A20 = 0;
    D_01DA2A20[0] = 0x10000005;
    D_01DA2A30[0] = (u64)0x8001 | (u64)0x40234000 << 32;
    D_01DA2A30[1] = 0x5151;
    D_01DA2A40[0] = 0;
    D_01DA2A40[1] = 0;
    D_01DA2A40[2] = 0;
    D_01DA2A40[3] = 128.0f * f;
    D_01DA2A40[4] = 0x6C00;
    D_01DA2A40[5] = 0x7200;
    D_01DA2A40[6] = -1;
    D_01DA2A40[7] = 0;
    D_01DA2A40[8] = 0;
    D_01DA2A40[9] = 0;
    D_01DA2A40[10] = 0;
    D_01DA2A40[11] = 128.0f * f;
    D_01DA2A40[12] = 0x9400;
    D_01DA2A40[13] = 0x8E00;
    D_01DA2A40[14] = -1;
    D_01DA2A40[15] = 0;
    *(s128_1A0F90 *)D_01DA2A80 = 0;
    D_01DA2A80[0] = 0x70000000;
    ps2_FlushCache(0);
    sceDmaSend(g_dma_gif, D_01DA2A20);
    while (*(volatile s32 *)0x1000A000 & 0x100)
        ;
}

/* 0x31F1F0 */
void progressive_check(void) {
    high_scores_clear();
    buttons_default();
    fixed_font_load_ok();
    game_options_default();
    game_reset();
    message_windows_clear();
    debug_init();
    character_slots_clear();
    if (D_009BE470) {
        g_credits_hidden |= 2;
        task_set_with_next(menu_load_start, network_mode_start);
    } else {
        g_soft_reset_off = 1;
        if (progressive_asked) {
            task_set_with_next(progressive_ask_start, boot_card_check_start);
        } else {
#ifdef KOFXI_PORT       /* back from the arcade version: the main menu, as from the title */
            if (port_to_menu) {
                g_credits_hidden |= 2;
                g_soft_reset_off = 0;
                task_set_with_next(task_card_check, main_menu_start);
            } else
#endif
            task_set_with_next(task_card_check, task_logos);
        }
    }
    tasks_clear();
    box_list_clear();
    draw_list_clear();
    pads_clear();
    jis_font_free();
}

/* 0x31F300 */
void boot_game_start(void) {
    buttons_default();
    fixed_font_load_ok();
    game_reset();
    message_windows_clear();
    debug_init();
    character_slots_clear();
    task_setup_current(coin_demo2_start, 0, 0, 0, 0);
    tasks_clear();
    box_list_clear();
    draw_list_clear();
    pads_clear();
    jis_font_free();
}

/* 0x31F390 */
void game_frame(void) {
    if (g_paused != 0) {
        pause_function_run();
    }
    if (g_paused == 0) {
        pads_frame();
        sides_join_frame();
    }
    if (g_paused == 0) {
        credits_and_start_draw();
    }
    sound_main_frame();
    texture_users_clear();
    task_run_current();
    objects_run();
    if (g_paused == 0) {
        draw_frame();
        stage_objects_draw();
        attribute_colors_turn();
        draw_list_draw();
    }
    if (g_paused == 0) {
        pads_release();
    }
}
