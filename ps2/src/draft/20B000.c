/* 0x20B000-0x20BFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef int __attribute__((mode(TI))) s128_1A0F90;
typedef union {
    s128_1A0F90 q;
    s32 w[4];
    u64 d[2];
    s64 s[2];
} QW_207F10;
typedef struct {
    u16 page;
    u16 u;
    u16 v;
    u16 w;
    u16 h;
    u16 next;
} PIECE_204890;

extern QW_207F10 *g_tile_packet_at;
extern QW_207F10 *g_text_packet_at;
extern s32 D_01C0A068;
extern volatile u8 g_options_display;

extern void menu_sprite_piece_draw(s32, s32, s32, s32, u32, s32, s32, s32, s32, s32, s32);
extern void menu_sprite_piece_draw_turned(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void menu_sprite_piece_draw_now(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void menu_glyph_piece_draw(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void menu_sprite_draw_stretched(s32, s32, s32, s32, s32, PIECE_204890 *);
extern void menu_sprite_draw_now(s32, s32, PIECE_204890 *);
extern void menu_sprite_draw(s32, s32, s32, s32, PIECE_204890 *);
extern void menu_sprite_draw_turned(s32, s32, s32, s32, s32, PIECE_204890 *);
extern void menu_background_tile_draw(s32, s32, s32);
extern void menu_message_tile_draw(s32, s32, s32);

static inline s32 lin_20BBD0(void) {
    return g_options_display ? 1 : 0;
}

static inline s32 lin2_20BBD0(void) {
    if (g_options_display) {
        return 1;
    }
    return 0;
}

static inline u64 lin3_20BBD0(void) {
    return g_options_display != 0;
}

static inline s32 lin_20BE50(void) {
    return g_options_display ? 1 : 0;
}

static inline s32 lin2_20BE50(void) {
    if (g_options_display) {
        return 1;
    }
    return 0;
}

static inline u64 lin3_20BE50(void) {
    return g_options_display != 0;
}

/* 0x20B020 */
void menu_sprite_piece_draw_now(s32 x, s32 y, s32 w, s32 h, s32 c, s32 page, s32 u, s32 v, s32 uw, s32 vh) {
    u64 f;
    g_text_packet_at[0].d[0] = (((u64)0x10000000) << 32) | 4;
    g_text_packet_at[0].d[1] = 0xE;
    g_text_packet_at[1].d[0] = 0;
    g_text_packet_at[1].d[1] = 0x3F;
    g_text_packet_at[2].d[0] = ((((u32)((page * 512) + 0x3480)) | ((((u64)6) << 32) | 0x61310000)) |
                          (((u64)((u32)((page * 4) + 0x3E80))) << 37)) |
                         (((u64)0x20000000) << 32);
    g_text_packet_at[2].d[1] = 6;
    f = (g_options_display) ? (1) : (0);
    g_text_packet_at[3].d[0] = (f << 5) | (((u64)f) << 6);
    g_text_packet_at[3].d[1] = 0x14;
    g_text_packet_at[4].d[0] = 5;
    g_text_packet_at[4].d[1] = 8;
    g_text_packet_at[5].d[0] = (((u64)0x60AB4000) << 32) | 0x8001;
    g_text_packet_at[5].d[1] = 0x413413;
    g_text_packet_at += 6;
    g_text_packet_at[0].w[0] = (u * 16) + 8;
    g_text_packet_at[0].w[1] = (v * 16) + 8;
    g_text_packet_at[0].w[2] = 0;
    g_text_packet_at[0].w[3] = 0;
    g_text_packet_at += 1;
    g_text_packet_at[0].w[0] = 0x80;
    g_text_packet_at[0].w[1] = 0x80;
    g_text_packet_at[0].w[2] = 0x80;
    g_text_packet_at[0].w[3] = c;
    g_text_packet_at += 1;
    g_text_packet_at[0].w[0] = (x * 16) + 0x6C00;
    g_text_packet_at[0].w[1] = (g_options_display) ? (((((((s32)((y * 16) + 0x7100)) - 0x8000) * 448) / 480) + 0x8000) & (~0xF))
                                      : ((y * 16) + 0x7100);
    g_text_packet_at[0].w[2] = -1;
    g_text_packet_at[0].w[3] = 0;
    g_text_packet_at += 1;
    g_text_packet_at[0].w[0] = (u + uw) * 16;
    g_text_packet_at[0].w[1] = (v + vh) * 16;
    g_text_packet_at[0].w[2] = 0;
    g_text_packet_at[0].w[3] = 0;
    g_text_packet_at += 1;
    g_text_packet_at[0].w[0] = 0x80;
    g_text_packet_at[0].w[1] = 0x80;
    g_text_packet_at[0].w[2] = 0x80;
    g_text_packet_at[0].w[3] = c;
    g_text_packet_at += 1;
    g_text_packet_at[0].w[0] = ((x + w) * 16) + 0x6C00;
    g_text_packet_at[0].w[1] = (g_options_display)
                             ? (((((((s32)(((y + h) * 16) + 0x7100)) - 0x8000) * 448) / 480) + 0x8000) & (~0xF))
                             : (((y + h) * 16) + 0x7100);
    g_text_packet_at[0].w[2] = -1;
    g_text_packet_at[0].w[3] = 0;
    g_text_packet_at += 1;
    D_01C0A068++;
}

