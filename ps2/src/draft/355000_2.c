/* 0x355000-0x355FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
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
    u16 a;
    u16 b;
    s8 c[16];
    s32 x;
    s32 y;
    s8 r[0x22C];
} P_355D50;

extern M_3543F0 D_01DFBED0;
extern P_355D50 D_009BDB74[];
extern T_354ED0 teams[];
extern s32 D_01D4D918;
extern s32 D_01DFBEDC;
extern s32 D_01DFBEF4;
extern u8 D_009E9720;
extern u8 D_01DFBED2;
extern u8 D_01DFBED9;

extern s32 func_00355C40(void);
extern s32 func_00355D50(void);
extern void func_0018A040(s32);

/* 0x355C40 */
s32 func_00355C40(void) {
    switch (D_01DFBED0.ED2) {
    case 0:
        D_01DFBED0.ED9 = 5;
        D_01DFBED0.EF4 = 0;
        D_01DFBED0.ED2++;
        break;
    case 1:
        D_01DFBED0.EE8 = 8;
        func_0018A040(D_009E9720 ^ 1);
        if (teams[D_009E9720].st & 4) {
            D_01DFBED0.EF4++;
            if (D_01DFBED0.EF4 >= 5) {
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

/* 0x355D50 */
s32 func_00355D50(void) {
    switch (D_01DFBED2) {
    case 0:
        D_01DFBED9 = 5;
        D_01DFBEF4 = 0;
        D_01DFBED2++;
        break;
    case 1:
        D_009BDB74[D_009E9720].x = 0x230;
        D_009BDB74[D_009E9720].y = 0xE0;
        func_0018A040(D_009E9720);
        if (D_01DFBEDC & 2) {
            D_01DFBEDC &= ~2;
            D_01DFBEF4++;
            if (D_01DFBEF4 >= 5) {
                return 1;
            }
        }
        if (D_01D4D918 & 0x80 || D_01D4D918 & 0x40000) {
            return 2;
        }
        if (D_009BDB74[D_009E9720].a + D_009BDB74[D_009E9720].b >= 2) {
            return 2;
        }
        break;
    }
    return 0;
}
