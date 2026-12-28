/* 0x32D000-0x32DFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 g_preloaded_files;
extern s32 D_009E970C;
extern s32 D_009E9710;
extern s32 D_01DCF368;
extern s8 D_003D1820[];
extern s8 D_004045E8[];
extern s8 D_004045F8[];
extern s8 D_00404608[];
extern s8 D_00404618[];
extern s8 g_file_slots[];
extern s8 D_01DDE700[];
extern u16 *D_01DA4780;
extern u16 D_01DCF370;
extern u32 D_01DCF398;
extern u32 D_01DDE4C0[];
extern u8 g_game_settings;
extern u8 g_preloaded_characters;
extern u8 D_009E9701;
extern u8 D_009E9702;

extern s32 file_slots_clear();
extern s32 file_load_queue(s8 *, s8 *, s32 *);
extern s32 file_slot_set(s32, s32);
extern s32 hud_load(void);
extern s32 preloaded_free_slot(void);
extern s8 file_slots_status(s32, s32);
extern void sceGsSyncPath(s32, s32);
extern void sceGsSetDefLoadImage(void *, s16, s32, s32, s32, s32, s16, s16);
extern void sceGsExecLoadImage(void *, void *);
extern void ps2_FlushCache(s32);
extern void file_slot_free(s32);
extern void character_file_name(s8 *, s64, s32, s64);
extern void hud_files_free(void);
extern void preloaded_clear(void);
extern void cell_palette_send(u16 *, u32);
extern void sprintf(s8 *, s32, s64, s64);

/* 0x32D010 */
void character_file_name(s8 *arg0, s64 arg1, s32 arg2, s64 arg3) {
    if (g_game_settings == 0) {
        if (arg1 < 0x18) {
            sprintf(arg0, (s32)D_004045E8, arg1, arg3);
            return;
        }
        sprintf(arg0, (s32)D_004045F8, arg1, arg3);
        return;
    }
    if (arg1 < 0x18) {
        sprintf(arg0, (s32)D_00404608, arg1, arg3);
        return;
    }
    sprintf(arg0, (s32)D_00404618, arg1, arg3);
}

/* 0x32D0A0 */
s32 hud_load(void) {
    switch (D_01DCF370) {
    case 0:
        file_slots_clear();
        file_load_queue(D_003D1820 + (g_game_settings * 0x14), g_file_slots, &D_01DCF368);
        D_01DCF370 += 1;

    case 1:
        if (file_slots_status(0, 1) != -2) {
            file_slot_set(5, D_01DCF368);
            return 1;
        }
    default:
        return 0;
    }
}

/* 0x32D1D0 */
void hud_files_free(void) {
    file_slot_free(5);
}

/* 0x32D1E0 */
void preloaded_clear(void) {
    g_preloaded_characters = 0xFF;
    g_preloaded_files = 0;
    D_009E9701 = 0xFF;
    D_009E970C = 0;
    D_009E9702 = 0xFF;
    D_009E9710 = 0;
}

/* 0x32D3D0 */
s32 preloaded_free_slot(void) {
    s32 var_v0;
    u8 *var_a1;

    var_v0 = 0;
    var_a1 = &g_preloaded_characters;
loop_1:
    if (*var_a1 == 0xFF) {
        return var_v0;
    }
    var_v0 += 1;
    var_a1 += 1;
    if (var_v0 >= 3) {
        return -1;
    }
    goto loop_1;
    return var_v0;
}

/* 0x32DC80 */
void cell_palette_send(u16 *p, u32 col) {
    s32 cr;
    s32 cg;
    s32 cb;
    s32 i;
    s32 r;
    s32 g;
    s32 b;
    s32 sr;
    s32 sg;
    s32 sb;
    u32 v;
    if (D_01DA4780 == p && col == D_01DCF398) {
        return;
    }
    cr = (col & 0xFF0000) >> 16;
    cg = (col & 0xFF00) >> 8;
    cb = col & 0xFF;
    D_01DDE4C0[0] = 0;
    sb = 0;
    sg = 0;
    sr = 0;
    for (i = 1; i < 16; i++) {
        v = p[i];
        r = ((v >> 10) & 0x1F) * 255 / 31;
        g = ((v >> 5) & 0x1F) * 255 / 31;
        b = (v & 0x1F) * 255 / 31;
        r += cr;
        r = r > 255 ? 255 : r;
        g += cg;
        g = g > 255 ? 255 : g;
        b += cb;
        b = b > 255 ? 255 : b;
        D_01DDE4C0[i] = b << 16 | 0x80000000 | g << 8 | r;
        sr += r;
        sg += g;
        sb += b;
    }
    D_01DDE4C0[0] = (sb / 15) << 16 | (sg / 15) << 8 | (sr / 15);
    sceGsSetDefLoadImage(D_01DDE700, 0x3E80, 1, 0, 0, 0, 8, 2);
    ps2_FlushCache(0);
    sceGsExecLoadImage(D_01DDE700, D_01DDE4C0);
    sceGsSyncPath(0, 0);
    D_01DA4780 = p;
    D_01DCF398 = col;
}
