/* 0x349000-0x349FFF, part 6: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_003D4060;
extern s32 D_01DE4378;
extern s32 D_01DFBE80;
extern s32 D_01DFBE88;
extern s8 D_009BECE0[];
extern s8 D_009BEF90[];
extern u16 D_01DFBE96;

extern s32 func_0034A040(s32);
extern s32 memcpy(s8 *, s32, s32);
extern s32 task_set_next(s8 *);
extern void func_00349970();
extern void func_00349F60(void);

/* 0x349F60 */
void func_00349F60(void) {
    func_0034A040(1);
    D_01DE4378 = (s32)D_01DFBE96;
    switch (D_01DFBE88) {
    case 1:
        memcpy(D_009BEF90 + (D_01DFBE96 * 0x22), D_003D4060 + 0x220, 0x20);
        break;
    case 2:
        memcpy(D_009BECE0 + (D_01DFBE96 * 0x22), D_003D4060 + 0x220, 0x20);
        break;
    default:
        D_01DE4378 = 0;
        D_01DFBE80 = 0;
        D_01DFBE88 = 0;
        break;
    }
    task_set_next((s8 *)func_00349970);
}
