/* 0x204000-0x204FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s16 x;
    s16 y;
    s8 a[10];
    s16 ox;
    s16 oy;
    s8 b[0x1E];
    u8 bx;
    u8 by;
    s8 c[10];
    s16 cx;
    s16 cy;
    s32 vx;
    s32 vy;
    s8 d[0x44];
    u8 f;
} W_204050;
typedef struct {
    s8 p[0x824];
    W_204050 w;
    s8 q[0x1E0];
    s32 st;
} G_204050;

extern G_204050 *D_01C09BF8;
extern s8 D_00399C80[];
extern s8 D_00399E84[];
extern s8 D_0039A040[];

extern s32 func_00204480(s32, s32, s8 *);
extern void func_00204050(void);
extern void func_00204440(void);
extern void func_002049C0(s32, s32, s8 *, s32);
extern void func_00204B00(s32, s32, s32, void *);

/* 0x204050 */
void func_00204050(void) {
    W_204050 *w = &D_01C09BF8->w;
    if ((D_01C09BF8->st & 0x92400) == 0) {
        if (w->bx & 4) {
            if (w->f & 2) {
                w->x = w->cx + w->vx * 2;
            } else {
                w->x = w->cx - w->vx * 2;
            }
        }
        if (w->by & 4) {
            if (w->f & 1) {
                w->y = w->cy + w->vy * 2;
            } else {
                w->y = w->cy - w->vy * 2;
            }
        }
    }
    w->ox = w->x;
    w->oy = w->y;
}

/* 0x204440 */
void func_00204440(void) {
    func_00204480(0x140, 0x130, D_0039A040);
    func_00204480(0x1E0, 0x174, D_00399E84);
}

/* 0x2049C0 */
void func_002049C0(s32 arg0, s32 arg1, s8 *arg2, s32 arg3) {
    s8 var_v0;
    for (var_v0 = *arg2; var_v0; var_v0 = *arg2, arg0 += 0x10) {
        if (var_v0 != 0x20) {
            if ((var_v0 >= 48) && (var_v0 < 58)) {
                var_v0 = var_v0 - 0x30;
            } else {
                switch (var_v0) {
                case 0x27:
                    var_v0 = 0xC;
                    break;

                case 0x2D:
                    var_v0 = 0xB;
                    break;

                case 0x2E:
                    var_v0 = 0xD;
                    break;

                case 0x72:
                    var_v0 = 0xE;
                    break;

                default:
                    var_v0 = var_v0 - 0x32;
                    break;
                }
            }
            func_00204B00(arg0, arg1, arg3, D_00399C80 + (var_v0 * 0xC));
        }
        arg2 += 1;
    }
}
