/* 0x349000-0x349FFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 r[0x220];
    s8 n[4];
} Q_3477D0;

extern Q_3477D0 *D_003D4060;
extern s32 D_01DE4378;
extern s32 D_01DFBE80;
extern s32 D_01DFBE88;
extern u16 D_01DFBE96;

extern s32 func_001A3420(s32, s32, s32);
extern s32 func_0034A710(s32, s8 *);
extern void func_0014E3F0(s32, s32);
extern void func_001A48C0(s32);
extern void func_002099E0(void (*)(void), s32);
extern void func_00343700(void (*)(void), void (*)(void));
extern void func_00343FF0(void);
extern void func_00347A30(void);
extern void func_00349D20(void);
extern void func_00349D80(void);
extern void func_00349EF0(void);
extern void func_00349F60(void);
extern void func_0034A090(void);
extern void task_set_next(void (*)(void));

/* 0x349D80 */
void func_00349D80(void) {
    s32 k;
    u16 e = func_001A3420(3, 0, 0);
    if (e & 0xA0) {
        func_0014E3F0(0x125, 0);
        D_01DE4378 = !D_01DE4378;
    }
    if (e & 0x2000) {
        func_0014E3F0(0x126, 0);
        if (D_01DE4378 == 0) {
            switch (D_01DFBE88) {
            case 1:
                k = func_0034A710(0, D_003D4060->n);
                break;
            case 2:
                k = func_0034A710(1, D_003D4060->n);
                break;
            }
            if (k == -1) {
                task_set_next(func_00349F60);
                func_00349F60();
            } else {
                func_001A48C0(0x45);
                func_002099E0(func_00343FF0, 1);
                task_set_next(func_00349EF0);
            }
        } else {
            func_00343700(func_00349D20, func_0034A090);
            D_01DFBE80 = D_01DFBE96;
            task_set_next(func_00347A30);
        }
    }
}
