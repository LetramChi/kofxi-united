/* 0x344000-0x344FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s16 a;
    u16 old;
    u16 now;
    u16 hit;
    u16 up;
    u16 last;
    s8 p[0x214];
    u16 k;
    u16 n;
    s8 q[0xA];
} I_344040;

extern I_344040 D_009B5A30[];
extern s32 D_003D3F80;
extern s32 D_003D3FC0;
extern s32 D_003D4000;
extern s32 D_003D4040;
extern s32 D_003D4050;
extern s32 D_003D4058;
extern s32 D_009BD9C0;
extern s32 D_009E9478;
extern s32 D_01DE42F8;
extern s32 D_01DE42FC;
extern s32 D_01DE4300;
extern s32 D_01DE4378;
extern s32 D_01DFBE80;
extern s32 D_01DFBEB0;
extern s32 D_01DFBEB4;
extern s32 D_01DFBEB8;
extern s8 D_003D4680[];
extern s8 D_003D4770[];
extern s8 D_003D47F0[];
extern s8 D_003D4860[];
extern s8 D_003D4880[];
extern s8 D_003D49D0[];
extern s8 D_004050A0[];
extern s8 D_009E9738;
extern u16 D_01DFBE90;
extern u8 D_009BDAE0;

extern s32 func_0010CAF0(s32, s32);
extern s32 func_0010CB50();
extern s32 func_00154700();
extern s32 func_00155A10();
extern s32 func_00156350(s8 *, s8 *);
extern s32 func_001A4610(s32);
extern s32 func_001A48C0(s32);
extern s32 func_001A4910();
extern s32 func_001A81E8(s8 *, s32);
extern s32 func_001A8250(s8 *, s32, s32, s32);
extern s32 func_001A82E0(s8 *, s32, s32, s32);
extern s32 func_001A8B30(s32);
extern s32 func_002099E0(s8 *, s32);
extern s32 func_0020A360();
extern s32 func_0020A3C0();
extern s32 func_0020A420(s32);
extern s32 func_0020A460();
extern s32 func_0020A660(s32, s32);
extern s32 func_0020E310(s8 *, s8 *);
extern s32 func_0020E790(s8 *, s8 *, s32);
extern s32 func_0020E910(s32, s8 *, s8 *);
extern s32 func_00300F30();
extern s32 func_00342D00(s32);
extern s32 func_00342D30();
extern s32 func_00343080();
extern s32 func_00343460(s8 *);
extern s32 func_00343510(s8 *);
extern s32 func_00344720(s32, s32, s32);
extern s32 njSetBackColor(s32, s32, s32);
extern s32 task_set_next(s8 *);
extern u16 func_001A3420(s32, s32, s32);
extern u8 func_00342AF0(u8, u8, u16);
extern void func_0014E3F0(s32, s32);
extern void func_00300BB0();
extern void func_00300E50();
extern void func_00300EB0();
extern void func_0032FBA0();
extern void func_00343000(void);
extern void func_003433F0();
extern void func_00343580(void (*)(void));
extern void func_00343630(void (*)(void));
extern void func_00343FF0();
extern void func_00344000(void);
extern void func_00344030(void);
extern void func_00344040(u16, s32);
extern void func_003441D0(void);
extern void func_003441F0(void);
extern void func_00344290(void);
extern void func_00344310(void);
extern void func_00344380(void);
extern void func_003443F0(void);
extern void func_00344530(void);
extern void func_00344550(void);
extern void func_003446D0(s8 *);
extern void func_003447D0(void);
extern void func_00344840(void);
extern void func_003448D0();
extern void func_00344990(void);
extern void func_003449F0(void);
extern void func_00344A30(void);
extern void func_00344A80(void);
extern void func_00344AD0();
extern void func_00344BD0(void);
extern void func_00344C20(void);
extern void func_00344C70();
extern void func_00344CA0(void);
extern void func_00344D10();
extern void func_00345B20();
extern void func_00351FD0(void);
extern void func_003520F0(void);

/* 0x344000 */
void func_00344000(void) {
    func_0020A3C0();
    func_0020A420(D_01DE4378);
}

/* 0x344030 */
void func_00344030(void) {
}

/* 0x344040 */
void func_00344040(u16 k, s32 i) {
    I_344040 *p = &D_009B5A30[i];
    p->old = p->now;
    p->now = k;
    p->hit = p->now & (p->old ^ p->now);
    p->up = p->old & (p->old ^ p->now);
    if (p->hit | p->up) {
        p->k = 0x10;
        p->n = 0;
    }
    if (p->n == 0) {
        p->last = p->now;
    } else {
        p->last = 0;
    }
}

/* 0x3441D0 */
void func_003441D0(void) {
    func_00156350((s8 *)func_00300E50, (s8 *)func_003441F0);
}

/* 0x3441F0 */
void func_003441F0(void) {
    func_0010CAF0(func_0010CB50(), 0x25);
    func_00300F30();
    D_009E9738 = 0;
    func_00155A10();
    D_01DFBEB0 = 0;
    D_01DFBEB4 = 0;
    D_01DFBEB8 = 0;
    njSetBackColor(0, 0, 0);
    D_009E9478 = 1;
    func_001A4610(0);
    func_001A4910();
    D_009BD9C0 = 0;
    task_set_next((s8 *)func_00344310);
}

