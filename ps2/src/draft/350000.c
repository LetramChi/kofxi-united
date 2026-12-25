/* 0x350000-0x350FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s32 a;
    s8 b[8];
    s32 v;
    s32 q;
    s8 c[0x40];
} B_343880;
typedef struct {
    u8 a;
    u8 b[3];
    u8 chr;
    u8 col;
    u8 x;
    u8 r[25];
} M_350FF0;
typedef struct {
    u8 a;
    u8 a1;
    u8 a2[3];
    u8 a5;
    u8 pad[0x146];
    M_350FF0 m[3];
    u8 z[0x9C];
} P_350FF0;

extern P_350FF0 D_009BDB50[];
extern s16 D_01DFBE96;
extern s32 D_003D40B0;
extern s32 D_009BD9C0;
extern s32 D_009E9478;
extern s32 D_01DDEAB8;
extern s32 D_01DDFE40;
extern s32 D_01DDFE48;
extern s32 D_01DDFE50;
extern s32 D_01DEDD90;
extern s32 D_01DEDDC0;
extern s32 D_01DFBDC8;
extern s32 D_01DFBEB0;
extern s32 D_01DFBEB4;
extern s32 D_01DFBEB8;
extern s32 D_01DFBEC0;
extern s8 D_004050C0[];
extern s8 D_004050D0[];
extern s8 D_00405430[];
extern s8 D_009E9738;
extern s8 game_mode;
extern u16 D_01DE4310;
extern u8 D_0092F340;
extern u8 D_0092F35A;
extern u8 D_0092F35B;
extern u8 D_009BD9B0;
extern u8 D_009BDAE0;
extern u8 D_009E9488;
extern u8 D_009E9490;
extern u8 D_009E94F0;
extern u8 D_009E94F8;
extern u8 D_01DFBEA8;
extern u8 D_01DFBEA9;

extern s32 func_0010F948(s8 *, ...);
extern s32 func_00154700();
extern s32 func_00155780(s32);
extern s32 func_00155A10();
extern s32 func_00156350(s8 *, s8 *);
extern s32 func_001A4B00();
extern s32 func_002ED2F0(void *, s32, void *, u8 *);
extern s32 func_00300F30();
extern s32 func_00301AE0(s32, s32);
extern s32 func_0032C7D0();
extern s32 func_00343630(s8 *);
extern s32 func_00350FF0(void);
extern s32 task_set_next(s8 *);
extern s8 *strcpy(s8 *, s8 *);
extern void *memset(void *, s32, u32);
extern void func_00130B80();
extern void func_0020FE58(s32, s32, void *, s32);
extern void func_00301890(void);
extern void func_00301FD0(void);
extern void func_00347010();
extern void func_00347260(void (*)(void));
extern void func_00350150(void);
extern void func_00350360(s32);
extern void func_003503F0(void);
extern void func_00350400(void);
extern void func_003504B0(void);
extern void func_003504F0();
extern void func_003505C0(void);
extern void func_003505E0();
extern void func_003506E0(void);
extern void func_00350700();
extern void func_003507F0(void);
extern void func_00350810();
extern void func_00350D10(void);
extern void func_00350D90();
extern void func_00350DC0(void);

/* 0x350150 */
void func_00350150(void) {
    B_343880 b;
    u32 v;
    s32 k = D_01DEDD90 == 0 ? D_009E94F0 : D_009E94F8;
    v = 0;
    v += (u8)k;
    v <<= 8;
    v += D_01DFBEA9;
    v <<= 8;
    v += D_01DFBEA8;
    D_003D40B0 = D_01DEDDC0;
    memset(&b, 0, 0x54);
    b.a = D_003D40B0;
    strcpy(b.b, D_004050C0);
    b.v = v;
    strcpy(b.c, D_004050C0);
    D_009E9490 = 0;
    D_009E9488 = 1;
    func_0010F948(D_004050D0);
    func_0020FE58(D_01DDEAB8, 0x1120, &b, 0x54);
    func_00347260(func_003503F0);
}

/* 0x350360 */
void func_00350360(s32 arg0) {
    D_009E9738 = 0;
    func_00155A10();
    D_01DFBEB0 = 0;
    D_01DFBEB4 = 0;
    D_01DFBEB8 = 0;
    func_00154700();
    D_01DFBDC8 = 0;
    func_001A4B00();
    func_0032C7D0();
    D_009BD9C0 = 0;
    func_00155780(arg0);
    D_009BDAE0 |= 2;
    task_set_next((s8 *)func_00130B80);
}

