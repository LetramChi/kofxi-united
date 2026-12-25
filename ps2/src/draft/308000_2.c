/* 0x308000-0x308FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_01D378A0;
extern s8 *D_01D347B4;
extern s8 D_01D33B20[];
extern s8 D_01D347A0;
extern s8 D_01D37890[];

extern s32 func_00308670(s8 *, s32);
extern s32 memcpy(s8 *, s32, s32);
extern s32 strcmp(s32);
extern void *func_00308730(void *, s32);
extern void func_003086D0(void);
extern void func_00308A20(void);

/* 0x3086D0 */
void func_003086D0(void) {
    s8 *var_s0;
    s32 var_a1;

    var_a1 = D_01D378A0;
    var_s0 = D_01D37890;
    if (var_a1 != 0) {
        do {
            FIELD(FIELD(var_s0, s8 *, 0x10), s32, 0x17C) = func_00308670(&D_01D347A0, var_a1);
            var_s0 += 0xC0;
            var_a1 = FIELD(var_s0, s32, 0x10);
        } while (var_a1 != 0);
    }
}

/* 0x308730 */
void *func_00308730(void *arg0, s32 arg1) {
    void *temp_a0;
    void *temp_a0_2;
    void *temp_v0;
    void *temp_v0_2;

    if (strcmp(FIELD(arg0, s32, 0x10)) == 0) {
        return arg0;
    }
    temp_a0 = FIELD(arg0, void *, 8);
    if (temp_a0 != NULL) {
        temp_v0_2 = func_00308730(temp_a0, arg1);
        if (temp_v0_2 != NULL) {
            return temp_v0_2;
        }
    }
    temp_a0_2 = FIELD(arg0, void *, 4);
    if (temp_a0_2 != NULL) {
        temp_v0 = func_00308730(temp_a0_2, arg1);
        if (temp_v0 != NULL) {
            return temp_v0;
        }
    }
    return NULL;
}

/* 0x308A20 */
void func_00308A20(void) {
    s8 *temp_a0;
    s8 *var_s0;

    var_s0 = D_01D347B4;
    if (var_s0 != NULL) {
        do {
            temp_a0 = FIELD(var_s0, s8 *, 8);
            memcpy(temp_a0 + 0x10, *(s32 *)(D_01D33B20 + (FIELD(temp_a0, s32, 0xC) * 4)), 0x10000);
            var_s0 = FIELD(var_s0, s8 *, 4);
        } while (var_s0 != NULL);
    }
}
