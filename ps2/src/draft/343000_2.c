/* 0x343000-0x343FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 n[32];
    u8 on;
    u8 q;
} E_3431F0;
typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s8 d[0x48];
} B_343740;

extern E_3431F0 D_009BECE0[];
extern E_3431F0 D_009BEF90[];
extern f32 D_009BD9C0;
extern s32 D_003D40B0;
extern s32 D_009E9478;
extern s32 D_009E9590;
extern s32 D_009E9598;
extern s32 D_01DDEAB8;
extern s32 D_01DE4348;
extern s32 D_01DEDD90;
extern s32 D_01DFBE9C;
extern s32 D_01DFBEA0;
extern s8 D_01DDFE80[];
extern s8 D_01DE00E0[];
extern s8 D_01DEFDC0[];
extern s8 D_01DFBEA8[];
extern u32 D_01DDFE40;
extern u32 D_01DDFE48;
extern void (*next_task)(void);
extern void *D_003D40A8;

extern s16 func_00343100(void);
extern s8 func_003430A0(void);
extern void *memset(void *, s32, u32);
extern void func_00156350(s32, s32);
extern void func_0020ED00(s32, s32);
extern void func_0020FE58(s32, s32, void *, s32);
extern void func_00220150(s32, s32, s32, s32, s32, s32);
extern void func_00224798(void);
extern void func_00225EF8(s32);
extern void func_002EB928(s32, s32, void *, s32);
extern void func_003431F0(void);
extern void func_00343480(void);
extern void func_003435A0(void);
extern void func_00343650(void);
extern void func_00343720(void);
extern void func_00343740(s32);
extern void task_set_next(void (*)(void));

/* 0x343100 */
s16 func_00343100(void) {
    s32 temp_v1;
    s32 temp_v1_2;

    temp_v1 = D_01DDFE48 + 1;
    D_01DDFE48 = (s32)(1 + D_01DDFE48);
    if (temp_v1 > 180) {
        if (!(func_003430A0())) {
            temp_v1_2 = 1 + (s32)D_01DDFE40;
            D_01DDFE40 = temp_v1_2;
            if (temp_v1_2 > 3) {
                return -1;
            }
            goto block_5;
        }
        D_01DDFE40 = 0;
    block_5:
        D_01DDFE48 = 0;
        goto block_6;
    }
block_6:
    return 0;
}

/* 0x3431F0 */
void func_003431F0(void) {
    s32 i;
    D_009E9478 = 0;
    D_009E9598 = 0;
    D_009E9590 = 0;
    D_01DEDD90 = 0;
    memset(D_003D40A8, 0, 0x44);
    memset(D_01DE00E0, 0, 0x41E0);
    memset(D_01DDFE80, 0, 0x210);
    memset(D_01DFBEA8, 0, 4);
    for (i = 0; i < 20; i++) {
        memset(D_009BEF90[i].n, 0xFF, 0x20);
        D_009BEF90[i].on = 0;
        memset(D_009BECE0[i].n, 0xFF, 0x20);
        D_009BECE0[i].on = 0;
    }
    func_00225EF8(0);
    func_00220150(0, 30, 34, 0, 0, 0);
    func_00224798();
    func_0020ED00(17, 1);
    func_002EB928(2, 2, D_01DEFDC0, 0xA000);
}

/* 0x343480 */
void func_00343480(void) {
    D_01DE4348--;
    if (D_009BD9C0 > 0.0f) {
        D_009BD9C0 -= 0.05f;
        if (D_009BD9C0 < 0.0f) {
            D_009BD9C0 = 0.0f;
        }
    }
    if (D_01DE4348 <= 0) {
        D_009BD9C0 = 0.0f;
        task_set_next(next_task);
    }
}

/* 0x3435A0 */
void func_003435A0(void) {
    D_01DE4348--;
    D_009BD9C0 += 0.05f;
    if (D_009BD9C0 > 1.0f) {
        D_009BD9C0 = 1.0f;
        task_set_next(next_task);
    }
    if (D_01DE4348 < -39) {
        task_set_next(next_task);
    }
}

/* 0x343650 */
void func_00343650(void) {
    D_01DE4348--;
    D_009BD9C0 += 0.01f;
    if (D_009BD9C0 > 1.0f) {
        D_009BD9C0 = 1.0f;
        task_set_next(next_task);
    }
    if (D_01DE4348 < -39) {
        D_01DE4348 = -40;
    }
}

/* 0x343720 */
void func_00343720(void) {
    func_00156350(D_01DFBE9C, D_01DFBEA0);
}

/* 0x343740 */
void func_00343740(s32 n) {
    B_343740 b;
    memset(&b, 0, 0x54);
    b.b = n;
    b.a = D_003D40B0;
    b.c = 1;
    func_0020FE58(D_01DDEAB8, 0x1140, &b, 0x54);
}
