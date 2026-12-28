/* 0x341000-0x341FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef int __attribute__((mode(TI))) s128_1A0F90;

extern s32 *D_01DDEA48;
extern u32 g_dma_gif;
extern u32 D_01DDE900;

extern void sceDmaSend(s32, u32);
extern void ps2_FlushCache(u8);
extern void gallery_packet_begin(void);
extern void gallery_packet_send(void);

/* 0x341860 */
void gallery_packet_send(void) {
    s8 w2773 = 0;
    *((s128_1A0F90 *)D_01DDEA48) = 0;
    *D_01DDEA48 = (D_01DDE900 * 0xC) + 0x10000000;
    *((s128_1A0F90 *)(((u8 *)(D_01DDEA48 + 0x4)) + (D_01DDE900 * 0xC0))) = w2773;
    *((s32 *)(((u8 *)(D_01DDEA48 + 0x4)) + (D_01DDE900 * 0xC0))) = 0x70000000;
    ps2_FlushCache(w2773 = w2773);
    sceDmaSend(g_dma_gif, (u32)D_01DDEA48);
    while ((*((volatile s32 *)0x1000A000)) & 0x100) {
    }
    gallery_packet_begin();
}
