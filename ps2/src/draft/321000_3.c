/* 0x321000-0x321FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s8 D_003D0A18[];
extern s8 D_00403EC8[];
extern s8 D_01DC0410[];
extern s8 D_01DC7010[];

extern s32 func_003215D0(s32);
extern void func_0018EA60(u8);
extern void func_0018EFC0(u8, void *, void *, void *, s32);
extern void func_00303610(void *);
extern void func_003036D0(void *);

/* 0x3215D0 */
s32 func_003215D0(s32 c) {
    func_0018EA60(c);
    func_0018EFC0(c, D_003D0A18, D_01DC7010, D_01DC0410, 0x4000);
    func_003036D0(D_003D0A18);
    func_00303610(D_00403EC8);
    return 1;
}
