/* 0x351000-0x351FFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_01DFBE80;
extern s32 D_01DFBE84;
extern s32 D_01DFBE88;
extern s32 D_01DFBE8C;
extern s8 teams[];
extern u8 D_009E9488;
extern u8 D_009E9490;

extern void func_00350D80(void);
extern void func_00351510(void);
extern void func_003515D0(void);
extern void func_003516E0();
extern void task_set_next(s8 *);

/* 0x3515D0 */
void func_003515D0(void) {
    s8 *var_s1;
    s32 var_a1;
    s32 var_v1;
    s32 var_a0;
    s32 var_v1_2;
    s8 *var_s0;

    var_s1 = teams + (D_009E9490 * 0x248);
    var_s0 = teams + (D_009E9488 * 0x248);
    func_00351510();
    var_a1 = 0;
    var_v1 = 0;
    do {
        if ((s32)FIELD(var_s1, u8, 0x151) >= 0xC) {
            var_a1 += 1;
        }
        var_v1 += 1;
        var_s1 += 0x20;
    } while (var_v1 < 3);
    var_a0 = 0;
    var_v1_2 = 0;
    do {
        if ((s32)FIELD(var_s0, u8, 0x151) >= 0xC) {
            var_a0 += 1;
        }
        var_v1_2 += 1;
        var_s0 += 0x20;
    } while (var_v1_2 < 3);
    D_01DFBE80 = var_a1 * 0x10;
    D_01DFBE84 = 0;
    D_01DFBE88 = var_a0 * 0x10;
    D_01DFBE8C = 0;
    func_00350D80();
    task_set_next((s8 *)func_003516E0);
}
