/* 0x203000-0x203FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s8 *g_colorset;
extern s8 D_003EF788[];
extern s8 g_character_palettes;

extern s32 syMalloc(u32);
extern s64 disc_file_read(s32, s32);
extern s8 *memcpy(s8 *, s8 *, s32);
extern void anim_clear(s8 *);
extern void character_palettes_load(void);
extern void colorset_fighter_reset(void);
extern void colorset_effects_clear(void);
extern void colorset_fighter_setup(void);
extern void colorset_motion_start(s16);
extern void colorset_fighter_frame(void);
extern void syFree(s32);

/* 0x203C50 */
void character_palettes_load(void) {
    s32 temp_v0;

    temp_v0 = syMalloc(0xC800U);
    disc_file_read((s32)D_003EF788, temp_v0);
    memcpy(&g_character_palettes, (s8 *)temp_v0, 0xC000);
    syFree(temp_v0);
}

/* 0x203CB0 */
void colorset_fighter_reset(void) {
    FIELD(g_colorset, s16, 0x824) = 0;
    FIELD(g_colorset, s16, 0x826) = 0;
    FIELD(g_colorset, s8, 0x854) = 1;
    FIELD(g_colorset, s8, 0x855) = 1;
    FIELD(g_colorset, s32, 0x864) = 0;
    FIELD(g_colorset, s32, 0x868) = 0;
    FIELD(g_colorset, s16, 0x860) = 0;
    FIELD(g_colorset, s16, 0x862) = 0;
}

/* 0x203D20 */
void colorset_effects_clear(void) {
    FIELD(g_colorset, u8, 0xADD) = 0xFF;
    FIELD(g_colorset, u8, 0xB05) = 0xFF;
    FIELD(g_colorset, u8, 0xB2D) = 0xFF;
    FIELD(g_colorset, u8, 0xADC) = 0xFF;
    FIELD(g_colorset, u8, 0xB04) = 0xFF;
    FIELD(g_colorset, u8, 0xB2C) = 0xFF;
    FIELD(g_colorset, s8, 0xAD9) = 0;
    FIELD(g_colorset, s8, 0xB01) = 0;
    FIELD(g_colorset, s8, 0xB29) = 0;
}

/* 0x203DA0 */
void colorset_fighter_setup(void) {
    colorset_fighter_reset();
    colorset_effects_clear();
    FIELD(g_colorset, s8, 0xAD0) = 1;
    FIELD(g_colorset, s8, 0xAF8) = 1;
    FIELD(g_colorset, s8, 0xB20) = 1;
    FIELD(g_colorset, s32, 0x900) = 0x100;
    FIELD(g_colorset, s8, 0x8B0) = 2;
    FIELD(g_colorset, s32, 0x8B4) = 0x40000000;
    FIELD(g_colorset, s32, 0x8B8) = 0x40000000;
    FIELD(g_colorset, s32, 0xA94) = 8;
}

/* 0x203E40 */
void colorset_motion_start(s16 arg0) {
    anim_clear(g_colorset + 0xA8C);
    colorset_fighter_setup();
    FIELD(g_colorset, s16, 0xA98) = arg0;
    FIELD(g_colorset, s32, 0x30) = 0;
    colorset_fighter_frame();
}
