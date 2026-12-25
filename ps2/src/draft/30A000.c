/* 0x30A000-0x30AFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 p[0x24];
    s32 f;
    s8 q[0xE8];
    s32 k110;
    s32 k114;
    s32 k118;
    s32 n;
    s32 k120;
    s8 r[0x58];
    s32 k17C;
} M_30A190;
typedef struct {
    s8 p[16];
    M_30A190 *m;
    s8 q[12];
    s8 mx[0x94];
    s32 kB4;
    s32 kB8;
} O_30A190;

extern s32 D_009BE688;
extern s32 D_01D21E10;
extern s32 D_01D21E18;
extern s32 D_01D21E30;
extern s32 D_01D31EB0;
extern s32 D_01D31EB4;
extern s32 D_01D31EB8;
extern s32 D_01D31EBC;
extern s32 D_01D33BA8;
extern s32 D_01D33BB0;
extern s8 D_01D21E50[];
extern s8 D_01D31EC0[];
extern s8 D_01D31F00[];
extern s8 D_01D31F40[];
extern s8 D_01D33DC0[];
extern s8 D_01D34520[];
extern void *D_01D320C0;

extern s32 func_00103CC0(s8 *);
extern s32 func_00309A20(void *);
extern s32 func_0030AB40(s32 *, s32);
extern s32 func_0030ADB0(s32 *, s32);
extern void func_00102810(s32, s32);
extern void func_00103418(void *, void *, void *);
extern void func_0010CEE0(s32);
extern void func_00309770(s32);
extern void func_00309CA0(void *, void *, s32, s32);
extern void func_00309DC0(s32, void *, s32, s32);
extern void func_00309E20(s32, void *, s32, s32);
extern void func_0030A190(O_30A190 *);
extern void func_0030A2B0(O_30A190 *);
extern void func_0030A3F0(O_30A190 *);
extern void func_0030A730(void);
extern void func_0030A780(void);
extern void func_0030AD50(s32 *);
extern void func_0030AF70(s32 *);

/* 0x30A190 */
void func_0030A190(O_30A190 *o) {
    M_30A190 *m = o->m;
    s32 k;
    if (m->n) {
        func_00103418(D_01D31F00, D_01D320C0, o->mx);
        if (o->m->f & 0x4000000) {
            func_00103418(D_01D31F00, D_01D31F00, D_01D31EC0);
        }
        D_01D21E18 += m->n;
        k = m->k118;
        if (k == 0) {
            k = m->k114;
        }
        func_00309CA0(D_01D21E50, D_01D31F00, k, m->k110);
        func_00309770(m->k17C);
        k = m->n;
        func_00309DC0(o->kB8, D_01D21E50, m->k120, k);
        D_01D21E30 += m->n;
        func_0010CEE0(0);
        func_00102810(D_009BE688, o->kB4);
        D_01D21E10++;
    }
}

/* 0x30A2B0 */
void func_0030A2B0(O_30A190 *o) {
    M_30A190 *m = o->m;
    s32 k;
    if (m->n) {
        func_00103418(D_01D31F00, D_01D320C0, o->mx);
        if (o->m->f & 0x4000000) {
            func_00103418(D_01D31F00, D_01D31F00, D_01D31EC0);
        }
        if (m->k118 || !func_00309A20((s8 *)m + 0x30)) {
            D_01D21E18 += m->n;
            k = m->k118;
            if (k == 0) {
                k = m->k114;
            }
            func_00309CA0(D_01D21E50, D_01D31F00, k, m->k110);
            func_00309770(m->k17C);
            k = m->n;
            func_00309E20(o->kB8, D_01D21E50, m->k120, k);
            D_01D21E30 += m->n;
            func_0010CEE0(0);
            func_00102810(D_009BE688, o->kB4);
            D_01D21E10++;
        }
    }
}

/* 0x30A3F0 */
void func_0030A3F0(O_30A190 *o) {
    M_30A190 *m = o->m;
    s32 k;
    if (m->n) {
        func_00103418(D_01D31F00, D_01D320C0, o->mx);
        if (o->m->f & 0x4000000) {
            func_00103418(D_01D31F00, D_01D31F00, D_01D31EC0);
        }
        D_01D21E18 += m->n;
        k = m->k118;
        if (k == 0) {
            k = m->k114;
        }
        func_00309CA0(D_01D21E50, D_01D31F00, k, m->k110);
        func_00309770(m->k17C);
        k = m->n;
        func_00309E20(o->kB8, D_01D21E50, m->k120, k);
        D_01D21E30 += m->n;
        func_0010CEE0(0);
        func_00102810(D_009BE688, o->kB4);
        D_01D21E10++;
    }
}

/* 0x30A730 */
void func_0030A730(void) {
    s8 *var_a1;
    s32 var_a0;

    var_a0 = 0;
    var_a1 = D_01D34520;
    do {
        FIELD(var_a1, s32, 0) = 0;
        var_a0 += 8;
        FIELD(var_a1, s32, 4) = 0;
        FIELD(var_a1, s32, 8) = 0;
        FIELD(var_a1, s32, 0xC) = 0;
        FIELD(var_a1, s32, 0x10) = 0;
        FIELD(var_a1, s32, 0x14) = 0;
        FIELD(var_a1, s32, 0x18) = 0;
        FIELD(var_a1, s32, 0x1C) = 0;
        var_a1 += 0x20;
    } while (var_a0 < 0x80);
    D_01D33BB0 = 0;
}

/* 0x30A780 */
void func_0030A780(void) {
    s8 *var_a1;
    s32 var_a0;

    var_a0 = 0;
    var_a1 = D_01D33DC0;
    do {
        FIELD(var_a1, s32, 0) = 0;
        var_a0 += 8;
        FIELD(var_a1, s32, 4) = 0;
        FIELD(var_a1, s32, 8) = 0;
        FIELD(var_a1, s32, 0xC) = 0;
        FIELD(var_a1, s32, 0x10) = 0;
        FIELD(var_a1, s32, 0x14) = 0;
        FIELD(var_a1, s32, 0x18) = 0;
        FIELD(var_a1, s32, 0x1C) = 0;
        var_a1 += 0x20;
    } while (var_a0 < 0x1CE);
    FIELD(var_a1, s32, 0) = 0;
    FIELD(var_a1, s32, 4) = 0;
    FIELD(var_a1, s32, 8) = 0;
    FIELD(var_a1, s32, 0xC) = 0;
    FIELD(var_a1, s32, 0x10) = 0;
    D_01D33BA8 = 0;
    FIELD(var_a1, s32, 0x14) = 0;
}

/* 0x30AD50 */
void func_0030AD50(s32 *arg0) {
    s32 temp_a1;

    func_00103CC0(D_01D31F40);
    D_01D31EB0 = 0;
    D_01D31EB4 = 0;
    D_01D31EB8 = 0;
    D_01D31EBC = 0;
    temp_a1 = *arg0;
    if (temp_a1 != 0) {
        func_0030AB40(arg0, temp_a1);
    }
}

/* 0x30AF70 */
void func_0030AF70(s32 *arg0) {
    s32 temp_a1;

    func_00103CC0(D_01D31F40);
    D_01D31EB0 = 0;
    D_01D31EB4 = 0;
    D_01D31EB8 = 0;
    D_01D31EBC = 0;
    temp_a1 = *arg0;
    if (temp_a1 != 0) {
        func_0030ADB0(arg0, temp_a1);
    }
}
