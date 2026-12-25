/* 0x18E000-0x18EFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern u8 D_009BBCC0[];

extern s32 func_0018E750(s32);
extern s32 func_001A3DB0(s32, s32);
extern s32 func_001A4370();
extern s32 syMalloc(s32);
extern u8 func_0018E7A0(void);

/* 0x18E750 */
s32 func_0018E750(s32 arg0) {
    s32 temp_v0;

    temp_v0 = syMalloc(func_001A4370());
    func_001A3DB0(arg0, temp_v0);
    return temp_v0;
}

/* 0x18E7A0 */
u8 func_0018E7A0(void) {
    u8 n;
    s32 i;
    s32 ok;
    for (n = 0; n < 32; n++) {
        u8 *p;
        ok = 1;
        p = D_009BBCC0;
        for (i = 0; i < 128; i++) {
            if (*p++ == n) {
                ok = 0;
            }
        }
        if (ok) {
            return n;
        }
    }
    return 0xFF;
}
