/* 0x341000-0x341FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef int __attribute__((mode(TI))) s128_1A0F90;

extern s32 *D_01DDEA48;
extern u32 D_009BE688;
extern u32 D_01DDE900;

extern void func_00102810(s32, u32);
extern void func_0010CEE0(u8);
extern void func_00341170(void);
extern void func_00341860(void);

/* 0x341860 */
void func_00341860(void) {
    s8 w2773 = 0;
    *((s128_1A0F90 *)D_01DDEA48) = 0;
    *D_01DDEA48 = (D_01DDE900 * 0xC) + 0x10000000;
    *((s128_1A0F90 *)(((u8 *)(D_01DDEA48 + 0x4)) + (D_01DDE900 * 0xC0))) = w2773;
    *((s32 *)(((u8 *)(D_01DDEA48 + 0x4)) + (D_01DDE900 * 0xC0))) = 0x70000000;
    func_0010CEE0(w2773 = w2773);
    func_00102810(D_009BE688, (u32)D_01DDEA48);
    while ((*((volatile s32 *)0x1000A000)) & 0x100) {
    }
    func_00341170();
}
