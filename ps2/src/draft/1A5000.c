/* 0x1A5000-0x1A5FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct N_1A5130 {
    struct N_1A5130 *prev;
    struct N_1A5130 *next;
    s32 ptr;
    s32 st;
    u32 size;
} N_1A5130;
typedef struct {
    s32 on;
    N_1A5130 *p;
} H_1A5130;

extern H_1A5130 D_009EB8A0[];
extern s32 D_009EB7F8;
extern s8 *g_heap_first;
extern s8 D_009EB800[];
extern s8 D_009EB850[];
extern s8 D_009EB8A4[];

extern N_1A5130 *heap_node_new(void);
extern void heap_multi_stat(s32 *, s32 *, u32 *);
extern void heap_multi_clear(void);
extern void syMallocMultiCreate(s32 *, s32, u32);
extern void syMallocStat(s32 *, u32 *);

/* 0x1A50C0 */
void syMallocStat(s32 *arg0, u32 *arg1) {
    u32 temp_a2;
    s8 *var_t0;

    var_t0 = g_heap_first;
    *arg0 = 0;
    *arg1 = 0;
    if (var_t0 != NULL) {
        do {
            if (FIELD(var_t0, s32, 0xC) == 1) {
                *arg0 += FIELD(var_t0, s32, 0x10);
                temp_a2 = FIELD(var_t0, s32, 0x10);
                if ((u32)*arg1 < temp_a2) {
                    *arg1 = temp_a2;
                }
            }
            var_t0 = FIELD(var_t0, s8 *, 4);
        } while (var_t0 != NULL);
    }
}

/* 0x1A5130 */
void syMallocMultiCreate(s32 *h, s32 base, u32 n) {
    N_1A5130 *q;
    s32 i = 0;
    if (n & 0x3F) {
        n = (n + 0x40) & ~0x3F;
    }
    for (; i < 10; i++) {
        if (D_009EB8A0[i].on == 0) {
            D_009EB8A0[i].on = 1;
            *h = i;
            D_009EB8A0[i].p = heap_node_new();
            q = D_009EB8A0[i].p;
            q->prev = 0;
            q->next = 0;
            q->ptr = base;
            q->st = 1;
            q->size = n;
            return;
        }
    }
}

/* 0x1A51F0 */
void heap_multi_stat(s32 *arg0, s32 *arg1, u32 *arg2) {
    u32 temp_a0;
    s8 *var_t0;

    var_t0 = (s8 *)(*(s32 *)(D_009EB8A4 + (*arg0 * 8)));
    *arg1 = 0;
    *arg2 = 0;
    if (var_t0 != NULL) {
        do {
            if (FIELD(var_t0, s32, 0xC) == 1) {
                *arg1 += FIELD(var_t0, s32, 0x10);
                temp_a0 = FIELD(var_t0, u32, 0x10);
                if ((u32)*arg2 < temp_a0) {
                    *arg2 = temp_a0;
                }
            }
            var_t0 = FIELD(var_t0, s8 *, 4);
        } while (var_t0 != NULL);
    }
}

/* 0x1A5870 */
void heap_multi_clear(void) {
    s32 var_a2;
    s8 *var_a1;
    s8 *var_a0;

    D_009EB7F8 = 0;
    var_a2 = 0;
    var_a1 = D_009EB850;
    var_a0 = D_009EB800;
    do {
        FIELD(var_a1, s32, 0) = 0;
        var_a2 += 5;
        FIELD(var_a0, s32, 0) = 0;
        FIELD(var_a1, s32, 4) = 0;
        FIELD(var_a0, s32, 4) = 0;
        FIELD(var_a1, s32, 8) = 0;
        FIELD(var_a0, s32, 8) = 0;
        FIELD(var_a1, s32, 0xC) = 0;
        FIELD(var_a0, s32, 0xC) = 0;
        FIELD(var_a1, s32, 0x10) = 0;
        FIELD(var_a0, s32, 0x10) = 0;
        var_a1 += 0x14;
        var_a0 += 0x14;
    } while (var_a2 < 0x14);
}
