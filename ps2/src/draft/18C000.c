/* 0x18C000-0x18CFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s8 D_009BDB88[];

extern s16 power_gauge_of(s32, s32);

/* 0x18CC20 */
s16 power_gauge_of(s32 arg0, s32 arg1) {
    return *(s16 *)((arg1 * 4) + (D_009BDB88 + (arg0 * 0x248)));
}
