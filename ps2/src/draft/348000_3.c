/* 0x348000-0x348FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 n;
    s8 name[0x20];
    s8 pad[8];
} B_348250;
typedef struct {
    s32 on;
    s32 b;
    s8 name[32];
} R_348830;
typedef struct {
    s32 p[2];
    s32 b;
    s8 name[0x34];
    s32 v40;
    s8 r[0x100];
    s32 v;
    s8 q[0x3C];
} Y_348830;

extern R_348830 *g_lobby_areas;
extern s32 g_lobby_socket;
extern s32 D_01DE42C0[];
extern s32 g_network_cursor;
extern s8 *g_lobby_ids;
extern s8 g_lobby_packet[];

extern s8 *strcpy(s8 *, s8 *);
extern void *memset(void *, s32, u32);
extern void network_draw_task_set(void (*)(void), s32);
extern void glyphs_to_sjis(s8 *, s8 *);
extern void lobby_packet_send(s32, s32, void *, s32);
extern void network_lists_clear(void);
extern void network_background_draw(void);
extern void network_slide_in_then(void (*)(void));
extern void lobby_reply_wait_then(void (*)(void));
extern void lobby_ids_ask_again(void);
extern void lobby_id_register(void);
extern void lobby_areas_received(void);
extern void lobby_area_menu(void);
extern void lobby_area_menu_draw(void);

/* 0x348340 */
void lobby_id_register(void) {
    B_348250 b;
    memset(&b, 0, 0x24);
    b.n = g_network_cursor + 1;
    glyphs_to_sjis(b.name, g_lobby_ids + 0x220);
    lobby_packet_send(g_lobby_socket, 0x4220, &b, 0x24);
    lobby_reply_wait_then(lobby_ids_ask_again);
}

/* 0x348830 */
void lobby_areas_received(void) {
    s32 i, n;
    Y_348830 *y = (Y_348830 *)g_lobby_packet;
    network_draw_task_set(network_background_draw, 0);
    network_draw_task_set(lobby_area_menu_draw, 1);
    network_lists_clear();
    for (i = 0; i < 6; i++) {
        D_01DE42C0[i] = -1;
    }
    n = y->p[1];
    for (i = 0; i < n; i++, y++) {
        s32 k = y->name[0] - '1';
        g_lobby_areas[k].on = 1;
        D_01DE42C0[k] = y->v40;
        g_lobby_areas[k].b = y->b;
        strcpy(g_lobby_areas[k].name, y->name);
    }
    network_slide_in_then(lobby_area_menu);
}
