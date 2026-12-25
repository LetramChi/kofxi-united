/* 0x312000-0x312FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 a;
    s8 *b;
    s32 c;
    s8 *d;
    s32 e;
    s32 f[3];
} B_3122F0;
typedef struct {
    s32 a[0x44];
    u32 z;
    void (*f)(void);
} E_312A30;

extern E_312A30 D_01DA4DF0[];
extern s32 *D_01D50990;
extern s32 D_01D4D920;
extern s32 D_01D4D930;
extern s32 D_01D4D938;
extern s32 D_01DA29E0;
extern s32 D_01DE4378;
extern s8 D_003C08E0[];
extern s8 D_003C08F0[];
extern s8 D_004037D0[];
extern s8 D_00403D78[];
extern s8 D_01DA4380[];
extern s8 D_70000000[];
extern s8 D_70000060[];
extern u8 D_01D4D940;

extern f32 func_003128D0(s32);
extern f32 func_00312900(s32);
extern s32 func_0014E3F0(s32, s32);
extern s32 func_001A3420(s32, s32, s32);
extern s32 func_001A4810(s32);
extern s32 func_002099E0(s8 *, s32);
extern s32 func_0020A3C0();
extern s32 func_0020A400();
extern s32 func_0020A420(s32);
extern s32 func_002736D8(B_3122F0 *, s32, s32, s32, s32);
extern s32 func_00273A80();
extern s32 func_00312100(u8, u8);
extern s32 func_00312C20(s32);
extern s32 func_00343180();
extern s32 task_set_next(s8 *);
extern s8 *syMalloc(s32);
extern void func_00101150(s32, s32);
extern void func_001014C8(void *, s16, s32, s32, s32, s32, s32, s32);
extern void func_001017F0(void *, void *);
extern void func_0010CEE0(s32);
extern void func_001A3DB0(s8 *, void *);
extern void func_00312140(void);
extern void func_003122A0(void);
extern void func_003122F0(void);
extern void func_00312360(void);
extern void func_00312370(void);
extern void func_003123A0(void);
extern void func_003123D0(void);
extern void func_00312410();
extern void func_003125A0(void);
extern void func_00312790(void);
extern void func_00312820();
extern void func_00312930(void);
extern void func_00312A10(s32, s32);
extern void func_00312A30(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32);
extern void func_00312CB0(void);
extern void func_00313590(void);
extern void func_00346930();
extern void func_00347280();
extern void syFree(void *);

/* 0x312100 */
s32 func_00312100(u8 a, u8 b) {
    s32 *p = D_01D50990;
    p += (a * D_01D4D920) + b;
    return (*p) != (-1);
}

/* 0x312140 */
void func_00312140(void) {
    if (D_01D4D938 == D_01D4D920 - 1) {
        D_01D4D938 = 0;
        return;
    }
    D_01D4D938++;
    if (func_00312100(D_01D4D940, D_01D4D938) == 0) {
        D_01D4D938 = 0;
    }
}

/* 0x3122A0 */
void func_003122A0(void) {
    D_01D4D930 = 1;
}

/* 0x3122F0 */
void func_003122F0(void) {
    B_3122F0 b;
    b.a = 1;
    b.d = D_003C08F0;
    b.e = 0x10000;
    b.b = D_003C08E0;
    b.c = 8;
    if (func_002736D8(&b, 0x23, 0, 0, 0)) {
        *(s32 *)1 = 1;
    }
}

/* 0x312360 */
void func_00312360(void) {
    func_0020A3C0();
}

/* 0x312370 */
void func_00312370(void) {
    func_0020A3C0();
    func_0020A420(D_01DE4378);
}

/* 0x3123A0 */
void func_003123A0(void) {
    func_0020A3C0();
    func_0020A400();
}

/* 0x3123D0 */
void func_003123D0(void) {
    func_001A4810(1);
    func_002099E0((s8 *)func_00312360, 1);
    task_set_next((s8 *)func_00312410);
}

/* 0x3125A0 */
void func_003125A0(void) {
    func_00273A80();
    task_set_next((s8 *)func_00347280);
}

/* 0x312790 */
void func_00312790(void) {
    if (func_001A3420(3, 0, 0x2000) != 0) {
        func_0014E3F0(0x126, 0);
        if (func_00343180() != 0) {
            task_set_next((s8 *)func_00346930);
        } else {
            func_001A4810(2);
            D_01DE4378 = 1;
            func_002099E0((s8 *)func_00312370, 1);
            task_set_next((s8 *)func_00312820);
        }
    }
}

/* 0x3128D0 */
f32 func_003128D0(s32 arg0) {
    return *(f32 *)(D_004037D0 + (((s32)(arg0 + 0x7FFF + 0xCA1) % 360) * 4));
}

/* 0x312900 */
f32 func_00312900(s32 arg0) {
    return *(f32 *)(D_004037D0 + (((s32)(arg0 + 0x7FFF + 0xCFB) % 360) * 4));
}

/* 0x312930 */
void func_00312930(void) {
    s8 *p = syMalloc(0x10000);
    func_001A3DB0(D_00403D78, p);
    func_001014C8(D_70000060, 0x3EA0, 8, 0x14, 0, 0, 0x100, 0x100);
    func_0010CEE0(0);
    func_001017F0(D_70000060, p);
    func_00101150(0, 0);
    func_001014C8(D_70000000, 0x3F20, 1, 2, 0, 0, 8, 2);
    func_0010CEE0(0);
    func_001017F0(D_70000000, p + 0x8000);
    func_00101150(0, 0);
    syFree(p);
}

/* 0x312A10 */
void func_00312A10(s32 arg0, s32 arg1) {
    *(s32 *)(D_01DA4380 + (arg0 * 4)) = arg1;
}

/* 0x312A30 */
void func_00312A30(s32 x, s32 y, s32 w, s32 h, s32 a, s32 b, s32 c, s32 d, s32 e, s32 g, s32 k, s32 l, f32 z) {
    E_312A30 *p;
    if (D_01DA29E0 >= 400) {
        *(s32 *)1 = 1;
    }
    p = &D_01DA4DF0[D_01DA29E0++];
    p->z = (u32)(1000.0f * z) + 0x80000000;
    p->a[0] = x;
    p->a[3] = w;
    p->a[4] = h;
    p->a[5] = a;
    p->a[6] = b;
    p->a[7] = c;
    p->a[1] = y;
    p->a[2] = 0;
    p->a[8] = d;
    p->a[9] = e;
    p->a[10] = g;
    p->a[11] = k;
    p->a[12] = l;
    if (g == 0) {
        p->f = func_00312CB0;
    } else {
        p->f = func_00313590;
    }
}

/* 0x312C20 */
s32 func_00312C20(s32 n) {
    if (n == 0x100) {
        return 8;
    }
    if (n == 0x80) {
        return 7;
    }
    if (n == 0x200) {
        return 9;
    }
    if (n == 0x40) {
        return 6;
    }
    if (n == 0x20) {
        return 5;
    }
    if (n == 0x10) {
        return 4;
    }
    if (n == 8) {
        return 2;
    }
    *(s32 *)1 = 1;
}
