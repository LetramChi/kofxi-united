/* 0x341000-0x341FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern f32 D_01DDEA94;
extern s32 D_01DDE8F8;
extern s32 D_01DDE900;
extern s32 D_01DDEA30;
extern s32 g_gallery_packet_at;
extern s32 D_01DDEA40;
extern s32 D_01DDEA48;
extern s32 g_gallery_view;
extern s32 g_gallery_page;
extern s32 g_gallery_cursor;
extern s32 D_01DDEA74;
extern s32 g_gallery_kind;
extern s32 D_01DDEA7C;
extern s32 D_01DDEA98;
extern s32 D_01DDEA9C;
extern s8 *D_01DDEA58;
extern s8 D_00405000[];
extern s8 D_00405020[];
extern s8 D_00405040[];
extern s8 D_00405060[];
extern s8 D_00405080[];
extern u32 D_01DDEAA8;
extern u32 D_01DDEAAC;
extern u8 g_menu_step;
extern u8 D_009BECB8[];
extern u8 save_gallery[];
#ifdef KOFXI_PORT
extern u8 *port_gallery(void);           /* with what the player's options open; the save keeps its own */
#define save_gallery port_gallery()
#define D_009BECB8 (port_gallery() + 40)
#endif

extern s32 gallery_entry_unlocked(s32);
extern s32 gallery_number_unlocked(s32);
extern s32 gallery_picture_draw(s32);
extern s32 sprintf(s8 *, s8 *, ...);
extern void disc_file_read_unpack(s8 *, void *, s32);
extern void gallery_state_clear(void);
extern void gallery_picture_fit(void);
extern void gallery_packet_begin(void);
extern void gallery_packet_2_begin(void);
extern void gallery_picture_load(s32);
extern void gallery_frame_draw(void);

/* 0x341080 */
void gallery_state_clear(void) {
    g_gallery_view = 1;
    g_gallery_page = 0;
    g_gallery_cursor = 0;
    D_01DDEA7C = 0;
    D_01DDEA74 = 1;
}

/* 0x3410B0 */
void gallery_picture_fit(void) {
    f32 a, b;
    D_01DDEA98 = 0;
    D_01DDEA9C = 0;
    a = 640.0f / D_01DDEAA8;
    b = 448.0f / D_01DDEAAC;
    D_01DDEA94 = a > b ? b : a;
}

/* 0x341170 */
void gallery_packet_begin(void) {
    g_gallery_packet_at = D_01DDEA48 + 0x10;
    D_01DDE900 = 0;
}

/* 0x341190 */
void gallery_packet_2_begin(void) {
    D_01DDEA30 = D_01DDEA40 + 0x10;
    D_01DDE8F8 = 0;
}

/* 0x341640 */
s32 gallery_entry_unlocked(s32 i) {
    if (g_gallery_kind == 0) {
        return *(g_gallery_page * 18 + (save_gallery + i));
    }
    if (g_gallery_kind == 1) {
        return 1;
    }
    if (g_gallery_kind == 2) {
        return *(g_gallery_page * 9 + (D_009BECB8 + i));
    }
}

/* 0x3416C0 */
s32 gallery_number_unlocked(s32 i) {
    if (g_gallery_kind == 0) {
        return save_gallery[i];
    }
    if (g_gallery_kind == 1) {
        return 1;
    }
    if (g_gallery_kind == 2) {
        return D_009BECB8[i];
    }
}

/* 0x341720 */
void gallery_picture_load(s32 n) {
    s8 b[32];
    if (g_gallery_kind == 0) {
        if (n < 32) {
            sprintf(b, D_00405000, n + 1);
        } else {
            sprintf(b, D_00405020, n + 1);
        }
    } else if (g_gallery_kind == 1) {
        if (n < 32) {
            sprintf(b, D_00405040, n + 1);
        } else {
            sprintf(b, D_00405060, n + 1);
        }
    } else {
        sprintf(b, D_00405080, n + 1);
    }
    disc_file_read_unpack(b, D_01DDEA58, 0x500000);
}

/* 0x341C70 */
void gallery_frame_draw(void) {
    if ((g_gallery_view != 0) && (g_gallery_view == 2) && ((s32)g_menu_step >= 2)) {
        gallery_picture_draw(g_gallery_view);
    }
}
