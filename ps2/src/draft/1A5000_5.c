/* 0x1A5000-0x1A5FFF, part 5: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct BLK_1A5710 {
    struct BLK_1A5710 *prev;
    struct BLK_1A5710 *next;
    u32 at;
    s32 st;
    u32 n;
} BLK_1A5710;
typedef struct {
    BLK_1A5710 *b;
    s32 k;
} HP_1A5710;

extern HP_1A5710 D_009EB8A4[];

extern void heap_block_split(BLK_1A5710 *, u32);
extern void heap_split_by_file_table(s32 *, u32 *);

/* 0x1A5710 */
void heap_split_by_file_table(s32 *h, u32 *p) {
    s32 *q;
    u32 n;
    u32 i;
    BLK_1A5710 *e;
    for (e = D_009EB8A4[*h].b; e; e = e->next) {
        if (e->at == ((u32)p)) {
            n = *p;
            q = p + 1;
            heap_block_split(e, (n * 4) + 4);
            if (n > 1) {
                e = e->next;
                n--;
                for (i = 0; i < n; i++) {
                    u32 a = *q;
                    q++;
                    heap_block_split(e, (*q) - a);
                    e = e->next;
                }
            }
        }
    }
}
