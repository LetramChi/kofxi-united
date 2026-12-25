/* 0x34B000-0x34BFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 p[0x40];
    s32 on;
    s8 q[12];
    s32 mark;
    s32 z;
    s8 a[32];
    s8 b[32];
    s8 c[32];
    s8 d[32];
    s8 e[32];
    s8 f[32];
} R_34B530;
typedef struct {
    s8 a[32];
    s8 b[32];
    u32 v[12];
    u16 t[13][16];
} R_34BFA0;

extern R_34B530 *D_003D4070;
extern R_34BFA0 *D_003D4078;
extern s32 D_01DE4378;
extern s8 D_003D7EC0[];
extern s8 D_003D80F0[];
extern s8 D_003D8180[];
extern s8 D_003D8200[];
extern s8 D_003D8230[];
extern s8 D_003D8250[];
extern s8 D_003D8300[];
extern s8 D_003D8380[];
extern s8 D_003D83B0[];
extern u16 D_01DFBE90;
extern u16 D_01DFBE92;

extern s32 func_0014E3F0(s32, s32);
extern s32 func_001A3420(s32, s32, s32);
extern s32 func_001A48C0(s32);
extern s32 func_002099E0(s8 *, s32);
extern s32 func_00343460(s8 *);
extern s32 task_set_next(s8 *);
extern u32 func_0034BAA0(s32 **);
extern void *memcpy(void *, void *, u32);
extern void func_0020A460(void);
extern void func_0020A660(s32, s32);
extern void func_0020D6C0(u16 *, s8 *);
extern void func_0020D850(u16 *, u32);
extern void func_0020DDA0(s32, s32, void *);
extern void func_0020DE20(s32, s32, s32, void *);
extern void func_0020E310(void *, void *);
extern void func_0020E370(s32, s32, s32, void *, void *);
extern void func_0020E440(s32, s32, void *, void *);
extern void func_0020E910(s32, void *, void *);
extern void func_00343FF0();
extern void func_00344000();
extern void func_00348740();
extern void func_0034B090(void);
extern void func_0034B0D0(void);
extern void func_0034B120(void);
extern void func_0034B170();
extern void func_0034B350();
extern void func_0034B3A0(void);
extern void func_0034B3E0(void);
extern void func_0034B420();
extern void func_0034B530(void);
extern void func_0034B6C0(void);
extern void func_0034BFA0(s32, s32, s32 *);

/* 0x34B090 */
void func_0034B090(void) {
    func_001A48C0(0x2D);
    func_002099E0((s8 *)func_00343FF0, 1);
    task_set_next((s8 *)func_0034B0D0);
}

/* 0x34B0D0 */
void func_0034B0D0(void) {
    if (func_001A3420(3, 0, 0x2000) != 0) {
        func_0014E3F0(0x126, 0);
        task_set_next((s8 *)func_00348740);
    }
}

/* 0x34B120 */
void func_0034B120(void) {
    D_01DE4378 = 1;
    func_001A48C0(0x46);
    func_002099E0((s8 *)func_00344000, 1);
    task_set_next((s8 *)func_0034B170);
}

/* 0x34B3A0 */
void func_0034B3A0(void) {
    D_01DE4378 = (s32)D_01DFBE90;
    func_002099E0((s8 *)func_0034B350, 1);
    func_00343460((s8 *)func_0034B420);
}

/* 0x34B3E0 */
void func_0034B3E0(void) {
    D_01DE4378 = 0;
    func_002099E0((s8 *)func_0034B350, 1);
    func_00343460((s8 *)func_0034B420);
}

