/* 0x337000-0x337FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[0xDC];
    s32 id;
    s8 b[0x12C];
    s16 cpu_timer;
    s8 c[6];
    s32 cpu_new;
    s8 d[8];
    s32 cpu_waited;
    s8 e[4];
    s16 cpu_since;
    s16 v22A;
    s8 f[12];
    s32 cpu_flags;
    s8 g[0x254];
    s32 flags1;
} O_337CB0;

extern s32 pad_of(s32);
extern void motion_feed(s32, s32, s32, s32);
extern void practice_dummy_repeat_attack(s32, O_337CB0 *);

/* 0x337CB0 */
void practice_dummy_repeat_attack(s32 k, O_337CB0 *o) {
    s32 p = pad_of(o->id);
    s32 q = k / 3;
    if (o->cpu_new == 1 && !(o->flags1 & 0x2000)) {
        switch (q) {
        case 0:
        case 1:
            motion_feed(p, 0, 0, 1);
            motion_feed(p, 3, 0, 1);
            o->cpu_flags = 0;
            o->cpu_new = 0;
            break;
        case 2:
            motion_feed(p, 0, 0, 1);
            motion_feed(p, 48, 0, 1);
            motion_feed(p, 3, 0, 1);
            o->cpu_new = 0;
            break;
        case 3:
            motion_feed(p, 0, 0, 1);
            motion_feed(p, 48, 0, 1);
            motion_feed(p, 3, 0, 1);
            o->cpu_new = 20;
            break;
        }
        o->cpu_timer = 6;
        o->cpu_waited = 0;
        o->v22A = o->cpu_since;
        o->cpu_since = 0;
    } else if (q == 3) {
        if (o->cpu_new != 0 || (o->flags1 & 0x2000)) {
            if (o->cpu_new > 0) {
                o->cpu_new--;
            }
            motion_feed(p, 3, 0, 1);
        }
    }
}
