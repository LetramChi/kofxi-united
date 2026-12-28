/* 0x20C000-0x20CFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef int __attribute__((mode(TI))) s128_1A0F90;
typedef union {
    s128_1A0F90 q;
    s32 w[4];
} QW_20C040;
typedef union {
    s128_1A0F90 q;
    s32 w[4];
    u64 d[2];
    s64 s[2];
} QW_207F10;
typedef struct {
    u16 x;
    u16 y;
} POS_204890;

extern POS_204890 D_0039A870[];
extern QW_207F10 *g_tile_packet_at;
extern QW_207F10 *g_text_packet_at;
extern QW_20C040 *g_tile_packet;
extern s32 *D_01C0A468;
extern s32 *D_01C0A478;
extern s32 D_0039A850[];
extern s32 D_0039A860[];
extern s32 g_dma_gif;
extern s32 g_tiles_count;
extern s8 *D_009EB7E8;
extern s8 *D_01C0A460;
extern s8 *D_01C0A470;
extern s8 D_01C0A390[];
extern s8 D_01C0A3F0[];
extern s8 D_01CCF500[];
extern s8 D_01CCF900[];
extern u16 D_009E94B0;
extern u16 D_009E94D0;
extern u16 D_009E9510;
extern u16 D_009E9530;
extern u8 g_network_side;
extern u8 D_01C0A450[];
extern volatile u8 g_options_display;

extern void sceGsSyncPath(s32, s32);
extern void sceGsSetDefLoadImage(void *, s16, s32, s32, s32, s32, s32, s32);
extern void sceGsExecLoadImage(void *, void *);
extern void sceDmaSend(s32, void *);
extern void ps2_FlushCache(s32);
extern void menu_background_tile_draw(s32, s32, s32);
extern void menu_message_tile_draw(s32, s32, s32);
extern void menu_tiles_send(void);
extern void menu_tiles_begin(void);
extern void menu_clut_send(s8 *);
extern void menu_background_draw(s8 *);
extern void menu_message_background_draw(s8 *);
extern void menu_texture_page_send(s32, s32);
extern void menu_layer_send(s32);
extern void wins_glyph_draw(s32, s32, u16);
extern void wins_text_draw(s32, s32, u16 *);
extern void wins_font_send(void);
extern void online_names_draw(void);
extern void yes_no_button_draw(u8);

/* 0x20C040 */
void menu_tiles_send(void) {
    g_tile_packet->q = 0;
    g_tile_packet->w[0] = (g_tiles_count * 10) + 0x10000000;
    (&g_tile_packet[(g_tiles_count * 10) + 1])->q = 0;
    (&g_tile_packet[(g_tiles_count * 10) + 1])->w[0] = 0x70000000;
    ps2_FlushCache(0);
    sceDmaSend(g_dma_gif, g_tile_packet);
    while ((*((volatile s32 *)0x1000A000)) & 0x100) {
    }
    menu_tiles_begin();
}

/* 0x20C180 */
void menu_background_draw(s8 *p) {
    s8 t[0x60];
    s8 *q;
    s32 i, j;
    g_tiles_count = 0;
    menu_clut_send(p);
    q = p + 0x400;
    menu_tiles_begin();
    for (i = 0; i < 20; i++) {
        for (j = 0; j < 15; j++) {
            sceGsSyncPath(0, 0);
            sceGsSetDefLoadImage(t, g_tiles_count * 8 + 0x3480, 4, 0x13, 0, 0, 0x20, 0x20);
            ps2_FlushCache(0);
            sceGsExecLoadImage(t, q);
            q += 0x400;
            sceGsSyncPath(0, 0);
            menu_background_tile_draw(i * 32, j * 32, g_tiles_count);
            g_tiles_count++;
            if (g_tiles_count == 32) {
                menu_tiles_send();
                g_tiles_count = 0;
            }
        }
    }
    if (g_tiles_count) {
        menu_tiles_send();
        g_tiles_count = 0;
    }
}

/* 0x20C2E0 */
void menu_message_background_draw(s8 *p) {
    s8 t[0x60];
    s8 *q;
    s32 i, j;
    g_tiles_count = 0;
    menu_clut_send(p);
    q = p + 0x400;
    menu_tiles_begin();
    for (i = 0; i < 20; i++) {
        for (j = 0; j < 14; j++) {
            sceGsSyncPath(0, 0);
            sceGsSetDefLoadImage(t, g_tiles_count * 8 + 0x3480, 4, 0x13, 0, 0, 0x20, 0x20);
            ps2_FlushCache(0);
            sceGsExecLoadImage(t, q);
            q += 0x400;
            sceGsSyncPath(0, 0);
            menu_message_tile_draw(i * 32, j * 32, g_tiles_count);
            g_tiles_count++;
            if (g_tiles_count == 32) {
                menu_tiles_send();
                g_tiles_count = 0;
            }
        }
    }
    if (g_tiles_count) {
        menu_tiles_send();
        g_tiles_count = 0;
    }
}

