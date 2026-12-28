/* 0x350000-0x350FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 a;
    s8 b[8];
    s32 v;
    s32 q;
    s8 c[0x40];
} B_343880;
typedef struct {
    u8 a;
    u8 b[3];
    u8 chr;
    u8 col;
    u8 x;
    u8 r[25];
} M_350FF0;
typedef struct {
    u8 a;
    u8 on_floor;
    u8 a2[3];
    u8 members;
    u8 pad[0x146];
    M_350FF0 m[3];
    u8 z[0x9C];
} P_350FF0;

extern P_350FF0 teams[];
extern s16 g_task_wait;
extern s32 g_room;
extern s32 g_fade_level;
extern s32 g_network_state;
extern s32 g_lobby_socket;
extern s32 D_01DDFE40;
extern s32 D_01DDFE48;
extern s32 D_01DDFE50;
extern s32 g_network_area;
extern s32 g_lobby_packet;
extern s32 D_01DFBDC8;
extern s32 g_network_draw_tasks;
extern s32 D_01DFBEB4;
extern s32 D_01DFBEB8;
extern s32 g_match_seed;
extern s8 D_004050C0[];
extern s8 D_004050D0[];
extern s8 D_00405430[];
extern s8 g_paused;
extern s8 game_mode;
extern u16 g_texture_reads_count;
extern u8 g_stage_loaded;
extern u8 D_0092F35A;
extern u8 g_game_settings;
extern u8 D_009BD9B0;
extern u8 g_credits_hidden;
extern u8 g_network_rival_side;
extern u8 g_network_side;
extern u8 g_own_level_free;
extern u8 g_own_level;
extern u8 D_01DFBEA8;
extern u8 D_01DFBEA9;

extern s32 scePrintf(s8 *, ...);
extern s32 game_reset();
extern s32 side_join(s32);
extern s32 tasks_clear();
extern s32 task_set_with_next(s8 *, s8 *);
extern s32 heap_reset();
extern s32 func_002ED2F0(void *, s32, void *, u8 *);
extern s32 network_draw_tasks_end();
extern s32 menu_page_load(s32, s32);
extern s32 files_forget_all();
extern s32 network_fade_out_then(s8 *);
extern s32 match_team_receive(void);
extern s32 task_set_next(s8 *);
extern s8 *strcpy(s8 *, s8 *);
extern void *memset(void *, s32, u32);
extern void select_begin_mode();
extern void lobby_packet_send(s32, s32, void *, s32);
extern void menu_pages_setup_play(void);
extern void menu_pages_forget(void);
extern void lobby_disconnect_poll();
extern void lobby_reply_wait_then(void (*)(void));
extern void challenge_send_and_wait(void);
extern void waiting_game_begin(s32);
extern void waiting_game_fade(void);
extern void waiting_game_start(void);
extern void room_reply_start(void);
extern void room_reply_wait();
extern void waiting_game_quit(void);
extern void waiting_game_quit_do();
extern void waiting_game_leave_room(void);
extern void waiting_game_back_to_lobby();
extern void lobby_back_from_room(void);
extern void lobby_back_record_ask();
extern void match_stage_of_seed(void);
extern void match_timed_out();
extern void match_wait_count(void);

/* 0x350150 */
void challenge_send_and_wait(void) {
    B_343880 b;
    u32 v;
    s32 k = g_network_area == 0 ? g_own_level_free : g_own_level;
    v = 0;
    v += (u8)k;
    v <<= 8;
    v += D_01DFBEA9;
    v <<= 8;
    v += D_01DFBEA8;
    g_room = g_lobby_packet;
    memset(&b, 0, 0x54);
    b.a = g_room;
    strcpy(b.b, D_004050C0);
    b.v = v;
    strcpy(b.c, D_004050C0);
    g_network_side = 0;
    g_network_rival_side = 1;
    scePrintf(D_004050D0);
    lobby_packet_send(g_lobby_socket, 0x1120, &b, 0x54);
    lobby_reply_wait_then(waiting_game_fade);
}

/* 0x350360 */
void waiting_game_begin(s32 arg0) {
    g_paused = 0;
    tasks_clear();
    g_network_draw_tasks = 0;
    D_01DFBEB4 = 0;
    D_01DFBEB8 = 0;
    game_reset();
    D_01DFBDC8 = 0;
    heap_reset();
    files_forget_all();
    g_fade_level = 0;
    side_join(arg0);
    g_credits_hidden |= 2;
    task_set_next((s8 *)select_begin_mode);
}

