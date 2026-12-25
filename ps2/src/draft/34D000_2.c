/* 0x34D000-0x34DFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 name[0x44];
    s8 b[0x42];
    s8 c[0x42];
} R_34D390;
typedef struct {
    s8 name[0x20];
    s8 what[16];
} B_3485E0;
typedef struct {
    s32 a;
    s32 b;
    s8 c[8];
} B_348740;
typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} N_312490;
typedef struct {
    s32 n;
    s8 name[0x20];
    s8 what[8];
} B_34CE40;
typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s8 n[0x44];
    s8 m[0x8C];
    s32 v;
    s8 r[0x29C];
} B_34DCE0;
typedef struct {
    s32 a;
    s32 b;
    s8 c[4];
    s32 v;
    s32 d;
    s8 n[0x40];
} B_34DDD0;

extern R_34D390 *D_003D4090;
extern s32 D_003D40B0;
extern s32 D_009E9478;
extern s32 D_009E95A0;
extern s32 D_009E95A4;
extern s32 D_009E95A8;
extern s32 D_009E95AC;
extern s32 D_01DDEAB0;
extern s32 D_01DDEAB8;
extern s32 D_01DDFE50;
extern s32 D_01DE4370;
extern s32 D_01DE4378;
extern s32 D_01DEDD80;
extern s32 D_01DEDD88;
extern s32 D_01DEDD90;
extern s32 D_01DEDDC0[];
extern s8 D_003D8E30[];
extern s8 D_003D8F60[];
extern s8 D_003D8FD0[];
extern s8 D_003D9050[];
extern s8 D_004050C0[];
extern s8 D_00405200[];
extern s8 D_00405260[];
extern s8 D_00405280[];
extern s8 D_009E9550[];
extern s8 D_01DEDDA0[];
extern u16 D_003D9080;
extern u8 D_009E94F0;
extern u8 D_009E94F8;
extern u8 D_01DE4308;
extern u8 D_01DE4318[];
extern u8 D_01DFBEA8;
extern u8 D_01DFBEA9;
extern u8 D_01DFBEAA;

extern s32 func_001A3420(s32, s32, s32);
extern s32 func_00342EB0(void);
extern s8 *strcpy(s8 *, s8 *);
extern void *memcpy(void *, void *, u32);
extern void *memset(void *, s32, u32);
extern void func_0010F948(s8 *, ...);
extern void func_0014E3F0(s32, s32);
extern void func_001A48C0(s32);
extern void func_002099E0(void (*)(void), s32);
extern void func_0020A460(void);
extern void func_0020A660(s32, s32);
extern void func_0020DDA0(s32, s32, void *);
extern void func_0020DE20(s32, s32, s32, void *);
extern void func_0020E310(void *, void *);
extern void func_0020E370(s32, s32, s32, void *, void *);
extern void func_0020E910(s32, void *, void *);
extern void func_0020FE58(s32, s32, void *, s32);
extern void func_00343580(void (*)(void));
extern void func_00343700(void (*)(void), void (*)(void));
extern void func_00343720(void);
extern void func_00344000(void);
extern void func_00347010(void);
extern void func_00347260(void (*)(void));
extern void func_0034CF10(void);
extern void func_0034D2A0(void);
extern void func_0034D390(void);
extern void func_0034D490(void);
extern void func_0034D5E0(void);
extern void func_0034D650(void);
extern void func_0034D670(void);
extern void func_0034D6C0(void);
extern void func_0034D730(void);
extern void func_0034D7B0(void);
extern void func_0034D820(void);
extern void func_0034D910(void);
extern void func_0034D980(void);
extern void func_0034DBF0(void);
extern void func_0034DCD0(void);
extern void func_0034DCE0(void);
extern void func_0034DDD0(void);
extern void func_0034DF90(void);
extern void func_0034F670(void);
extern void func_00350150(void);
extern void task_set_next(void (*)(void));

/* 0x34D2A0 */
void func_0034D2A0(void) {
    s32 e;
    e = (u16)func_001A3420(3, 0, 0);
    if (e & 0x4000) {
        func_0014E3F0(0x13E, 0);
        func_00343700(func_00347010, func_0034D490);
        func_00343580(func_00343720);
    } else if (e & 0x200) {
        func_0014E3F0(0x125, 0);
        D_01DE4370 = D_01DE4370 == 4 ? 0 : D_01DE4370 + 1;
        task_set_next(func_0034CF10);
    } else if (e & 0x100) {
        func_0014E3F0(0x125, 0);
        D_01DE4370 = D_01DE4370 == 0 ? 4 : D_01DE4370 - 1;
        task_set_next(func_0034CF10);
    }
}

/* 0x34D390 */
void func_0034D390(void) {
    s32 i;
    func_0020A460();
    func_0020E310(D_003D8E30, D_003D8F60);
    func_0020E910(D_01DE4370, D_003D8E30, D_003D8FD0);
    func_0020E370(20, 0, 16, D_003D8E30, D_003D9050);
    func_0020A660(5, 0);
    for (i = 0; i < 20; i++) {
        if (D_003D4090[i].name[0]) {
            func_0020DDA0(0x60, 0x68 + i * 16, D_003D4090[i].b);
            func_0020DE20(9, 0x190, 0x68 + i * 16, D_003D4090[i].c);
        }
    }
}

