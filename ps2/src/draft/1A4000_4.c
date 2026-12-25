/* 0x1A4000-0x1A4FFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct N_1A4C80 {
    struct N_1A4C80 *prev;
    struct N_1A4C80 *next;
    s32 ptr;
    s32 st;
    u32 size;
} N_1A4C80;
typedef struct {
    s32 on;
    N_1A4C80 *p;
} H_1A4C80;

extern N_1A4C80 *D_009EB8F0;

extern N_1A4C80 *func_001A49D0(void);
extern s32 func_001A4C80(u32);

/* 0x1A4C80 */
s32 func_001A4C80(u32 n) {
    N_1A4C80 *p = D_009EB8F0;
    N_1A4C80 *q;
    if (n & 0x3F) {
        n = (n + 0x40) & (~0x3F);
    }
    while (p->next) {
        p = p->next;
    }

    while (p) {
        if ((p->st == 1) && (p->size >= n)) {
            break;
        }
        p = p->prev;
    }

    if (p == 0) {
        return 0;
    }
    if (n < p->size) {
        q = func_001A49D0();
        q->st = 2;
        q->size = n;
        q->ptr = (((s32)p->size) - n) + p->ptr;
        q->next = p->next;
        q->prev = p;
        p->size -= n;
        if (p->next) {
            p->next->prev = q;
        }
        p->next = q;
    }
    return q->ptr;
}
