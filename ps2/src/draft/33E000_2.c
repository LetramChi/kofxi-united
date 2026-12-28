/* 0x33E000-0x33EFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[32];
} M_33E170;
typedef struct {
    s8 p[6];
    u8 on;
    s8 q[0x145];
    M_33E170 m[7];
    s8 r[0x1C];
} T_33E170;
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
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    s32 v1C;
} W_331CA0;
typedef struct {
    s8 a[16];
    W_331CA0 *w;
} K_331CA0;

extern R_330D40 D_003D37B0[];
extern R_330D40 D_003D37E0;
extern R_330D40 D_003D37EC;
extern R_330D40 D_003D37F8;
extern R_330D40 D_003D3804;
extern R_330D40 D_003D3810;
extern R_330D40 D_003D381C;
extern T_33E170 teams[];
extern s32 g_menu_items_in;
extern s32 g_menu_frames;
extern s32 g_menu_fade;
extern s32 g_menu_cursor;
extern s32 g_gallery_view;
extern s32 g_gallery_page;
extern s32 g_gallery_cursor;
extern s32 D_01DDEA6C;
extern s32 g_gallery_kind;
extern s32 main_menu_column;
extern s32 main_menu_row;
extern s8 D_00404F08[];
extern u8 D_003D3F08[];
extern u8 g_practice_teams;
extern u8 g_menu_flags;
extern u8 g_menu_step;
extern u8 g_menu_which;

extern K_331CA0 *task_start(void (*)(void), s8 *, s32, s32, s32);
extern void team_voices_reload(void);
extern void task_end(K_331CA0 *);
extern void menu_part_draw(R_330D40 *, s32, s32);
extern void menu_part_draw_alpha(R_330D40 *, s32, s32, s32);
extern void menu_part_draw_stretched(R_330D40 *, s32, s32, s32, s32);
extern void menu_quad_add(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void scene3d_moving_hide(void);
extern void member_files_free(M_33E170 *, u16);
extern void menu_screen_begin(void);
extern void menu_item_slide_in(void (*)(void), s8, s8, s16, s32, s32);
extern void random_team_for_side(u32);
extern void random_team_for_side_any(u32);
extern void practice_teams_change(s32);
extern void gallery_item_start(void (*fn)(void), s8, s8, s16, s16, s32, s32, s32, s32, s32);
extern void gallery_menu(void);
extern void gallery_menu_item_task(K_331CA0 *);
extern void gallery_picture_list(void);
extern void gallery_list_item_task(void);
extern void gallery_input_task(void);
extern void gallery_picture_view_task(void);
extern void gallery_state_clear(void);
extern void task_set(void (*)(void));

/* 0x33E170 */
void practice_teams_change(s32 a) {
    switch (g_practice_teams = g_practice_teams) {
        T_33E170 *t;
        u8 k;
    case 0:
        team_voices_reload();
        break;

    case 1:
        teams[0].on = 0;
        1 [(T_33E170 *)teams].on = 1;
        random_team_for_side(0);
        team_voices_reload();
        break;

    case 2:
        teams[1].on = 0;
        teams[0].on = 1;
        random_team_for_side(1);
        team_voices_reload();
        break;

    case 4:
        if (a != 0) {
            teams[k = ((u8)a) - 1].on = 1;
            teams[k ^ 1].on = 0;
            random_team_for_side((u8)(k ^ 1));
            team_voices_reload();
            break;
        }

    case 3:
        teams[0].on = 0;
        teams[1].on = 0;
        member_files_free(teams[0].m + 0, 0);
        member_files_free(teams[0].m + 1, 1);
        member_files_free(teams[0].m + 2, 2);
        t = teams + 1;
        member_files_free(&t->m[0], 3);
        member_files_free(&1 [t->m], 4);
        member_files_free(t->m + 2, 5);
        random_team_for_side_any(0);
        random_team_for_side_any(1);
        team_voices_reload();
        break;
    }
}

