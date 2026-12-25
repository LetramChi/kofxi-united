/* 0x350000-0x350FFF, part 6: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_003D40A0;
extern s32 D_003D40A8;
extern s32 D_003D4630;
extern s32 D_009E9478;
extern s8 D_003D4530[];
extern s8 D_003D4640[][32];
extern s8 D_00405360[];
extern s8 D_00405370[];
extern s8 D_01C0A020[];
extern s8 D_01DDFE58[];
extern s8 D_01DDFE60[];
extern u16 D_01DFBE96;
extern u8 D_009E9490;

extern s32 func_0010F948(s8 *, ...);
extern s32 func_0012A0F8(s8 *);
extern s32 func_00221A58(s32);
extern s32 func_002245E8(s32);
extern s32 func_002EDA40(void *, void *);
extern void func_002EBE08(s32, void *, s32, s8, s8 *, s32, s32, s32);
extern void func_002F1618(void *);
extern void func_003509E0(void);
extern void func_00350AF0(void);
extern void task_set_next(void (*)(void));

/* 0x3509E0 */
void func_003509E0(void) {
    u8 i;
    s32 n;
    if (func_00221A58(D_003D40A8) == 4) {
        func_0010F948(D_00405360, func_002EDA40(D_01DDFE60, D_01DDFE58));
        func_0010F948(D_00405370, func_002245E8(D_003D40A0));
        D_009E9478 = 0x1000000;
        func_002F1618(D_01C0A020);
        i = D_009E9490;
        n = func_0012A0F8(D_003D4640[i]);
        func_002EBE08(D_003D40A0, D_003D4530, D_003D4630, i, D_003D4640[i], n, 0, 9999);
        D_01DFBE96 = 1200;
        task_set_next(func_00350AF0);
    }
}
