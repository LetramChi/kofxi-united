/* 0x352000-0x352FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
    u8 z;
} R_302AE0;

extern R_302AE0 D_003D9724;
extern R_302AE0 D_003D9730;
extern R_302AE0 D_003D973C;
extern R_302AE0 D_003D976C;
extern f32 D_01DFBF28;
extern s32 D_01DDE7C0;
extern s32 D_01DDE7E0;
extern s32 D_01DDE808;
extern s8 D_003D9660[];
extern s8 D_003D9678[];
extern s8 D_003D9688[];
extern s8 D_003D96A0[];
extern s8 D_003D96C0[];
extern s8 D_003D96E0[];
extern s8 D_00405528[];
extern u32 D_01DDE7C8;
extern u32 D_01DDE7D0;
extern u8 D_009E95D0;
extern u8 D_01DDE810;
extern u8 D_01DDE818;

extern s32 func_00114A18(s8 *, s32, s32, s32, s32, s32);
extern s32 func_00351F90();
extern s32 func_00351FA0();
extern s32 task_set_next(s8 *);
extern void func_0010FEC8(void);
extern void func_00117510(s8 *, s32, s8 *);
extern void func_0011CD60(void);
extern void func_0014AC80(void);
extern void func_00155CA0(void *);
extern void func_00302AE0(R_302AE0 *, s32, s32);
extern void func_00302B40(R_302AE0 *, s32, s32, s32, s32, s32, s32);
extern void func_00302C50(R_302AE0 *, s32, s32, s32);
extern void func_00302F50(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_00352000(void);
extern void func_00352030(void);
extern void func_003520F0(void);
extern void func_00352120(void);
extern void func_00352150(void);
extern void func_00352210(void);
extern void func_00352DC0(void *);
extern void func_00352F40(void *);

/* 0x352000 */
void func_00352000(void) {
    if (func_00351FA0() != 0) {
        task_set_next((s8 *)func_00352030);
    }
}

/* 0x352030 */
void func_00352030(void) {
    while (*(volatile s32 *)0x1000A000 & 0x100) {
    }
    func_0014AC80();
    func_0011CD60();
    while (func_00114A18(D_00405528, 0x4402, 0, 0, 0, 0) < 0) {
    }
    func_0010FEC8();
    if (D_009E95D0) {
        func_00117510(D_003D9660, 3, D_003D9688);
    } else {
        func_00117510(D_003D9660, 3, D_003D9678);
    }
}

/* 0x3520F0 */
void func_003520F0(void) {
    func_00351F90();
    task_set_next((s8 *)func_00352120);
}

/* 0x352120 */
void func_00352120(void) {
    if (func_00351FA0() != 0) {
        task_set_next((s8 *)func_00352150);
    }
}

/* 0x352150 */
void func_00352150(void) {
    while (*(volatile s32 *)0x1000A000 & 0x100) {
    }
    func_0014AC80();
    func_0011CD60();
    while (func_00114A18(D_00405528, 0x4402, 0, 0, 0, 0) < 0) {
    }
    func_0010FEC8();
    if (D_009E95D0) {
        func_00117510(D_003D96A0, 5, D_003D96E0);
    } else {
        func_00117510(D_003D96A0, 5, D_003D96C0);
    }
}

/* 0x352210 */
void func_00352210(void) {
    D_01DDE810 = 0;
    D_01DDE7D0 = 0;
    D_01DDE7C8 = 0;
    D_01DDE7C0 = 1;
    D_01DDE7E0 = 0;
}

/* 0x352DC0 */
void func_00352DC0(void *t) {
    s32 x, y;
    if (!(D_01DDE818 <= 4 || D_01DDE818 == 5)) {
        func_00155CA0(t);
        return;
    }
    if (D_01DDE808 >= 40) {
        func_00302C50(&D_003D9724, 0x1E0, 0x190, -0x57D7);
        func_00302B40(&D_003D9730, 0x200, 0x190, -0x57D7, 0x40, 0x20, 0xFF);
        func_00302C50(&D_003D973C, 0x240, 0x190, -0x57D7);
    } else {
        x = D_01DDE808 % 10 * 48 + 0x40;
        y = D_01DDE808 / 10 * 64 + 0x70;
        if (D_01DDE808 / 10 == 1 || D_01DDE808 / 10 == 3) {
            x += 16;
        }
        func_00302AE0(&D_003D976C, x, y);
    }
}

/* 0x352F40 */
void func_00352F40(void *t) {
    s32 w;
    s32 h;
    s32 yy;
    s32 x;
    s32 y;
    f32 k;
    if (D_01DDE818 <= 2 || D_01DDE818 > 4) {
        func_00155CA0(t);
        return;
    }
    if (D_01DFBF28 >= 0.05f) {
        D_01DFBF28 = D_01DFBF28 - 0.05f;
    } else {
        D_01DDE810 = 2;
        D_01DFBF28 = 0;
    }
    k = 1.0f - D_01DFBF28;
    h = 192.0f * k;
    w = 512.0f * k;
    y = 0xF0 - w / 2;
    yy = y - 16;
    x = 0x140 - h / 2;
    func_00302F50(x, yy, -0x57CD, h, w, 0x20, 0, 0xC0, 0x200, 0xD0, 0, 2, 0x5A);
    func_00302F50(x, yy, -0x57CD, h, w, 0x20, 0, 0xC0, 0x200, 0xFF, 0, 3, 0x5A);
}
