/* 0x354000-0x354FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[2];
    u8 ED2;
    u8 b;
    f32 ED4;
    u8 ED8;
    u8 ED9;
    u8 EDA;
    u8 EDB;
    s32 EDC;
    s32 EE0;
    s32 EE4;
    s32 EE8;
    s32 EEC;
    s32 EF0;
    s32 EF4;
    s32 EF8;
    u8 EFC;
    s8 c[3];
    u8 F00;
    s8 d;
    s16 F02;
    s8 e[6];
    s16 F0A;
    s16 F0C[2];
    s8 f[4];
    u8 F14;
    u8 F15;
    u8 F16;
} M_3543F0;
typedef struct {
    s8 a[8];
    s16 h;
    s8 b[22];
} MM_3543F0;
typedef struct {
    s8 a[3];
    u8 cur;
    s8 b[3];
    u8 k;
    s8 c[0x30];
    s32 x;
    s32 y;
    s8 d[0xC0];
    s32 p;
    s32 q;
    s8 e[0x44];
    MM_3543F0 m[7];
    s8 r[0x1C];
} T_3543F0;
typedef struct {
    s8 a[0x1C];
    s32 v1C;
    s8 b[0xBC];
    s32 vDC;
    s8 c[0x128];
    s32 v208;
    s8 d[8];
    s32 v214;
    s8 e[0x10];
    s16 v228;
    s8 f[0x12];
    s32 v23C;
    s8 g[12];
    s16 v24C;
    s8 h[0x246];
    s32 v494;
} O_3543F0;

extern M_3543F0 D_01DFBED0;
extern T_3543F0 teams[];
extern s16 D_009BDA60;
extern s32 D_009BDA70;
extern u16 D_003D9910[][2];
extern u16 D_003D9930[][2];
extern u16 D_003D9950[][2];
extern u8 D_009E9720;
extern u8 game_mode;

extern s32 func_0013E7F0(O_3543F0 *, s32);
extern s32 func_00143620(O_3543F0 *, s32);
extern s32 func_00171AB0(s32);
extern s32 func_003543F0(O_3543F0 *);
extern s32 rand(void);
extern u8 func_0018A9F0(O_3543F0 *, s32);
extern void func_0013C3F0(O_3543F0 *);
extern void func_00140740(s32, O_3543F0 *);
extern void func_0016A220(s32, s32, s32, s32);
extern void func_00337CB0(s32, O_3543F0 *);

/* 0x3543F0 */
s32 func_003543F0(O_3543F0 *o) {
    s32 p;
    s32 k;
    if (game_mode != 7) {
        return 1;
    }
    p = func_00171AB0(o->vDC);
    switch (D_01DFBED0.EE8) {
    case 1:
        return 0;
    case 2:
        if (!(o->v23C & 1)) {
            if (o->v1C < 0) {
                o->v23C |= 1;
                func_0016A220(p, 0, 0x300, 1);
            }
        }
        o->v208 = 0;
        if ((D_009BDA70 & 3) == 0) {
            o->v23C &= ~1;
        }
        return 0;
    case 3:
        if (func_00143620(o, 0x28)) {
            if ((D_009BDA70 & 0x7F) && rand() % 16 == 0) {
                o->v23C |= 0x20000;
                o->v24C = 0;
                o->v228 = 0;
                func_0016A220(p, 0, 0, 1);
                if ((s32)(2.0 * rand() / 2147483648.0)) {
                    func_0016A220(p, 4, 0x400, 1);
                } else {
                    func_0016A220(p, 4, 0x800, 1);
                }
            }
        }
        return 0;
    case 4:
        if ((D_009BDA70 & 0x1F) && rand() % 16 == 0) {
            func_0016A220(p, 0, 0x100, 1);
            o->v214 = 1;
            func_00337CB0(10, o);
            switch ((s32)(4.0 * rand() / 2147483648.0)) {
            case 0:
                func_0016A220(p, 0, 0x100, 1);
                break;
            case 1:
                func_0016A220(p, 0, 0x400, 1);
                break;
            case 2:
                func_0016A220(p, 0, 0x200, 1);
                break;
            case 3:
                func_0016A220(p, 0, 0x800, 1);
                break;
            }
            return 0;
        }
        break;
    case 5:
        func_0013C3F0(o);
        o->v208 = 0;
        return 0;
    case 6:
        func_0013C3F0(o);
        if (!(D_01DFBED0.EE4 & 0x40000)) {
            if (o->v494 & 0x400) {
                o->v214 = 1;
                func_00140740(8, o);
            }
            o->v208 = 0;
        } else if (!(o->v494 & 0x400)) {
            D_01DFBED0.EE4 &= ~0x40000;
        }
        return 0;
    case 8:
        if (D_009BDA70 & 0x1F) {
            func_0016A220(p, 8, 0, 1);
            return 0;
        }
        if (teams[D_009E9720 ^ 1].p == 0 && teams[D_009E9720 ^ 1].q == 0) {
            k = (s32)(6.0 * rand() / 2147483648.0);
            func_0016A220(p, D_003D9910[k][0], D_003D9910[k][1], 1);
        }
        return 0;
    case 9:
        if (D_009BDA70 & 0x3F) {
            if (teams[D_009E9720 ^ 1].p == 0 && teams[D_009E9720 ^ 1].q == 0 && D_009BDA60 > 1) {
                func_0016A220(p, 0x36, 0x1000, 1);
            }
        }
        return 0;
    case 13:
        if (D_009BDA70 & 0x7F) {
            func_0016A220(p, 0x26, 0x1000, 1);
        }
        return 0;
    case 11:
        return 0;
    case 12:
        if (D_009BDA70 & 0x1F) {
            return 0;
        }
        if ((s32)(2.0 * rand() / 2147483648.0)) {
            k = (s32)(8.0 * rand() / 2147483648.0);
            func_0016A220(p, D_003D9930[k][0], D_003D9930[k][1], 1);
        } else {
            k = (s32)(2.0 * rand() / 2147483648.0);
            func_0016A220(p, D_003D9950[k][0], D_003D9950[k][1], 1);
        }
        return 0;
    case 7:
        if (o->v494 & 1) {
            if (D_009BDA70 & 1) {
                if (func_0018A9F0(o, 0) == 0xFF) {
                    return 0;
                }
                if (func_0013E7F0(o, 0)) {
                    o->v214 = 1;
                    func_00140740(9, o);
                }
            } else {
                if (func_0018A9F0(o, 1) == 0xFF) {
                    return 0;
                }
                if (func_0013E7F0(o, 1)) {
                    o->v214 = 1;
                    func_00140740(10, o);
                }
            }
        }
        return 0;
    case 10:
        if (D_01DFBED0.EF4 > 0) {
            func_0016A220(p, 8, 0, 1);
            D_01DFBED0.EF4--;
            return 0;
        }
        D_01DFBED0.EE8 = 0;
        break;
    }
    return 1;
}
