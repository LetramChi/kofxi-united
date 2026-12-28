/* 0x335000-0x335FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s8 D_003D2290[];

extern void menu_part_draw(s8 *, s32, s32);
extern void menu_quad_add(s32, s32, s16, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void menu_three_letters_draw(s32, s32, s8 *);
extern void ranking_character_draw(s32, s32, s32);

/* 0x335B20 */
void menu_three_letters_draw(s32 x, s32 y, s8 *s) {
    s32 i;
    s32 yy;
    i = 0;
    yy = y - 16;
    do {
        s32 c = *s;
        menu_quad_add(x, yy, 0xA833, 16, 16, (c - 32) % 16 * 16, 0x140 + (c - 32) / 16 * 16, 16, 16, 255, 0, 3);
        i++;
        s++;
        x += 16;
    } while (i < 3);
}

/* 0x335D40 */
void ranking_character_draw(s32 arg0, s32 arg1, s32 arg2) {
    menu_part_draw(D_003D2290 + (((arg2 & 0xFFFF) + 0x11) * 0xC), arg0, arg1);
}