/* 0x34B530 */
void func_0034B530(void) {
    s32 pg, i;
    pg = D_01DFBE92;
    func_0020A460();
    func_0020A660(5, 0);
    func_0020E310(D_003D7EC0, D_003D80F0);
    func_0020E910(pg, D_003D7EC0, D_003D8180);
    func_0020E370(20, 0, 16, D_003D7EC0, D_003D8200);
    for (i = 0; i < 20; i++) {
        if (D_003D4070[i].on) {
            if (D_003D4070[i].mark) {
                func_0020E440(0, i * 16, D_003D7EC0, D_003D8230);
            }
            func_0020DE20(3, 0x60, 0x68 + i * 16, D_003D4070[i].b);
            func_0020DDA0(0xB0, 0x68 + i * 16, D_003D4070[i].a);
            func_0020DE20(6, 0x150, 0x68 + i * 16, D_003D4070[i].f);
            func_0020DE20(6, 0x1C0, 0x68 + i * 16, D_003D4070[i].c);
        }
    }
}

/* 0x34B6C0 */
void func_0034B6C0(void) {
    s32 pg, i;
    pg = D_01DFBE92;
    func_0020A460();
    func_0020A660(5, 0);
    func_0020E310(D_003D7EC0, D_003D8250);
    func_0020E910(pg, D_003D7EC0, D_003D8300);
    func_0020E370(20, 0, 16, D_003D7EC0, D_003D8380);
    for (i = 0; i < 20; i++) {
        if (D_003D4070[i].on) {
            if (D_003D4070[i].mark) {
                func_0020E440(0, i * 16, D_003D7EC0, D_003D83B0);
            }
            func_0020DE20(3, 0x40, 0x68 + i * 16, D_003D4070[i].b);
            func_0020DDA0(0x80, 0x68 + i * 16, D_003D4070[i].a);
            func_0020DE20(5, 0x110, 0x68 + i * 16, D_003D4070[i].d);
            func_0020DE20(5, 0x170, 0x68 + i * 16, D_003D4070[i].e);
            func_0020DE20(6, 0x1E0, 0x68 + i * 16, D_003D4070[i].c);
        }
    }
}

/* 0x34BFA0 */
void func_0034BFA0(s32 k, s32 n, s32 *s) {
    s32 *p;
    switch (k) {
    case 0:
        memcpy(D_003D4078->a, s + 1, 32);
        memcpy(D_003D4078->b, s + 9, 32);
        D_003D4078->v[6] = s[0];
        D_003D4078->v[7] = n;
        p = s + 17;
        D_003D4078->v[0] = func_0034BAA0(&p);
        D_003D4078->v[1] = func_0034BAA0(&p);
        D_003D4078->v[2] += func_0034BAA0(&p);
        D_003D4078->v[3] += func_0034BAA0(&p);
        D_003D4078->v[4] += func_0034BAA0(&p);
        D_003D4078->v[5] += func_0034BAA0(&p);
        if (D_003D4078->v[0] > 99) {
            D_003D4078->v[0] = 99;
        }
        func_0020D6C0(D_003D4078->t[0], D_003D4078->b);
        func_0020D850(D_003D4078->t[1], D_003D4078->v[0]);
        func_0020D850(D_003D4078->t[2], D_003D4078->v[1]);
        func_0020D850(D_003D4078->t[3], D_003D4078->v[2]);
        func_0020D850(D_003D4078->t[4], D_003D4078->v[3]);
        func_0020D850(D_003D4078->t[5], D_003D4078->v[4]);
        func_0020D850(D_003D4078->t[6], D_003D4078->v[5]);
        func_0020D850(D_003D4078->t[7], D_003D4078->v[6]);
        func_0020D850(D_003D4078->t[8], D_003D4078->v[7]);
        break;
    case 1:
        D_003D4078->v[8] = s[0];
        D_003D4078->v[9] = n;
        func_0020D850(D_003D4078->t[11], D_003D4078->v[8]);
        func_0020D850(D_003D4078->t[12], D_003D4078->v[9]);
    case 2:
        D_003D4078->v[10] = s[0];
        D_003D4078->v[11] = n;
        func_0020D850(D_003D4078->t[9], D_003D4078->v[10]);
        func_0020D850(D_003D4078->t[10], D_003D4078->v[11]);
        break;
    }
}
