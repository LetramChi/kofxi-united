/* 0x34C000-0x34CFFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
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
extern u32 g_lobby_id;

extern void lobby_packet_send(s32, s32, void *, s16);
extern void lobby_reply_wait_then(void (*)(void));
extern void own_ranking_read(s8, s32, void *);
extern void own_ranking_received_1(void);
extern void own_ranking_received_2(void);

/* 0x34CB90 */
void own_ranking_received_1(void) {
    N_312490 b;
    own_ranking_read(0, (u32)((J_34CB30 *)((u32)(&g_lobby_packet)))->n, ((J_34CB30 *)((u32)(&g_lobby_packet)))->d);
    b.a = g_lobby_id;
    b.c = 0;
    b.b = 110;
    g_lobby_id = g_lobby_id;
    b.d = 1;
    lobby_packet_send(g_lobby_socket, 0x3530, &b, 16);
    lobby_reply_wait_then(own_ranking_received_2);
}
