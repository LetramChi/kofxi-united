/* 0x134000-0x134FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s8 D_003DC5A8;
extern s8 D_003DC5D8[];
extern s8 D_004158B8;
extern s8 D_004158C0;
extern u16 scene;
extern u8 D_009CB286;
extern u8 game_mode;

extern s32 func_001347F0(void);
extern s32 func_00134970();
extern s32 func_00156340(s32);
extern s32 func_00156390(s32);
extern s8 *func_00155B50(s8 *, s8 *, s32, s32, s8 *);
extern void func_00130800(void);
extern void func_00134660(void);
extern void func_00134850(s32, s32);
extern void func_00134930();
extern void func_001354A0();
extern void func_0014D1F0(void);
extern void func_001558C0(void);
extern void func_00155A10(void);
extern void func_00155DA0(s8 *, s8 *);
extern void func_00197F80(void);
extern void func_001A0530(u16);
extern void func_001A0D40(s32, s32);
extern void func_0030D750();

/* 0x1347F0 */
s32 func_001347F0(void) {
    if (scene == 0x102) {
        return 0;
    }
    if (game_mode == 14) {
        return 0;
    }
    if (game_mode == 13) {
        return 0;
    }
    return D_009CB286 == 2;
}

/* 0x134850 */
void func_00134850(s32 arg0, s32 arg1) {
    func_001A0D40(arg0, arg1);
    func_001558C0();
    func_00155A10();
    func_0014D1F0();
    func_00197F80();
    D_004158C0 = 0;
    D_004158B8 = 0;
    if (func_001347F0() != 0) {
        func_00134970();
        func_00155DA0((s8 *)func_0030D750, (s8 *)arg0);
        return;
    }
    func_00155B50((s8 *)func_001354A0, &D_003DC5A8, 9, 4, 0);
    func_001A0530(0x302U);
    func_00130800();
    func_00134660();
    func_00156390((s32)D_003DC5D8);
    func_00156340((s32)func_0030D750);
    func_00155DA0((s8 *)func_00134930, (s8 *)arg0);
}
