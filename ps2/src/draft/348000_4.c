/* 0x348000-0x348FFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[0x40];
    s8 b[0x20];
} R_3483B0;
typedef struct {
    s8 a[16];
} V_30B980;

extern R_3483B0 *D_003D4060;
extern V_30B980 D_003D57E0[];
extern V_30B980 D_003D5830[];
extern V_30B980 D_003D5880[];
extern s32 D_01DE4378;
extern s8 D_003D53D0[];
extern s8 D_003D5580[];
extern s8 D_003D5670[];
extern s8 D_003D56F0[];

extern void func_0020A460(void);
extern void func_0020A660(s32, s32);
extern void func_0020DB00(s32, s32, void *);
extern void func_0020DF80(void *, void *);
extern void func_0020E310(void *, void *);
extern void func_0020E910(s32, void *, void *);
extern void func_003483B0(void);

/* 0x3483B0 */
void func_003483B0(void) {
    s32 i;
    func_0020A460();
    if (D_01DE4378 < 10) {
        func_0020E910(D_01DE4378 % 5, D_003D53D0, D_003D5670);
    } else {
        func_0020E910(D_01DE4378, D_003D53D0, D_003D5670);
    }
    func_0020E910(D_01DE4378, D_003D53D0, D_003D56F0);
    func_0020E310(D_003D53D0, D_003D5580);
    for (i = 0; i < 5; i++) {
        if (D_003D4060[i].a[0] != 0x48) {
            func_0020DF80(D_003D53D0, &D_003D57E0[i]);
            func_0020DF80(D_003D53D0, &D_003D5830[i]);
        } else {
            func_0020A660(3, 5 - i);
            func_0020DB00(0xA0, 0x60 + i * 0x38, D_003D4060[i].b);
            func_0020DF80(D_003D53D0, &D_003D5880[i]);
        }
    }
}
