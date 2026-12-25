/* 0x34C000-0x34CFFF, part 6: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_01DEDDC0[];

extern void func_002099E0(void (*)(void), s32);
extern void func_00343460(void (*)(void));
extern void func_0034B870(void);
extern void func_0034BFA0(s32, s32, s32);
extern void func_0034CC70(void);
extern void func_0034CCC0(void);

/* 0x34CC70 */
void func_0034CC70(void) {
    func_0034BFA0(2, *(s32 *)((s32)D_01DEDDC0 + 4), (s32)D_01DEDDC0 + 16);
    func_002099E0(func_0034B870, 1);
    func_00343460(func_0034CCC0);
}
