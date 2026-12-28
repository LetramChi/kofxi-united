/* 0x34E000-0x34EFFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u16 name[16];
    s8 str[32];
    u8 st;
    u8 kind;
    u8 flags;
    u8 count;
    u8 icon;
    s32 id;
} E_34EF00;
typedef struct {
    s32 id;
    s8 name[44];
    s32 k30;
    s8 q[92];
    u32 at;
    s8 r[68];
} I_34EF00;
typedef struct {
    s32 a;
    s32 n;
    I_34EF00 it[1];
} Z_34EF00;
typedef struct {
    s32 a0;
    s32 z;
    s32 a8;
    s8 q[68];
    s8 name[140];
    u32 flags;
    s8 r[668];
} MSG_34EF00;

extern E_34EF00 *g_room_list;
extern s32 g_room;
extern s32 g_lobby_socket;
extern s32 g_network_pages;
extern s32 g_network_page;
extern s32 g_network_cursor;
extern s32 g_network_area;
extern s32 D_01DFBE70;
extern s8 g_own_name[];
extern s8 D_009E9570[];
extern u8 g_own_level_free;
extern u8 g_own_level;
extern u8 g_rival_level;
extern u8 D_01DE4308;
extern u8 D_01DFBEA8;
extern u8 D_01DFBEA9;
extern u8 D_01DFBEAA;
extern volatile u16 g_task_count;

extern u16 pads_pressed(s32, s32, s32);
extern u8 menu_cursor_up_down_wrap(u8, u8, u16);
extern void *memset(void *, s32, u32);
extern void *strcpy(void *, void *);
extern void sound_play(s32, s32);
extern void lobby_packet_send(s32, s32, void *, s32);
extern void network_slide_out_then(void *);
extern void lobby_reply_wait_then(void *);
extern void room_list_ask(void);
extern void room_list_input(void);
extern void room_none_message(void);
extern void room_refused_message(void);
extern void automatch_start(void);
extern void challenge_send_and_wait(void);
extern void room_challenge_send(void);
extern void lobby_back_from_room(void);
extern void task_set_next(void *);

/* 0x34EF00 */
void room_list_input(void) {
    MSG_34EF00 m;
    s32 i;
    s32 n;
    u16 k;
    s32 old;
    u8 v;
    s32 f;
    g_task_count++;
    if (g_task_count >= 300) {
        task_set_next(room_list_ask);
        return;
    }
    k = pads_pressed(3, 2, 0);
    old = g_network_page;
    if (k & 0x200) {
        if (old < g_network_pages) {
            sound_play(0x125, 0);
            g_network_page++;
        } else {
            sound_play(0x13E, 0);
        }
    }
    if (k & 0x100) {
        if (g_network_page) {
            sound_play(0x125, 0);
            g_network_page--;
        } else {
            sound_play(0x13E, 0);
        }
    }
    if (old != g_network_page) {
        task_set_next(room_list_ask);
        return;
    }
    n = 0;
    for (i = 0; i < 7; i++) {
        if (g_room_list[i].st) {
            n++;
        }
    }
    if (n < g_network_cursor) {
        g_network_cursor = n;
    }
    if (n != 0) {
        g_network_cursor = menu_cursor_up_down_wrap(n + 1, g_network_cursor, k);
    }
    if (k & 0x2000) {
        if (g_room_list[g_network_cursor].st == 0) {
            sound_play(0x126, 0);
            if (g_network_area && D_01DFBEA9) {
                D_01DFBE70 = 0;
                task_set_next(automatch_start);
                return;
            }
            memset(&m, 0, 0x37C);
            v = (g_network_area == 0) ? (g_own_level_free) : (g_own_level);
            f = 0;
            f += D_01DFBEAA;
            f <<= 8;
            f += v;
            f <<= 8;
            f += D_01DFBEA9;
            f <<= 8;
            f += D_01DFBEA8;
            m.a0 = 1;
            m.z = 0;
            m.a8 = 0;
            D_01DE4308 = D_01DFBEA8;
            m.flags = f;
            strcpy(m.name, g_own_name);
            lobby_packet_send(g_lobby_socket, 0x1110, &m, 0x37C);
            lobby_reply_wait_then(challenge_send_and_wait);
        } else {
            if ((*(g_room_list + g_network_cursor)).kind == 0) {
                if (g_room_list[g_network_cursor].st == 1) {
                    sound_play(0x126, 0);
                    D_01DE4308 = (*(g_network_cursor + g_room_list)).icon;
                    g_room = (*(g_network_cursor + g_room_list)).id;
                    g_rival_level = (*(g_network_cursor + g_room_list)).count;
                    if (g_network_area) {
                        if (g_rival_level <= 0) {
                            g_rival_level = 1;
                        }
                        if (g_rival_level > 99) {
                            g_rival_level = 99;
                        }
                    }
                    strcpy(D_009E9570, (*(g_room_list + g_network_cursor)).str);
                    task_set_next(room_challenge_send);
                } else {
                    if ((*(g_room_list + g_network_cursor)).st) {
                        task_set_next(room_none_message);
                    }
                    return;
                }
            } else {
                task_set_next(room_refused_message);
                return;
            }
        }
        return;
    }
    if (k & 0x4000) {
        sound_play(0x13E, 0);
        network_slide_out_then(lobby_back_from_room);
    }
}
