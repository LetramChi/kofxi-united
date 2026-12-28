/* 0x330000-0x330FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a;
    s8 b;
    s16 x;
    s16 y;
    s8 p[6];
    s32 c;
    s32 q;
    s32 v;
    s32 to;
    s32 d;
    s8 r[12];
    s32 last;
} W_32FF70;
typedef struct {
    s8 p[16];
    W_32FF70 *w;
} K_32FF70;
typedef struct {
    s8 a;
    s8 st;
    s16 x;
    u8 p[8];
    u32 way;
    s8 q[4];
    s16 v;
    s8 r[2];
    s32 to;
    u8 s[16];
    u32 last;
} W_3300B0;
typedef struct {
    s8 a;
    s8 st;
    s16 x;
    s8 p[8];
    s32 way;
} W_330180;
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
} W_3303D0;
typedef struct {
    s8 a[16];
    W_3303D0 *w;
} K_3303D0;

extern R_330D40 D_003D18F0[];
extern R_330D40 D_003D1968;
extern R_330D40 D_003D1980;
extern R_330D40 D_003D198C;
extern R_330D40 D_003D1998;
extern R_330D40 D_003D19A4;
extern R_330D40 D_003D19B0;
extern R_330D40 D_003D19BC;
extern R_330D40 D_003D19EC;
extern R_330D40 D_003D19F8;
extern R_330D40 D_003D1A04;
extern s32 main_menu_column;
extern s32 main_menu_row;
extern s8 D_00404648[];
extern u8 D_003D1A38[];
extern u8 D_003D1A48[];
extern u8 D_003D1A50[][6];
extern u8 g_command_play_mode;
extern u8 g_paused;
extern u8 g_menu_flags;
extern u8 game_mode;

extern K_32FF70 *task_start(void (*)(void), s8 *, s32, s32, s32);
extern s32 task_end();
extern s32 pad_missing(void);
extern s32 pause_shade_draw();
extern s32 pause_shade_draw_2();
extern s32 menu_item_leave_step(W_330180 *);
extern void menu_part_draw(R_330D40 *, s32, s32);
extern void menu_part_draw_alpha(R_330D40 *, s32, s32, s32);
extern void menu_quad_add(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void menu_item_slide_in_last(void (*f)(void), s8, s8, s16, s16, s32);
extern void menu_item_slide_step(W_3300B0 *);
extern void menu_item_move(void *);
extern void pause_shade_task(void);
extern void main_menu_item_task(K_3303D0 *);

/* 0x330010 */
void menu_item_slide_in_last(void (*f)(void), s8 a, s8 b, s16 x, s16 y, s32 to) {
    W_32FF70 *w = task_start(f, D_00404648, 0, 0x34, 0)->w;
    w->c = a;
    w->a = b;
    w->x = x;
    w->y = y;
    w->b = 0;
    w->v = 0x30;
    w->to = to;
    w->last = 1;
}

/* 0x3300B0 */
void menu_item_slide_step(W_3300B0 *w) {
    if (w->way == 0) {
        w->x += (s16)w->v;
        if (w->x >= w->to) {
            w->x = w->to;
            w->st += 1;
            if (w->last) {
                g_menu_flags |= 2;
            }
        }
    } else {
        w->x -= w->v;
        if (w->x <= w->to) {
            w->x = w->to;
            w->st += 1;
            if (w->last) {
                g_menu_flags |= 2;
            }
        }
    }
}

/* 0x330180 */
s32 menu_item_leave_step(W_330180 *w) {
    if (w->way == 0) {
        w->x -= 0x30;
        if (w->x < -0x11F) {
            w->x = -0x120;
            g_menu_flags |= 2;
            return 1;
        }
    } else {
        w->x += 0x30;
        if (w->x > 0x280) {
            g_menu_flags |= 2;
            w->x = 0x280;
            return 1;
        }
    }
    return 0;
}

/* 0x330350 */
void pause_shade_task(void) {
    if (g_paused == 0) {
        task_end();
    }
    if (game_mode == 8) {
        if (g_command_play_mode == 9) {
            pause_shade_draw_2();
            return;
        }
        pause_shade_draw();
        return;
    }
    pause_shade_draw_2();
}

