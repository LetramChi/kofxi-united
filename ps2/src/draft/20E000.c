/* 0x20E000-0x20EFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u16 page;
    u16 u;
    u16 v;
    u16 w;
    u16 h;
    u16 next;
} PIECE_204890;
typedef struct {
    u16 id;
    u16 x;
    u16 y;
    u16 w;
    u16 h;
    u16 mode;
    u16 p;
    u16 c;
} E_20E050;
typedef struct {
    u16 id0;
    u16 id1;
    u16 x;
    u16 y;
    u16 w;
    u16 h;
    u16 mode;
    u16 p;
    u16 c0;
    u16 c1;
} F_20E050;

extern f32 g_fade_level;
extern s32 g_message_picture;
extern s32 D_009EB7E8;
extern s32 g_menu_layers;
extern s32 D_01C0A068;
extern s32 D_01C0A070;
extern s32 D_01C0A078;
extern s8 D_003EF9A0[];
extern s8 D_01C0A4C0;

extern s32 fptodp(f32);
extern s32 layout_item_draw(s32, u16 *);
extern void menu_sprite_transition(u32, s32, s32, s32 *, s32 *, s32 *);
extern void menu_sprite_draw_stretched(s32, s32, s32, s32, s32, PIECE_204890 *);
extern void menu_sprite_draw(s32, s32, s32, s32, PIECE_204890 *);
extern void menu_sprite_draw_turned(s32, s32, s32, s32, s32, PIECE_204890 *);
extern void menu_background_draw(s32);
extern void menu_message_background_draw(s32);
extern void menu_pages_and_text_send(void);
extern void menu_layer_send(s32);
extern void online_names_draw(void);
extern void yes_no_draw(s32);
extern void please_wait_draw(void);
extern void layout_item_draw_moved(PIECE_204890 *, E_20E050 *, s32, s32);
extern void layout_item_draw_moved_2(s32, PIECE_204890 *, E_20E050 *, s32, s32);
extern void layout_sprite_draw(PIECE_204890 *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void layout_draw(s32, u16 *);
extern void layout_draw_repeated(s32, s32, s32, PIECE_204890 *, E_20E050 *);
extern void layout_item_draw_number_moved(s32, s32, s32, PIECE_204890 *, E_20E050 *);
extern void layout_digits_draw(s32, s32, PIECE_204890 *, E_20E050 *);
extern void layout_item_draw_turned(PIECE_204890 *, E_20E050 *, s32);
extern void menu_choice_draw(PIECE_204890 *, F_20E050 *, s32);
extern void menu_choice_draw_moved(PIECE_204890 *, F_20E050 *, s32, s32, s32);
extern void menu_choices_draw_repeated(u32, u32, s32, s32, PIECE_204890 *, F_20E050 *);
extern void network_error_text_number(s64, s32, s32, s64);
extern void menu_layers_frame(void);
extern void gs_registers_default(s32);
extern void sprintf(s8 *, s32, s64, s64);

/* 0x20E050 */
void layout_item_draw_moved(PIECE_204890 *t, E_20E050 *e, s32 x, s32 y) {
    s32 al;
    s32 ox;
    s32 oy;
    s32 px;
    s32 py;
    menu_sprite_transition(e->mode, e->p, e->c, &ox, &oy, &al);
    if (al) {
        px = ox + (e->x + x);
        py = (e->y + y) + oy;
        if (e->w) {
            menu_sprite_draw_stretched(px, py, e->w, al, e->h, &t[e->id]);
        } else {
            menu_sprite_draw(px, py, al, e->h, &t[e->id]);
        }
    }
}

/* 0x20E140 */
void layout_item_draw_moved_2(s32 k, PIECE_204890 *t, E_20E050 *e, s32 x, s32 y) {
    s32 al;
    s32 ox;
    s32 oy;
    s32 px;
    s32 py;
    menu_sprite_transition(e->mode, e->p, e->c, &ox, &oy, &al);
    if (al) {
        px = ox + (e->x + x);
        py = oy + (e->y + y);
        if (e->w) {
            menu_sprite_draw_stretched(px, py, e->w, al, e->h, &t[e->id]);
        } else {
            menu_sprite_draw(px, py, al, e->h, &t[e->id + k]);
        }
    }
}

/* 0x20E230 */
void layout_sprite_draw(PIECE_204890 *t, s32 id, s32 x, s32 y, s32 w, s32 h, s32 mode, s32 p, s32 c) {
    s32 al;
    s32 ox;
    s32 oy;
    s32 px;
    s32 py;
    menu_sprite_transition(mode, p, c, &ox, &oy, &al);
    if (al) {
        px = x + ox;
        py = y + oy;
        if (w) {
            menu_sprite_draw_stretched(px, py, w, al, h, &t[id]);
        } else {
            menu_sprite_draw(px, py, al, h, &t[id]);
        }
    }
}

/* 0x20E310 */
void layout_draw(s32 arg0, u16 *arg1) {
    u16 *var_s0;

    var_s0 = arg1;
    if (*arg1 != 0xFFFF) {
        do {
            layout_item_draw(arg0, var_s0);
            var_s0 += 8;
        } while (*var_s0 != 0xFFFF);
    }
}

