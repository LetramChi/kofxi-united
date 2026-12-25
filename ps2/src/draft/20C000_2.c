/* 0x20C000-0x20CFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_01C0A458;
extern s32 D_01C0A490;

extern void func_00101150(s32, u16);
extern void func_001014C8(void *, s16, s32, s32, s32, s32, s32, s32);
extern void func_001017F0(void *, void *);
extern void func_0010CEE0(u32);
extern void func_0020C0F0(void);
extern void func_0020C110(s8 *);

/* 0x20C0F0 */
void func_0020C0F0(void) {
    D_01C0A458 = D_01C0A490 + 0x10;
}

/* 0x20C110 */
void func_0020C110(s8 *px) {
    s8 pk[0x60];
    func_001014C8(pk, 0x3E80, 1, 0, 0, 0, 16, 16);
    func_0010CEE0(0);
    func_001017F0(pk, px);
    func_00101150(0, 0);
}
