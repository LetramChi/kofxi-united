/* 0x18D000-0x18DFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_009BB840;
extern s32 D_009BB848;
extern s32 D_009BB850;
extern s32 D_009BBBF0;
extern s32 D_009BBBF8;
extern s32 D_009BBC00;
extern s8 D_009BDBBC[];

extern s32 func_0018D640(void);
extern s32 func_0018D6C0(void);
extern s32 func_0018D6F0(void);
extern s32 func_0018DE80(s8 *);
extern s32 func_0032C8B0(s32, s32);

/* 0x18D640 */
s32 func_0018D640(void) {
    D_009BB840 = func_0032C8B0(5, 6);
    D_009BB850 = func_0032C8B0(5, 7);
    D_009BB848 = func_0032C8B0(5, 8);
    D_009BBBF8 = func_0032C8B0(5, 9);
    D_009BBBF0 = func_0032C8B0(5, 0xA);
    return 1;
}

/* 0x18D6C0 */
s32 func_0018D6C0(void) {
    D_009BBC00 = func_0032C8B0(5, 5);
    return 1;
}

/* 0x18D6F0 */
s32 func_0018D6F0(void) {
    return 1;
}

/* 0x18DE80 */
s32 func_0018DE80(s8 *arg0) {
    s32 var_v0;

    var_v0 = FIELD(arg0, s32, 0xDC);
    if (var_v0 & 0xC00) {
        var_v0 = FIELD(FIELD(*(s32 *)(D_009BDBBC + (((u32)(var_v0 & 0xC) >> 2) * 0x248)), s8 *, 0x10), s32, 0xDC);
    }
    return var_v0;
}
