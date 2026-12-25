/* 0x30A000-0x30AFFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[0x24];
    s32 f;
    s8 b[0x130];
    s32 k;
} X_30A7E0;
typedef struct {
    s8 a[16];
    X_30A7E0 *x;
} Y_30A7E0;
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
typedef struct N_30AFD0 {
    s32 a;
    struct N_30AFD0 *sib;
    struct N_30AFD0 *kid;
    struct N_30AFD0 *up;
    O_30AB40 *o;
    s8 p[12];
    M_30AB40 m;
    s8 q[0x40];
    F_30AB40 v;
} N_30AFD0;

extern F_30AB40 D_01D31EB0;
extern M_30AB40 D_01D31F40;
extern Y_30A7E0 *D_01D34520[];
extern s32 D_01D320C0;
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
extern void func_001A77F0(void);
extern void func_001A79B0(void);
extern void func_00309740(M_30AB40 *, F_30AB40 *);
extern void func_00309EC0(void);
extern void func_0030A2B0(void);
extern void func_0030A7E0(void);
extern void func_0030AB40(s32, N_30AFD0 *);
extern void func_0030AFD0(s32, N_30AFD0 *);

/* 0x30A7E0 */
void func_0030A7E0(void) {
    Y_30A7E0 **p;
    s32 *q;
    s32 on;
    Y_30A7E0 *y;
    s32 z;
    on = 0;
    p = D_01D34520;
    q = D_01D33BC0;
    while (D_01D33BB0--) {
        while (!*p) {
            p++;
            q++;
        }
        if ((*p)->x->f & 0x1000000) {
            if (on) {
                func_001A77F0();
                on = 0;
            }
        } else if (!on) {
            func_001A79B0();
            on = 1;
        }
        z = *q;
        y = *p;
        D_01D320C0 = z;
        if (y->x->k) {
            func_00309EC0();
        } else {
            func_0030A2B0();
        }
        p++;
        q++;
    }
    if (on) {
        func_001A77F0();
    }
}

/* 0x30AFD0 */
void func_0030AFD0(s32 a, N_30AFD0 *n) {
    M_30AB40 r;
    M_30AB40 m;
    O_30AB40 *o = n->o;
    s32 i;
    if (o->on) {
        if (n->up) {
            func_00103B18(&D_01D31F40, &n->up->m);
            func_00103AC8(&D_01D31EB0, &n->up->v);
        } else {
            func_00103CC0(&D_01D31F40);
            D_01D31EB0.v[0] = 0.0f;
            D_01D31EB0.v[1] = 0.0f;
            D_01D31EB0.v[2] = 0.0f;
            D_01D31EB0.v[3] = 0.0f;
        }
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
    } else if (n->kid) {
        func_0030AFD0(a, n->kid);
    }
    if (n->sib) {
        func_0030AFD0(a, n->sib);
    }
}
