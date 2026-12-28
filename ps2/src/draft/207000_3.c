/* 0x207000-0x207FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef int __attribute__((mode(TI))) s128_1A0F90;
typedef union {
    s128_1A0F90 q;
    s32 w[4];
    u64 d[2];
    s64 s[2];
} QW_207F10;
typedef struct {
    s16 a[4];
} R4_207F10;
typedef struct {
    s8 q[0x502];
    u8 k502;
} G_207F10;

extern G_207F10 *g_colorset;
extern s16 D_0039A368[];
extern s16 D_0039A370[];
extern s16 D_0039A378[];
extern s32 *g_text_packet;
extern s32 g_dma_gif;
extern s32 D_009EB7E8;
extern s32 g_menu_layers;
extern s32 D_01C0A068;
extern s8 *g_text_packet_at;
extern u8 D_0039A360[][3];
extern u8 g_menu_step;

extern void sceDmaSend(s32, void *);
extern void ps2_FlushCache(s32);
extern void colorset_fighter_frame_draw(void);
extern void colorset_rectangle_draw(s16 *, s16 *, u8, u8, u8, u8);
extern void colorset_screen_draw(void);
extern void menu_background_draw(s32);
extern void menu_texture_page_send(s32, s32);
extern void menu_quads_frame(void);

/* 0x207F10 */
void colorset_screen_draw(void) {
    s32 i;
    s16 ys[4] = {40, 40, 0, 0};
    ys[3] = (ys[2] = (g_colorset->k502 * 16) + 0x3C);
    colorset_rectangle_draw(D_0039A368, D_0039A370, 0, 0, 0, 0x40);
    menu_quads_frame();
    if (g_menu_layers & 1) {
        menu_background_draw(D_009EB7E8);
    }
    if (g_menu_step) {
        colorset_rectangle_draw(D_0039A378, ys, 0x22, 0x22, 0x22, 0x80);
        colorset_fighter_frame_draw();
    }
    if (D_01C0A068) {
        for (i = 0; i < 3; i++) {
            menu_texture_page_send(i, (*(D_0039A360 + g_menu_step))[i]);
        }
        *((s128_1A0F90 *)g_text_packet) = 0;
        i = (g_text_packet_at - g_text_packet) / 16;
        *g_text_packet = i + 0x0FFFFFFF;
        *((s128_1A0F90 *)(((s8 *)g_text_packet) + (i * 16))) = 0;
        *((s32 *)((i * 16) + ((s8 *)g_text_packet))) = 0x70000000;
        ps2_FlushCache(0);
        sceDmaSend(g_dma_gif, g_text_packet);
    }
    g_menu_layers = 0;
    D_01C0A068 = 0;
    g_text_packet_at = ((s8 *)g_text_packet) + 0x10;
    while ((*((volatile s32 *)0x1000A000)) & 0x100) {
    }
}
