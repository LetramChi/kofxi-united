/* 0x350000-0x350FFF, part 5: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_003D40B0;
extern s32 D_01DDEAB8;
extern s32 D_01DFBEC0;
extern s8 D_00405300[];
extern s8 D_00405398[];
extern u8 D_009E9490;

extern s32 func_0010F948(s8 *);
extern s32 func_0020FE58(s32, s32, s32 *, s32);
extern s32 func_002ED460(s32 *, s32);
extern s32 func_00347260(s8 *);
extern s32 func_00350C30();
extern s32 memset(s32 *, s32, s32);
extern s32 rand();
extern s32 task_set_next(s32 (*)());
extern void func_00350740(void);
extern void func_003507A0();
extern void func_003508E0(void);
extern void func_00350940();
extern void func_00350BA0(void);

/* 0x350740 */
void func_00350740(void) {
    s32 sp1C;

    memset(&sp1C, 0, 4);
    sp1C = D_003D40B0;
    func_0020FE58(D_01DDEAB8, 0x1150, &sp1C, 4);
    func_0010F948(D_00405300);
    func_00347260((s8 *)func_003507A0);
}

/* 0x3508E0 */
void func_003508E0(void) {
    s32 sp1C;

    memset(&sp1C, 0, 4);
    sp1C = D_003D40B0;
    func_0020FE58(D_01DDEAB8, 0x1210, &sp1C, 4);
    func_00347260((s8 *)func_00350940);
}

/* 0x350BA0 */
void func_00350BA0(void) {
    func_0010F948(D_00405398);
    if (D_009E9490 != 0) {
        task_set_next(func_00350C30);
        func_00350C30();
        return;
    }
    D_01DFBEC0 = rand();
    if (func_002ED460(&D_01DFBEC0, 4) != 0) {
        task_set_next(func_00350C30);
        func_00350C30();
    }
}
