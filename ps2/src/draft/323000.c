/* 0x323000-0x323FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    f32 a;
    f32 b;
    f32 c;
    f32 d;
    f32 z;
    f32 e;
} V_3231A0;

extern V_3231A0 D_01DC9410[];

extern void func_003231A0(u16, u16, f32, f32);

/* 0x3231A0 */
void func_003231A0(u16 a, u16 b, f32 x, f32 d) {
    s32 i;
    s32 n = 0;
    for (i = a; i <= b; i++) {
        D_01DC9410[i].z = x + (d * n);
        n++;
    }
    D_01DC9410[31].z = D_01DC9410[19].z;
    D_01DC9410[32].z = D_01DC9410[20].z;
    D_01DC9410[51].z = D_01DC9410[41].z;
    D_01DC9410[52].z = D_01DC9410[42].z;
    D_01DC9410[53].z = D_01DC9410[43].z;
    D_01DC9410[54].z = D_01DC9410[44].z;
    D_01DC9410[55].z = D_01DC9410[45].z;
    D_01DC9410[56].z = D_01DC9410[46].z;
    D_01DC9410[57].z = D_01DC9410[47].z;
    D_01DC9410[58].z = D_01DC9410[48].z;
    D_01DC9410[21].z = D_01DC9410[59].z;
    D_01DC9410[22].z = D_01DC9410[60].z;
    D_01DC9410[23].z = D_01DC9410[61].z;
    D_01DC9410[33].z = D_01DC9410[59].z;
    D_01DC9410[34].z = D_01DC9410[60].z;
    D_01DC9410[35].z = D_01DC9410[61].z;
}
