/* 0x204000-0x204FFF, part 7: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 k;
} G_204B10;

extern G_204B10 *D_01C09BF8;
extern s8 D_0039A13C[];
extern u32 D_009BDA70;
extern u8 D_003998A0[];
extern u8 D_003998F0[][19];
extern u8 D_0039A148[];

extern s32 func_0012A0F8(s8 *);
extern void func_00204480(u32, s32, s8 *);
extern void func_002049C0(u32, s32, s8 *, u32);
extern void func_00204BE0(s32, u32);

/* 0x204BE0 */
void func_00204BE0(s32 x, u32 y) {
    s32 w8037;
    s32 w5423;
    s8 *s = D_003998F0[D_003998A0[D_01C09BF8->k]];
    w8037 = func_0012A0F8(s);
    w5423 = x - ((w8037 / 2) * 18);
    if (((s32)w8037) % 2) {
        w5423 -= 8;
    }
    if ((((D_009BDA70 % 60) * 255) / 60) > 136) {
        func_00204480(w5423 - 20, y, D_0039A13C);
        func_00204480((w5423 + (w8037 * 16)) + 4, y, D_0039A148);
    }
    func_002049C0(w5423, y, s, 0x80);
}
