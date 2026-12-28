/* 0x20D000-0x20DFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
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
    u16 page;
    u16 u;
    u16 v;
    u16 w;
    u16 h;
    u16 next;
} PIECE_204890;
typedef struct {
    u16 a0, a1, a2, a3, a4, a5, a6, a7;
} DRAW_20DF80;

extern QW_207F10 *g_tile_packet_at;
extern QW_20C040 *g_tile_packet;
extern s32 g_dma_gif;
extern s32 D_01C0A080;
extern s32 D_01C0A4A0;
extern s32 D_01C0A4A8;
extern s32 D_01C0A4B0;
extern s8 *g_message_picture;
extern s8 D_01C0A3F0[];
extern s8 D_01C0A4C0[];
extern u16 D_0039A390;
extern u16 D_0039A6F0[];
extern u8 D_0039A5D0[];

extern s32 glyphs_length(u16 *);
extern s32 glyph_of_sjis(s32);
extern u16 glyph_of_ascii(u8);
extern u16 glyph_of_kana(u16);
extern void sceGsSyncPath(s32, s32);
extern void sceGsSetDefLoadImage(void *, s16, s32, s32, s32, s32, s16, s16);
extern void sceGsExecLoadImage(void *, void *);
extern void sceDmaSend(s32, void *);
extern void ps2_FlushCache(s32);
extern void menu_sprite_transition(s32, s32, s32, s32 *, s32 *, s32 *);
extern void menu_glyph_piece_draw(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void menu_sprite_draw_stretched(s32, s32, s32, s32, s32, PIECE_204890 *);
extern void menu_sprite_draw(s32, s32, s32, s32, PIECE_204890 *);
extern void menu_tiles_begin(void);
extern void yes_no_button_draw(s32);
extern void yes_no_draw(s32);
extern void please_wait_tile_draw(s32, s32, s32, s32, s32, s32, s32);
extern void please_wait_letter_draw(s32, s32, s32);
extern void please_wait_send(void);
extern void please_wait_draw(void);
extern void glyphs_from_sjis(s16 *, u16 *);
extern void glyphs_from_ascii_part(s32, u16 *, u8 *);
extern void glyphs_from_number(u16 *, u32);
extern void glyphs_from_utf8(u16 *, u8 *);
extern void glyph_sheet_piece_draw(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void glyph_large_draw(s32, s32, s32, s32, s32, u16);
extern void glyphs_large_draw(s32, s32, u16 *);
extern void glyphs_large_draw_color(s32, s32, s32, s32, s32, u16 *);
extern void glyphs_large_draw_right(s32, s32, s32, u16 *);
extern void glyph_small_draw(s32, s32, s32, s32, s32, u16);
extern void glyphs_small_draw(s32, s32, u16 *);
extern void glyphs_small_draw_right(s32, s32, s32, u16 *);
extern void glyphs_small_draw_part(s32, s32, u16 *, s32);
extern void layout_item_draw(PIECE_204890 *, u16 *);

/* 0x20D030 */
void yes_no_draw(s32 x) {
    s8 *p = g_message_picture + 0x46400;
    sceGsSyncPath(0, 0);
    sceGsSetDefLoadImage(D_01C0A3F0, 0x3480, 4, 0x13, 0, 0, 0x80, 0x80);
    ps2_FlushCache(0);
    sceGsExecLoadImage(D_01C0A3F0, p);
    menu_tiles_begin();
    yes_no_button_draw(x);
    g_tile_packet->q = 0;
    g_tile_packet->w[0] = 0x1000000A;
    g_tile_packet[11].q = 0;
    g_tile_packet[11].w[0] = 0x70000000;
    ps2_FlushCache(0);
    sceDmaSend(g_dma_gif, g_tile_packet);
    while ((*((volatile s32 *)0x1000A000)) & 0x100) {
    }
}

/* 0x20D130 */
void please_wait_tile_draw(s32 x, s32 y, s32 n, s32 u, s32 v, s32 w, s32 h) {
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
    g_tile_packet_at[6].w[0] = u * 16;
    g_tile_packet_at[6].w[1] = v * 16;
    g_tile_packet_at[6].w[2] = 0;
    g_tile_packet_at[6].w[3] = 0;
    g_tile_packet_at[7].w[0] = (x * 16) + 0x6C00;
    g_tile_packet_at[7].w[1] = (y * 16) + 0x7200;
    g_tile_packet_at[7].w[2] = 0;
    g_tile_packet_at[7].w[3] = 0;
    g_tile_packet_at[8].w[0] = (u + w) * 16;
    g_tile_packet_at[8].w[1] = (v + h) * 16;
    g_tile_packet_at[8].w[2] = 0;
    g_tile_packet_at[8].w[3] = 0;
    g_tile_packet_at[9].w[0] = ((x + w) * 16) + 0x6C00;
    g_tile_packet_at[9].w[1] = ((y + h) * 16) + 0x7200;
    g_tile_packet_at[9].w[2] = 0;
    g_tile_packet_at[9].w[3] = 0;
    g_tile_packet_at += 10;
}

