/* 0x30A000-0x30AFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[0x20];
    u32 mask;
    union {
        u32 w;
        struct {
            u32 n : 24;
            u32 h : 8;
        } b;
    } u;
} O_30A510;
typedef struct N_30A510 {
    s32 a;
    struct N_30A510 *sib;
    struct N_30A510 *kid;
    s32 c;
    O_30A510 *o;
} N_30A510;
typedef struct {
    f32 m[4][4];
} M_30AB40;
typedef struct {
    f32 v[4];
} F_30AB40;
typedef struct {
    s8 a[0xB0];
    F_30AB40 s;
    f32 r[4];
    F_30AB40 t;
    s8 b[0x4F];
    u8 on;
    s8 c[0x28];
    s32 k;
} O_30AB40;
typedef struct N_30AB40 {
    s32 a;
    struct N_30AB40 *sib;
    struct N_30AB40 *kid;
    struct N_30AB40 *up;
    O_30AB40 *o;
    s8 p[12];
    M_30AB40 m;
    s8 q[0x40];
    F_30AB40 v;
} N_30AB40;

extern F_30AB40 D_01D31EB0;
extern M_30AB40 D_01D31F40;
extern N_30A510 *D_01D33DC0[];
extern N_30A510 *D_01D34520[];
extern s32 D_01D320C0;
extern s32 D_01D33BA8;
extern s32 D_01D33BB0;
extern s32 D_01D33BC0[];

extern void func_00103418(M_30AB40 *, M_30AB40 *, M_30AB40 *);
extern void func_001038A8(F_30AB40 *, F_30AB40 *, void *);
extern void func_00103A48(M_30AB40 *, M_30AB40 *, F_30AB40 *);
extern void func_00103AC8(F_30AB40 *, F_30AB40 *);
extern void func_00103B18(M_30AB40 *, M_30AB40 *);
extern void func_00103CC0(M_30AB40 *);
extern void func_00103D90(M_30AB40 *, M_30AB40 *, f32);
extern void func_00103E80(M_30AB40 *, M_30AB40 *, f32);
extern void func_00103F78(M_30AB40 *, M_30AB40 *, f32);
extern void func_00309740(M_30AB40 *, F_30AB40 *);
extern void func_0030A510(s32, N_30A510 *, u32);
extern void func_0030AB40(s32, N_30AB40 *);

/* 0x30A510 */
void func_0030A510(s32 a, N_30A510 *n, u32 mask) {
    O_30A510 *o = n->o;
    s32 f;
    s32 k;
    if (mask & o->mask) {
        f = o->u.w;
        if (f & 0x3000000) {
            k = f & 0xFFFFFF;
            D_01D34520[k] = n;
            D_01D33BC0[k] = D_01D320C0;
            D_01D33BB0++;
        } else {
            k = f & 0xFFFFFF;
            D_01D33DC0[k] = n;
            D_01D33BA8++;
        }
    }
    if (n->kid) {
        func_0030A510(a, n->kid, mask);
    }
    if (n->sib) {
        func_0030A510(a, n->sib, mask);
    }
}

/* 0x30AB40 */
void func_0030AB40(s32 a, N_30AB40 *n) {
    M_30AB40 sm;
    M_30AB40 r;
    M_30AB40 m;
    F_30AB40 sv;
    O_30AB40 *o = n->o;
    s32 i;
    func_00103B18(&sm, &D_01D31F40);
    func_00103AC8(&sv, &D_01D31EB0);
    func_00103CC0(&m);
    func_00103A48(&m, &m, &o->t);
    func_00309740(&m, &o->s);
    func_00103CC0(&r);
    for (i = 0; i < 3; i++) {
        if (o->r[i] > 3.141421318054199f) {
            o->r[i] -= 6.282842636108398f * (f32)(s32)((3.141421318054199f + o->r[i]) / 6.282842636108398f);
        } else if (o->r[i] < -3.141421318054199f) {
            o->r[i] += 6.282842636108398f * (f32) - (s32)((o->r[i] - 3.141421318054199f) / 6.282842636108398f);
        }
    }
    func_00103E80(&r, &r, o->r[0]);
    func_00103F78(&r, &r, o->r[1]);
    func_00103D90(&r, &r, o->r[2]);
    func_00103418(&m, &m, &r);
    func_00103418(&D_01D31F40, &D_01D31F40, &m);
    func_001038A8(&D_01D31EB0, &D_01D31EB0, o->r);
    func_00103AC8(&n->v, &D_01D31EB0);
    func_00103B18(&n->m, &D_01D31F40);
    if (n->kid) {
        func_0030AB40(a, n->kid);
    }
    func_00103B18(&D_01D31F40, &sm);
    func_00103AC8(&D_01D31EB0, &sv);
    if (n->sib) {
        func_0030AB40(a, n->sib);
    }
}
