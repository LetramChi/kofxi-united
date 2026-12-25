/* 0x205000-0x205FFF, part 5: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 p[0x64];
    u8 a;
    u8 b;
    s8 q[2];
    u8 c;
} G_205510;
typedef struct {
    s8 a[6];
    u16 k;
    s8 p[4];
} K_205650;

extern G_205510 *D_01C09BF8;
extern K_205650 pads[];
extern u8 D_009E9480;

extern u8 func_00342C10(u8, u8, u16);
extern u8 func_00342CA0(u8, u8, u16);
extern void func_00203960(u8 *, u8 *, u8 *, s32, s32);
extern void func_00203BA0(u8, u8, u8, s32, s32);
extern void func_00205250(void);
extern void func_00205650(void);

/* 0x205650 */
void func_00205650(void) {
    s8 x;
    u8 y;
    u8 z;
    func_00203960(&x, &y, &z, D_01C09BF8->b, D_01C09BF8->a + 1);
    x = func_00342C10(32, x, D_009E9480[pads].k);
    y = func_00342CA0(32, y, D_009E9480[pads].k);
    z = func_00342CA0(32, z, D_009E9480[pads].k);
    func_00203BA0(x, y, z, D_01C09BF8->b, D_01C09BF8->a + 1);
    func_00205250();
}
