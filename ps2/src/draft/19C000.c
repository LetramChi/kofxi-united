/* 0x19C000-0x19CFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern u8 g_game_settings;

extern void lifebar_place_set(s8 *, s32);

/* 0x19CEF0 */
void lifebar_place_set(s8 *arg0, s32 arg1) {
    struct {
        s8 pad[0x100];
        struct {
            s16 f0;
            s8 pad2[2];
            s16 f4;
            s8 pad6[2];
        } e[1];
    } *el = (void *)arg0;

    el->e[arg1 & 0xFFFF].f0 = 0x243;
    el->e[arg1 & 0xFFFF].f4 = 0x12C;
    if (g_game_settings == 0) {
        el->e[arg1 & 0xFFFF].f4 = 0x258;
    }
    FIELD(arg0, s8, 0xF7) = 1;
    FIELD(arg0, s32, 0x498) = (s32)(FIELD(arg0, s32, 0x498) | 0x40);
}