/* 0x344290 */
void func_00344290(void) {
    D_009E9738 = 0;
    func_00155A10();
    D_01DFBEB0 = 0;
    D_01DFBEB4 = 0;
    D_01DFBEB8 = 0;
    D_009E9478 = 0;
    func_0010CAF0(func_0010CB50(), 0x18);
    func_00154700();
    D_009BD9C0 = 0;
    D_009BDAE0 |= 2;
    task_set_next((s8 *)func_0032FBA0);
}

/* 0x344310 */
void func_00344310(void) {
    D_009E9478 = 1;
    D_01DE4378 = 0;
    func_00342D00(1);
    func_0010CAF0(func_0010CB50(), 0x25);
    func_002099E0((s8 *)func_003433F0, 0);
    func_002099E0((s8 *)func_00344550, 1);
    func_00343510((s8 *)func_003443F0);
}

/* 0x344380 */
void func_00344380(void) {
    D_009E9478 = 1;
    D_01DE4378 = 0;
    func_00342D00(1);
    func_0010CAF0(func_0010CB50(), 0x25);
    func_002099E0((s8 *)func_003433F0, 0);
    func_002099E0((s8 *)func_00344550, 1);
    func_00343460((s8 *)func_003443F0);
}

/* 0x3443F0 */
void func_003443F0(void) {
    u16 k;
    k = func_001A3420(2, 2, 0);
    D_01DE4378 = func_00342AF0(4, D_01DE4378, k);
    k = func_001A3420(2, 0, 0);
    if (k & 0x4000) {
        func_0014E3F0(0x13E, 0);
        func_00343630(func_00344290);
    } else if (k & 0x2000) {
        switch (D_01DE4378) {
        case 0:
            func_0014E3F0(0x126, 0);
            func_00343000();
            func_00343580(func_00344530);
            break;
        case 1:
            func_0014E3F0(0x126, 0);
            func_00343630(func_00351FD0);
            break;
        case 2:
            func_0014E3F0(0x126, 0);
            func_00343630(func_003520F0);
            break;
        case 3:
            func_0014E3F0(0x126, 0);
            func_00343630(func_00344290);
            break;
        }
    }
}

/* 0x344530 */
void func_00344530(void) {
    func_00156350((s8 *)func_00300EB0, (s8 *)func_00300BB0);
}

/* 0x344550 */
void func_00344550(void) {
    s32 temp_s0;

    temp_s0 = func_00342D30();
    func_0020A460();
    func_0020E910(D_01DE4378, D_003D4680, D_003D47F0);
    func_0020E310(D_003D4680, D_003D4770);
    func_0020E790(D_003D4680, D_003D4860, temp_s0);
}

/* 0x3446D0 */
void func_003446D0(s8 *arg0) {
    if (func_0020A360() > 64) {
        FIELD(arg0, s16, 0x7C) = 0x11A;
        FIELD(arg0, s16, 0x7E) = 0x11A;
        FIELD(arg0, u16, 0x80) = 0xFFFF;
    }
}

/* 0x3447D0 */
void func_003447D0(void) {
    func_0020A460();
    func_0020E310(D_003D4880, D_003D49D0);
    func_0020A660(5, 0);
    func_00344720(0x40, 0xC0, D_003D4050);
    func_00344720(0x40, 0x130, D_003D4058);
}

/* 0x344840 */
void func_00344840(void) {
    func_00300F30();
    D_009E9738 = 0;
    func_00155A10();
    D_01DFBEB0 = 0;
    D_01DFBEB4 = 0;
    D_01DFBEB8 = 0;
    njSetBackColor(0, 0, 0);
    func_001A48C0(0x22);
    func_002099E0((s8 *)func_003433F0, 0);
    func_002099E0((s8 *)func_00344000, 1);
    D_01DE4378 = 0;
    task_set_next((s8 *)func_003448D0);
}

/* 0x344990 */
void func_00344990(void) {
    func_001A48C0(0x23);
    func_002099E0((s8 *)func_00343FF0, 1);
    func_00343080();
    D_01DE4378 = 0;
    func_001A8B30(0x1000);
    func_00156350((s8 *)func_00345B20, (s8 *)func_003449F0);
}

/* 0x3449F0 */
void func_003449F0(void) {
    func_001A81E8(D_004050A0, 0);
    func_00156350((s8 *)func_00345B20, (s8 *)func_00344A30);
}

/* 0x344A30 */
void func_00344A30(void) {
    D_01DE42F8 = D_01DFBE80;
    func_001A81E8(D_004050A0, 1);
    func_00156350((s8 *)func_00345B20, (s8 *)func_00344A80);
}

/* 0x344A80 */
void func_00344A80(void) {
    D_01DE42FC = D_01DFBE80;
    func_001A81E8(D_004050A0, 2);
    func_00156350((s8 *)func_00345B20, (s8 *)func_00344AD0);
}

/* 0x344BD0 */
void func_00344BD0(void) {
    func_001A8250(D_004050A0, 1, D_003D3FC0, D_01DE42FC);
    func_00156350((s8 *)func_00345B20, (s8 *)func_00344C20);
}

/* 0x344C20 */
void func_00344C20(void) {
    func_001A8250(D_004050A0, 2, D_003D4000, D_01DE4300);
    func_00156350((s8 *)func_00345B20, (s8 *)func_00344C70);
}

/* 0x344CA0 */
void func_00344CA0(void) {
    func_001A82E0(D_004050A0, 0, D_003D3F80 + (D_01DFBE90 * 0x240) + 0x108, D_003D4040 + (D_01DFBE90 * 0x1340));
    func_00156350((s8 *)func_00345B20, (s8 *)func_00344D10);
}