/* 0x20C440 */
void menu_texture_page_send(s32 k, s32 n) {
    s8 *p;
    if (n == 0) {
        return;
    }
    n--;
    p = (s8 *)((u32)D_009EB7E8 + 0x4B400u + n * 0x20400);
    sceGsSetDefLoadImage(D_01C0A390, D_0039A860[k], 1, 0, 0, 0, 16, 16);
    ps2_FlushCache(0);
    sceGsExecLoadImage(D_01C0A390, p);
    sceGsSyncPath(0, 0);
    sceGsSetDefLoadImage(D_01C0A3F0, D_0039A850[k], 4, 0x13, 0, 0, 0x100, 0x200);
    ps2_FlushCache(0);
    sceGsExecLoadImage(D_01C0A3F0, p + 0x400);
    sceGsSyncPath(0, 0);
}

/* 0x20C600 */
void menu_layer_send(s32 side) {
    s32 i;
    for (i = 0; D_01C0A450[i]; i++) {
        menu_texture_page_send(i, D_01C0A450[i]);
    }
    if (side == 0) {
        i = D_01C0A470 - D_01C0A478;
        *((s128_1A0F90 *)D_01C0A478) = 0;
        i = i / 16;
        *D_01C0A478 = i + 0x0FFFFFFF;
        *((s128_1A0F90 *)((i * 16) + ((s8 *)D_01C0A478))) = 0;
        *((s32 *)(((s8 *)D_01C0A478) + (i * 16))) = 0x70000000;
        ps2_FlushCache(0);
        sceDmaSend(g_dma_gif, D_01C0A478);
    } else {
        i = D_01C0A460 - D_01C0A468;
        *((s128_1A0F90 *)D_01C0A468) = 0;
        i = i / 16;
        *D_01C0A468 = i + 0x0FFFFFFF;
        *((s128_1A0F90 *)(((s8 *)D_01C0A468) + (i * 16))) = 0;
        *((s32 *)(((s8 *)D_01C0A468) + (i * 16))) = 0x70000000;
        ps2_FlushCache(0);
        sceDmaSend(g_dma_gif, D_01C0A468);
    }
}

/* 0x20C760 */
void wins_glyph_draw(s32 x, s32 y, u16 n) {
    u64 f;
    s32 u;
    s32 v;
    if (n < 272) {
        u = n % 16;
        v = (n / 16) + 4;
    } else if (n < 288) {
        u = n % 16;
        v = 0x1F;
    } else {
        u = n % 16;
        v = 0x15;
    }
    g_text_packet_at[0].d[0] = (((u64)0x10000000) << 32) | 4;
    g_text_packet_at[0].d[1] = 0xE;
    g_text_packet_at[1].d[0] = 0;
    g_text_packet_at[1].d[1] = 0x3F;
    g_text_packet_at[2].d[0] = (((u64)0x2007D006) << 32) | 0x61313480;
    g_text_packet_at[2].d[1] = 6;
    f = (g_options_display) ? (1) : (0);
    g_text_packet_at[3].d[0] = (f << 5) | (f << 6);
    g_text_packet_at[3].d[1] = 0x14;
    g_text_packet_at[4].d[0] = 5;
    g_text_packet_at[4].d[1] = 8;
    g_text_packet_at[5].d[0] = (((u64)0x60AB4000) << 32) | 0x8001;
    g_text_packet_at[5].d[1] = 0x413413;
    g_text_packet_at += 6;
    g_text_packet_at[0].w[0] = ((u * 16) * 16) + 8;
    g_text_packet_at[0].w[1] = ((v * 16) * 16) + 8;
    g_text_packet_at[0].w[2] = 0;
    g_text_packet_at[0].w[3] = 0;
    g_text_packet_at += 1;
    g_text_packet_at[0].w[0] = 0x80;
    g_text_packet_at[0].w[1] = 0x80;
    g_text_packet_at[0].w[2] = 0x80;
    g_text_packet_at[0].w[3] = 0x80;
    g_text_packet_at += 1;
    g_text_packet_at[0].w[0] = (x * 16) + 0x6C00;
    g_text_packet_at[0].w[1] = (g_options_display) ? (((((((s32)((y * 16) + 0x7100)) - 0x8000) * 448) / 480) + 0x8000) & (~0xF))
                                      : ((y * 16) + 0x7100);
    g_text_packet_at[0].w[2] = -1;
    g_text_packet_at[0].w[3] = 0;
    g_text_packet_at += 1;
    g_text_packet_at[0].w[0] = ((u * 16) + 16) * 16;
    g_text_packet_at[0].w[1] = ((v * 16) + 16) * 16;
    g_text_packet_at[0].w[2] = 0;
    g_text_packet_at[0].w[3] = 0;
    g_text_packet_at += 1;
    g_text_packet_at[0].w[0] = 0x80;
    g_text_packet_at[0].w[1] = 0x80;
    g_text_packet_at[0].w[2] = 0x80;
    g_text_packet_at[0].w[3] = 0x80;
    g_text_packet_at += 1;
    g_text_packet_at[0].w[0] = ((x + 16) * 16) + 0x6C00;
    g_text_packet_at[0].w[1] = (g_options_display)
                             ? (((((((s32)(((y + 16) * 16) + 0x7100)) - 0x8000) * 448) / 480) + 0x8000) & (~0xF))
                             : (((y + 16) * 16) + 0x7100);
    g_text_packet_at[0].w[2] = -1;
    g_text_packet_at[0].w[3] = 0;
    g_text_packet_at += 1;
}

