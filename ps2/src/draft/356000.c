/* 0x356000-0x356FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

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
typedef struct {
    s16 v;
    s8 r[0x246];
} P_3568C0;

extern M_3543F0 D_01DFBED0;
extern P_3568C0 D_009BDCA4[];
extern T_354ED0 teams[];
extern s32 D_009BDA70;
extern s32 D_01D4D918;
extern s32 D_01DFBEDC;
extern s32 D_01DFBEE0;
extern u16 scene;
extern u8 D_003D986B;
extern u8 D_009E9720;
extern u8 D_009E9738;
extern u8 D_01DFBED2;

extern s32 func_003114D0(void);
extern s32 func_00356000(void);
extern s32 func_003561A0(void);
extern s32 func_00356460(void);
extern s32 func_003565F0(void);
extern s32 func_00356800(void);
extern s32 func_003568C0(void);
extern s32 func_00356A50(void);
extern s32 func_00356B80(void);
extern s32 func_00356C20(void);
extern s8 *func_0018A040(s32);
extern void func_0012EFA0(void *, s32, s32);

/* 0x356000 */
s32 func_00356000(void) {
    switch (D_01DFBED0.ED2) {
    case 0:
        D_01DFBED0.EE4 |= 0x100;
        D_01DFBED0.EE4 |= 0x200;
        D_01DFBED0.EFC = D_003D986B;
        D_01DFBED0.F0A = -1;
        D_01DFBED0.ED2++;
        break;
    case 1:
        D_01DFBED0.ED8 = 1;
        D_01DFBED0.ED4 = 600.0f;
        D_01DFBED0.EDA = 12;
        D_01DFBED0.EE4 |= 0x100;
        D_01DFBED0.ED2++;
        break;
    case 2:
        if (D_009E9738 == 0) {
            if (scene == 0x303) {
                D_01DFBED0.ED4 -= 1.0f / 60.0f;
                if (D_01DFBED0.ED4 < 0.0f) {
                    D_01DFBED0.ED4 = 0.0f;
                    return 2;
                }
            }
            if (D_01D4D918 & 0x80) {
                if (D_009E9720 == func_003114D0()) {
                    if (--D_01DFBED0.EDA == 0) {
                        D_01DFBED0.F02 = 0x80;
                        return 1;
                    }
                    return 0;
                }
                return 2;
            }
        }
        break;
    }
    return 0;
}

/* 0x3561A0 */
s32 func_003561A0(void) {
    s32 i;
    switch (D_01DFBED0.ED2) {
    case 0:
        D_01DFBED0.ED2++;
        break;
    case 1:
        i = D_009E9720;
        teams[i].x = 0x230;
        teams[i].y = 0xE0;
        if (D_01DFBED0.EE0 & 0x10000000 || D_01DFBED0.EE0 & 0x20000000) {
            D_01DFBED0.EF4 = teams[i].k;
            D_01DFBED0.EE0 |= 0x10;
            D_01DFBED0.ED2++;
        }
        if (teams[i].a1 + teams[i].b1 >= 2) {
            return 2;
        }
        if (D_01D4D918 & 0x80 || D_01D4D918 & 0x40000) {
            return 2;
        }
        break;
    case 2:
        i = D_009E9720;
        teams[i].x = 0x230;
        teams[i].y = 0xE0;
        if (D_01DFBED0.EF4 < teams[i].k) {
            D_01DFBED0.ED2++;
            if (D_01D4D918 & 0x80 || D_01D4D918 & 0x40000) {
                return 1;
            }
        }
        if (D_01D4D918 & 0x80 || D_01D4D918 & 0x40000) {
            return 2;
        }
        if (teams[i].k == 0) {
            D_01DFBED0.ED2 = 0;
        }
        break;
    case 3:
        if (teams[D_009E9720].k == 0) {
            return 1;
        }
        if (D_01D4D918 & 0x80 || D_01D4D918 & 0x40000) {
            return 1;
        }
        break;
    }
    return 0;
}

/* 0x356460 */
s32 func_00356460(void) {
    s32 i;
    switch (D_01DFBED0.ED2) {
    case 0:
        D_01DFBED0.EE4 |= 0x800000;
        D_01DFBED0.EE4 |= 0x80000000;
        D_01DFBED0.EE8 = 13;
        D_01DFBED0.F0A = 5;
        D_01DFBED0.F14 = 15;
        D_01DFBED0.F0C[D_009E9720 ^ 1] = 0x25;
        D_01DFBED0.F0C[D_009E9720] = 0x38;
        D_01DFBED0.ED2++;
        break;
    case 1:
        i = D_009E9720;
        teams[i].x = 0x230;
        teams[i].y = 0xE0;
        teams[i ^ 1].x = 0x230;
        teams[i ^ 1].y = 0xE0;
        if (D_01D4D918 & 0x80) {
            return i == func_003114D0() ? 1 : 2;
        }
        if (D_01D4D918 & 0x40000) {
            return 2;
        }
        break;
    }
    return 0;
}

