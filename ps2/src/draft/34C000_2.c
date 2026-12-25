/* 0x34C000-0x34CFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} N_312490;
typedef struct {
    s8 p[16];
    s8 d[0x64];
} Z_34C350;
typedef struct {
    s32 a;
    s32 on;
    s8 q[0x40];
    s8 t1[0x20];
    s8 t2[0x20];
    s8 t3[0x20];
    s8 t4[0x20];
} Z_34C5D0;
typedef struct {
    s32 a;
    s32 n;
    s8 q[8];
    s8 d[1];
} J_34CB30;
typedef struct {
    s32 a;
    s32 b;
    s32 c;
} PG_33F2C0;

extern Z_34C350 D_01DEDDC0[];
extern Z_34C5D0 *D_003D4080;
extern s32 D_01DDEAB8;
extern s32 D_01DE4370;
extern s32 D_01DE4378;
extern s32 D_01DEDD80;
extern s8 D_003D7EC0[];
extern s8 D_003D8700[];
extern s8 D_003D8940[];
extern s8 D_003D89E0[];
extern s8 D_003D8A30[];
extern s8 D_003D8A60[];
extern u16 D_01DFBE90;
extern u16 D_01DFBE92;
extern u8 D_00405230[];

extern s32 func_001A3420(s32, s32, s32);
extern void *memset(void *, s32, u32);
extern void func_0014E3F0(s32, s32);
extern void func_0020A460(void);
extern void func_0020A660(s32, s32);
extern void func_0020DDA0(s32, s32, void *);
extern void func_0020DE20(s32, s32, s32, void *);
extern void func_0020E140(s32, void *, void *, s32, s32);
extern void func_0020E310(void *, void *);
extern void func_0020E370(s32, s32, s32, void *, void *);
extern void func_0020E910(s32, void *, void *);
extern void func_0020FE58(s32, s32, void *, s32);
extern void func_00343080(void);
extern void func_00343580(void (*)(void));
extern void func_00347260(void (*)(void));
extern void func_0034B3A0(void);
extern void func_0034BC30(s32, s8 *);
extern void func_0034BDE0(s32, s8 *);
extern void func_0034C2C0(void);
extern void func_0034C350(void);
extern void func_0034C450(void);
extern void func_0034C4E0(void);
extern void func_0034C5D0(void);
extern void func_0034C750(s32, void *);
extern void func_0034C8C0(void);
extern void func_0034C940(void);
extern void func_0034C9F0(void);
extern void func_0034CA50(void);
extern void func_0034CB30(void);
extern void func_0034CB90(void);
extern void func_0034CF10(void);
extern void func_0034CF90(void);
extern void task_set_next(void (*)(void));

/* 0x34C2C0 */
void func_0034C2C0(void) {
    N_312490 b;
    func_00343080();
    b.a = D_01DEDD80;
    b.b = D_00405230[D_01DFBE90];
    b.c = D_01DFBE92 * 20;
    b.d = 10;
    func_0020FE58(D_01DDEAB8, 0x3530, &b, 16);
    func_00347260(func_0034C350);
}

/* 0x34C350 */
void func_0034C350(void) {
    N_312490 b;
    s32 i;
    Z_34C350 *z = D_01DEDDC0;
    if (D_01DFBE90 == 1) {
        for (i = 0; i < 10; i++, z++) {
            func_0034BDE0(i, z->d);
        }
    } else {
        for (i = 0; i < 10; i++, z++) {
            func_0034BC30(i, z->d);
        }
    }
    b.a = D_01DEDD80;
    b.b = D_00405230[D_01DFBE90];
    b.c = D_01DFBE92 * 20 + 10;
    b.d = 10;
    func_0020FE58(D_01DDEAB8, 0x3530, &b, 16);
    func_00347260(func_0034C450);
}

