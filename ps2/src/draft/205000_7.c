/* 0x205000-0x205FFF, part 7: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 p[3];
    s32 kC;
    s8 q[0x4EB];
    u8 a4FB;
    u8 a4FC;
    u8 a4FD;
    u8 a4FE;
    s8 r;
    u8 a500;
    u8 a501;
} G__205D60;

extern G__205D60 *D_01C09BF8;

extern void func_00205D60(u8, u8);

/* 0x205D60 */
void func_00205D60(u8 a, u8 b) {
    s32 same = (a == D_01C09BF8->a500) && (b == D_01C09BF8->a501);
    if (D_01C09BF8->kC) {
        D_01C09BF8->a4FB = 0;
        D_01C09BF8->a4FD = 0xE;
        if (D_01C09BF8->a501 < b) {
            D_01C09BF8->a4FC = D_01C09BF8->a501;
            D_01C09BF8->a4FE = b;
        } else {
            D_01C09BF8->a4FC = b;
            D_01C09BF8->a4FE = D_01C09BF8->a501;
        }
    } else if (same) {
        D_01C09BF8->a4FB = (D_01C09BF8->a4FD = D_01C09BF8->a500);
        D_01C09BF8->a4FC = (D_01C09BF8->a4FE = D_01C09BF8->a501);
    } else {
        if (D_01C09BF8->a500 < a) {
            D_01C09BF8->a4FB = D_01C09BF8->a500;
            D_01C09BF8->a4FD = a;
        } else {
            D_01C09BF8->a4FB = a;
            D_01C09BF8->a4FD = D_01C09BF8->a500;
        }
        if (D_01C09BF8->a501 < b) {
            D_01C09BF8->a4FC = D_01C09BF8->a501;
            D_01C09BF8->a4FE = b;
        } else {
            D_01C09BF8->a4FC = b;
            D_01C09BF8->a4FE = D_01C09BF8->a501;
        }
    }
}
