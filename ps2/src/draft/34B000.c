/* 0x34B000-0x34BFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[0x20];
    s8 n[0x20];
    s32 id;
    s32 v;
    s8 q[8];
    s32 me;
    s32 sum;
    s8 t1[0x20];
    s8 t2[0x20];
    s8 t3[0x60];
    s8 t4[0x20];
} Z_34BC30;
typedef struct {
    s32 id;
    s8 a[0x20];
    s8 n[0x20];
    s8 r[1];
} Y_34BC30;

extern Z_34BC30 *g_world_ranking;
extern s32 D_01DE42C0;
extern s32 g_network_cursor;
extern s32 g_network_area;
extern s8 *g_own_ranking;
extern s8 D_003D7720[];
extern s8 D_003D7950[];
extern s8 D_003D7B50[];
extern s8 D_003D7C30[];
extern s8 D_003D7C90[];
extern s8 D_003D7D90[];
extern s8 D_003D7E50[];
extern s8 D_003D83D0[];
extern s8 D_003D84F0[];
extern s8 D_003D86D0[];
extern s8 D_003D86E0[];
extern s8 D_003D86F0[];
extern s8 g_own_name[];

extern s32 sound_play(s32, s32);
extern s32 menu_layer_lists_reset();
extern s32 menu_text_transition_set(s32, s32);
extern s32 glyphs_large_draw(s32, s32, s8 *);
extern s32 glyphs_large_draw_right(s32, s32, s32, s8 *);
extern s32 layout_item_draw(s8 *, s8 *);
extern s32 layout_draw(s8 *, s8 *);
extern s32 layout_digits_draw(s32, s32, s8 *, s8 *);
extern s32 menu_choices_draw(s32, s8 *, s8 *);
extern s32 text_number_next(s8 **);
extern s32 strcmp(s8 *, s8 *);
extern u16 pads_pressed(u8, s32, s32);
extern void *memcpy(void *, void *, u32);
extern void task_set_with_next(s32, s32);
extern void network_draw_task_set(s32, s32);
extern void glyphs_from_sjis(s8 *, s8 *);
extern void glyphs_from_number(s8 *, s32);
extern void network_logout_and_login();
extern void lobby_disconnect_poll();
extern void lobby_areas_received();
extern void player_search_draw();
extern void player_search_pick();
extern void player_search_error_button(void);
extern void lobby_leave_answer(void);
extern void lobby_area_menu_draw(void);
extern void world_ranking_menu_draw(void);
extern void own_ranking_draw(void);
extern void text_field_next(s8 *, s8 **);
extern void world_ranking_points_read(s32, Y_34BC30 *);
extern void task_set_next(s8 *);

/* 0x34B030 */
void player_search_error_button(void) {
    if (pads_pressed(3U, 0, 0) & 0xFFFF & 0x2000) {
        sound_play(0x126, 0);
        network_draw_task_set((s32)player_search_draw, 1);
        task_set_next((s8 *)player_search_pick);
    }
}

/* 0x34B170 */
void lobby_leave_answer(void) {
    s32 temp_s0;

    temp_s0 = pads_pressed(3U, 0, 0) & 0xFFFF;
    if (temp_s0 & 0xA0) {
        sound_play(0x125, 0);
        g_network_cursor = !g_network_cursor;
    }
    if (temp_s0 & 0x2000) {
        if (g_network_cursor == 0) {
            sound_play(0x126, 0);
            task_set_with_next((s32)lobby_disconnect_poll, (s32)network_logout_and_login);
        } else {
            sound_play(0x13E, 0);
            task_set_next((s8 *)lobby_areas_received);
        }
    }
}

/* 0x34B230 */
void lobby_area_menu_draw(void) {
    s32 temp_a0;
    s32 var_s2;
    s32 *var_s1;
    s8 *var_s0;

    menu_layer_lists_reset();
    menu_choices_draw(g_network_area + 4, D_003D7720, D_003D7B50);
    layout_draw(D_003D7720, D_003D7950);
    var_s2 = 0;
    var_s1 = &D_01DE42C0;
    var_s0 = D_003D7C30;
    do {
        temp_a0 = *var_s1;
        if (temp_a0 >= 0) {
            layout_digits_draw(temp_a0, 4, D_003D7720, var_s0);
        } else {
            layout_digits_draw(0, 4, D_003D7720, var_s0);
        }
        var_s2 += 1;
        var_s1 += 1;
        var_s0 += 0x10;
    } while (var_s2 < 6);
}

/* 0x34B350 */
void world_ranking_menu_draw(void) {
    menu_layer_lists_reset();
    menu_choices_draw(g_network_cursor, D_003D7C90, D_003D7E50);
    layout_draw(D_003D7C90, D_003D7D90);
}

