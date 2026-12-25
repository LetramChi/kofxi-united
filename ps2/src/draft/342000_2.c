/* 0x342000-0x342FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s8 save_gallery;
extern u16 D_009E9718;

extern void func_003428A0(void);

/* 0x3428A0 */
void func_003428A0(void) {
    u8 *var_t0_2;
    s32 var_t0;
    s32 var_a3_2;
    u8 *var_a3;

    var_t0 = 0;
    var_a3 = &save_gallery;
    do {
        if (*var_a3 != 0xFF) {
            *var_a3 = 0xFF;
            D_009E9718 = 0x4000 | (s32)D_009E9718;
        }
        var_t0 += 1;
        var_a3 += 1;
    } while ((s32)var_t0 < 0x28);
    var_t0_2 = &save_gallery;
    var_a3_2 = 0;
    do {
        if (FIELD(var_t0_2, u8, 0x28) != 0xFF) {
            D_009E9718 = 0x8000 | (u16)D_009E9718;
            FIELD((s32)var_t0_2, u8, 0x28) = 0xFFU;
        }
        var_t0_2 = var_t0_2 + 1;
        var_a3_2 = (s32)1 + (s32)var_a3_2;
    } while (0x22 > var_a3_2);
}
