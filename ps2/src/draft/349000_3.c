/* 0x349000-0x349FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u16 n[16];
    u8 on;
    u8 q;
} E_3493B0;

extern E_3493B0 g_refused_list[];
extern E_3493B0 g_friends_list[];
extern s32 g_network_cursor;
extern s32 g_task_shared;
extern s32 D_01DFBE88;
extern s8 D_003D6F10[];
extern u8 D_003D6F60[];
extern u8 D_003D6F68[];

extern u16 pads_pressed(s32, s32, s32);
extern u8 menu_cursor_by_links(void *, u8, u16);
extern void sound_play(s32, s32);
extern void network_slide_out_then(void (*)(void));
extern void network_return_tasks_set(void (*)(void), void (*)(void));
extern void keyboard_open(void);
extern void friends_menu_back(void);
extern void friends_list_pick(void);
extern void friends_list_page(void);
extern void friends_add_ask(void);
extern void friends_list_return(void);
extern void friends_delete_ask(void);
extern void task_set_next(void (*)(void));

/* 0x349A30 */
void friends_list_pick(void) {
    E_3493B0 *t = D_01DFBE88 == 1 ? g_friends_list : g_refused_list;
    u16 k = pads_pressed(3, 2, 0);
    g_network_cursor = menu_cursor_by_links(D_003D6F10, g_network_cursor, k);
    if (k & 0x2000) {
        if (t[g_network_cursor].n[0] == 0xFFFF) {
            sound_play(0x126, 0);
            network_return_tasks_set(friends_add_ask, friends_list_return);
            g_task_shared = g_network_cursor;
            network_slide_out_then(keyboard_open);
        } else {
            sound_play(0x126, 0);
            if (t[g_network_cursor].on == 0) {
                g_network_cursor += 20;
            } else {
                g_network_cursor += 40;
            }
            task_set_next(friends_list_page);
        }
    } else if (k & 0x4000) {
        sound_play(0x13E, 0);
        network_slide_out_then(friends_menu_back);
    }
}

/* 0x349BA0 */
void friends_list_page(void) {
    E_3493B0 *t = D_01DFBE88 == 1 ? g_friends_list : g_refused_list;
    s32 i = g_network_cursor % 20;
    s32 pg = g_network_cursor / 20;
    u16 k = pads_pressed(3, 2, 0);
    if (k & 0x80) {
        sound_play(0x125, 0);
        pg = D_003D6F60[pg];
    } else if (k & 0x20) {
        sound_play(0x125, 0);
        pg = D_003D6F68[pg];
    }
    g_network_cursor = i + pg * 20;
    if (k & 0x2000) {
        sound_play(0x126, 0);
        if (pg == 3) {
            network_slide_out_then(friends_delete_ask);
            return;
        }
        t[i].on = pg - 1;
    } else if (k & 0x4000) {
        g_network_cursor = i;
        task_set_next(friends_list_pick);
    }
}
