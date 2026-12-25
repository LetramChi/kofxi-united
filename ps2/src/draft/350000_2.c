/* 0x350000-0x350FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 a;
    s8 n[8];
    s32 v;
    s32 k;
    s8 m[0x40];
} B_350250;
typedef struct {
    s32 id;
    s8 n[0x40];
    s32 a;
    s32 b;
    s8 m[0x40];
    s32 c;
} J_350850;
typedef struct {
    u8 on;
    u8 chr;
    u8 q2;
    u8 q3;
    u8 e[6];
    s8 z[2];
    s8 r[20];
} M_350E10;
typedef struct {
    s8 q[0x28];
    u8 ord[3];
    s8 q2[0x121];
    M_350E10 m[7];
    s8 r[0x1C];
} T_350E10;

extern J_350850 D_01DEDDC0;
extern T_350E10 teams[];
extern s32 D_003D40B0;
extern s32 D_003D4410;
extern s32 D_003D4630;
extern s32 D_01DDEAB8;
extern s32 D_01DEDD80;
extern s32 D_01DEDD90;
extern s32 D_01DFBEB0;
extern s32 D_01DFBEB4;
extern s32 D_01DFBEB8;
extern s8 D_003D4310[];
extern s8 D_003D4530[];
extern s8 D_004050C0[];
extern s8 D_004052E0[];
extern s8 D_00405340[];
extern s8 D_004053D0[];
extern s8 D_004053F0[];
extern s8 D_009E9738;
extern s8 game_mode;
extern u8 D_009BDAE0;
extern u8 D_009E9488;
extern u8 D_009E9490;
extern u8 D_009E94F0;
extern u8 D_009E94F8;
extern u8 D_009E9500;
extern u8 D_01DE4318[];
extern u8 D_01DFBEA8;
extern u8 D_01DFBEA9;
extern volatile u16 D_01DFBE96;

extern s32 func_0014CC60();
extern s32 func_0014D1F0();
extern s32 func_00155A10();
extern s32 func_002ED460(void *, s32);
extern s32 func_00301890();
extern s32 func_00301AE0(s32, s32);
extern s32 func_00301FD0(s32, u8);
extern s32 func_00350360(s32);
extern s32 func_00350E10(void);
extern s8 *strcpy(s8 *, s8 *);
extern void *memset(void *, s32, u32);
extern void func_0010F948(s8 *, ...);
extern void func_0020FE58(s32, s32, void *, s32);
extern void func_00346C60(s32);
extern void func_00347260(void (*)(void));
extern void func_00350250(void);
extern void func_00350470(void);
extern void func_003504F0(void);
extern void func_00350530(void);
extern void func_00350850(void);
extern void func_003508E0(void);
extern void func_00350DC0(void);
extern void task_set_next(void (*)(void));

/* 0x350250 */
void func_00350250(void) {
    B_350250 b;
    s32 v;
    u8 k = D_01DEDD90 == 0 ? D_009E94F0 : D_009E94F8;
    v = 0;
    v += D_009E9500;
    v <<= 8;
    v += D_01DFBEA9;
    v <<= 8;
    v += D_01DFBEA8;
    memset(&b, 0, 0x54);
    b.a = D_003D40B0;
    strcpy(b.n, D_004050C0);
    b.k = k;
    b.v = v;
    strcpy(b.m, D_004050C0);
    D_009E9490 = 1;
    D_009E9488 = 0;
    func_0010F948(D_004052E0);
    func_0020FE58(D_01DDEAB8, 0x1120, &b, 0x54);
    func_00347260(func_00350470);
}

/* 0x3504F0 */
void func_003504F0(void) {
    D_01DFBE96--;
    if (D_01DFBE96 == 0) {
        func_00346C60(13);
    }
}

/* 0x350530 */
void func_00350530(void) {
    u8 temp_a1;

    D_009E9738 = 0;
    func_00155A10();
    D_01DFBEB0 = 0;
    D_01DFBEB4 = 0;
    D_01DFBEB8 = 0;
    func_0014D1F0();
    func_0014CC60();
    temp_a1 = D_009BDAE0;
    D_009BDAE0 = temp_a1 | 2;
    game_mode = 0xE;
    func_00301FD0(0xE, temp_a1);
    func_00301AE0(0, 9);
    func_00301890();
    func_00350360(0);
}

/* 0x350850 */
void func_00350850(void) {
    J_350850 *j;
    func_0010F948(D_00405340);
    j = (J_350850 *)(s32)&D_01DEDDC0;
    D_003D40B0 = j->id;
    strcpy(D_003D4530, j->n);
    D_003D4630 = j->a;
    D_01DEDD80 = j->b;
    strcpy(D_003D4310, j->m);
    D_003D4410 = j->c;
    task_set_next(func_003508E0);
}

/* 0x350E10 */
s32 func_00350E10(void) {
    u8 b[8];
    s32 i = 0;
    func_00350DC0();
    b[0] = teams[D_009E9490].m[0].e[0];
    b[1] = teams[D_009E9490].m[1].e[0];
    b[2] = teams[D_009E9490].m[2].e[0];
    b[3] = teams[D_009E9490].m[0].e[1] | teams[D_009E9490].m[0].e[2] << 4;
    b[4] = teams[D_009E9490].m[1].e[1] | teams[D_009E9490].m[1].e[2] << 4;
    b[5] = teams[D_009E9490].m[2].e[1] | teams[D_009E9490].m[2].e[2] << 4;
    func_0010F948(D_004053D0);
    if (func_002ED460(b, 8)) {
        func_0010F948(D_004053F0, b[0], b[1], b[2], b[3], b[4], b[5]);
        D_01DE4318[0] = teams[D_009E9490].m[0].e[0] + 1;
        D_01DE4318[1] = teams[D_009E9490].m[1].e[0] == 0xFF ? 0xFF : teams[D_009E9490].m[1].e[0] + 1;
        D_01DE4318[2] = teams[D_009E9490].m[2].e[0] == 0xFF ? 0xFF : teams[D_009E9490].m[2].e[0] + 1;
        D_01DE4318[3] = 0xFF;
        return 1;
    }
    return 0;
}