/* 0x20D380 */
void please_wait_send(void) {
    g_tile_packet->q = 0;
    g_tile_packet->w[0] = (D_01C0A080 * 10) + 0x10000000;
    (&g_tile_packet[(D_01C0A080 * 10) + 1])->q = 0;
    (&g_tile_packet[(D_01C0A080 * 10) + 1])->w[0] = 0x70000000;
    ps2_FlushCache(0);
    sceDmaSend(g_dma_gif, g_tile_packet);
    while ((*((volatile s32 *)0x1000A000)) & 0x100) {
    }
    menu_tiles_begin();
}

/* 0x20D430 */
void please_wait_draw(void) {
    s32 i;
    s32 x;
    s8 *p = g_message_picture + 0x46400;
    s8 *s;
    s8 c;
    for (i = 0; i < 4; i++) {
        sceGsSyncPath(0, 0);
        sceGsSetDefLoadImage(D_01C0A3F0, (i * 8) + 0x3480, 4, 0x13, 0, 0, 0x20, 0x20);
        ps2_FlushCache(0);
        sceGsExecLoadImage(D_01C0A3F0, p);
        p += 0x400;
    }
    x = 0xD0;
    for (s = D_01C0A4C0; *s; s++, x += 16) {
        c = *s;
        if ((c >= '0') && (c <= '9')) {
            please_wait_letter_draw(x, 0xB0, c - '0');
        } else if (c == '-') {
            please_wait_letter_draw(x, 0xB0, 12);
        } else if (c == '(') {
            please_wait_letter_draw(x, 0xB0, 11);
        } else if (c == ')') {
            please_wait_letter_draw(x, 0xB0, 13);
        }
    }
    please_wait_send();
    D_01C0A080 = 0;
}

/* 0x20D5C0 */
s32 glyph_of_sjis(s32 arg0) {
    s32 var_v0;
    u16 *var_a1;

    var_a1 = &D_0039A390;
    var_v0 = 0;
loop_1:
    if ((arg0 & 0xFFFF) == *var_a1) {
        return var_v0;
    }
    var_v0 = (var_v0 + 1) & 0xFFFF;
    var_a1 += 1;
    if (var_v0 >= 0x11C) {
        return 0xFFFE;
    }
    goto loop_1;
    return var_v0;
}

/* 0x20D600 */
u16 glyph_of_ascii(u8 c) {
    u16 i;
    u8 *p = D_0039A5D0;
    if (c == 0x20) {
        return 0xFFFE;
    }
    for (i = 0; i < 0x118; i++, p++) {
        if (c == *p) {
            return i;
        }
    }
    return 0xFFFE;
}

/* 0x20D650 */
u16 glyph_of_kana(u16 c) {
    u16 i;
    u16 *p = D_0039A6F0;
    for (i = 0; (*p) != 0xFFFF; i++) {
        if (c == (*p)) {
            return i;
        }
        p++;
    }
    if (c == 0x83B5) {
        return 0x118;
    }
    if (c == 0x83B6) {
        return 0x119;
    }
    return 0xFFFE;
}

/* 0x20D6C0 */
void glyphs_from_sjis(s16 *arg0, u16 *arg1) {
    u16 *var_s1;
    u16 *var_s0;
    u16 var_a0;

    var_s1 = arg0;
    var_a0 = *arg1;
    var_s0 = arg1;
    if (var_a0 & 0xFF) {
        do {
            *var_s1 = glyph_of_sjis((s32)var_a0);
            var_s0 += 1;
            var_a0 = *var_s0;
            var_s1 += 1;
        } while (var_a0 & 0xFF);
    }
    *var_s1 = 0xFFFF;
}

/* 0x20D790 */
void glyphs_from_ascii_part(s32 n, u16 *p, u8 *c) {
    s32 i;
    for (i = 0; *c; p++) {
        if (i && ((i++) > n)) {
            break;
        }
        *p = glyph_of_ascii(*c);
        c++;
        if ((*c) == 0x2E) {
            c++;
            i++;
            *p += 0x20;
        }
    }
    *p = 0xFFFF;
}

/* 0x20D850 */
void glyphs_from_number(u16 *p, u32 n) {
    s32 k = 0;
    s32 d = 1;
    while (n >= d) {
        k++;
        d *= 10;
    }
    if (k == 0) {
        k = 1;
    } else {
        d /= 10;
    }
    for (; k; k--) {
        *p = (n / d) + 0x104;
        n %= d;
        d /= 10;
        p++;
    }
    *p = 0xFFFF;
}

