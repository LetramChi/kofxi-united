/* 0x351000-0x351FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 a;
    u8 b[0x247];
} P_351300;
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

extern P_351300 D_009BDB51[];
extern T_350E10 teams[];
extern s16 D_01DE4310;
extern s32 D_009BDB94;
extern s32 D_009BDDDC;
extern s32 D_009E9478;
extern s32 D_01DDFE58;
extern s32 D_01DDFE60;
extern s32 D_01DFBEC0;
extern s8 *D_01DFBE80;
extern s8 D_00405490[];
extern s8 D_009E95A0;
extern s8 D_01DE4340;
extern u16 D_01DFBE90;
extern u8 D_009E9488;
extern u8 D_009E9490;
extern u8 D_01DE4338;

extern s32 func_002ED2F0(u8 *, s32, s32 *, u8 *);
extern s32 func_002ED460(void *, s32);
extern s32 func_002EDA40(s32 *, s32 *);
extern s32 func_00351300(void);
extern s32 func_00351390(void);
extern s8 *memset(s8 *, s32, s32);
extern void func_0010F948(s8 *, ...);
extern void func_00128EE0(s64);
extern void func_00346C60(s16);
extern void func_00350DC0(void);
extern void func_00351BB0(void);
extern void task_set_next(s8 *);

/* 0x351300 */
s32 func_00351300(void) {
    u8 from;
    u8 b[4];
    s32 n;
    func_00350DC0();
    if (func_002ED2F0(b, 4, &n, &from) && from != D_009E9490) {
        D_009BDB51[D_009E9488].a = b[0];
        return 1;
    }
    return 0;
}

/* 0x351390 */
s32 func_00351390(void) {
    u8 b[4];
    func_00350DC0();
    b[0] = teams[D_009E9490].ord[0];
    b[1] = teams[D_009E9490].ord[1];
    b[2] = teams[D_009E9490].ord[2];
    func_0010F948(D_00405490);
    return func_002ED460(b, 4) != 0;
}

/* 0x351BB0 */
void func_00351BB0(void) {
    if (func_002EDA40(&D_01DDFE60, &D_01DDFE58) == 7) {
        D_009E9478 = 0xFF000000;
        func_00128EE0((s64)D_01DFBEC0);
        D_01DE4310 = 0;
        D_01DE4340 = 0;
        memset(&D_009E95A0, 0, 0x14);
        D_01DE4338 = 0xFF;
        D_009BDB94 = 0;
        D_009BDDDC = 0;
        task_set_next(D_01DFBE80);
        return;
    }
    D_01DFBE90 += 1;
    if ((s32)D_01DFBE90 >= 0x708) {
        func_00346C60(9);
    }
}
