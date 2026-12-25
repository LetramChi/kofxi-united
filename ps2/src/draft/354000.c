/* 0x354000-0x354FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[4];
    u16 v;
    s8 b[7];
    u8 c;
} P_3541D0;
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
    s32 x, y;
    s8 p[0x240];
} P_354E20;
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
    u32 st;
    s8 a[20];
    u16 a1;
    u16 b1;
    s8 c[16];
    s32 x;
    s32 y;
    s8 b[0x214];
} P_354F80;

extern M_3543F0 D_01DFBED0;
extern P_354E20 D_009BDB88[];
extern P_354F80 D_009BDB5C[];
extern T_354ED0 teams[];
extern s16 D_01DFBF02;
extern s32 D_01D4D918;
extern s32 D_01DDEA78;
extern s32 D_01DFBEDC;
extern s32 D_01DFBEE4;
extern s32 D_01DFBEF4;
extern s8 D_00405580;
extern s8 D_01DDE818;
extern s8 D_01DDE820;
extern s8 D_01DFBF00;
extern s8 D_01DFBF18;
extern s8 game_mode;
extern u8 D_009E9720;
extern u8 D_01DFBED2;
extern u8 D_01DFBED9;
extern u8 D_01DFBF14;
extern u8 D_01DFBF15;
extern u8 D_01DFBF16;

extern s32 func_003114D0(void);
extern s32 func_00354160(void);
extern s32 func_00354C40(void);
extern s32 func_00354D30(void);
extern s32 func_00354E20(void);
extern s32 func_00354ED0(void);
extern s32 func_00354F80(void);
extern s32 task_set(s32);
extern s8 *func_00155B50(s8 *, s8 *, s32, s32, s8 *);
extern void func_00301FD0(void);
extern void func_0030D680(void);
extern void func_0032FC40(void);
extern void func_00331180();
extern void func_00352240();
extern void func_003540B0(void);
extern void func_003541D0(u8, P_3541D0 *);
extern void func_00354BA0(void);

/* 0x3540B0 */
void func_003540B0(void) {
    s8 *temp_a1;

    func_0032FC40();
    func_00301FD0();
    D_01DDE818 = 0;
    D_01DDE820 = 0x13;
    temp_a1 = FIELD(func_00155B50((s8 *)func_00331180, &D_00405580, 0, 0x34, 0), s8 *, 0x10);
    FIELD(temp_a1, s32, 8) = (s32)D_01DDEA78;
    FIELD(temp_a1, s32, 0x10) = 0x5A;
    FIELD(temp_a1, s32, 0xC) = 1;
    FIELD(temp_a1, s32, 0x10) = 0;
    FIELD(temp_a1, s32, 0x14) = 0;
    func_0030D680();
    game_mode = 7;
    D_01DFBF18 = 1;
    task_set((s32)func_00352240);
}

/* 0x354160 */
s32 func_00354160(void) {
    if (D_01D4D918 & 0x80) {
        return D_009E9720 == func_003114D0() ? 1 : 2;
    }
    if (D_01D4D918 & 0x40000) {
        return 2;
    }
    return 0;
}

/* 0x3541D0 */
void func_003541D0(u8 i, P_3541D0 *p) {
    if (i != D_009E9720) {
        return;
    }
    if (D_01DFBEE4 & 0x200) {
        p->v = 0x29;
        p->c = p->v;
    } else if (D_01DFBEE4 & 0x400) {
        p->v = 0x2A;
        p->c = p->v;
    } else if (D_01DFBEE4 & 0x800) {
        p->v = 0x2C;
        p->c = p->v;
    } else if (D_01DFBEE4 & 0x1000) {
        p->v = 0x2D;
        p->c = p->v;
    } else if (D_01DFBEE4 & 0x100000) {
        p->v = 0x2;
        p->c = p->v;
    } else if (D_01DFBEE4 & 0x800000) {
        p->v = 0x10;
        p->c = p->v;
    }
}

/* 0x354BA0 */
void func_00354BA0(void) {
    switch (D_01DFBED2) {
    case 0:
        D_01DFBF00 = 1;
        D_01DFBF14 = 0xF8;
        D_01DFBED2 += 1;
        break;
    case 1:
        break;
    }
    func_00354160();
}

/* 0x354C40 */
s32 func_00354C40(void) {
    switch (D_01DFBED2) {
    case 0:
        D_01DFBEE4 |= 0x80000;
        D_01DFBEF4 = 0;
        D_01DFBED9 = 10;
        D_01DFBED2++;
        break;
    case 1:
        if (D_01DFBEDC & 0x4000000) {
            D_01DFBEDC &= ~0x4000000;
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

/* 0x354D30 */
s32 func_00354D30(void) {
    switch (D_01DFBED0.ED2) {
    case 0:
        D_01DFBED0.EE8 = 3;
        D_01DFBED0.EE4 |= 0x40;
        D_01DFBED0.EE4 |= 0x80000;
        D_01DFBED0.ED9 = 5;
        D_01DFBED0.EF4 = 0;
        D_01DFBED0.ED2++;
        break;
    case 1:
        if (D_01DFBED0.EDC & 1) {
            D_01DFBED0.EDC &= ~1;
            D_01DFBED0.EF4++;
            if (D_01DFBED0.EF4 >= 5) {
                return 1;
            }
        }
        break;
    }
    if (D_01D4D918 & 0x80 || D_01D4D918 & 0x40000) {
        return 2;
    }
    return 0;
}

/* 0x354E20 */
s32 func_00354E20(void) {
    u8 i = D_009E9720;
    D_009BDB88[i].y = 0xE0;
    D_009BDB88[i].x = 0x230;
    if (D_01D4D918 & 0x80) {
        if (i == func_003114D0()) {
            D_01DFBF02 = 0x20;
            return 1;
        }
        return 2;
    }
    if (D_01D4D918 & 0x40000) {
        return 2;
    }
    return 0;
}

/* 0x354ED0 */
s32 func_00354ED0(void) {
    u8 i = D_009E9720;
    teams[i].y = 0xE0;
    teams[i].x = 0x230;
    if (D_01D4D918 & 0x80) {
        if (i == func_003114D0()) {
            D_01DFBF02 = 0x40;
            return 1;
        }
        return 2;
    }
    if (D_01D4D918 & 0x40000) {
        return 2;
    }
    return 0;
}

/* 0x354F80 */
s32 func_00354F80(void) {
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
        if (D_01DFBEDC & 8) {
            D_01DFBEDC &= ~8;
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
