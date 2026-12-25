/* 0x337000-0x337FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[0xDC];
    s32 vDC;
    s8 b[0x12C];
    s16 v20C;
    s8 c[6];
    s32 v214;
    s8 d[8];
    s32 v220;
    s8 e[4];
    s16 v228;
    s16 v22A;
    s8 f[12];
    s32 v238;
    s8 g[0x254];
    s32 v490;
} O_337CB0;

extern s32 func_00171AB0(s32);
extern void func_0016A220(s32, s32, s32, s32);
extern void func_00337CB0(s32, O_337CB0 *);

/* 0x337CB0 */
void func_00337CB0(s32 k, O_337CB0 *o) {
    s32 p = func_00171AB0(o->vDC);
    s32 q = k / 3;
    if (o->v214 == 1 && !(o->v490 & 0x2000)) {
        switch (q) {
        case 0:
        case 1:
            func_0016A220(p, 0, 0, 1);
            func_0016A220(p, 3, 0, 1);
            o->v238 = 0;
            o->v214 = 0;
            break;
        case 2:
            func_0016A220(p, 0, 0, 1);
            func_0016A220(p, 48, 0, 1);
            func_0016A220(p, 3, 0, 1);
            o->v214 = 0;
            break;
        case 3:
            func_0016A220(p, 0, 0, 1);
            func_0016A220(p, 48, 0, 1);
            func_0016A220(p, 3, 0, 1);
            o->v214 = 20;
            break;
        }
        o->v20C = 6;
        o->v220 = 0;
        o->v22A = o->v228;
        o->v228 = 0;
    } else if (q == 3) {
        if (o->v214 != 0 || (o->v490 & 0x2000)) {
            if (o->v214 > 0) {
                o->v214--;
            }
            func_0016A220(p, 3, 0, 1);
        }
    }
}
