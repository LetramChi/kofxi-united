/* 0x34C000-0x34CFFF, part 8: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 a;
    s32 b;
    s32 c;
} PG_33F2C0;
typedef struct {
    s8 n[0x1A];
    s8 m[0x1A];
    s8 r[0xA4];
} I_34CF90;
typedef struct {
    s32 a;
    s32 n;
    s8 q[0x98];
    I_34CF90 it[1];
} J_34CF90;
typedef struct {
    u8 a;
    s8 n[0x21];
    s8 m[0x22];
    s8 u[0x42];
    s8 v[0x42];
} Z_34CF90;

extern J_34CF90 g_lobby_packet;
extern Z_34CF90 *g_history;
extern s32 g_lobby_socket;
extern s32 g_network_page;

extern void *memcpy(void *, void *, u32);
extern void *memset(void *, s32, u32);
extern void glyphs_from_ascii(s8 *, s8 *);
extern void lobby_packet_send(s32, s32, void *, s32);
extern void lobby_reply_wait_then(void (*)(void));
extern void history_received_1(void);
extern void history_received_2(void);

/* 0x34CF90 */
void history_received_1(void) {
    PG_33F2C0 b;
    u16 i;
    s8 *p;
    J_34CF90 *j = (J_34CF90 *)(s32)&g_lobby_packet;
    if (j->n) {
        for (i = 0; i < j->n; i++) {
            g_history[i].a = 0xFF;
            p = j->it[i].n;
            memcpy(g_history[i].n, p, 16);
            g_history[i].n[15] = 0;
            memcpy(g_history[i].m, p + 0x1A, 16);
            g_history[i].m[15] = 0;
            glyphs_from_ascii(g_history[i].u, g_history[i].n);
            glyphs_from_ascii(g_history[i].v, g_history[i].m);
        }
    }
    memset(&b, 0, 12);
    b.a = 0;
    b.b = g_network_page * 20 + 11;
    b.c = 10;
    lobby_packet_send(g_lobby_socket, 0x1410, &b, 12);
    lobby_reply_wait_then(history_received_2);
}
