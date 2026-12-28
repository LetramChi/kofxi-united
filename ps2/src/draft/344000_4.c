/* 0x344000-0x344FFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_01DE42F8;
extern u16 *D_003D4050;
extern u16 *D_003D4058;
extern u16 g_task_count;
extern void (*next_task)(void);

extern u16 pads_pressed(s32, s32, s32);
extern void sound_play(s32, s32);
extern void network_draw_task_set(void (*)(void), s32);
extern void network_message_wait_or_button(void);
extern void network_settings_pick_draw(void);
extern void network_settings_combine_get(void);
extern void network_settings_combine_next(void);
extern void network_settings_link(void);
extern void network_settings_pick_open(void);
extern void network_settings_pick_show(void);
extern void task_set_next(void (*)(void));

/* 0x344650 */
void network_message_wait_or_button(void) {
    (*(volatile u16 *)(s32)&g_task_count)--;
    if (*(volatile u16 *)(s32)&g_task_count == 0) {
        sound_play(0x126, 0);
        task_set_next(next_task);
    }
    if (pads_pressed(3, 0, 0x2000)) {
        sound_play(0x126, 0);
        task_set_next(next_task);
    }
}

/* 0x344D10 */
void network_settings_combine_next(void) {
    u16 *p = (u16 *)(s32)&g_task_count;
    if (*p + 1 >= D_01DE42F8) {
        task_set_next(network_settings_link);
    } else {
        ++*p;
        task_set_next(network_settings_combine_get);
        network_settings_combine_get();
    }
}

/* 0x344FA0 */
void network_settings_pick_open(void) {
    (*(volatile u16 *)(s32)&g_task_count)--;
    if (*(volatile u16 *)(s32)&g_task_count == 0) {
        D_003D4050[0] = 0xFFFF;
        D_003D4058[0] = 0xFFFF;
        network_draw_task_set(network_settings_pick_draw, 1);
        task_set_next(network_settings_pick_show);
        network_settings_pick_show();
    }
}