/* 0x34C4E0 */
void func_0034C4E0(void) {
    s32 n = D_01DFBE92;
    u16 e = func_001A3420(3, 2, 0);
    if (e & 0x4000) {
        func_0014E3F0(0x13E, 0);
        func_00343580(func_0034B3A0);
        D_01DE4378 = D_01DFBE90;
    } else if (e & 0x200) {
        func_0014E3F0(0x125, 0);
        D_01DFBE92 = n < 4 ? n + 1 : 0;
        task_set_next(func_0034C2C0);
    } else if (e & 0x100) {
        func_0014E3F0(0x125, 0);
        D_01DFBE92 = n != 0 ? n - 1 : 4;
        task_set_next(func_0034C2C0);
    }
}

/* 0x34C5D0 */
void func_0034C5D0(void) {
    s32 n = D_01DFBE92;
    s32 i;
    func_0020A460();
    func_0020A660(5, 0);
    func_0020E310(D_003D7EC0, D_003D8940);
    func_0020E910(n, D_003D7EC0, D_003D89E0);
    func_0020E370(20, 0, 16, D_003D7EC0, D_003D8A30);
    for (i = 0; i < 20; i++) {
        if (D_003D4080[i].on) {
            func_0020DE20(3, 0x40, i * 16 + 0x68, D_003D4080[i].t1);
            func_0020E140(D_003D4080[i].a, D_003D8700, D_003D8A60, 0, i * 16);
            func_0020DDA0(0xA0, i * 16 + 0x68, D_003D4080[i].t2);
            func_0020DE20(5, 0x190, i * 16 + 0x68, D_003D4080[i].t4);
            func_0020DE20(5, 0x1F0, i * 16 + 0x68, D_003D4080[i].t3);
        }
    }
}

/* 0x34C8C0 */
void func_0034C8C0(void) {
    N_312490 b;
    func_00343080();
    b.b = 200;
    b.a = D_01DEDD80;
    b.c = D_01DFBE92 * 20;
    b.d = 10;
    func_0020FE58(D_01DDEAB8, 0x3530, &b, 16);
    func_00347260(func_0034C940);
}

/* 0x34C940 */
void func_0034C940(void) {
    N_312490 b;
    s32 i;
    for (i = 0; i < 10; i++) {
        func_0034C750(i, D_01DEDDC0[i].d);
    }
    b.b = 200;
    b.a = D_01DEDD80;
    b.c = D_01DFBE92 * 20 + 10;
    b.d = 10;
    func_0020FE58(D_01DDEAB8, 0x3530, &b, 16);
    func_00347260(func_0034C9F0);
}

/* 0x34CA50 */
void func_0034CA50(void) {
    s32 n = D_01DFBE92;
    s32 e;
    e = (u16)func_001A3420(3, 2, 0);
    if (e & 0x4000) {
        func_0014E3F0(0x13E, 0);
        func_00343580(func_0034B3A0);
        D_01DE4378 = 1;
    } else if (e & 0x200) {
        func_0014E3F0(0x125, 0);
        D_01DFBE92 = n == 2 ? 0 : n + 1;
        task_set_next(func_0034C8C0);
    } else if (e & 0x100) {
        func_0014E3F0(0x125, 0);
        D_01DFBE92 = n == 0 ? 2 : n - 1;
        task_set_next(func_0034C8C0);
    }
}

/* 0x34CB30 */
void func_0034CB30(void) {
    N_312490 b;
    func_00343080();
    b.c = 0;
    b.a = D_01DEDD80;
    b.b = 100;
    b.d = 1;
    func_0020FE58(D_01DDEAB8, 0x3530, &b, 16);
    func_00347260(func_0034CB90);
}

/* 0x34CF10 */
void func_0034CF10(void) {
    PG_33F2C0 b;
    func_00343080();
    memset(&b, 0, 12);
    b.a = 0;
    b.b = D_01DE4370 * 20 + 1;
    b.c = 10;
    func_0020FE58(D_01DDEAB8, 0x1410, &b, 12);
    func_00347260(func_0034CF90);
}
