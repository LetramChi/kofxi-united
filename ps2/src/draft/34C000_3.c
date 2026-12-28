/* 0x34C000-0x34CFFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 g_network_state;
extern s8 *g_network_socket;
extern s8 *g_lobby_socket;
extern s8 *g_lobby_server;
extern s8 D_003D4420[];
extern s8 D_01DDFF88[];
extern s8 D_01DE21D0[];
extern s8 g_lobby_packet[];

extern s32 task_set_with_next(s8 *, s8 *);
extern s32 character_ranking_read(s32, s8 *);
extern s32 task_set_next(s8 *);
extern void lobby_connect_poll();
extern void character_ranking_received_2(void);
extern void character_ranking_input();
extern void history_connect(void);
extern void history_enter_send();

/* 0x34C9F0 */
void character_ranking_received_2(void) {
    s32 var_s1;
    s8 *var_s0;

    var_s1 = 0;
    var_s0 = g_lobby_packet;
    do {
        character_ranking_read(var_s1 + 0xA, var_s0 + 0x10);
        var_s1 += 1;
        var_s0 += 0x74;
    } while (var_s1 < 0xA);
    task_set_next((s8 *)character_ranking_input);
}

/* 0x34CDF0 */
void history_connect(void) {
    g_network_state = 0x100;
    g_lobby_socket = D_01DDFF88;
    g_lobby_server = D_003D4420;
    g_network_socket = D_01DE21D0;
    task_set_with_next((s8 *)lobby_connect_poll, (s8 *)history_enter_send);
}
