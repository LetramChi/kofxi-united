/* 0x34D000-0x34DFFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} N_312490;
typedef struct {
    s32 a;
    s32 b;
    s8 c[8];
} B_348740;
typedef struct {
    s32 on;
    s32 b;
    s8 name[32];
} R_348830;
typedef struct {
    s32 p[2];
    s32 b;
    s8 name[0x34];
    s32 v40;
    s8 r[0x100];
    s32 v;
    s8 q[0x3C];
} Y_348830;

extern R_348830 *g_lobby_areas;
extern s32 g_lobby_socket;
extern s32 D_01DDFE50;
extern s32 D_01DE42C0[];
extern s32 g_network_cursor;
extern s32 g_lobby_id;
extern s32 g_network_area;
extern s8 D_004050C0[];
extern s8 g_lobby_packet[];

extern s8 *strcpy(s8 *, s8 *);
extern u16 pads_pressed(s32, s32, s32);
extern void *memset(void *, s32, u32);
extern void sound_play(s32, s32);
extern void network_draw_task_set(void (*)(void), s32);
extern void lobby_packet_send(s32, s32, void *, s32);
extern void network_lists_clear(void);
extern void network_hook_none(void);
extern void lobby_reply_wait_then(void (*)(void));
extern void lobby_areas_ask(void);
extern void rematch_continue_answer(void);
extern void rematch_areas_ask(void);
extern void rematch_areas_received(void);
extern void rematch_room_server_set(void);
extern void task_set_next(void (*)(void));

/* 0x34D820 */
void rematch_continue_answer(void) {
    N_312490 b;
    u16 k = pads_pressed(3, 0, 0);
    if (k & 0xA0) {
        sound_play(0x125, 0);
        g_network_cursor = !g_network_cursor;
    }
    if (k & 0x2000) {
        memset(&b, 0, 16);
        b.a = g_lobby_id;
        b.c = 0;
        b.b = 2;
        b.d = 6;
        if (g_network_cursor) {
            sound_play(0x13E, 0);
        } else {
            sound_play(0x126, 0);
            D_01DDFE50 = 0;
        }
        network_draw_task_set(network_hook_none, 1);
        task_set_next(rematch_areas_ask);
    }
}

/* 0x34D980 */
void rematch_areas_received(void) {
    B_348740 b;
    Y_348830 *y = (Y_348830 *)g_lobby_packet;
    s32 i, n;
    network_lists_clear();
    for (i = 0; i < 6; i++) {
        D_01DE42C0[i] = -1;
    }
    n = y->p[1];
    for (i = 0; i < n; i++, y++) {
        s32 k = y->name[0] - '1';
        g_lobby_areas[k].on = 1;
        D_01DE42C0[k] = y->v;
        g_lobby_areas[k].b = y->b;
        strcpy(g_lobby_areas[k].name, y->name);
    }
    if (g_lobby_areas[g_network_area].on == 0) {
        task_set_next(lobby_areas_ask);
        return;
    }
    memset(&b, 0, 16);
    b.a = g_lobby_areas[g_network_area].b;
    b.b = g_lobby_id;
    strcpy(b.c, D_004050C0);
    g_lobby_id = g_lobby_areas[g_network_area].b;
    lobby_packet_send(g_lobby_socket, 0x3130, &b, 16);
    lobby_reply_wait_then(rematch_room_server_set);
}
