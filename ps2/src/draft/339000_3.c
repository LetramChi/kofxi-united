/* 0x339000-0x339FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s8 g_question_answer;

extern void menu_yes_no_draw(s32, s32, s32);
extern void pause_yes_no_draw_low(void);
extern void pause_yes_no_draw_high(void);

/* 0x339FB0 */
void pause_yes_no_draw_low(void) {
    menu_yes_no_draw(0xF8, 0xFE, (s32)g_question_answer);
}

/* 0x339FD0 */
void pause_yes_no_draw_high(void) {
    menu_yes_no_draw(0xF8, 0xEC, (s32)g_question_answer);
}
