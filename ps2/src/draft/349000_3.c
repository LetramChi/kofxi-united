/* 0x349000-0x349FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u16 n[16];
    u8 on;
    u8 q;
} E_3493B0;

extern E_3493B0 D_009BECE0[];
extern E_3493B0 D_009BEF90[];
extern s32 D_01DE4378;
extern s32 D_01DFBE80;
extern s32 D_01DFBE88;
extern s8 D_003D6F10[];
extern u8 D_003D6F60[];
extern u8 D_003D6F68[];

extern u16 func_001A3420(s32, s32, s32);
extern u8 func_00342A40(void *, u8, u16);
extern void func_0014E3F0(s32, s32);
extern void func_00343580(void (*)(void));
extern void func_00343700(void (*)(void), void (*)(void));
extern void func_00347A30(void);
extern void func_00349240(void);
extern void func_00349A30(void);
extern void func_00349BA0(void);
extern void func_00349D20(void);
extern void func_0034A090(void);
extern void func_0034A160(void);
extern void task_set_next(void (*)(void));

/* 0x349A30 */
void func_00349A30(void) {
    E_3493B0 *t = D_01DFBE88 == 1 ? D_009BEF90 : D_009BECE0;
    u16 k = func_001A3420(3, 2, 0);
    D_01DE4378 = func_00342A40(D_003D6F10, D_01DE4378, k);
    if (k & 0x2000) {
        if (t[D_01DE4378].n[0] == 0xFFFF) {
            func_0014E3F0(0x126, 0);
            func_00343700(func_00349D20, func_0034A090);
            D_01DFBE80 = D_01DE4378;
            func_00343580(func_00347A30);
        } else {
            func_0014E3F0(0x126, 0);
            if (t[D_01DE4378].on == 0) {
                D_01DE4378 += 20;
            } else {
                D_01DE4378 += 40;
            }
            task_set_next(func_00349BA0);
        }
    } else if (k & 0x4000) {
        func_0014E3F0(0x13E, 0);
        func_00343580(func_00349240);
    }
}

/* 0x349BA0 */
void func_00349BA0(void) {
    E_3493B0 *t = D_01DFBE88 == 1 ? D_009BEF90 : D_009BECE0;
    s32 i = D_01DE4378 % 20;
    s32 pg = D_01DE4378 / 20;
    u16 k = func_001A3420(3, 2, 0);
    if (k & 0x80) {
        func_0014E3F0(0x125, 0);
        pg = D_003D6F60[pg];
    } else if (k & 0x20) {
        func_0014E3F0(0x125, 0);
        pg = D_003D6F68[pg];
    }
    D_01DE4378 = i + pg * 20;
    if (k & 0x2000) {
        func_0014E3F0(0x126, 0);
        if (pg == 3) {
            func_00343580(func_0034A160);
            return;
        }
        t[i].on = pg - 1;
    } else if (k & 0x4000) {
        D_01DE4378 = i;
        task_set_next(func_00349A30);
    }
}
