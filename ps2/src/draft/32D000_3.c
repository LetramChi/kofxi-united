/* 0x32D000-0x32DFFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_009E9708[];
extern u8 D_009E9700[];

extern s32 func_0032D2A0(u8);
extern s32 func_0032D390(void);

/* 0x32D2A0 */
s32 func_0032D2A0(u8 c) {
    s32 i;
    if (c == 0xFF) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        if (D_009E9700[i] == c) {
            return D_009E9708[i];
        }
    }
    return 0;
}

/* 0x32D390 */
s32 func_0032D390(void) {
    s32 n = 0;
    s32 i;
    for (i = 0; i < 3; i++) {
        if (D_009E9700[i] == 0xFF) {
            n++;
        }
    }
    return n;
}
