/* 0x204000-0x204FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_01C09BF8;
extern s8 D_00399C80[];
extern s8 D_0039A160[];

extern s32 func_00204480(u16, u16, s8 *);
extern void func_00204490(void);

/* 0x204490 */
void func_00204490(void) {
    s32 var_s0;
    s8 *temp_a1;

    var_s0 = 0;
    do {
        temp_a1 = D_0039A160 + ((var_s0 + 0x1E) * 4);
        func_00204480(FIELD(temp_a1, u16, 0), FIELD(temp_a1, u16, 2),
                      D_00399C80 + ((FIELD(D_01C09BF8 + var_s0, u8, 0x4F1) + 0x54) * 0xC));
        var_s0 += 1;
    } while (var_s0 < 8);
}
