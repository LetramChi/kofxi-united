/* 0x301000-0x301FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef int __attribute__((mode(TI))) s128_1A0F90;
typedef union {
    s128_1A0F90 q;
    s32 w[4];
    u64 d[2];
    s64 s[2];
} QW_207F10;

extern QW_207F10 *g_tile_packet_at;
extern s32 *g_tile_packet;
extern s32 g_message_picture;
extern s32 D_01CB0C30;
extern s8 *D_01CB0C80;
extern s8 *D_01CB0C88;
extern s8 *D_01CB0C90;
extern s8 *D_01CB0C98;
extern s8 *D_01CB0CA0;
extern s8 *D_01CB0CB0[];
extern s8 *D_01CB0CD0;
extern s8 *D_01CB0CD8;
extern s8 *D_01CB0CE0[];
extern s8 *g_menu_packet_at;
extern s8 D_00E2D880[];
extern s8 D_01CB0C70[];
extern s8 D_01CC1D00[];
extern s8 D_01CC1D60[];
extern s8 D_01CC1DC0[];
extern s8 D_01CC1E20[];
extern s8 D_01CC1E80[][0x60];
extern s8 D_01CC2180[][0x60];
extern s8 D_01CC24A0[];
extern s8 D_01CCF500[];
extern u32 g_dma_gif;
extern u32 D_01CB0C58;

extern s32 card_message_data(s32);
extern s32 bytes_differ(u8 *, u8 *, s32);
extern void sceGsSetDefLoadImage(void *, s16, s32, s32, s32, s32, s32, s32);
extern void sceDmaSend(s32, void *);
extern void ps2_FlushCache(s32);
extern void menu_tiles_begin(void);
extern void card_message_tile_draw(s32, s32, s32);
extern void card_message_tiles_send(void);
extern void menu_pages_setup_main(u8);
extern void menu_pages_setup_play(void);
extern void menu_packet_begin(void);
extern void menu_pages_forget(void);
extern void menu_quads_clear(void);

/* 0x301110 */
s32 card_message_data(s32 arg0) {
    return g_message_picture + *(s32 *)(g_message_picture + ((arg0 & 0xFFFF) * 4));
}

/* 0x301130 */
void card_message_tile_draw(s32 x, s32 y, s32 n) {
    g_tile_packet_at[0].d[0] = (((u64)0x10000000) << 32) | 4;
    g_tile_packet_at[0].d[1] = 0xE;
    g_tile_packet_at[1].d[0] = 0;
    g_tile_packet_at[1].d[1] = 0x3F;
    g_tile_packet_at[2].d[0] = ((u32)((n * 8) + 0x3480)) | ((((u64)0x2007D00D) << 32) | 0x55310000);
    g_tile_packet_at[2].d[1] = 6;
    g_tile_packet_at[3].d[0] = 0;
    g_tile_packet_at[3].d[1] = 0x14;
    g_tile_packet_at[4].d[0] = 5;
    g_tile_packet_at[4].d[1] = 8;
    g_tile_packet_at[5].d[0] = (((u64)0x40AB4000) << 32) | 0x8001;
    g_tile_packet_at[5].d[1] = 0x5353;
    g_tile_packet_at[6].w[0] = 0;
    g_tile_packet_at[6].w[1] = 0;
    g_tile_packet_at[6].w[2] = 0;
    g_tile_packet_at[6].w[3] = 0;
    g_tile_packet_at[7].w[0] = (x * 16) + 0x6C00;
    g_tile_packet_at[7].w[1] = (y * 16) + 0x7200;
    g_tile_packet_at[7].w[2] = -0x57CD;
    g_tile_packet_at[7].w[3] = 0;
    g_tile_packet_at[8].w[0] = 0x200;
    g_tile_packet_at[8].w[1] = 0x200;
    g_tile_packet_at[8].w[2] = 0;
    g_tile_packet_at[8].w[3] = 0;
    g_tile_packet_at[9].w[0] = ((x + 32) * 16) + 0x6C00;
    g_tile_packet_at[9].w[1] = ((y + 32) * 16) + 0x7200;
    g_tile_packet_at[9].w[2] = -0x57CD;
    g_tile_packet_at[9].w[3] = 0;
    g_tile_packet_at += 10;
}

