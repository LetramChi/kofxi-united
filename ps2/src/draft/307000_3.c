/* 0x307000-0x307FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef int __attribute__((mode(TI))) s128_1A0F90;
typedef union {
    s128_1A0F90 q;
    s32 w[4];
} QW_20C040;

extern QW_20C040 D_700000C0[];
extern s32 D_009BE688;
extern u16 D_01D11DB0;

extern void func_00102810(s32, void *);
extern void func_0010CEE0(s32);
extern void func_00307610(void);
extern void func_00307630(void);

/* 0x307630 */
void func_00307630(void) {
    D_700000C0[0].q = 0;
    D_700000C0[0].w[0] = (D_01D11DB0 * 12) + 0x10000000;
    D_700000C0[(D_01D11DB0 * 12) + 1].q = 0;
    D_700000C0[(D_01D11DB0 * 12) + 1].w[0] = 0x70000000;
    func_0010CEE0(0);
    func_00102810(D_009BE688, D_700000C0);
    while ((*((volatile s32 *)0x1000A000)) & 0x100) {
    }
    func_00307610();
}
