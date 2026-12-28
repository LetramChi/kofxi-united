/* 0x347000-0x347FFF, part 5: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 q[0x220];
    u16 a220[16];
} P_347AA0;

extern P_347AA0 *g_lobby_ids;
extern s32 g_network_cursor;
extern s32 g_task_shared;
extern s8 D_003D4AD0[];
extern u16 D_003D4C58[];
extern u16 g_task_count;
extern u16 g_task_count2;
extern u16 D_01DFBE94;
extern void *D_01DFBE9C;
extern void *D_01DFBEA0;

extern s32 network_message_picture_load(s32, s32, s32);
extern s32 network_draw_task_set(s8 *, s32);
extern s32 task_set_next(s8 *);
extern u16 pads_pressed(s32, s32, s32);
extern u8 menu_cursor_by_links(void *, u8, u16);
extern void *memcpy(void *, void *, u32);
extern void *memset(void *, s32, u32);
extern void sound_play(s32, s32);
extern void network_background_draw();
extern void network_slide_out_then(void *);
extern void network_question_ask();
extern void keyboard_input(void);
extern void lobby_id_delete_ask(void);
extern void lobby_id_delete_answer();
extern void lobby_id_menu_quit_ask(void);
extern void lobby_id_menu_quit_answer();

/* 0x347AA0 */
void keyboard_input(void) {
    u16 col = g_task_count;
    u16 cur = g_task_count2;
    u16 pos = D_01DFBE94;
    u16 k = pads_pressed(3, 2, 0);
    u16 r = menu_cursor_by_links(D_003D4AD0, cur, k);
    if (k & 0x2000) {
        if (r != 0x60) {
            sound_play(0x126, 0);
        } else {
            sound_play(0x13E, 0);
        }
        if (r <= 89) {
            g_lobby_ids->a220[pos] = r + D_003D4C58[col];
            if (pos < 7) {
                pos++;
            }
        } else {
            switch (r) {
            case 0x5A:
            case 0x5B:
            case 0x5C:
                col = r - 0x5A;
                break;
            case 0x5D:
                memset(g_lobby_ids->a220, 0xFF, 0x20);
                pos = 0;
                break;
            case 0x5E:
                if (pos) {
                    pos--;
                }
                break;
            case 0x5F:
                if ((pos < 7) && (g_lobby_ids->a220[pos] != 0xFFFF)) {
                    pos++;
                }
                break;
            case 0x60:
                network_slide_out_then(D_01DFBEA0);
                break;
            case 0x61:
                if (g_lobby_ids->a220[0] == 0xFFFF) {
                    network_slide_out_then(D_01DFBEA0);
                } else {
                    network_slide_out_then(D_01DFBE9C);
                }
                break;
            }
        }
    } else if (k & 0x400) {
        sound_play(0x126, 0);
        col = (col == 0) ? (2) : (col - 1);
    } else if (k & 0x800) {
        sound_play(0x126, 0);
        col = (col == 2) ? (0) : (col + 1);
    } else if (k & 8) {
        if (g_lobby_ids->a220[0] != 0xFFFF) {
            sound_play(0x126, 0);
            network_slide_out_then(D_01DFBE9C);
            return;
        }
        sound_play(0x13E, 0);
    } else if (k & 0x4000) {
        sound_play(0x13E, 0);
        {
            P_347AA0 *p = g_lobby_ids;
            if (p->a220[pos] != 0xFFFF) {
                memcpy(&p->a220[pos], &p->a220[pos + 1], 0x10);
            } else if (pos) {
                pos--;
            }
        }
    }
    g_task_count = col;
    g_task_count2 = r;
    D_01DFBE94 = pos;
}

/* 0x347E30 */
void lobby_id_delete_ask(void) {
    s32 temp_a2;

    temp_a2 = g_network_cursor;
    g_task_shared = temp_a2;
    g_network_cursor = 1;
    network_message_picture_load(0x18, 1, temp_a2);
    network_draw_task_set((s8 *)network_background_draw, 0);
    network_draw_task_set((s8 *)network_question_ask, 1);
    task_set_next((s8 *)lobby_id_delete_answer);
}

/* 0x347FB0 */
void lobby_id_menu_quit_ask(void) {
    s32 temp_a2;

    temp_a2 = g_network_cursor;
    g_task_shared = temp_a2;
    g_network_cursor = 1;
    network_message_picture_load(0x19, 1, temp_a2);
    network_draw_task_set((s8 *)network_background_draw, 0);
    network_draw_task_set((s8 *)network_question_ask, 1);
    task_set_next((s8 *)lobby_id_menu_quit_answer);
}
