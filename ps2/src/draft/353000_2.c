/* 0x353000-0x353FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[1];
    u8 n;
    u8 ED2;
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
    s8 e[6];
    s16 F0A;
    s16 F0C[2];
    s8 f[4];
    u8 F14;
    u8 F15;
    u8 F16;
} M_3532A0;
typedef struct {
    u8 id;
    s8 st;
    s16 x;
    s16 y;
    s8 p[14];
    s32 cnt;
} W_3532A0;
typedef struct {
    s8 a[16];
    W_3532A0 *w;
} K_3532A0;

extern M_3532A0 g_challenge;
extern s16 D_01DFBF02;
extern s32 (*D_003D9870[])(void);
extern s32 (*D_01DFBF20)(void);
extern s32 g_round_flags;
extern s32 g_curtain_height;
extern s32 g_menu_fade;
extern s32 g_question_answer;
extern s32 D_01DFBF28;
extern s8 D_00405580[];
extern u16 save_challenges_all;
extern u8 g_game_settings;
extern u8 D_0092F35C;
extern u8 g_scene_ending;
extern u8 D_009BDB78;
extern u8 D_009BDB79;
extern u8 D_009BDB7A;
extern u8 D_009BDDC0;
extern u8 D_009BDDC1;
extern u8 D_009BDDC2;
extern u8 g_player_side;
extern u8 g_pause_side;
extern u8 g_paused;
extern u8 g_menu_flags;
extern u8 D_01DFBEDB;
extern u8 D_01DFBF04;
extern u8 D_01DFBF05;
extern u8 D_01DFBF06;
extern u8 D_01DFBF07;
extern u8 D_01DFBF08;
extern u8 D_01DFBF09;
extern u8 game_mode;
extern u8 save_challenges[];

extern K_3532A0 *task_start(void (*)(void), void *, s32, s32, s32);
extern s32 challenge_all_done(void);
extern void sounds_cut_all(void);
extern void menu_page_load(s32, s32);
extern void menu_quad_add(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void pause_function_set(void (*)(void));
extern void pause_retry_ask(void);
extern void gallery_unlock_all(void);
extern void challenge_frame(void);
extern void challenge_result_task(void);
extern void challenge_unlocks(void);
extern void challenge_result_next(void);
extern void challenge_fighters_grey(void);
extern void challenge_quit_to_menu(void);
extern void unlock_ask(s32);
extern void unlock_ask_all(void);
extern void njSetBackColor(s32, s32, s32);
extern void task_set(void (*)(void));

/* 0x3532A0 */
void challenge_frame(void) {
    W_3532A0 *w;
    if (game_mode != 7) {
        return;
    }
    if (g_scene_ending == 0xFF) {
        return;
    }
    if ((g_round_flags & 4) == 0) {
        return;
    }
    switch (g_challenge.n) {
    case 0:
        g_game_settings = 1;
        D_0092F35C = 0;
        D_01DFBF04 = D_009BDB78;
        D_01DFBF07 = D_009BDDC0;
        D_01DFBF05 = D_009BDB79;
        D_01DFBF08 = D_009BDDC1;
        D_01DFBF06 = D_009BDB7A;
        D_01DFBF09 = D_009BDDC2;
        g_challenge.n++;
        break;
    case 1:
        g_game_settings = 1;
        D_01DFBF20 = D_003D9870[g_challenge.a[0]];
        if ((g_challenge.EDB = D_01DFBF20()) == 0) {
            break;
        }
        w = task_start(challenge_result_task, D_00405580, 0, 0x34, 0)->w;
        w->st = 0;
        w->cnt = 0;
        D_01DFBF28 = 0x40000000;
        g_curtain_height = 0;
        g_menu_fade = 0;
        if (g_challenge.EDB == 1) {
            save_challenges[g_challenge.a[0]] = 1;
        }
        g_challenge.n++;
        break;
    case 2:
        challenge_fighters_grey();
        break;
    }
}

/* 0x353CE0 */
void challenge_result_next(void) {
    g_curtain_height += 2;
    if (g_curtain_height > 0x20 && (g_menu_flags & 8) == 0) {
        g_curtain_height = 0x20;
        g_menu_flags |= 8;
        save_challenges_all++;
        challenge_unlocks();
        sounds_cut_all();
        njSetBackColor(0, 0, 0);
        if (D_01DFBEDB & 1) {
            {
                s32 k = D_01DFBF02;
                if (k) {
                    unlock_ask((s16)k);
                }
            }
            if (challenge_all_done()) {
                unlock_ask_all();
                gallery_unlock_all();
            }
            task_set(challenge_quit_to_menu);
        } else {
            g_paused = 1;
            g_pause_side = g_player_side;
            g_question_answer = 1;
            menu_page_load(0, 9);
            pause_function_set(pause_retry_ask);
        }
    }
    if (g_curtain_height > 0x20) {
        g_curtain_height = 0x20;
    }
    menu_quad_add(0, -16, -2, 0x280, g_curtain_height * 8, 0, 0, 0x20, 0x20, 0xFF, 0, 1);
    menu_quad_add(0, 0x1D0 - g_curtain_height * 8, -2, 0x280, g_curtain_height * 8, 0, 0, 0x20, 0x20, 0xFF, 0, 1);
}
