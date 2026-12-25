/* 0x1A1000-0x1A1FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u64 NLOOP : 15;
    u64 EOP : 1;
    u64 pad16 : 16;
    u64 id : 14;
    u64 PRE : 1;
    u64 PRIM : 11;
    u64 FLG : 2;
    u64 NREG : 4;
    u64 REGS0 : 4;
    u64 REGS1 : 60;
} GT_1A0F90;
typedef int __attribute__((mode(TI))) s128_1A0F90;
typedef struct {
    u64 FBP : 9;
    u64 r : 55;
} FR_1A0F90;
typedef struct {
    u64 b0 : 1;
    u64 b1 : 3;
    u64 b4 : 8;
    u64 r : 52;
} B1_1A11F0;
typedef struct {
    s8 *a;
    s32 b;
    s32 c[3];
} A_1A1550;
typedef struct {
    s8 *a;
    s32 n;
    s32 p;
    s32 sz;
} B_1A1550;
typedef struct {
    u64 FBP : 9;
    u64 r : 55;
} FB_1A1D50;
typedef struct {
    u32 DX : 12;
    u32 DY : 11;
    u32 r : 9;
    u32 r2;
} DI_1A1D50;
typedef struct {
    u64 pm;
    u64 sm;
    FB_1A1D50 fb;
    DI_1A1D50 d;
    u64 bg;
} GD_1A1D50;

extern B1_1A11F0 D_009BE530;
extern FB_1A1D50 D_009BE6F0;
extern FB_1A1D50 D_009BE700;
extern FB_1A1D50 D_009BE7F0;
extern FR_1A0F90 D_009BE4C0;
extern FR_1A0F90 D_009BE4D0;
extern GD_1A1D50 D_009BE690[];
extern GT_1A0F90 D_009BE4B0;
extern s8 D_003DF390[];
extern s8 D_003DF3A0[];
extern s8 D_009BE478;
extern s8 D_009BE480;
extern s8 D_009CB283;
extern s8 D_009CB284;
extern s8 D_009E9778;
extern u8 D_0035E078;
extern u8 D_009BE488;
extern u8 D_009E95D0;

extern s32 func_001265F8(s32);
extern void *memset(void *, s32, u32);
extern void func_001009E8(void *, s32, s32, s32, s32, s32);
extern void func_00100CD8(void *);
extern void func_00101150(s32, s32);
extern void func_00102000(void (*)(void));
extern void func_0010CEE0(s32);
extern void func_0014CC60(void);
extern void func_0014D1F0(void);
extern void func_0019F770(void);
extern void func_001A11F0(u8);
extern void func_001A1520(void);
extern void func_001A1550(void);
extern void func_001A1BF0(void);
extern void func_001A1C70(void);
extern void func_001A1D50(void);
extern void func_001A3130(s32);
extern void func_001A4330(void);
extern void func_001A4B00(void);
extern void func_001B1D28(void);
extern void func_001B3670(s32);
extern void func_001B48C8(s32, s32);
extern void func_001B8198(A_1A1550 *);
extern void func_001B8298(B_1A1550 *);
extern void func_00206490(void);
extern void func_0031F300(void);
extern void func_0032C7D0(void);
extern void gs_setup_mode(void *, s32, s32, s32, s16, s16);

/* 0x1A11F0 */
void func_001A11F0(u8 k) {
    func_001009E8(&D_009BE4C0, 0, 0x280, 0x1C0, 2, 0x30);
    D_009BE530.b0 = 1;
    D_009BE530.b1 = 7;
    D_009BE530.b4 = 0;
    *((s128_1A0F90 *)(&D_009BE4B0)) = 0;
    D_009BE4B0.NLOOP = 8;
    D_009BE4B0.EOP = 1;
    D_009BE4B0.NREG = 1;
    D_009BE4B0.REGS0 = 14;
    if (!k) {
        D_009BE4C0.FBP = 0x8C;
    }
    D_009BE4D0.FBP = 0x118;
    func_0010CEE0(0);
    func_00100CD8(&D_009BE4B0);
    func_00101150(0, 0);
}

/* 0x1A1550 */
void func_001A1550(void) {
    A_1A1550 a;
    B_1A1550 b;
    memset(&a, 0, 0x14);
    a.a = D_003DF390;
    a.b = 0;
    func_001B8198(&a);
    memset(&b, 0, 0x10);
    b.a = D_003DF3A0;
    b.n = 0x20;
    b.sz = (b.n + 1) * 2 + 0x10;
    b.p = func_001265F8(b.sz);
    func_001B8298(&b);
    func_001B3670(0);
    func_00102000(func_001A1520);
    func_001B48C8(2, 14);
    func_001B1D28();
}

/* 0x1A1BF0 */
void func_001A1BF0(void) {
    func_0019F770();
    func_001A4330();
    func_00206490();
    func_001A1C70();
    func_001A3130(0);
    func_001A3130(1);
    func_001A4B00();
    func_0032C7D0();
    func_0031F300();
    func_0014CC60();
    func_0014D1F0();
    D_0035E078 = 0xFF;
    D_009E9778 = 0;
}

/* 0x1A1D50 */
void func_001A1D50(void) {
    if (D_009BE478 != D_009CB283 || D_009BE480 != D_009CB284 || D_009BE488 != D_009E95D0) {
        D_009BE478 = D_009CB283;
        D_009BE480 = D_009CB284;
        D_009BE488 = D_009E95D0;
        if (D_009E95D0) {
            D_009BE690[0].d.DX = D_009CB283 + 0x138;
            D_009BE690[0].d.DY = D_009CB284 + 0x33;
            D_009BE690[1].d.DX = D_009BE690[0].d.DX;
            D_009BE690[1].d.DY = D_009BE690[0].d.DY;
        } else {
            gs_setup_mode(&D_009BE690[0], 0, 0x280, 0x1C0, D_009CB283, D_009CB284);
            gs_setup_mode(&D_009BE690[1], 0, 0x280, 0x1C0, D_009CB283, D_009CB284);
            D_009BE690[1].fb.FBP = 0x8C;
            D_009BE6F0.FBP = 0x8C;
            D_009BE700.FBP = 0x118;
            D_009BE7F0.FBP = 0x118;
        }
    }
}
