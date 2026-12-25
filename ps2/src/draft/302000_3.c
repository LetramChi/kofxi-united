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

extern Q_303260_302280 D_01CB0D00[];
extern s32 D_01CB0C68;

extern /* adds a textured rectangle to the list of the frame */ void func_00302EA0(s32, s32, s32, s32, s32, s32, s32,
                                                                                   s32, s32, u8, s32, u8);

/* 0x302EA0 */
/* adds a textured rectangle to the list of the frame */
void func_00302EA0(s32 x, s32 y, s32 z, s32 w, s32 h, s32 u, s32 v, s32 uw, s32 vh, u8 c, s32 e, u8 f) {
    Q_303260_302280 *q = D_01CB0D00 + D_01CB0C68;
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
    D_01CB0C68++;
    q->e = e;
    q->c = c;
}
