/* 0x34E000-0x34EFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 n;
    s8 name[0x20];
    s8 what[8];
} B_34CE40;
typedef struct {
    s32 a;
    s32 b;
    s32 c;
} PG_33F2C0;
typedef struct {
    u16 n[0x10];
    s8 s[0x20];
    u8 a;
    s8 b;
    u8 c;
    u8 d;
    u8 e;
    s32 id;
} Z_34ECB0;
typedef struct {
    s32 id;
    s8 name[0x2C];
    s32 x;
    s8 p[0x5C];
    u32 y;
    s8 q[0x44];
} E_34ECB0;
typedef struct {
    s32 a;
    s32 n;
    E_34ECB0 e[1];
} H_34ECB0;

extern H_34ECB0 g_lobby_packet;
extern Z_34ECB0 *g_room_list;
extern s32 g_lobby_socket;
extern s32 g_network_pages;
extern s32 g_network_page;
extern s32 g_network_cursor;
extern s32 g_lobby_id;
extern s32 g_network_area;
extern s8 D_00405200[];
extern s8 D_01DEDDA0[];
extern u16 g_task_count;

extern s8 *strcpy(s8 *, s8 *);
extern u8 name_in_lists(void *);
extern void *memcpy(void *, void *, u32);
extern void *memset(void *, s32, u32);
extern void network_draw_task_set(void (*)(void), s32);
extern void glyphs_from_sjis(void *, void *);
extern void lobby_packet_send(s32, s32, void *, s32);
extern void network_lists_clear(void);
extern void network_slide_in_then(void (*)(void));
extern void lobby_reply_wait_then(void (*)(void));
extern void room_enter_send(void);
extern void room_list_ask_first(void);
extern void room_list_ask(void);
extern void room_list_draw(void);
extern void room_list_draw_search(void);
extern void room_list_received(void);
extern void room_list_input(void);
extern void task_set_next(void (*)(void));

/* 0x34E060 */
void room_enter_send(void) {
    B_34CE40 b;
    memset(&b, 0, 0x2C);
    b.n = g_lobby_id;
    memcpy(b.name, D_01DEDDA0, 0x20);
    strcpy(b.what, D_00405200);
    lobby_packet_send(g_lobby_socket, 0x1010, &b, 0x2C);
    lobby_reply_wait_then(room_list_ask_first);
}

/* 0x34E0E0 */
void room_list_ask_first(void) {
    PG_33F2C0 b;
    g_network_page = 0;
    g_network_cursor = -1;
    memset(&b, 0, 12);
    b.a = g_lobby_id;
    b.b = 1;
    b.c = 7;
    lobby_packet_send(g_lobby_socket, 0x1410, &b, 12);
    lobby_reply_wait_then(room_list_received);
}

/* 0x34E160 */
void room_list_ask(void) {
    PG_33F2C0 b;
    memset(&b, 0, 12);
    b.a = g_lobby_id;
    b.b = g_network_page * 7 + 1;
    b.c = 7;
    lobby_packet_send(g_lobby_socket, 0x1410, &b, 12);
    lobby_reply_wait_then(room_list_received);
}

/* 0x34ECB0 */
void room_list_received(void) {
    u32 y;
    s32 m;
    s32 i;
    H_34ECB0 *h = (H_34ECB0 *)(&g_lobby_packet);
    network_lists_clear();
    m = h->a / 8;
    g_network_pages = m;
    if (h->n) {
        for (i = 0; i < h->n; i++) {
            y = h->e[i].y;
            glyphs_from_sjis(g_room_list[i].n, h->e[i].name);
            strcpy(g_room_list[i].s, h->e[i].name);
            g_room_list[i].a = h->e[i].x;
            g_room_list[i].d = y >> 16;
            g_room_list[i].b = y >> 8;
            g_room_list[i].e = y;
            g_room_list[i].id = h->e[i].id;
            g_room_list[i].c = name_in_lists(g_room_list[i].n);
            if (g_network_area == 0) {
                g_room_list[i].b = 0;
            }
            if (g_network_area && (g_room_list[i].d > 99)) {
                g_room_list[i].d = 99;
            }
        }
    } else if (m < g_network_page) {
        g_network_page = m;
        task_set_next(room_list_ask);
        return;
    }
    g_task_count = 0;
    if (g_network_cursor < 0) {
        g_network_cursor = 0;
        if (g_network_area == 0) {
            network_draw_task_set(room_list_draw_search, 1);
        } else {
            network_draw_task_set(room_list_draw, 1);
        }
        network_slide_in_then(room_list_input);
    } else {
        task_set_next(room_list_input);
    }
}
