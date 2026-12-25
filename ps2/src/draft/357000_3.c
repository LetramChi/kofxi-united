/* 0x357000-0x357FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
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

extern M_3543F0 D_01DFBED0;
extern T_354ED0 teams[];
extern s32 D_01D4D918;
extern s32 D_01DFBEE0;
extern s32 D_01DFBEEC;
extern s32 D_01DFBEF4;
extern u16 save_hidden_unlocked;
extern u16 scene;
extern u8 D_009E9720;
extern u8 D_01DFBED2;
extern u8 D_01DFBF15;
extern u8 D_01DFBF16;

extern s32 func_00357690(void);
extern s32 func_003577B0(void);
extern s32 func_00357AE0(void);
extern s32 func_00357EC0(s32);
extern s8 *func_0018A040(s32);
extern void func_0012EFA0(void *, s32, s32);
extern void func_001847B0(s8 *, s32);
extern void func_00354160(void);
extern void func_003579C0(void);
extern void func_00357F90(void);

/* 0x357690 */
s32 func_00357690(void) {
    s32 i;
    switch (D_01DFBED0.ED2) {
    case 0:
        D_01DFBED0.EE4 |= 0x100000;
        D_01DFBED0.EE8 = 9;
        D_01DFBED0.F0A = 2;
        D_01DFBED0.F14 = 15;
        D_01DFBED0.F0C[D_009E9720] = 0;
        D_01DFBED0.ED2++;
        break;
    case 1:
        i = D_009E9720 ^ 1;
        teams[i].x = 0x230;
        teams[i].y = 0xE0;
        if (D_01D4D918 & 0x40000) {
            return 1;
        }
        if (D_01D4D918 & 0x80) {
            return 2;
        }
        break;
    }
    return 0;
}

/* 0x3577B0 */
s32 func_003577B0(void) {
    s8 *o;
    switch (D_01DFBED0.ED2) {
    case 0:
        D_01DFBED0.F00 = 1;
        D_01DFBED0.ED2++;
        break;
    case 1:
        D_01DFBED0.EE4 |= 0x1000000;
        D_01DFBED0.EE8 |= 1;
        D_01DFBED0.EE4 |= 0x40;
        teams[D_009E9720].y = 0xE0;
        o = func_0018A040(D_009E9720);
        *(s32 *)(o + 0x49C) |= 0x60;
        func_0012EFA0(o + 0x28C, 0, 0x28);
        *(s32 *)(o + 0x49C) |= 0x200;
        if (teams[D_009E9720].k >= 20) {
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

/* 0x3579C0 */
void func_003579C0(void) {
    s8 *o;
    s32 i;
    switch (D_01DFBED2) {
    case 0:
        D_01DFBF15 = 7;
        D_01DFBF16 = 7;
        D_01DFBEEC = 2;
        D_01DFBED2++;
        break;
    case 1:
        if (scene != 0x303) {
            return;
        }
        o = func_0018A040(D_009E9720 ^ 1);
        if (*(u8 *)(o + 0xF7) == 0) {
            func_001847B0(o, 0x5000000);
        }
        i = D_009E9720;
        teams[D_009E9720 ^ 1].x = 0x230;
        teams[D_009E9720 ^ 1].y = 0xE0;
        teams[D_009E9720].z = -1;
        break;
    }
    func_00354160();
}

/* 0x357AE0 */
s32 func_00357AE0(void) {
    s32 i;
    switch (D_01DFBED2) {
    case 0:
        D_01DFBEF4 = 0;
        D_01DFBED2++;
        break;
    case 1:
        i = D_009E9720;
        teams[i].x = 0x230;
        teams[i].y = 0xE0;
        if (D_01DFBEE0 & 0x10000000 && D_01DFBEE0 & 0x20000000 && teams[i].k >= 2) {
            D_01DFBEF4 = teams[i].k;
            D_01DFBED2++;
        }
        if (D_01D4D918 & 0x80 || D_01D4D918 & 0x40000) {
            return 2;
        }
        if (teams[i].a1 + teams[i].b1 > 0) {
            return 2;
        }
        break;
    case 2:
        i = D_009E9720;
        teams[i].x = 0x230;
        teams[i].y = 0xE0;
        if (D_01DFBEF4 < teams[i].k) {
            D_01DFBED2++;
            if (D_01D4D918 & 0x80 || D_01D4D918 & 0x40000) {
                return 1;
            }
        }
        if (D_01D4D918 & 0x80 || D_01D4D918 & 0x40000) {
            return 2;
        }
        if (teams[i].k == 0) {
            D_01DFBED2 = 0;
        }
        break;
    case 3:
        i = D_009E9720;
        teams[i].x = 0x230;
        teams[i].y = 0xE0;
        if (teams[i].k == 0) {
            return 1;
        }
        if (D_01D4D918 & 0x80 || D_01D4D918 & 0x40000) {
            return 1;
        }
        break;
    }
    return 0;
}

/* 0x357F90 */
void func_00357F90(void) {
    if ((s32)save_hidden_unlocked >= 5) {
        func_00357EC0(4);
    }
    if ((s32)save_hidden_unlocked >= 0xA) {
        func_00357EC0(1);
    }
    if ((s32)save_hidden_unlocked >= 0xF) {
        func_00357EC0(2);
    }
    if ((s32)save_hidden_unlocked >= 0x14) {
        func_00357EC0(8);
    }
    if ((s32)save_hidden_unlocked >= 0x19) {
        func_00357EC0(0x10);
    }
}
