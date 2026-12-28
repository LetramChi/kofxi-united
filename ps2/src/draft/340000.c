/* 0x340000-0x340FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
    u8 z;
    u8 z2[3];
} R_334C10;
typedef struct {
    s8 id;
    s8 st;
    s16 x;
    s16 y;
    s8 q[2];
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    s32 v1C;
} W_331CA0;
typedef struct {
    s8 a[16];
    W_331CA0 *w;
} K_331CA0;

extern R_334C10 D_003D3830[];
extern s32 g_menu_fade;
extern s32 g_gallery_view;
extern s32 g_gallery_page;
extern s32 g_gallery_cursor;
extern s32 D_01DDEA6C;
extern s32 D_01DDEA74;
extern s32 g_gallery_kind;
extern s32 D_01DDEA7C;
extern s8 *D_01DDEA40;
extern s8 *D_01DDEA48;
extern s8 *D_01DDEA50;
extern s8 *D_01DDEA58;
extern s8 D_00404F08[];
extern s8 D_0105E880[];
extern s8 D_01DDE910[];
extern s8 D_01DDE970[];
extern u32 D_003D3EE8[];
extern u32 D_003D3EF8[];
extern u8 D_003D3E98[];
extern u8 D_003D3EA0[];
extern u8 g_menu_flags;
extern u8 g_menu_step;
extern u8 g_menu_which;

extern K_331CA0 *task_start(void (*)(void), s8 *, s32, s32, s32);
extern s32 pads_pressed(s32, s32, s32);
extern s32 gallery_entry_unlocked(s32);
extern s8 menu_cursor_up_down(s8, s8);
extern s8 menu_cursor_left_right(s8, s8);
extern u8 gallery_blink_value(u8, u8, u8);
extern void sceGsSetDefLoadImage(void *, s16, s32, s32, s32, s32, s32, s32);
extern void sound_play(s32, s32);
extern void stage_free(void);
extern void task_end(K_331CA0 *);
extern void menu_part_draw(R_334C10 *, s32, s32);
extern void menu_fade_out_task(void);
extern void gallery_page_dots_draw(u8, u8, s32, u32);
extern void gallery_input_task(K_331CA0 *);
extern void gallery_pictures_reset(void);
extern void gallery_packet_begin(void);
extern void gallery_packet_2_begin(void);
extern void gallery_demo_play(void);

/* 0x340470 */
u8 gallery_blink_value(u8 a, u8 b, u8 c) {
    if (b > a) {
        b = c - c * (b - (a + 1)) / (a + 1);
    } else {
        b = b * c / a;
    }
    return b;
}

/* 0x3404D0 */
void gallery_page_dots_draw(u8 a, u8 n, s32 x, u32 y) {
    s32 i;
    if (g_gallery_kind == 2) {
        for (i = 0, y = y; i < n; i++) {
            if (i == a) {
                menu_part_draw(&D_003D3830[D_003D3E98[i]], (x + (i * 32)) - 32, y);
            } else {
                menu_part_draw(&D_003D3830[D_003D3EA0[i]], (x + (i * 32)) - 32, y);
            }
        }
    }

    else {
        for (i = 0, y = y; i < n; i++) {
            if (i == a) {
                menu_part_draw(&D_003D3830[D_003D3E98[i]], x + (i * 32), y);
            } else {
                menu_part_draw(&D_003D3830[D_003D3EA0[i]], x + (i * 32), y);
            }
        }
    }
}

