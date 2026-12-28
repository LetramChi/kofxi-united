/* 0x301000-0x301FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_01CB0CB0[];
extern s32 D_01CB0CE0[];
extern s8 D_01CC1E80[][0x60];
extern s8 D_01CC2180[][0x60];

extern void sceGsSetDefLoadImage(void *, s16, s32, s32, s32, s32, s32, s32);
extern void menu_page_set(u8, s32);
extern void menu_packet_begin(void);
extern void menu_quads_clear(void);

/* 0x3019D0 */
void menu_page_set(u8 i, s32 at) {
    sceGsSetDefLoadImage(D_01CC2180[i], i * 512 + 0x3480, 4, 0x13, 0, 0, 0x100, 0x200);
    sceGsSetDefLoadImage(D_01CC1E80[i], i * 4 + 0x3E80, 1, 0, 0, 0, 16, 16);
    D_01CB0CE0[i] = at;
    D_01CB0CB0[i] = at + 0x400;
    menu_packet_begin();
    menu_quads_clear();
}
