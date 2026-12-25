/* 0x346000-0x346FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s16 D_01DFBE90;
extern s32 D_003D40A8;
extern s32 D_01DE4378;
extern s8 *D_003D40A0;
extern s8 *D_01DDEAB8;
extern s8 *D_01DDEAD0;
extern s8 D_003D4310[];
extern s8 D_003D4420[];
extern s8 D_01DDFF04[];
extern s8 D_01DDFF88[];
extern s8 D_01DE00E0[];
extern s8 D_01DE1158[];
extern s8 D_01DE21D0[];
extern s8 D_01DE3248[];

extern s32 func_00156350(s8 *, s8 *);
extern s32 func_001A48C0(s32);
extern s32 func_002099E0(s8 *, s32);
extern s32 func_0020F2A8(s8 *);
extern s32 func_00221740(s32);
extern s32 func_00221870(s32);
extern s32 func_00221A58(s32);
extern s32 func_00224050(s8 *);
extern s32 func_00346460();
extern s32 task_set_next(s8 *);
extern void func_003123D0();
extern void func_00343FF0();
extern void func_00344000();
extern void func_00346050();
extern void func_00346100(void);
extern void func_00346130(void);
extern void func_00346160(void);
extern void func_00346190(void);
extern void func_003463D0(void);
extern void func_00346420();
extern void func_003464B0(void);
extern void func_00346540(void);
extern void func_00346590();
extern void func_00346600(void);
extern void func_003467A0(void);
extern void func_00346820(void);
extern void func_003468A0(void);
extern void func_003468F0();
extern void func_00346930(void);
extern void func_00346970();
extern void func_003469C0();
extern void func_00346A30(void);
extern void func_00346A70();
extern void func_00346B20(void);
extern void func_00346B70();
extern void func_00347010();
extern void func_00347280();

/* 0x346100 */
void func_00346100(void) {
    D_003D40A0 = D_01DE00E0;
    func_00156350((s8 *)func_00346050, (s8 *)func_00346130);
}

/* 0x346130 */
void func_00346130(void) {
    D_003D40A0 = D_01DE1158;
    func_00156350((s8 *)func_00346050, (s8 *)func_00346160);
}

/* 0x346160 */
void func_00346160(void) {
    D_003D40A0 = D_01DE21D0;
    func_00156350((s8 *)func_00346050, (s8 *)func_00346190);
}

/* 0x346190 */
void func_00346190(void) {
    D_003D40A0 = D_01DE3248;
    func_00156350((s8 *)func_00346050, (s8 *)func_003123D0);
}

/* 0x3463D0 */
void func_003463D0(void) {
    if (func_00221870(D_003D40A8) == 0) {
        func_00346460();
        return;
    }
    task_set_next((s8 *)func_00346420);
}

/* 0x3464B0 */
void func_003464B0(void) {
    func_00224050(D_01DE00E0);
    func_00224050(D_01DE1158);
    func_00224050(D_01DE21D0);
    func_00224050(D_01DE3248);
    if ((u32)(func_00221A58(D_003D40A8) - 7) < 2U) {
        task_set_next((s8 *)func_00346590);
        return;
    }
    func_00221740(D_003D40A8);
    task_set_next((s8 *)func_00346540);
}

/* 0x346540 */
void func_00346540(void) {
    if (func_00221A58(D_003D40A8) == 6) {
        func_00221870(D_003D40A8);
        task_set_next((s8 *)func_00346590);
    }
}

/* 0x346600 */
void func_00346600(void) {
    task_set_next((s8 *)func_00347280);
}

/* 0x3467A0 */
void func_003467A0(void) {
    if (func_0020F2A8(D_01DDFF04) > 0) {
        D_01DDEAB8 = D_01DDFF04;
        D_01DDEAD0 = D_003D4310;
        D_003D40A0 = D_01DE1158;
        func_00156350((s8 *)func_00347010, (s8 *)func_00346820);
        return;
    }
    task_set_next((s8 *)func_00346820);
}

/* 0x346820 */
void func_00346820(void) {
    if (func_0020F2A8(D_01DDFF04) > 0) {
        D_01DDEAB8 = D_01DDFF88;
        D_01DDEAD0 = D_003D4420;
        D_003D40A0 = D_01DE21D0;
        func_00156350((s8 *)func_00347010, (s8 *)func_003469C0);
        return;
    }
    task_set_next((s8 *)func_003469C0);
}

/* 0x3468A0 */
void func_003468A0(void) {
    func_001A48C0(0xD);
    func_002099E0((s8 *)func_00343FF0, 1);
    D_01DFBE90 = 0x3C;
    task_set_next((s8 *)func_003468F0);
}

/* 0x346930 */
void func_00346930(void) {
    func_001A48C0(0x49);
    func_002099E0((s8 *)func_00343FF0, 1);
    task_set_next((s8 *)func_00346970);
}

/* 0x346A30 */
void func_00346A30(void) {
    func_001A48C0(0x20);
    func_002099E0((s8 *)func_00344000, 1);
    D_01DE4378 = 0;
    task_set_next((s8 *)func_00346A70);
}

/* 0x346B20 */
void func_00346B20(void) {
    D_01DE4378 = 1;
    func_001A48C0(0x19);
    func_002099E0((s8 *)func_00344000, 1);
    task_set_next((s8 *)func_00346B70);
}
