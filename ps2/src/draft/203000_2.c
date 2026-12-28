/* 0x203000-0x203FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 w0;
    s8 p4[0x58];
    s32 w5C;
    s8 p60[0x2E];
    u8 pal[0x400];
    s8 p48E[0x74];
    u8 n;
    s8 p503;
    u16 k[16];
    u8 ix[0x3EA][1];
    u16 h90E;
    s8 p910[0x188];
    u16 hA98;
} CC_203EA0;

extern CC_203EA0 *g_colorset;
extern s8 *D_009BBDC8;
extern s8 *D_009EB7E0;
extern s8 D_003EF798[];
extern s8 D_003EF7A8[];
extern u16 *D_009EB7C8;
extern u8 g_colorset_order[];
extern u8 g_character_slot[];
extern u8 D_009BDC9D;
extern u8 g_character_palettes[][0x400];

extern s32 disc_file_read(s8 *, void *);
extern s32 sprintf(s8 *, s8 *, ...);
extern void *memcpy(void *, void *, u32);
extern void character_sections_find(s32, s32);
extern void colorset_fighter_setup(void);
extern void colorset_motion_start(s32);
extern void colorset_character_load(s32);

/* 0x203EA0 */
void colorset_character_load(s32 n) {
    s8 nm[0x100];
    s32 i;
    u16 k;
    if (n > 23) {
        sprintf(nm, D_003EF798, n);
    } else {
        sprintf(nm, D_003EF7A8, n);
    }
    D_009BBDC8 = D_009EB7E0;
    g_character_slot[n] = 0;
    disc_file_read(nm, D_009EB7E0);
    character_sections_find(n, 0);
    g_colorset->h90E = n;
    g_colorset->hA98 = 0;
    D_009BDC9D = 0;
    colorset_fighter_setup();
    g_colorset->n = 0;
    g_colorset->w5C = n;
    for (i = 0; i < 16; i++) {
        k = D_009EB7C8[i + (g_colorset_order[g_colorset->w0] * 16)];
        if (k != 0xFFFF) {
            (((u8 *)g_colorset) + (n * 16))[g_colorset->n + 0x524] = i;
            g_colorset->k[g_colorset->n++] = k;
        }
    }
    colorset_motion_start(D_009EB7C8[g_colorset_order[g_colorset->w0] * 16]);
    memcpy(g_colorset->pal, g_character_palettes[n], 0x400);
}
