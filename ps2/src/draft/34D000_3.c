/* 0x34D000-0x34DFFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_01DEDD80;
extern s32 D_01DEDDC0;
extern s8 *D_003D40A0;
extern s8 *D_01DDEAB8;
extern s8 *D_01DDEAD0;
extern s8 D_003D4310[];
extern s8 D_01DDFF04[];
extern s8 D_01DE1158[];

extern void func_00348740();
extern void func_0034D490(void);
extern void func_0034D650(void);
extern void func_0034D670();
extern void task_set_next(s8 *);

/* 0x34D490 */
void func_0034D490(void) {
    D_01DDEAB8 = D_01DDFF04;
    D_01DDEAD0 = D_003D4310;
    D_003D40A0 = D_01DE1158;
    task_set_next((s8 *)func_00348740);
}

/* 0x34D650 */
void func_0034D650(void) {
    D_01DEDD80 = D_01DEDDC0;
    task_set_next((s8 *)func_0034D670);
}