/* 0x340870 */
void gallery_input_task(K_331CA0 *t) {
    s32 k = (u16)pads_pressed(2, 2, 0);
    s32 c, r, x, y;
    s32 n;
    if (k & 0x200) {
        sound_play(0x126, 0);
        D_01DDEA6C = 1;
        g_menu_step = 3;
        g_menu_flags = 0;
        task_end(t);
        return;
    } else if (k & 0x100) {
        sound_play(0x126, 0);
        D_01DDEA6C = -1;
        g_menu_step = 3;
        g_menu_flags = 0;
        task_end(t);
        return;
    } else if (k & 0x2000) {
        if (D_01DDEA7C) {
            sound_play(0x126, 0);
            g_menu_step = 10;
            g_menu_flags = 0;
            task_end(t);
            return;
        }
        switch (g_menu_which) {
        case 15:
        case 16:
            if (gallery_entry_unlocked(g_gallery_cursor)) {
                sound_play(0x126, 0);
                g_menu_fade = 0;
                g_menu_step = 9;
                g_menu_flags = 0;
                task_end(t);
                task_start(menu_fade_out_task, D_00404F08, 0, 0, 0);
                return;
            }
            break;
        case 17:
            if (g_gallery_cursor + g_gallery_page * 9 < 16) {
                if (gallery_entry_unlocked(g_gallery_cursor)) {
                    sound_play(0x126, 0);
                    gallery_demo_play();
                    stage_free();
                }
            } else if (gallery_entry_unlocked(g_gallery_cursor)) {
                sound_play(0x126, 0);
                g_menu_fade = 0;
                g_menu_step = 9;
                g_menu_flags = 0;
                task_end(t);
                task_start(menu_fade_out_task, D_00404F08, 0, 0, 0);
                return;
            }
            break;
        }
    } else if (k & 0x4000) {
        sound_play(0x13E, 0);
        g_menu_step = 10;
        g_menu_flags = 0;
        task_end(t);
        return;
    }
    n = D_003D3EE8[g_gallery_kind];
    if (!((g_gallery_page + 1) * n < D_003D3EF8[g_gallery_kind])) {
        n = D_003D3EF8[g_gallery_kind] % (u32)n;
    }
    if (g_gallery_kind == 2) {
        if (n == 0) {
            c = 3;
            r = 3;
        } else {
            c = n % 3;
            r = n / 3;
        }
        x = g_gallery_cursor % 3;
        y = g_gallery_cursor / 3;
        if (y >= r) {
            x = menu_cursor_left_right(x, c);
        } else {
            x = menu_cursor_left_right(x, 3);
        }
        if (x >= c) {
            y = menu_cursor_up_down(y, r + 1);
            D_01DDEA7C = y == r;
        } else {
            if (r > 0) {
                y = menu_cursor_up_down(y, 4);
            }
            D_01DDEA7C = y == 3;
        }
        g_gallery_cursor = y * 3 + x;
    } else {
        if (n == 0) {
            c = 6;
            r = 3;
        } else {
            c = n % 6;
            r = n / 6;
        }
        x = g_gallery_cursor % 6;
        y = g_gallery_cursor / 6;
        if (y >= r) {
            x = menu_cursor_left_right(x, c);
        } else {
            x = menu_cursor_left_right(x, 6);
        }
        if (x >= c) {
            y = menu_cursor_up_down(y, r + 1);
            D_01DDEA7C = y == r;
        } else if (r > 0) {
            y = menu_cursor_up_down(y, 4);
            D_01DDEA7C = y == 3;
        } else {
            y = menu_cursor_up_down(y, 2);
            D_01DDEA7C = y == 1;
        }
        g_gallery_cursor = y * 6 + x;
    }
}

/* 0x340FB0 */
void gallery_pictures_reset(void) {
    g_gallery_view = 1;
    g_gallery_page = 0;
    g_gallery_cursor = 0;
    D_01DDEA74 = 1;
    D_01DDEA58 = D_0105E880;
    D_01DDEA50 = D_01DDEA58 + 0x500000;
    D_01DDEA48 = D_01DDEA50 + 0x100000;
    D_01DDEA40 = D_01DDEA48;
    gallery_packet_begin();
    gallery_packet_2_begin();
    sceGsSetDefLoadImage(D_01DDE970, 0x3480, 4, 0x13, 0, 0, 0x70, 0x50);
    sceGsSetDefLoadImage(D_01DDE910, 0x3E80, 1, 0, 0, 0, 16, 16);
}