/* 0x20D950 */
void glyphs_from_utf8(u16 *d, u8 *s) {
    u8 c;
    while ((c = *s) != 0) {
        if (c == 0xE3) {
            u16 w = s[1] << 8;
            w |= s[2];
            *d = glyph_of_kana(w);
            s += 3;
            d++;
        } else {
            *d = glyph_of_ascii(c);
            s++;
            d++;
        }
    }
    *d = 0xFFFF;
}

/* 0x20DA00 */
void glyph_sheet_piece_draw(s32 x, s32 y, s32 r, s32 g, s32 b, s32 page, s32 u, s32 v, s32 w, s32 h) {
    if (D_01C0A4B0) {
        menu_glyph_piece_draw(x + D_01C0A4A8, y + D_01C0A4A0, w, h, r, g, b, D_01C0A4B0, page, u, v, w, h);
    }
}

/* 0x20DA70 */
void glyph_large_draw(s32 x, s32 y, s32 r, s32 g, s32 b, u16 n) {
    s32 page;
    s32 u;
    s32 v;
    if (n < 272) {
        page = n / 128;
        u = n % 8;
        v = (n / 8) - (page * 16);
    } else {
        page = 2;
        u = n % 8;
        v = (n < 280) ? (0xB) : (0xC);
    }
    glyph_sheet_piece_draw(x, y, r, g, b, page, u * 32, v * 32, 32, 32);
}

/* 0x20DB00 */
void glyphs_large_draw(s32 x, s32 y, u16 *s) {
    for (; *s != 0xFFFF; s++, x += 32) {
        if (*s != 0xFFFE) {
            glyph_large_draw(x, y, 0x80, 0x80, 0x80, *s);
        }
    }
}

/* 0x20DB80 */
void glyphs_large_draw_color(s32 x, s32 y, s32 r, s32 g, s32 b, u16 *s) {
    for (; (*s) != 0xFFFF; s++, x += 32) {
        if ((*s) != 0xFFFE) {
            glyph_large_draw(x, y, r, g, b, *s);
        }
    }
}

/* 0x20DC30 */
void glyphs_large_draw_right(s32 n, s32 x, s32 y, u16 *s) {
    n -= glyphs_length(s);
    if (n < 0) {
        n = 0;
    }
    x += n * 32;
    for (; *s != 0xFFFF; s++, x += 32) {
        if (*s != 0xFFFE) {
            glyph_large_draw(x, y, 0x80, 0x80, 0x80, *s);
        }
    }
}

/* 0x20DCF0 */
void glyph_small_draw(s32 x, s32 y, s32 r, s32 g, s32 b, u16 n) {
    s32 page;
    s32 u;
    s32 v;
    if (n < 272) {
        page = 2;
        u = n % 16;
        v = (n / 16) + 4;
    } else if (n < 288) {
        page = 2;
        u = n % 16;
        v = 0x1F;
    } else {
        page = 2;
        u = n % 16;
        v = 0x15;
    }
    glyph_sheet_piece_draw(x, y, r, g, b, page, u * 16, v * 16, 16, 16);
}

/* 0x20DDA0 */
void glyphs_small_draw(s32 x, s32 y, u16 *s) {
    for (; *s != 0xFFFF; s++, x += 16) {
        if (*s != 0xFFFE) {
            glyph_small_draw(x, y, 0x80, 0x80, 0x80, *s);
        }
    }
}

/* 0x20DE20 */
void glyphs_small_draw_right(s32 n, s32 x, s32 y, u16 *s) {
    n -= glyphs_length(s);
    if (n < 0) {
        n = 0;
    }
    x += n * 16;
    for (; *s != 0xFFFF; s++, x += 16) {
        if (*s != 0xFFFE) {
            glyph_small_draw(x, y, 0x80, 0x80, 0x80, *s);
        }
    }
}

/* 0x20DEE0 */
void glyphs_small_draw_part(s32 x, s32 y, u16 *s, s32 n) {
    while (*s != 0xFFFF && n > 0) {
        if (*s != 0xFFFE) {
            glyph_small_draw(x, y, 0x80, 0x80, 0x80, *s);
        }
        x += 16;
        s++;
        n--;
    }
}

/* 0x20DF80 */
void layout_item_draw(PIECE_204890 *r, u16 *q) {
    s32 x;
    s32 y;
    s32 c;
    s32 ox;
    s32 oy;
    menu_sprite_transition(q[5], q[6], q[7], &ox, &oy, &c);
    if (c) {
        x = q[1] + ox;
        y = q[2] + oy;
        if (q[3]) {
            menu_sprite_draw_stretched(x, y, q[3], c, q[4], &r[q[0]]);
        } else {
            menu_sprite_draw(x, y, c, q[4], &r[q[0]]);
        }
    }
}
