/* 0x204000-0x204FFF, part 6: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 k;
} G_204B10;

extern G_204B10 *D_01C09BF8;
extern s8 D_003998F0[][19];
extern u8 D_003998A0[];

extern s32 func_0012A0F8(s8 *);
extern void func_002049C0(s32, s32, s8 *, s32);
extern void func_00204B10(s32, s32, s32);

/* 0x204B10 */
void func_00204B10(s32 x, s32 y, s32 c) {
    s8 *s = D_003998F0[D_003998A0[D_01C09BF8->k]];
    s32 px;
    s32 n = func_0012A0F8(s);
    px = x - n / 2 * 18;
    if (n % 2) {
        px -= 8;
    }
    func_002049C0(px, y, s, c);
}
