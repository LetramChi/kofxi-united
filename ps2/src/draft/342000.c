/* 0x342000-0x342FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 p[2];
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} W_342680;
typedef struct {
    s8 p[16];
    W_342680 *w;
} K_342680;
typedef struct {
    u8 up;
    u8 down;
    u8 right;
    u8 left;
} W_342A40;

extern s32 g_menu_fade;
extern s32 g_gallery_view;
extern s32 g_gallery_page;
extern s32 g_gallery_cursor;
extern s32 g_gallery_kind;
extern s32 D_01DE4350;
extern s32 D_01DE4358;
extern s32 D_01DE4360;
extern s32 g_network_cursor;
extern s32 g_network_area;
extern s8 D_003D3F10[];
extern s8 D_00404F08[];
extern s8 D_009BDC9D[];
extern s8 D_009BECB8[];
extern s8 save_gallery[];
extern u16 g_unlocks_new;
extern u16 scene;
extern u8 g_story_step;
extern u8 g_round_won_by;
extern u8 g_credits_hidden;
extern u8 D_009BDB54;
extern u8 D_009BDB56;
extern u8 D_009BDD9C;
extern u8 g_network_side;
extern u8 g_own_level;
extern u8 g_rival_level;
extern u8 g_menu_step;
extern u8 g_menu_which;
extern u8 D_01DE4308;
extern u8 game_mode;
extern u8 sides_in_play;

extern K_342680 *task_start(void (*)(void), s8 *, s32, s32, s32);
extern s32 glyphs_length(u16 *);
extern s32 glyphs_differ(u16 *, u16 *);
extern s32 network_menu_wheel_angle(void);
extern s32 network_match_kind(void);
extern s32 network_match_free(void);
extern s32 network_match_ranked(void);
extern s32 network_level_difference(s32);
extern s32 network_level_handicap(s32);
extern s32 rand(void);
extern u8 menu_cursor_by_links(W_342A40 *, u8, u16);
extern u8 menu_cursor_up_down_wrap(u8, u8, u16);
extern u8 menu_cursor_left_right_wrap(u8, u8, u16);
extern u8 menu_cursor_left_right_stop(u8, u8, u16);
extern u8 menu_number_left_right(u8, u8, u16);
extern u8 network_rule_setting(void);
extern void sound_play(s32, s32);
extern void tasks_clear(void);
extern void task_setup_current(void (*)(void), s32, s32, s32, s32);
extern void boss_after_start(void);
extern void boss_before_start(void);
extern void ending_start(void);
extern void heap_reset(void);
extern void menu_page_load(s32, s32);
extern void menu_pages_forget(void);
extern void middle_boss_start(void);
extern void middle_start(void);
extern void files_forget_all(void);
extern void menu_screen_begin(void);
extern void menu_background_task(void);
extern void gallery_demo_list(void);
extern void gallery_demo_play(void);
extern void gallery_demo_back(void);
extern void gallery_unlock_by_win(void);
extern void gallery_demo_number(s32, s32);
extern void network_menu_wheel_reset(void);
extern void task_set(void (*)(void));

#ifdef KOFXI_PORT
extern void port_menu_music(int);     /* port/src/mainmenu.c */
#endif

/* 0x3424C0 */
void gallery_demo_play(void) {
    s32 n = g_gallery_cursor + g_gallery_page * 9;
#ifdef KOFXI_PORT
    port_menu_music(-1);
#endif
    D_009BDB54 = (s32)(21.0 * rand() / 2147483648.0);
    D_009BDD9C = (s32)(21.0 * rand() / 2147483648.0);
    sides_in_play = 3;
    switch (n) {
    case 0:
        g_story_step = 10;
        task_set(middle_start);
        break;
    case 1:
        g_story_step = 11;
        task_set(middle_boss_start);
        break;
    case 2:
        g_story_step = 12;
        task_set(boss_before_start);
        break;
    case 3:
        task_set(boss_after_start);
        g_story_step = 13;
        break;
    default:
        n -= 4;
        if (n == 11) {
            n = 13;
        }
        D_009BDB54 = n;
        D_009BDD9C = n;
        g_story_step = 14;
        scene = 1;
        task_set(ending_start);
        break;
    }
    D_009BDB56 = 1;
    menu_pages_forget();
}

/* 0x342680 */
void gallery_demo_back(void) {
    W_342680 *w;
#ifdef KOFXI_PORT
    port_menu_music(1);
#endif
    heap_reset();
    files_forget_all();
    menu_page_load(0, 6);
    menu_page_load(2, 12);
    task_setup_current(gallery_demo_list, 0, 0, 0, 0);
    tasks_clear();
    g_menu_fade = 0xFF;
    g_gallery_view = 1;
    g_menu_which = 17;
    w = task_start(menu_background_task, D_00404F08, 0, 0x34, 0)->w;
    w->a = g_gallery_kind;
    w->c = 90;
    w->b = 1;
    w->c = 0;
    w->d = 0;
    g_menu_step = 0;
    menu_screen_begin();
    g_credits_hidden |= 2;
}

/* 0x342770 */
void gallery_unlock_by_win(void) {
    s8 temp_a1;
    u8 *temp_a1_2;

    if (game_mode == 6) {
        temp_a1 = *(u8 *)(D_009BDC9D + ((g_round_won_by ^ 1) * 0x248));
        if (temp_a1 < 0x28) {
            temp_a1_2 = (unsigned char *)(save_gallery + temp_a1);
            if (*temp_a1_2 != 0xFF) {
                *temp_a1_2 = 0xFF;
                g_unlocks_new |= 0x4000;
            }
        }
    }
}

