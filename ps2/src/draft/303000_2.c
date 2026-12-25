/* 0x303000-0x303FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 x[4];
    s32 y[4];
    s32 w;
    s32 h;
    s32 u;
    s32 v;
    s32 uw;
    s32 vh;
    s32 z;
    u8 a;
    u8 b;
    u8 c;
    u8 d;
    s32 e;
} Q_303260_302280;

extern Q_303260_302280 D_01CB0D00[];
extern u32 D_01CB0C60;
extern u32 D_01CB0C68;

extern void func_00301AC0(void);
extern void func_003020A0(void);
extern void func_003021D0(void);
extern void func_00302280(Q_303260_302280 *);
extern void func_00302330(s32);
extern void func_00302410(Q_303260_302280 *);
extern void func_00303170(Q_303260_302280 *, u32);
extern void func_00303260(void);

/* 0x303260 */
void func_00303260(void) {
    u32 i;
    func_00303170(D_01CB0D00, D_01CB0C68);
    D_01CB0C60 = 0;
    func_00301AC0();
    for (i = 0; i < D_01CB0C68; i++) {
        if (D_01CB0D00[i].b & 0x10) {
            if (D_01CB0C60) {
                func_003020A0();
                func_00301AC0();
                D_01CB0C60 = 0;
            }
            func_00302410(&D_01CB0D00[i]);
            func_003021D0();
            func_00301AC0();
        } else if (D_01CB0D00[i].b & 0x20) {
            if (D_01CB0C60) {
                func_003020A0();
                func_00301AC0();
                D_01CB0C60 = 0;
            }
            func_00302410(&D_01CB0D00[i]);
            func_00302280(&D_01CB0D00[i]);
            func_00301AC0();
        } else if (D_01CB0D00[i].b & 0x40) {
            if (D_01CB0C60) {
                func_003020A0();
                func_00301AC0();
                D_01CB0C60 = 0;
            }
            func_00302410(&D_01CB0D00[i]);
            func_00302330(D_01CB0D00[i].b & 15);
            func_00301AC0();
        } else {
            func_00302410(&D_01CB0D00[i]);
            D_01CB0C60++;
            if (D_01CB0C60 >= 0xB8) {
                func_003020A0();
                func_00301AC0();
                D_01CB0C60 = 0;
            }
        }
    }
    if (D_01CB0C60) {
        func_003020A0();
    }
}
