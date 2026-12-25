/* 0x34A000-0x34AFFF, part 5: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 a;
    u8 fl;
    s8 n[0x20];
} H_34A7D0;

extern H_34A7D0 *D_003D4098;
extern s32 D_01DE4378;
extern s8 D_009BECE0[][34];
extern s8 D_009BEF90[][34];
extern s8 D_009E9510[];
extern u16 D_01DFBE96;
extern volatile u16 D_01DFBE94;

extern s32 func_003429B0(s8 *, s8 *);
extern s32 func_0034A7D0(s64);
extern s32 func_0034A8A0(void *, s8 *);
extern void *memset(void *, s32, u32);
extern void func_001A48C0(s32);
extern void func_002099E0(void (*)(void), s32);
extern void func_00343FF0(void);
extern void func_00344000(void);
extern void func_0034ACB0(void);
extern void func_0034AEC0(void);
extern void func_0034B030(void);
extern void task_set_next(void (*)(void));

/* 0x34A7D0 */
s32 func_0034A7D0(s64 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        if (func_003429B0(D_003D4098[n].n, D_003D4098[i].n) == 0) {
            return 0;
        }
    }
    return func_003429B0(D_009E9510, D_003D4098[n].n) != 0;
}

/* 0x34ACB0 */
void func_0034ACB0(void) {
    s32 p, k;
    k = D_01DE4378;
    D_01DFBE96 = 0;
    p = (k + 20) / 20;
    k = k % 20;
    if (p == 2) {
        D_01DFBE94 = func_0034A8A0(D_009BECE0, D_003D4098[k].n);
    } else {
        D_01DFBE94 = func_0034A8A0(D_009BEF90, D_003D4098[k].n);
    }
    if (D_01DFBE94 == 0xFF) {
        if (p == 2) {
            func_001A48C0(0x43);
        } else {
            func_001A48C0(0x42);
        }
        func_002099E0(func_00343FF0, 1);
        task_set_next(func_0034B030);
    } else if (p & D_003D4098[k].fl) {
        D_003D4098[k].fl ^= p;
        memset(p == 2 ? D_009BECE0[D_01DFBE94] : D_009BEF90[D_01DFBE94], 0xFF, 0x20);
    } else {
        if (p == 2) {
            func_001A48C0(0x41);
        } else {
            func_001A48C0(0x40);
        }
        D_01DFBE96 = D_01DE4378;
        D_01DE4378 = 1;
        func_002099E0(func_00344000, 1);
        task_set_next(func_0034AEC0);
    }
}
