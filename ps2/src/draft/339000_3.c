/* 0x339000-0x339FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s8 D_01DDE8E8;

extern void func_00339E90(s32, s32, s32);
extern void func_00339FB0(void);
extern void func_00339FD0(void);

/* 0x339FB0 */
void func_00339FB0(void) {
    func_00339E90(0xF8, 0xFE, (s32)D_01DDE8E8);
}

/* 0x339FD0 */
void func_00339FD0(void) {
    func_00339E90(0xF8, 0xEC, (s32)D_01DDE8E8);
}
