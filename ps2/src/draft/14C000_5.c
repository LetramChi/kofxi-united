/* 0x14C000-0x14CFFF, part 5: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_008FE4C0;
extern s8 D_00415CE8;
extern u8 D_0035E058;
extern u8 D_0035E068;

extern void func_0014CC60(void);
extern void func_001BA088(s32, s32);
extern void func_001BB010(s32, s32);

/* 0x14CC60 */
void func_0014CC60(void) {
    func_001BA088(D_008FE4C0, -0x3E7);
    func_001BB010(D_008FE4C0, 1);
    D_00415CE8 = 0;
    D_0035E058 = 0xFF;
    D_0035E068 = 0xFF;
}
