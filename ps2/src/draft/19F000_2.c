/* 0x19F000-0x19FFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern u8 game_mode;

extern s32 random_table_next();
extern s32 njRandom();
extern void random_number(void);

/* 0x19F230 */
void random_number(void) {
    if (game_mode != 0xD) {
        njRandom();
        return;
    }
    random_table_next();
}
