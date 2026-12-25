/* 0x14D000-0x14DFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 h;
    s8 p[0x4180 - 4];
} CH_14D700;

extern CH_14D700 D_00415DC4[];
extern CH_14D700 D_00419F10[];
extern u8 D_0092F364;

extern f32 func_0014D700(u8, f32);
extern void func_001B9D68(s32, s32, s32);

/* 0x14D700 */
f32 func_0014D700(u8 ch, f32 v) {
    if (D_0092F364 & 0x10) {
        s32 n = (-15.0f) * v;
        if (n > 15) {
            n = 15;
        } else if (n < (-15)) {
            n = -15;
        }
        if (D_00419F10[ch & 0xFF].h != n) {
            func_001B9D68(D_00415DC4[ch & 0xFF].h, 0, n);
            D_00419F10[ch & 0xFF].h = n;
        }
    }
}
