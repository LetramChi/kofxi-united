/* 0x32D000-0x32DFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u16 a;
    u16 b;
    u16 c;
    u16 d;
} E_32DEE0;

extern E_32DEE0 *D_01DA4790;
extern s32 D_01DCF368;
extern s8 D_003D1820[];
extern s8 g_preloaded_characters;
extern s8 D_01DCF3C0[];
extern s8 D_01DDE760[];
extern u8 g_game_settings;
extern u8 g_preloaded_files;

extern s32 file_load_checked(s32, s32);
extern s32 palettes_file_load(void);
extern void sceGsSyncPath(s32, s32);
extern void sceGsSetDefLoadImage(void *, s16, s32, s32, s32, s32, s32, s32);
extern void sceGsExecLoadImage(void *, void *);
extern void ps2_FlushCache(s32);
extern void file_slot_set(s32, s32);
extern void preloaded_free(void);
extern void cell_picture_send(u16, u16, E_32DEE0 *, s8 *);
extern void syFree(s32);

/* 0x32D170 */
s32 palettes_file_load(void) {
    s32 temp_v0;

    temp_v0 = file_load_checked((s32)(D_003D1820 + (g_game_settings * 0x14)), 0x400000);
    D_01DCF368 = temp_v0;
    file_slot_set(5, temp_v0);
    return 1;
}

/* 0x32D220 */
void preloaded_free(void) {
    s32 temp_a0;
    s32 var_s2;
    s32 *var_s1;
    u8 *var_s0;

    var_s2 = 0;
    var_s1 = &g_preloaded_files;
    var_s0 = &g_preloaded_characters;
    do {
        temp_a0 = *var_s1;
        if (temp_a0 != 0) {
            syFree(temp_a0);
        }
        *var_s0 = 0xFF;
        var_s2 += 1;
        *var_s1 = 0;
        var_s1 += 1;
        var_s0 += 1;
    } while (var_s2 < 3);
}

/* 0x32DEE0 */
void cell_picture_send(u16 u, u16 v, E_32DEE0 *p, s8 *b) {
    s8 *s;
    u16 x, y, h, n;
    if (p == D_01DA4790) {
        return;
    }
    if (p->a && p->b == 0) {
        n = p->a;
        p++;
        s = b + n * 64 / 2;
        sceGsSetDefLoadImage(D_01DDE760, 0x3480, 8, 0x14, 0, 0, (s16)(u * 8), (s16)(v * 8));
        ps2_FlushCache(0);
        sceGsExecLoadImage(D_01DDE760, s);
        sceGsSyncPath(0, 0);
    } else {
        sceGsSetDefLoadImage(D_01DDE760, 0x3480, 8, 0x14, 0, 0, (s16)(u * 8 + 8), (s16)(v * 8 + 8));
        ps2_FlushCache(0);
        sceGsExecLoadImage(D_01DDE760, D_01DCF3C0);
        sceGsSyncPath(0, 0);
        for (; p->a;) {
            h = p->b;
            {
                u16 n = p->a;
                y = p->c;
                x = p->d;
                p++;
                s = b + (n << 6) / 2;
            }
            sceGsSetDefLoadImage(D_01DDE760, 0x3480, 8, 0x14, (s16)(y * 8), (s16)(x * 8), 8, (s16)(h * 8));
            ps2_FlushCache(0);
            sceGsExecLoadImage(D_01DDE760, s);
            sceGsSyncPath(0, 0);
        }
    }
    D_01DA4790 = p;
}
