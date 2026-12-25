/* 0x34D000-0x34DFFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} N_312490;
typedef struct {
    s32 a;
    s32 b;
    s8 c[8];
} B_348740;
typedef struct {
    s32 on;
    s32 b;
    s8 name[32];
} R_348830;
typedef struct {
    s32 p[2];
    s32 b;
    s8 name[0x34];
    s32 v40;
    s8 r[0x100];
    s32 v;
    s8 q[0x3C];
} Y_348830;

extern R_348830 *D_003D4068;
extern s32 D_01DDEAB8;
extern s32 D_01DDFE50;
extern s32 D_01DE42C0[];
extern s32 D_01DE4378;
extern s32 D_01DEDD80;
extern s32 D_01DEDD90;
extern s8 D_004050C0[];
extern s8 D_01DEDDC0[];

extern s8 *strcpy(s8 *, s8 *);
extern u16 func_001A3420(s32, s32, s32);
extern void *memset(void *, s32, u32);
extern void func_0014E3F0(s32, s32);
extern void func_002099E0(void (*)(void), s32);
extern void func_0020FE58(s32, s32, void *, s32);
extern void func_00343080(void);
extern void func_00344030(void);
extern void func_00347260(void (*)(void));
extern void func_003487C0(void);
extern void func_0034D820(void);
extern void func_0034D910(void);
extern void func_0034D980(void);
extern void func_0034DB50(void);
extern void task_set_next(void (*)(void));

/* 0x34D820 */
void func_0034D820(void) {
    N_312490 b;
    u16 k = func_001A3420(3, 0, 0);
    if (k & 0xA0) {
        func_0014E3F0(0x125, 0);
        D_01DE4378 = !D_01DE4378;
    }
    if (k & 0x2000) {
        memset(&b, 0, 16);
        b.a = D_01DEDD80;
        b.c = 0;
        b.b = 2;
        b.d = 6;
        if (D_01DE4378) {
            func_0014E3F0(0x13E, 0);
        } else {
            func_0014E3F0(0x126, 0);
            D_01DDFE50 = 0;
        }
        func_002099E0(func_00344030, 1);
        task_set_next(func_0034D910);
    }
}

/* 0x34D980 */
void func_0034D980(void) {
    B_348740 b;
    Y_348830 *y = (Y_348830 *)D_01DEDDC0;
    s32 i, n;
    func_00343080();
    for (i = 0; i < 6; i++) {
        D_01DE42C0[i] = -1;
    }
    n = y->p[1];
    for (i = 0; i < n; i++, y++) {
        s32 k = y->name[0] - '1';
        D_003D4068[k].on = 1;
        D_01DE42C0[k] = y->v;
        D_003D4068[k].b = y->b;
        strcpy(D_003D4068[k].name, y->name);
    }
    if (D_003D4068[D_01DEDD90].on == 0) {
        task_set_next(func_003487C0);
        return;
    }
    memset(&b, 0, 16);
    b.a = D_003D4068[D_01DEDD90].b;
    b.b = D_01DEDD80;
    strcpy(b.c, D_004050C0);
    D_01DEDD80 = D_003D4068[D_01DEDD90].b;
    func_0020FE58(D_01DDEAB8, 0x3130, &b, 16);
    func_00347260(func_0034DB50);
}
