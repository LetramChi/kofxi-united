/* 0x207000-0x207FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef int __attribute__((mode(TI))) s128_1A0F90;

extern s32 *D_01DC0370;
extern s32 D_009BE688;
extern s32 D_01C09BF8;
extern s32 D_700000C0[];
extern s32 D_700000D0[];
extern s32 D_70000160[];
extern u16 save_unlock_mask;
#ifdef KOFXI_PORT
extern u16 port_unlocked(void);           /* with what the player's options open; the save keeps its own */
#else
#define port_unlocked() save_unlock_mask
#endif
extern u8 D_01DDE818;
extern volatile u8 D_009CB280;

extern s32 func_00206DF0(s32);
extern s32 func_002076F0(s32);
extern void func_00102810(s32, void *);
extern void func_0010CEE0(s32);
extern void func_00204120(void);
extern void func_00204490(void);
extern void func_00204890(void);
extern void func_002076C0(void);
extern void func_00207C70(void);
extern void func_00207CA0(void);
extern void func_00207CF0(s16 *, s16 *, u8, u8, u8, u8);
extern void func_0020A3A0(void);
extern void func_00302D10(void);
extern void func_0030D4F0(void);

/* 0x2076C0 */
void func_002076C0(void) {
    func_00204120();
    func_00206DF0(D_01C09BF8 + 0x824);
}

/* 0x2076F0 */
s32 func_002076F0(s32 arg0) {
    s32 var_a0;
    s32 var_v0;

    var_a0 = arg0;
    if (var_a0 < 0x21) {
        return 1;
    }
    if (var_a0 == 0xFF) {
        return 1;
    }
    if (var_a0 > 40) {
        var_a0 -= 1;
    }
    var_v0 = 1;
    if ((1 << (var_a0 - 0x21)) & (port_unlocked() & 0x3FFF)) {
        return var_v0;
    }
    var_v0 = 0;
    return var_v0;
}

/* 0x207C70 */
void func_00207C70(void) {
    func_00204890();
    func_00204490();
}

/* 0x207CA0 */
void func_00207CA0(void) {
    func_0030D4F0();
    if (D_01DDE818 != 0) {
        func_0020A3A0();
        return;
    }
    func_00302D10();
}

/* 0x207CF0 */
void func_00207CF0(s16 *xs, s16 *ys, u8 r, u8 g, u8 b, u8 a) {
    s32 y;
    D_01DC0370 = D_700000D0;
    ((u64 *)D_01DC0370)[0] = (((u64)0x80264000) << 32) | 0x8001;
    ((u64 *)D_01DC0370)[1] = 0x51515151;
    D_01DC0370 += 4;
    for (y = 0; y < 4; y++) {
        D_01DC0370[0] = r;
        D_01DC0370[1] = g;
        D_01DC0370[2] = b;
        D_01DC0370[3] = a;
        D_01DC0370 += 4;
        D_01DC0370[0] = (xs[y] * 16) + 0x6C00;
        D_01DC0370[1] = (D_009CB280) ? ((((((s32)((ys[y] * 16) + 0x7100)) - 0x8000) * 448) / 480) + 0x8000)
                                     : ((ys[y] * 16) + 0x7100);
        D_01DC0370[2] = 0xFFFFA833;
        D_01DC0370[3] = 0;
        D_01DC0370 += 4;
    }
    *((s128_1A0F90 *)D_700000C0) = 0;
    D_700000C0[0] = 0x10000009;
    *((s128_1A0F90 *)D_70000160) = 0;
    D_70000160[0] = 0x70000000;
    func_0010CEE0(0);
    func_00102810(D_009BE688, D_700000C0);
    while ((*((volatile s32 *)0x1000A000)) & 0x100)
        ;
}
