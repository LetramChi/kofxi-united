/* 0x34C000-0x34CFFF, part 7: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[12];
    s8 n[0x40];
    s32 v;
} J_34B300;

extern J_34B300 D_01DEDDC0;
extern s32 D_003D4520;
extern s8 D_003D4420[];

extern s8 *strcpy(s8 *, s8 *);
extern void func_0034CDA0(void);
extern void func_0034CDF0(void);
extern void task_set_next(void (*)(void));

/* 0x34CDA0 */
void func_0034CDA0(void) {
    J_34B300 *j = (J_34B300 *)(s32)&D_01DEDDC0;
    strcpy(D_003D4420, j->n);
    D_003D4520 = j->v;
    task_set_next(func_0034CDF0);
}
