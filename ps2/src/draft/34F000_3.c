/* 0x34F000-0x34FFFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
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
extern Z_34EF00 g_lobby_packet;
extern s32 g_room;
extern s32 g_lobby_socket;
extern s32 g_network_pages;
extern s32 g_network_page;
extern s32 g_network_area;
extern s32 D_01DFBE70;
extern s8 g_own_name[];
extern s8 D_009E9570[];
extern u16 D_01DFBDD0[][16];
extern u8 g_own_level_free;
extern u8 g_own_level;
extern u8 g_rival_level;
extern u8 D_01DE4308;
extern u8 D_01DFBEA8;
extern u8 D_01DFBEA9;
extern u8 D_01DFBEAA;
extern u8 D_01DFBEAB;

extern s32 name_was_refused(s32, void *);
extern u8 name_in_lists(E_34EF00 *);
extern u8 friend_name_not_allowed(E_34EF00 *);
extern void *memcpy(void *, void *, u32);
extern void *memset(void *, s32, u32);
extern void *strcpy(void *, void *);
extern void glyphs_from_sjis(u16 *, s8 *);
extern void lobby_packet_send(s32, s32, void *, s32);
extern void network_lists_clear(void);
extern void lobby_reply_wait_then(void *);
extern void automatch_ask_page(void);
extern void automatch_received(void);
extern void automatch_ask_page_2(void);
extern void automatch_received_2(void);
extern void challenge_send_and_wait(void);
extern void room_challenge_send(void);
extern void task_set_next(void *);

static inline s32 full_34F790(E_34EF00 *e, s32 i) {
    return e[i].st == 1;
}

static inline s32 full_34FCE0(E_34EF00 *e, s32 i) {
    return e[i].st == 1;
}

/* 0x34F790 */
void automatch_received(void) {
    s32 i;
    u32 at;
    u8 v;
    u8 t;
    u16 sel;
    Z_34EF00 *z = (Z_34EF00 *)(&g_lobby_packet);
    MSG_34EF00 m;
    network_lists_clear();
    sel = 0xFFFF;
    g_network_pages = z->a / 20;
    if ((D_01DFBE70 < 5) && z->n) {
        for (i = 0; i < z->n; i++) {
            glyphs_from_sjis(g_room_list[i].name, z->it[i].name);
            strcpy(g_room_list[i].str, z->it[i].name);
            at = z->it[i].at;
            g_room_list[i].st = z->it[i].k30;
            g_room_list[i].count = at >> 16;
            g_room_list[i].icon = at;
            g_room_list[i].id = z->it[i].id;
            g_room_list[i].flags = name_in_lists(&g_room_list[i]);
            t = at >> 8;
            if (t) {
                g_room_list[i].kind = t;
            }
            if (((D_01DFBEA9 == 1) || (D_01DFBEA8 == g_room_list[i].icon)) ||
                ((D_01DFBEA9 == 2) && (g_room_list[i].kind == 1))) {
                if ((g_room_list[i].st == 1) && (name_was_refused(D_01DFBE70, &g_room_list[i]) == 0)) {
                    if (D_01DFBEA9) {
                        v = friend_name_not_allowed(&g_room_list[i]);
                        if (!(v & 1)) {
                            sel = i;
                            if (D_01DFBEAB == 0) {
                                break;
                            }
                            if (!(v & 2)) {
                                sel = 0xFFFF;
                            }
                        }
                    } else {
                        sel = i;
                    }
                }
            }
        }
    }
    if (sel != 0xFFFF) {
        D_01DE4308 = g_room_list[sel].icon;
        if ((D_01DFBEA9 == 2) && (g_room_list[sel].kind == 1)) {
            D_01DE4308 = D_01DFBEA8;
        }
        g_room = g_room_list[sel].id;
        g_rival_level = g_room_list[sel].count;
        if (g_rival_level < 1) {
            g_rival_level = 1;
        }
        if (g_network_area) {
            if (g_rival_level > 99) {
                g_rival_level = 99;
            }
        }
        strcpy(D_009E9570, g_room_list[sel].str);
        memcpy(D_01DFBDD0[D_01DFBE70], g_room_list[sel].name, 0x20);
        D_01DFBE70++;
        task_set_next(room_challenge_send);
    } else if (g_network_page == g_network_pages) {
        if (D_01DFBEAB == 2) {
            g_network_page = 0;
            task_set_next(automatch_ask_page_2);
        } else {
            v = (g_network_area == 0) ? (g_own_level_free) : (g_own_level);
            memset(&m, 0, 0x37C);
            i = 0;
            i += D_01DFBEAA;
            i <<= 8;
            i += v;
            i <<= 8;
            i += D_01DFBEA9;
            i <<= 8;
            i += D_01DFBEA8;
            m.a0 = 1;
            m.z = 0;
            m.a8 = 0;
            D_01DE4308 = D_01DFBEA8;
            m.flags = i;
            strcpy(m.name, g_own_name);
            lobby_packet_send(g_lobby_socket, 0x1110, &m, 0x37C);
            lobby_reply_wait_then(challenge_send_and_wait);
        }
    } else {
        g_network_page++;
        task_set_next(automatch_ask_page);
    }
}

