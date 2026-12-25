/* 0x34D000-0x34DFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    u8 on;
    s8 a[33];
    s8 b[34];
    u16 c[33];
    u16 d[33];
} R_34D130;
typedef struct {
    s8 a[26];
    s8 b[190];
} I_34D130;
typedef struct {
    s32 a;
    s32 n;
    u8 h[0x98];
    I_34D130 it[20];
} Z_34D130;

extern R_34D130 *D_003D4090;
extern Z_34D130 D_01DEDDC0;
extern s32 D_009BD9C0;
extern s32 D_009E9478;
extern s32 D_01DDFE50;
extern s32 D_01DFBEB0;
extern s32 D_01DFBEB4;
extern s32 D_01DFBEB8;
extern s8 *D_003D40A0;
extern s8 *D_01DDEAB8;
extern s8 *D_01DDEAD0;
extern s8 D_003D4310[];
extern s8 D_003D4420[];
extern s8 D_00405240[];
extern s8 D_009E9738;
extern s8 D_01DDFF04[];
extern s8 D_01DDFF88[];
extern s8 D_01DE1158[];
extern s8 D_01DE21D0[];

extern s32 func_0010F948(s8 *);
extern s32 func_0014CC60();
extern s32 func_0014D1F0();
extern s32 func_00154700();
extern s32 func_00155A10();
extern s32 func_00156350(s8 *, s8 *);
extern s32 func_001A4610(s32);
extern s32 func_001A4910();
extern s32 func_002099E0(s8 *, s32);
extern s32 func_00300F30();
extern s32 func_00347260(s8 *);
extern s32 njSetBackColor(s32, s32, s32);
extern void *memcpy(void *, void *, u32);
extern void func_0015DB00();
extern void func_00209AB0();
extern void func_0020D730(u16 *, s8 *);
extern void func_003433F0();
extern void func_00346F30();
extern void func_00347010();
extern void func_0034D130(void);
extern void func_0034D2A0(void);
extern void func_0034D4D0(void);
extern void func_0034D590(void);
extern void func_0034D5E0();
extern void func_0034DBA0(void);
extern void func_0034DBF0();
extern void func_0034DF90(void);
extern void func_0034DFA0(void);
extern void task_set_next(void *);

/* 0x34D130 */
void func_0034D130(void) {
    u16 i;
    Z_34D130 *z = (Z_34D130 *)(&D_01DEDDC0);
    if (z->n) {
        for (i = 0; i < z->n; i++) {
            I_34D130 *q;
            D_003D4090[i + 10].on = 0xFF;
            q = &z->it[i + 10];
            memcpy(D_003D4090[i + 10].a, q->a, 16);
            D_003D4090[i + 10].a[15] = 0;
            memcpy(D_003D4090[i + 10].b, q->b, 16);
            D_003D4090[i + 10].b[15] = 0;
            func_0020D730(D_003D4090[i + 10].c, D_003D4090[i + 10].a);
            func_0020D730(D_003D4090[i + 10].d, D_003D4090[i + 10].b);
        }
    }
    task_set_next(func_0034D130);
    func_0034D2A0();
}

/* 0x34D4D0 */
void func_0034D4D0(void) {
    func_0010F948(D_00405240);
    func_00154700();
    func_00300F30();
    D_009E9738 = 0;
    func_00155A10();
    D_01DFBEB0 = 0;
    D_01DFBEB4 = 0;
    D_01DFBEB8 = 0;
    njSetBackColor(0, 0, 0);
    func_0014D1F0();
    func_0014CC60();
    D_009E9478 = 0x100;
    func_001A4610(0);
    func_001A4910();
    D_009BD9C0 = 0;
    func_002099E0((s8 *)func_003433F0, 0);
    func_00156350((s8 *)func_00209AB0, (s8 *)func_0034D590);
}

/* 0x34D590 */
void func_0034D590(void) {
    D_01DDEAB8 = D_01DDFF04;
    D_01DDEAD0 = D_003D4310;
    D_003D40A0 = D_01DE1158;
    func_00156350((s8 *)func_00346F30, (s8 *)func_0034D5E0);
}

/* 0x34DBA0 */
void func_0034DBA0(void) {
    D_009E9478 = 0x100;
    D_01DDEAB8 = D_01DDFF88;
    D_01DDEAD0 = D_003D4420;
    D_003D40A0 = D_01DE21D0;
    func_00156350((s8 *)func_00346F30, (s8 *)func_0034DBF0);
}

/* 0x34DF90 */
void func_0034DF90(void) {
    func_00347260((s8 *)func_0034DFA0);
}

/* 0x34DFA0 */
void func_0034DFA0(void) {
    D_009E9478 = 0x01000000;
    if (D_01DDFE50 == 2) {
        func_00156350((s8 *)func_00347010, (s8 *)func_0034D4D0);
        return;
    }
    func_00156350((s8 *)func_00347010, (s8 *)func_0015DB00);
}
