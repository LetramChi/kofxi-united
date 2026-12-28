/* 0x305000-0x305FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 jtbl_01D11D40;
extern u16 pads[][6];
extern u8 g_paused;
extern u8 game_mode;

extern void vibration_stop(void);
extern void pause_end(void);
extern void pause_function_set(s32);

/* 0x305940 */
void pause_end(void) {
    s8 t226;
    vibration_stop();
    if (game_mode == 8) {
        pads[0][1] &= ~9;
        t226 = ~9;
        pads[1][1] &= t226;
        g_paused = 0;
    } else {
        pads[0][1] &= ~9;
        pads[1][1] &= ~9;
        g_paused = 0;
    }
}

/* 0x3059E0 */
void pause_function_set(s32 arg0) {
    jtbl_01D11D40 = arg0;
}
