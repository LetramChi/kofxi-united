/* 0x14C000-0x14CFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 on;
    s8 p[0x413F];
    s32 a;
    s32 b;
    s16 c;
    s8 q[11];
    u8 d;
    s8 r[2];
    s32 e;
    s8 s[0x24];
} V_14CA70;
typedef struct {
    u8 a;
    u8 chr;
    u8 b[30];
} M_14CCB0;
typedef struct {
    s8 p[3];
    u8 last;
    s8 q[6];
    u8 on;
    s8 r[0x141];
    M_14CCB0 m[7];
    s8 t[0x1C];
} T_14CCB0;

extern T_14CCB0 teams[];
extern V_14CA70 D_00415DC0[];
extern s32 D_00415D90;
extern s32 D_008FE4C0;
extern s8 D_0035E058;
extern s8 D_0035E0B0[];
extern s8 D_0035E350;
extern s8 D_003DCF10[];
extern s8 D_0092F340;
extern u8 D_0035E068;
extern u8 D_0035E380[];
extern u8 D_00415D10;
extern u8 D_009BDAF8;
extern u8 D_009BDC9D[][0x248];
extern u8 D_009CB269;
extern u8 D_009CB26A;
extern u8 sides_in_play;

extern s32 func_0014B8A0(s32, s32);
extern s32 func_0014BE50();
extern s32 func_0014C130();
extern s32 func_0014C760();
extern s32 func_001B3FA8();
extern s32 printf(s8 *);
extern u8 func_0014CCB0(void);
extern void func_0014C0C0(u8);
extern void func_0014C6E0(void);
extern void func_0014CA70(u8);
extern void func_0014CAF0(s64);
extern void func_0014CB80(s32);
extern void func_001BA088(s32, s32);

/* 0x14C0C0 */
void func_0014C0C0(u8 arg0) {
    D_0035E058 = arg0;
    if ((D_009CB269 != 0) && (arg0 > 36)) {
        D_00415D90 = *(s32 *)(D_0035E0B0 + ((D_009CB26A & 7) * 4));
    }
    func_001BA088(D_008FE4C0, D_00415D90);
}

/* 0x14C6E0 */
void func_0014C6E0(void) {
    func_0014B8A0(0, 0);
    func_0014BE50();
    func_0014C130();
    if ((func_0014C760() & 0xFF) != 0xE) {
        printf(D_003DCF10);
    }
    if (D_00415D10 != 0) {
        D_00415D10 -= 1;
    }
    func_001B3FA8();
}

/* 0x14CA70 */
void func_0014CA70(u8 i) {
    D_00415DC0[i].on = 0;
    D_00415DC0[i].a = 0;
    D_00415DC0[i].b = 0;
    D_00415DC0[i].c = 0;
    D_00415DC0[i].e = 0;
    D_00415DC0[i].d = 0;
}

/* 0x14CAF0 */
void func_0014CAF0(s64 arg0) {
    u8 temp_a0 = arg0 & 0x3F;
    D_0035E068 = temp_a0;
    temp_a0 = temp_a0[&D_0035E350];
    func_0014CB80(temp_a0 | 0x400);
}

/* 0x14CCB0 */
u8 func_0014CCB0(void) {
    s32 i;
    s32 side = 1;
    u8 a, b, c;
    u8 *p;
    if ((sides_in_play & 3) == 3) {
        for (i = 0; i < 4; i++) {
            if (teams[i].on == 1 && D_009BDAF8 & 1 << i) {
                side = i;
                break;
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (teams[i].on != 1) {
                side = i;
                break;
            }
        }
    }
    p = D_009BDC9D[side];
    a = p[0];
    b = p[32];
    c = p[64];
    if (D_0092F340 == 15 || D_0092F340 == 16) {
        if (a == 0x12 || b == 0x12 || c == 0x12) {
            return 0x25;
        }
        if (a == 8 || b == 8 || c == 8) {
            return 0x29;
        }
    }
    return D_0035E380[p[teams[side].last * 32]];
}
