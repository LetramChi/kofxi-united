/* 0x351000-0x351FFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 g_task_shared;
extern s32 D_01DFBE84;
extern s32 D_01DFBE88;
extern s32 D_01DFBE8C;
extern s8 teams[];
extern u8 g_network_rival_side;
extern u8 g_network_side;

extern void texture_reads_forget(void);
extern void match_same_colors_change(void);
extern void match_color_sets_arrange(void);
extern void match_color_sets_exchange();
extern void task_set_next(s8 *);

/* 0x3515D0 */
void match_color_sets_arrange(void) {
    s8 *var_s1;
    s32 var_a1;
    s32 var_v1;
    s32 var_a0;
    s32 var_v1_2;
    s8 *var_s0;

    var_s1 = teams + (g_network_side * 0x248);
    var_s0 = teams + (g_network_rival_side * 0x248);
    match_same_colors_change();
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
    g_task_shared = var_a1 * 0x10;
    D_01DFBE84 = 0;
    D_01DFBE88 = var_a0 * 0x10;
    D_01DFBE8C = 0;
    texture_reads_forget();
    task_set_next((s8 *)match_color_sets_exchange);
}
