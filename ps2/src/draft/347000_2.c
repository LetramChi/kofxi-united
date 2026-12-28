/* 0x347000-0x347FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[32];
    s8 b[32];
    s8 c[32];
} R_347550;
typedef struct {
    s8 p[0x104];
    s8 a[32];
    s8 b[32];
    s8 c[0x60 - 0];
} Z_347550;

extern R_347550 *g_lobby_ids;
extern s16 g_task_wait;
extern s32 g_network_cursor;
extern s32 g_task_shared;
extern s8 g_lobby_packet[];

extern s32 sound_play(s32, s32);
extern s32 task_set_with_next(s8 *, s32);
extern s32 pads_pressed(s32, s32, s32);
extern s32 task_set_next(s8 *);
extern void *memcpy(void *, void *, u32);
extern void network_draw_task_set(void (*)(void), s32);
extern void glyphs_from_sjis(s8 *, s8 *);
extern void network_draw_tasks_end(void);
extern void network_lists_clear(void);
extern void network_background_draw(void);
extern void network_slide_in_then(void (*)(void));
extern void lobby_reply_wait();
extern void lobby_reply_wait_then(s32);
extern void lobby_ids_ask();
extern void lobby_ids_received_again(void);
extern void lobby_notice_button(void);
extern void lobby_id_menu(void);
extern void lobby_id_menu_draw(void);

/* 0x347260 */
void lobby_reply_wait_then(s32 arg0) {
    g_task_wait = 0x4B0;
    task_set_with_next((s8 *)lobby_reply_wait, arg0);
}

/* 0x347550 */
void lobby_ids_received_again(void) {
    s32 i;
    s8 *z;
    g_network_cursor = g_task_shared;
    z = (s8 *)(s32)g_lobby_packet;
    network_lists_clear();
    for (i = 0; i < 5; i++) {
        memcpy(g_lobby_ids[i].a, z + 0x104, 32);
        memcpy(g_lobby_ids[i].b, z + 0x124, 32);
        glyphs_from_sjis(g_lobby_ids[i].c, g_lobby_ids[i].b);
        z += 0xA4;
    }
    network_draw_tasks_end();
    network_draw_task_set(network_background_draw, 0);
    network_draw_task_set(lobby_id_menu_draw, 1);
    network_slide_in_then(lobby_id_menu);
}

/* 0x347690 */
void lobby_notice_button(void) {
    if (pads_pressed(3, 0, 0x2000) != 0) {
        sound_play(0x126, 0);
        task_set_next((s8 *)lobby_ids_ask);
    }
}
