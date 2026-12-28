/* 0x335000-0x335FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
    u8 z;
    s8 p[3];
} R_330D40;
typedef struct {
    s8 id;
    s8 st;
    s16 x;
    s16 y;
    s8 q[2];
    u32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
} W_3356C0;
typedef struct {
    s8 a[16];
    W_3356C0 *w;
} K_3356C0;
typedef struct {
    u16 a;
    u16 b;
    u16 c;
    s8 n[6];
    s32 v;
} L_3356C0;
typedef struct {
    u16 a;
    u16 b;
    u16 c;
    s8 n[4];
    u16 v;
} S_3356C0;
typedef struct {
    s8 id;
    s8 st;
    s16 x;
    s16 y;
    s8 q[2];
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
} W_3303D0;
typedef struct {
    s8 a[16];
    W_3303D0 *w;
} K_3303D0;

extern L_3356C0 D_0092ED50[];
extern L_3356C0 D_0092EDF0[];
extern L_3356C0 g_score_table[];
extern R_330D40 D_003D2290[];
extern R_330D40 D_003D22E4;
extern R_330D40 D_003D22F0;
extern R_330D40 D_003D22FC;
extern S_3356C0 D_0092EC50[];
extern S_3356C0 g_wins_table[];
extern s32 g_menu_items_in;
extern s32 g_menu_frames;
extern s32 g_menu_cursor;
extern s32 main_menu_column;
extern s32 main_menu_row;
extern s8 D_00404648[];
extern s8 g_autosave;
extern u8 D_003D2630[];
extern u8 g_menu_flags;
extern u8 g_menu_step;
extern u8 g_menu_which;

extern K_3303D0 *task_start(void (*)(void), s8 *, s32, s32, s32);
extern s32 pads_pressed(s32, s32, s32);
extern s8 menu_cursor_up_down(s8, s32);
extern s8 menu_cursor_left_right(s8, s32);
extern void sound_play(s32, s32);
extern void task_set_with_next(void (*)(void), void (*)(void));
extern void card_save_start(void);
extern void card_load_start(void);
extern void menu_part_draw(R_330D40 *, s32, s32);
extern void menu_part_draw_depth(R_330D40 *, s32, s32, s32);
extern void menu_part_draw_stretched(R_330D40 *, s32, s32, u32, s32);
extern void menu_quad_add(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void menu_screen_begin(void);
extern void menu_item_slide_in(void (*)(void), s8, s8, s16, s32, s32);
extern void menu_item_slide_in_last(void (*)(void), s8, s8, s16, s32, s32);
extern void menu_item_move(void *);
extern void option_menu(void);
extern void ranking_row_task(K_3356C0 *);
extern void menu_three_letters_draw(s32, s32, s8 *);
extern void menu_score_draw(s32, s32, s32);
extern void ranking_character_draw(s32, s32, s32);
extern void save_load_menu(void);
extern void save_load_item_task(void);
extern void save_load_cursor_task(void);
extern void task_set(void (*)(void));

static int double_seen_3356C0(double x) {
    return x < 0;
}

/* 0x3356C0 */
void ranking_row_task(K_3356C0 *t) {
    s32 x;
    s32 y;
    s32 x2;
    s32 n;
    s32 i;
    R_330D40 *b;
    menu_item_move(t);
    x = t->w->x;
    b = D_003D2290;
    y = t->w->y;
    switch (t->w->id) {
    case 0:
        if (9 == g_menu_which) {
            menu_part_draw(b, x, y);
            menu_part_draw(&b[2], x + 0x88, y);
        } else {
            i = g_menu_which - 8;
            menu_part_draw(b + D_003D2630[i], x, y);
        }
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        n = (i = t->w->id - 1);
        if (!(n >= 5)) {
            menu_part_draw(b + 14, x, y);
            menu_part_draw_stretched(&b[14], x + 0x20, y, 0xE0, 0x40);
            menu_part_draw(b + 15, x + 0x100, y);
        } else {
            menu_part_draw(b + 13, x, y);
            menu_part_draw_stretched(&b[14], x + 0x20, y, 0xE0, 0x40);
            menu_part_draw(&b[14], x + 0x100, y);
        }
        x2 = x + 0x88;
        menu_part_draw(&b[n + 0x41], x2, y + 0x10);
        switch (g_menu_which) {
        case 8: {
            L_3356C0 *p = g_score_table + n;
            ranking_character_draw(x, y, p->a);
            ranking_character_draw(x + 0x28, y, p->b);
            ranking_character_draw(x + 0x50, y, p->c);
            menu_three_letters_draw(x + 0xD8, y + 0x10, p->n);
            menu_score_draw(x + 0x88, y + 0x20, p->v);
        } break;
        case 10: {
            L_3356C0 *p;
            p = n + D_0092EDF0;
            ranking_character_draw(x, y, p->a);
            ranking_character_draw(x + 0x28, y, p->b);
            ranking_character_draw(x + 0x50, y, p->c);
            menu_three_letters_draw(x + 0xD8, y + 0x10, p->n);
            menu_score_draw(x + 0x88, y + 0x20, p->v);
        } break;
        case 9: {
            S_3356C0 *p;
            p = g_wins_table + n;
            ranking_character_draw(x, y, p->a);
            ranking_character_draw(x + 0x28, y, p->b);
            ranking_character_draw(x + 0x50, y, p->c);
            menu_three_letters_draw(x + 0xD8, y + 0x10, p->n);
            menu_part_draw(b + 75, x2, y + 0x22);
            menu_score_draw(x + 0x88, y + 0x20, p->v);
        } break;
        case 11: {
            L_3356C0 *p = D_0092ED50 + n;
            ranking_character_draw(x + 0x50, y, p->a);
            menu_three_letters_draw(x + 0xD8, y + 0x10, p->n);
            menu_score_draw(x + 0x88, y + 0x20, p->v);
        } break;
        case 12: {
            S_3356C0 *p;
            p = &n[D_0092EC50];
            ranking_character_draw(x + 0x50, y, p->a);
            menu_three_letters_draw(x + 0xD8, y + 0x10, p->n);
            menu_part_draw(b + 75, x2, y + 0x22);
            menu_score_draw(x + 0x88, y + 0x20, p->v);
        } break;
        }
        break;
    case 11:
        menu_part_draw(&b[16], x, y);
        menu_part_draw_depth(&D_003D22E4, x, y, -0x57D7);
        menu_quad_add(x + 0x20, y - 16, -0x57D7, 0x40, 0x20, ((R_330D40 *)(s32)&D_003D22F0)->x,
                      ((R_330D40 *)(s32)&D_003D22F0)->y, ((R_330D40 *)(s32)&D_003D22F0)->w,
                      ((R_330D40 *)(s32)&D_003D22F0)->h, 0xFF, 0, 3);
        menu_part_draw_depth(&D_003D22FC, x + 0x60, y, -0x57D7);
        break;
    }
}

