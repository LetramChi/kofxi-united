/* 0x20C000-0x20CFFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef int __attribute__((mode(TI))) s128_1A0F90;

extern s32 *g_text_packet;
extern s8 *g_text_packet_at;
extern u32 g_dma_gif;

extern void sceDmaSend(s32, s32);
extern void ps2_FlushCache(s8);
extern void menu_texture_page_send(s32, s32);
extern void menu_pages_and_text_send(void);

/* 0x20C550 */
void menu_pages_and_text_send(void) {
    s32 temp_v0;
    s128_1A0F90 *temp_v0_2;
    s32 var_s0;
    for (var_s0 = 0; var_s0 < 3; var_s0 += 1) {
        menu_texture_page_send(var_s0, var_s0 + 1);
    }
    *((s128_1A0F90 *)g_text_packet) = 0;
    temp_v0 = g_text_packet_at - g_text_packet;
    var_s0 = temp_v0 >> 4;
    if (temp_v0 < 0) {
        var_s0 = (temp_v0 + 0xF) >> 4;
    }
    *g_text_packet = var_s0 + 0x0FFFFFFF;
    temp_v0_2 = g_text_packet + (var_s0 * 4);
    *temp_v0_2 = 0;
    *((s32 *)temp_v0_2) = 0x70000000;
    ps2_FlushCache(0);
    sceDmaSend(g_dma_gif, (s32)g_text_packet);
}
