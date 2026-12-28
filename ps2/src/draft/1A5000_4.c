/* 0x1A5000-0x1A5FFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct E_1A56A0 {
    struct E_1A56A0 *a;
    struct E_1A56A0 *next;
    s32 at;
    s32 st;
    s32 n;
} E_1A56A0;

extern s8 D_009EB8A0[];
extern s8 D_009EB8A4[];

extern E_1A56A0 *heap_node_new(void);
extern void heap_block_split(E_1A56A0 *, s32);
extern void syMallocMultiDelete(s32 *);

/* 0x1A56A0 */
void heap_block_split(E_1A56A0 *e, s32 k) {
    s32 n = e->n - k;
    E_1A56A0 *f = heap_node_new();
    f->st = 2;
    f->n = n;
    f->at = e->at + k;
    f->next = e->next;
    f->a = e;
    e->n = k;
    e->next = f;
}

/* 0x1A57F0 */
void syMallocMultiDelete(s32 *arg0) {
    s8 *var_v1;

    var_v1 = (s8 *)(*(s32 *)(D_009EB8A4 + (*arg0 * 8)));
    if (var_v1 != NULL) {
        do {
            FIELD(var_v1, s32, 0xC) = 0;
            var_v1 = FIELD(var_v1, s8 *, 4);
        } while (var_v1 != NULL);
    }
    *(s32 *)(D_009EB8A4 + (*arg0 * 8)) = 0;
    *(s32 *)(D_009EB8A0 + (*arg0 * 8)) = 0;
}
