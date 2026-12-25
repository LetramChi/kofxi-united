/* 0x305000-0x305FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s8 D_01DDE818;
extern u8 D_009E95C0;
extern void (*D_01D11D40)(void);

extern s32 func_00305940();
extern s32 func_003059E0(s8 *);
extern void func_003058E0(void);
extern void func_003059F0(void);
extern void func_0033C510();

/* 0x3058E0 */
void func_003058E0(void) {
    if (D_009E95C0 == 9) {
        D_01DDE818 = 1;
        func_003059E0((s8 *)func_0033C510);
        return;
    }
    D_009E95C0 = 0;
    func_00305940();
}

/* 0x3059F0 */
void func_003059F0(void) {
    D_01D11D40();
}
