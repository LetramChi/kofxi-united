/* 0x34E000-0x34EFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u16 name[32];
    u8 st;
    u8 kind;
    u8 flags;
    u8 count;
    u8 icon;
    s8 q[7];
} E_34E2B0;

extern E_34E2B0 *g_room_list;
extern s32 g_network_state;
extern s32 g_network_pages;
extern s32 g_network_page;
extern s32 g_network_cursor;
extern s32 g_network_area;
extern s8 *g_network_socket;
extern s8 *g_lobby_socket;
extern s8 *g_lobby_server;
extern s8 D_003D4420[];
extern s8 D_003D9090[];
extern s8 D_003D93C0[];
extern s8 D_003D9480[];
extern s8 D_003D94E0[];
extern s8 D_003D9580[];
extern s8 D_003D9590[];
extern s8 D_003D95A0[];
extern s8 D_01DDFF88[];
extern s8 D_01DE21D0[];
extern u8 D_003D9568[];
extern u8 D_003D9570[];
extern u8 D_01DFBEA9;
extern u8 D_01DFBEAA;
extern u8 D_01DFBEAB;

extern s32 task_set_with_next(s8 *, s8 *);
extern void menu_layer_lists_reset(void);
extern void menu_text_transition_set(s32, s32);
extern void glyphs_large_draw(s32, s32, u16 *);
extern void glyphs_large_draw_color(s32, s32, s32, s32, s32, u16 *);
extern void layout_sprite_draw(void *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void layout_draw(void *, void *);
extern void layout_item_draw_number(s32, void *, void *);
extern void layout_digits_draw(s32, s32, void *, void *);
extern void lobby_connect_poll();
extern void room_server_connect(void);
extern void room_enter_send();
extern void room_list_row_draw(s32, s32, s32);
extern void room_list_draw(void);
extern void room_list_draw_search(void);

/* 0x34E010 */
void room_server_connect(void) {
    g_network_state = 0x100;
    g_lobby_socket = D_01DDFF88;
    g_lobby_server = D_003D4420;
    g_network_socket = D_01DE21D0;
    task_set_with_next((s8 *)lobby_connect_poll, (s8 *)room_enter_send);
}

/* 0x34E1E0 */
void room_list_row_draw(s32 u, s32 y, s32 on) {
    if (on) {
        layout_sprite_draw(D_003D9090, 0x27, 0x38, y, 0x210, 0, u, 0, 0x80);
    } else {
        layout_sprite_draw(D_003D9090, 0x24, 0x38, y, 0x210, 0, u, 0, 0x40);
    }
    layout_sprite_draw(D_003D9090, 0x2A, 0x38, y, 0x210, 0, u, 0, 0x80);
}

/* 0x34E2B0 */
void room_list_draw(void) {
    s32 i;
    s32 c;
    s32 last = 7;
    menu_layer_lists_reset();
    layout_draw(D_003D9090, D_003D93C0);
    layout_item_draw_number(g_network_area, D_003D9090, D_003D9480);
    layout_digits_draw(g_network_page + 1, last, D_003D9090, D_003D9580);
    layout_digits_draw(g_network_pages + 1, last, D_003D9090, D_003D9590);
    for (i = 0; i < 7; i++) {
        if (g_room_list[i].st) {
            c = (i & 1) ? (4) : (3);
            room_list_row_draw(c, (i * 32) + 0x78, i == g_network_cursor);
            if ((g_room_list[i].kind == 1) || (g_room_list[i].kind == 2)) {
                layout_sprite_draw(D_003D9090, 0x3C, 0x48, (i * 32) + 0x78, 0, 0, c, 0, 0x80);
            } else {
                menu_text_transition_set(c, 0);
                if (D_01DFBEAA && (g_room_list[i].flags & 1)) {
                    glyphs_large_draw_color(0x40, (i * 32) + 0x78, 0xFF, 0x40, 0x40, g_room_list[i].name);
                } else if (D_01DFBEAB && (g_room_list[i].flags & 2)) {
                    glyphs_large_draw_color(0x40, (i * 32) + 0x78, 0x40, 0xFF, 0x40, g_room_list[i].name);
                } else {
                    glyphs_large_draw(0x40, (i * 32) + 0x78, g_room_list[i].name);
                }
                layout_sprite_draw(D_003D94E0, g_room_list[i].count / 10, 0x148, (i * 32) + 0x78, 0, 0, c, 0, 0x80);
                layout_sprite_draw(D_003D94E0, g_room_list[i].count % 10, 0x168, (i * 32) + 0x78, 0, 0, c, 0, 0x80);
                if (g_room_list[i].st == 1) {
                    layout_sprite_draw(D_003D9090, D_003D9568[g_room_list[i].icon], 0x188, (i * 32) + 0x78, 0, 0, c, 0, 0x80);
                    layout_sprite_draw(D_003D9090, 0x3A, 0x1E8, (i * 32) + 0x78, 0, 0, c, 0, 0x80);
                    layout_sprite_draw(D_003D9090, 0x3B, 0x1E8, (i * 32) + 0x78, 0, 0, 6, 0, 0x80);
                } else {
                    layout_sprite_draw(D_003D9090, D_003D9570[g_room_list[i].icon], 0x188, (i * 32) + 0x78, 0, 0, c, 0, 0x80);
                    layout_sprite_draw(D_003D9090, 0x39, 0x1E8, (i * 32) + 0x78, 0, 0, c, 0, 0x80);
                }
            }
        } else if (i < last) {
            last = i;
        }
    }
    c = (last & 1) ? (4) : (3);
    i = (last * 32) + 0x78;
    room_list_row_draw(c, i, last == g_network_cursor);
    if (D_01DFBEA9) {
        layout_sprite_draw(D_003D9090, 0x3E, 0x48, i, 0, 0, c, 0, 0x80);
    } else {
        layout_sprite_draw(D_003D9090, 0x3D, 0x48, i, 0, 0, c, 0, 0x80);
    }
}