/* 0x33E790 */
void gallery_menu_item_task(K_331CA0 *t) {
    W_331CA0 *w;
    s32 x, y, n;
    R_330D40 *r;
    w = t->w;
    x = w->x;
    y = w->y;
    switch (w->st) {
    case 0:
        if (w->vC == 0) {
            x += w->v14;
            if (x >= w->v18) {
                x = w->v18;
                w->st++;
            }
        } else {
            x -= w->v14;
            if (x <= w->v18) {
                x = w->v18;
                w->st++;
                if (w->id == 3) {
                    g_menu_flags |= 2;
                }
            }
        }
        break;
    case 1:
        if (g_menu_step >= 3) {
            w->st++;
        }
        break;
    case 2:
        if (w->vC == 0) {
            x -= 0x30;
            if (x <= -0x120) {
                g_menu_flags |= 2;
                task_end(t);
                return;
            }
        } else {
            x += 0x30;
            if (x > 0x280) {
                g_menu_flags |= 2;
                task_end(t);
                return;
            }
        }
        break;
    }
    w->x = x;
    w->y = y;
    n = 0xC0;
    if (w->id == 3) {
        n = 0x40;
    }
    if (main_menu_row == w->id) {
        menu_part_draw(&D_003D3804, x, y);
        menu_part_draw_stretched(&D_003D3810, x + 0x20, y, n, 0x20);
        menu_part_draw(&D_003D381C, x + 0x20 + n, y);
        menu_part_draw(&D_003D37B0[w->id], x, y);
    } else {
        menu_part_draw_alpha(&D_003D37E0, x, y, 0xA0);
        r = (R_330D40 *)(s32)&D_003D37EC;
        menu_quad_add(x + 0x20, y - 16, -0x57CD, n, 0x20, r->x, r->y, r->w, r->h, 0xA0, 0, 1);
        menu_part_draw_alpha(&D_003D37F8, x + 0x20 + n, y, 0xA0);
        menu_part_draw(&D_003D37B0[w->id], x, y);
    }
}

