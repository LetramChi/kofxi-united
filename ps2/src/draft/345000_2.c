/* 0x345000-0x345FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s16 D_01DFBE90;
extern s32 D_003D4040;
extern s32 D_003D40A8;
extern s32 D_003D41CC;
extern s32 D_003D41D0;
extern s32 D_01DE4378;
extern s8 D_00405110[];
extern s8 D_01DDEB00[];
extern u16 *D_003D4050;
extern u16 *D_003D4058;

extern s32 func_00156350(s8 *, s8 *);
extern s32 func_001A48C0(s32);
extern s32 func_002099E0(s8 *, s32);
extern s32 func_00345DF0(void);
extern s32 memcpy(s8 *, s32, s32);
extern s32 strcmp(s32, s8 *);
extern s32 task_set_next(s8 *);
extern void func_001A39A0(void);
extern void func_002215D8(s32, void *, s32, s32);
extern void func_00221AF0(s32, s32);
extern void func_00224AE8(s32, s32);
extern void func_003433F0();
extern void func_00343FF0();
extern void func_003445C0();
extern void func_00344840();
extern void func_00344FA0();
extern void func_00345570(void);
extern void func_00345790();
extern void func_00345AE0(void);
extern void func_00345D70(s32 (*)(void), s32, s32, s32);
extern void func_00345DB0(s32 (*)(void), s32, s16, s16, u64);
extern void func_00345E00(void);
extern void func_00345E50(void);
extern void func_00345F70(void);
extern void func_00346C60(s32);

/* 0x345570 */
void func_00345570(void) {
    if (*D_003D4050 == 0xFFFF) {
        D_01DFBE90 = 0x28;
        func_00156350((s8 *)func_00345790, (s8 *)func_00344FA0);
        return;
    }
    if (*D_003D4058 == 0xFFFF) {
        D_01DFBE90 = 0x29;
        func_00156350((s8 *)func_00345790, (s8 *)func_00344FA0);
        return;
    }
    if (strcmp(D_003D4040 + (D_01DE4378 * 0x1340) + 0xF00, D_00405110) != 0) {
        D_01DFBE90 = 0x2A;
        func_00156350((s8 *)func_00345790, (s8 *)func_00344FA0);
        return;
    }
    memcpy(D_01DDEB00, D_003D4040 + (D_01DE4378 * 0x1340), 0x1340);
    task_set_next((s8 *)func_00345E00);
}

/* 0x345AE0 */
void func_00345AE0(void) {
    func_001A48C0(0x31);
    func_002099E0((s8 *)func_00343FF0, 1);
    func_00156350((s8 *)func_003445C0, (s8 *)func_00344840);
}

/* 0x345E00 */
void func_00345E00(void) {
    func_001A48C0(0x12);
    func_002099E0((s8 *)func_003433F0, 0);
    func_002099E0((s8 *)func_00343FF0, 1);
    task_set_next((s8 *)func_00345E50);
}

/* 0x345E50 */
void func_00345E50(void) {
    s32 r = func_00345DF0();
    switch (r) {
    case 0:
    case 8:
    case 7:
        func_001A39A0();
        func_00221AF0(D_003D40A8, 3600);
        func_00224AE8(D_003D40A8, 0);
        func_00345D70(func_00345DF0, r, 3600, 0);
        break;
    case 1:
    case 6:
        func_002215D8(D_003D40A8, D_01DDEB00, D_003D41D0, D_003D41CC);
        func_00345DB0(func_00345DF0, r, 3600, 0, (u32)func_00345F70);
        break;
    case -1:
        func_00346C60(0);
        break;
    }
}