/* 0x3503F0 */
void waiting_game_fade(void) {
    network_fade_out_then((s8 *)waiting_game_start);
}

/* 0x350400 */
void waiting_game_start(void) {
    g_network_state = 0x10000;
    D_01DDFE48 = 0;
    D_01DDFE40 = 0;
    g_credits_hidden |= 2;
    game_mode = 0xE;
    menu_pages_forget();
    menu_page_load(0, 9);
    menu_pages_setup_play();
    waiting_game_begin(0);
}

/* 0x3504B0 */
void room_reply_start(void) {
    network_draw_tasks_end();
    g_task_wait = 0x4B0;
    task_set_next((s8 *)room_reply_wait);
}

/* 0x3505C0 */
void waiting_game_quit(void) {
    g_network_state = 0x100;
    D_01DDFE50 = 0;
    task_set_next((s8 *)waiting_game_quit_do);
}

/* 0x3506E0 */
void waiting_game_leave_room(void) {
    task_set_with_next((s8 *)lobby_disconnect_poll, (s8 *)waiting_game_back_to_lobby);
}

/* 0x3507F0 */
void lobby_back_from_room(void) {
    task_set_with_next((s8 *)lobby_disconnect_poll, (s8 *)lobby_back_record_ask);
}

/* 0x350D10 */
void match_stage_of_seed(void) {
    D_009BD9B0 = 1;
    if (g_game_settings == 1) {
        g_stage_loaded = g_match_seed % 7;
    } else {
        g_stage_loaded = g_match_seed % 17;
    }
}

/* 0x350DC0 */
void match_wait_count(void) {
    u16 temp_a0;

    temp_a0 = g_texture_reads_count + 1;
    g_texture_reads_count = temp_a0;
    if ((temp_a0 & 0xFFFF) >= 0x708) {
        task_set_next((s8 *)match_timed_out);
    }
}

/* 0x350FF0 */
s32 match_team_receive(void) {
    u8 b[8];
    s32 j;
    u8 t;
    match_wait_count();
    if (func_002ED2F0(b, 8, &j, &t) && (t != g_network_side)) {
        scePrintf(D_00405430, b[0], b[1], b[2], b[3], b[4], b[5]);
        teams[g_network_rival_side].on_floor = 0;
        if (D_0092F35A == 1) {
            (*(teams + g_network_rival_side)).members = 1;
            teams[g_network_rival_side].m[0].a = 0;
            teams[g_network_rival_side].m[1].a = 0;
            (*(teams + g_network_rival_side)).m[2].a = 0;
            teams[g_network_rival_side].m[0].chr = b[0] & 0x3F;
            teams[g_network_rival_side].m[2].chr = (teams[g_network_rival_side].m[1].chr = b[0] & 0x3F);
            teams[g_network_rival_side].m[0].col = b[3] & 0xF;
            teams[g_network_rival_side].m[1].col = b[3] & 0xF;
            teams[g_network_rival_side].m[2].col = b[3] & 0xF;
            teams[g_network_rival_side].m[0].x = 0;
            teams[g_network_rival_side].m[1].x = 0;
            teams[g_network_rival_side].m[2].x = 0;
        } else {
            teams[g_network_rival_side].members = 3;
            teams[g_network_rival_side].m[0].a = 0;
            teams[g_network_rival_side].m[1].a = 0;
            teams[g_network_rival_side].m[2].a = 0;
            (*(teams + g_network_rival_side)).m[0].chr = b[0] & 0x3F;
            (*(g_network_rival_side + teams)).m[1].chr = b[1] & 0x3F;
            (*(g_network_rival_side + teams)).m[2].chr = b[2] & 0x3F;
            teams[g_network_rival_side].m[0].col = b[3] & 0xF;
            teams[g_network_rival_side].m[1].col = b[4] & 0xF;
            (*(g_network_rival_side + teams)).m[2].col = b[5] & 0xF;
            (*(g_network_rival_side + teams)).m[0].x = 0;
            (*(teams + g_network_rival_side)).m[1].x = 0;
            teams[g_network_rival_side].m[2].x = 0;
        }
        return 1;
    }
    return 0;
}
