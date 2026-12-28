/* 0x33A000-0x33AFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 p[0xDC];
    u32 f;
} O_33A9B0;
typedef struct {
    u8 a;
    u8 b;
} PRE_134970;
typedef struct {
    u8 on;
    s8 r[0x247];
} P_33A9B0;
typedef struct {
    s16 x;
    s16 y;
    u8 b[28];
} M_33AC10;
typedef struct {
    u8 p[3];
    s8 last;
    s8 q[0x154];
    M_33AC10 m[7];
    s8 r[0x10];
} T_33AC10;

extern P_33A9B0 D_009BDB57[];
extern T_33AC10 teams[];
extern s16 D_009BDB66;
extern s16 D_009BDDAE;
extern s32 g_stage_objects_count;
extern s32 g_draw_list_count;
extern s32 g_round_flags;
extern s32 D_01DDE8D0;
extern s32 D_01DDE8D8;
extern s32 jtbl_01D11D40;
extern s8 g_player_states;
extern s8 D_009BDAB9;
extern s8 D_009BDB53[];
extern s8 D_009BDB5A;
extern s8 D_009BDCAA[];
extern s8 D_009BDDA2;
extern s8 sides_in_play;
extern u8 g_credits_hidden;
extern u8 g_practice_control;
extern u8 g_practice_dummy_action;
extern u8 g_practice_counter;
extern u8 g_practice_life;
extern u8 g_autosave;
extern u8 g_practice_side;
extern u8 game_mode;

extern s32 music_stop();
extern s32 sounds_cut_all();
extern s32 tasks_clear();
extern s32 task_set_with_next(s8 *, s32 (*)());
extern s32 players_reset();
extern s32 players_all_out();
extern s32 player_state0(s32);
extern s32 game_variables_reset();
extern s32 heap_reset();
extern s32 pause_end();
extern s32 main_menu_cursor_to_mode(s32);
extern s32 files_forget_all();
extern s32 main_menu_start_keep_cursor();
extern s32 practice_setting_apply(void);
extern s32 practice_setting_changed();
extern s32 sides_buttons_and_streaks_clear();
extern s32 practice_round_restart();
extern s32 practice_stage_changed();
extern s32 practice_cpu_apply();
extern s32 practice_gauges_apply();
extern s32 practice_life_apply();
extern s32 practice_stage_load();
extern s32 command_play_clear();
extern s32 practice_hook_none();
extern s32 njSetBackColor(s32, s32, s32);
extern s32 task_set(s8 *);
extern u8 rival_side_of(u32);
extern u8 practice_counter_reaction(O_33A9B0 *, PRE_134970 *, u8);
extern u8 practice_counter_throw(O_33A9B0 *, u8);
extern void select_begin_mode();
extern void autosave_start();
extern void practice_quit_to_menu(void);
extern void practice_to_select(void);
extern void practice_life_after_hit(void);
extern void practice_life_refill(void);

/* 0x33A220 */
s32 practice_setting_apply(void) {
    practice_cpu_apply();
    practice_gauges_apply();
    practice_life_apply();
    practice_stage_load();
    practice_hook_none();
    D_01DDE8D8 = 0;
    D_01DDE8D0 = 0;
    if (practice_stage_changed() != 0) {
        practice_round_restart();
    }
    pause_end();
    return 1;
}

/* 0x33A290 */
void practice_quit_to_menu(void) {
    s32 temp_a0;

    command_play_clear();
    tasks_clear();
    heap_reset();
    files_forget_all();
    sounds_cut_all();
    music_stop();
    players_reset();
    sides_buttons_and_streaks_clear();
    g_credits_hidden |= 2;
    player_state0(0);
    player_state0(1);
    pause_end();
    g_draw_list_count = 0;
    g_stage_objects_count = 0;
    temp_a0 = g_round_flags;
    g_round_flags = temp_a0 & ~4;
    main_menu_cursor_to_mode(temp_a0);
    game_variables_reset();
    if ((g_autosave != 0) && (practice_setting_changed() != 0)) {
        task_set_with_next((s8 *)autosave_start, main_menu_start_keep_cursor);
        return;
    }
    main_menu_start_keep_cursor();
}

