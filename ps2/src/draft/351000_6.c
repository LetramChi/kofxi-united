/* 0x351000-0x351FFF, part 6: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s16 D_01DFBE90;
extern s32 D_01DEDD90;
extern s8 *D_003D40A0;
extern s8 *D_01DDEAB8;
extern s8 *D_01DDEAD0;
extern s8 D_003D4420[];
extern s8 D_004054A8[];
extern s8 D_004054B8[];
extern s8 D_004054C0[];
extern s8 D_009E9488;
extern s8 D_009E94B0[];
extern s8 D_009E94B4[];
extern s8 D_009E94D0[];
extern s8 D_009E94D4[];
extern s8 D_009E9530[];
extern s8 D_009E9570[];
extern s8 D_01DDFF88[];
extern s8 D_01DE21D0[];
extern u8 D_009E9490;
extern u8 D_009E94F0;
extern u8 D_009E94F8;
extern u8 D_009E9500;

extern s32 func_0010F948(s8 *, s32);
extern s32 func_001A48A0();
extern s32 func_0020D6C0(s8 *, s8 *);
extern s32 func_0020D850(s8 *, u8);
extern s32 func_002EC430();
extern s32 func_002EDB98(s32);
extern s32 func_002EDBD8();
extern s32 func_002EDBE8(s32);
extern s32 func_00346040();
extern s32 func_00351F90();
extern s32 task_set_next(s8 *);
extern void func_0034DDD0();
extern void func_00351A40(void);
extern void func_00351BB0();
extern void func_00351F20(void);
extern void func_00351FD0(void);
extern void func_00352000();

/* 0x351A40 */
void func_00351A40(void) {
    D_01DFBE90 = 0;
    D_009E9488 = !D_009E9490;
    func_002EDBE8(0x1C20);
    func_0010F948(D_004054A8, func_002EDBD8());
    func_002EDB98(2);
    func_001A48A0();
    func_0020D6C0(D_009E9530, D_009E9570);
    if (D_01DEDD90 != 0) {
        func_0020D6C0(D_009E94D0, D_004054B8);
        func_0020D850(D_009E94D4, D_009E94F8);
        func_0020D6C0(D_009E94B0, D_004054B8);
        func_0020D850(D_009E94B4, D_009E9500);
    } else {
        func_0020D6C0(D_009E94D0, D_004054C0);
        if (((s32)D_009E94F0 > 0) && ((s32)D_009E94F0 < 0x64)) {
            func_0020D850(D_009E94D4, D_009E94F0);
        }
        func_0020D6C0(D_009E94B0, D_004054C0);
        if (((s32)D_009E9500 > 0) && ((s32)D_009E9500 < 0x64)) {
            func_0020D850(D_009E94B4, D_009E9500);
        }
    }
    func_002EC430();
    task_set_next((s8 *)func_00351BB0);
}

/* 0x351F20 */
void func_00351F20(void) {
    if (func_00346040() == 1) {
        D_01DDEAB8 = D_01DDFF88;
        D_01DDEAD0 = D_003D4420;
        D_003D40A0 = D_01DE21D0;
        task_set_next((s8 *)func_0034DDD0);
    }
}

/* 0x351FD0 */
void func_00351FD0(void) {
    func_00351F90();
    task_set_next((s8 *)func_00352000);
}
