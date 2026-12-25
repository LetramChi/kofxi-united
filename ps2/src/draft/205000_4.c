/* 0x205000-0x205FFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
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
    u16 k;
    s8 p[10];
} K_205510;

extern G_205510 *D_01C09BF8;
extern K_205510 D_009BEA26[];
extern u8 D_009E9480;

extern u8 func_00342B80(s8, u8, u16);
extern void func_00203960(u8 *, u8 *, u8 *, s32, u32);
extern void func_00203BA0(u8, u8, u8, s32, s32);
extern void func_00205250(void);
extern void func_00205510(void);

/* 0x205510 */
void func_00205510(void) {
    s8 x;
    s8 y;
    s8 z;
    func_00203960(&x, &y, &z, D_01C09BF8->b, D_01C09BF8->a + 1);
    switch (D_01C09BF8->c) {
    case 0:
        x = func_00342B80(32, x, D_009BEA26[(s32)D_009E9480].k);
        break;

    case 1:
        y = func_00342B80(32, y, (*(D_009E9480 + D_009BEA26)).k);
        break;

    case 2:
        z = func_00342B80(32, z, (*(D_009E9480 + D_009BEA26)).k);
        break;
    }

    func_00203BA0(x, y, z, D_01C09BF8->b, D_01C09BF8->a + 1);
    func_00205250();
}
