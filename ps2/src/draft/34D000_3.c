/* 0x34D000-0x34DFFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 g_lobby_id;
extern s32 g_lobby_packet;
extern s8 *g_network_socket;
extern s8 *g_lobby_socket;
extern s8 *g_lobby_server;
extern s8 D_003D4310[];
extern s8 D_01DDFF04[];
extern s8 D_01DE1158[];

extern void lobby_top_enter();
extern void history_back_to_lobby(void);
extern void rematch_entered(void);
extern void rematch_record_ask();
extern void task_set_next(s8 *);

/* 0x34D490 */
void history_back_to_lobby(void) {
    g_lobby_socket = D_01DDFF04;
    g_lobby_server = D_003D4310;
    g_network_socket = D_01DE1158;
    task_set_next((s8 *)lobby_top_enter);
}

/* 0x34D650 */
void rematch_entered(void) {
    g_lobby_id = g_lobby_packet;
    task_set_next((s8 *)rematch_record_ask);
}
