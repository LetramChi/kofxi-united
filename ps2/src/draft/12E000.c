/* 0x12E000-0x12EFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern u16 D_004121F0[];
extern u8 D_009BF240[][2][0x200];
extern u8 D_009E7EE0[][0x400];
extern u8 D_009E9490;
extern u8 D_009E9780;

extern void func_0012E9C0(u8 *, u8, u8, u8, u8);
extern void func_0019F680(void *, void *, s32);

/* 0x12E9C0 */
void func_0012E9C0(u8 *src, u8 slot, u8 ch, u8 a, u8 b) {
    u16 *d = &D_004121F0[slot * 0x100];
    s32 i;
    if (a < 12) {
        func_0019F680(d, src + (a * 0x200), 0x100);
    } else if (D_009E9780 == 13) {
        if (D_009E9490 == 0) {
            if (slot < 3) {
                func_0019F680(d, D_009BF240[ch][a - 12], 0x100);
            } else {
                func_0019F680(d, D_009E7EE0[slot - 3], 0x100);
            }
        } else {
            if (slot < 3) {
                func_0019F680(d, D_009E7EE0[slot], 0x100);
            } else {
                func_0019F680(d, D_009BF240[ch][a - 12], 0x100);
            }
        }
    } else {
        func_0019F680(d, D_009BF240[ch][a - 12], 0x100);
    }
    for (i = 0; i < 16; i++) {
        d[i * 16] = 0x3DEF;
    }
    d = &D_004121F0[(slot * 0x100) + 0xC00];
    if (b < 12) {
        func_0019F680(d, src + (b * 0x200), 0x100);
    } else {
        func_0019F680(d, D_009BF240[slot][b - 12], 0x100);
    }
    for (i = 0; i < 16; i++) {
        d[i * 16] = 0x3DEF;
    }
}
