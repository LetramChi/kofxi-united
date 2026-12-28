/* 0x307000-0x307FFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s8 *g_full_picture;
extern s8 D_01D11D50[];
extern volatile u16 g_full_picture_tiles;

extern void sceGsSyncPath(s32, s32);
extern void sceGsSetDefLoadImage(void *, s16, s32, s32, s32, s32, s32, s32);
extern void sceGsExecLoadImage(void *, void *);
extern void ps2_FlushCache(s32);
extern void full_picture_tile_draw(s32, s32);
extern void full_picture_begin(void);
extern void full_picture_send(void);
extern void full_picture_draw(void);

/* 0x3076D0 */
void full_picture_draw(void) {
    u32 j, i;
    full_picture_begin();
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 5; j++) {
            sceGsSetDefLoadImage(D_01D11D50, g_full_picture_tiles * 512 + 0x3480, 4, 0, 0, 0, 0x80, 0x80);
            ps2_FlushCache(0);
            sceGsExecLoadImage(D_01D11D50, g_full_picture + ((j + i * 5) << 16));
            sceGsSyncPath(0, 0);
            full_picture_tile_draw(j, i);
            g_full_picture_tiles++;
            if (g_full_picture_tiles == 2) {
                full_picture_send();
                g_full_picture_tiles = 0;
            }
        }
    }
    full_picture_send();
    g_full_picture_tiles = 0;
}
