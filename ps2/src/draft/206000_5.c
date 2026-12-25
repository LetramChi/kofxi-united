/* 0x206000-0x206FFF, part 5: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 a[6];
    s32 k18;
} G_2067B0;

extern G_2067B0 *D_01C09BF8;
extern u8 D_009CB281;

extern void func_002067B0(s32, s32, s32, s32, s32, u8);
extern void func_0032E0F0(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_0032E360(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_0032E5E0(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_0032EA10(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_0032EE30(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_0032F250(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* 0x2067B0 */
void func_002067B0(s32 x, s32 y, s32 w, s32 h, s32 a, u8 fl) {
    s32 x2;
    s32 y2;
    s32 d;
    s32 u0;
    s32 u1;
    s32 v1;
    s32 m;
    if (D_01C09BF8->k18) {
        x2 = x + (w * 8);
        y2 = y + (h * 8);
        d = 1;
    } else {
        x2 = x + (w * 16);
        y2 = y + (h * 16);
        d = 2;
    }
    if (fl & 2) {
        m = w * 8;
        u1 = 0;
        if (x2 <= 0x40) {
            return;
        }
        if (x > 303) {
            return;
        }
        if (x2 >= 0x130) {
            u1 = (x2 - 0x130) / d;
            x2 = 0x130;
        }
        if (x <= 63) {
            m -= (0x40 - x) / d;
            x = 0x40;
        }
        u1++;
        u0 = (m * 16) - 8;
        u1 = u1 * 16;
    } else {
        u1 = w * 8;
        u0 = 0;
        if (x >= 0x130) {
            return;
        }
        if (x2 < 0x40) {
            return;
        }
        if (x < 0x40) {
            u0 = (0x40 - x) / d;
            x = 0x40;
        }
        if (x2 > 0x130) {
            u1 -= (x2 - 0x130) / d;
            x2 = 0x130;
        }
        u0 *= 16;
        u1 = u1 * 16;
    }
    if (fl & 1) {
        v1 = 0;
        m = (h * 8) - 8;
        if (y2 > 0x1A0) {
            return;
        }
        if (y < 0x82) {
            m -= (0x82 - y) / d;
            y = 0x82;
        }
        if (y2 > 0x190) {
            v1 = (y2 - 0x190) / d;
            y2 = 0x190;
        }
        m = (m * 16) - 8;
        v1 *= 16;
    } else {
        v1 = h * 8;
        m = 0;
        if (y > 0x1A0) {
            return;
        }
        if (y2 < 0x82) {
            return;
        }
        if (y < 0x82) {
            m = (0x82 - y) / d;
            y = 0x82;
        }
        if (y2 > 0x1A0) {
            v1 -= (y2 - 0x1A0) / d;
            y2 = 0x1A0;
        }
        m = (m * 16) + 8;
        v1 = v1 * 16;
    }
    a = (a + 1) >> 1;
    switch (D_009CB281) {
    case 0:
        func_0032E0F0(x, y, x2, y2, u0, m, u1, v1, 0x80, 0x80, 0x80, a);
        break;
    case 1:
        func_0032E360(x, y, x2, y2, u0, m, u1, v1, 0x80, 0x80, 0x80, a);
        break;
    case 2:
        func_0032E5E0(x, y, x2, y2, u0, m, u1, v1, 0x80, 0x80, 0x80, a);
        break;
    case 3:
        func_0032EA10(x, y, x2, y2, u0, m, u1, v1, 0x80, 0x80, 0x80, a);
        break;
    case 4:
        func_0032EE30(x, y, x2, y2, u0, m, u1, v1, 0x80, 0x80, 0x80, a);
        break;
    case 5:
        func_0032F250(x, y, x2, y2, u0, m, u1, v1, 0x80, 0x80, 0x80, a);
        break;
    }
}
