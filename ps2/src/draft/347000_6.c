/* 0x347000-0x347FFF, part 6: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[96];
} R_347EA0;

extern R_347EA0 *g_lobby_ids;
extern s32 g_lobby_socket;
extern s32 g_network_cursor;
extern s32 g_task_shared;

extern u16 pads_pressed(s32, s32, s32);
extern void *memcpy(void *, void *, u32);
extern void *memset(void *, s32, u32);
extern void sound_play(s32, s32);
extern void lobby_packet_send(s32, s32, void *, s32);
extern void lobby_reply_wait_then(void (*)(void));
extern void lobby_ids_ask_again(void);
extern void lobby_id_menu_open(void);
extern void lobby_id_delete_answer(void);
extern void task_set_next(void (*)(void));

/* 0x347EA0 */
void lobby_id_delete_answer(void) {
    s8 b[32];
    s32 n;
    u16 k = pads_pressed(3, 0, 0);
    if (k & 0xA0) {
        sound_play(0x125, 0);
        g_network_cursor = !g_network_cursor;
    }
    if (k & 0x2000) {
        if (g_network_cursor == 0) {
            sound_play(0x126, 0);
            n = g_task_shared;
            memset(b, 0, 32);
            memcpy(b, &g_lobby_ids[n - 5], 32);
            lobby_packet_send(g_lobby_socket, 0x4230, b, 32);
            lobby_reply_wait_then(lobby_ids_ask_again);
        } else {
            sound_play(0x13E, 0);
            task_set_next(lobby_id_menu_open);
        }
    }
}
