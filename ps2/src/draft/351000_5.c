/* 0x351000-0x351FFF, part 5: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 chr;
    u8 col;
    u8 r[30];
} M_3516E0;
typedef struct {
    u8 a[0x150];
    M_3516E0 m[3];
    u8 z[0x98];
} P_3516E0;
typedef struct {
    s32 head[2];
    s32 idx[4];
    u8 out[32];
    u8 in[32];
    u8 w[7];
    u8 who;
} WK_3516E0;
typedef struct {
    u32 n;
    s8 r[0x244];
} P_351C90;

extern P_3516E0 teams[];
extern P_351C90 D_009BDB94[];
extern s32 g_network_state;
extern s32 D_009E95A4;
extern s32 D_009E95A8;
extern s32 D_009E95AC;
extern s32 D_01DDFE50;
extern s32 D_01DFBDC0;
extern s32 g_task_shared;
extern s32 D_01DFBE88;
extern s8 D_004054C8[];
extern s8 D_004054D8[];
extern s8 D_004054E8[];
extern u32 D_009E95A0;
extern u32 D_01DFBE84;
extern u32 D_01DFBE8C;
extern u8 g_character_palettes[][2][16][32];
extern u8 D_009E7EE0[][32][32];
extern u8 g_network_rival_side;
extern u8 g_network_side;
extern u8 D_009E9498;
extern u8 D_009E94A0;
extern u8 g_own_level;
extern u8 g_rival_level;

extern s32 scePrintf(s8 *, ...);
extern s32 func_002ED2F0(void *, s32, void *, u8 *);
extern s32 func_002ED460(void *, s32);
extern u16 pad_read(s32, s32);
extern u8 sides_that_won(void);
extern void *memcpy(void *, void *, u32);
extern void leader_select_start(void);
extern void func_002ECCB0(void);
extern void match_wait_count(void);
extern void match_color_sets_exchange(void);
extern void match_end(void);
extern void match_reopen_socket(void);
extern void task_set_next(void (*)(void));

/* 0x3516E0 */
void match_color_sets_exchange(void) {
    P_3516E0 *me;
    s32 *p;
    u8 c;
    u32 n;
    s32 v;
    WK_3516E0 z;
    P_3516E0 *g;
    P_3516E0 *him;
    u32 k;
    s32 *r;
    match_wait_count();
    him = teams + g_network_side;
    me = teams + g_network_rival_side;
    if (g_task_shared) {
        v = 0;
        g = him;
        for (r = z.idx; v < 3; g = ((u8 *)g) + 32) {
            if (g->m[0].col >= 12) {
                *(r++) = v;
            }
            v++;
        }
        n = D_01DFBE84;
        v = z.idx[n >> 4];
        k = n & 15;
        c = him->m[v].col - 12;
        memcpy(z.in, ((c * 256) + (k * 16)) + (((u16 *)g_character_palettes) + (him->m[v].chr * 512)), 0x20);
        if (func_002ED460(z.in, 0x20)) {
            g_task_shared--;
            D_01DFBE84++;
        }
    }
    if (D_01DFBE88) {
        for (v = 0, p = z.idx; v < 3; v++) {
            if (me->m[v].col >= 12) {
                *(p++) = v;
            }
        }
        n = D_01DFBE8C;
        v = z.idx[n >> 4];
        k = n & 15;
        if (func_002ED2F0(z.out, 0x20, z.w, &z.who) && (z.who != g_network_side)) {
            memcpy(D_009E7EE0[v][k], z.out, 0x20);
            D_01DFBE88--;
            D_01DFBE8C++;
        }
    }
    if ((g_task_shared == 0) && (D_01DFBE88 == 0)) {
        task_set_next(leader_select_start);
    }
}

/* 0x351C90 */
void match_end(void) {
    u8 k = sides_that_won();
    D_01DFBDC0 = 0;
    if (k == 1) {
        D_01DFBDC0 = pad_read(0, 1);
    } else if (k == 2) {
        D_01DFBDC0 = pad_read(1, 1);
    }
    if (k) {
        if (k & (1 << g_network_side)) {
            D_01DDFE50 = 3;
        } else {
            D_01DDFE50 = 1;
        }
    } else {
        D_01DDFE50 = 2;
    }
    D_009E95A0 = (*(g_network_side + D_009BDB94)).n / 20000;
    if (D_01DDFE50 >= 3) {
        scePrintf(D_004054C8);
        D_009E95A4 = 100 - g_own_level;
        if (g_own_level < g_rival_level) {
            D_009E95A8 = g_rival_level - g_own_level;
        }
        if (D_009E94A0 < 10) {
            D_009E94A0++;
            D_009E95AC = D_009E94A0 * 3;
        } else {
            if (D_009E94A0 < 99) {
                D_009E94A0++;
            }
            D_009E95AC = 30;
        }
        D_009E9498 = D_009E94A0;
    } else if (D_01DDFE50 == 1) {
        scePrintf(D_004054D8);
        D_009E95A4 = -g_own_level;
        if (g_own_level > g_rival_level) {
            D_009E95A8 = -(g_own_level - g_rival_level);
        }
        D_009E94A0 = 0;
    } else {
        scePrintf(D_004054E8);
        D_009E9498 = 0;
    }
    g_network_state = 0x1000000;
    func_002ECCB0();
    task_set_next(match_reopen_socket);
}
