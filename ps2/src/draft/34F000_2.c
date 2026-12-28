/* 0x34F000-0x34FFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 n[0x40];
    u8 a;
    u8 b;
    u8 c;
    u8 d;
    u8 e;
    s32 id;
} Z_34F3D0;
typedef struct {
    s32 id;
    s8 n[0x2C];
    s32 v;
    s8 s[0x5C];
    s32 w;
    s8 t[0x40];
    s32 pad;
} I_34F3D0;
typedef struct {
    s32 pg;
    s32 n;
    I_34F3D0 it[1];
} J_34F3D0;

extern J_34F3D0 g_lobby_packet;
extern Z_34F3D0 *g_room_list;
extern s32 g_room;
extern s32 g_network_pages;
extern s32 g_network_page;

extern u8 name_in_lists(void *);
extern void glyphs_from_sjis(void *, void *);
extern void network_lists_clear(void);
extern void room_search_ask(void);
extern void room_search_received(void);
extern void room_none_message(void);
extern void room_gone_message(void);
extern void task_set_next(void (*)(void));

/* 0x34F3D0 */
void room_search_received(void) {
    s32 i;
    J_34F3D0 *j = (J_34F3D0 *)(s32)&g_lobby_packet;
    u32 w;
    s32 v;
    network_lists_clear();
    g_network_pages = j->pg / 20;
    if (j->n) {
        for (i = 0; i < j->n; i++) {
            glyphs_from_sjis(&g_room_list[i], j->it[i].n);
            v = j->it[i].v;
            w = j->it[i].w;
            g_room_list[i].a = v;
            g_room_list[i].d = w >> 16;
            g_room_list[i].e = w;
            g_room_list[i].id = j->it[i].id;
            g_room_list[i].c = name_in_lists(&g_room_list[i]);
            if (g_room == g_room_list[i].id) {
                task_set_next(room_none_message);
                return;
            }
        }
    }
    if (g_network_page == g_network_pages) {
        task_set_next(room_gone_message);
    } else {
        g_network_page++;
        task_set_next(room_search_ask);
    }
}
