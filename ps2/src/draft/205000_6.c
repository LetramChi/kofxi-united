/* 0x205000-0x205FFF, part 6: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[8];
    s32 on;
    s32 c;
    s8 b[12];
    s32 k;
    s8 d[0x45];
    u8 at;
    s8 e[0x493];
    u8 f[9];
} G_205C80;

extern G_205C80 *D_01C09BF8;
extern u8 D_003998A0[];

extern void func_00205C80(u8, u8, u8, u8);

/* 0x205C80 */
void func_00205C80(u8 a, u8 b, u8 c, u8 d) {
    D_01C09BF8->f[0] = D_003998A0[a];
    D_01C09BF8->f[1] = D_01C09BF8->k ? D_01C09BF8->at : b;
    D_01C09BF8->f[4] = c;
    D_01C09BF8->f[2] = c;
    D_01C09BF8->f[7] = c;
    D_01C09BF8->f[5] = d;
    D_01C09BF8->f[3] = d;
    D_01C09BF8->f[8] = d;
    D_01C09BF8->f[6] = D_01C09BF8->k != 0;
    if (D_01C09BF8->c) {
        D_01C09BF8->f[2] = 0;
        D_01C09BF8->f[4] = 14;
    }
    D_01C09BF8->on = 1;
}
