/* 0x343000-0x343FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s8 p[0x44];
    s8 name[0x8C];
    s32 v;
    s8 q[0x29C];
} B_3437A0;
typedef struct {
    s32 a;
    s8 b[8];
    s32 v;
    s32 q;
    s8 c[0x40];
} B_343880;

extern s32 g_room;
extern s32 g_fade_level;
extern s32 g_lobby_socket;
extern s32 g_network_slide;
extern s32 g_network_area;
extern s32 g_lobby_packet;
extern s8 D_004050C0[];
extern s8 D_004050D0[];
extern s8 g_own_name[];
extern u8 g_network_rival_side;
extern u8 g_network_side;
extern u8 g_own_level_free;
extern u8 g_own_level;
extern u8 D_01DE4308;
extern u8 D_01DFBEA8;
extern u8 D_01DFBEA9;
extern u8 D_01DFBEAA;

extern s32 scePrintf(s8 *, ...);
extern s8 *strcpy(s8 *, s8 *);
extern void *memset(void *, s32, u32);
extern void task_set_with_next(s32, s32);
extern void lobby_packet_send(s32, s32, void *, s32);
extern void network_fade_in_step();
extern void network_fade_in_then(s32);
extern void network_fade_out_step();
extern void network_fade_out_then(s32);
extern void network_fade_out_slow_step();
extern void network_fade_out_slow_then(s32);
extern void lobby_room_create_reply(void);
extern void lobby_challenge_reply(void);

/* 0x343510 */
void network_fade_in_then(s32 arg0) {
    g_network_slide = 0x28;
    g_fade_level = 0x3F800000;
    task_set_with_next((s32)network_fade_in_step, arg0);
}

/* 0x343630 */
void network_fade_out_then(s32 arg0) {
    g_network_slide = 0;
    g_fade_level = 0;
    task_set_with_next((s32)network_fade_out_step, arg0);
}

/* 0x3436E0 */
void network_fade_out_slow_then(s32 arg0) {
    g_network_slide = 0;
    g_fade_level = 0;
    task_set_with_next((s32)network_fade_out_slow_step, arg0);
}

/* 0x3437A0 */
void lobby_room_create_reply(void) {
    B_3437A0 b;
    s32 v;
    u8 k = g_network_area == 0 ? g_own_level_free : g_own_level;
    memset(&b, 0, 0x37C);
    v = 0;
    v += D_01DFBEAA;
    v <<= 8;
    v += k;
    v <<= 8;
    v += D_01DFBEA9;
    v <<= 8;
    v += D_01DFBEA8;
    b.a = 1;
    b.b = 0;
    b.c = 0;
    D_01DE4308 = D_01DFBEA8;
    b.v = v;
    strcpy(b.name, g_own_name);
    lobby_packet_send(g_lobby_socket, 0x1110, &b, 0x37C);
}

/* 0x343880 */
void lobby_challenge_reply(void) {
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
}