/* 0x34B870 */
void own_ranking_draw(void) {
    menu_layer_lists_reset();
    layout_draw(D_003D83D0, D_003D84F0);
    if (FIELD(g_own_ranking, s32, 0x58) != 0) {
        menu_text_transition_set(3, 0);
        glyphs_large_draw(0xE0, 0x50, g_own_ranking + 0x70);
        menu_text_transition_set(4, 0);
        glyphs_large_draw(0xE0, 0x77, g_own_ranking + 0x90);
        menu_text_transition_set(3, 0);
        glyphs_large_draw(0xE0, 0x9E, g_own_ranking + 0xB0);
        menu_text_transition_set(4, 0);
        glyphs_large_draw(0xE0, 0xC5, g_own_ranking + 0xD0);
        menu_text_transition_set(3, 0);
        glyphs_large_draw(0xE0, 0xEC, g_own_ranking + 0xF0);
        menu_text_transition_set(4, 0);
        glyphs_large_draw(0xE0, 0x113, g_own_ranking + 0x110);
        menu_text_transition_set(4, 0);
        glyphs_large_draw_right(5, 0xE0, 0x161, g_own_ranking + 0x150);
        layout_item_draw(D_003D83D0, D_003D86E0);
        glyphs_large_draw(0x1A0, 0x161, g_own_ranking + 0x170);
    }
    if (FIELD(g_own_ranking, s32, 0x68) != 0) {
        glyphs_large_draw_right(5, 0xE0, 0x13A, g_own_ranking + 0x190);
        layout_item_draw(D_003D83D0, D_003D86D0);
        glyphs_large_draw(0x1A0, 0x13A, g_own_ranking + 0x1B0);
    }
    if (FIELD(g_own_ranking, s32, 0x60) != 0) {
        menu_text_transition_set(3, 0);
        glyphs_large_draw_right(5, 0xE0, 0x188, g_own_ranking + 0x1D0);
        layout_item_draw(D_003D83D0, D_003D86F0);
        glyphs_large_draw(0x1A0, 0x188, g_own_ranking + 0x1F0);
    }
}

/* 0x34BAA0 */
s32 text_number_next(s8 **pp) {
    s32 c = 0;
    s8 *p = *pp;
    if (!p) {
        return 0;
    } else {
        s8 k5352;
        if (!(*p)) {
            k5352 = 0;
            return 0;
        }
        while (((*p) < 0x30) || ((*p) > 57)) {
            p += 1;
            if ((*p) == 0) {
                return 0;
            }
        }

        {
            s8 k6675;
            for (; ((*p) >= 48) && ((*p) <= 57); p += 1) {
                c = (s32)(((u8 *)(c * 10)) + ((*p) - 0x30));
                k6675 = 10;
            }
        }
        *pp = p;
        return c;
    }
}

/* 0x34BB50 */
void text_field_next(s8 *d, s8 **pp) {
    s8 *p = *pp;
    s32 t;
    s8 c;
    if (p == 0) {
        *d = 0;
        return;
    }
    t = *p;
    if (t == 0) {
        *d = 0;
        return;
    }
    c = t;
    while (c == 0x20) {
        p++;
        t = *p;
        if (t == 0) {
            *d = 0;
            return;
        }
        c = t;
    }
    while (c != 0x3A) {
        p++;
        t = *p;
        if (t == 0) {
            *d = 0;
            return;
        }
        c = t;
    }
    p++;
    {
        s32 e;
        while ((t = *p, e = !t, e == 0) && (c = t, c != 0x20)) {
            *d = t;
            p++;
            d++;
        }
    }
    *d = 0;
    *pp = p;
}

/* 0x34BC30 */
void world_ranking_points_read(s32 k, Y_34BC30 *y) {
    s8 *p;
    memcpy(g_world_ranking[k].a, y->a, 0x20);
    memcpy(g_world_ranking[k].n, y->n, 0x20);
    if (strcmp(g_world_ranking[k].n, g_own_name) == 0) {
        g_world_ranking[k].me = 1;
    } else {
        g_world_ranking[k].me = 0;
    }
    g_world_ranking[k].id = y->id;
    p = y->r;
    text_number_next(&p);
    g_world_ranking[k].v = text_number_next(&p);
    g_world_ranking[k].sum = text_number_next(&p);
    g_world_ranking[k].sum += text_number_next(&p);
    g_world_ranking[k].sum += text_number_next(&p);
    glyphs_from_sjis(g_world_ranking[k].t1, g_world_ranking[k].n);
    glyphs_from_number(g_world_ranking[k].t2, g_world_ranking[k].id);
    glyphs_from_number(g_world_ranking[k].t3, g_world_ranking[k].v);
    glyphs_from_number(g_world_ranking[k].t4, g_world_ranking[k].sum);
}
