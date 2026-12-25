/* 0x349000-0x349FFF, part 5: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_01DFBE80;
extern u16 D_01DFBE96;

extern s32 func_0014E3F0(s32, s32);
extern u16 func_001A3420(u8, s32, s32);
extern void func_00343700(s32, s32);
extern void func_00347A30();
extern void func_00349D20();
extern void func_00349EF0(void);
extern void func_0034A090();
extern void task_set_next(s8 *);

/* 0x349EF0 */
void func_00349EF0(void) {
    if (func_001A3420(3U, 0, 0) & 0xFFFF & 0x2000) {
        func_0014E3F0(0x126, 0);
        func_00343700((s32)func_00349D20, (s32)func_0034A090);
        D_01DFBE80 = (s32)D_01DFBE96;
        task_set_next((s8 *)func_00347A30);
    }
}
