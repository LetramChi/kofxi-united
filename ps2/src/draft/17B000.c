/* 0x17B000-0x17BFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_009BB680;
extern s32 D_009BB688;
extern s8 D_009BA218;
extern u8 game_mode;

extern s8 func_0014E350(void);
extern s8 func_00178460(void);
extern void func_0014CC60(void);
extern void func_00155DA0(void (*)(void), void *);
extern void func_00155DC0(void *);
extern void func_0017A400(s32);
extern void func_0017A5D0(void);
extern void func_0017B180(void *);
extern void func_0017B3D0(void *);
extern void func_001A0910(void);
extern void func_00342680(void);

/* 0x17B180 */
void func_0017B180(void *t) {
    if (D_009BA218 && func_0014E350() == 0) {
        if (D_009BB680 < 255) {
            D_009BB680 += 2;
        }
        func_0017A400(D_009BB680);
        return;
    }
    D_009BB680 = 0;
    D_009BA218 = 0;
    if (func_00178460() == 0) {
        func_0017A5D0();
    }
    if (func_00178460() == 5) {
        if (game_mode == 10) {
            func_00155DA0(func_00342680, t);
            func_0014CC60();
            func_001A0910();
        } else {
            func_00155DC0(t);
        }
    }
}

/* 0x17B3D0 */
void func_0017B3D0(void *t) {
    if (D_009BA218 && func_0014E350() == 0) {
        if (D_009BB688 < 255) {
            D_009BB688 += 2;
        }
        func_0017A400(D_009BB688);
        return;
    }
    D_009BB688 = 0;
    D_009BA218 = 0;
    if (func_00178460() == 0) {
        func_0017A5D0();
    }
    if (func_00178460() == 5) {
        if (game_mode == 10) {
            func_00155DA0(func_00342680, t);
            func_0014CC60();
            func_001A0910();
        } else {
            func_00155DC0(t);
        }
    }
}
