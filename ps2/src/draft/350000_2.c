/* 0x350000-0x350FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 a;
    s8 n[8];
    s32 v;
    s32 k;
    s8 m[0x40];
} B_350250;
typedef struct {
    s32 id;
    s8 n[0x40];
    s32 a;
    s32 b;
    s8 m[0x40];
    s32 c;
} J_350850;
typedef struct {
    u8 on;
    u8 chr;
    u8 q2;
    u8 q3;
    u8 e[6];
    s8 z[2];
    s8 r[20];
} M_350E10;
typedef struct {
    s8 q[0x28];
    u8 ord[3];
    s8 q2[0x121];
    M_350E10 m[7];
    s8 r[0x1C];
} T_350E10;

extern J_350850 g_lobby_packet;
extern T_350E10 teams[];
extern s32 g_room;
extern s32 D_003D4410;
extern s32 D_003D4630;
extern s32 g_lobby_socket;
extern s32 g_lobby_id;
extern s32 g_network_area;
extern s32 g_network_draw_tasks;
extern s32 D_01DFBEB4;
extern s32 D_01DFBEB8;
extern s8 D_003D4310[];
extern s8 D_003D4530[];
extern s8 D_004050C0[];
extern s8 D_004052E0[];
extern s8 D_00405340[];
extern s8 D_004053D0[];
extern s8 D_004053F0[];
extern s8 g_paused;
extern s8 game_mode;
extern u8 g_credits_hidden;
extern u8 g_network_rival_side;
extern u8 g_network_side;
extern u8 g_own_level_free;
extern u8 g_own_level;
extern u8 g_rival_level;
extern u8 D_01DE4318[];
extern u8 D_01DFBEA8;
extern u8 D_01DFBEA9;
extern volatile u16 g_task_wait;

extern s32 music_stop();
extern s32 sounds_cut_all();
extern s32 tasks_clear();
extern s32 func_002ED460(void *, s32);
extern s32 menu_pages_setup_play();
extern s32 menu_page_load(s32, s32);
extern s32 menu_pages_forget(s32, u8);
extern s32 waiting_game_begin(s32);
extern s32 match_team_send(void);
extern s8 *strcpy(s8 *, s8 *);
extern void *memset(void *, s32, u32);
extern void scePrintf(s8 *, ...);
extern void lobby_packet_send(s32, s32, void *, s32);
extern void network_failure(s32);
extern void lobby_reply_wait_then(void (*)(void));
extern void room_challenge_send(void);
extern void room_entered(void);
extern void room_reply_wait(void);
extern void waiting_game_restart(void);
extern void match_info_received(void);
extern void match_ready_send(void);
extern void match_wait_count(void);
extern void task_set_next(void (*)(void));

/* 0x350250 */
void room_challenge_send(void) {
    B_350250 b;
    s32 v;
    u8 k = g_network_area == 0 ? g_own_level_free : g_own_level;
    v = 0;
    v += g_rival_level;
    v <<= 8;
    v += D_01DFBEA9;
    v <<= 8;
    v += D_01DFBEA8;
    memset(&b, 0, 0x54);
    b.a = g_room;
    strcpy(b.n, D_004050C0);
    b.k = k;
    b.v = v;
    strcpy(b.m, D_004050C0);
    g_network_side = 1;
    g_network_rival_side = 0;
    scePrintf(D_004052E0);
    lobby_packet_send(g_lobby_socket, 0x1120, &b, 0x54);
    lobby_reply_wait_then(room_entered);
}

/* 0x3504F0 */
void room_reply_wait(void) {
    g_task_wait--;
    if (g_task_wait == 0) {
        network_failure(13);
    }
}

/* 0x350530 */
void waiting_game_restart(void) {
    u8 temp_a1;

    g_paused = 0;
    tasks_clear();
    g_network_draw_tasks = 0;
    D_01DFBEB4 = 0;
    D_01DFBEB8 = 0;
    sounds_cut_all();
    music_stop();
    temp_a1 = g_credits_hidden;
    g_credits_hidden = temp_a1 | 2;
    game_mode = 0xE;
    menu_pages_forget(0xE, temp_a1);
    menu_page_load(0, 9);
    menu_pages_setup_play();
    waiting_game_begin(0);
}

/* 0x350850 */
void match_info_received(void) {
    J_350850 *j;
    scePrintf(D_00405340);
    j = (J_350850 *)(s32)&g_lobby_packet;
    g_room = j->id;
    strcpy(D_003D4530, j->n);
    D_003D4630 = j->a;
    g_lobby_id = j->b;
    strcpy(D_003D4310, j->m);
    D_003D4410 = j->c;
    task_set_next(match_ready_send);
}

/* 0x350E10 */
s32 match_team_send(void) {
    u8 b[8];
    s32 i = 0;
    match_wait_count();
    b[0] = teams[g_network_side].m[0].e[0];
    b[1] = teams[g_network_side].m[1].e[0];
    b[2] = teams[g_network_side].m[2].e[0];
    b[3] = teams[g_network_side].m[0].e[1] | teams[g_network_side].m[0].e[2] << 4;
    b[4] = teams[g_network_side].m[1].e[1] | teams[g_network_side].m[1].e[2] << 4;
    b[5] = teams[g_network_side].m[2].e[1] | teams[g_network_side].m[2].e[2] << 4;
    scePrintf(D_004053D0);
    if (func_002ED460(b, 8)) {
        scePrintf(D_004053F0, b[0], b[1], b[2], b[3], b[4], b[5]);
        D_01DE4318[0] = teams[g_network_side].m[0].e[0] + 1;
        D_01DE4318[1] = teams[g_network_side].m[1].e[0] == 0xFF ? 0xFF : teams[g_network_side].m[1].e[0] + 1;
        D_01DE4318[2] = teams[g_network_side].m[2].e[0] == 0xFF ? 0xFF : teams[g_network_side].m[2].e[0] + 1;
        D_01DE4318[3] = 0xFF;
        return 1;
    }
    return 0;
}
