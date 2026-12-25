/* 0x1A5000-0x1A5FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct BLK_1A54F0 {
    struct BLK_1A54F0 *prev;
    struct BLK_1A54F0 *next;
    u32 at;
    s32 st;
    u32 n;
} BLK_1A54F0;
typedef struct {
    BLK_1A54F0 *b;
    s32 k;
} HP_1A54F0;

extern HP_1A54F0 D_009EB8A4[];

extern BLK_1A54F0 *func_001A49D0(void);
extern void *syReallocMulti(s32 *, void *, u32);

/* 0x1A54F0 */
void *syReallocMulti(s32 *h, void *p, u32 n) {
    BLK_1A54F0 *e = D_009EB8A4[*h].b;
    BLK_1A54F0 *f;
    u32 k;
    if (n & 0x3F) {
        n = (n + 0x40) & (~0x3F);
    }
    for (; e; e = e->next) {
        if (e->at == ((u32)p)) {
            if (e->n == n) {
                return p;
            }
            if (e->n > n) {
                k = e->n - n;
                if (e->next->st == 1) {
                    e->next->at -= k;
                    e->next->n += k;
                } else {
                    f = func_001A49D0();
                    f->st = 1;
                    f->n = k;
                    f->at = e->at + n;
                    f->next = e->next;
                    f->prev = e;
                    if (e->next) {
                        e->next->prev = f;
                    }
                    e->next = f;
                }
                e->n = n;
                return p;
            }
            k = n - e->n;
            if (e->next->st == 1) {
                if (e->next->n < k) {
                    return 0;
                }
                if (e->next->n == k) {
                    e->next->st = 0;
                    e->next->next->prev = e;
                    e->next = e->next->next;
                } else {
                    e->next->at += k;
                    e->next->n -= k;
                }
                e->n = n;
                return p;
            }
            return 0;
        }
    }
    *((s32 *)1) = 1;
}
