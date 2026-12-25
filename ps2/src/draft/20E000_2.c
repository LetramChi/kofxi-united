/* 0x20E000-0x20EFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u16 id;
    s8 p[14];
} E_20E790;

extern s8 D_01C0A4C0[];

extern s32 func_0020DF80(s32, s32);
extern s32 func_0020E050(s32, u16 *, s32, s32);
extern s32 func_0020E820(s32, u16 *, s32);
extern s32 strcpy(s32, s32);
extern void func_0020E440(s32, s32, s32, u16 *);
extern void func_0020E4C0(s32, s32, s32);
extern void func_0020E6F0(s32, E_20E790 *, s32);
extern void func_0020E790(s32, E_20E790 *, s32);
extern void func_0020E910(s32, s32, u16 *);
extern void func_0020EBA0(s32);

/* 0x20E440 */
void func_0020E440(s32 arg0, s32 arg1, s32 arg2, u16 *arg3) {
    u16 *var_s0;

    var_s0 = arg3;
    if (*arg3 != 0xFFFF) {
        do {
            func_0020E050(arg2, var_s0, arg0, arg1);
            var_s0 += 8;
        } while (*var_s0 != 0xFFFF);
    }
}

/* 0x20E4C0 */
void func_0020E4C0(s32 arg0, s32 arg1, s32 arg2) {
    func_0020DF80(arg1, arg2 + (arg0 * 0x10));
}

/* 0x20E790 */
void func_0020E790(s32 a, E_20E790 *e, s32 b) {
    for (; e->id != 0xFFFF; e++) {
        func_0020E6F0(a, e, b);
    }
}

/* 0x20E910 */
void func_0020E910(s32 arg0, s32 arg1, u16 *arg2) {
    u16 *var_s1;
    s32 var_s0;

    var_s1 = arg2;
    var_s0 = 0;
    if (*arg2 != 0xFFFF) {
        do {
            func_0020E820(arg1, var_s1, var_s0 == arg0);
            var_s1 += 10;
            var_s0 += 1;
        } while (*var_s1 != 0xFFFF);
    }
}

/* 0x20EBA0 */
void func_0020EBA0(s32 arg0) {
    strcpy((s32)D_01C0A4C0, arg0);
}
