/* 0x347000-0x347FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 a;
    s32 b;
    s8 c[16];
    s8 d[12];
    s32 e;
    s8 f[8];
} B_3472F0;

extern s32 D_003D4060;
extern s32 D_009E9478;
extern s32 D_01DDEAB8;
extern s32 D_01DDEAC0;
extern s32 D_01DDEAC8;
extern s32 D_01DE4378;
extern s32 D_01DEDD90;
extern s32 D_01DFBE80;
extern s8 D_00405200[];
extern s8 D_01C0A020[];
extern s8 D_01C0A040[];
extern s8 D_01DDFE7B;
extern s8 D_01DEDDC0[];
extern u16 D_003D4C58[];
extern u16 D_01DDFE72;
extern u8 D_01DFBEA9;
extern void (*next_task)(void);
extern volatile u16 D_01DFBE96;

extern s32 func_00156350(s8 *, s8 *);
extern s32 func_002099E0(s8 *, s32);
extern s32 func_0020D6C0(s32, s32);
extern s32 func_002110C0(void);
extern s32 func_00300F30();
extern s32 func_00343080();
extern s32 func_00343460(s8 *);
extern s32 func_00346F20(void);
extern s32 memcpy(s32, s8 *, s32);
extern s8 *strcpy(s8 *, s8 *);
extern void *memset(void *, s32, u32);
extern void func_00209950();
extern void func_0020DA70(s32, s32, s32, s32, s32, s32);
extern void func_0020F5B0(s32);
extern void func_0020FE58(s32, s32, void *, s32);
extern void func_0021E2A8(s32, s8 *, s8 *);
extern void func_003433F0();
extern void func_00345D70(s32 (*)(void), s32, s32, s32);
extern void func_00346C60(s32);
extern void func_00347010(void);
extern void func_003470C0(void);
extern void func_00347260(void (*)(void));
extern void func_00347280(void);
extern void func_003472A0();
extern void func_003472F0(void);
extern void func_00347390(void);
extern void func_00347410(void);
extern void func_003474F0(void);
extern void func_00347640(void);
extern void func_003476E0(s32);
extern void func_003480E0();
extern void func_003483B0();
extern void func_0034B090(void);
extern void func_0034F340(void);
extern void func_0034F670(void);
extern void task_set_next(void (*)(void));

/* 0x347010 */
void func_00347010(void) {
    s32 r = func_00346F20();
    switch (r) {
    case 1:
        func_0020F5B0(D_01DDEAB8);
        func_00345D70(func_00346F20, r, 6000, 6);
        break;
    case 0:
        task_set_next(next_task);
        break;
    case 2:
    case 3:
    case 4:
        break;
    case -2:
        func_00346C60(13);
        break;
    case -1:
    case 5:
        func_00346C60(15);
        break;
    }
}

/* 0x3470C0 */
void func_003470C0(void) {
    if (D_01DDEAC0) {
        switch (D_01DDEAC8) {
        case 3:
            if (D_01DDFE7B) {
                if (D_01DDFE72 == 0x4221) {
                    task_set_next(func_00347640);
                    return;
                    return;
                }
                if (D_01DDFE72 == 0x3131) {
                    task_set_next(func_0034B090);
                    return;
                }
                if (D_01DDFE72 == 0x1121) {
                    if (D_01DEDD90 && D_01DFBEA9) {
                        task_set_next(func_0034F670);
                    } else {
                        task_set_next(func_0034F340);
                    }
                    return;
                }
                func_00346C60(15);
                return;
            }
            if (D_01DDFE72 == 0x1121) {
                D_009E9478 = 0x10000;
            }
            task_set_next(next_task);
            break;

        case -2:
            func_00346C60(13);
            break;

        case -1:

        case 5:
            func_00346C60(15);
        }
    }

    D_01DFBE96--;
    if (D_01DFBE96 == 0) {
        func_00346C60(13);
    }
}

/* 0x347280 */
void func_00347280(void) {
    func_00156350((s8 *)func_00209950, (s8 *)func_003472A0);
}

/* 0x3472F0 */
void func_003472F0(void) {
    B_3472F0 b;
    memset(&b, 0, 0x30);
    b.a = 17;
    b.b = 1;
    strcpy(b.c, D_01C0A040);
    func_0021E2A8(func_002110C0(), b.d, D_01C0A020);
    b.e = 4;
    strcpy(b.f, D_00405200);
    func_0020FE58(D_01DDEAB8, 0x4010, &b, 0x30);
    func_00347260(func_00347390);
}

/* 0x347410 */
void func_00347410(void) {
    s32 temp_v0;
    s32 var_s2;
    s8 *var_s1;
    s32 var_s0;

    D_01DE4378 = 0;
    var_s1 = D_01DEDDC0;
    func_00343080();
    var_s2 = 0;
    var_s0 = 0;
    do {
        memcpy(D_003D4060 + var_s0, var_s1 + 0x104, 0x20);
        memcpy(D_003D4060 + var_s0 + 0x20, var_s1 + 0x124, 0x20);
        temp_v0 = D_003D4060 + var_s0;
        func_0020D6C0(temp_v0 + 0x40, temp_v0 + 0x20);
        var_s2 += 1;
        var_s1 += 0xA4;
        var_s0 += 0x60;
    } while (var_s2 < 5);
    func_00300F30();
    func_002099E0((s8 *)func_003433F0, 0);
    func_002099E0((s8 *)func_003483B0, 1);
    func_00343460((s8 *)func_003480E0);
}

/* 0x3474F0 */
void func_003474F0(void) {
    D_01DE4378 = D_01DFBE80;
    func_00300F30();
    func_002099E0((s8 *)func_003433F0, 0);
    func_002099E0((s8 *)func_003483B0, 1);
    func_00343460((s8 *)func_003480E0);
}

/* 0x3476E0 */
void func_003476E0(s32 n) {
    s32 i, j, v = D_003D4C58[n];
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 5; j++) {
            func_0020DA70(j * 32 + 0xD0, i * 32 + 0x80, 0x80, 0x80, 0x80, v);
            v++;
        }
    }
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 5; j++) {
            func_0020DA70(j * 32 + 0x190, i * 32 + 0x80, 0x80, 0x80, 0x80, v);
            v++;
        }
    }
}
