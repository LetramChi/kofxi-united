/* 0x14D000-0x14DFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_0087EAE0;
extern s32 D_008FE4C0;
extern s8 D_00415D18;
extern s8 D_00415DC0[];
extern s8 D_00415DC4[];
extern s8 D_0087EAD8;

extern void func_0014CA70(s32);
extern void func_0014D080(s32, s32);
extern void func_0014D0E0(void);
extern void func_0014D180(void);
extern void func_0014D1F0(void);
extern void func_001BB010(s32, s32);
extern void sdShotStop(s32);

/* 0x14D080 */
void func_0014D080(s32 arg0, s32 arg1) {
    s32 temp_a0;
    s32 temp_s0;

    temp_a0 = arg1 & 0xFF;
    if (temp_a0 < 0x11) {
        temp_s0 = temp_a0 * 0x4180;
        sdShotStop(*(s32 *)(D_00415DC4 + temp_s0));
        *(s8 *)(D_00415DC0 + temp_s0) = 0;
    }
}

/* 0x14D0E0 */
void func_0014D0E0(void) {
    s32 temp_a0;
    s32 var_s0;
    s8 *temp_a1;

    var_s0 = 0;
    do {
        temp_a1 = D_00415DC0 + ((var_s0 & 0xFF) * 0x4180);
        temp_a0 = FIELD(temp_a1, s32, 0x4144) & 0xFFF;
        if ((temp_a0 != 0x125) && (temp_a0 != 0x126) && (temp_a0 != 0x13E)) {
            sdShotStop(FIELD(temp_a1, s32, 4));
            func_0014CA70(var_s0);
        }
        var_s0 = (var_s0 + 1) & 0xFF;
    } while (var_s0 < 0xD);
    D_00415D18 = 0;
}

/* 0x14D180 */
void func_0014D180(void) {
    s32 var_s0;

    var_s0 = 0;
    do {
        sdShotStop(FIELD(D_00415DC0 + ((var_s0 & 0xFF) * 0x4180), s32, 4));
        func_0014CA70(var_s0);
        var_s0 = (var_s0 + 1) & 0xFF;
    } while (var_s0 < 6);
    D_00415D18 = 0;
}

/* 0x14D1F0 */
void func_0014D1F0(void) {
    s32 temp_v1;
    s32 var_s1;
    s8 *var_s0;

    var_s1 = 0;
    var_s0 = D_00415DC0;
    do {
        temp_v1 = FIELD(var_s0, s32, 0x4144) & 0xFFF;
        if ((temp_v1 != 0x125) && (temp_v1 != 0x126) && (temp_v1 != 0x13E)) {
            sdShotStop(FIELD(var_s0, s32, 4));
            func_0014CA70(var_s1 & 0xFF);
        }
        var_s1 += 1;
        var_s0 += 0x4180;
    } while (var_s1 < 0xE);
    D_00415D18 = 0;
    sdShotStop(D_0087EAE0);
    D_0087EAD8 = 0;
    func_001BB010(D_008FE4C0, 1);
}
