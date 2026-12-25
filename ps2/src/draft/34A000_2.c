/* 0x34A000-0x34AFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 a;
    s8 n[0x20];
    s32 v;
    s32 d;
} B_34A990;

extern s16 D_01DFBE96;
extern s32 D_01DDEAB8;
extern s32 D_01DE4378;
extern s8 D_003D7680[];
extern s8 D_01DEDDA0[];
extern u16 D_01DFBE90;
extern u32 D_01DFBE80;
extern u8 D_009BECE0[][0x22];
extern u8 D_009BEF90[][0x22];

extern s32 func_0014E3F0(s32, s32, s32);
extern s32 func_001A48C0(s32, s32, s32);
extern s32 func_002099E0(s8 *, s32);
extern s32 func_003429B0(void *, void *);
extern s32 task_set_next(s8 *);
extern u16 func_001A3420(u8, s32, s32);
extern u16 func_00342A40(s32, u8, s32);
extern u8 func_0034A4E0(void *);
extern void *memcpy(void *, void *, u32);
extern void func_0020FE58(s32, s32, void *, s32);
extern void func_00343580(s32);
extern void func_00344000();
extern void func_00347260(void (*)(void));
extern void func_00349200();
extern void func_0034A160(void);
extern void func_0034A1C0();
extern void func_0034A990(void);
extern void func_0034AA00(void);
extern void func_0034ABE0(void);
extern void func_0034ACB0(void);

/* 0x34A160 */
void func_0034A160(void) {
    s32 temp_a2;

    temp_a2 = D_01DE4378;
    D_01DFBE96 = (s16)temp_a2;
    D_01DE4378 = 1;
    func_001A48C0(0x44, 1, temp_a2);
    func_002099E0((s8 *)func_00344000, 1);
    task_set_next((s8 *)func_0034A1C0);
}

/* 0x34A4E0 */
u8 func_0034A4E0(void *a) {
    s32 i;
    u8 r = 0;
    for (i = 0; i < 20; i++) {
        if (func_003429B0(a, D_009BEF90[i]) == 0) {
            r |= 1;
            break;
        }
    }
    for (i = 0; i < 20; i++) {
        if (func_003429B0(a, D_009BECE0[i]) == 0) {
            r |= 2;
            break;
        }
    }
    return r;
}

/* 0x34A990 */
void func_0034A990(void) {
    B_34A990 b;
    b.d = 5;
    b.a = 0;
    b.v = D_01DFBE90 * 5;
    memcpy(b.n, D_01DEDDA0, 0x20);
    func_0020FE58(D_01DDEAB8, 0x3540, &b, 0x2C);
    func_00347260(func_0034AA00);
}

/* 0x34ABE0 */
void func_0034ABE0(void) {
    u16 temp_a1;
    s32 temp_a2;
    s32 temp_s0;

    temp_s0 = func_001A3420(3U, 2, 0) & 0xFFFF;
    temp_a1 = temp_s0 & 0xFFFF;
    temp_a2 = func_00342A40((s32)D_003D7680, D_01DE4378, temp_s0) & 0xFF;
    D_01DE4378 = temp_a2;
    if (temp_a1 & 0x4000) {
        D_01DE4378 = 0;
        func_0014E3F0(0x13E, 0, temp_a2);
        func_00343580((s32)func_00349200);
        return;
    }
    if ((temp_a1 & 0x2000) && ((u32)(temp_a2 % 20) < (u32)D_01DFBE80)) {
        func_0014E3F0(0x126, 0, temp_a2);
        func_0034ACB0();
    }
}
