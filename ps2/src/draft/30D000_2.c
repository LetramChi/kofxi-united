/* 0x30D000-0x30DFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 func_0030BA60(s32);
extern s32 func_0030C060(s32);
extern s32 func_0030C2A0(s32);
extern s32 func_0030C700(s32);
extern s32 func_0030D2B0(s32);
extern s32 func_0030D3F0();
extern void func_0030D300(s32, s8 *, s32);
extern void func_0030D380(s32, s8 *, s32, s32);
extern void func_0030D4A0(s32);

/* 0x30D380 */
void func_0030D380(s32 arg0, s8 *arg1, s32 arg2, s32 arg3) {
    s8 *temp_a1;
    s8 *temp_t2;

    temp_t2 = FIELD(arg1, s8 *, 0x10);
    FIELD(temp_t2, s32, 0x24) = (s32)(FIELD(temp_t2, s32, 0x24) | 0x10000000);
    if (arg2 == 2) {
        temp_a1 = FIELD(arg1, s8 *, 8);
        if (temp_a1 != NULL) {
            func_0030D300(arg0, temp_a1, arg3);
        }
    }
}

/* 0x30D4A0 */
void func_0030D4A0(s32 arg0) {
    func_0030D3F0();
    func_0030BA60(arg0);
    func_0030C060(arg0);
    func_0030C2A0(arg0);
    func_0030C700(arg0);
    func_0030D2B0(arg0);
}
