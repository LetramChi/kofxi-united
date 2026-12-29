/* 0x32F000-0x32FFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 x;
    s32 y;
    s8 q[4];
    u16 w;
    u16 h;
    s8 *pal;
    s16 al;
    s8 q2[2];
    void *t;
    s8 *img;
    s8 q3[0x3A];
    u8 b5A;
    s8 q4[5];
    s32 k60;
    u32 k64;
    f32 sx;
    f32 sy;
    u8 fl;
} O_32F4B0;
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

extern s32 D_01DA4794;
extern s32 D_01DA4798;
extern s32 D_01DA479C;
extern s32 D_01DA47A0;
extern s32 g_menu_fade;
extern s8 D_00404648[];
extern u8 D_009CB281;
extern u8 g_menu_flags;
extern u8 g_menu_step;

extern K_32FF70 *task_start(void (*)(void), s8 *, s32, s32, s32);
extern void task_end(void *);
extern void menu_quad_add(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void cell_palette_send(void *, u32);
extern void cell_picture_send(u16, u16, void *, void *);
extern void cell_quad_4bit(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void cell_quad_colored(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void cell_quad_blend(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void cell_quad_blend_2(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void cell_quad_blend_3(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void cell_quad_shadow(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void cell_quads_draw(O_32F4B0 *);
extern void cell_shadow_quads_draw(O_32F4B0 *);
extern void cell_shadow_draw(O_32F4B0 *);
extern void menu_fade_out_task(void *);
extern void menu_item_slide_in(void (*f)(void), s8, s8, s16, s16, s32);

/* 0x32F4B0 */
void cell_quads_draw(O_32F4B0 *o) {
    s32 w, h, x, y, x1, y1, u0, u1, v0, v1, a;
    x = o->x;
    y = o->y;
#ifdef KOFXI_PORT
    y += 16;    /* the console draws them 16 lines up, as it cuts 16 lines from the bottom of the picture; here it is whole, as the arcade's */
#endif
    w = o->w * 8;
    h = o->h * 8;
    x1 = x + o->sx * w;
    y1 = y + o->sy * h;
    if (o->fl & 2) {
        u0 = w * 16 - 8;
        u1 = 0;
    } else {
        u0 = 8;
        u1 = w * 16;
    }
    if (o->fl & 1) {
        v0 = h * 16 - 8;
        v1 = 0;
    } else {
        v0 = 8;
        v1 = h * 16;
    }
    a = (o->al + 1) >> 1;
    if (o->k60 == 0x2000) {
        if (a >= 0x80) {
            switch (D_009CB281) {
            case 0:
                cell_quad_4bit(x, y, x1, y1, u0, v0, u1, v1, 0x80, 0x80, 0x80, a);
                break;
            case 1:
                cell_quad_colored(x, y, x1, y1, u0, v0, u1, v1, 0x80, 0x80, 0x80, a);
                break;
            case 2:
                cell_quad_blend(x, y, x1, y1, u0, v0, u1, v1, 0x80, 0x80, 0x80, a);
                break;
            case 3:
                cell_quad_blend_2(x, y, x1, y1, u0, v0, u1, v1, 0x80, 0x80, 0x80, a);
                break;
            case 4:
                cell_quad_blend_3(x, y, x1, y1, u0, v0, u1, v1, 0x80, 0x80, 0x80, a);
                break;
            case 5:
                cell_quad_shadow(x, y, x1, y1, u0, v0, u1, v1, 0x80, 0x80, 0x80, a);
                break;
            }
#ifdef KOFXI_PORT       /* sharp when they are seen through too: the console smoothed them then, for some of the types are drawn twice */
        } else if (D_009CB281 == 5) {
            cell_quad_shadow(x, y, x1, y1, u0, v0, u1, v1, 0x80, 0x80, 0x80, a);
#endif
        } else {
            cell_quad_4bit(x, y, x1, y1, u0, v0, u1, v1, 0x80, 0x80, 0x80, a);
        }
    } else {
        cell_quad_shadow(x, y, x1, y1, u0, v0, u1, v1, 0x80, 0x80, 0x80, a);
    }
}

/* 0x32FA80 */
void cell_shadow_draw(O_32F4B0 *o) {
    D_01DA47A0 = 0;
    D_01DA479C = 0;
    D_01DA4798 = 0;
    D_01DA4794 = 0;
    cell_palette_send(o->pal, 0);
    cell_picture_send(o->w, o->h, o->t, o->img);
    cell_shadow_quads_draw(o);
}

/* 0x32FDC0 */
void menu_fade_out_task(void *t) {
    if (g_menu_step == 0) {
        task_end(t);
        return;
    }
    g_menu_fade += 8;
    if (g_menu_fade > 0xFF) {
        g_menu_fade = 0xFF;
        task_end(t);
        g_menu_flags |= 4;
    }
    menu_quad_add(0, -16, -1, 0x280, 0x1E0, 0, 0, 16, 16, (u8)g_menu_fade, 0, 0);
}

/* 0x32FF70 */
void menu_item_slide_in(void (*f)(void), s8 a, s8 b, s16 x, s16 y, s32 to) {
    W_32FF70 *w = task_start(f, D_00404648, 0, 0x34, 0)->w;
    w->c = a;
    w->d = a;
    w->a = b;
    w->x = x;
    w->y = y;
    w->b = 0;
    w->v = 0x30;
    w->to = to;
    w->last = 0;
}
