/* 0x351000-0x351FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 a;
    u8 b[0x247];
} P_351300;
typedef struct {
    u8 on;
    u8 chr;
    u8 q2;
    u8 q3;
    u8 e[6];
    s8 z[2];
    s8 r[20];
} M_350E10;
typedef struct {
    s8 q[0x28];
    u8 ord[3];
    s8 q2[0x121];
    M_350E10 m[7];
    s8 r[0x1C];
} T_350E10;

extern P_351300 D_009BDB51[];
extern T_350E10 teams[];
extern s16 g_texture_reads_count;
extern s32 D_009BDB94;
extern s32 D_009BDDDC;
extern s32 g_network_state;
extern s32 D_01DDFE58;
extern s32 D_01DDFE60;
extern s32 g_match_seed;
extern s8 *g_task_shared;
extern s8 D_00405490[];
extern s8 D_009E95A0;
extern s8 D_01DE4340;
extern u16 g_task_count;
extern u8 g_network_rival_side;
extern u8 g_network_side;
extern u8 D_01DE4338;

extern s32 func_002ED2F0(u8 *, s32, s32 *, u8 *);
extern s32 func_002ED460(void *, s32);
extern s32 func_002EDA40(s32 *, s32 *);
extern s32 match_leader_receive(void);
extern s32 match_order_send(void);
extern s8 *memset(s8 *, s32, s32);
extern void scePrintf(s8 *, ...);
extern void game_srand(s64);
extern void network_failure(s16);
extern void match_wait_count(void);
extern void match_sync_wait(void);
extern void task_set_next(s8 *);

/* 0x351300 */
s32 match_leader_receive(void) {
    u8 from;
    u8 b[4];
    s32 n;
    match_wait_count();
    if (func_002ED2F0(b, 4, &n, &from) && from != g_network_side) {
        D_009BDB51[g_network_rival_side].a = b[0];
        return 1;
    }
    return 0;
}

/* 0x351390 */
s32 match_order_send(void) {
    u8 b[4];
    match_wait_count();
    b[0] = teams[g_network_side].ord[0];
    b[1] = teams[g_network_side].ord[1];
    b[2] = teams[g_network_side].ord[2];
    scePrintf(D_00405490);
    return func_002ED460(b, 4) != 0;
}

/* 0x351BB0 */
void match_sync_wait(void) {
    if (func_002EDA40(&D_01DDFE60, &D_01DDFE58) == 7) {
        g_network_state = 0xFF000000;
        game_srand((s64)g_match_seed);
        g_texture_reads_count = 0;
        D_01DE4340 = 0;
        memset(&D_009E95A0, 0, 0x14);
        D_01DE4338 = 0xFF;
        D_009BDB94 = 0;
        D_009BDDDC = 0;
        task_set_next(g_task_shared);
        return;
    }
    g_task_count += 1;
    if ((s32)g_task_count >= 0x708) {
        network_failure(9);
    }
}
