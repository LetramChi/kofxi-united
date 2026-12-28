/* 0x13B000-0x13BFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s8 D_00415BF0;

extern s32 team_debug_set(s32, s32);
extern s32 cpu_character_deck_shuffle();
extern s32 cpu_character_deck_next();
extern void cpu_character_deck_start(s32);

/* 0x13B420 */
void cpu_character_deck_start(s32 arg0) {
    D_00415BF0 = 0;
    cpu_character_deck_shuffle();
    team_debug_set(arg0, cpu_character_deck_next() & 0xFF);
}
