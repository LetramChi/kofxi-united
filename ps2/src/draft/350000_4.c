/* 0x350000-0x350FFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_01DFBEC0;
extern s8 *D_003D40A0;
extern s8 *D_01DDEAB8;
extern s8 *D_01DDEAD0;
extern s8 D_003D4310[];
extern s8 D_003D4530[];
extern s8 D_004053B0[];
extern s8 D_009BDAF8;
extern s8 D_01DDFF04[];
extern s8 D_01DE000C[];
extern s8 D_01DE1158[];
extern s8 D_01DE3248[];
extern s8 D_01DE4318[];
extern s8 D_01DE4328;
extern s8 D_01DE4329;
extern s8 D_01DE4330;
extern s8 game_mode;
extern s8 sides_in_play;
extern u16 D_01DFBE96;
extern u8 D_009E9490;

extern s32 func_0010F948(s8 *, s32);
extern s32 func_00156350(s8 *, s8 *);
extern s32 func_0019F180();
extern s32 func_002ED2F0(s32 *, s32, s8 *, s8 *);
extern s32 func_00346C60();
extern s32 func_00347260(s8 *);
extern s32 func_00350360(u8);
extern s32 memset(s8 *, s32, s32);
extern void func_00347010();
extern void func_00348680();
extern void func_0034D670();
extern void func_00350700(void);
extern void func_003507A0(void);
extern void func_003507E0(void);
extern void func_00350810(void);
extern void func_00350850();
extern void func_00350940(void);
extern void func_00350950(void);
extern void func_003509A0(void);
extern void func_003509E0();
extern void func_00350C30(void);
extern void task_set_next(s8 *);

/* 0x350700 */
void func_00350700(void) {
    D_01DDEAB8 = D_01DDFF04;
    D_01DDEAD0 = D_003D4310;
    D_003D40A0 = D_01DE1158;
    task_set_next((s8 *)func_0034D670);
}

/* 0x3507A0 */
void func_003507A0(void) {
    func_00347260((s8 *)func_00350850);
}

/* 0x3507E0 */
void func_003507E0(void) {
    func_00347260((s8 *)func_00350850);
}

/* 0x350810 */
void func_00350810(void) {
    D_01DDEAB8 = D_01DDFF04;
    D_01DDEAD0 = D_003D4310;
    D_003D40A0 = D_01DE1158;
    task_set_next((s8 *)func_00348680);
}

/* 0x350940 */
void func_00350940(void) {
    func_00347260((s8 *)func_00350950);
}

/* 0x350950 */
void func_00350950(void) {
    D_01DDEAB8 = D_01DDFF04;
    D_01DDEAD0 = D_003D4310;
    D_003D40A0 = D_01DE1158;
    func_00156350((s8 *)func_00347010, (s8 *)func_003509A0);
}

/* 0x3509A0 */
void func_003509A0(void) {
    D_01DDEAB8 = D_01DE000C;
    D_01DDEAD0 = D_003D4530;
    D_003D40A0 = D_01DE3248;
    task_set_next((s8 *)func_003509E0);
}

/* 0x350C30 */
void func_00350C30(void) {
    u8 sp1F;
    s32 sp18;

    if (func_002ED2F0(&D_01DFBEC0, 4, &sp18, &sp1F) != 0) {
        func_0010F948(D_004053B0, D_01DFBEC0);
        memset(D_01DE4318, 0xFF, 0xA);
        D_01DE4330 = 0;
        D_01DE4328 = 0;
        D_01DE4329 = 0;
        game_mode = 0xD;
        func_0019F180();
        sides_in_play = 3;
        D_009BDAF8 = 2;
        func_00350360(D_009E9490);
    }
    D_01DFBE96 = (D_01DFBE96 - 1);
    if (D_01DFBE96 == 0) {
        func_00346C60(9);
    }
}