/* 0x34D5E0 */
void func_0034D5E0(void) {
    B_3485E0 b;
    memset(&b, 0, 0x28);
    memcpy(b.name, D_01DEDDA0, 0x20);
    strcpy(b.what, D_00405200);
    func_0020FE58(D_01DDEAB8, 0x3010, &b, 0x28);
    func_00347260(func_0034D650);
}

/* 0x34D670 */
void func_0034D670(void) {
    s8 b[0x20];
    memcpy(b, D_01DEDDA0, 0x20);
    func_0020FE58(D_01DDEAB8, 0x3520, b, 0x20);
    func_00347260(func_0034D6C0);
}

/* 0x34D6C0 */
void func_0034D6C0(void) {
    s32 *z = (s32 *)(s32)D_01DEDDC0;
    D_01DDEAB0 = z[23];
    D_009E94F8 = z[24];
    D_009E94F0 = z[22];
    if (D_009E94F8 <= 0) {
        D_009E94F8 = 1;
    }
    if (D_009E94F8 >= 100) {
        D_009E94F8 = 99;
    }
    task_set_next(func_0034D730);
}

/* 0x34D730 */
void func_0034D730(void) {
    B_348740 b;
    memset(&b, 0, 16);
    b.a = D_01DEDD88;
    b.b = 0;
    strcpy(b.c, D_004050C0);
    D_01DEDD80 = D_01DEDD88;
    func_0020FE58(D_01DDEAB8, 0x3130, &b, 16);
    func_00347260(func_0034D7B0);
}

/* 0x34D7B0 */
void func_0034D7B0(void) {
    if (D_01DDFE50 <= 2) {
        task_set_next(func_0034D910);
        return;
    }
    D_01DE4378 = 1;
    func_001A48C0(0x21);
    func_002099E0(func_00344000, 1);
    task_set_next(func_0034D820);
}

/* 0x34D910 */
void func_0034D910(void) {
    N_312490 b;
    memset(&b, 0, 16);
    b.c = 0;
    b.a = D_01DEDD80;
    b.b = 2;
    b.d = 6;
    func_0020FE58(D_01DDEAB8, 0x3120, &b, 16);
    func_00347260(func_0034D980);
}

/* 0x34DBF0 */
void func_0034DBF0(void) {
    B_34CE40 b;
    memset(&b, 0, 0x2C);
    b.n = D_01DEDD80;
    memcpy(b.name, D_01DEDDA0, 0x20);
    strcpy(b.what, D_00405200);
    func_0020FE58(D_01DDEAB8, 0x1010, &b, 0x2C);
    if (D_01DDFE50 > 2) {
        if (D_01DFBEA9 && D_01DEDD90) {
            func_00347260(func_0034F670);
        } else {
            func_00347260(func_0034DCE0);
        }
    } else {
        func_00347260(func_0034DCD0);
    }
}

/* 0x34DCE0 */
void func_0034DCE0(void) {
    B_34DCE0 b;
    s32 v;
    u8 k = D_01DEDD90 == 0 ? D_009E94F0 : D_009E94F8;
    memset(&b, 0, 0x37C);
    v = 0;
    v += D_01DFBEAA;
    v <<= 8;
    v += k;
    v <<= 8;
    v += D_01DFBEA9;
    v <<= 8;
    v += D_01DFBEA8;
    b.a = 1;
    b.b = 0;
    b.c = 0;
    D_01DE4308 = D_01DFBEA8;
    b.v = v;
    strcpy(b.n, D_004050C0);
    strcpy(b.m, D_009E9550);
    func_0020FE58(D_01DDEAB8, 0x1110, &b, 0x37C);
    func_00347260(func_00350150);
}

/* 0x34DDD0 */
void func_0034DDD0(void) {
    B_34DDD0 b;
    s32 v;
    if (D_01DEDD90 == 4) {
        D_009E95A8 = 0;
    }
    v = 0;
    v += D_009E95A0;
    v += D_009E95A4;
    v += D_009E95A8;
    v += D_009E95AC;
    func_0010F948(D_00405260, v);
    if (func_00342EB0() == 0) {
        v = 0;
    }
    if (D_01DDFE50 == 2) {
        v = 0;
    }
    memset(&b, 0, 0x54);
    b.a = D_003D40B0;
    b.b = D_01DDFE50;
    memset(b.c, 0, 4);
    b.v = v;
    b.d = D_003D9080;
    memset(b.n, 0, 0x40);
    D_01DE4318[4] = D_01DDFE50;
    memcpy(b.n, D_01DE4318, 10);
    func_0010F948(D_00405280, D_01DE4318[0], D_01DE4318[1], D_01DE4318[2], D_01DE4318[3], D_01DE4318[4], D_01DE4318[5],
                  D_01DE4318[6], D_01DE4318[7], D_01DE4318[8], D_01DE4318[9]);
    D_009E9478 = 0x100000;
    func_0020FE58(D_01DDEAB8, 0x1160, &b, 0x54);
    func_00347260(func_0034DF90);
}
