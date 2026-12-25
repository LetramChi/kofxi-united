/* 0x307000-0x307FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 p[32];
    s8 name[32];
} O_307A00;
typedef struct N_307A00 {
    s32 a;
    struct N_307A00 *next;
    O_307A00 *o;
} N_307A00;
typedef struct {
    s32 a;
    s32 b;
    N_307A00 *first;
} L_307A00;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} V_307B90;

extern int *D_01D11DC0;
extern s32 D_009E9728;
extern s32 D_01D34720;
extern s32 D_01D34728;
extern s32 D_01D34730;
extern s32 D_01D34738;
extern s32 D_01D34740;
extern s32 D_01D34748;
extern s32 D_01D34750;
extern s32 D_01D34758;
extern s32 D_01D34760;
extern s32 D_01D34768;
extern s32 D_01D34770;
extern s32 D_01D34778;
extern s32 D_01D34780;
extern s32 D_01D34788;
extern s32 D_01D34790;
extern s32 D_01D347A0;
extern s32 D_01D347A4;
extern s32 D_01D347A8;
extern s32 D_01D347AC;
extern s32 D_01D347B0;
extern s32 D_01D347B4;
extern s32 D_01D347B8;
extern s32 D_01D347BC;
extern s8 D_004035B0[];
extern s8 D_009BDB53[];
extern s8 D_009BDC9D[];
extern s8 D_01D31E70[];
extern s8 D_01D347C0[];
extern s8 D_01D349C0[];
extern s8 D_01D34CC0[];
extern s8 D_01D34F40[];
extern s8 D_01D351C0[];
extern s8 D_01D35990[];
extern s8 D_01D36280[];
extern s8 D_01D37890[];
extern u8 D_0092F35B;
extern u8 D_009E95C0;
extern u8 D_009E9730;
extern u8 D_01DDE818;
extern u8 game_mode;
extern unsigned char D_01D11D48;
extern unsigned short D_01D11DB0;
extern void *D_01D11DB8;

extern /* a square of 128 by 128 of the picture: the GIF packet, its registers and the two corners (texture, colour and
          place) */
    void
    func_00307390(int, int);
extern O_307A00 *func_00307A00(L_307A00 *, s8 *, s32);
extern s32 func_00155DA0(s8 *, s32);
extern s32 func_00307040(s32);
extern s32 func_003076D0();
extern s32 func_00336A10(s32, s8);
extern s32 logos_show();
extern s32 memset(s8 *, s32, s32);
extern s32 sprintf(s8 *, s8 *, ...);
extern s32 strcmp(s8 *, s8 *);
extern u16 func_001A3420(s32, s32, s32);
extern void func_00103A48(s8 *, s8 *, V_307B90 *);
extern void func_00103CC0(s8 *);
extern void func_0014E3F0(s32, s32);
extern void func_001A3DB0(s8 *, void *);
extern void func_003058E0(void);
extern void func_00305940(void);
extern void func_003059E0(void (*)(void));
extern void func_00306C90(void);
extern void func_00307170(void);
extern void func_003079B0(void);
extern void func_00307A90(void);
extern void func_00307B90(void);
extern void func_00312140(void);
extern void func_003121B0(void);
extern void func_003122A0(void);
extern void logo_load(s32);
extern void scene_next();
extern void task_logos(s32);

/* 0x307040 */
s32 func_00307040(s32 arg0) {
    s32 temp_a2;
    u32 var_v0;

    temp_a2 = 0x248 * arg0;
    var_v0 = *(u8 *)((temp_a2 + D_009BDC9D) + (*(u8 *)(D_009BDB53 + temp_a2) << 5));
    if ((u8)D_0092F35B == 1) {
        var_v0 += 0x30;
    }
    return var_v0;
}

/* 0x307170 */
void func_00307170(void) {
    u16 k = func_001A3420(D_009E9730, 0, 0);
    if (k & 0x20) {
        func_0014E3F0(0x125, 0);
        func_00312140();
    } else if (k & 0x80) {
        func_0014E3F0(0x125, 0);
        func_003121B0();
    }
    func_003122A0();
    if (game_mode == 8) {
        if (k & 1) {
            func_0014E3F0(0x13E, 0);
            func_003058E0();
            return;
        }
        if (func_00336A10(0x4000, D_009E9730 + 1)) {
            func_0014E3F0(0x13E, 0);
            func_003058E0();
        }
    } else if (D_009E95C0 == 1 || D_009E95C0 == 2) {
        if (k & 1) {
            func_0014E3F0(0x13E, 0);
            func_003058E0();
        } else if (func_00336A10(0x4000, D_009E9730 + 1)) {
            func_0014E3F0(0x13E, 0);
            func_003058E0();
        }
    } else {
        if (k & 8) {
            func_00305940();
        } else if (func_00336A10(0x4000, D_009E9730 + 1)) {
            func_0014E3F0(0x13E, 0);
            D_01DDE818 = 0;
            func_003059E0(func_00306C90);
        }
    }
}

