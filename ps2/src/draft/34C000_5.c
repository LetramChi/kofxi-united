/* 0x34C000-0x34CFFF, part 5: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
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
    s32 n;
    s8 q[8];
    s8 d[1];
} J_34CB30;

extern J_34CB30 g_lobby_packet;
extern s32 g_lobby_socket;
extern s32 g_lobby_id;

extern void lobby_packet_send(s32, s32, void *, s32);
extern void lobby_reply_wait_then(void (*)(void));
extern void own_ranking_read(s32, s32, void *);
extern void own_ranking_received_2(void);
extern void own_ranking_received_3(void);

/* 0x34CC00 */
void own_ranking_received_2(void) {
    N_312490 b;
    own_ranking_read(1, (u32)((J_34CB30 *)((s32)(&g_lobby_packet)))->n, ((J_34CB30 *)((s32)(&g_lobby_packet)))->d);
    b.a = g_lobby_id;
    b.b = 120;
    b.d = 1;
    b.c = 0;
    lobby_packet_send(g_lobby_socket, 0x3530, &b, 16);
    lobby_reply_wait_then(own_ranking_received_3);
}