/* 0x3565F0 */
s32 func_003565F0(void) {
    s8 *o;
    switch (D_01DFBED0.ED2) {
    case 0:
        D_01DFBED0.F00 = 1;
        D_01DFBED0.ED2++;
        break;
    case 1:
        D_01DFBED0.EE4 |= 0x1000000;
        D_01DFBED0.EE8 |= 1;
        teams[D_009E9720].y = 0xE0;
        D_01DFBED0.EE4 |= 0x40;
        o = func_0018A040(D_009E9720);
        *(s32 *)(o + 0x49C) |= 0x60;
        func_0012EFA0(o + 0x28C, 0, 0x28);
        *(s32 *)(o + 0x49C) |= 0x200;
        if (teams[D_009E9720].k >= 15) {
            D_01DFBED0.ED2++;
            if (D_01D4D918 & 0x80 || D_01D4D918 & 0x40000) {
                return 1;
            }
        } else if (D_01D4D918 & 0x80 || D_01D4D918 & 0x40000) {
            return 2;
        }
        break;
    case 2:
        if (teams[D_009E9720].k == 0) {
            return 1;
        }
        if (D_01D4D918 & 0x80 || D_01D4D918 & 0x40000) {
            return 1;
        }
        break;
    }
    return 0;
}

/* 0x356800 */
s32 func_00356800(void) {
    switch (D_01DFBED0.ED2) {
    case 0:
        D_01DFBED0.F0C[D_009E9720] = 0;
        D_01DFBED0.ED2++;
        break;
    case 1:
        if (D_01D4D918 & 0x80) {
            return D_009E9720 == func_003114D0() ? 1 : 2;
        }
        if (D_01D4D918 & 0x40000) {
            return 2;
        }
        break;
    }
    return 0;
}

/* 0x3568C0 */
s32 func_003568C0(void) {
    switch (D_01DFBED0.ED2) {
    case 0:
        D_01DFBED0.F00 = 1;
        D_01DFBED0.F0A = 10;
        D_01DFBED0.F0C[D_009E9720 ^ 1] = 0x25;
        D_01DFBED0.ED2++;
        break;
    case 1:
        if (D_01D4D918 & 0x80) {
            if (D_009E9720 == func_003114D0()) {
                D_01DFBED0.F02 = 0x1000;
                return 1;
            }
            return 2;
        }
        if (D_01D4D918 & 0x40000) {
            return 2;
        }
        if (D_009E9738 == 0) {
            if ((D_009BDA70 & 15) == 0) {
                D_009BDCA4[D_009E9720 ^ 1].v++;
            }
            if (D_009BDCA4[D_009E9720 ^ 1].v > 0x25) {
                D_009BDCA4[D_009E9720 ^ 1].v = 0x25;
            }
        }
        break;
    }
    return 0;
}

/* 0x356A50 */
s32 func_00356A50(void) {
    switch (D_01DFBED0.ED2) {
    case 0:
        D_01DFBED0.F0A = -1;
        D_01DFBED0.ED8 = 1;
        D_01DFBED0.ED4 = 420.0f;
        D_01DFBED0.EDA = 10;
        D_01DFBED0.ED2++;
        break;
    case 1:
        if (D_009E9738 == 0) {
            if (scene == 0x303) {
                D_01DFBED0.ED4 -= 1.0f / 60.0f;
                if (D_01DFBED0.ED4 < 0.0f) {
                    D_01DFBED0.ED4 = 0.0f;
                    return 2;
                }
            }
            if (D_01D4D918 & 0x80) {
                if (D_009E9720 == func_003114D0()) {
                    if (--D_01DFBED0.EDA == 0) {
                        return 1;
                    }
                    return 0;
                }
                return 2;
            }
        }
        break;
    }
    return 0;
}

/* 0x356B80 */
s32 func_00356B80(void) {
    switch (D_01DFBED0.ED2) {
    case 0:
        D_01DFBED0.F0A = 15;
        D_01DFBED0.F0C[D_009E9720] = 0;
        D_01DFBED0.ED2++;
        break;
    case 1:
        if (D_01D4D918 & 0x80) {
            return 2;
        }
        if (D_01D4D918 & 0x40000) {
            return 1;
        }
        break;
    }
    return 0;
}

/* 0x356C20 */
s32 func_00356C20(void) {
    s32 i;
    switch (D_01DFBED2) {
    case 0:
        D_01DFBED2++;
        break;
    case 1:
        i = D_009E9720;
        teams[i].x = 0x230;
        teams[i].y = 0xE0;
        if (teams[i].st & 8) {
            if (!(D_01DFBEE0 & 0x4000)) {
                D_01DFBEE0 |= 0x2000;
            }
        }
        if (teams[i].st & 0x10 && D_01DFBEE0 & 0x2000) {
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
        i = D_009E9720;
        teams[i].x = 0x230;
        teams[i].y = 0xE0;
        if (D_01DFBEE0 == 0) {
            return 1;
        }
        if (D_01D4D918 & 0x80 || D_01D4D918 & 0x40000) {
            return 1;
        }
        break;
    }
    return 0;
}
