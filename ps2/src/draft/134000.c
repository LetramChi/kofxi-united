/* 0x134000-0x134FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s8 D_003DC5A8;
extern s8 D_003DC5D8[];
extern s8 g_leader_select_over;
extern s8 g_leader_select_step;
extern u16 scene;
extern u8 D_009CB286;
extern u8 game_mode;

extern s32 leader_select_not_needed(void);
extern s32 cpu_leaders_and_order_pick();
extern s32 task_after_current_set(s32);
extern s32 scene_set_name(s32);
extern s8 *task_start(s8 *, s8 *, s32, s32, s8 *);
extern void select_timers_default(void);
extern void leaders_by_hand(void);
extern void leader_select_start(s32, s32);
extern void leader_select_wait();
extern void leader_select_load();
extern void sounds_cut_all(void);
extern void screen_reset(void);
extern void tasks_clear(void);
extern void object_set_function(s8 *, s8 *);
extern void file_slots_close(void);
extern void scene_number_set(u16);
extern void players_give_records(s32, s32);
extern void round_start();

/* 0x1347F0 */
s32 leader_select_not_needed(void) {
    if (scene == 0x102) {
        return 0;
    }
    if (game_mode == 14) {
        return 0;
    }
    if (game_mode == 13) {
        return 0;
    }
    return D_009CB286 == 2;
}

/* 0x134850 */
void leader_select_start(s32 arg0, s32 arg1) {
    players_give_records(arg0, arg1);
    screen_reset();
    tasks_clear();
    sounds_cut_all();
    file_slots_close();
    g_leader_select_step = 0;
    g_leader_select_over = 0;
    if (leader_select_not_needed() != 0) {
        cpu_leaders_and_order_pick();
        object_set_function((s8 *)round_start, (s8 *)arg0);
        return;
    }
    task_start((s8 *)leader_select_load, &D_003DC5A8, 9, 4, 0);
    scene_number_set(0x302U);
    select_timers_default();
    leaders_by_hand();
    scene_set_name((s32)D_003DC5D8);
    task_after_current_set((s32)round_start);
    object_set_function((s8 *)leader_select_wait, (s8 *)arg0);
}
