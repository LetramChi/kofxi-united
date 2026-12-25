/* 0x355000-0x355FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u32 st;
    s8 a[20];
    u16 a1;
    u16 b1;
    s8 c[16];
    s32 x;
    s32 y;
    s8 b[0x214];
} P_354F80;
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
    s8 p[7];
    u8 k;
    s8 q[4];
    u32 st;
    s8 a[20];
    u16 a1;
    u16 b1;
    s8 c[16];
    s32 x;
    s32 y;
    s8 d[0x11A];
    s16 z;
    s8 e[0xEC];
} T_354ED0;

extern M_3543F0 D_01DFBED0;
extern P_354F80 D_009BDB5C[];
extern T_354ED0 teams[];
extern s16 D_009BDA60;
extern s16 D_009BDA62;
extern s16 D_009BDA64;
extern s32 D_01D4D918;
extern s32 D_01DFBEDC;
extern s32 D_01DFBEE4;
extern s32 D_01DFBEF4;
extern u16 scene;
extern u8 D_009E9720;
extern u8 D_01DFBED2;
extern u8 D_01DFBED9;
extern u8 D_01DFBF15;
extern u8 D_01DFBF16;

extern s32 func_0018A040(s32);
extern s32 func_003114D0(void);
extern s32 func_003550B0(void);
extern s32 func_003551E0(void);
extern s32 func_003552C0(void);
extern s32 func_003553F0(void);
extern s32 func_003555C0(void);
extern s32 func_00355740(void);
extern s32 func_003558B0(void);
extern s32 func_00355A20(void);
extern s32 func_00355B40(void);

/* 0x3550B0 */
s32 func_003550B0(void) {
    s32 i;
    switch (D_01DFBED2) {
    case 0:
        D_01DFBF15 = 7;
        D_01DFBF16 = 4;
        D_01DFBED9 = 10;
        D_01DFBEF4 = 0;
        D_01DFBED2++;
        break;
    case 1:
        i = D_009E9720;
        D_009BDB5C[i].y = 0xE0;
        D_009BDB5C[i].x = 0x230;
        if (D_01DFBEDC & 4) {
            D_01DFBEDC &= ~4;
            D_01DFBEF4++;
            if (D_01DFBEF4 >= 10) {
                return 1;
            }
        }
        if (D_01D4D918 & 0x80 || D_01D4D918 & 0x40000) {
            return 2;
        }
        break;
    }
    return 0;
}