/* 0x33A510 */
void practice_to_select(void) {
    heap_reset();
    files_forget_all();
    players_all_out();
    players_reset();
    D_009BDAB9 = 1;
    g_player_states = 1;
    D_009BDDA2 = 1;
    D_009BDB5A = 1;
    D_009BDDAE = 0;
    D_009BDB66 = 0;
    sides_in_play = 3;
    sides_buttons_and_streaks_clear();
    command_play_clear();
    D_01DDE8D8 = 0;
    D_01DDE8D0 = 0;
    tasks_clear();
    sounds_cut_all();
    task_set((s8 *)select_begin_mode);
    pause_end();
    jtbl_01D11D40 = 0;
    njSetBackColor(0, 0, 0);
    g_draw_list_count = 0;
    g_stage_objects_count = 0;
}

/* 0x33A9B0 */
u8 practice_counter_reaction(O_33A9B0 *o, PRE_134970 *w, u8 v) {
    if (game_mode != 8) {
        return v;
    }
    if (g_practice_control != 2 && g_practice_dummy_action != 0xB && g_practice_counter == 1 && D_009BDB57[rival_side_of(o->f)].on == 0) {
        if (v > 4) {
            v = w->b = 6;
        } else {
#ifdef KOFXI_PORT
            /* a real counter makes a 1 a 3 and a 2 a 4; the console gives 4 for all, and some reactions are others */
            v = w->b = v & 1 ? 3 : 4;
#else
            v = w->b = 4;
#endif
        }
    }
    return v;
}

/* 0x33AAA0 */
u8 practice_counter_throw(O_33A9B0 *o, u8 v) {
    if (game_mode != 8) {
        return v;
    }
    if (g_practice_control != 2 && g_practice_dummy_action != 0xB && g_practice_counter == 1 && D_009BDB57[(o->f & 0xC) >> 2].on == 0) {
        v = 6;
    }
    return v;
}

/* 0x33AB40 */
void practice_life_after_hit(void) {
    s32 temp_a2;

    if (game_mode == 8) {
        switch (g_practice_life) {
        case 2:
            D_01DDE8D8 = 0x3C;
            return;
        case 3:
            if ((g_practice_control == 0) && (g_practice_dummy_action != 0xB)) {
                temp_a2 = (s8)(g_practice_side ^ 1) * 0x248;
                *(s16 *)((*(s8 *)(D_009BDB53 + temp_a2) << 5) + (D_009BDCAA + temp_a2)) = -1;
            }
            break;
        }
    }
}

#ifdef KOFXI_PORT
extern void port_practice_life(void);        /* port/src/practice.c */
#endif

/* 0x33AC10 */
void practice_life_refill(void) {
    s8 i;
    if (g_practice_life != 3) {
        T_33AC10 *t = teams;
        for (i = 0; i < 2; ++t) {
            0 [t->m].y = 0x70;
            t->m[0].x = 0x70;
            i++;
            t->m[1].x = (t->m[1].y = 0x70);
            t->m[2].x = (t->m[2].y = 0x70);
        }

    } else {
        T_33AC10 *t = teams;
        i = 0;
        if (i < 2) {
            for (; (u16)(i < 2); i += 1) {
                t->m[0].y = 0x70;
                t->m[0].x = 0x70;
                t->m[1].x = (t->m[1].y = 0x70);
                t->m[2].x = (t->m[2].y = 0x70);
                t += 1;
            }
        }
        if ((g_practice_control == 0) && (g_practice_dummy_action != 0xB)) {
            i = g_practice_side ^ 1;
            teams[i].last[teams[i].m].y = -1;
        }
    }
#ifdef KOFXI_PORT
    port_practice_life();
#endif
}
