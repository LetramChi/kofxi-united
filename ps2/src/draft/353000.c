/* 0x353000-0x353FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[2];
    s8 ED2;
    u8 b;
    f32 ED4;
    u8 ED8;
    u8 ED9;
    u8 EDA;
    u8 EDB;
    s32 EDC;
    s32 EE0;
    s32 EE4;
    s32 EE8;
    s32 EEC;
    s32 EF0;
    s32 EF4;
    s32 EF8;
    u8 EFC;
    s8 c[3];
    u8 F00;
    s8 d;
    s16 F02;
    u8 e[6];
    s16 F0A;
    s16 F0C[2];
    s8 f[4];
    u8 F14;
    s8 F15;
    u8 F16;
} M_353F20;

extern M_353F20 g_challenge;
extern f32 D_01DFBF28;
extern s16 D_01DFBF02;
extern s32 D_01DFBED4;
extern s32 g_challenge_events;
extern s32 D_01DFBEE0;
extern s32 g_challenge_rules;
extern s32 D_01DFBEE8;
extern s32 D_01DFBEEC;
extern s32 D_01DFBEF0;
extern s32 g_challenge_count;
extern s32 D_01DFBEF8;
extern s8 D_01DFBED1;
extern s8 g_challenge_step;
extern s8 D_01DFBED8;
extern s8 D_01DFBED9;
extern s8 D_01DFBEDA;
extern s8 D_01DFBEDB;
extern s8 D_01DFBF14;
extern u16 g_unlocks_new;
extern u16 save_challenges_all;
extern u8 g_name_entry_wanted;
extern u8 D_009BDA59;
extern u8 g_credits_hidden;
extern u8 g_paused;
extern u8 g_menu_flags;
extern u8 g_menu_step;
extern u8 game_mode;
extern u8 save_challenges;

extern s32 palette_request(s8 *, s32, s32);
extern s32 challenge_all_done(void);
extern s32 challenge_end_check(void *);
extern s32 unlock_ask(s32);
extern s8 *side_fighter(s32);
extern void sounds_cut_all(void);
extern void tasks_clear(void);
extern void task_end(void *);
extern void object_set_function(void (*)(void), void *);
extern void task_set_with_next(void (*)(void), void (*)(void));
extern void players_reset(void);
extern void scene_number_set(s32);
extern void players_all_out(void);
extern void player_state0(s32);
extern void game_variables_reset(void);
extern void heap_reset(void);
extern void autosave_start(void);
extern void menu_quad_add_turned(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void files_forget_all(void);
extern void sides_buttons_and_streaks_clear(void);
extern void challenge_menu_state_clear(void);
extern void challenge_text_pause_task(void *);
extern void challenge_state_clear(void);
extern void challenge_unlocks(void);
extern void challenge_result_next(void);
extern void challenge_fighters_grey(void);
extern void challenge_quit_to_menu(void);
extern void challenge_menu_back(void);
extern void unlock_pictures_show(void);
extern void njSetBackColor(s32, u16, u16);
extern void task_set(void (*)(void));

/* 0x3530F0 */
void challenge_text_pause_task(void *t) {
    s32 w;
    s32 h;
    s32 yy;
    s32 x;
    s32 y;
    f32 k;
    if (g_menu_step != 1 || g_paused == 0) {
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
    menu_quad_add_turned(x, yy, -0x57CD, h, w, 0x20, 0, 0xC0, 0x200, 0xD0, 0, 0, 0x5A);
    menu_quad_add_turned(x, yy, -0x57CD, h, w, 0x20, 0, 0xC0, 0x200, 0xFF, 0, 1, 0x5A);
}

/* 0x353470 */
void challenge_state_clear(void) {
    D_01DFBED1 = 0;
    g_challenge_step = 0;
    D_01DFBEDB = 0;
    D_01DFBED8 = 0;
    D_01DFBED9 = 0;
    D_01DFBED4 = 0;
    D_01DFBEDA = 0;
    g_challenge_events = 0;
    D_01DFBEE0 = 0;
    g_challenge_rules = 0;
    D_01DFBEE8 = 0;
    D_01DFBEEC = 0;
    D_01DFBEF0 = 0;
    g_challenge_count = 0;
    D_01DFBEF8 = 0;
    D_01DFBF02 = 0;
    D_01DFBF14 = 0;
}

/* 0x353C00 */
s32 challenge_all_done(void) {
    s32 var_a0;
    u8 *var_v1;

    var_a0 = 0;
    var_v1 = &save_challenges;
loop_1:
    if (*var_v1 == 0) {
        return 0;
    }
    var_a0 += 1;
    var_v1 += 1;
    if (var_a0 >= 0x28) {
        return 1;
    }
    goto loop_1;
    return 0;
}

/* 0x353C40 */
void challenge_unlocks(void) {
    if ((s32)save_challenges_all >= 0x64) {
        unlock_ask(0x2000);
    }
    if ((s32)save_challenges_all >= 0x96) {
        unlock_ask(0x80);
    }
    if ((s32)save_challenges_all >= 0xC8) {
        unlock_ask(0x20);
        unlock_ask(0x40);
        unlock_ask(0x100);
        unlock_ask(0x800);
        unlock_ask(0x1000);
        unlock_ask(0x200);
        unlock_ask(0x400);
    }
}

/* 0x353EC0 */
void challenge_fighters_grey(void) {
    s8 *temp_v0;
    s8 *temp_v0_2;

    temp_v0 = side_fighter(0);
    FIELD(temp_v0, s32, 0x49C) = (s32)(FIELD(temp_v0, s32, 0x49C) | 0x1FF);
    palette_request(temp_v0 + 0x28C, 0, 0x28);
    temp_v0_2 = side_fighter(1);
    FIELD(temp_v0_2, s32, 0x49C) = (s32)(FIELD(temp_v0_2, s32, 0x49C) | 0x1FF);
    palette_request(temp_v0_2 + 0x28C, 0, 0x28);
}

/* 0x353F20 */
s32 challenge_end_check(void *t) {
    s8 w5039 = 0;
    if (g_challenge.EDB & 3) {
        challenge_menu_state_clear();
        object_set_function(challenge_result_next, t);
        njSetBackColor(w5039 = w5039, w5039, w5039 = w5039);
        return 1;
    }
    if (g_challenge.ED8 != w5039) {
        if (g_challenge.EDA == w5039) {
            challenge_menu_state_clear();
            object_set_function(challenge_result_next, t);
            return 1;
        }
        return w5039;
    }
    return w5039;
}

/* 0x353FC0 */
void challenge_quit_to_menu(void) {
    tasks_clear();
    sounds_cut_all();
    game_variables_reset();
    heap_reset();
    files_forget_all();
    players_all_out();
    players_reset();
    sides_buttons_and_streaks_clear();
    g_credits_hidden |= 2;
    g_name_entry_wanted = 0;
    D_009BDA59 = 0;
    game_variables_reset();
    heap_reset();
    files_forget_all();
    player_state0(0);
    player_state0(1);
    scene_number_set(0x202);
    game_mode = 7;
    if (g_unlocks_new) {
        task_set(unlock_pictures_show);
    } else {
        task_set_with_next(autosave_start, challenge_menu_back);
    }
}
