/* 0x20E000-0x20EFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u16 id;
    s8 p[14];
} E_20E790;

extern s8 D_01C0A4C0[];

extern s32 layout_item_draw(s32, s32);
extern s32 layout_item_draw_moved(s32, u16 *, s32, s32);
extern s32 menu_choice_draw(s32, u16 *, s32);
extern s32 strcpy(s32, s32);
extern void layout_draw_moved(s32, s32, s32, u16 *);
extern void layout_item_draw_number(s32, s32, s32);
extern void layout_item_draw_turned(s32, E_20E790 *, s32);
extern void layout_draw_turned(s32, E_20E790 *, s32);
extern void menu_choices_draw(s32, s32, u16 *);
extern void network_error_text(s32);

/* 0x20E440 */
void layout_draw_moved(s32 arg0, s32 arg1, s32 arg2, u16 *arg3) {
    u16 *var_s0;

    var_s0 = arg3;
    if (*arg3 != 0xFFFF) {
        do {
            layout_item_draw_moved(arg2, var_s0, arg0, arg1);
            var_s0 += 8;
        } while (*var_s0 != 0xFFFF);
    }
}

/* 0x20E4C0 */
void layout_item_draw_number(s32 arg0, s32 arg1, s32 arg2) {
    layout_item_draw(arg1, arg2 + (arg0 * 0x10));
}

/* 0x20E790 */
void layout_draw_turned(s32 a, E_20E790 *e, s32 b) {
    for (; e->id != 0xFFFF; e++) {
        layout_item_draw_turned(a, e, b);
    }
}

/* 0x20E910 */
void menu_choices_draw(s32 arg0, s32 arg1, u16 *arg2) {
    u16 *var_s1;
    s32 var_s0;

    var_s1 = arg2;
    var_s0 = 0;
    if (*arg2 != 0xFFFF) {
        do {
            menu_choice_draw(arg1, var_s1, var_s0 == arg0);
            var_s1 += 10;
            var_s0 += 1;
        } while (*var_s1 != 0xFFFF);
    }
}

/* 0x20EBA0 */
void network_error_text(s32 arg0) {
    strcpy((s32)D_01C0A4C0, arg0);
}
