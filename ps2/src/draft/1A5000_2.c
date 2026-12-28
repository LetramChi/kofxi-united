/* 0x1A5000-0x1A5FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct N_1A5270 {
    struct N_1A5270 *prev;
    struct N_1A5270 *next;
    s32 ptr;
    s32 st;
    u32 size;
} N_1A5270;
typedef struct {
    s32 on;
    N_1A5270 *p;
} H_1A5270;
typedef struct BLK_1A5390 {
    struct BLK_1A5390 *prev;
    struct BLK_1A5390 *next;
    u32 at;
    s32 st;
    u32 n;
} BLK_1A5390;
typedef struct {
    BLK_1A5390 *b;
    s32 k;
} HP_1A5390;

extern HP_1A5390 D_009EB8A4[];
extern H_1A5270 D_009EB8A0[];
extern s8 D_003E69B0[];

extern N_1A5270 *heap_node_new(void);
extern s32 printf(s8 *, ...);
extern s32 syMallocMulti(s32 *, u32);
extern void heap_stat_print(void);
extern void syFreeMulti(s32 *, u32);
extern void syMallocStat(s32 *, s32 *);

/* 0x1A5270 */
s32 syMallocMulti(s32 *h, u32 n) {
    N_1A5270 *r = D_009EB8A0[*h].p;
    N_1A5270 *q;
    if (n & 0x3F) {
        n = (n + 0x40) & ~0x3F;
    }
    while (r) {
        if (r->st == 1 && r->size >= n) {
            r->st = 2;
            if (r->size >= n) {
                q = heap_node_new();
                q->st = 1;
                q->size = r->size - n;
                q->ptr = r->ptr + n;
                q->next = r->next;
                q->prev = r;
                r->size = n;
                if (r->next) {
                    r->next->prev = q;
                }
                r->next = q;
            }
            if (r->ptr & 0x3F) {
                *(s32 *)1 = 1;
            }
            return r->ptr;
        }
        r = r->next;
    }
    return 0;
}

/* 0x1A5390 */
void syFreeMulti(s32 *h, u32 p) {
    BLK_1A5390 *e;
    BLK_1A5390 *n;
    BLK_1A5390 *pr;
    u32 k;
    for (e = D_009EB8A4[*h].b; e; e = e->next) {
        if (e->at == p) {
            e->st = 1;
            pr = e->prev;
            n = e->next;
            if (pr) {
                if (pr->st == 1) {
                    pr->n += e->n;
                    pr->next = e->next;
                    if (n) {
                        n->prev = pr;
                    }
                    e->st = 0;
                    if (e->at & 0x3F) {
                        k = 0x40 - (e->at & 0x3F);
                        e->at += k;
                        e->n -= k;
                        e->prev->n += k;
                    }
                    e = pr;
                } else if (e->at & 0x3F) {
                    k = 0x40 - (e->at & 0x3F);
                    e->at += k;
                    e->n -= k;
                    e->prev->n += k;
                }
            }
            if (n && (n->st == 1)) {
                e->n += n->n;
                e->next = n->next;
                if (n->next) {
                    n->next->prev = e;
                }
                n->st = 0;
            }
            return;
        }
    }
}

/* 0x1A58D0 */
void heap_stat_print(void) {
    s32 sp1C;
    s32 sp18;
    syMallocStat(&sp1C, &sp18);
    printf(D_003E69B0, sp1C, sp18);
}
