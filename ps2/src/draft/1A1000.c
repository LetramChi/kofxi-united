/* 0x1A1000-0x1A1FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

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
    u64 r : 63;
} B1_1A0F90;
typedef struct {
    u64 fbp : 9;
    u64 r : 55;
} F_1A1380;

extern B1_1A0F90 D_009BE530;
extern FR_1A0F90 D_009BE4C0;
extern FR_1A0F90 D_009BE4D0;
extern F_1A1380 D_009BE6C8;
extern F_1A1380 D_009BE6F0;
extern F_1A1380 D_009BE700;
extern F_1A1380 D_009BE7F0;
extern GT_1A0F90 D_009BE4B0;
extern s32 D_009BD590;
extern s32 D_009BE498;
extern s32 D_009BE4A0;
extern s32 D_009E9478;
extern s32 D_009E9728;
extern s8 D_009BDA58;
extern s8 D_009BDA59;
extern s8 D_009BE690[];
extern s8 D_009E95C0;
extern s8 D_009E95C8;
extern s8 D_009E9738;
extern s8 D_009E9748;
extern s8 D_009E9750;
extern s8 D_009E9758;
extern s8 D_009E9760;
extern s8 D_009E9768;
extern s8 D_009E9770;
extern s8 game_mode;
extern u8 D_009E95D0;
extern u8 D_009E9778;

extern /* the interrupt handler that starts the sound again */ s32 func_001A1520(void);
extern s32 func_001A1AB0(void);
extern s32 func_001A2CA0(void);
extern s32 func_00301FD0();
extern s32 func_0033BA10();
extern s32 func_00341080();
extern void func_00100230(s16, s16, s16, s16);
extern void func_001009E8(void *, s32, s32, s32, s32, s32);
extern void func_00100CD8(void *);
extern void func_00100DC0(void *, s32, s32, s32, s32, s32, s32);
extern void func_00101150(s32, s32);
extern void func_0010CEE0(s32);
extern void func_0014AC70(void);
extern void func_001A10A0(u8);
extern void func_001A1450(void);
extern void func_001A1BF0(void);
extern void func_001A1C70(void);
extern void func_001A77F0(void);
extern void func_001B3F90(s32);
extern void gs_set_mode(void);

/* 0x1A10A0 */
void func_001A10A0(u8 k) {
    func_001009E8(&D_009BE4C0, 0, 0x280, 0x1C0, 0, 0x30);
    D_009BE530.b0 = 0;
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

/* 0x1A1380 */
void gs_set_mode(void) {
    func_00100230(0, 0, 0x50, 1);
    func_00100DC0(D_009BE690, 0, 0x280, 0x1C0, 2, 0x30, 1);
    D_009BE6C8.fbp = 0x8C;
    D_009BE6F0.fbp = 0x8C;
    D_009BE700.fbp = 0x118;
    D_009BE7F0.fbp = 0x118;
    func_001A77F0();
    D_009E95D0 = 1;
    func_0014AC70();
}

/* 0x1A1450 */
void func_001A1450(void) {
    func_00100230(0, 1, 2, 0);
    func_00100DC0(D_009BE690, 0, 0x280, 0x1C0, 1, 0x30, 1);
    D_009BE6C8.fbp = 0x8C;
    D_009BE6F0.fbp = 0x8C;
    D_009BE700.fbp = 0x118;
    D_009BE7F0.fbp = 0x118;
    func_001A77F0();
    D_009E95D0 = 0;
    func_0014AC70();
}

/* 0x1A1520 */
/* the interrupt handler that starts the sound again */
s32 func_001A1520(void) {
    func_001B3F90(0);
    asm { sync.l
 ei
    }
    return 0;
}

/* 0x1A1AB0 */
s32 func_001A1AB0(void) {
    s32 k = (D_009E9478) ? (0) : (func_001A2CA0());
    if (D_009E9728) {
        if (D_009E9728 < 0) {
            D_009E9728++;
        }
        return 0;
    }
    if (k == 1) {
        if ((D_009E9778 == 0) && (D_009E9768 & 1)) {
            D_009E9768 &= ~1;
            D_009E9778 = 1;
        }
    } else if (k == 2) {
        D_009E9768 |= 1;
        if ((D_009E9778 == 0) && (D_009E9768 & 2)) {
            D_009E9768 &= ~2;
            D_009E9778 = 1;
        }
    } else {
        D_009E9768 |= 3;
    }
    if (D_009E9778) {
        func_001A1BF0();
    }
    return 0;
}

/* 0x1A1C70 */
void func_001A1C70(void) {
    game_mode = 0;
    D_009E9738 = 0;
    D_009E9770 = 0;
    D_009E9758 = 0;
    D_009E9750 = 0;
    D_009E9760 = 0;
    D_009BE4A0 = 0;
    D_009BE498 = 0;
    D_009E9748 = 0;
    D_009BD590 = 0;
    D_009E95C0 = 0;
    D_009E95C8 = 0;
    func_00301FD0();
    func_00341080();
    func_0033BA10();
    D_009BDA58 = 0;
    D_009BDA59 = 0;
}
