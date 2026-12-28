/* 0x192000-0x192FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern u8 game_mode;

extern s32 mode_counts_wins(void);

/* 0x192D60 */
s32 mode_counts_wins(void) {
    if ((game_mode != 5) && (game_mode != 3) && (game_mode != 1)) {
        return 0;
    }
    return 1;
}
