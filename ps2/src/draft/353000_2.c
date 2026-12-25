/* 0x353000-0x353FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[1];
    u8 n;
    u8 ED2;
    u8 b;
    f32 ED4;
    u8 ED8;
    u8 ED9;
    u8 EDA;
    u8 EDB;
    s32 EDC;
    s32 EE0;
    s32 EE4;
    s32 EE8;
    s32 EEC;
    s32 EF0;
    s32 EF4;
    s32 EF8;
    u8 EFC;
    s8 c[3];
    u8 F00;
    s8 d;
    s16 F02;
    s8 e[6];
    s16 F0A;
    s16 F0C[2];
    s8 f[4];
    u8 F14;
    u8 F15;
    u8 F16;
} M_3532A0;
typedef struct {
    u8 id;
    s8 st;
    s16 x;
    s16 y;
    s8 p[14];
    s32 cnt;
} W_3532A0;
typedef struct {
    s8 a[16];
    W_3532A0 *w;
} K_3532A0;

extern M_3532A0 D_01DFBED0;
extern s16 D_01DFBF02;
extern s32 (*D_003D9870[])(void);
extern s32 (*D_01DFBF20)(void);
extern s32 D_01D4D918;
extern s32 D_01DDE7E0;
extern s32 D_01DDE7E8;
extern s32 D_01DDE8E8;
extern s32 D_01DFBF28;
extern s8 D_00405580[];
extern u16 save_challenges_all;
extern u8 D_0092F35B;
extern u8 D_0092F35C;
extern u8 D_009BD9D0;
extern u8 D_009BDB78;
extern u8 D_009BDB79;
extern u8 D_009BDB7A;
extern u8 D_009BDDC0;
extern u8 D_009BDDC1;
extern u8 D_009BDDC2;
extern u8 D_009E9720;
extern u8 D_009E9730;
extern u8 D_009E9738;
extern u8 D_01DDE810;
extern u8 D_01DFBEDB;
extern u8 D_01DFBF04;
extern u8 D_01DFBF05;
extern u8 D_01DFBF06;
extern u8 D_01DFBF07;
extern u8 D_01DFBF08;
extern u8 D_01DFBF09;
extern u8 game_mode;
extern u8 save_challenges[];

extern K_3532A0 *func_00155B50(void (*)(void), void *, s32, s32, s32);
extern s32 func_00353C00(void);
extern void func_0014D1F0(void);
extern void func_00301AE0(s32, s32);
extern void func_00302EA0(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_003059E0(void (*)(void));
extern void func_003066E0(void);
extern void func_003428A0(void);
extern void func_003532A0(void);
extern void func_00353890(void);
extern void func_00353C40(void);
extern void func_00353CE0(void);
extern void func_00353EC0(void);
extern void func_00353FC0(void);
extern void func_00357EC0(s32);
extern void func_00357F00(void);
extern void njSetBackColor(s32, s32, s32);
extern void task_set(void (*)(void));

/* 0x3532A0 */
void func_003532A0(void) {
    W_3532A0 *w;
    if (game_mode != 7) {
        return;
    }
    if (D_009BD9D0 == 0xFF) {
        return;
    }
    if ((D_01D4D918 & 4) == 0) {
        return;
    }
    switch (D_01DFBED0.n) {
    case 0:
        D_0092F35B = 1;
        D_0092F35C = 0;
        D_01DFBF04 = D_009BDB78;
        D_01DFBF07 = D_009BDDC0;
        D_01DFBF05 = D_009BDB79;
        D_01DFBF08 = D_009BDDC1;
        D_01DFBF06 = D_009BDB7A;
        D_01DFBF09 = D_009BDDC2;
        D_01DFBED0.n++;
        break;
    case 1:
        D_0092F35B = 1;
        D_01DFBF20 = D_003D9870[D_01DFBED0.a[0]];
        if ((D_01DFBED0.EDB = D_01DFBF20()) == 0) {
            break;
        }
        w = func_00155B50(func_00353890, D_00405580, 0, 0x34, 0)->w;
        w->st = 0;
        w->cnt = 0;
        D_01DFBF28 = 0x40000000;
        D_01DDE7E0 = 0;
        D_01DDE7E8 = 0;
        if (D_01DFBED0.EDB == 1) {
            save_challenges[D_01DFBED0.a[0]] = 1;
        }
        D_01DFBED0.n++;
        break;
    case 2:
        func_00353EC0();
        break;
    }
}

/* 0x353CE0 */
void func_00353CE0(void) {
    D_01DDE7E0 += 2;
    if (D_01DDE7E0 > 0x20 && (D_01DDE810 & 8) == 0) {
        D_01DDE7E0 = 0x20;
        D_01DDE810 |= 8;
        save_challenges_all++;
        func_00353C40();
        func_0014D1F0();
        njSetBackColor(0, 0, 0);
        if (D_01DFBEDB & 1) {
            {
                s32 k = D_01DFBF02;
                if (k) {
                    func_00357EC0((s16)k);
                }
            }
            if (func_00353C00()) {
                func_00357F00();
                func_003428A0();
            }
            task_set(func_00353FC0);
        } else {
            D_009E9738 = 1;
            D_009E9730 = D_009E9720;
            D_01DDE8E8 = 1;
            func_00301AE0(0, 9);
            func_003059E0(func_003066E0);
        }
    }
    if (D_01DDE7E0 > 0x20) {
        D_01DDE7E0 = 0x20;
    }
    func_00302EA0(0, -16, -2, 0x280, D_01DDE7E0 * 8, 0, 0, 0x20, 0x20, 0xFF, 0, 1);
    func_00302EA0(0, 0x1D0 - D_01DDE7E0 * 8, -2, 0x280, D_01DDE7E0 * 8, 0, 0, 0x20, 0x20, 0xFF, 0, 1);
}
