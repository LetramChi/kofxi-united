/* 0x347000-0x347FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 r[0x220];
    s8 n[4];
} Q_3477D0;

extern Q_3477D0 *g_lobby_ids;
extern s8 *g_network_socket;
extern s8 *g_lobby_socket;
extern s8 *g_lobby_server;
extern s8 D_003D4200[];
extern s8 D_003D4C60[];
extern s8 D_003D4E10[];
extern s8 D_003D51C0[];
extern s8 D_003D5250[];
extern s8 D_003D5310[];
extern s8 D_01DDFE80[];
extern s8 D_01DE00E0[];
extern u16 g_task_count;
extern u16 g_task_count2;
extern u16 D_01DFBE94;

extern s32 task_set_with_next(s8 *, s8 *);
extern s32 network_message_picture_load(s32);
extern s32 network_draw_task_set(s8 *, s32);
extern s32 task_set_next(s8 *);
extern void menu_layer_lists_reset(void);
extern void menu_text_transition_set(s32, s32);
extern void glyphs_large_draw(s32, s32, s8 *);
extern void layout_sprite_draw(void *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void layout_draw(void *, void *);
extern void menu_choices_draw(s32, void *, void *);
extern void network_background_draw();
extern void network_message_ask();
extern void lobby_connect_poll();
extern void lobby_connect_login_server(void);
extern void lobby_login_send();
extern void lobby_notice_message(void);
extern void lobby_notice_button();
extern void keyboard_letters_draw(s32);
extern void keyboard_draw(void);

/* 0x3472A0 */
void lobby_connect_login_server(void) {
    g_lobby_socket = D_01DDFE80;
    g_lobby_server = D_003D4200;
    g_network_socket = D_01DE00E0;
    task_set_with_next((s8 *)lobby_connect_poll, (s8 *)lobby_login_send);
}

/* 0x347640 */
void lobby_notice_message(void) {
    network_message_picture_load(0x1C);
    network_draw_task_set((s8 *)network_background_draw, 0);
    network_draw_task_set((s8 *)network_message_ask, 1);
    task_set_next((s8 *)lobby_notice_button);
}

/* 0x3477D0 */
void keyboard_draw(void) {
    u16 a = g_task_count;
    u16 c = g_task_count2;
    u16 d = D_01DFBE94;
    u16 x, y;
    menu_layer_lists_reset();
    layout_draw(D_003D4C60, D_003D4E10);
    layout_sprite_draw(D_003D4C60, 0x1B, d * 32 + 0x128, 0x40, 0, 0, 4, 0, 0x80);
    layout_sprite_draw(D_003D4C60, 0x1C, d * 32 + 0x128, 0x40, 0, 0, 4, 0, 0x80);
    if (c < 90) {
        if (c < 45) {
            x = c % 5 * 32 + 0xC8;
            y = c / 5 * 32 + 0x80;
        } else {
            x = c % 5 * 32 + 0x188;
            y = (c - 45) / 5 * 32 + 0x80;
        }
        layout_sprite_draw(D_003D4C60, 0x1D, x, y, 0, 0, 5, 0, 0x80);
        layout_sprite_draw(D_003D4C60, 0x1E, x, y, 0, 0, 5, 0, 0x80);
    } else {
        menu_choices_draw(c - 90, D_003D4C60, D_003D5250);
        menu_choices_draw(c - 90, D_003D4C60, D_003D5310);
    }
    menu_text_transition_set(4, 0);
    glyphs_large_draw(0x130, 0x40, g_lobby_ids->n);
    menu_text_transition_set(5, 0);
    keyboard_letters_draw(a);
    layout_draw(D_003D4C60, D_003D51C0);
}
