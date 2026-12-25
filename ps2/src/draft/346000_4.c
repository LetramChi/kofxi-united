/* 0x346000-0x346FFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_009BD9C0;
extern s32 D_009E9478;
extern s32 D_01DFBDC8;
extern s32 D_01DFBE90;
extern s32 D_01DFBEB0;
extern s32 D_01DFBEB4;
extern s32 D_01DFBEB8;
extern s8 *D_003D40A8;
extern s8 D_004051A0[];
extern u32 D_009E9590;
extern u32 D_009E9598;
extern u8 D_003D4420[];
extern u8 D_009E9738;
extern u8 D_01DDFF88[];
extern u8 D_01DE00E0[];
extern u8 D_01DE1158[];
extern u8 D_01DE21D0[];
extern u8 D_01DE3248[];
extern void *D_003D40A0;
extern void *D_01DDEAB8;
extern void *D_01DDEAD0;

extern s32 func_0010F948(s8 *, ...);
extern s32 func_001A39A0();
extern s32 func_0020F2A8(void *);
extern s32 func_00224050(void *);
extern s32 func_003430A0(void);
extern s32 task_set_next(s8 *);
extern u32 func_00221A58();
extern void func_0014CC60(void);
extern void func_0014D1F0(void);
extern void func_00154700(void);
extern void func_00155A10(void);
extern void func_00156350(void (*)(void), void (*)(void));
extern void func_001A4610(s32);
extern void func_001A4910(void);
extern void func_002099E0(void (*)(void), s32);
extern void func_0021EDA0(void);
extern void func_002ECCB0(void);
extern void func_00300F30(void);
extern void func_003431D0(void);
extern void func_003433F0(void);
extern void func_00344380();
extern void func_003461C0(void);
extern void func_00346420(void);
extern void func_00346460(void);
extern void func_00346610(void);
extern void func_003468A0(void);
extern void func_00346C20(void);
extern void func_00346C60(s32);
extern void func_00346F10(void);
extern void func_00347010(void);
extern void njSetBackColor(s32, s32, s32);

/* 0x346420 */
void func_00346420(void) {
    u32 temp_v0;

    temp_v0 = func_00221A58(D_003D40A8);
    if ((8 == (s32)temp_v0) || (temp_v0 == 7)) {
        func_00346460();
    }
}

/* 0x346460 */
void func_00346460(void) {
    func_001A39A0();
    task_set_next((s8 *)func_00344380);
}

/* 0x346C60 */
void func_00346C60(s32 a) {
    D_009E9478 = 1;
    func_00154700();
    D_01DFBDC8 = 0;
    func_00300F30();
    D_009E9738 = 0;
    func_00155A10();
    D_01DFBEB0 = 0;
    D_01DFBEB4 = 0;
    D_01DFBEB8 = 0;
    njSetBackColor(0, 0, 0);
    func_00346F10();
    func_0014D1F0();
    func_0014CC60();
    func_001A4610(0);
    func_003431D0();
    func_001A4910();
    D_009BD9C0 = 0;
    func_002099E0(func_003433F0, 0);
    func_0010F948(D_004051A0, a);
    if (a == 0) {
        func_00224050(D_01DE00E0);
        func_00224050(D_01DE1158);
        func_00224050(D_01DE21D0);
        func_00224050(D_01DE3248);
        D_01DFBE90 = 0;
        func_00156350(func_00346C20, func_003461C0);
    } else if (a == 1) {
        func_00224050(D_01DE00E0);
        func_00224050(D_01DE1158);
        func_00224050(D_01DE21D0);
        func_00224050(D_01DE3248);
        D_01DFBE90 = 0;
        func_00156350(func_00346C20, func_003461C0);
    } else if (a == 9) {
        func_0021EDA0();
        func_002ECCB0();
        *((u16 *)(&D_01DFBE90)) = a;
        if (func_003430A0() == 0) {
            if (D_009E9598) {
                D_009E9598--;
            }
            if (D_009E9590 < 10) {
                D_009E9590++;
            }
            func_00156350(func_00346C20, func_003468A0);
            return;
        }
        if (func_0020F2A8(D_01DDFF88) > 0) {
            D_01DDEAB8 = D_01DDFF88;
            D_01DDEAD0 = D_003D4420;
            D_003D40A0 = D_01DE21D0;
            func_00156350(func_00347010, func_003468A0);
        } else {
            func_00156350(func_00346C20, func_003468A0);
        }
        return;
    } else {
        func_0021EDA0();
        *((u16 *)(&D_01DFBE90)) = a;
        func_00156350(func_00346C20, func_00346610);
    }
}
