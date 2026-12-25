/* 0x204000-0x204FFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s16 pg;
    s16 u;
    s16 v;
    s16 w;
    s16 h;
    s16 z;
} T_204510;
typedef struct {
    s32 cur;
    s32 p;
    s32 st;
    s32 all;
    s32 p2;
    s32 x;
    s32 y;
    s32 two;
    s32 h20;
    s8 q[0x38];
    s32 z5C;
    u8 a60;
    u8 a61;
    u8 a62;
    u8 a63;
    u8 a64;
    u8 a65;
    u8 a66;
    u8 a67;
    s8 q2[0x488];
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7;
    u8 f8;
    u8 f9;
    u8 fa;
    u8 fb;
    u8 fc;
    u8 fd;
    u8 fe;
    u8 ff;
    u8 g0;
    u8 g1;
    u8 n2;
} S_204510;

extern S_204510 *D_01C09BF8;
extern T_204510 D_00399C80[];
extern T_204510 D_0039A10C;
extern T_204510 D_0039A118;
extern T_204510 D_0039A124;
extern T_204510 D_0039A130;
extern s32 D_00399820[];
extern s32 D_00399860[];
extern u32 D_009BDA70;

extern void func_00204480(s32, s32, T_204510 *);
extern void func_00204510(void);

static inline void mark_204510(s32 on, s32 x, s32 y, T_204510 *t) {
    if (on) {
        func_00204480(x, y, t);
    }
}

/* 0x204510 */
void func_00204510(void) {
    s32 all;
    s32 z;
    s32 r;
    s32 x;
    s32 k = (u8)((D_01C09BF8->f0 == 3) ? (0x35) : (0x36));
    s32 c;
    s32 x0;
    s32 t;
    s32 n;
    s32 *y;
    n = (D_01C09BF8->two) ? (12) : (D_01C09BF8->n2);
    all = D_01C09BF8->ff;
    if (all && (D_01C09BF8->y == 0)) {
        return;
    }
    if (D_01C09BF8->st) {
        if (D_01C09BF8->f9 != D_01C09BF8->z5C) {
            return;
        }
        if (all == 0) {
            x0 = 0x150;
            y = D_00399820;
            if (D_01C09BF8->fa != D_01C09BF8->h20) {
                return;
            }
        } else {
            x0 = 0x3E;
            y = D_00399860;
            if (D_01C09BF8->fa != D_01C09BF8->a65) {
                return;
            }
        }
        for (c = D_01C09BF8->fc; c < (D_01C09BF8->fe + 1); c++) {
            for (r = D_01C09BF8->fb; r < (D_01C09BF8->fd + 1); r++) {
                func_00204480(x0 + (r * 16), y[c], &D_00399C80[k]);
            }
        }
        if ((D_01C09BF8->f0 == 3) && ((D_009BDA70 & 0x1F) < 0x10)) {
            x = x0 + (16.0f * (D_01C09BF8->fb + ((D_01C09BF8->fd - D_01C09BF8->fb) / 2.0f)));
            t = y[D_01C09BF8->fc] - 16;
            if (D_01C09BF8->fc > 0) {
                func_00204480(x, t, &D_0039A10C);
            }
            t = y[D_01C09BF8->fe] + 16;
            if (D_01C09BF8->fe < (n - 1)) {
                func_00204480(x, t, &D_0039A118);
            }
            x = x0 + ((D_01C09BF8->fb * 16) - 16);
            z = y[D_01C09BF8->fc] + ((y[D_01C09BF8->fe] - y[D_01C09BF8->fc]) / 2.0f);
            if (D_01C09BF8->fb > 0) {
                func_00204480(x, z, &D_0039A124);
            }
            x = (x0 + (D_01C09BF8->fd * 16)) + 16;
            if (D_01C09BF8->fd < 14) {
                func_00204480(x, z, &D_0039A130);
            }
        }
    }
}
