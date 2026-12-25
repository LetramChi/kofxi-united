/* 0x34C000-0x34CFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 a;
    s32 on;
    s8 n[0x20];
    s8 m[0x20];
    s8 t1[0x20];
    s8 t2[0x20];
    s8 t3[0x20];
    s8 t4[0x20];
} Z_34C750;
typedef struct {
    s32 id;
    s8 q[0x40];
    s8 r[1];
} Y_34C750;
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
    s32 n;
    s8 name[0x20];
    s8 what[8];
} B_34CE40;

extern R_348830 *D_003D4068;
extern Z_34C750 *D_003D4080;
extern s16 D_01DFBE92;
extern s16 D_01DFBE9A;
extern s32 D_01DDEAB8;
extern s32 D_01DE4370;
extern s32 D_01DE4378;
extern s32 D_01DEDD80;
extern s8 D_003D8A70[][20];
extern s8 D_004050C0[];
extern s8 D_00405200[];
extern s8 D_01DEDDA0[];
extern s8 D_01DEDDC0[];
extern u16 D_01DFBE90;
extern u16 D_01DFBE98;

extern s32 func_0014E3F0(s32, s32);
extern s32 func_002099E0(s8 *, s32);
extern s32 func_00343080();
extern s32 func_00343460(s8 *);
extern s32 func_0034BAA0(s8 **);
extern s32 func_0034BC30(s32, s8 *);
extern s32 func_0034BDE0(s32, s8 *);
extern s32 task_set_next(s8 *);
extern s8 *strcpy(s8 *, s8 *);
extern u16 func_001A3420(u8, s32, s32);
extern void *memcpy(void *, void *, u32);
extern void *memset(void *, s32, u32);
extern void func_0020D730(s8 *, s8 *);
extern void func_0020D790(s32, s8 *, s8 *);
extern void func_0020D850(s8 *, s32);
extern void func_0020FE58(s32, s32, void *, s32);
extern void func_00343580(s32);
extern void func_00347260(void (*)(void));
extern void func_0034B3A0();
extern void func_0034B530();
extern void func_0034B6C0();
extern void func_0034BB50(s8 *, s8 **);
extern void func_0034C240(void);
extern void func_0034C2C0();
extern void func_0034C450(void);
extern void func_0034C4E0();
extern void func_0034C5D0();
extern void func_0034C750(s32, Y_34C750 *);
extern void func_0034C870(void);
extern void func_0034C8C0();
extern void func_0034CCC0(void);
extern void func_0034CD10(void);
extern void func_0034CDA0(void);
extern void func_0034CE40(void);
extern void func_0034CEC0(void);
extern void func_0034CF10();
extern void func_0034D390();

/* 0x34C240 */
void func_0034C240(void) {
    u16 temp_s0;

    temp_s0 = D_01DFBE90;
    D_01DFBE92 = 0;
    if (temp_s0 == 0) {
        func_002099E0((s8 *)func_0034B530, 1);
    } else {
        func_002099E0((s8 *)func_0034B6C0, 1);
    }
    func_00343080();
    D_01DFBE98 = temp_s0;
    D_01DFBE9A = 0;
    func_00343460((s8 *)func_0034C2C0);
}

/* 0x34C450 */
void func_0034C450(void) {
    s8 *var_s0;
    s32 var_s1;
    s32 var_s1_2;

    var_s0 = D_01DEDDC0;
    if (D_01DFBE90 == 1) {
        var_s1 = 0;
        do {
            func_0034BDE0(var_s1 + 0xA, var_s0 + 0x10);
            var_s1 += 1;
            var_s0 += 0x74;
        } while (var_s1 < 0xA);
    } else {
        var_s1_2 = 0;
        do {
            func_0034BC30(var_s1_2 + 0xA, var_s0 + 0x10);
            var_s1_2 += 1;
            var_s0 += 0x74;
        } while (var_s1_2 < 0xA);
    }
    task_set_next((s8 *)func_0034C4E0);
}

/* 0x34C750 */
void func_0034C750(s32 k, Y_34C750 *y) {
    s8 *p;
    D_003D4080[k].on = y->id;
    p = y->r;
    D_003D4080[k].a = func_0034BAA0(&p) - 1;
    func_0034BB50(D_003D4080[k].n, &p);
    func_0034BB50(D_003D4080[k].m, &p);
    func_0020D850(D_003D4080[k].t1, D_003D4080[k].on);
    func_0020D730(D_003D4080[k].t2, D_003D8A70[D_003D4080[k].a]);
    func_0020D790(2, D_003D4080[k].t3, D_003D4080[k].n);
    func_0020D790(2, D_003D4080[k].t4, D_003D4080[k].m);
}

/* 0x34C870 */
void func_0034C870(void) {
    D_01DFBE92 = 0;
    func_002099E0((s8 *)func_0034C5D0, 1);
    func_00343080();
    D_01DFBE9A = 0;
    func_00343460((s8 *)func_0034C8C0);
}

/* 0x34CCC0 */
void func_0034CCC0(void) {
    if (func_001A3420(3U, 2, 0) & 0xFFFF & 0x4000) {
        func_0014E3F0(0x13E, 0);
        func_00343580((s32)func_0034B3A0);
    }
}

/* 0x34CD10 */
void func_0034CD10(void) {
    B_348740 b;
    memset(&b, 0, 16);
    b.a = D_003D4068[4].b;
    b.b = 4;
    strcpy(b.c, D_004050C0);
    D_01DEDD80 = D_003D4068[4].b;
    func_0020FE58(D_01DDEAB8, 0x3130, &b, 16);
    func_00347260(func_0034CDA0);
}

/* 0x34CE40 */
void func_0034CE40(void) {
    B_34CE40 b;
    memset(&b, 0, 0x2C);
    b.n = D_01DEDD80;
    memcpy(b.name, D_01DEDDA0, 0x20);
    strcpy(b.what, D_00405200);
    func_0020FE58(D_01DDEAB8, 0x1010, &b, 0x2C);
    func_00347260(func_0034CEC0);
}

/* 0x34CEC0 */
void func_0034CEC0(void) {
    func_00343080();
    func_002099E0((s8 *)func_0034D390, 1);
    D_01DE4370 = 0;
    D_01DE4378 = 0;
    func_00343460((s8 *)func_0034CF10);
}
