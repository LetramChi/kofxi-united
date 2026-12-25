/* 0x33F000-0x33FFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
    u8 z;
    s8 p[3];
} R_330D40;
typedef struct {
    s8 id;
    s8 st;
    s16 x;
    s16 y;
    s8 q[2];
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    s32 v1C;
} W_331CA0;
typedef struct {
    s8 a[16];
    W_331CA0 *w;
} K_331CA0;
typedef struct {
    s32 a;
    s32 b;
    s32 c;
} PG_33F2C0;
typedef struct {
    s8 h[0x691440];
    s8 p[1][0x20400];
} BG_33F2C0;

extern BG_33F2C0 D_009ED840[];
extern PG_33F2C0 D_01DDEA64;
extern s32 D_01DDE7C8;
extern s32 D_01DDE7D0;
extern s32 D_01DDE7E8;
extern s32 D_01DDE808;
extern s32 D_01DDEA60;
extern s32 D_01DDEA78;
extern s32 main_menu_column;
extern s32 main_menu_row;
extern s8 D_00404F08[];
extern s8 D_0105E880[];
extern u8 D_003D3F08[];
extern u8 D_01DDE810;
extern u8 D_01DDE818;
extern u8 D_01DDE820;

extern K_331CA0 *func_00155B50(void (*)(void), s8 *, s32, s32, s32);
extern void func_003019D0(u8, s32);
extern void func_00302EA0(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_0030D680(void);
extern void func_0032FCD0(void);
extern void func_0032FF70(void (*)(void), s8, s8, s16, s32, s32);
extern void func_0033E330(void (*fn)(void), s8, s8, s16, s16, s32, s32, s32, s32, s32);
extern void func_0033E400(void);
extern void func_0033F2C0(void);
extern void func_0033F940(void);
extern void func_00340870(void);
extern void func_00340E10(void);
extern void func_00341080(void);
extern void task_set(void (*)(void));

/* 0x33F2C0 */
void func_0033F2C0(void) {
    switch (D_01DDE818) {
    case 0:
        func_0032FCD0();
        func_003019D0(2, (s32)D_0105E880);
        func_003019D0(3, (s32)&D_009ED840[0].p[D_01DDEA64.a]);
        D_01DDE808 = 0;
        main_menu_row = 0;
        main_menu_column = 0;
        func_0030D680();
        D_01DDE818++;
        break;
    case 1:
        if ((D_01DDE7D0 & 3) == 0) {
            switch (D_01DDE7C8) {
            case 0:
                func_0032FF70(func_0033F940, 1, D_01DDE7C8, 0x280, 0x50, 0x140);
                D_01DDE7C8++;
                break;
            case 1:
                func_0033E330(func_0033F940, 1, 1, 0x260, 0x70, 0x40, 0, 1, 2, 0);
                func_0033E330(func_0033F940, 0, 2, 0x20, 0xD0, 0x240, 3, 4, 5, 0);
                func_0033E330(func_0033F940, 1, 3, 0x260, 0x130, 0x40, 6, 7, 8, 1);
                D_01DDE7C8 += 6;
                break;
            case 7:
                func_0032FF70(func_0033F940, 0, 7, -0x120, 0x190, 0x40);
                D_01DDE7C8++;
                break;
            case 8:
                func_0032FF70(func_0033F940, 1, 8, 0x280, 0x190, 0x1E0);
                D_01DDE7C8++;
                break;
            }
        }
        if (D_01DDE810 & 1 && D_01DDE810 & 2 && D_01DDE7C8 >= 9) {
            func_00155B50(func_00340870, D_00404F08, 0, 0, 0);
            D_01DDE810 = 0;
            D_01DDE818++;
        }
        D_01DDE7D0++;
        break;
    case 2:
        if (D_01DDE7D0 < 0x55) {
            D_01DDE7D0++;
            if (D_01DDE7D0 == 0x55) {
                func_0030D680();
            }
        }
        break;
    case 3:
        if (D_01DDE810 & 2) {
            D_01DDEA64.a += D_01DDEA64.c;
            if (D_01DDEA64.a < 0) {
                D_01DDEA64.a = D_003D3F08[D_01DDEA78] - 1;
            } else if (D_01DDEA64.a >= D_003D3F08[D_01DDEA78]) {
                D_01DDEA64.a = 0;
            }
            func_003019D0(3, (s32)&D_009ED840[0].p[D_01DDEA64.a]);
            D_01DDEA64.b = 0;
            D_01DDE810 = 0;
            D_01DDE7D0 = 0;
            D_01DDE7C8 = 0;
            D_01DDE818 = 4;
        }
        break;
    case 4:
        if ((D_01DDE7D0++ & 3) == 0) {
            switch (D_01DDE7C8) {
            case 1:
                func_0033E330(func_0033F940, 1, 1, 0x260, 0x70, 0x40, 0, 1, 2, 0);
                func_0033E330(func_0033F940, 0, 2, 0x20, 0xD0, 0x240, 3, 4, 5, 0);
                func_0033E330(func_0033F940, 1, 3, 0x260, 0x130, 0x40, 6, 7, 8, 1);
                D_01DDE7C8 += 7;
                break;
            case 0:
            case 7:
            case 8:
                D_01DDE7C8++;
                break;
            }
        }
        if (D_01DDE810 & 2) {
            func_00155B50(func_00340870, D_00404F08, 0, 0, 0);
            D_01DDE810 = 0;
            D_01DDE818 = 2;
        }
        break;
    case 9:
        if (D_01DDE810 & 1 && D_01DDE810 & 2 && D_01DDE810 & 4) {
            D_01DDEA60 = 2;
            task_set(func_00340E10);
            D_01DDE818 = 0;
            func_00302EA0(0, -0x10, -1, 0x280, 0x1E0, 0, 0, 16, 16, (u8)D_01DDE7E8, 0, 0);
            D_01DDE820 = 18;
        }
        break;
    case 10:
        if (D_01DDE810 & 1 && D_01DDE810 & 2) {
            task_set(func_0033E400);
            D_01DDE820 = 14;
            D_01DDE818 = 0;
            main_menu_row = 2;
            func_00341080();
        }
        break;
    }
}
