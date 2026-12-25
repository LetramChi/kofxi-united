/* 0x208000-0x208FFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 *D_01C09BF8;
extern s8 D_003EF820[];
extern u8 D_003998A0[];
extern u8 D_01DDE818;

extern s8 *func_00155B50(void (*)(void), s8 *, s32, s32, s32);
extern void func_00203940(s32, s32, s32);
extern void func_00203EA0(u8);
extern void func_002041A0(void);
extern void func_002064E0(void);
extern void func_00206530(void);
extern void func_002066A0(void);
extern void func_00207C70(void);
extern void func_00208660(s32);
extern void func_00208770(void);
extern void task_set(void (*)(void));

/* 0x208660 */
void func_00208660(s32 t) {
    func_002041A0();
    func_00203940(0xB0, 0x186, 1);
    func_00155B50(func_002066A0, D_003EF820, 0, 0, t);
    func_00155B50(func_00207C70, D_003EF820, 0, 0, t);
    func_00155B50(func_00206530, D_003EF820, 0, 0, t);
    func_00155B50(func_002064E0, D_003EF820, 0, 0, t);
    D_01DDE818 = 1;
    if (*D_01C09BF8 > 0x2F) {
        *D_01C09BF8 = 0;
    }
    func_00203EA0(D_003998A0[*D_01C09BF8]);
    task_set(func_00208770);
}
