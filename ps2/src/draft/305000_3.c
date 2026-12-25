/* 0x305000-0x305FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 jtbl_01D11D40;
extern u16 pads[][6];
extern u8 D_009E9738;
extern u8 game_mode;

extern void func_001A3180(void);
extern void func_00305940(void);
extern void func_003059E0(s32);

/* 0x305940 */
void func_00305940(void) {
    s8 t226;
    func_001A3180();
    if (game_mode == 8) {
        pads[0][1] &= ~9;
        t226 = ~9;
        pads[1][1] &= t226;
        D_009E9738 = 0;
    } else {
        pads[0][1] &= ~9;
        pads[1][1] &= ~9;
        D_009E9738 = 0;
    }
}

/* 0x3059E0 */
void func_003059E0(s32 arg0) {
    jtbl_01D11D40 = arg0;
}
