/* 0x171000-0x171FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern u16 D_009B48C0[][279];
extern u8 D_00415BF8;
extern u8 D_009E9748;
extern u8 game_mode;

extern u16 func_00171BE0(s32, s32);

/* 0x171BE0 */
u16 func_00171BE0(s32 n, s32 k) {
    u16 *p;
    if (game_mode == 8 && n != D_009E9748) {
        if ((D_00415BF8 & 1 << D_009E9748) == 0) {
            return 0;
        }
        n ^= 1;
    }
    p = D_009B48C0[n];
    switch (k) {
    case 0:
        return p[1];
    case 1:
        return p[2];
    case 2:
        return p[3];
    case 3:
        return p[4];
    case 4:
        return p[0];
    case 7:
        return p[5];
    case 8:
        return p[6];
    }
    return 0;
}
