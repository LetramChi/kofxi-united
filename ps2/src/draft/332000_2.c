/* 0x332000-0x332FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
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

extern R_330D40 D_003D1EF0[];
extern R_330D40 D_003D207C;
extern R_330D40 D_003D2088;
extern u8 D_003D20C8[];
extern u8 D_009CB258[][9];
extern u8 key_setting_1p[][9];

extern void menu_part_draw(R_330D40 *, s32, s32);
extern void menu_part_draw_depth_alpha(R_330D40 *, u32, s32, s32, s32);
extern void menu_quad_add(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void menu_item_move(void *);
extern void key_setting_item_task(K_331CA0 *);

/* 0x332F20 */
void key_setting_item_task(K_331CA0 *t) {
    R_330D40 *b = D_003D1EF0;
    W_331CA0 *w;
    s32 w7129;
    s32 w7064;
    menu_item_move(t);
    w = t->w;
    w7064 = w->x;
    w7129 = w->y;
    switch (w->id) {
    case 0:
        menu_part_draw(&b[24], w7064, w7129);
        break;

    case 1:
        if (w->v1C == 0) {
            menu_part_draw(b + 25, w7064, w7129);
        } else {
            menu_part_draw(&b[26], w7064, w7129);
        }
        break;

    case 2:

    case 3:

    case 4:

    case 5:

    case 6:

    case 7:

    case 8:

    case 9:
        menu_part_draw(&b[D_003D20C8[(u32)(w->id - 2)]], w7064, w7129);
        menu_part_draw(&b[35], w7064 + 0x20, w7129);
        menu_part_draw(&b[key_setting_1p[w->v1C][(u32)(w->id - 2)]], w7064 + 0x40, w7129);
        break;

    case 10:
#ifndef KOFXI_PORT                      /* the PC port has no VIBRATION */
        menu_part_draw(b + 21, w7064, w7129);
        if (D_009CB258[w->v1C][0]) {
            menu_part_draw(b + 22, w7064 + 0x80, w7129);
        } else {
            menu_part_draw(&b[23], w7064 + 0x80, w7129);
        }
#endif
        break;

    case 12:
        menu_part_draw(&b[28], w7064, w7129);
        menu_part_draw_depth_alpha(&b[32], w7064, w7129, -0x57D8, 0xA0);
        menu_quad_add(w7064 + 0x20, w7129 - 16, -0x57D8, 0x40, 0x20, ((R_330D40 *)((s32)(&D_003D207C)))->x,
                      ((R_330D40 *)((s32)(&D_003D207C)))->y, ((R_330D40 *)((s32)(&D_003D207C)))->w,
                      ((R_330D40 *)((s32)(&D_003D207C)))->h, 0xA0, 0, 1);
        menu_part_draw_depth_alpha(&D_003D2088, w7064 + 0x60, w7129, -0x57D8, 0xA0);
        break;

    case 11:
        menu_part_draw(&b[27], w7064, w7129);
        break;
    }
}
