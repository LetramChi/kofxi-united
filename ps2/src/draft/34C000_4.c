/* 0x34C000-0x34CFFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} N_312490;
typedef struct {
    s32 a;
    s32 n;
    s8 q[8];
    s8 d[1];
} J_34CB30;

extern J_34CB30 D_01DEDDC0;
extern s32 D_01DDEAB8;
extern u32 D_01DEDD80;

extern void func_0020FE58(s32, s32, void *, s16);
extern void func_00347260(void (*)(void));
extern void func_0034BFA0(s8, s32, void *);
extern void func_0034CB90(void);
extern void func_0034CC00(void);

/* 0x34CB90 */
void func_0034CB90(void) {
    N_312490 b;
    func_0034BFA0(0, (u32)((J_34CB30 *)((u32)(&D_01DEDDC0)))->n, ((J_34CB30 *)((u32)(&D_01DEDDC0)))->d);
    b.a = D_01DEDD80;
    b.c = 0;
    b.b = 110;
    D_01DEDD80 = D_01DEDD80;
    b.d = 1;
    func_0020FE58(D_01DDEAB8, 0x3530, &b, 16);
    func_00347260(func_0034CC00);
}
