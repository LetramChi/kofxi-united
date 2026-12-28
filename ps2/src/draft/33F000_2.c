/* 0x33F000-0x33FFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
    u8 z;
    s8 p[3];
} R_330D40;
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
    s32 v20[3];
    s32 v2C;
} W_33F940;
typedef struct {
    s8 a[16];
    W_33F940 *w;
} K_33F940;

extern R_330D40 D_003D3830[];
extern R_330D40 D_003D38B4;
extern R_330D40 D_003D3C68;
extern s32 D_003D3EA8[];
extern s32 D_003D3EB8[];
extern s32 D_003D3EC8[];
extern s32 D_003D3ED8[];
extern s32 g_gallery_page;
extern s32 g_gallery_cursor;
extern s32 g_gallery_kind;
extern s32 D_01DDEA7C;
extern u32 D_003D3EF8[];
extern u32 g_frame_count;
extern u8 D_003D3E90[];
extern u8 D_003D3F08[];
extern u8 g_menu_flags;
extern u8 g_menu_step;
extern u8 g_menu_which;

extern u8 gallery_blink_value(u8, u8, u8);
extern void task_end(K_33F940 *);
extern void menu_part_draw(R_330D40 *, s32, s32);
extern void menu_part_draw_sized(R_330D40 *, s32, s32, s32, s32, s32, s32);
extern void menu_part_draw_alpha(R_330D40 *, s32, s32, s32);
extern void menu_part_draw_stretched(R_330D40 *, s32, s32, s32, s32);
extern void menu_part_draw_stretched_alpha(R_330D40 *, s32, s32, s32, s32, s32);
extern void gallery_list_item_task(K_33F940 *);
extern void gallery_page_dots_draw(u8, u8, s32, s32);
extern void gallery_entry_draw(s32, s32, s32);

/* 0x33F940 */
void gallery_list_item_task(K_33F940 *t) {
    W_33F940 *w;
    R_330D40 *b;
    s32 x, y, i, n;
    s32 g;
    g = gallery_blink_value(0x7F, 0xFF * (g_frame_count % 120) / 120, 0xE0);
    w = t->w;
    x = w->x;
    y = w->y;
    switch (w->st) {
    case 0:
        if (w->vC == 0) {
            x += w->v14;
            if (x >= w->v18) {
                x = w->v18;
                w->st++;
                if (w->v2C) {
                    g_menu_flags |= 2;
                }
            }
        } else {
            x -= w->v14;
            if (x <= w->v18) {
                x = w->v18;
                w->st++;
                if (w->v2C) {
                    g_menu_flags |= 2;
                }
            }
        }
        break;
    case 1:
        switch (w->id) {
        case 0:
        case 7:
        case 8:
            if (g_menu_step >= 9) {
                w->st++;
            }
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            if (g_menu_step >= 9) {
                w->st++;
            } else if (g_menu_step == 3) {
                w->st++;
            }
            break;
        }
        break;
    case 2:
        if (w->vC == 0) {
            x -= 0x30;
            if (x <= -0x120) {
                if (w->v2C) {
                    g_menu_flags |= 2;
                }
                task_end(t);
                return;
            }
        } else {
            x += 0x30;
            if (x > 0x280) {
                if (w->v2C) {
                    g_menu_flags |= 2;
                }
                task_end(t);
                return;
            }
        }
        break;
    }
    w->x = x;
    w->y = y;
    b = (R_330D40 *)(s32)D_003D3830;
    if (g_gallery_kind == 2) {
        switch (w->id) {
        case 0:
            menu_part_draw(&b[D_003D3E90[(s32)(g_menu_which - 15)]], x, y);
            gallery_page_dots_draw(g_gallery_page, D_003D3F08[g_gallery_kind], x + 0xA8, y);
            break;
        case 1:
        case 3:
            i = w->id - 1;
            n = i * 3;
            if ((g_gallery_page * 9) - -n <= D_003D3EF8[g_gallery_kind]) {
                if (i == g_gallery_cursor / 3 && D_01DDEA7C == 0) {
                    menu_part_draw_stretched(&b[45], x + 0x20, y, 0x280, 0x40);
                } else {
                    menu_part_draw_stretched_alpha(&b[44], x + 0x20, y, 0x280, 0x40, 0xA0);
                }
                gallery_entry_draw(x, y, n);
                gallery_entry_draw(x + 0xB8, y, n + 1);
                gallery_entry_draw(x + 0x170, y, n + 2);
                menu_part_draw_stretched(&b[10], x + 0x20, y, 0x280, 0x40);
                if (i == g_gallery_cursor / 3 && D_01DDEA7C == 0) {
                    menu_part_draw_alpha(&D_003D3C68, x + D_003D3EC8[g_gallery_cursor % 3], y, g);
                }
            }
            break;
        case 2:
            i = w->id - 1;
            n = i * 3;
            if ((g_gallery_page * 9) - -n <= D_003D3EF8[g_gallery_kind]) {
                if (i == g_gallery_cursor / 3 && D_01DDEA7C == 0) {
                    menu_part_draw_stretched(&b[45], x - 0x280, y, 0x260, 0x40);
                } else {
                    menu_part_draw_stretched_alpha(&b[44], x - 0x280, y, 0x260, 0x40, 0xA0);
                }
                gallery_entry_draw(x - 0x1F0, y, n);
                gallery_entry_draw(x - 0x138, y, n + 1);
                gallery_entry_draw(x - 0x80, y, n + 2);
                menu_part_draw_stretched(&b[10], x - 0x280, y, 0x260, 0x40);
                if (i == g_gallery_cursor / 3 && D_01DDEA7C == 0) {
                    menu_part_draw_alpha(&D_003D3C68, x - D_003D3ED8[g_gallery_cursor % 3], y, g);
                }
            }
            break;
        case 4:
        case 5:
        case 6:
            break;
        case 7:
            menu_part_draw(&b[13], x, y);
            menu_part_draw(&b[14], x + 0x40, y);
            menu_part_draw(&b[15], x + 0x80, y);
            menu_part_draw(&b[16], x + 0xc0, y);
            menu_part_draw(&b[17], x + 0x100, y);
            break;
        case 8:
            if (D_01DDEA7C) {
                menu_part_draw(&b[7], x, y);
                menu_part_draw_sized(&b[8], x + 0x20, y, -0x57CD, 0x40, 0x20, 0xFF);
                menu_part_draw(&b[9], x + 0x60, y);
            } else {
                menu_part_draw_alpha(&b[4], x, y, 0xA0);
                menu_part_draw_sized(&b[5], x + 0x20, y, -0x57CD, 0x40, 0x20, 0xA0);
                menu_part_draw_alpha(&b[6], x + 0x60, y, 0xA0);
            }
            menu_part_draw(&b[3], x, y);
            break;
        }
    } else {
        switch (w->id) {
        case 0:
            menu_part_draw(&b[D_003D3E90[(s32)(g_menu_which - 15)]], x, y);
            gallery_page_dots_draw(g_gallery_page, D_003D3F08[g_gallery_kind], x + 0xA8, y);
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            i = w->id - 1;
            n = i * 3;
            if ((g_gallery_page * 9 * 2) - -n <= D_003D3EF8[g_gallery_kind]) {
                if (i & 1) {
                    if (i == g_gallery_cursor / 3) {
                        menu_part_draw_stretched(&b[45], x + 0x20, y, 0x100, 0x40);
                    } else {
                        menu_part_draw_stretched_alpha(&b[44], x + 0x20, y, 0x100, 0x40, 0xA0);
                    }
                    gallery_entry_draw(x, y, n);
                    gallery_entry_draw(x + 0x58, y, n + 1);
                    gallery_entry_draw(x + 0xB0, y, n + 2);
                    menu_part_draw_stretched(&b[10], x + 0x20, y, 0x100, 0x40);
                    if (i == g_gallery_cursor / 3 && D_01DDEA7C == 0) {
                        menu_part_draw_alpha(&D_003D38B4, x + D_003D3EA8[g_gallery_cursor % 3], y, g);
                    }
                } else {
                    if (i == g_gallery_cursor / 3) {
                        menu_part_draw_stretched(&b[45], x, y, 0x100, 0x40);
                    } else {
                        menu_part_draw_stretched_alpha(&b[44], x, y, 0x100, 0x40, 0xA0);
                    }
                    gallery_entry_draw(x + 0x38, y, n);
                    gallery_entry_draw(x + 0x90, y, n + 1);
                    gallery_entry_draw(x + 0xE8, y, n + 2);
                    menu_part_draw_stretched(&b[10], x, y, 0x108, 0x40);
                    if (i == g_gallery_cursor / 3 && D_01DDEA7C == 0) {
                        menu_part_draw_alpha(&D_003D38B4, x + D_003D3EB8[g_gallery_cursor % 3], y, g);
                    }
                }
            }
            break;
        case 7:
            menu_part_draw(&b[13], x, y);
            menu_part_draw(&b[14], x + 0x40, y);
            menu_part_draw(&b[15], x + 0x80, y);
            menu_part_draw(&b[16], x + 0xc0, y);
            menu_part_draw(&b[17], x + 0x100, y);
            break;
        case 8:
            if (D_01DDEA7C) {
                menu_part_draw(&b[7], x, y);
                menu_part_draw_sized(&b[8], x + 0x20, y, -0x57CD, 0x40, 0x20, 0xFF);
                menu_part_draw(&b[9], x + 0x60, y);
            } else {
                menu_part_draw_alpha(&b[4], x, y, 0xA0);
                menu_part_draw_sized(&b[5], x + 0x20, y, -0x57CD, 0x40, 0x20, 0xA0);
                menu_part_draw_alpha(&b[6], x + 0x60, y, 0xA0);
            }
            menu_part_draw(&b[3], x, y);
            break;
        }
    }
}