/* 0x20E370 */
void layout_draw_repeated(s32 n, s32 dx, s32 dy, PIECE_204890 *t, E_20E050 *e) {
    s32 i;
    for (; e->id != 0xFFFF; e++) {
        for (i = 0; i < n; i++) {
            layout_item_draw_moved(t, e, i * dx, i * dy);
        }
    }
}

/* 0x20E4E0 */
void layout_item_draw_number_moved(s32 i, s32 x, s32 y, PIECE_204890 *t, E_20E050 *e) {
    layout_item_draw_moved(t, &e[i], x, y);
}

/* 0x20E500 */
void layout_digits_draw(s32 v, s32 mode, PIECE_204890 *t, E_20E050 *e) {
    s32 x;
    s32 pow = 1;
    s32 n;
    s32 pad;
    s32 w;
    n = 0;
    for (pad = 0; v >= pow; pow *= 10) {
        n++;
    }
    if (n == 0) {
        n = 1;
    } else {
        pow /= 10;
    }
    x = e->x;
    w = t[e->id].w;
    if (mode == 4) {
        x -= w * n;
    }
    if (mode == 7) {
        pad = 2 - n;
    }
    if (mode == 8) {
        pad = 3 - n;
    }
    while (pad--) {
        layout_sprite_draw(t, e->id, x, e->y, e->w, e->h, e->mode, e->p, e->c);
        x += w;
    }
    while (n--) {
        layout_sprite_draw(t, e->id + (v / pow), x, e->y, e->w, e->h, e->mode, e->p, e->c);
        v %= pow;
        pow /= 10;
        x += w;
    }
}

/* 0x20E6F0 */
void layout_item_draw_turned(PIECE_204890 *t, E_20E050 *e, s32 z) {
    s32 al;
    s32 ox;
    s32 oy;
    menu_sprite_transition(e->mode, e->p, e->c, &ox, &oy, &al);
    if (al) {
        menu_sprite_draw_turned(e->x + ox, e->y + oy, z, al, e->h, &t[e->id]);
    }
}

/* 0x20E820 */
void menu_choice_draw(PIECE_204890 *t, F_20E050 *e, s32 on) {
    s32 al;
    s32 ox;
    s32 oy;
    s32 px;
    u16 id;
    s32 c;
    if (on == 0) {
        id = e->id0;
        c = e->c0;
    } else {
        id = e->id1;
        c = e->c1;
    }
    if (id != 0xFFFE) {
        menu_sprite_transition(e->mode, e->p, c, &ox, &oy, &al);
        if (al) {
            px = e->x + ox;
            c = e->y + oy;
            if (e->w) {
                menu_sprite_draw_stretched(px, c, e->w, al, e->h, &t[id]);
            } else {
                menu_sprite_draw(px, c, al, e->h, &t[id]);
            }
        }
    }
}

/* 0x20E990 */
void menu_choice_draw_moved(PIECE_204890 *t, F_20E050 *e, s32 on, s32 x, s32 y) {
    s32 al;
    s32 ox;
    s32 oy;
    s32 px;
    u16 id;
    s32 c;
    if (on == 0) {
        id = e->id0;
        c = e->c0;
    } else {
        id = e->id1;
        c = e->c1;
    }
    if (id == 0xFFFE) {
        return;
    }
    menu_sprite_transition(e->mode, e->p, c, &ox, &oy, &al);
    if (al) {
        px = ox + (e->x + x);
        c = oy + (e->y + y);
        if (e->w) {
            menu_sprite_draw_stretched(px, c, e->w, al, e->h, &t[id]);
        } else {
            menu_sprite_draw(px, c, al, e->h, &t[id]);
        }
    }
}

/* 0x20EAA0 */
void menu_choices_draw_repeated(u32 sel, u32 n, s32 dx, s32 dy, PIECE_204890 *t, F_20E050 *e) {
    u32 i;
    for (; e->id0 != 0xFFFF; e++) {
        for (i = 0; i < n; i++) {
            menu_choice_draw_moved(t, e, i == sel, i * dx, i * dy);
        }
    }
}

/* 0x20EB80 */
void network_error_text_number(s64 arg0, s32 arg1, s32 arg2, s64 arg3) {
    sprintf(&D_01C0A4C0, (s32)D_003EF9A0, arg0, arg3);
}

/* 0x20EBB0 */
void menu_layers_frame(void) {
    s32 x;
    if (g_menu_layers == 0) {
        return;
    }
    if (D_01C0A070 != 0) {
        menu_layer_send(0);
    }
    if (D_01C0A068 != 0) {
        menu_pages_and_text_send();
    }
    if (g_menu_layers & 1) {
        menu_background_draw(D_009EB7E8);
    }
    if (g_menu_layers & 2) {
        menu_message_background_draw(g_message_picture);
    }
    x = g_menu_layers & 0xC;
    if (x != 0) {
        yes_no_draw(x >> 3);
    }
    if (g_menu_layers & 0x10) {
        please_wait_draw();
    }
    if (g_menu_layers & 0x20) {
        online_names_draw();
    }
    if (D_01C0A078 != 0) {
        menu_layer_send(1);
    }
    if (g_fade_level) {
        gs_registers_default(fptodp(g_fade_level));
    }
    g_menu_layers = 0;
    D_01C0A070 = 0;
    D_01C0A078 = 0;
    D_01C0A068 = 0;
}
