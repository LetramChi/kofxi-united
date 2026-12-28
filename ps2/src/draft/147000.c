/* 0x147000-0x147FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s16 g_script_area;
extern s16 D_00415CCA;
extern s8 D_00415CD0;
extern u16 D_00415CCC;
extern u16 D_00415CCE;

extern s32 script_cmd_area_set2(void *);

/* 0x147710 */
s32 script_cmd_area_set2(void *arg0) {
    g_script_area = FIELD(arg0, s16, 0);
    D_00415CCA = FIELD(arg0, s16, 2);
    D_00415CCC = FIELD(arg0, u16, 4);
    D_00415CCE = FIELD(arg0, u16, 6);
    D_00415CD0 = (s8)FIELD(arg0, u16, 8);
    return 5;
}
