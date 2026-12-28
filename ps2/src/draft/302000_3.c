/* 0x302000-0x302FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 x[4];
    s32 y[4];
    s32 w;
    s32 h;
    s32 u;
    s32 v;
    s32 uw;
    s32 vh;
    s32 z;
    u8 a;
    u8 b;
    u8 c;
    u8 d;
    s32 e;
} Q_303260_302280;

extern Q_303260_302280 g_menu_quads[];
extern s32 g_menu_quads_count;

extern /* adds a textured rectangle to the list of the frame */ void menu_quad_add(s32, s32, s32, s32, s32, s32, s32,
                                                                                   s32, s32, u8, s32, u8);

/* 0x302EA0 */
/* adds a textured rectangle to the list of the frame */
void menu_quad_add(s32 x, s32 y, s32 z, s32 w, s32 h, s32 u, s32 v, s32 uw, s32 vh, u8 c, s32 e, u8 f) {
    Q_303260_302280 *q = g_menu_quads + g_menu_quads_count;
#ifdef KOFXI_PORT
    if (w == 0x280 && u == 0 && v == 0 && uw <= 0x20) {     /* a black dot over the whole screen, as a shade: with its edges it faded at the right and below */
        u = v = 4;
        uw = vh = 8;
    }
#endif
    q->x[1] = x;
    q->x[0] = x;
    q->x[2] = (q->x[3] = x + w);
    q->y[0] = (q->y[2] = y);
    q->y[1] = (q->y[3] = y + h);
    q->w = w;
    q->h = h;
    q->u = u;
    q->v = v;
    q->uw = uw;
    q->vh = vh;
    q->z = z;
    q->a = (q->b = f);
    g_menu_quads_count++;
    q->e = e;
    q->c = c;
}
