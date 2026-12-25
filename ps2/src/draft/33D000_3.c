/* 0x33D000-0x33DFFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 a;
    u8 chr;
    u8 c[2];
    u8 d;
    u8 e[3];
    u8 f[24];
} M_13B460;
typedef struct {
    s8 q[0x14C];
    M_13B460 m[7];
    s8 r[0x1C];
} T_13B460;

extern T_13B460 teams[];

extern u8 func_0013B010(s32, s32);
extern u8 func_0033DE90(void);
extern void func_00321410(M_13B460 *, s32);
extern void func_0033DDA0(void);
extern void func_0033DF10(s32, s32);
extern void func_0033DFC0(s32);

/* 0x33DFC0 */
void func_0033DFC0(s32 side) {
    T_13B460 *t = (u8)side & 1 ? &teams[1] : &teams[0];
    u8 at = (u8)side & 1 ? 3 : 0;
    s32 i;
    func_0033DF10(side, 0);
    func_0033DF10(side, 1);
    func_0033DF10(side, 2);
    func_0033DDA0();
    for (i = 0; i < 3; i++) {
        u8 c = func_0033DE90();
        u8 k = func_0013B010(c, 0x100);
        t->m[i].d = c;
        t->m[i].chr = c;
        t->m[i].e[0] = k;
        t->m[i].c[0] = k;
        t->m[i].e[1] = k;
        func_00321410(&t->m[i], at + i);
    }
}
