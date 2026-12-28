/* 0x351000-0x351FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 p[4];
    u8 b4;
    u8 b5;
    u8 b6;
    s8 q[0x19];
} M2_351510;
typedef struct {
    s8 p[0x14C];
    M2_351510 m[7];
    s8 r[0x1C];
} TT_351510;

extern TT_351510 teams[];
extern s16 g_task_count;
extern s32 g_network_socket;
extern s32 g_network_interface;
extern s32 D_003D41E0;
extern s32 D_01DFBDC0;
extern s32 g_task_shared;
extern s8 D_00405470[];
extern s8 D_009BDB51[];
extern u8 g_network_rival_side;
extern u8 g_network_side;
extern u8 D_009E9498;

extern s32 scePrintf(s8 *, u8);
extern s32 func_00224C60(s32, s32, s32);
extern s32 func_002ED2F0(u8 *, s32, s8 *, u8 *);
extern s32 func_002ED460(u8 *, s32);
extern s32 texture_reads_forget();
extern s32 match_wait_count();
extern s32 match_leader_send(void);
extern s32 match_quote_buttons(void);
extern s32 task_set_next(s8 *);
extern void match_same_colors_change(void);
extern void match_loaded_wait_start(s32);
extern void match_loaded_send();
extern void match_loaded_receive(void);
extern void match_sync_start();
extern void match_reopen_socket(void);
extern void match_reopen_socket_wait();
extern void program_change_wait_set(void);

/* 0x351290 */
s32 match_leader_send(void) {
    u8 sp1C[4];

    match_wait_count();
    sp1C[0] = *(u8 *)(D_009BDB51 + (g_network_side * 0x248));
    scePrintf(D_00405470, g_network_side);
    return func_002ED460(sp1C, 4) != 0;
}

/* 0x351510 */
void match_same_colors_change(void) {
    s32 i;
    s32 j;
    TT_351510 *b = g_network_side + teams;
    TT_351510 *a = teams + g_network_rival_side;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (((a->m[i].b4 == b->m[j].b4) && (a->m[i].b5 < 12)) && (a->m[i].b5 == b->m[j].b5)) {
                a->m[i].b5 ^= 1;
                a->m[i].b6 ^= 1;
            }
        }
    }
}

/* 0x351940 */
void match_loaded_wait_start(s32 arg0) {
    g_task_shared = arg0;
    texture_reads_forget();
    task_set_next((s8 *)match_loaded_send);
}

/* 0x3519C0 */
void match_loaded_receive(void) {
    u8 sp1F;
    u8 sp18[4];
    s32 sp14;

    match_wait_count();
    if ((func_002ED2F0(sp18, 4, &sp14, &sp1F) != 0) && (sp1F != g_network_side)) {
        D_009E9498 = sp18[0];
        if ((s32)sp18[0] < 0x63) {
            D_009E9498 = (sp18[0] & 0xFF) + 1;
        }
        task_set_next((s8 *)match_sync_start);
    }
}

/* 0x351C80 */
s32 match_quote_buttons(void) {
    return D_01DFBDC0;
}

/* 0x351EE0 */
void match_reopen_socket(void) {
    func_00224C60(g_network_socket, g_network_interface, D_003D41E0);
    task_set_next((s8 *)match_reopen_socket_wait);
}

/* 0x351F90 */
void program_change_wait_set(void) {
    g_task_count = 0x1E;
}
