/* 0x20C000-0x20CFFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef int __attribute__((mode(TI))) s128_1A0F90;
typedef union {
    s128_1A0F90 q;
    s32 w[4];
} QW_20C040;

extern QW_20C040 *g_text_packet_at;
extern QW_20C040 *g_text_packet;
extern QW_20C040 D_700000C0[];
extern s32 g_dma_gif;

extern void sceDmaSend(s32, void *);
extern void ps2_FlushCache(s32);
extern void wins_glyph_draw(s32, s32, s32);
extern void wins_text_draw(s32, s32, u16 *);

/* 0x20CB50 */
void wins_text_draw(s32 x, s32 y, u16 *s) {
    s32 n;
    g_text_packet = &D_700000C0[0];
    for (g_text_packet_at = g_text_packet + 1; (*s) != 0xFFFF; x += 0x10) {
        wins_glyph_draw(x, y, *s);
        s++;
    }
    g_text_packet->q = 0;
    n = g_text_packet_at - g_text_packet;
    g_text_packet->w[0] = n + 0x0FFFFFFF;
    g_text_packet[n].q = 0;
    g_text_packet[n].w[0] = 0x70000000;
    ps2_FlushCache(0);
    sceDmaSend(g_dma_gif, g_text_packet);
}
