/* 0x307000-0x307FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef int __attribute__((mode(TI))) s128_1A0F90;
typedef union {
    s128_1A0F90 q;
    s32 w[4];
} QW_20C040;

extern QW_20C040 D_700000C0[];
extern s32 g_dma_gif;
extern u16 g_full_picture_tiles;

extern void sceDmaSend(s32, void *);
extern void ps2_FlushCache(s32);
extern void full_picture_begin(void);
extern void full_picture_send(void);

/* 0x307630 */
void full_picture_send(void) {
    D_700000C0[0].q = 0;
    D_700000C0[0].w[0] = (g_full_picture_tiles * 12) + 0x10000000;
    D_700000C0[(g_full_picture_tiles * 12) + 1].q = 0;
    D_700000C0[(g_full_picture_tiles * 12) + 1].w[0] = 0x70000000;
    ps2_FlushCache(0);
    sceDmaSend(g_dma_gif, D_700000C0);
    while ((*((volatile s32 *)0x1000A000)) & 0x100) {
    }
    full_picture_begin();
}
