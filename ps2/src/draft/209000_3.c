/* 0x209000-0x209FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s16 D_003EF970[];
extern s32 *g_network_draw_tasks[];
extern s8 D_003EF830[];
extern s8 D_01C09C00[];
extern s8 D_01C09C10[];
extern u16 g_task_count;

extern s32 *task_start(s32, void *, s32, s32, s32);
extern void network_draw_task_set(s32, s32);
extern void network_login_wait(void);
extern void network_relogin_wait(void);
extern void network_login_poll(void);
extern void func_0021F1C8(void *, void *, void *);
extern void func_0021FB60(void *, void *, void *);
extern void task_set_next(void (*)(void));

/* 0x2099E0 */
void network_draw_task_set(s32 a, s32 i) {
    s32 **p = &g_network_draw_tasks[i];
    if (*p) {
        (*p)[2] = a;
        return;
    }
    *p = task_start(a, D_003EF970, 0, 0, 0);
}

/* 0x209A40 */
void network_login_wait(void) {
    (*(volatile u16 *)(s32)&g_task_count)--;
    if (*(volatile u16 *)(s32)&g_task_count == 0) {
        func_0021F1C8(D_003EF830, D_01C09C10, D_01C09C00);
        task_set_next(network_login_poll);
        network_login_poll();
    }
}

/* 0x209B00 */
void network_relogin_wait(void) {
    (*(volatile u16 *)(s32)&g_task_count)--;
    if (*(volatile u16 *)(s32)&g_task_count == 0) {
        func_0021FB60(D_003EF830, D_01C09C10, D_01C09C00);
        task_set_next(network_login_poll);
        network_login_poll();
    }
}
