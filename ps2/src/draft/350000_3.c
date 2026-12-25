/* 0x350000-0x350FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s8 d[0x48];
} B_343740;

extern f32 D_009BD9C0;
extern s32 D_003D40B0;
extern s32 D_009E9478;
extern s32 D_01DDEAB8;
extern s32 D_01DFBEB0;
extern s32 D_01DFBEB4;
extern s32 D_01DFBEB8;
extern s8 D_004052F0[];
extern s8 D_004053C0[];
extern u8 D_009E9738;
extern u8 D_01DFBEA9;

extern s32 func_0010F948(s8 *);
extern s32 func_00346C60(s32);
extern s32 task_set_next(s8 *);
extern void *memset(void *, s32, u32);
extern void func_0014CC60(void);
extern void func_0014D1F0(void);
extern void func_00155A10(void);
extern void func_001A4610(s32);
extern void func_001A4910(void);
extern void func_002099E0(void (*)(void), s32);
extern void func_0020FE58(s32, s32, void *, s32);
extern void func_00300F30(void);
extern void func_003433F0(void);
extern void func_00346F10(void);
extern void func_00347260(void (*)(void));
extern void func_0034E0E0(void);
extern void func_00350470(void);
extern void func_003504B0();
extern void func_003505E0(void);
extern void func_003506E0(void);
extern void func_00350D90(void);
extern void njSetBackColor(s32, s32, s32);

/* 0x350470 */
void func_00350470(void) {
    func_0010F948(D_004052F0);
    D_009E9478 = 0x10000;
    task_set_next((s8 *)func_003504B0);
}

/* 0x3505E0 */
void func_003505E0(void) {
    B_343740 b;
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
    func_001A4910();
    D_009BD9C0 = 0.0f;
    func_002099E0(func_003433F0, 0);
    memset(&b, 0, 0x54);
    b.a = D_003D40B0;
    b.b = 1;
    b.c = 1;
    func_0020FE58(D_01DDEAB8, 0x1140, &b, 0x54);
    if (D_01DFBEA9) {
        func_00347260(func_003506E0);
    } else {
        func_00347260(func_0034E0E0);
    }
}

/* 0x350D90 */
void func_00350D90(void) {
    func_0010F948(D_004053C0);
    func_00346C60(9);
}
