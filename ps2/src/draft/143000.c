/* 0x143000-0x143FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s16 x;
    s8 p[0x8A];
    u8 f;
    s8 q[3];
    f32 k;
    s8 r[0x48];
    s32 id;
} W_143620;
typedef struct {
    s8 p[16];
    s16 *at;
} O_143620;

extern O_143620 *rival_task_of(s32);
extern s32 cpu_fighters_would_cross(W_143620 *, u8);

/* 0x143620 */
s32 cpu_fighters_would_cross(W_143620 *w, u8 n) {
    s16 d = n * w->k;
    s16 *b = rival_task_of(w->id)->at;
    if (w->f & 2) {
        d = w->x + d;
    } else {
        d = w->x - d;
    }
    if (d < w->x) {
        if ((d <= b[0]) && (w->x >= b[0])) {
            return 1;
        }
    } else {
        if ((w->x <= 0 [b]) && (d >= 0 [b])) {
            return 1;
        }
    }
    return 0;
}
