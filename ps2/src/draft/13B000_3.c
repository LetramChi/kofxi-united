/* 0x13B000-0x13BFFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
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
extern s32 D_01DFBEE4;
extern u8 D_003D985F[];
extern u8 D_01DFBEDA;

extern s32 func_0018A1C0(void);
extern s32 func_00321410(M_13B460 *, s32);
extern u8 func_0013B010(s32, s32);
extern u8 func_0013B360(void);
extern void func_0013B5E0(void);
extern void func_0013B720(void);
extern void func_0014B240(void);
extern void func_00311270(M_13B460 *, s32);

/* 0x13B5E0 */
void func_0013B5E0(void) {
    u8 k = func_0018A1C0();
    T_13B460 *me = k & 1 ? &teams[0] : &teams[1];
    T_13B460 *he = k & 1 ? &teams[1] : &teams[0];
    u8 at = k & 1 ? 0 : 3;
    s32 c = func_0013B360();
    if (he->m[0].chr != me->m[0].chr) {
        func_00311270(&me->m[0], at);
        func_00311270(&me->m[1], at + 1);
        func_00311270(&me->m[2], at + 2);
    }
    k = func_0013B010(c, 0);
    me->m[0].d = c;
    me->m[0].chr = c;
    me->m[1].d = c;
    me->m[1].chr = c;
    me->m[2].d = c;
    me->m[2].chr = c;
    me->m[0].e[0] = k;
    me->m[0].c[0] = k;
    me->m[1].e[0] = k;
    me->m[1].c[0] = k;
    me->m[2].e[0] = k;
    me->m[2].c[0] = k;
    func_00321410(&me->m[0], at);
    func_00321410(&me->m[1], at + 1);
    func_00321410(&me->m[2], at + 2);
    func_0014B240();
}

/* 0x13B720 */
void func_0013B720(void) {
    u8 k = func_0018A1C0();
    s32 c0;
    T_13B460 *me = k & 1 ? &teams[0] : &teams[1];
    T_13B460 *he = k & 1 ? &teams[1] : &teams[0];
    u8 at = k & 1 ? 0 : 3;
    s32 c = (u8)(D_01DFBEE4 & 0x100 ? D_003D985F[D_01DFBEDA] : func_0013B360());
    if (he->m[0].chr != me->m[0].chr) {
        func_00311270(&me->m[0], at);
        func_00311270(&me->m[1], at + 1);
        func_00311270(&me->m[2], at + 2);
    }
    k = func_0013B010(c, 0);
    me->m[0].d = c;
    me->m[0].chr = c;
    me->m[1].d = c;
    me->m[1].chr = c;
    me->m[2].d = c;
    me->m[2].chr = c;
    me->m[0].e[0] = k;
    me->m[0].c[0] = k;
    me->m[1].e[0] = k;
    me->m[1].c[0] = k;
    me->m[2].e[0] = k;
    me->m[2].c[0] = k;
    func_00321410(&me->m[0], at);
    func_00321410(&me->m[1], at + 1);
    func_00321410(&me->m[2], at + 2);
    func_0014B240();
}
