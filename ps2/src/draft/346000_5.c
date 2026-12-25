/* 0x346000-0x346FFF, part 5: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_01DE4378;
extern s8 *D_003D40A0;
extern s8 *D_01DDEAB8;
extern s8 *D_01DDEAD0;
extern s8 D_003D4200[];
extern s8 D_01DDFE80;
extern s8 D_01DE00E0[];

extern s32 func_0014E3F0(s32, s32);
extern s32 func_0020F2A8(s8 *);
extern u16 func_001A3420(u8, s32, s32);
extern void func_00156350(s32, s32);
extern void func_003464B0();
extern void func_003466F0(void);
extern void func_003467A0();
extern void func_003468F0(void);
extern void func_00346970(void);
extern void func_003469C0();
extern void func_00346A30();
extern void func_00346A70(void);
extern void func_00346B20();
extern void func_00346B70(void);
extern void func_00347010();
extern void func_00347280();
extern void task_set_next(s8 *);

/* 0x3466F0 */
void func_003466F0(void) {
    if (func_001A3420(3U, 0, 0) & 0xFFFF & 0x2000) {
        func_0014E3F0(0x126, 0);
        if (func_0020F2A8(&D_01DDFE80) > 0) {
            D_01DDEAB8 = &D_01DDFE80;
            D_01DDEAD0 = D_003D4200;
            D_003D40A0 = D_01DE00E0;
            func_00156350((s32)func_00347010, (s32)func_003467A0);
            return;
        }
        task_set_next((s8 *)func_003467A0);
    }
}

/* 0x3468F0 */
void func_003468F0(void) {
    if (func_001A3420(3U, 0, 0) & 0xFFFF & 0x2000) {
        task_set_next((s8 *)func_003469C0);
    }
}

/* 0x346970 */
void func_00346970(void) {
    if (func_001A3420(3U, 0, 0) & 0xFFFF & 0x2000) {
        func_0014E3F0(0x126, 0);
        task_set_next((s8 *)func_003464B0);
    }
}

/* 0x346A70 */
void func_00346A70(void) {
    s32 temp_s0;

    temp_s0 = func_001A3420(3U, 0, 0) & 0xFFFF;
    if (temp_s0 & 0xA0) {
        func_0014E3F0(0x125, 0);
        D_01DE4378 = !D_01DE4378;
    }
    if (temp_s0 & 0x2000) {
        if (D_01DE4378 == 0) {
            func_0014E3F0(0x126, 0);
            task_set_next((s8 *)func_00347280);
        } else {
            func_0014E3F0(0x13E, 0);
            task_set_next((s8 *)func_00346B20);
        }
    }
}

/* 0x346B70 */
void func_00346B70(void) {
    s32 temp_s0;

    temp_s0 = func_001A3420(3U, 0, 0) & 0xFFFF;
    if (temp_s0 & 0xA0) {
        func_0014E3F0(0x125, 0);
        D_01DE4378 = !D_01DE4378;
    }
    if (temp_s0 & 0x2000) {
        if (D_01DE4378 == 0) {
            func_0014E3F0(0x126, 0);
            task_set_next((s8 *)func_003464B0);
        } else {
            func_0014E3F0(0x13E, 0);
            task_set_next((s8 *)func_00346A30);
        }
    }
}