/* 0x335D70 */
void save_load_menu(void) {
    s16 e;
    switch (g_menu_step) {
    case 100:
        menu_screen_begin();
        g_menu_step = 1;
        break;
    case 0:
        menu_screen_begin();
        g_menu_cursor = 0;
        g_menu_step++;
        break;
    case 1:
        if ((g_menu_frames & 3) == 0 && g_menu_items_in < 6) {
            switch (g_menu_items_in) {
            case 0:
                menu_item_slide_in(save_load_item_task, 1, g_menu_items_in, 0x280, 0x40, 0x160);
                g_menu_items_in++;
                break;
            case 1:
            case 2:
            case 3:
                menu_item_slide_in(save_load_item_task, 0, g_menu_items_in, -0x200, (g_menu_items_in - 1) * 32 + 0xB0, 0x140);
                g_menu_items_in++;
                break;
            case 4:
                menu_item_slide_in_last(save_load_item_task, 0, g_menu_items_in, -0x200, 0x180, 0xC0);
                g_menu_items_in++;
                break;
            case 5:
                menu_item_slide_in(save_load_item_task, 1, 5, 0x280, 0x190, 0x1E0);
                g_menu_items_in++;
                break;
            }
        }
        if ((g_menu_flags & 1) && (g_menu_flags & 2)) {
            g_menu_step++;
            g_menu_flags = 0;
            task_start(save_load_cursor_task, D_00404648, 0, 0, 0);
        }
        g_menu_frames++;
        break;
    case 2:
        e = pads_pressed(2, 0, 0);
        g_menu_cursor = menu_cursor_up_down(g_menu_cursor, 4);
        if (g_menu_cursor == 2) {
            g_autosave = menu_cursor_left_right(g_autosave, 2);
        }
        if (e & 0x2000) {
            switch (g_menu_cursor) {
            case 0:
                sound_play(0x126, 0);
                g_menu_step = 4;
                break;
            case 1:
                sound_play(0x126, 0);
                g_menu_step = 5;
                break;
            case 3:
                sound_play(0x126, 0);
                g_menu_step = 3;
                break;
            }
        } else if (e & 1) {
            g_autosave = 0;
            sound_play(0x126, 0);
        } else if (e & 0x4000) {
            sound_play(0x13E, 0);
            g_menu_step = 3;
        }
        break;
    case 3:
        if ((g_menu_flags & 1) && (g_menu_flags & 2)) {
            task_set(option_menu);
            g_menu_which = 1;
            g_menu_step = 0;
            main_menu_row = 6;
            main_menu_column = 0;
        }
        break;
    case 4:
        if ((g_menu_flags & 1) && (g_menu_flags & 2)) {
            task_set_with_next(card_save_start, save_load_menu);
            g_menu_step = 100;
        }
        break;
    case 5:
        if ((g_menu_flags & 1) && (g_menu_flags & 2)) {
            task_set_with_next(card_load_start, save_load_menu);
            g_menu_step = 100;
        }
        break;
    }
}
