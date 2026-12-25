/* 0x33C000-0x33CFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
    u8 z;
    s8 p[3];
} R_330D40;
typedef struct {
    s8 id;
    s8 st;
    s16 x;
    s16 y;
    s8 q[2];
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    s32 v1C;
} W_331CA0;
typedef struct {
    s8 a[16];
    W_331CA0 *w;
} K_331CA0;
typedef struct {
    u16 n;
    u16 d[1];
} P1_33C9C0;
typedef struct {
    u16 m;
    u16 n;
    u16 d[1];
} P2_33BB40;
typedef struct {
    u8 st;
    u16 i;
    P1_33C9C0 *a;
    P2_33BB40 *b;
} Q_33C9C0;
typedef struct {
    u8 st;
    u16 i;
    u16 d[0x258];
} L_33C9C0;
typedef struct {
    u16 x;
    u16 y;
    s8 s[0x28];
} X_33C9C0;

extern L_33C9C0 D_009E8B10[];
extern R_330D40 D_003D32FC;
extern R_330D40 D_003D3308;
extern R_330D40 D_003D3314;
extern R_330D40 D_003D3398;
extern X_33C9C0 D_00404A00[];
extern s32 D_01DDE864;
extern s32 D_01DDE8B0;
extern s32 D_01DDE8E0;
extern s32 D_01DDE8E8;
extern s32 D_01DDE8F0;
extern s8 D_003D2F90[][0x20];
extern s8 D_00404E68[];
extern u32 D_01DDE860;
extern u8 D_009E95C0;
extern u8 D_009E9730;
extern u8 D_009E9738;
extern u8 D_01DDE818;

extern void func_00155CA0(K_331CA0 *);
extern void func_00302AE0(R_330D40 *, s32, s32);
extern void func_00302BA0(R_330D40 *, s32, s32, s32);
extern void func_003396F0(s32, s32, s8 *, s32);
extern void func_00339E90(s32, s32, s8);
extern void func_0033BB40(L_33C9C0 *, u8);
extern void func_0033C9C0(K_331CA0 *);

/* 0x33C9C0 */
void func_0033C9C0(K_331CA0 *t) {
    s32 i;
    s32 y, x;
    L_33C9C0 *r = &D_009E8B10[D_009E9730];
    if (D_009E9738 == 0 || D_009E95C0 == 0) {
        func_00155CA0(t);
        return;
    }
    switch (D_01DDE818) {
    case 0:
        return;
    case 1:
        break;
    case 2:
        x = D_00404A00[D_01DDE8F0].x + 0xB4;
        y = D_00404A00[D_01DDE8F0].y;
        func_003396F0(x, y, D_003D2F90[D_01DDE8F0], 0);
        func_00339E90(x + 0x24, y + 0x12, D_01DDE8E8);
        break;
    case 3:
        x = 0xC0;
        y = 0x80;
        func_00302AE0(&D_003D32FC, x, y);
        if (D_01DDE8B0) {
            func_00302BA0(&D_003D3398, 0x160, 0xC0, 0xA0);
        }
        if (D_01DDE864 && D_01DDE860 >= 6) {
            y += D_01DDE864 * 32;
            func_00302AE0(&D_003D3314, 0x180, y);
        } else {
            x += D_01DDE860 * 32;
            y += D_01DDE864 * 32;
            func_00302AE0(&D_003D3308, x, y);
        }
        break;
    case 4:
        func_0033BB40(r, 1);
        return;
    case 9:
        func_00155CA0(t);
        break;
    }
    {
        s8(*p)[0x2C] = (s8(*)[0x2C])D_00404A00;
        X_33C9C0 *q = (X_33C9C0 *)p;
        for (i = 0; i < 9; i++, p++, q++) {
            D_01DDE8E0 = D_01DDE8F0 != i;
            func_003396F0(q->x, q->y, &(*p)[4], D_01DDE8E0);
        }
    }
    func_003396F0(D_00404A00[D_01DDE8F0].x - 0x12, D_00404A00[D_01DDE8F0].y, D_00404E68, 0);
    func_0033BB40(r, 0);
}