/* 0x307350 */
void logo_load(s32 n) {
    s8 b[0x100];
    sprintf(b, D_004035B0, n);
    func_001A3DB0(b, D_01D11DB8);
}

/* 0x307390 */
/* a square of 128 by 128 of the picture: the GIF packet, its registers and the two corners (texture coordinates, colour
 * and place) */
void func_00307390(int a, int b) {
    ((long *)D_01D11DC0)[0] = 0x1000000000000004;
    ((long *)D_01D11DC0)[1] = 0xE;
    ((long *)D_01D11DC0)[2] = 0;
    ((long *)D_01D11DC0)[3] = 0x3F;
    ((long *)D_01D11DC0)[4] = 0x20000005DC010000 | ((long)((D_01D11DB0 * 512) + 0x3480));
    ((long *)D_01D11DC0)[5] = 6;
    ((long *)D_01D11DC0)[6] = 0;
    ((long *)D_01D11DC0)[7] = 0x14;
    ((long *)D_01D11DC0)[8] = 5;
    ((long *)D_01D11DC0)[9] = 8;
    ((long *)D_01D11DC0)[10] = 0x60AB400000008001;
    ((long *)D_01D11DC0)[11] = 0x413413;
    D_01D11DC0[24] = 0;
    D_01D11DC0[25] = 0;
    D_01D11DC0[26] = 0;
    *(((int *)D_01D11DC0) + 27) = 0;
    D_01D11DC0[28] = 0x80;
    D_01D11DC0[29] = 0x80;
    D_01D11DC0[30] = 0x80;
    D_01D11DC0[31] = D_01D11D48;
    D_01D11DC0[32] = (a << 11) + 0x6C00;
    D_01D11DC0[33] = (b << 11) + 0x7200;
    D_01D11DC0[34] = 0x100;
    D_01D11DC0[35] = 0;
    ((int *)D_01D11DC0)[36] = 0x800;
    D_01D11DC0[37] = 0x800;
    D_01D11DC0[38] = 0;
    D_01D11DC0[39] = 0;
    D_01D11DC0[40] = 0x80;
    D_01D11DC0[41] = 0x80;
    D_01D11DC0[42] = 0x80;
    ((int *)D_01D11DC0)[43] = D_01D11D48;
    D_01D11DC0[44] = ((a + 1) << 11) + 0x6C00;
    D_01D11DC0[45] = ((b + 1) << 11) + 0x7200;
    D_01D11DC0[46] = 0x100;
    D_01D11DC0[47] = 0;
    D_01D11DC0 += 48;
}

/* 0x3079B0 */
void func_003079B0(void) {
    func_003076D0();
}

/* 0x3079C0 */
void task_logos(s32 arg0) {
    logos_show();
    D_009E9728 = 0;
    func_00155DA0((s8 *)scene_next, arg0);
}

/* 0x307A00 */
O_307A00 *func_00307A00(L_307A00 *l, s8 *s, s32 k) {
    N_307A00 *n;
    for (n = l->first; n; n = n->next) {
        if (strcmp(n->o->name, s) == 0) {
            if (k) {
                k--;
            } else {
                return n->o;
            }
        }
    }
    return 0;
}

/* 0x307A90 */
void func_00307A90(void) {
    D_01D347A0 = 0;
    D_01D347A4 = 0;
    D_01D347A8 = 0;
    D_01D347AC = 0;
    D_01D347B0 = 0;
    D_01D347B4 = 0;
    D_01D347B8 = 0;
    D_01D347BC = 0;
    memset(D_01D37890, 0, 0x16080);
    memset(D_01D36280, 0, 0x1608);
    memset(D_01D35990, 0, 0x8E8);
    memset(D_01D351C0, 0, 0x7D0);
    memset(D_01D34F40, 0, 0x280);
    memset(D_01D34CC0, 0, 0x280);
    memset(D_01D349C0, 0, 0x300);
    memset(D_01D347C0, 0, 0x200);
}

/* 0x307B90 */
void func_00307B90(void) {
    V_307B90 v;
    D_01D34790 = 0;
    D_01D34788 = -1;
    D_01D34780 = -1;
    D_01D34748 = 0;
    D_01D34740 = -1;
    D_01D34738 = -1;
    D_01D34778 = 0;
    D_01D34770 = 0;
    D_01D34768 = 0;
    D_01D34760 = 0;
    D_01D34758 = 0;
    D_01D34750 = 0;
    D_01D34730 = 0;
    D_01D34728 = 0;
    D_01D34720 = 0;
    func_00103CC0(D_01D31E70);
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 1.0f;
    v.w = 1.0f;
    func_00103A48(D_01D31E70, D_01D31E70, &v);
}
