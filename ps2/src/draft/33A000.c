/* 0x33A000-0x33AFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 p[0xDC];
    u32 f;
} O_33A9B0;
typedef struct {
    u8 a;
    u8 b;
} PRE_134970;
typedef struct {
    u8 on;
    s8 r[0x247];
} P_33A9B0;
typedef struct {
    s16 x;
    s16 y;
    u8 b[28];
} M_33AC10;
typedef struct {
    u8 p[3];
    s8 last;
    s8 q[0x154];
    M_33AC10 m[7];
    s8 r[0x10];
} T_33AC10;

extern P_33A9B0 D_009BDB57[];
extern T_33AC10 teams[];
extern s16 D_009BDB66;
extern s16 D_009BDDAE;
extern s32 D_0092F0F8;
extern s32 D_009B6DC0;
extern s32 D_01D4D918;
extern s32 D_01DDE8D0;
extern s32 D_01DDE8D8;
extern s32 jtbl_01D11D40;
extern s8 D_009BDAB8;
extern s8 D_009BDAB9;
extern s8 D_009BDB53[];
extern s8 D_009BDB5A;
extern s8 D_009BDCAA[];
extern s8 D_009BDDA2;
extern s8 sides_in_play;
extern u8 D_009BDAE0;
extern u8 D_009CB240;
extern u8 D_009CB241;
extern u8 D_009CB243;
extern u8 D_009CB244;
extern u8 D_009CB288;
extern u8 D_009E9748;
extern u8 game_mode;

extern s32 func_0014CC60();
extern s32 func_0014D1F0();
extern s32 func_00155A10();
extern s32 func_00156350(s8 *, s32 (*)());
extern s32 func_001A0430();
extern s32 func_001A0910();
extern s32 func_001A0B80(s32);
extern s32 func_001A1C70();
extern s32 func_001A4B00();
extern s32 func_00305940();
extern s32 func_00306FE0(s32);
extern s32 func_0032C7D0();
extern s32 func_0032FC40();
extern s32 func_0033A220(void);
extern s32 func_0033A390();
extern s32 func_0033A5F0();
extern s32 func_0033A6F0();
extern s32 func_0033A750();
extern s32 func_0033A790();
extern s32 func_0033A8D0();
extern s32 func_0033A950();
extern s32 func_0033AD30();
extern s32 func_0033BA10();
extern s32 func_0033BA40();
extern s32 njSetBackColor(s32, s32, s32);
extern s32 task_set(s8 *);
extern u8 func_00189E50(u32);
extern u8 func_0033A9B0(O_33A9B0 *, PRE_134970 *, u8);
extern u8 func_0033AAA0(O_33A9B0 *, u8);
extern void func_00130B80();
extern void func_002FF690();
extern void func_0033A290(void);
extern void func_0033A510(void);
extern void func_0033AB40(void);
extern void func_0033AC10(void);

/* 0x33A220 */
s32 func_0033A220(void) {
    func_0033A790();
    func_0033A8D0();
    func_0033A950();
    func_0033AD30();
    func_0033BA40();
    D_01DDE8D8 = 0;
    D_01DDE8D0 = 0;
    if (func_0033A750() != 0) {
        func_0033A6F0();
    }
    func_00305940();
    return 1;
}

/* 0x33A290 */
void func_0033A290(void) {
    s32 temp_a0;

    func_0033BA10();
    func_00155A10();
    func_001A4B00();
    func_0032C7D0();
    func_0014D1F0();
    func_0014CC60();
    func_001A0430();
    func_0033A5F0();
    D_009BDAE0 |= 2;
    func_001A0B80(0);
    func_001A0B80(1);
    func_00305940();
    D_009B6DC0 = 0;
    D_0092F0F8 = 0;
    temp_a0 = D_01D4D918;
    D_01D4D918 = temp_a0 & ~4;
    func_00306FE0(temp_a0);
    func_001A1C70();
    if ((D_009CB288 != 0) && (func_0033A390() != 0)) {
        func_00156350((s8 *)func_002FF690, func_0032FC40);
        return;
    }
    func_0032FC40();
}

/* 0x33A510 */
void func_0033A510(void) {
    func_001A4B00();
    func_0032C7D0();
    func_001A0910();
    func_001A0430();
    D_009BDAB9 = 1;
    D_009BDAB8 = 1;
    D_009BDDA2 = 1;
    D_009BDB5A = 1;
    D_009BDDAE = 0;
    D_009BDB66 = 0;
    sides_in_play = 3;
    func_0033A5F0();
    func_0033BA10();
    D_01DDE8D8 = 0;
    D_01DDE8D0 = 0;
    func_00155A10();
    func_0014D1F0();
    task_set((s8 *)func_00130B80);
    func_00305940();
    jtbl_01D11D40 = 0;
    njSetBackColor(0, 0, 0);
    D_009B6DC0 = 0;
    D_0092F0F8 = 0;
}

/* 0x33A9B0 */
u8 func_0033A9B0(O_33A9B0 *o, PRE_134970 *w, u8 v) {
    if (game_mode != 8) {
        return v;
    }
    if (D_009CB240 != 2 && D_009CB241 != 0xB && D_009CB243 == 1 && D_009BDB57[func_00189E50(o->f)].on == 0) {
        if (v > 4) {
            v = w->b = 6;
        } else {
#ifdef KOFXI_PORT
            /* a real counter makes a 1 a 3 and a 2 a 4; the console gives 4 for all, and some reactions are others */
            v = w->b = v & 1 ? 3 : 4;
#else
            v = w->b = 4;
#endif
        }
    }
    return v;
}

/* 0x33AAA0 */
u8 func_0033AAA0(O_33A9B0 *o, u8 v) {
    if (game_mode != 8) {
        return v;
    }
    if (D_009CB240 != 2 && D_009CB241 != 0xB && D_009CB243 == 1 && D_009BDB57[(o->f & 0xC) >> 2].on == 0) {
        v = 6;
    }
    return v;
}

/* 0x33AB40 */
void func_0033AB40(void) {
    s32 temp_a2;

    if (game_mode == 8) {
        switch (D_009CB244) {
        case 2:
            D_01DDE8D8 = 0x3C;
            return;
        case 3:
            if ((D_009CB240 == 0) && (D_009CB241 != 0xB)) {
                temp_a2 = (s8)(D_009E9748 ^ 1) * 0x248;
                *(s16 *)((*(s8 *)(D_009BDB53 + temp_a2) << 5) + (D_009BDCAA + temp_a2)) = -1;
            }
            break;
        }
    }
}

/* 0x33AC10 */
void func_0033AC10(void) {
    s8 i;
    if (D_009CB244 != 3) {
        T_33AC10 *t = teams;
        for (i = 0; i < 2; ++t) {
            0 [t->m].y = 0x70;
            t->m[0].x = 0x70;
            i++;
            t->m[1].x = (t->m[1].y = 0x70);
            t->m[2].x = (t->m[2].y = 0x70);
        }

    } else {
        T_33AC10 *t = teams;
        i = 0;
        if (i < 2) {
            for (; (u16)(i < 2); i += 1) {
                t->m[0].y = 0x70;
                t->m[0].x = 0x70;
                t->m[1].x = (t->m[1].y = 0x70);
                t->m[2].x = (t->m[2].y = 0x70);
                t += 1;
            }
        }
        if ((D_009CB240 == 0) && (D_009CB241 != 0xB)) {
            i = D_009E9748 ^ 1;
            teams[i].last[teams[i].m].y = -1;
        }
    }
}