/* 0x33EA40 */
void gallery_picture_list(void) {
    s32 n;
    switch (g_menu_step) {
    case 0:
        menu_screen_begin();
        g_menu_cursor = 0;
        main_menu_row = 0;
        main_menu_column = 0;
        g_menu_step++;
        break;
    case 1:
        if ((g_menu_frames & 3) == 0) {
            switch (g_menu_items_in) {
            case 0:
                menu_item_slide_in(gallery_list_item_task, 1, g_menu_items_in, 0x280, 0x50, 0x140);
                g_menu_items_in++;
                break;
            case 1:
            case 2:
                n = (g_menu_items_in - 1) * 3;
                gallery_item_start(gallery_list_item_task, 0, g_menu_items_in, -0x120, 0x80, 0, n, n + 1, n + 2, 0);
                gallery_item_start(gallery_list_item_task, 1, g_menu_items_in + 1, 0x260, 0x80, 0x140, n + 3, n + 4, n + 5, 0);
                g_menu_items_in += 2;
                break;
            case 3:
            case 4:
                n = (g_menu_items_in - 1) * 3;
                gallery_item_start(gallery_list_item_task, 0, g_menu_items_in, -0x120, 0xD8, 0x18, n, n + 1, n + 2, 0);
                gallery_item_start(gallery_list_item_task, 1, g_menu_items_in + 1, 0x260, 0xD8, 0x158, n + 3, n + 4, n + 5, 0);
                g_menu_items_in += 2;
                break;
            case 5:
            case 6:
                n = (g_menu_items_in - 1) * 3;
                gallery_item_start(gallery_list_item_task, 0, g_menu_items_in, -0x120, 0x130, 0, n, n + 1, n + 2, 0);
                gallery_item_start(gallery_list_item_task, 1, g_menu_items_in + 1, 0x260, 0x130, 0x140, n + 3, n + 4, n + 5, 1);
                g_menu_items_in += 2;
                break;
            case 7:
                menu_item_slide_in(gallery_list_item_task, 0, 7, -0x120, 0x190, 0x40);
                g_menu_items_in++;
                break;
            case 8:
                menu_item_slide_in(gallery_list_item_task, 1, 8, 0x280, 0x190, 0x1E0);
                g_menu_items_in++;
                break;
            }
        }
        if (g_menu_flags & 1 && g_menu_flags & 2 && g_menu_items_in >= 9) {
            task_start(gallery_input_task, D_00404F08, 0, 0, 0);
            g_menu_flags = 0;
            g_menu_step++;
        }
        g_menu_frames++;
        break;
    case 2:
        if (g_menu_frames < 0x55) {
            g_menu_frames++;
            if (g_menu_frames == 0x55) {
                scene3d_moving_hide();
            }
        }
        break;
    case 3:
        if (g_menu_flags & 2) {
            g_gallery_page += D_01DDEA6C;
            if (g_gallery_page < 0) {
                g_gallery_page = D_003D3F08[g_gallery_kind] - 1;
            } else if (g_gallery_page >= D_003D3F08[g_gallery_kind]) {
                g_gallery_page = 0;
            }
            g_gallery_cursor = 0;
            g_menu_flags = 0;
            g_menu_frames = 0;
            g_menu_items_in = 0;
            g_menu_step = 4;
        }
        break;
    case 4:
        if ((g_menu_frames++ & 3) == 0) {
            switch (g_menu_items_in) {
            case 1:
            case 2:
                n = (g_menu_items_in - 1) * 3;
                gallery_item_start(gallery_list_item_task, 0, g_menu_items_in, -0x120, 0x80, 0, n, n + 1, n + 2, 0);
                gallery_item_start(gallery_list_item_task, 1, g_menu_items_in + 1, 0x260, 0x80, 0x140, n + 3, n + 4, n + 5, 0);
                g_menu_items_in += 2;
                break;
            case 3:
            case 4:
                n = (g_menu_items_in - 1) * 3;
                gallery_item_start(gallery_list_item_task, 0, g_menu_items_in, -0x120, 0xD8, 0x18, n, n + 1, n + 2, 0);
                gallery_item_start(gallery_list_item_task, 1, g_menu_items_in + 1, 0x260, 0xD8, 0x158, n + 3, n + 4, n + 5, 0);
                g_menu_items_in += 2;
                break;
            case 5:
            case 6:
                n = (g_menu_items_in - 1) * 3;
                gallery_item_start(gallery_list_item_task, 0, g_menu_items_in, -0x120, 0x130, 0, n, n + 1, n + 2, 0);
                gallery_item_start(gallery_list_item_task, 1, g_menu_items_in + 1, 0x260, 0x130, 0x140, n + 3, n + 4, n + 5, 1);
                g_menu_items_in += 2;
                break;
            case 0:
            case 7:
            case 8:
                g_menu_items_in++;
                break;
            }
        }
        if (g_menu_flags & 2) {
            task_start(gallery_input_task, D_00404F08, 0, 0, 0);
            g_menu_flags = 0;
            g_menu_step = 2;
        }
        break;
    case 9:
        if (g_menu_flags & 1 && g_menu_flags & 2 && g_menu_flags & 4) {
            g_gallery_view = 2;
            task_set(gallery_picture_view_task);
            g_menu_step = 0;
            menu_quad_add(0, -0x10, -1, 0x280, 0x1E0, 0, 0, 16, 16, (u8)g_menu_fade, 0, 0);
            g_menu_which = 18;
        }
        break;
    case 10:
        if (g_menu_flags & 1 && g_menu_flags & 2) {
            task_set(gallery_menu);
            g_menu_which = 14;
            g_menu_step = 0;
            main_menu_row = 1;
            if (g_gallery_kind == 0) {
                main_menu_row = 0;
            }
            gallery_state_clear();
        }
        break;
    }
}
