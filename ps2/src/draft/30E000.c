/* 0x30E000-0x30EFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 func_00155DA0(s8 *, s32);
extern void func_0030E8C0(s32);
extern void func_0030E8D0();

/* 0x30E8C0 */
void func_0030E8C0(s32 arg0) {
    func_00155DA0((s8 *)func_0030E8D0, arg0);
}
