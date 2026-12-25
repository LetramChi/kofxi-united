/* 0x14A000-0x14AFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 h;
} X_14AF50;

extern s32 D_0035E0E0[];
extern s32 D_00415D08;
extern s8 *D_00415D48;
extern s8 D_003DCDB8[];
extern s8 D_005072C0[];
extern u16 D_00415CF8;
extern u64 D_00415D50[6];
extern u8 D_00415D80[6];
extern u8 D_009CB26B;

extern /* the end of an interrupt handler: interrupts on again */ void func_0014AC40(void);
extern s32 func_00102000(s8 *);
extern s32 func_0014AA00(u16);
extern s32 func_0014AAF0(void);
extern s32 func_0014AB80(u32);
extern s32 func_001B0348(s32, s32);
extern s32 func_001B1048(s32);
extern s32 func_001B1EB8();
extern s32 func_001E0B60();
extern s32 printf(s8 *);
extern void ADXF_Close(s32);
extern void func_0014A9C0(void);
extern void func_0014AC70(void);
extern void func_0014AC80(void);
extern void func_0014ACB0(u16, void *);
extern void func_0014AF50(void);
extern void func_0014B010(void);
extern void func_001B0A60(s32, s32, void *);
extern void func_001B3F90(s32);

/* 0x14A9C0 */
void func_0014A9C0(void) {
    printf(D_003DCDB8);
    D_00415CF8 += 1;
}

/* 0x14AA00 */
s32 func_0014AA00(u16 k) {
    u8 n;
    if (k == 0x10F || k == 0x110 || k == 0x112 || k == 0x113) {
        n = 0xDC;
    } else {
        n = 0xE6;
    }
    {
        f32 v;
        v = 999.0f;
        v = v / 255.0f;
        v = v * n;
        v = v - D_0035E0E0[D_009CB26B & 7];
        if (v < 0.0f) {
            v = 0.0f;
        }
        return v - 999.0f;
    }
}

/* 0x14AAF0 */
s32 func_0014AAF0(void) {
    f32 v;
    v = 999.0f;
    v = v / 255.0f;
    v = v * 250.0f;
    v = v - D_0035E0E0[D_009CB26B & 7];
    if (v < 0.0f) {
        v = 0.0f;
    }
    return v - 999.0f;
}

/* 0x14AB80 */
s32 func_0014AB80(u32 n) {
    f32 v;
    v = 999.0f;
    v = v / 255.0f;
    v = v * n;
    v = v - D_0035E0E0[D_009CB26B & 7];
    if (v < 0.0f) {
        v = 0.0f;
    }
    return v - 999.0f;
}

/* 0x14AC40 */
/* the end of an interrupt handler: interrupts on again */
void func_0014AC40(void) {
    func_001B3F90(0);
    __asm__ volatile("sync\n ei");
}

/* 0x14AC70 */
void func_0014AC70(void) {
    func_00102000((s8 *)func_0014AC40);
}

/* 0x14AC80 */
void func_0014AC80(void) {
    func_001E0B60();
    func_001B1EB8();
}

/* 0x14ACB0 */
void func_0014ACB0(u16 n, void *to) {
    s32 k;
    D_00415D08 = func_001B0348(0, n);
    k = func_001B1048(D_00415D08) << 11;
    func_001B0A60(D_00415D08, k / 2048, to);
}

/* 0x14AF50 */
void func_0014AF50(void) {
    s32 i;
    if (D_00415D08) {
        ADXF_Close(D_00415D08);
        D_00415D08 = 0;
    }
    D_00415D48 = D_005072C0;
    for (i = 0; i < 6; i++) {
        D_00415D80[i] = 0xFF;
        D_00415D50[i] = (u32)D_00415D48;
    }
    func_0014B010();
}
