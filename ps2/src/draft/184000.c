/* 0x184000-0x184FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s8 D_009BDBB4[];

extern void side_wait_round(s8 *);
extern void side_state_draw_bit(s8 *);

/* 0x184EF0 */
void side_state_draw_bit(s8 *arg0) {
    s8 *temp_a1;

    temp_a1 = FIELD(*(s32 *)(D_009BDBB4 + (*FIELD(arg0, u8 *, 0x10) * 0x248)), s8 *, 0x10);
    FIELD(temp_a1, u16, 0x3A4) = (u16)(FIELD(temp_a1, u16, 0x3A4) & ~0x20);
    side_wait_round(arg0);
}
