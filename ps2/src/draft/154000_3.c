/* 0x154000-0x154FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s8 D_0092F340;
extern u8 D_0092F35B;

extern s32 rand(void);
extern void func_0014B510(s8);
extern void func_001543F0(s32);
extern void func_00154680(void);

/* 0x154680 */
void func_00154680(void) {
    s32 n;
    do {
        if (D_0092F35B == 1) {
            n = rand() % 9;
        } else {
            n = rand() % 17;
        }
    } while (n == D_0092F340);
    func_001543F0(n);
    func_0014B510(D_0092F340);
}