/* 0x342800 */
void gallery_demo_number(s32 arg0, s32 arg1) {
    s32 var_t1;
    s32 var_t0;
    s8 *var_a3;
    u8 *temp_a1;
    u8 temp_v1;

    var_t0 = -1;
    var_t1 = 0;
    var_a3 = D_003D3F10;
loop_1:
    if (arg0 == FIELD(var_a3, u8, 0)) {
        temp_v1 = FIELD(var_a3, u8, 1);
        if (temp_v1 == 0xFF) {
            var_t0 = var_t1;
        } else if (arg1 == temp_v1) {
            var_t0 = var_t1;
        } else {
            goto block_6;
        }
    } else {
    block_6:
        var_t1 += 1;
        var_a3 += 2;
        if (var_t1 >= 0x22) {

        } else {
            goto loop_1;
        }
    }
    if (var_t0 >= 0) {
        temp_a1 = D_009BECB8 + var_t0;
        if (*temp_a1 != 0xFF) {
            *temp_a1 = 0xFF;
            g_unlocks_new |= 0x8000;
        }
    }
}

/* 0x3429B0 */
s32 glyphs_differ(u16 *a, u16 *b) {
    if (glyphs_length(a) != glyphs_length(b)) {
        return 1;
    }
    while (*a != 0xFFFF) {
        if (*a++ != *b++) {
            return 1;
        }
    }
    return 0;
}

/* 0x342A40 */
u8 menu_cursor_by_links(W_342A40 *w, u8 i, u16 k) {
    u8 old = i;
    if (k & 0x10) {
        i = w[i].up;
    } else if (k & 0x40) {
        i = w[i].down;
    }
    if (k & 0x20) {
        i = w[i].right;
    } else if (k & 0x80) {
        i = w[i].left;
    }
    if (i != old) {
        sound_play(0x125, 0);
    }
    return i;
}

/* 0x342AF0 */
u8 menu_cursor_up_down_wrap(u8 n, u8 i, u16 k) {
    u8 old = i;
    if (k & 0x10) {
        i = i == 0 ? n - 1 : i - 1;
    } else if (k & 0x40) {
        i = i == n - 1 ? 0 : i + 1;
    }
    if (i != old) {
        sound_play(0x125, 0);
    }
    return i;
}

/* 0x342B80 */
u8 menu_cursor_left_right_wrap(u8 n, u8 i, u16 k) {
    u8 old = i;
    if (k & 0x80) {
        i = i == 0 ? n - 1 : i - 1;
    } else if (k & 0x20) {
        i = i == n - 1 ? 0 : i + 1;
    }
    if (i != old) {
        sound_play(0x125, 0);
    }
    return i;
}

/* 0x342C10 */
u8 menu_cursor_left_right_stop(u8 n, u8 i, u16 k) {
    u8 old = i;
    if (k & 0x80) {
        i = i == 0 ? 0 : i - 1;
    } else if (k & 0x20) {
        i = i == n - 1 ? n - 1 : i + 1;
    }
    if (i != old) {
        sound_play(0x125, 0);
    }
    return i;
}

/* 0x342CA0 */
u8 menu_number_left_right(u8 n, u8 i, u16 k) {
    if (k & 0x80) {
        i = i == 0 ? 0 : i - 1;
    } else if (k & 0x20) {
        i = i == n - 1 ? n - 1 : i + 1;
    }
    return i;
}

/* 0x342D00 */
void network_menu_wheel_reset(void) {
    D_01DE4360 = 0;
    D_01DE4358 = 0x10E;
    D_01DE4350 = g_network_cursor;
}

/* 0x342D30 */
s32 network_menu_wheel_angle(void) {
    s32 to;
    if (D_01DE4360 < 0x1F) {
        to = D_01DE4360 * 6 + 0x10E;
    } else {
        to = 0x1C2 - (D_01DE4360 - 0x1E) * 6;
    }
    if (D_01DE4350 != g_network_cursor) {
        if (to < D_01DE4358 + 6 && to > D_01DE4358 - 6) {
            D_01DE4360 = D_01DE4360 == 0x3B ? 0 : D_01DE4360 + 1;
            if (D_01DE4360 < 0x1F) {
                to = D_01DE4360 * 6 + 0x10E;
            } else {
                to = 0x1C2 - (D_01DE4360 - 0x1E) * 6;
            }
        }
        D_01DE4350 = g_network_cursor;
    }
    if (to > D_01DE4358) {
        D_01DE4358++;
    } else if (to < D_01DE4358) {
        D_01DE4358--;
    }
    return D_01DE4358;
}

/* 0x342E50 */
s32 network_match_kind(void) {
    return g_network_area;
}

/* 0x342E60 */
u8 network_rule_setting(void) {
    if (g_network_area == 0) {
        return 1U;
    }
    return D_01DE4308;
}

/* 0x342E90 */
s32 network_match_free(void) {
    return g_network_area == 0;
}

/* 0x342EB0 */
s32 network_match_ranked(void) {
    if (g_network_area == 0) {
        return 0;
    }
    return g_network_area != 5;
}

/* 0x342EE0 */
s32 network_level_difference(s32 a) {
    s32 v;
    if (g_network_area != 4) {
        return 0;
    }
    v = (g_own_level - g_rival_level) / 5;
    if (v > 9) {
        v = 9;
    } else if (v < -9) {
        v = -9;
    }
    return a == g_network_side ? v : -v;
}

/* 0x342F70 */
s32 network_level_handicap(s32 a) {
    if (g_network_area != 4) {
        return 3;
    }
    switch (network_level_difference(a)) {
    case 7:
    case 8:
        return 2;
    case 9:
        return 1;
    case -8:
    case -9:
        return 4;
    }
    return 3;
}
