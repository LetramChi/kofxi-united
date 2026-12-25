/* 0x34E000-0x34EFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 n;
    s8 name[0x20];
    s8 what[8];
} B_34CE40;
typedef struct {
    s32 a;
    s32 b;
    s32 c;
} PG_33F2C0;
typedef struct {
    u16 n[0x10];
    s8 s[0x20];
    u8 a;
    s8 b;
    u8 c;
    u8 d;
    u8 e;
    s32 id;
} Z_34ECB0;
typedef struct {
    s32 id;
    s8 name[0x2C];
    s32 x;
    s8 p[0x5C];
    u32 y;
    s8 q[0x44];
} E_34ECB0;
typedef struct {
    s32 a;
    s32 n;
    E_34ECB0 e[1];
} H_34ECB0;

extern H_34ECB0 D_01DEDDC0;
extern Z_34ECB0 *D_003D4088;
extern s32 D_01DDEAB8;
extern s32 D_01DE4368;
extern s32 D_01DE4370;
extern s32 D_01DE4378;
extern s32 D_01DEDD80;
extern s32 D_01DEDD90;
extern s8 D_00405200[];
extern s8 D_01DEDDA0[];
extern u16 D_01DFBE90;

extern s8 *strcpy(s8 *, s8 *);
extern u8 func_0034A4E0(void *);
extern void *memcpy(void *, void *, u32);
extern void *memset(void *, s32, u32);
extern void func_002099E0(void (*)(void), s32);
extern void func_0020D6C0(void *, void *);
extern void func_0020FE58(s32, s32, void *, s32);
extern void func_00343080(void);
extern void func_00343460(void (*)(void));
extern void func_00347260(void (*)(void));
extern void func_0034E060(void);
extern void func_0034E0E0(void);
extern void func_0034E160(void);
extern void func_0034E2B0(void);
extern void func_0034E790(void);
extern void func_0034ECB0(void);
extern void func_0034EF00(void);
extern void task_set_next(void (*)(void));

/* 0x34E060 */
void func_0034E060(void) {
    B_34CE40 b;
    memset(&b, 0, 0x2C);
    b.n = D_01DEDD80;
    memcpy(b.name, D_01DEDDA0, 0x20);
    strcpy(b.what, D_00405200);
    func_0020FE58(D_01DDEAB8, 0x1010, &b, 0x2C);
    func_00347260(func_0034E0E0);
}

/* 0x34E0E0 */
void func_0034E0E0(void) {
    PG_33F2C0 b;
    D_01DE4370 = 0;
    D_01DE4378 = -1;
    memset(&b, 0, 12);
    b.a = D_01DEDD80;
    b.b = 1;
    b.c = 7;
    func_0020FE58(D_01DDEAB8, 0x1410, &b, 12);
    func_00347260(func_0034ECB0);
}

/* 0x34E160 */
void func_0034E160(void) {
    PG_33F2C0 b;
    memset(&b, 0, 12);
    b.a = D_01DEDD80;
    b.b = D_01DE4370 * 7 + 1;
    b.c = 7;
    func_0020FE58(D_01DDEAB8, 0x1410, &b, 12);
    func_00347260(func_0034ECB0);
}

/* 0x34ECB0 */
void func_0034ECB0(void) {
    u32 y;
    s32 m;
    s32 i;
    H_34ECB0 *h = (H_34ECB0 *)(&D_01DEDDC0);
    func_00343080();
    m = h->a / 8;
    D_01DE4368 = m;
    if (h->n) {
        for (i = 0; i < h->n; i++) {
            y = h->e[i].y;
            func_0020D6C0(D_003D4088[i].n, h->e[i].name);
            strcpy(D_003D4088[i].s, h->e[i].name);
            D_003D4088[i].a = h->e[i].x;
            D_003D4088[i].d = y >> 16;
            D_003D4088[i].b = y >> 8;
            D_003D4088[i].e = y;
            D_003D4088[i].id = h->e[i].id;
            D_003D4088[i].c = func_0034A4E0(D_003D4088[i].n);
            if (D_01DEDD90 == 0) {
                D_003D4088[i].b = 0;
            }
            if (D_01DEDD90 && (D_003D4088[i].d > 99)) {
                D_003D4088[i].d = 99;
            }
        }
    } else if (m < D_01DE4370) {
        D_01DE4370 = m;
        task_set_next(func_0034E160);
        return;
    }
    D_01DFBE90 = 0;
    if (D_01DE4378 < 0) {
        D_01DE4378 = 0;
        if (D_01DEDD90 == 0) {
            func_002099E0(func_0034E790, 1);
        } else {
            func_002099E0(func_0034E2B0, 1);
        }
        func_00343460(func_0034EF00);
    } else {
        task_set_next(func_0034EF00);
    }
}
