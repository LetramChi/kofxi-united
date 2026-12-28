/* 0x351000-0x351FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 on;
    u8 chr;
    u8 q2;
    u8 q3;
    u8 e[12];
    s8 z[2];
    s8 r[14];
} M_351420;
typedef struct {
    s8 q[0x28];
    u8 ord[3];
    s8 q2[0x121];
    M_351420 m[7];
    s8 r[0x1C];
} T_351420;

extern T_351420 teams[];
extern u8 g_network_rival_side;
extern u8 g_network_side;
extern u8 D_009E94A0;
extern volatile u16 g_task_count;

extern s32 func_002ED2F0(void *, s32, void *, void *);
extern s32 func_002ED460(s32, s32);
extern s32 match_order_receive(void);
extern s32 program_change_wait_step(void);
extern void match_wait_count(void);
extern void match_loaded_send(void);
extern void match_loaded_receive();
extern void task_set_next(s8 *);

/* 0x351420 */
s32 match_order_receive(void) {
    u8 b[4];
    u8 who;
    s32 s;
    match_wait_count();
    if (func_002ED2F0(b, 4, &s, &who) && who != g_network_side) {
        teams[g_network_rival_side].ord[0] = b[0];
        teams[g_network_rival_side].ord[1] = b[1];
        teams[g_network_rival_side].ord[2] = b[2];
        teams[g_network_rival_side].m[b[0]].z[0] = 0;
        teams[g_network_rival_side].m[b[1]].z[0] = 1;
        teams[g_network_rival_side].m[b[2]].z[0] = 2;
        return 1;
    }
    return 0;
}

/* 0x351970 */
void match_loaded_send(void) {
    u8 sp1C[4];

    match_wait_count();
    sp1C[0] = D_009E94A0;
    if (func_002ED460((s32)sp1C, 4) != 0) {
        task_set_next((s8 *)match_loaded_receive);
    }
}

/* 0x351FA0 */
s32 program_change_wait_step(void) {
    g_task_count--;
    return !g_task_count;
}
