/* 0x357000-0x357FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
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
    u8 a;
    u8 chr;
    u8 b[30];
} M_14CCB0;
typedef struct {
    s8 p[3];
    u8 last;
    s8 q[0x34];
    s32 x;
    s32 y;
    s8 q2[0x10C];
    M_14CCB0 m[7];
    s8 r[0x1C];
} T_3571F0;

extern M_3543F0 D_01DFBED0;
extern T_3571F0 teams[];
extern s8 D_003D9960[];
extern u16 scene;
extern u8 D_009E9720;

extern s8 *func_0018A040(s32);
extern void func_001847B0(s8 *, s32);
extern void func_00354160(void);
extern void func_003571F0(void);
extern void func_00357EC0(s32);
extern void func_00357F30(s32);

/* 0x3571F0 */
void func_003571F0(void) {
    s8 *o;
    s32 i;
    switch (D_01DFBED0.ED2) {
    case 0:
        D_01DFBED0.ED2++;
        break;
    case 1:
        if (scene == 0x303) {
            D_01DFBED0.ED2++;
        }
        break;
    case 2:
        o = func_0018A040(D_009E9720 ^ 1);
        i = D_009E9720 ^ 1;
        if (teams[i].m[teams[i].last].chr == 4) {
            if (*(u8 *)(o + 0xF7) == 0) {
                func_001847B0(o, 8);
                D_01DFBED0.EE8 = 10;
                D_01DFBED0.EF4 = 2;
            }
        } else if (teams[i].m[teams[i].last].chr == 2) {
            if (*(u8 *)(o + 0xF7) == 0) {
                func_001847B0(o, 0x5000000);
            }
        } else if (*(u8 *)(o + 0xF7) == 0) {
            func_001847B0(o, 2);
            D_01DFBED0.EE8 = 0;
        }
        teams[D_009E9720 ^ 1].x = 0x230;
        teams[D_009E9720 ^ 1].y = 0xE0;
        break;
    }
    func_00354160();
}

/* 0x357F30 */
void func_00357F30(s32 arg0) {
    u32 var_s2;
    s8 *var_s1;

    var_s2 = 0;
    var_s1 = D_003D9960;
    do {
        if ((arg0 & 0xFF) == FIELD(var_s1, u8, 0)) {
            func_00357EC0((s32)FIELD(var_s1, u8, 1));
        }
        var_s2 += 1;
        var_s1 += 2;
    } while (var_s2 < 0xCU);
}
