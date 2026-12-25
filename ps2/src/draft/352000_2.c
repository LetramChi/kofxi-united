/* 0x352000-0x352FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 st;
    s8 p1[0x2B];
    u8 c2C;
    u8 c2D[3];
    u8 c30;
    s8 p31[9];
    s16 h3A;
    s16 h3C;
    s16 h3E;
    s16 h40;
    s16 h42;
    s8 p44;
    u8 c45;
    u8 c46;
    s8 p47;
    u8 c48;
    s8 p49[7];
    void (*fn)(void);
    s8 p54[4];
    f32 z;
} G0_352240;

extern G0_352240 D_01DFBED0;
extern s32 D_01D4D918;
extern s32 D_01DDE7C8;
extern s32 D_01DDE7D0;
extern s32 D_01DDE7E0;
extern s32 D_01DDE7F8;
extern s32 D_01DDE800;
extern s32 D_01DDE808;
extern s8 D_003D9784[];
extern s8 D_003D9790[];
extern s8 D_003D9810[][2];
extern s8 D_003D9811[][2];
extern s8 D_00405580[];
extern u8 D_0092F35A;
extern u8 D_0092F35B;
extern u8 D_0092F35C;
extern u8 D_009E9720;
extern u8 D_009E9780;
extern u8 D_01DDE810;
extern u8 D_01DDE818;
extern u8 D_01DDE820;
extern u8 D_01DDE830[];
extern void (*D_003D9870[])(void);

extern s32 func_00302C50(s8 *, s32, s32, s32);
extern s32 func_00336520(s8, s32);
extern s32 func_003367C0(s8, s32);
extern u16 func_001A3420(s32, s32, u16);
extern u8 func_0033DE90(void);
extern void *func_00155B50(void *, s8 *, s32, s32, s32);
extern void func_0014E3F0(s32, s32);
extern void func_00301AE0(s32, s32);
extern void func_0030D630(void);
extern void func_0032FCD0(void);
extern void func_0032FE70(void);
extern void func_0032FF70(void *, s32, s8, s32, s32, s32);
extern void func_00330010(void *, s32, s8, s32, s32, s32);
extern void func_00331460(u8);
extern void func_00352210(void);
extern void func_00352240(void);
extern void func_00352B30(void);
extern void func_00352DC0(void);
extern void func_00352EE0(s32, s32);
extern void func_00352F40(void);
extern void func_00353470(void);
extern void task_main_menu(void);
extern void task_set(void *);

/* 0x352240 */
void func_00352240(void) {
    s16 k;
    s16 old;
    s16 i;
    s32 n;
    s8 st;
    switch (D_01DDE818) {
    case 0:
        func_0032FCD0();
        n = D_01DFBED0.st;
        D_01DDE808 = n;
        D_01DDE800 = n % 10;
        D_01DDE7F8 = n / 10;
        D_01DDE818++;
        D_01DFBED0.c48 = 0;
        break;
    case 1:
        if (((D_01DDE7D0 & 3) == 0) && (D_01DDE7C8 < 6)) {
            switch (D_01DDE7C8) {
            case 0:
            case 2:
                func_0032FF70(func_00352B30, 0, D_01DDE7C8, -0x280, (D_01DDE7C8 * 64) + 0x80, 0x50);
                D_01DDE7C8++;
                break;
            case 1:
                func_0032FF70(func_00352B30, 1, D_01DDE7C8, 0x280, (D_01DDE7C8 * 64) + 0x80, 0x60);
                D_01DDE7C8++;
                break;
            case 3:
                func_00330010(func_00352B30, 1, D_01DDE7C8, 0x280, (D_01DDE7C8 * 64) + 0x80, 0x60);
                D_01DDE7C8++;
                break;
            case 4:
                func_0032FF70(func_00352B30, 0, 4, -0x120, 0x190, 0x60);
                D_01DDE7C8++;
            case 5:
                func_0032FF70(func_00352B30, 1, 5, 0x280, 0x190, 0x1E0);
                D_01DDE7C8++;
                break;
            }
        }
        D_01DDE7D0++;
        if ((D_01DDE810 & 1) && (D_01DDE810 & 2)) {
            D_01DDE818++;
            func_00352210();
            func_00155B50(func_00352DC0, D_00405580, 0, 0, 0);
        }
        break;
    case 2:
        k = func_001A3420(2, 0, 0);
        old = D_01DDE800;
        if (D_01DDE7F8 < 4) {
            D_01DDE800 = (s8)func_003367C0(D_01DDE800, 10);
        }
        if (old == D_01DDE800) {
            D_01DDE7F8 = (s8)func_00336520(D_01DDE7F8, 5);
        }
        D_01DDE808 = D_01DDE800 + (D_01DDE7F8 * 10);
        if (((k & 0x2000) && (D_01DDE808 >= 40)) || (k & 0x4000)) {
            if (k & 0x2000) {
                func_0014E3F0(0x126, 0);
            } else {
                func_0014E3F0(0x13E, 0);
            }
            D_01DDE818 = 9;
            D_01DDE810 = 0;
        } else if (k & 0x2000) {
            func_0014E3F0(0x126, 0);
            func_00301AE0(D_01DDE808, 10);
            func_00155B50(func_00352F40, D_00405580, 0, 0, 0);
            D_01DFBED0.z = 0.95f;
            D_01DDE818 = 3;
        }
        break;
    case 3:
        k = func_001A3420(2, 0, 0);
        if (k & 0x2000) {
            func_0014E3F0(0x126, 0);
            D_009E9720 = !func_001A3420(0, 0, 0x2000);
            func_00155B50(func_0032FE70, D_00405580, 0, 0, 0);
            D_01DDE7E0 = 0;
            D_01DDE810 = 0;
            D_01DDE818 = 4;
        } else if (k & 0x4000) {
            func_0014E3F0(0x13E, 0);
            D_01DDE818 = 2;
        } else if (k & 0x200) {
            func_0014E3F0(0x126, 0);
            D_01DDE818 = 5;
            if ((++D_01DDE808) >= 40) {
                D_01DDE808 = 0;
            }
        } else if (k & 0x100) {
            func_0014E3F0(0x126, 0);
            D_01DDE818 = 5;
            if ((--D_01DDE808) < 0) {
                D_01DDE808 = 39;
            }
        }
        break;
    case 4:
        if (D_01DDE810 & 8) {
            func_00353470();
            st = (D_01DFBED0.st = D_01DDE808);
            D_0092F35B = 1;
            D_0092F35C = 0;
            D_01DFBED0.h3A = 0x63;
            D_01DFBED0.c45 = 5;
            D_01DFBED0.c46 = 5;
            D_01DDE808 = 2;
            D_0092F35A = D_003D9811[st][0];
            D_01DFBED0.c2C = D_003D9810[st][0];
            if (D_01DFBED0.c2C == 0xFD) {
                for (i = 0; i < 0x30; i++) {
                    if ((i >= 0x21) && (i < 0x26)) {
                        D_01DDE830[i] = 0;
                    } else {
                        D_01DDE830[i] = 0xFF;
                    }
                }
                for (i = 0; i < 3; i++) {
                    D_01DFBED0.c2D[i] = func_0033DE90();
                }
                D_01DFBED0.c2C = 0;
            }
            if (D_01DFBED0.c2C == 0xFC) {
                D_01DFBED0.c2D[0] = 0;
                D_01DFBED0.c2D[1] = 4;
                D_01DFBED0.c2D[2] = 2;
                D_01DFBED0.c2C = 0;
            }
            if (D_01DFBED0.c2C == 0xF1) {
                D_01DFBED0.c2D[0] = 0x1E;
                D_01DFBED0.c2D[1] = 0x1F;
                D_01DFBED0.c2D[2] = 0x20;
                D_01DFBED0.c2C = 0;
            }
            D_01DDE808 = 0;
            D_01DFBED0.c30 = 3;
            if (D_0092F35A == 1) {
                D_01DDE808 = 2;
                D_01DFBED0.c30 = 1;
            }
            D_01DFBED0.h3C = 0x70;
            D_01DFBED0.h3E = 0x70;
            D_01DFBED0.h40 = 0x70;
            D_01DFBED0.h42 = 0x70;
            D_01D4D918 = 0;
            D_01DFBED0.fn = D_003D9870[D_01DFBED0.st];
            D_01DFBED0.fn();
            func_00331460(D_009E9720);
            func_00352210();
            D_01DDE818 = 10;
        }
        break;
    case 5:
        D_01DDE800 = D_01DDE808 % 10;
        D_01DDE7F8 = D_01DDE808 / 10;
        func_00301AE0(D_01DDE808, 10);
        func_00155B50(func_00352F40, D_00405580, 0, 0, 0);
        D_01DFBED0.z = 0.95f;
        D_01DDE818 = 3;
        break;
    case 9:
        if ((++D_01DDE7D0) > 30) {
            task_set(task_main_menu);
            D_01DDE820 = 0;
            D_01DDE818 = 9;
            D_01DDE800 = 4;
            D_01DDE7F8 = 0;
            D_009E9780 = 0;
            func_0030D630();
            task_set(task_main_menu);
        }
        break;
    }
}

/* 0x352EE0 */
void func_00352EE0(s32 arg0, s32 arg1) {
    func_00302C50(D_003D9784, arg0, arg1, -0x57B9);
    func_00302C50(D_003D9790, arg0 + 0x100, arg1, -0x57B9);
}
