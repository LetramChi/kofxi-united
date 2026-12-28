/* 0x350000-0x350FFF, part 5: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 g_room;
extern s32 g_lobby_socket;
extern s32 g_match_seed;
extern s8 D_00405300[];
extern s8 D_00405398[];
extern u8 g_network_side;

extern s32 scePrintf(s8 *);
extern s32 lobby_packet_send(s32, s32, s32 *, s32);
extern s32 func_002ED460(s32 *, s32);
extern s32 lobby_reply_wait_then(s8 *);
extern s32 match_seed_receive();
extern s32 memset(s32 *, s32, s32);
extern s32 rand();
extern s32 task_set_next(s32 (*)());
extern void room_leave_send(void);
extern void room_leave_reply_wait();
extern void match_ready_send(void);
extern void match_ready_reply_wait();
extern void match_seed_send(void);

/* 0x350740 */
void room_leave_send(void) {
    s32 sp1C;

    memset(&sp1C, 0, 4);
    sp1C = g_room;
    lobby_packet_send(g_lobby_socket, 0x1150, &sp1C, 4);
    scePrintf(D_00405300);
    lobby_reply_wait_then((s8 *)room_leave_reply_wait);
}

/* 0x3508E0 */
void match_ready_send(void) {
    s32 sp1C;

    memset(&sp1C, 0, 4);
    sp1C = g_room;
    lobby_packet_send(g_lobby_socket, 0x1210, &sp1C, 4);
    lobby_reply_wait_then((s8 *)match_ready_reply_wait);
}

/* 0x350BA0 */
void match_seed_send(void) {
    scePrintf(D_00405398);
    if (g_network_side != 0) {
        task_set_next(match_seed_receive);
        match_seed_receive();
        return;
    }
    g_match_seed = rand();
    if (func_002ED460(&g_match_seed, 4) != 0) {
        task_set_next(match_seed_receive);
        match_seed_receive();
    }
}