/* 0x34FCE0 */
void automatch_received_2(void) {
    s32 i;
    u32 at;
    u8 v;
    u8 t;
    u16 sel;
    Z_34EF00 *z = (Z_34EF00 *)(&g_lobby_packet);
    MSG_34EF00 m;
    network_lists_clear();
    sel = 0xFFFF;
    g_network_pages = z->a / 20;
    if ((D_01DFBE70 < 5) && z->n) {
        for (i = 0; i < z->n; i++) {
            glyphs_from_sjis(g_room_list[i].name, z->it[i].name);
            strcpy(g_room_list[i].str, z->it[i].name);
            at = z->it[i].at;
            g_room_list[i].st = z->it[i].k30;
            g_room_list[i].count = at >> 16;
            g_room_list[i].icon = at;
            g_room_list[i].id = z->it[i].id;
            g_room_list[i].flags = name_in_lists(&g_room_list[i]);
            t = at >> 8;
            if (t) {
                g_room_list[i].kind = t;
            }
            if (((D_01DFBEA9 == 1) || (D_01DFBEA8 == g_room_list[i].icon)) ||
                ((D_01DFBEA9 == 2) && (g_room_list[i].kind == 1))) {
                if ((g_room_list[i].st == 1) && (name_was_refused(D_01DFBE70, &g_room_list[i]) == 0)) {
                    if (D_01DFBEA9) {
                        if (!(friend_name_not_allowed(&g_room_list[i]) & 1)) {
                            sel = i;
                        }
                    } else {
                        sel = i;
                    }
                }
            }
        }
    }
    if (sel != 0xFFFF) {
        D_01DE4308 = g_room_list[sel].icon;
        if ((D_01DFBEA9 == 2) && (g_room_list[sel].kind == 1)) {
            D_01DE4308 = D_01DFBEA8;
        }
        g_room = g_room_list[sel].id;
        g_rival_level = g_room_list[sel].count;
        if (g_rival_level <= 0) {
            g_rival_level = 1;
        }
        if (g_rival_level > 99) {
            g_rival_level = 99;
        }
        strcpy(D_009E9570, g_room_list[sel].str);
        memcpy(D_01DFBDD0[D_01DFBE70], g_room_list[sel].name, 0x20);
        D_01DFBE70++;
        task_set_next(room_challenge_send);
    } else if (g_network_page == g_network_pages) {
        v = (g_network_area == 0) ? (g_own_level_free) : (g_own_level);
        memset(&m, 0, 0x37C);
        i = 0;
        i += D_01DFBEAA;
        i <<= 8;
        i += v;
        i <<= 8;
        i += D_01DFBEA9;
        i <<= 8;
        i += D_01DFBEA8;
        m.a0 = 1;
        m.z = 0;
        m.a8 = 0;
        D_01DE4308 = D_01DFBEA8;
        m.flags = i;
        strcpy(m.name, g_own_name);
        lobby_packet_send(g_lobby_socket, 0x1110, &m, 0x37C);
        lobby_reply_wait_then(challenge_send_and_wait);
    } else {
        g_network_page++;
        task_set_next(automatch_ask_page_2);
    }
}
