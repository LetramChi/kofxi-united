/* 0x301000-0x301FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u16 h0;
    u16 h2;
    u16 h4;
    u16 h6;
} H_3013A0;

#ifdef KOFXI_PORT
extern void port_menu_picture(u8 *);     /* port/src/mainmenu.c */
extern void port_card_picture(int, u8 *);        /* port/src/cards.c */
extern void port_titles_picture(u8 *);
#endif
extern s32 g_message_picture;
extern s32 D_01CB0C30;
extern s8 *D_01CB0C80;
extern s8 *D_01CB0C90;
extern s8 D_004031D0[];
extern s8 D_004031E0[];
extern s8 D_004031F8[];
extern s8 D_00403210[];
extern s8 D_00403230[];
extern s8 D_00403250[];
extern s8 D_00D6D880[];
extern s8 D_00E2D880[][0x20400];
extern s8 D_00F90480[];
extern s8 D_01011480[];
extern s8 D_0105E880[];
extern s8 D_01CCF500[];
extern s8 D_01CEF900[];
extern struct {
    s16 x;
    s16 y;
} D_003C06C0[];
extern u16 save_unlock_mask;
extern u8 D_003D1870[];
extern u8 D_01CB0C70;
extern u8 D_01CB0C71;
extern u8 D_01CB0C73;
extern u8 D_01CB0C79;
extern u8 D_01CB0C7A;
extern u8 D_01CB0C7C;
extern u8 g_menu_which;

extern H_3013A0 *card_message_data(u16);
extern s32 disc_file_read_unpack(s8 *, void *, s32);
extern s32 gallery_complete(void);
#ifdef KOFXI_PORT
extern int port_complete(void);
#endif
extern s32 sprintf(s8 *, s8 *, ...);
extern void *memcpy(void *, void *, u32);
extern void sceGsSyncPath(s32, s32);
extern void sceGsSetDefLoadImage(void *, s16, s16, s16, s16, s16, s16, s16);
extern void sceGsExecLoadImage(void *, s32);
extern void ps2_FlushCache(s32);
extern void stage_blank_start(s8 *);
extern void menu_tiles_begin(void);
extern void menu_clut_send(s32);
extern void card_message_tile_draw(s32, s32, u64);
extern void card_message_tiles_send(void);
extern void card_message_part_draw(s32);
extern void menu_page_set(s32, void *);
extern void menu_page_load(u8, u8);

/* 0x3013A0 */
void card_message_part_draw(s32 n) {
    s8 im[0x60];
    s16 x = D_003C06C0[n].x;
    s16 y = D_003C06C0[n].y;
    H_3013A0 *h = card_message_data(n);
    u16 w;
    u16 i;
    u16 j;
    u16 k;
    u16 a;
    a = h->h0;
    D_01CB0C30 = 0;
    menu_clut_send(g_message_picture + ((a * 0x400) + 0x1000));
    a = h->h2;
    w = h->h4;
    k = h->h6;
    menu_tiles_begin();
    for (i = 0; i < a; i++) {
        for (j = 0; j < w; j++) {
            sceGsSyncPath(0, 0);
            sceGsSetDefLoadImage(im, (D_01CB0C30 * 8) + 0x3480, 4, 0x13, 0, 0, 0x20, 0x20);
            ps2_FlushCache(0);
            sceGsExecLoadImage(im, g_message_picture + ((k * 0x400) + 0x7000));
            sceGsSyncPath(0, 0);
            card_message_tile_draw(x + (i * 32), y + (j * 32), D_01CB0C30);
            if ((++D_01CB0C30) == 10) {
                card_message_tiles_send();
                D_01CB0C30 = 0;
            }
            k++;
        }
    }
    if (D_01CB0C30) {
        card_message_tiles_send();
        D_01CB0C30 = 0;
    }
}

