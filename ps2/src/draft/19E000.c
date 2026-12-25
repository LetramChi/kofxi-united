/* 0x19E000-0x19EFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s8 D_009BDB5A;
extern s8 D_009BDBA0;
extern s8 D_009BDDA2;
extern s8 D_009BDDE8;
extern u8 sides_in_play;

extern void victory_screen_end(void);

/* 0x19EAF0 */
void victory_screen_end(void) {
    D_009BDB5A = 1;
    D_009BDDA2 = 1;
    sides_in_play |= 3;
    D_009BDBA0 = 0;
    D_009BDDE8 = 0;
}
