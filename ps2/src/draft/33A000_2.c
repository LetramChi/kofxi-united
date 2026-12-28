/* 0x33A000-0x33AFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 p[0x64];
    s32 a;
    s32 b;
    s32 c[3];
    s32 d[3];
    s32 e[3];
    s32 f[6];
    s32 g[6];
    s32 h[16];
    s32 i[16];
    s32 j[3];
    s8 q[0xFC];
} T_33A5F0;

extern T_33A5F0 teams[];
extern s32 D_009BDB88;
extern s32 D_009BDB8C;
extern s32 D_009BDDD0;
extern s32 D_009BDDD4;
extern s32 D_01DDE8D0;
extern s32 D_01DDE8D8;
extern s8 D_009E95C8;
extern u8 g_practice_control;
extern u8 g_practice_dummy_action;
extern u8 D_009CB242;
extern u8 g_practice_counter;
extern u8 g_practice_life;
extern u8 D_009CB245;
extern u8 g_practice_gauges;
extern u8 D_009CB247;
extern u8 g_practice_teams;
extern u8 g_practice_stage;
extern u8 D_009CB24A;
extern u8 D_009E8AE0;
extern u8 D_009E8AE1;
extern u8 D_009E8AE2;
extern u8 D_009E8AE3;
extern u8 D_009E8AE4;
extern u8 D_009E8AE5;
extern u8 D_009E8AE6;
extern u8 D_009E8AE7;
extern u8 D_009E8AE8;
extern u8 D_009E8AE9;
extern u8 D_009E8AEA;
extern u8 D_009E9740;
extern u8 D_01DDE86F;
extern u8 D_01DDE871;

extern s32 leader_voices_load();
extern s32 stage_effects_clear();
extern s32 practice_setting_changed(void);
extern s32 practice_stage_changed(void);
extern s32 practice_stage_random();
extern s32 command_play_clear();
extern s32 task_set(s8 *);
extern void pad_buttons_clear(s32);
extern void round_setup();
extern void sides_buttons_and_streaks_clear(void);
extern void practice_round_restart(void);
extern void practice_gauges_apply(void);

/* 0x33A390 */
s32 practice_setting_changed(void) {
    if (D_009E9740 != 0) {
        return 1;
    }
    if (D_009E8AE0 != g_practice_control) {
        return 1;
    }
    if (D_009E8AE1 != g_practice_dummy_action) {
        return 1;
    }
    if (D_009E8AE2 != D_009CB242) {
        return 1;
    }
    if (D_009E8AE3 != g_practice_counter) {
        return 1;
    }
    if (D_009E8AE4 != g_practice_life) {
        return 1;
    }
    if (D_009E8AE5 != D_009CB245) {
        return 1;
    }
    if (D_009E8AE6 != g_practice_gauges) {
        return 1;
    }
    if (D_009E8AE7 != D_009CB247) {
        return 1;
    }
    if (D_009E8AE8 != g_practice_teams) {
        return 1;
    }
    if (D_009E8AE9 != g_practice_stage) {
        return 1;
    }
    return D_009E8AEA != D_009CB24A;
}

/* 0x33A5F0 */
void sides_buttons_and_streaks_clear(void) {
    s32 i, n;
    for (i = 0; i < 4; i++) {
        pad_buttons_clear(i);
        teams[i].a = 0;
        teams[i].b = 0;
        for (n = 0; n < 3; n++) {
            teams[i].c[n] = 0;
            teams[i].d[n] = 0;
            teams[i].j[n] = 0;
        }
        for (n = 0; n < 6; n++) {
            teams[i].f[n] = 0;
            teams[i].g[n] = 0;
        }
        for (n = 0; n < 16; n++) {
            teams[i].h[n] = 0;
            teams[i].i[n] = 0;
        }
    }
}

/* 0x33A6F0 */
void practice_round_restart(void) {
    practice_stage_random();
    stage_effects_clear();
    task_set((s8 *)round_setup);
    D_009E95C8 = 1;
    D_01DDE8D8 = 0;
    D_01DDE8D0 = 0;
    leader_voices_load();
    command_play_clear();
}

/* 0x33A750 */
s32 practice_stage_changed(void) {
    if (D_01DDE86F != D_009CB247) {
        return 1;
    }
    return D_01DDE871 != g_practice_stage;
}

/* 0x33A8D0 */
void practice_gauges_apply(void) {
    switch (g_practice_gauges) {
    case 1:
        D_009BDB8C = 0xE0;
        D_009BDDD4 = 0xE0;
        return;
    case 2:
    case 3:
        D_009BDB88 = 0x230;
        D_009BDDD0 = 0x230;
        D_009BDB8C = 0xE0;
        D_009BDDD4 = 0xE0;
        return;
    }
}
