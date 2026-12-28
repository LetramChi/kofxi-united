/* 0x34A000-0x34AFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 a;
    s8 n[0x20];
    s32 v;
    s32 d;
} B_34A990;

extern s16 g_task_wait;
extern s32 g_lobby_socket;
extern s32 g_network_cursor;
extern s8 D_003D7680[];
extern s8 D_01DEDDA0[];
extern u16 g_task_count;
extern u32 g_task_shared;
extern u8 g_refused_list[][0x22];
extern u8 g_friends_list[][0x22];

extern s32 sound_play(s32, s32, s32);
extern s32 network_message_picture_load(s32, s32, s32);
extern s32 network_draw_task_set(s8 *, s32);
extern s32 glyphs_differ(void *, void *);
extern s32 task_set_next(s8 *);
extern u16 pads_pressed(u8, s32, s32);
extern u16 menu_cursor_by_links(s32, u8, s32);
extern u8 name_in_lists(void *);
extern void *memcpy(void *, void *, u32);
extern void lobby_packet_send(s32, s32, void *, s32);
extern void network_slide_out_then(s32);
extern void network_question_ask();
extern void lobby_reply_wait_then(void (*)(void));
extern void friends_menu_open();
extern void friends_delete_ask(void);
extern void friends_delete_answer();
extern void player_search_ask(void);
extern void player_search_received(void);
extern void player_search_pick(void);
extern void player_search_add_ask(void);

/* 0x34A160 */
void friends_delete_ask(void) {
    s32 temp_a2;

    temp_a2 = g_network_cursor;
    g_task_wait = (s16)temp_a2;
    g_network_cursor = 1;
    network_message_picture_load(0x44, 1, temp_a2);
    network_draw_task_set((s8 *)network_question_ask, 1);
    task_set_next((s8 *)friends_delete_answer);
}

/* 0x34A4E0 */
u8 name_in_lists(void *a) {
    s32 i;
    u8 r = 0;
    for (i = 0; i < 20; i++) {
        if (glyphs_differ(a, g_friends_list[i]) == 0) {
            r |= 1;
            break;
        }
    }
    for (i = 0; i < 20; i++) {
        if (glyphs_differ(a, g_refused_list[i]) == 0) {
            r |= 2;
            break;
        }
    }
    return r;
}

/* 0x34A990 */
void player_search_ask(void) {
    B_34A990 b;
    b.d = 5;
    b.a = 0;
    b.v = g_task_count * 5;
    memcpy(b.n, D_01DEDDA0, 0x20);
    lobby_packet_send(g_lobby_socket, 0x3540, &b, 0x2C);
    lobby_reply_wait_then(player_search_received);
}

/* 0x34ABE0 */
void player_search_pick(void) {
    u16 temp_a1;
    s32 temp_a2;
    s32 temp_s0;

    temp_s0 = pads_pressed(3U, 2, 0) & 0xFFFF;
    temp_a1 = temp_s0 & 0xFFFF;
    temp_a2 = menu_cursor_by_links((s32)D_003D7680, g_network_cursor, temp_s0) & 0xFF;
    g_network_cursor = temp_a2;
    if (temp_a1 & 0x4000) {
        g_network_cursor = 0;
        sound_play(0x13E, 0, temp_a2);
        network_slide_out_then((s32)friends_menu_open);
        return;
    }
    if ((temp_a1 & 0x2000) && ((u32)(temp_a2 % 20) < (u32)g_task_shared)) {
        sound_play(0x126, 0, temp_a2);
        player_search_add_ask();
    }
}
