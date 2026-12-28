/* 0x1A4000-0x1A4FFF, part 6: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct N_1A4F20 {
    struct N_1A4F20 *prev;
    struct N_1A4F20 *next;
    s32 ptr;
    s32 st;
    u32 size;
} N_1A4F20;
typedef struct {
    s32 on;
    N_1A4F20 *p;
} H_1A4F20;

extern N_1A4F20 *g_heap_first;

extern N_1A4F20 *heap_node_new(void);
extern s32 heap_block_shrink(s32, u32);

/* 0x1A4F20 */
s32 heap_block_shrink(s32 a, u32 n) {
    N_1A4F20 *p = g_heap_first;
    N_1A4F20 *q;
    u32 d;
    if (n & 0x3F) {
        n = (n + 0x40) & ~0x3F;
    }
    while (p) {
        if (p->ptr == a) {
            if (p->size == n) {
                return a;
            }
            if (n < p->size) {
                d = p->size - n;
                if (p->next->st == 1) {
                    p->next->ptr -= d;
                    p->next->size += d;
                } else {
                    q = heap_node_new();
                    q->st = 1;
                    q->size = d;
                    q->ptr = p->ptr + n;
                    q->next = p->next;
                    q->prev = p;
                    if (p->next) {
                        p->next->prev = q;
                    }
                    p->next = q;
                }
                p->size = n;
                return a;
            }
            d = n - p->size;
            if (p->next->st == 1) {
                if (p->next->size < d) {
                    return 0;
                }
                if (p->next->size == d) {
                    p->next->st = 0;
                    p->next->next->prev = p;
                    p->next = p->next->next;
                } else {
                    p->next->ptr += d;
                    p->next->size -= d;
                }
                p->size = n;
                return a;
            }
            return 0;
        }
        p = p->next;
    }
    return 0;
}
