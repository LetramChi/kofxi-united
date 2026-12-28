/* 0x350000-0x350FFF, part 6: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 g_network_socket;
extern s32 g_network_interface;
extern s32 D_003D4630;
extern s32 g_network_state;
extern s8 D_003D4530[];
extern s8 D_003D4640[][32];
extern s8 D_00405360[];
extern s8 D_00405370[];
extern s8 D_01C0A020[];
extern s8 D_01DDFE58[];
extern s8 D_01DDFE60[];
extern u16 g_task_wait;
extern u8 g_network_side;

extern s32 scePrintf(s8 *, ...);
extern s32 game_strlen(s8 *);
extern s32 func_00221A58(s32);
extern s32 func_002245E8(s32);
extern s32 func_002EDA40(void *, void *);
extern void func_002EBE08(s32, void *, s32, s8, s8 *, s32, s32, s32);
extern void func_002F1618(void *);
extern void match_peer_connect(void);
extern void match_peer_connect_wait(void);
extern void task_set_next(void (*)(void));

/* 0x3509E0 */
void match_peer_connect(void) {
    u8 i;
    s32 n;
    if (func_00221A58(g_network_interface) == 4) {
        scePrintf(D_00405360, func_002EDA40(D_01DDFE60, D_01DDFE58));
        scePrintf(D_00405370, func_002245E8(g_network_socket));
        g_network_state = 0x1000000;
        func_002F1618(D_01C0A020);
        i = g_network_side;
        n = game_strlen(D_003D4640[i]);
        func_002EBE08(g_network_socket, D_003D4530, D_003D4630, i, D_003D4640[i], n, 0, 9999);
        g_task_wait = 1200;
        task_set_next(match_peer_connect_wait);
    }
}
