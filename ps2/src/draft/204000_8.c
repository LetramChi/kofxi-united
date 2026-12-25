/* 0x204000-0x204FFF, part 8: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 p[0x64];
    u8 a;
    u8 b;
} G_204F50;

extern G_204F50 *D_01C09BF8;

extern void func_00203960(u8 *, u8 *, u8 *, s32, s32);
extern void func_00204D20(u8, u8, u8);
extern void func_00204F50(void);

/* 0x204F50 */
void func_00204F50(void) {
    u8 x, y, z;
    func_00203960(&x, &y, &z, D_01C09BF8->b, D_01C09BF8->a + 1);
    func_00204D20(x, y, z);
}
