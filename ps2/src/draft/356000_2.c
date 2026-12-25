/* 0x356000-0x356FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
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
    s8 a[0x28C];
    s8 v[0x210];
    s32 f;
    s8 c[0x50];
    u8 g;
} O_356E10;

extern M_3543F0 D_01DFBED0;
extern T_3543F0 teams[];
extern s16 D_01DFBF02;
extern s32 D_01D4D918;
extern u8 D_009E9720;

extern O_356E10 *func_0018A040(u8);
extern s32 func_003114D0(void);
extern s32 func_00354160(void);
extern s32 func_00356E10(void);
extern s32 func_00356EC0(void);
extern void func_0012EFA0(void *, s32, s32);

/* 0x356E10 */
s32 func_00356E10(void) {
    O_356E10 *o;
    switch (D_01DFBED0.ED2) {
    case 0:
        D_01DFBED0.ED2++;
        break;
    case 1:
        D_01DFBED0.EE8 = 5;
        D_01DFBED0.EE4 |= 0x80;
        D_01DFBED0.EE4 |= 0x20000;
        D_01DFBED0.EE4 |= 0x2000000;
        o = func_0018A040(D_009E9720);
        if (!o) {
            return 0;
        }
        o->f |= 0x80;
        func_0012EFA0(o->v, 0, 0x28);
        break;
    }
    return func_00354160();
}

/* 0x356EC0 */
s32 func_00356EC0(void) {
    O_356E10 *o;
    switch (D_01DFBED0.ED2) {
    case 0:
        D_01DFBED0.EE8 = 6;
        D_01DFBED0.EE4 |= 0x80;
        D_01DFBED0.EE4 |= 0x20000;
        D_01DFBED0.EE4 |= 0x2000000;
        D_01DFBED0.ED2 += 1;
        break;
    case 1:
        (*(D_009E9720 + teams)).x = 0x230;
        (*(teams + D_009E9720)).y = 0xE0;
        teams[D_009E9720 ^ 1].x = 0x230;
        teams[D_009E9720 ^ 1].y = 0xE0;
        o = func_0018A040(D_009E9720);
        if (!o) {
            return;
        }
        o->f |= 0x80;
        func_0012EFA0(o->v, 0, 0x28);
        if (D_01D4D918 & 0x80) {
            if (func_003114D0() == D_009E9720) {
                D_01DFBF02 = 0x2000;
                return 1;
            }
            return 2;
        }
        if (D_01D4D918 & 0x40000) {
            return 2;
        }
        break;
    }
    return 0;
}
