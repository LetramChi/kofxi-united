/* 0x20C000-0x20CFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 g_tile_packet_at;
extern s32 g_tile_packet;

extern void sceGsSyncPath(s32, u16);
extern void sceGsSetDefLoadImage(void *, s16, s32, s32, s32, s32, s32, s32);
extern void sceGsExecLoadImage(void *, void *);
extern void ps2_FlushCache(u32);
extern void menu_tiles_begin(void);
extern void menu_clut_send(s8 *);

/* 0x20C0F0 */
void menu_tiles_begin(void) {
    g_tile_packet_at = g_tile_packet + 0x10;
}

/* 0x20C110 */
void menu_clut_send(s8 *px) {
    s8 pk[0x60];
    sceGsSetDefLoadImage(pk, 0x3E80, 1, 0, 0, 0, 16, 16);
    ps2_FlushCache(0);
    sceGsExecLoadImage(pk, px);
    sceGsSyncPath(0, 0);
}
