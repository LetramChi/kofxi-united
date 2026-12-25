/* 0x205000-0x205FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 p[0x5C];
    s32 pg;
    s8 q[5];
    u8 at;
    s8 r[0x4BE];
    u8 t[1][16];
} G_2052E0;

extern G_2052E0 *D_01C09BF8;
extern s8 *D_009EB7D0;

extern s32 func_00205130(u8, s32);
extern void func_00203A70(s32 *, u8, s32);
extern void func_002052E0(void);

/* 0x2052E0 */
void func_002052E0(void) {
    s32 i, v;
    for (i = 0; i < 15; i++) {
        s32 *p;
        s32 k;
        func_00203A70(&v, (&D_01C09BF8->t[0][D_01C09BF8->at])[D_01C09BF8->pg * 16], i + 1);
        p = (s32 *)(D_009EB7D0 + 0x20400);
        k = func_00205130((&D_01C09BF8->t[0][D_01C09BF8->at])[D_01C09BF8->pg * 16], i + 1);
        p += k;
        *p = v;
    }
}
