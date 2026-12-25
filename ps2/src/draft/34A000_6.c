/* 0x34A000-0x34AFFF, part 6: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 a;
    u8 fl;
    s8 n[0x20];
} H_34A7D0;

extern H_34A7D0 *D_003D4098;
extern s8 D_009BECE0[][34];
extern s8 D_009BEF90[][34];
extern u16 D_01DFBE94;
extern u16 D_01DFBE96;

extern s32 func_003429B0(u16 *, u16 *);
extern s32 func_0034A8A0(u16 *, u16 *);
extern void *memcpy(void *, void *, u32);
extern void func_0034AF70(void);

/* 0x34A8A0 */
s32 func_0034A8A0(u16 *a, u16 *b) {
    s32 i;
    for (i = 0; i < 20; i++) {
        if (func_003429B0(b, a + i * 17) == 0) {
            return i;
        }
    }
    for (i = 0; i < 20; i++) {
        if (a[i * 17] == 0xFFFF) {
            return i;
        }
    }
    return 0xFF;
}

/* 0x34AF70 */
void func_0034AF70(void) {
    s32 k = D_01DFBE96;
    s32 p = (k + 20) / 20;
    D_003D4098[k % 20].fl |= p;
    {
        s8 *d;
        if (p == 2) {
            d = D_009BECE0[D_01DFBE94];
        } else {
            d = D_009BEF90[D_01DFBE94];
        }
        memcpy(d, D_003D4098[k % 20].n, 0x20);
    }
}