/* 0x3551E0 */
s32 func_003551E0(void) {
    switch (D_01DFBED0.ED2) {
    case 0:
        D_01DFBED0.EE4 |= 0x200000;
        D_01DFBED0.EF4 = 0;
        D_01DFBED0.EDA = 3;
        D_01DFBED0.ED2++;
        break;
    case 1:
        if (D_01D4D918 & 0x80) {
            if (D_009E9720 == func_003114D0()) {
                return --D_01DFBED0.EDA == 0 ? 1 : 0;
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

/* 0x3552C0 */
s32 func_003552C0(void) {
    switch (D_01DFBED0.ED2) {
    case 0:
        D_01DFBED0.F15 = 7;
        D_01DFBED0.F16 = 4;
        D_01DFBED0.EE4 |= 0x400;
        D_01DFBED0.EE4 |= 0x40;
        D_01DFBED0.EE8 = 8;
        D_01DFBED0.F0A = 30;
        D_01DFBED0.F14 = 0x8F;
        D_01DFBED0.F0C[D_009E9720] = 22;
        D_01DFBED0.ED2++;
        break;
    case 1:
        if (scene == 0x303) {
            D_01DFBED0.ED2++;
        }
        break;
    case 2:
        if (D_01D4D918 & 0x40000) {
            D_01DFBED0.F02 = 0x100;
            return 1;
        }
        if (D_01D4D918 & 0x80) {
            return 2;
        }
        break;
    }
    return 0;
}

/* 0x3553F0 */
s32 func_003553F0(void) {
    switch (D_01DFBED0.ED2) {
    case 0:
        D_01DFBED0.ED9 = 5;
        D_01DFBED0.EF4 = 0;
        D_01DFBED0.ED2++;
        break;
    case 1:
        teams[D_009E9720].y = 0xE0;
        teams[D_009E9720].x = 0x230;
        if (func_0018A040(D_009E9720) == 0) {
            return 0;
        }
        if (teams[D_009E9720].st & 0x80) {
            D_01DFBED0.EDC |= 0x10;
            D_01DFBED0.EF4++;
            if (D_01DFBED0.EF4 >= 5) {
                D_01DFBED0.ED2++;
                return 1;
            }
        }
        if (D_01D4D918 & 0x80 || D_01D4D918 & 0x40000) {
            D_01DFBED0.ED2++;
            return 2;
        }
        if (teams[D_009E9720].a1 + teams[D_009E9720].b1 >= 2) {
            D_01DFBED0.ED2++;
            return 2;
        }
        break;
    }
    return 0;
}

/* 0x3555C0 */
s32 func_003555C0(void) {
    s32 i;
    switch (D_01DFBED2) {
    case 0:
        D_01DFBED9 = 5;
        D_01DFBEF4 = 0;
        D_01DFBED2++;
        break;
    case 1:
        i = D_009E9720;
        D_009BDB5C[i].y = 0xE0;
        D_009BDB5C[i].x = 0x230;
        if (D_009BDB5C[i].st & 0x100) {
            D_01DFBEDC |= 0x20;
            D_01DFBEF4++;
            if (D_01DFBEF4 >= 5) {
                D_01DFBED2++;
                return 1;
            }
        }
        if (D_01D4D918 & 0x80 || D_01D4D918 & 0x40000) {
            D_01DFBED2++;
            return 2;
        }
        if (D_009BDB5C[i].a1 + D_009BDB5C[i].b1 >= 2) {
            D_01DFBED2++;
            return 2;
        }
        break;
    }
    return 0;
}

/* 0x355740 */
s32 func_00355740(void) {
    s32 i;
    switch (D_01DFBED2) {
    case 0:
        D_01DFBED2++;
        break;
    case 1:
        i = D_009E9720;
        teams[i].y = 0xE0;
        teams[i].x = 0x230;
        if (teams[i].st & 8) {
            D_01DFBEDC |= 0x2000;
            D_01DFBED2++;
            if (D_01D4D918 & 0x80 || D_01D4D918 & 0x40000) {
                return 1;
            }
        }
        if (D_01D4D918 & 0x80 || D_01D4D918 & 0x40000) {
            return 2;
        }
        break;
    case 2:
        if (D_01DFBEDC == 0) {
            return 1;
        }
        if (D_01D4D918 & 0x80 || D_01D4D918 & 0x40000) {
            return 1;
        }
        break;
    }
    return 0;
}

/* 0x3558B0 */
s32 func_003558B0(void) {
    s32 i;
    switch (D_01DFBED2) {
    case 0:
        D_01DFBED2++;
        break;
    case 1:
        i = D_009E9720;
        teams[i].y = 0xE0;
        teams[i].x = 0x230;
        if (teams[i].st & 16) {
            D_01DFBEDC |= 0x4000;
            D_01DFBED2++;
            if (D_01D4D918 & 0x80 || D_01D4D918 & 0x40000) {
                return 1;
            }
        }
        if (D_01D4D918 & 0x80 || D_01D4D918 & 0x40000) {
            return 2;
        }
        break;
    case 2:
        if (D_01DFBEDC == 0) {
            return 1;
        }
        if (D_01D4D918 & 0x80 || D_01D4D918 & 0x40000) {
            return 1;
        }
        break;
    }
    return 0;
}

/* 0x355A20 */
s32 func_00355A20(void) {
    switch (D_01DFBED0.ED2) {
    case 0:
        D_01DFBED0.EE4 |= 0x1000;
        D_01DFBED0.EE4 |= 0x40;
        D_01DFBED0.EE8 = 8;
        D_01DFBED0.F14 = 0x8F;
        D_01DFBED0.ED9 = 10;
        D_01DFBED0.ED2++;
        break;
    case 1:
        if (D_01DFBED0.EDC & 0x10000) {
            D_01DFBED0.EDC &= ~0x10000;
            D_01DFBED0.EF4++;
            if (D_01DFBED0.EF4 >= 10) {
                D_01DFBED0.F02 = 0x800;
                D_01DFBED0.ED2 = 0xFF;
                return 1;
            }
        }
        if (D_01D4D918 & 0x80 || D_01D4D918 & 0x40000) {
            return 2;
        }
        break;
    }
    return 0;
}

/* 0x355B40 */
s32 func_00355B40(void) {
    switch (D_01DFBED2) {
    case 0:
        D_01DFBF15 = 6;
        D_01DFBF16 = 5;
        D_01DFBED2++;
        break;
    case 1:
        D_009BDA60 = 99;
        D_009BDA64 = 90;
        D_009BDA62 = 90;
        D_01DFBED2++;
        break;
    case 2:
        D_01DFBEE4 |= 0x8000;
        if (D_01D4D918 & 0x40000) {
            return D_009E9720 == func_003114D0() ? 1 : 2;
        }
        if (D_01D4D918 & 0x80) {
            return 2;
        }
        break;
    }
    return 0;
}
