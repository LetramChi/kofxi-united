/* 0x329000-0x329FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_01DCF088;
extern s32 D_01DCF090;
extern s8 D_009BA218;
extern u8 game_mode;

extern s8 func_0014E350(void);
extern s8 func_00178460(void);
extern void func_0014CC60(void);
extern void func_00155DA0(void (*)(void), void *);
extern void func_00155DC0(void *);
extern void func_0017A3D0(s32);
extern void func_0017A400(s32);
extern void func_0017A5D0(void);
extern void func_001A0910(void);
extern void func_00329310(void *);
extern void func_00329560(void *);
extern void func_00342680(void);

/* 0x329310 */
void func_00329310(void *t) {
    if (D_009BA218 && func_0014E350() == 0) {
        if (D_01DCF088 < 255) {
            D_01DCF088 += 2;
        }
        func_0017A400(D_01DCF088);
        return;
    }
    D_01DCF088 = 0;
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

/* 0x329560 */
void func_00329560(void *t) {
    if (D_009BA218 && func_0014E350() == 0) {
        if (D_01DCF090 < 255) {
            D_01DCF090 += 2;
        }
        func_0017A3D0(D_01DCF090);
        return;
    }
    D_01DCF090 = 0;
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
