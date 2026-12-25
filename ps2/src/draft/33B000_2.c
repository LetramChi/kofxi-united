/* 0x33B000-0x33BFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s8 D_009E8AF0;
extern s8 D_009E8AFC;
extern s8 D_009E8B10;
extern s8 D_009E8FC4;
extern s8 D_009E9738;

extern void func_00155CA0(s8 *);
extern void func_0033BA10(void);
extern void func_0033BB30(s8 *);

/* 0x33BA10 */
void func_0033BA10(void) {
    D_009E8B10 = 0;
    D_009E8FC4 = 0;
    D_009E8AF0 = 0;
    D_009E8AFC = 0;
}

/* 0x33BB30 */
void func_0033BB30(s8 *arg0) {
    D_009E9738 = 1;
    func_00155CA0(arg0);
}