/* 0x20B3F0 */
void menu_glyph_piece_draw(s32 x, s32 y, s32 w, s32 h, s32 r, s32 g, s32 b, s32 a, s32 page, s32 u, s32 v, s32 uw, s32 vh) {
    u64 f;
    g_text_packet_at[0].d[0] = (((u64)0x10000000) << 32) | 4;
    g_text_packet_at[0].d[1] = 0xE;
    g_text_packet_at[1].d[0] = 0;
    g_text_packet_at[1].d[1] = 0x3F;
    g_text_packet_at[2].d[0] = ((((u32)((page * 512) + 0x3480)) | ((((u64)6) << 32) | 0x61310000)) |
                          (((u64)((u32)((page * 4) + 0x3E80))) << 37)) |
                         (((u64)0x20000000) << 32);
    g_text_packet_at[2].d[1] = 6;
    f = (g_options_display) ? (1) : (0);
    g_text_packet_at[3].d[0] = (f << 5) | (((u64)f) << 6);
    g_text_packet_at[3].d[1] = 0x14;
    g_text_packet_at[4].d[0] = 5;
    g_text_packet_at[4].d[1] = 8;
    g_text_packet_at[5].d[0] = (((u64)0x60AB4000) << 32) | 0x8001;
    g_text_packet_at[5].d[1] = 0x413413;
    g_text_packet_at += 6;
    g_text_packet_at[0].w[0] = (u * 16) + 8;
    g_text_packet_at[0].w[1] = (v * 16) + 8;
    g_text_packet_at[0].w[2] = 0;
    g_text_packet_at[0].w[3] = 0;
    g_text_packet_at += 1;
    g_text_packet_at[0].w[0] = r;
    g_text_packet_at[0].w[1] = g;
    g_text_packet_at[0].w[2] = b;
    g_text_packet_at[0].w[3] = a;
    g_text_packet_at += 1;
    g_text_packet_at[0].w[0] = (x * 16) + 0x6C00;
    g_text_packet_at[0].w[1] = (g_options_display) ? (((((((s32)((y * 16) + 0x7100)) - 0x8000) * 448) / 480) + 0x8000) & (~0xF))
                                      : ((y * 16) + 0x7100);
    g_text_packet_at[0].w[2] = -1;
    g_text_packet_at[0].w[3] = 0;
    g_text_packet_at += 1;
    g_text_packet_at[0].w[0] = (u + uw) * 16;
    g_text_packet_at[0].w[1] = (v + vh) * 16;
    g_text_packet_at[0].w[2] = 0;
    g_text_packet_at[0].w[3] = 0;
    g_text_packet_at += 1;
    g_text_packet_at[0].w[0] = r;
    g_text_packet_at[0].w[1] = g;
    g_text_packet_at[0].w[2] = b;
    g_text_packet_at[0].w[3] = a;
    g_text_packet_at += 1;
    g_text_packet_at[0].w[0] = ((x + w) * 16) + 0x6C00;
    g_text_packet_at[0].w[1] = (g_options_display)
                             ? (((((((s32)(((y + h) * 16) + 0x7100)) - 0x8000) * 448) / 480) + 0x8000) & (~0xF))
                             : (((y + h) * 16) + 0x7100);
    g_text_packet_at[0].w[2] = -1;
    g_text_packet_at[0].w[3] = 0;
    g_text_packet_at += 1;
    D_01C0A068++;
}

/* 0x20B7D0 */
void menu_sprite_draw_stretched(s32 x, s32 y, s32 width, s32 c, s32 d, PIECE_204890 *r) {
    s32 n;
    menu_sprite_piece_draw(x, y, r[0].w, r[0].h, c, r[0].page, r[0].u, r[0].v, r[0].w, r[0].h, d);
    menu_sprite_piece_draw((x + width) - r[2].w, y, r[2].w, r[2].h, c, r[2].page, r[2].u, r[2].v, r[2].w, r[2].h, d);
    n = (width - r[0].w) - r[2].w;
    if (n > 0) {
        menu_sprite_piece_draw(x + r[0].w, y, n, r[1].h, c, r[1].page, r[1].u, r[1].v, r[1].w, r[1].h, d);
    }
}

