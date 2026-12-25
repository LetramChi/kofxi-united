/* 0x14A000-0x14AFFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_00415D00;
extern s32 D_00415D08;
extern s8 D_003DCDD0[];

extern s32 func_001B0348(s32, s32);
extern s32 func_001B1048(s32);
extern s32 func_001B1328(s32);
extern s32 printf(s8 *, ...);
extern u64 func_0014ADF0(u16, void *);
extern void ADXF_Close(s32);
extern void func_001010B8(s32);
extern void func_00101150(s32, s32);
extern void func_001B0A60(s32, s32, void *);
extern void func_001B3FA8(void);
extern void func_001B40F0(void);

/* 0x14ADF0 */
u64 func_0014ADF0(u16 f, void *d) {
    s32 p;
    s32 size;
    s32 r;
    p = func_001B0348(0, f);
    size = func_001B1048(p) * 2048;
    func_001B0A60(p, size / 2048, d);
    func_00101150(0, 0);
    while ((r = func_001B1328(p)) != 3) {
        if (r == 4) {
            ADXF_Close(p);
            printf(D_003DCDD0);
            p = func_001B0348(0, f);
            size = func_001B1048(p) * 2048;
            func_001B0A60(p, size / 2048, d);
            func_00101150(0, 0);
        }
        func_001B3FA8();
        func_001B40F0();
        func_001010B8(0);
    }
    ADXF_Close(p);
    D_00415D08 = 0;
    D_00415D00 = 0;
    return (u32)size;
}