/* 0x3012F0 */
void card_message_tiles_send(void) {
    *((s128_1A0F90 *)g_tile_packet) = 0;
    g_tile_packet[0] = (D_01CB0C30 * 10) + 0x10000000;
    *((s128_1A0F90 *)(&4 [(s32 *)(((u8 *)(((s32)D_01CB0C30) * 160)) + ((s32)g_tile_packet))])) = 0;
    4 [(s32 *)((D_01CB0C30 * 160) + ((s32)g_tile_packet))] = 0x70000000;
    ps2_FlushCache(0);
    sceDmaSend(g_dma_gif, g_tile_packet);
    while ((*((volatile s32 *)0x1000A000)) & 0x100) {
    }

    menu_tiles_begin();
}

/* 0x3015B0 */
s32 bytes_differ(u8 *a, u8 *b, s32 n) {
    while (n--) {
        if (*a++ != *b++) {
            return 1;
        }
    }
    return 0;
}

/* 0x301600 */
void menu_pages_setup_main(u8 n) {
    s8 *p;
    u32 i;
    i = 0;
    sceGsSetDefLoadImage(D_01CC2180[0], 0x3480, 4, 0x13, 0, 0, 0x100, 0x200);
    sceGsSetDefLoadImage(D_01CC1E80[0], 0x3E80, 1, 0, 0, 0, 16, 16);
    p = (s8 *)(s32)D_00E2D880;
    D_01CB0CE0[0] = p;
    D_01CB0CB0[0] = p + 0x400;
    D_01CB0C58 = n;
    p = D_01CB0C80;
    for (i = 1; i < D_01CB0C58; i++) {
        sceGsSetDefLoadImage(D_01CC2180[i], i * 512 + 0x3480, 4, 0x13, 0, 0, 0x100, 0x200);
        sceGsSetDefLoadImage(D_01CC1E80[i], i * 4 + 0x3E80, 1, 0, 0, 0, 16, 16);
        D_01CB0CE0[i] = p;
        D_01CB0CB0[i] = p + 0x400;
        p += 0x20400;
    }
    sceGsSetDefLoadImage(D_01CC1E20, 0x3480, 10, 0x13, 0, 0, 0x280, 0x1E0);
    sceGsSetDefLoadImage(D_01CC1DC0, 0x3E80, 1, 0, 0, 0, 16, 16);
    D_01CB0CD8 = D_01CB0C90;
    D_01CB0CA0 = D_01CB0CD8 + 0x400;
    sceGsSetDefLoadImage(D_01CC1D60, 0x3480, 10, 0x13, 0, 0, 0x280, 0x1E0);
    sceGsSetDefLoadImage(D_01CC1D00, 0x3E80, 1, 0, 0, 0, 16, 16);
    D_01CB0CD0 = D_01CB0C88;
    D_01CB0C98 = D_01CB0CD0 + 0x400;
    menu_packet_begin();
    menu_quads_clear();
}

/* 0x301890 */
void menu_pages_setup_play(void) {
    u32 i;
    s8 *p;
    D_01CB0C58 = 2;
    p = D_01CCF500;
    D_01CB0C80 = p;
    for (i = 0; i < D_01CB0C58; i++) {
        sceGsSetDefLoadImage(D_01CC2180[i], i * 512 + 0x3480, 4, 0x13, 0, 0, 0x100, 0x200);
        sceGsSetDefLoadImage(D_01CC1E80[i], i * 4 + 0x3E80, 1, 0, 0, 0, 16, 16);
        D_01CB0CE0[i] = p;
        D_01CB0CB0[i] = p + 0x400;
        p += 0x20400;
    }
    menu_packet_begin();
    menu_quads_clear();
}

/* 0x301AC0 */
void menu_packet_begin(void) {
    g_menu_packet_at = D_01CC24A0;
}

/* 0x301FD0 */
void menu_pages_forget(void) {
    s32 var_a2;
    s8 *var_a1;

    var_a2 = 0;
    var_a1 = D_01CB0C70;
    do {
        FIELD(var_a1, u8, 0) = 0xFF;
        var_a2 += 6;
        FIELD(var_a1, u8, 1) = 0xFF;
        FIELD(var_a1, u8, 2) = 0xFF;
        FIELD(var_a1, u8, 3) = 0xFF;
        FIELD(var_a1, u8, 4) = 0xFF;
        FIELD(var_a1, u8, 5) = 0xFF;
        var_a1 += 6;
    } while (var_a2 < 7);
    *(u8 *)(D_01CB0C70 + var_a2) = 0xFF;
}
