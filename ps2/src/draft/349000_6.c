/* 0x349000-0x349FFF, part 6: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 g_lobby_ids;
extern s32 g_network_cursor;
extern s32 g_task_shared;
extern s32 D_01DFBE88;
extern s8 g_refused_list[];
extern s8 g_friends_list[];
extern u16 g_task_wait;

extern s32 network_draw_task_end(s32);
extern s32 memcpy(s8 *, s32, s32);
extern s32 task_set_next(s8 *);
extern void friends_list_show();
extern void friends_add_do(void);

/* 0x349F60 */
void friends_add_do(void) {
    network_draw_task_end(1);
    g_network_cursor = (s32)g_task_wait;
    switch (D_01DFBE88) {
    case 1:
        memcpy(g_friends_list + (g_task_wait * 0x22), g_lobby_ids + 0x220, 0x20);
        break;
    case 2:
        memcpy(g_refused_list + (g_task_wait * 0x22), g_lobby_ids + 0x220, 0x20);
        break;
    default:
        g_network_cursor = 0;
        g_task_shared = 0;
        D_01DFBE88 = 0;
        break;
    }
    task_set_next((s8 *)friends_list_show);
}