/* 0x20CC40 */
void wins_font_send(void) {
    sceGsSetDefLoadImage(D_01C0A390, 0x3E80, 1, 0, 0, 0, 16, 16);
    ps2_FlushCache(0);
    sceGsExecLoadImage(D_01C0A390, D_01CCF500);
    sceGsSyncPath(0, 0);
    sceGsSetDefLoadImage(D_01C0A3F0, 0x3480, 4, 0x13, 0, 0, 0x100, 0x200);
    ps2_FlushCache(0);
    sceGsExecLoadImage(D_01C0A3F0, D_01CCF900);
    sceGsSyncPath(0, 0);
}

/* 0x20CD00 */
void online_names_draw(void) {
    wins_font_send();
    if (g_network_side == 0) {
        wins_text_draw(0x50, 0x14, &D_009E9510);
        wins_text_draw(0xE0, 0x14, &D_009E94D0);
        wins_text_draw(0x176, 0x14, &D_009E9530);
        wins_text_draw(0x206, 0x14, &D_009E94B0);
        return;
    }
    wins_text_draw(0x176, 0x14, &D_009E9510);
    wins_text_draw(0x206, 0x14, &D_009E94D0);
    wins_text_draw(0x50, 0x14, &D_009E9530);
    wins_text_draw(0xE0, 0x14, &D_009E94B0);
}

/* 0x20CDE0 */
void yes_no_button_draw(u8 sel) {
    u64 f;
    s32 x;
    s32 y;
    s32 u;
    s32 v;
    s32 w;
    s32 h;
    if (!sel) {
        x = D_0039A870[0].x;
        y = D_0039A870[0].y;
        u = 0;
        v = 0;
        w = 0x58;
        h = 0x20;
    } else {
        x = D_0039A870[1].x;
        y = D_0039A870[1].y;
        u = 0;
        v = 0x20;
        w = 0x58;
        h = 0x20;
    }
    g_tile_packet_at[0].d[0] = (((u64)0x10000000) << 32) | 4;
    g_tile_packet_at[0].d[1] = 0xE;
    g_tile_packet_at[1].d[0] = 0;
    g_tile_packet_at[1].d[1] = 0x3F;
    g_tile_packet_at[2].d[0] = (((u64)0x2007D00D) << 32) | 0xDD313480;
    g_tile_packet_at[2].d[1] = 6;
    f = (g_options_display) ? (1) : (0);
    g_tile_packet_at[3].d[0] = (f << 5) | (f << 6);
    g_tile_packet_at[3].d[1] = 0x14;
    g_tile_packet_at[4].d[0] = 5;
    g_tile_packet_at[4].d[1] = 8;
    g_tile_packet_at[5].d[0] = (((u64)0x40AB4000) << 32) | 0x8001;
    g_tile_packet_at[5].d[1] = 0x5353;
    g_tile_packet_at[6].w[0] = u * 16;
    g_tile_packet_at[6].w[1] = v * 16;
    g_tile_packet_at[6].w[2] = 0;
    g_tile_packet_at[6].w[3] = 0;
    g_tile_packet_at[7].w[0] = (x * 16) + 0x6C00;
    g_tile_packet_at[7].w[1] = (y * 16) + 0x7200;
    g_tile_packet_at[7].w[2] = -0x57CD;
    g_tile_packet_at[7].w[3] = 0;
    g_tile_packet_at[8].w[0] = (u + w) * 16;
    g_tile_packet_at[8].w[1] = (v + h) * 16;
    g_tile_packet_at[8].w[2] = 0;
    g_tile_packet_at[8].w[3] = 0;
    g_tile_packet_at[9].w[0] = ((x + w) * 16) + 0x6C00;
    g_tile_packet_at[9].w[1] = ((y + h) * 16) + 0x7200;
    g_tile_packet_at[9].w[2] = -0x57CD;
    g_tile_packet_at[9].w[3] = 0;
    g_tile_packet_at += 10;
}