/* 0x301AE0 */
void menu_page_load(u8 n, u8 k) {
    s8 nm[0x20];
    s8 *p;
    switch (k) {
    case 0:
#ifdef KOFXI_PORT                       /* also with what the player's options open */
        if (port_complete()) {
#else
        if (((save_unlock_mask & 0x3FFF) == 0x3FFF) && gallery_complete()) {
#endif
            n = 1;
        }
        if (D_01CB0C70 != n) {
            sprintf(nm, D_004031D0, n);
            disc_file_read_unpack(nm, D_00D6D880, 0x60000);
            D_01CB0C90 = D_00D6D880;
            D_01CB0C70 = n;
        }
        break;
    case 1:
        if (D_01CB0C71 != n) {
            sprintf(nm, D_004031E0, n);
            disc_file_read_unpack(nm, D_00E2D880, 0x231000);
#ifdef KOFXI_PORT
            port_menu_picture((u8 *)D_00E2D880 + 0x20400 + 0x400);     /* the names' */
#endif
            D_01CB0C71 = n;
        }
        p = D_00E2D880;
        D_01CB0C80 = p + ((*(g_menu_which + D_003D1870)) * 0x20400);
        break;
    case 3:
        if (D_01CB0C73 != 3) {
            sprintf(nm, D_004031E0, 1);
            disc_file_read_unpack(nm, D_01CCF500, 0x42000);
            D_01CB0C80 = D_01CCF500;
            D_01CB0C73 = 3;
        }
        break;
    case 4:
        if (D_01CB0C73 != 4) {
            sprintf(nm, D_004031E0, 2);
            disc_file_read_unpack(nm, D_01CCF500, 0x42000);
            D_01CB0C80 = D_01CCF500;
            D_01CB0C73 = 4;
        }
        break;
    case 7:
        if (D_01CB0C73 != 7) {
            sprintf(nm, D_004031E0, 3);
            disc_file_read_unpack(nm, D_01CCF500, 0x42000);
            D_01CB0C80 = D_01CCF500;
            D_01CB0C73 = 7;
        }
        break;
    case 9:
        if (D_01CB0C79 != 9) {
            sprintf(nm, D_004031E0, 3);
            disc_file_read_unpack(nm, D_01CCF500, 0x42000);
            D_01CB0C80 = D_01CCF500;
            D_01CB0C79 = 9;
        }
        break;
    case 5:
        if (D_01CB0C79 != 5) {
            sprintf(nm, D_004031E0, 2);
            disc_file_read_unpack(nm, D_01CCF500, 0x42000);
            D_01CB0C80 = D_01CCF500;
            D_01CB0C79 = 5;
        }
        break;
    case 6:
        stage_blank_start(D_004031F8);
        break;
    case 10:
        if (D_01CB0C7A != n) {
            if (n < 20) {
                sprintf(nm, D_00403210, n + 1);
            } else {
                sprintf(nm, D_00403230, n + 1);
            }
            disc_file_read_unpack(nm, (s8 *)((s32)D_01011480), 0x21000);
#ifdef KOFXI_PORT
            port_card_picture(n, (u8 *)(s32)D_01011480);
#endif
            D_01CB0C7A = n;
        }
        break;
    case 11:
        disc_file_read_unpack(D_00403250, D_01CCF500, 0x21000);
        if (n < 20) {
            sprintf(nm, D_00403210, n + 1);
        } else {
            sprintf(nm, D_00403230, n + 1);
        }
        disc_file_read_unpack(nm, D_01CEF900, 0x21000);
#ifdef KOFXI_PORT
        port_card_picture(n, (u8 *)D_01CEF900);
#endif
        break;
    case 12:
        if (n == 2) {
            sprintf(nm, D_004031E0, n + 4);
            p = (s8 *)D_0105E880;
            disc_file_read_unpack(nm, p, 0xA5000);
#ifdef KOFXI_PORT
            port_titles_picture((u8 *)p);
#endif
            menu_page_set(2, p);
            menu_page_set(3, p + 0x20400);
            D_01CB0C7C = n;
        } else {
            sprintf(nm, D_004031E0, n + 4);
            p = (s8 *)D_0105E880;
            disc_file_read_unpack(nm, p, 0x42000);
            memcpy(D_00F90480, p, 0x40800);
            D_01CB0C7C = n;
        }
        break;
    }
}