/* 0x34E790 */
void room_list_draw_search(void) {
    s32 i;
    s32 c;
    s32 last = 7;
    menu_layer_lists_reset();
    layout_draw(D_003D9090, D_003D95A0);
    layout_item_draw_number(g_network_area, D_003D9090, D_003D9480);
    layout_digits_draw(g_network_page + 1, last, D_003D9090, D_003D9580);
    layout_digits_draw(g_network_pages + 1, last, D_003D9090, D_003D9590);
    for (i = 0; i < 7; i++) {
        if (g_room_list[i].st) {
            c = (i & 1) ? (4) : (3);
            room_list_row_draw(c, (i * 32) + 0x78, i == g_network_cursor);
            if ((g_room_list[i].kind == 1) || (g_room_list[i].kind == 2)) {
                layout_sprite_draw(D_003D9090, 0x3C, 0x48, (i * 32) + 0x78, 0, 0, c, 0, 0x80);
            } else {
                menu_text_transition_set(c, 0);
                if (g_room_list[i].flags & 1) {
                    glyphs_large_draw_color(0x40, (i * 32) + 0x78, 0xFF, 0x40, 0x40, g_room_list[i].name);
                } else if (g_room_list[i].flags & 2) {
                    glyphs_large_draw_color(0x40, (i * 32) + 0x78, 0x40, 0xFF, 0x40, g_room_list[i].name);
                } else {
                    glyphs_large_draw(0x40, (i * 32) + 0x78, g_room_list[i].name);
                }
                if ((g_room_list[i].count == 0) || (g_room_list[i].count > 100)) {
                    layout_sprite_draw(D_003D94E0, 0xA, 0x160, (i * 32) + 0x78, 0, 0, c, 0, 0x80);
                    layout_sprite_draw(D_003D94E0, 0xA, 0x180, (i * 32) + 0x78, 0, 0, c, 0, 0x80);
                    layout_sprite_draw(D_003D94E0, 0xA, 0x1A0, (i * 32) + 0x78, 0, 0, c, 0, 0x80);
                } else {
                    layout_sprite_draw(D_003D94E0, g_room_list[i].count / 100, 0x160, (i * 32) + 0x78, 0, 0, c, 0, 0x80);
                    layout_sprite_draw(D_003D94E0, (g_room_list[i].count % 100) / 10, 0x180, (i * 32) + 0x78, 0, 0, c, 0,
                                  0x80);
                    layout_sprite_draw(D_003D94E0, g_room_list[i].count % 10, 0x1A0, (i * 32) + 0x78, 0, 0, c, 0, 0x80);
                }
                if (g_room_list[i].st == 1) {
                    layout_sprite_draw(D_003D9090, 0x3A, 0x1E8, (i * 32) + 0x78, 0, 0, c, 0, 0x80);
                    layout_sprite_draw(D_003D9090, 0x3B, 0x1E8, (i * 32) + 0x78, 0, 0, 6, 0, 0x80);
                } else {
                    layout_sprite_draw(D_003D9090, 0x39, 0x1E8, (i * 32) + 0x78, 0, 0, c, 0, 0x80);
                }
            }
        } else if (i < last) {
            last = i;
        }
    }
    c = (last & 1) ? (4) : (3);
    i = (last * 32) + 0x78;
    room_list_row_draw(c, i, last == g_network_cursor);
    layout_sprite_draw(D_003D9090, 0x3F, 0x90, i, 0, 0, c, 0, 0x80);
    layout_sprite_draw(D_003D9090, 0x3D, 0x138, i, 0, 0, c, 0, 0x80);
}
