/* 0x34C000-0x34CFFF, part 6: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 g_lobby_packet[];

extern void network_draw_task_set(void (*)(void), s32);
extern void network_slide_in_then(void (*)(void));
extern void own_ranking_draw(void);
extern void own_ranking_read(s32, s32, s32);
extern void own_ranking_received_3(void);
extern void own_ranking_input(void);

/* 0x34CC70 */
void own_ranking_received_3(void) {
    own_ranking_read(2, *(s32 *)((s32)g_lobby_packet + 4), (s32)g_lobby_packet + 16);
    network_draw_task_set(own_ranking_draw, 1);
    network_slide_in_then(own_ranking_input);
}
