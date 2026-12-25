/* 0x12E000-0x12EFFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern f32 game_fabsf(f32 fparg0);

/* 0x12EFB0 */
f32 game_fabsf(f32 fparg0) {
    f32 var_f12;

    var_f12 = fparg0;
    if (var_f12 > 0.0f) {
        return var_f12;
    }
    var_f12 = -var_f12;
    return var_f12;
}
