/* 0x347000-0x347FFF, part 6: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[96];
} R_347EA0;

extern R_347EA0 *D_003D4060;
extern s32 D_01DDEAB8;
extern s32 D_01DE4378;
extern s32 D_01DFBE80;

extern u16 func_001A3420(s32, s32, s32);
extern void *memcpy(void *, void *, u32);
extern void *memset(void *, s32, u32);
extern void func_0014E3F0(s32, s32);
extern void func_0020FE58(s32, s32, void *, s32);
extern void func_00347260(void (*)(void));
extern void func_003473D0(void);
extern void func_003474F0(void);
extern void func_00347EA0(void);
extern void task_set_next(void (*)(void));

/* 0x347EA0 */
void func_00347EA0(void) {
    s8 b[32];
    s32 n;
    u16 k = func_001A3420(3, 0, 0);
    if (k & 0xA0) {
        func_0014E3F0(0x125, 0);
        D_01DE4378 = !D_01DE4378;
    }
    if (k & 0x2000) {
        if (D_01DE4378 == 0) {
            func_0014E3F0(0x126, 0);
            n = D_01DFBE80;
            memset(b, 0, 32);
            memcpy(b, &D_003D4060[n - 5], 32);
            func_0020FE58(D_01DDEAB8, 0x4230, b, 32);
            func_00347260(func_003473D0);
        } else {
            func_0014E3F0(0x13E, 0);
            task_set_next(func_003474F0);
        }
    }
}
