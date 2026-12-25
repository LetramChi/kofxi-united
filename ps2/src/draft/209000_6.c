/* 0x209000-0x209FFF, part 6: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s16 D_01DFBE90;
extern s8 D_003EF8E0[];
extern s8 D_003EF8E8[];
extern s8 D_003EF8F0[];
extern s8 D_003EF900[];
extern void (*D_01DFBE8C)(void);
extern void (*next_task)(void);

extern s32 func_00209CC0(s32, void *);
extern void func_00209D70(s32, s32, s32);
extern void func_00209E60(void);
extern void func_0020EBA0(s32);
extern void task_set_next(void (*)(void));

/* 0x209D70 */
void func_00209D70(s32 a, s32 n, s32 s) {
    func_0020EBA0(s);
    if (n > 12) {
        n = 0xFF;
    }
    if (func_00209CC0(s, D_003EF8E0)) {
        n = 13;
    } else if (func_00209CC0(s, D_003EF8E8)) {
        n = 14;
    } else if (func_00209CC0(s, D_003EF8F0)) {
        n = 15;
    } else if (func_00209CC0(s, D_003EF900)) {
        n = 15;
    }
    {
        void (*f)(void) = next_task;
        D_01DFBE90 = n;
        D_01DFBE8C = f;
    }
    task_set_next(func_00209E60);
}
