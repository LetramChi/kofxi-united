/* 0x34E000-0x34EFFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u16 name[16];
    s8 str[32];
    u8 st;
    u8 kind;
    u8 flags;
    u8 count;
    u8 icon;
    s32 id;
} E_34EF00;
typedef struct {
    s32 id;
    s8 name[44];
    s32 k30;
    s8 q[92];
    u32 at;
    s8 r[68];
} I_34EF00;
typedef struct {
    s32 a;
    s32 n;
    I_34EF00 it[1];
} Z_34EF00;
typedef struct {
    s32 a0;
    s32 a4;
    s32 a8;
    s8 q[68];
    s8 name[140];
    u32 flags;
    s8 r[668];
} MSG_34EF00;

extern E_34EF00 *D_003D4088;
extern s32 D_003D40B0;
extern s32 D_01DDEAB8;
extern s32 D_01DE4368;
extern s32 D_01DE4370;
extern s32 D_01DE4378;
extern s32 D_01DEDD90;
extern s32 D_01DFBE70;
extern s8 D_009E9550[];
extern s8 D_009E9570[];
extern u8 D_009E94F0;
extern u8 D_009E94F8;
extern u8 D_009E9500;
extern u8 D_01DE4308;
extern u8 D_01DFBEA8;
extern u8 D_01DFBEA9;
extern u8 D_01DFBEAA;
extern volatile u16 D_01DFBE90;

extern u16 func_001A3420(s32, s32, s32);
extern u8 func_00342AF0(u8, u8, u16);
extern void *memset(void *, s32, u32);
extern void *strcpy(void *, void *);
extern void func_0014E3F0(s32, s32);
extern void func_0020FE58(s32, s32, void *, s32);
extern void func_00343580(void *);
extern void func_00347260(void *);
extern void func_0034E160(void);
extern void func_0034EF00(void);
extern void func_0034F560(void);
extern void func_0034F5A0(void);
extern void func_0034F670(void);
extern void func_00350150(void);
extern void func_00350250(void);
extern void func_003507F0(void);
extern void task_set_next(void *);

/* 0x34EF00 */
void func_0034EF00(void) {
    MSG_34EF00 m;
    s32 i;
    s32 n;
    u16 k;
    s32 old;
    u8 v;
    s32 f;
    D_01DFBE90++;
    if (D_01DFBE90 >= 300) {
        task_set_next(func_0034E160);
        return;
    }
    k = func_001A3420(3, 2, 0);
    old = D_01DE4370;
    if (k & 0x200) {
        if (old < D_01DE4368) {
            func_0014E3F0(0x125, 0);
            D_01DE4370++;
        } else {
            func_0014E3F0(0x13E, 0);
        }
    }
    if (k & 0x100) {
        if (D_01DE4370) {
            func_0014E3F0(0x125, 0);
            D_01DE4370--;
        } else {
            func_0014E3F0(0x13E, 0);
        }
    }
    if (old != D_01DE4370) {
        task_set_next(func_0034E160);
        return;
    }
    n = 0;
    for (i = 0; i < 7; i++) {
        if (D_003D4088[i].st) {
            n++;
        }
    }
    if (n < D_01DE4378) {
        D_01DE4378 = n;
    }
    if (n != 0) {
        D_01DE4378 = func_00342AF0(n + 1, D_01DE4378, k);
    }
    if (k & 0x2000) {
        if (D_003D4088[D_01DE4378].st == 0) {
            func_0014E3F0(0x126, 0);
            if (D_01DEDD90 && D_01DFBEA9) {
                D_01DFBE70 = 0;
                task_set_next(func_0034F670);
                return;
            }
            memset(&m, 0, 0x37C);
            v = (D_01DEDD90 == 0) ? (D_009E94F0) : (D_009E94F8);
            f = 0;
            f += D_01DFBEAA;
            f <<= 8;
            f += v;
            f <<= 8;
            f += D_01DFBEA9;
            f <<= 8;
            f += D_01DFBEA8;
            m.a0 = 1;
            m.a4 = 0;
            m.a8 = 0;
            D_01DE4308 = D_01DFBEA8;
            m.flags = f;
            strcpy(m.name, D_009E9550);
            func_0020FE58(D_01DDEAB8, 0x1110, &m, 0x37C);
            func_00347260(func_00350150);
        } else {
            if ((*(D_003D4088 + D_01DE4378)).kind == 0) {
                if (D_003D4088[D_01DE4378].st == 1) {
                    func_0014E3F0(0x126, 0);
                    D_01DE4308 = (*(D_01DE4378 + D_003D4088)).icon;
                    D_003D40B0 = (*(D_01DE4378 + D_003D4088)).id;
                    D_009E9500 = (*(D_01DE4378 + D_003D4088)).count;
                    if (D_01DEDD90) {
                        if (D_009E9500 <= 0) {
                            D_009E9500 = 1;
                        }
                        if (D_009E9500 > 99) {
                            D_009E9500 = 99;
                        }
                    }
                    strcpy(D_009E9570, (*(D_003D4088 + D_01DE4378)).str);
                    task_set_next(func_00350250);
                } else {
                    if ((*(D_003D4088 + D_01DE4378)).st) {
                        task_set_next(func_0034F560);
                    }
                    return;
                }
            } else {
                task_set_next(func_0034F5A0);
                return;
            }
        }
        return;
    }
    if (k & 0x4000) {
        func_0014E3F0(0x13E, 0);
        func_00343580(func_003507F0);
    }
}