#ifdef KOFXI_PORT
extern int port_arcade_here, port_exit_here, port_replays_here;
extern int port_exit_asks(void);
extern void port_exit_draw(void);
extern void port_menu_name(int, int, int);
/* the names of the three the port changes; the others, the game's */
#define NAME(id, x, y) ((id) == 6 || (id) > 8 ? port_menu_name(id, x, y) : menu_part_draw(&D_003D18F0[D_003D1A38[id]], x, y))
#define CHOSEN(id) (port_arcade_here ? (id) == 9 : port_exit_here ? (id) == 10 : port_replays_here ? (id) == 11 : (id) == D_003D1A50[main_menu_column][main_menu_row])
#define ROW_CHOSEN !port_arcade_here &&
#else
#define NAME(id, x, y) menu_part_draw(&D_003D18F0[D_003D1A38[id]], x, y)
#define CHOSEN(id) ((id) == D_003D1A50[main_menu_column][main_menu_row])
#define ROW_CHOSEN
#endif

/* 0x330D40 */
void main_menu_item_task(K_3303D0 *t) {
    u32 x2;
    W_3303D0 *w;
    R_330D40 *r;
    s32 y2;
    s32 n = (pad_missing()) ? ((u8)11) : ((u8)9);
    s32 x3;
    R_330D40 *rn;
    s32 y;
    s32 x;
    menu_item_move(t);
    w = t->w;
#ifdef KOFXI_PORT
    if (port_exit_asks()) {     /* EXIT GAME's question, in the place of the list */
        if (w->id == 9) {
            port_exit_draw();
        }
        return;
    }
#endif
    x = w->x;
    y = w->y;
    if (w->id < 3) {
        menu_part_draw_alpha(&D_003D1980, x, y, 0xA0);
        y2 = y - 16;
        x2 = x + 0x20;
        r = (R_330D40 *)(&D_003D198C);
        menu_quad_add(x2, y2, -0x57CD, 0xD0, 0x20, r->x, r->y, r->w, r->h, 0xA0, 0, 1);
        menu_part_draw_alpha(&D_003D1998, x + 0xF0, y, 0xA0);
        menu_part_draw(&D_003D18F0[D_003D1A38[w->id]], x, y);
        x3 = x + 0x100;
        rn = &D_003D18F0[n];
        menu_part_draw(rn, x3, y);
        if (ROW_CHOSEN (main_menu_row < 3) && (main_menu_row == w->id)) {
            if (main_menu_column == 0) {
                menu_part_draw(&D_003D19EC, x, y);
                r = (R_330D40 *)(&D_003D19F8);
                menu_quad_add(x2, y2, -0x57CD, 0xC0, 0x20, r->x, r->y, r->w, r->h, 0xFF, 0, 1);
                menu_part_draw(&D_003D1A04, x + 0xE0, y);
                menu_part_draw(&D_003D18F0[D_003D1A38[w->id]], x, y);
                menu_part_draw(rn, x3, y);
            } else {
                menu_part_draw(&D_003D18F0[D_003D1A48[w->id]], x, y);
                menu_part_draw(&D_003D1968, x3, y);
            }
        }
    } else if (CHOSEN(w->id)) {
        menu_part_draw(&D_003D19EC, x, y);
        r = (R_330D40 *)(&D_003D19F8);
        menu_quad_add(x + 0x20, y - 16, -0x57CD, 0xC0, 0x20, r->x, r->y, r->w, r->h, 0xFF, 0, 1);
        menu_part_draw(&D_003D1A04, x + 0xE0, y);
        NAME(w->id, x, y);
    } else {
        menu_part_draw_alpha(&D_003D19A4, x, y, 0xA0);
        r = (R_330D40 *)(&D_003D19B0);
        menu_quad_add(x + 0x20, y - 16, -0x57CD, 0xC0, 0x20, r->x, r->y, r->w, r->h, 0xA0, 0, 1);
        menu_part_draw_alpha(&D_003D19BC, x + 0xE0, y, 0xA0);
        NAME(w->id, x, y);
    }
}
