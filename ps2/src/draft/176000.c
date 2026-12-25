/* 0x176000-0x176FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 func_0014BB50(u8, u8);
extern s32 func_00155DA0(s8 *, void *);
extern s32 func_00176330(s32);
extern s32 func_00177F70();
extern void func_00176430(void *);
extern void func_00176540(void *);
extern void func_00176580(void *);
extern void func_00176690();

/* 0x176430 */
void func_00176430(void *arg0) {
    s32 temp_s0;

    temp_s0 = FIELD(arg0, s32, 0x10);
    func_00177F70();
    func_00176330(temp_s0);
    func_00155DA0((s8 *)func_00176540, arg0);
}

/* 0x176540 */
void func_00176540(void *arg0) {
    void *temp_v0;

    temp_v0 = FIELD(arg0, void *, 0x10);
    func_0014BB50(FIELD(temp_v0, u8, 0xBC), FIELD(temp_v0, u8, 0xBD));
    func_00155DA0((s8 *)func_00176580, arg0);
}

/* 0x176580 */
void func_00176580(void *arg0) {
    void *temp_v0;

    temp_v0 = FIELD(arg0, void *, 0x10);
    if (func_0014BB50(FIELD(temp_v0, u8, 0xBC), FIELD(temp_v0, u8, 0xBD)) != 0) {
        func_00155DA0((s8 *)func_00176690, arg0);
    }
}