/* 0x3503F0 */
void func_003503F0(void) {
    func_00343630((s8 *)func_00350400);
}

/* 0x350400 */
void func_00350400(void) {
    D_009E9478 = 0x10000;
    D_01DDFE48 = 0;
    D_01DDFE40 = 0;
    D_009BDAE0 |= 2;
    game_mode = 0xE;
    func_00301FD0();
    func_00301AE0(0, 9);
    func_00301890();
    func_00350360(0);
}

/* 0x3504B0 */
void func_003504B0(void) {
    func_00300F30();
    D_01DFBE96 = 0x4B0;
    task_set_next((s8 *)func_003504F0);
}

/* 0x3505C0 */
void func_003505C0(void) {
    D_009E9478 = 0x100;
    D_01DDFE50 = 0;
    task_set_next((s8 *)func_003505E0);
}

/* 0x3506E0 */
void func_003506E0(void) {
    func_00156350((s8 *)func_00347010, (s8 *)func_00350700);
}

/* 0x3507F0 */
void func_003507F0(void) {
    func_00156350((s8 *)func_00347010, (s8 *)func_00350810);
}

/* 0x350D10 */
void func_00350D10(void) {
    D_009BD9B0 = 1;
    if (D_0092F35B == 1) {
        D_0092F340 = D_01DFBEC0 % 7;
    } else {
        D_0092F340 = D_01DFBEC0 % 17;
    }
}

/* 0x350DC0 */
void func_00350DC0(void) {
    u16 temp_a0;

    temp_a0 = D_01DE4310 + 1;
    D_01DE4310 = temp_a0;
    if ((temp_a0 & 0xFFFF) >= 0x708) {
        task_set_next((s8 *)func_00350D90);
    }
}

/* 0x350FF0 */
s32 func_00350FF0(void) {
    u8 b[8];
    s32 j;
    u8 t;
    func_00350DC0();
    if (func_002ED2F0(b, 8, &j, &t) && (t != D_009E9490)) {
        func_0010F948(D_00405430, b[0], b[1], b[2], b[3], b[4], b[5]);
        D_009BDB50[D_009E9488].a1 = 0;
        if (D_0092F35A == 1) {
            (*(D_009BDB50 + D_009E9488)).a5 = 1;
            D_009BDB50[D_009E9488].m[0].a = 0;
            D_009BDB50[D_009E9488].m[1].a = 0;
            (*(D_009BDB50 + D_009E9488)).m[2].a = 0;
            D_009BDB50[D_009E9488].m[0].chr = b[0] & 0x3F;
            D_009BDB50[D_009E9488].m[2].chr = (D_009BDB50[D_009E9488].m[1].chr = b[0] & 0x3F);
            D_009BDB50[D_009E9488].m[0].col = b[3] & 0xF;
            D_009BDB50[D_009E9488].m[1].col = b[3] & 0xF;
            D_009BDB50[D_009E9488].m[2].col = b[3] & 0xF;
            D_009BDB50[D_009E9488].m[0].x = 0;
            D_009BDB50[D_009E9488].m[1].x = 0;
            D_009BDB50[D_009E9488].m[2].x = 0;
        } else {
            D_009BDB50[D_009E9488].a5 = 3;
            D_009BDB50[D_009E9488].m[0].a = 0;
            D_009BDB50[D_009E9488].m[1].a = 0;
            D_009BDB50[D_009E9488].m[2].a = 0;
            (*(D_009BDB50 + D_009E9488)).m[0].chr = b[0] & 0x3F;
            (*(D_009E9488 + D_009BDB50)).m[1].chr = b[1] & 0x3F;
            (*(D_009E9488 + D_009BDB50)).m[2].chr = b[2] & 0x3F;
            D_009BDB50[D_009E9488].m[0].col = b[3] & 0xF;
            D_009BDB50[D_009E9488].m[1].col = b[4] & 0xF;
            (*(D_009E9488 + D_009BDB50)).m[2].col = b[5] & 0xF;
            (*(D_009E9488 + D_009BDB50)).m[0].x = 0;
            (*(D_009BDB50 + D_009E9488)).m[1].x = 0;
            D_009BDB50[D_009E9488].m[2].x = 0;
        }
        return 1;
    }
    return 0;
}
