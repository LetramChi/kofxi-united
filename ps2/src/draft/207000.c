/* 0x207000-0x207FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef int __attribute__((mode(TI))) s128_1A0F90;

extern s32 *g_packet_at;
extern s32 g_dma_gif;
extern s32 g_colorset;
extern s32 D_700000C0[];
extern s32 D_700000D0[];
extern s32 D_70000160[];
extern u16 save_unlock_mask;
#ifdef KOFXI_PORT
extern u16 port_unlocked(void);           /* with what the player's options open; the save keeps its own */
#else
#define port_unlocked() save_unlock_mask
#endif
extern u8 g_menu_step;
extern volatile u8 g_options_display;

extern s32 colorset_fighter_draw(s32);
extern s32 character_unlocked(s32);
extern void sceDmaSend(s32, void *);
extern void ps2_FlushCache(s32);
extern void colorset_fighter_frame(void);
extern void colorset_buttons_draw(void);
extern void colorset_name_plate_draw(void);
extern void colorset_fighter_frame_draw(void);
extern void colorset_panel_task(void);
extern void colorset_background_run(void);
extern void colorset_rectangle_draw(s16 *, s16 *, u8, u8, u8, u8);
extern void texture_queue_run(void);
extern void menu_screen_picture_draw(void);
extern void scene3d_draw_ask(void);

/* 0x2076C0 */
void colorset_fighter_frame_draw(void) {
    colorset_fighter_frame();
    colorset_fighter_draw(g_colorset + 0x824);
}

/* 0x2076F0 */
s32 character_unlocked(s32 arg0) {
    s32 var_a0;
    s32 var_v0;

    var_a0 = arg0;
    if (var_a0 < 0x21) {
        return 1;
    }
    if (var_a0 == 0xFF) {
        return 1;
    }
    if (var_a0 > 40) {
        var_a0 -= 1;
    }
    var_v0 = 1;
    if ((1 << (var_a0 - 0x21)) & (port_unlocked() & 0x3FFF)) {
        return var_v0;
    }
    var_v0 = 0;
    return var_v0;
}

/* 0x207C70 */
void colorset_panel_task(void) {
    colorset_name_plate_draw();
    colorset_buttons_draw();
}

/* 0x207CA0 */
void colorset_background_run(void) {
    scene3d_draw_ask();
    if (g_menu_step != 0) {
        texture_queue_run();
        return;
    }
    menu_screen_picture_draw();
}

/* 0x207CF0 */
void colorset_rectangle_draw(s16 *xs, s16 *ys, u8 r, u8 g, u8 b, u8 a) {
    s32 y;
    g_packet_at = D_700000D0;
    ((u64 *)g_packet_at)[0] = (((u64)0x80264000) << 32) | 0x8001;
    ((u64 *)g_packet_at)[1] = 0x51515151;
    g_packet_at += 4;
    for (y = 0; y < 4; y++) {
        g_packet_at[0] = r;
        g_packet_at[1] = g;
        g_packet_at[2] = b;
        g_packet_at[3] = a;
        g_packet_at += 4;
        g_packet_at[0] = (xs[y] * 16) + 0x6C00;
        g_packet_at[1] = (g_options_display) ? ((((((s32)((ys[y] * 16) + 0x7100)) - 0x8000) * 448) / 480) + 0x8000)
                                     : ((ys[y] * 16) + 0x7100);
        g_packet_at[2] = 0xFFFFA833;
        g_packet_at[3] = 0;
        g_packet_at += 4;
    }
    *((s128_1A0F90 *)D_700000C0) = 0;
    D_700000C0[0] = 0x10000009;
    *((s128_1A0F90 *)D_70000160) = 0;
    D_70000160[0] = 0x70000000;
    ps2_FlushCache(0);
    sceDmaSend(g_dma_gif, D_700000C0);
    while ((*((volatile s32 *)0x1000A000)) & 0x100)
        ;
}