/* 0x20B8E0 */
void menu_sprite_draw_now(s32 x, s32 y, PIECE_204890 *r) {
    menu_sprite_piece_draw_now(x, y, r->w, r->h, 0x80, r->page, r->u, r->v, r->w, r->h);
    while (r->next) {
        if (r->next & 1) {
            x += r->w;
        } else {
            y += r->h;
        }
        r++;
        menu_sprite_piece_draw_now(x, y, r->w, r->h, 0x80, r->page, r->u, r->v, r->w, r->h);
    }
}

/* 0x20BA90 */
void menu_sprite_draw(s32 x, s32 y, s32 c, s32 d, PIECE_204890 *r) {
    menu_sprite_piece_draw(x, y, r->w, r->h, c, r->page, r->u, r->v, r->w, r->h, d);
    while (r->next) {
        if (r->next & 1) {
            x += r->w;
        } else {
            y += r->h;
        }
        r++;
        menu_sprite_piece_draw(x, y, r->w, r->h, c, r->page, r->u, r->v, r->w, r->h, d);
    }
}

/* 0x20BB80 */
void menu_sprite_draw_turned(s32 x, s32 y, s32 c, s32 b, s32 a, PIECE_204890 *r) {
    u16 w = r->w;
    u16 h = r->h;
    menu_sprite_piece_draw_turned(x, y, w, h, b, r->page, r->u, r->v, w, h, a, c);
}

/* 0x20BBD0 */
void menu_background_tile_draw(s32 x, s32 y, s32 n) {
    u64 f;
    g_tile_packet_at[0].d[0] = (((u64)0x10000000) << 32) | 4;
    g_tile_packet_at[0].d[1] = 0xE;
    g_tile_packet_at[1].d[0] = 0;
    g_tile_packet_at[1].d[1] = 0x3F;
    g_tile_packet_at[2].d[0] = ((u32)((n * 8) + 0x3480)) | ((((u64)0x2007D00D) << 32) | 0x55310000);
    g_tile_packet_at[2].d[1] = 6;
    f = (g_options_display) ? (1) : (0);
    g_tile_packet_at[3].d[0] = (f << 5) | (f << 6);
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
    g_tile_packet_at[7].w[1] = (g_options_display) ? (((((((s32)((y * 16) + 0x7100)) - 0x8000) * 448) / 480) + 0x8000) & (~0xF))
                                      : ((y * 16) + 0x7100);
    g_tile_packet_at[7].w[2] = 0xF0000000;
    g_tile_packet_at[7].w[3] = 0;
    g_tile_packet_at[8].w[0] = 0x200;
    g_tile_packet_at[8].w[1] = 0x200;
    g_tile_packet_at[8].w[2] = 0;
    g_tile_packet_at[8].w[3] = 0;
    g_tile_packet_at[9].w[0] = ((x + 32) * 16) + 0x6C00;
    g_tile_packet_at[9].w[1] = (g_options_display)
                             ? (((((((s32)(((y + 32) * 16) + 0x7100)) - 0x8000) * 448) / 480) + 0x8000) & (~0xF))
                             : (((y + 32) * 16) + 0x7100);
    g_tile_packet_at[9].w[2] = 0xF0000000;
    g_tile_packet_at[9].w[3] = 0;
    g_tile_packet_at += 10;
}

/* 0x20BE50 */
void menu_message_tile_draw(s32 x, s32 y, s32 n) {
    u64 f;
    g_tile_packet_at[0].d[0] = (((u64)0x10000000) << 32) | 4;
    g_tile_packet_at[0].d[1] = 0xE;
    g_tile_packet_at[1].d[0] = 0;
    g_tile_packet_at[1].d[1] = 0x3F;
    g_tile_packet_at[2].d[0] = (((u32)((n * 8) + 0x3480)) | (((u64)0x2007D00D) << 32)) | 0x55310000;
    g_tile_packet_at[2].d[1] = 6;
    f = (g_options_display) ? (1) : (0);
    g_tile_packet_at[3].d[0] = (f << 5) | (f << 6);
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
    g_tile_packet_at[7].w[2] = 0xF0000000;
    g_tile_packet_at[7].w[3] = 0;
    g_tile_packet_at[8].w[0] = 0x200;
    g_tile_packet_at[8].w[1] = 0x200;
    g_tile_packet_at[8].w[2] = 0;
    g_tile_packet_at[8].w[3] = 0;
    g_tile_packet_at[9].w[0] = ((x + 32) * 16) + 0x6C00;
    g_tile_packet_at[9].w[1] = ((y + 32) * 16) + 0x7200;
    g_tile_packet_at[9].w[2] = 0xF0000000;
    g_tile_packet_at[9].w[3] = 0;
    g_tile_packet_at += 10;
}
