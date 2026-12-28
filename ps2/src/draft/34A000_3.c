/* 0x34A000-0x34AFFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 p[0x20];
    u8 on;
    u8 q;
} E_34A590;
typedef struct {
    u8 on;
    u8 f;
    u16 name[16];
} R_34A2A0;
typedef struct {
    s8 name[0x94];
} IT_34AA00;
typedef struct {
    s32 n;
    s8 p[0x28];
    IT_34AA00 it[5];
    s8 q[0x20];
} H_34AA00;
typedef struct {
    s32 k;
    s32 n;
    s8 p[0xDC];
    H_34AA00 h[4];
} LS_34AA00;

extern E_34A590 g_refused_list[];
extern E_34A590 g_friends_list[];
extern LS_34AA00 g_lobby_packet;
extern R_34A2A0 *g_search_results;
extern s32 g_network_area;
extern u16 g_task_count;
extern u32 g_task_shared;
extern u8 D_01DFBEA9;
extern u8 D_01DFBEAA;
extern u8 D_01DFBEAB;

extern s32 glyphs_differ(void *, E_34A590 *);
extern s32 player_search_name_new(u64);
extern u8 name_in_lists(u16 *);
extern u8 friend_name_not_allowed(void *);
extern void glyphs_from_sjis(u16 *, s8 *);
extern void player_search_ask(void);
extern void player_search_received(void);
extern void player_search_pick(void);
extern void task_set_next(void (*)(void));

/* 0x34A590 */
u8 friend_name_not_allowed(void *a) {
    u8 r = 0;
    s32 i;
    if (D_01DFBEA9 == 0) {
        return 0;
    }
    if (g_network_area == 0) {
        return 0;
    }
    for (i = 0; i < 20; i++) {
        if (glyphs_differ(a, &g_friends_list[i]) == 0) {
            switch (D_01DFBEAA) {
            case 1:
                r |= 1;
                break;
            case 2:
                if (g_friends_list[i].on) {
                    r |= 1;
                }
                break;
            }
        }
    }
    for (i = 0; i < 20; i++) {
        if (glyphs_differ(a, &g_refused_list[i]) == 0) {
            switch (D_01DFBEAB) {
            case 1:
                r |= 2;
                break;
            case 2:
            case 3:
                if (g_refused_list[i].on) {
                    r |= 2;
                }
                break;
            }
        }
    }
    return r;
}

/* 0x34AA00 */
void player_search_received(void) {
    LS_34AA00 *p = (LS_34AA00 *)(&g_lobby_packet);
    s32 i;
    s32 j;
    for (i = 0; i < p->n; i++) {
        for (j = 0; j < p->h[i].n; j++) {
            glyphs_from_sjis((*(g_search_results + g_task_shared)).name, p->h[i].it[j].name);
            if (player_search_name_new(g_task_shared) && ((*(g_search_results + g_task_shared)).name[0] != 0xFFFF)) {
                (*(g_task_shared + g_search_results)).on = 1;
                (*(g_search_results + g_task_shared)).f = name_in_lists((*(g_task_shared + g_search_results)).name);
                ++g_task_shared;
            }
        }
    }
    if (g_task_count < 4) {
        ++g_task_count;
        task_set_next(player_search_ask);
    } else {
        task_set_next(player_search_pick);
    }
}
