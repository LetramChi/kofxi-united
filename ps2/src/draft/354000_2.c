/* 0x354000-0x354FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_01DFBEE4;
extern s8 D_009BDAD8;
extern s8 D_01DFBED0;
extern s8 D_01DFBEDA;
extern s8 D_01DFBF00;
extern s8 D_01DFBF14;
extern u8 D_009E9720;
extern u8 D_01DFBED2;
extern u8 game_mode;

extern s32 func_0013B720();
extern s32 func_0014B030();
extern s32 func_0015C2F0();
extern s32 func_00305940();
extern s32 func_0033BA10();
extern s32 func_00353500();
extern s32 func_003536A0();
extern s32 func_00354160(void);
extern s32 func_003542B0(void);
extern s32 task_set(s8 *);
extern void func_0030DA70();
extern void func_003542F0(void);
extern void func_00354360(void);
extern void func_00354BF0(void);

/* 0x3542B0 */
s32 func_003542B0(void) {
    if ((game_mode == 7) && (D_01DFBEE4 & 0x8000)) {
        return 1;
    }
    return 0;
}

/* 0x3542F0 */
void func_003542F0(void) {
    func_0015C2F0();
    task_set((s8 *)func_0030DA70);
    func_0014B030();
    func_0033BA10();
    func_00353500();
    if (D_01DFBED0 == 0x13) {
        D_01DFBEDA = 0xC;
        func_0013B720();
    }
    func_00305940();
}

/* 0x354360 */
void func_00354360(void) {
    func_0015C2F0();
    task_set((s8 *)func_0030DA70);
    func_0014B030();
    func_0033BA10();
    func_003536A0();
    if (D_01DFBED0 == 0x13) {
        D_01DFBEDA = 0xC;
        func_0013B720();
    }
    func_00305940();
    D_009BDAD8 = 1 << (D_009E9720 ^ 1);
}

/* 0x354BF0 */
void func_00354BF0(void) {
    switch (D_01DFBED2) {
    case 0:
        D_01DFBF00 = 1;
        D_01DFBF14 = 0xC;
        D_01DFBED2 += 1;
        break;
    case 1:
        break;
    }
    func_00354160();
}
