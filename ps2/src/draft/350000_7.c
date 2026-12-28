/* 0x350000-0x350FFF, part 7: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_003D9650;
extern s8 D_00405380[];
extern s8 D_01DDFE58[];
extern s8 D_01DDFE60[];
extern u16 g_task_wait;

extern s32 scePrintf(s8 *, s32);
extern s32 func_002EDA40(s8 *, s8 *);
extern s32 network_failure();
extern s32 task_set_next(s8 *);
extern void match_peer_connect_wait(void);
extern void match_seed_send();

/* 0x350AF0 */
void match_peer_connect_wait(void) {
    s32 temp_v0;

    temp_v0 = func_002EDA40(D_01DDFE60, D_01DDFE58);
    if (temp_v0 == 5) {
        g_task_wait = 0x4B0;
        task_set_next((s8 *)match_seed_send);
    }
    if (temp_v0 != D_003D9650) {
        scePrintf(D_00405380, temp_v0);
        D_003D9650 = temp_v0;
    }
    g_task_wait = (g_task_wait - 1);
    if (g_task_wait == 0) {
        network_failure(9);
    }
}
