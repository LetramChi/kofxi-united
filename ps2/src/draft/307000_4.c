/* 0x307000-0x307FFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s8 *D_01D11DB8;
extern s8 D_01D11D50[];
extern volatile u16 D_01D11DB0;

extern void func_00101150(s32, s32);
extern void func_001014C8(void *, s16, s32, s32, s32, s32, s32, s32);
extern void func_001017F0(void *, void *);
extern void func_0010CEE0(s32);
extern void func_00307390(s32, s32);
extern void func_00307610(void);
extern void func_00307630(void);
extern void func_003076D0(void);

/* 0x3076D0 */
void func_003076D0(void) {
    u32 j, i;
    func_00307610();
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 5; j++) {
            func_001014C8(D_01D11D50, D_01D11DB0 * 512 + 0x3480, 4, 0, 0, 0, 0x80, 0x80);
            func_0010CEE0(0);
            func_001017F0(D_01D11D50, D_01D11DB8 + ((j + i * 5) << 16));
            func_00101150(0, 0);
            func_00307390(j, i);
            D_01D11DB0++;
            if (D_01D11DB0 == 2) {
                func_00307630();
                D_01D11DB0 = 0;
            }
        }
    }
    func_00307630();
    D_01D11DB0 = 0;
}
