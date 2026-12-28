/* 0x12E000-0x12EFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    u8 b4;
    u8 b5;
    u8 b6;
} PC_12ED00;
typedef struct {
    s8 q[0x150];
    u8 b150;
    s8 r[0xF7];
} TT_12ED00;

extern TT_12ED00 teams[];
extern u8 D_0035C2F0[];
extern void *g_palette_file;

extern s32 member_palette_load_other(PC_12ED00 *, u8);
extern void *file_part(s32, s32);
extern void fighter_palette_load(void *, u8, u8, u8, u8);

/* 0x12ED00 */
s32 member_palette_load_other(PC_12ED00 *c, u8 slot) {
#ifndef KOFXI_PORT                      /* the PC port: the same character twice in a team (SAME CHARACTERS) has two colours */
    switch (slot) {
    case 1:
    case 2:
        if (teams[0].b150 == c->b4) {
            return;
        }
        break;
    case 4:
    case 5:
        if (teams[1].b150 == c->b4) {
            return;
        }
        break;
    case 0:
    case 3:
        break;
    }
#endif
    g_palette_file = file_part(5, D_0035C2F0[c->b4]);
    fighter_palette_load(g_palette_file, slot, c->b4, c->b5, c->b6);
    return 1;
}
