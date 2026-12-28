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

extern void sceVu0MulMatrix(M_30AB40 *, M_30AB40 *, M_30AB40 *);
extern void sceVu0AddVector(F_30AB40 *, F_30AB40 *, void *);
extern void sceVu0TransMatrix(M_30AB40 *, M_30AB40 *, F_30AB40 *);
extern void sceVu0CopyVector(F_30AB40 *, F_30AB40 *);
extern void sceVu0CopyMatrix(M_30AB40 *, M_30AB40 *);
extern void sceVu0UnitMatrix(M_30AB40 *);
extern void sceVu0RotMatrixZ(M_30AB40 *, M_30AB40 *, f32);
extern void sceVu0RotMatrixX(M_30AB40 *, M_30AB40 *, f32);
extern void sceVu0RotMatrixY(M_30AB40 *, M_30AB40 *, f32);
extern void blend_mode_mix(void);
extern void blend_mode_add(void);
extern void scene3d_matrix_scale(M_30AB40 *, F_30AB40 *);
extern void scene3d_mesh_draw(void);
extern void scene3d_mesh_draw_uv(void);
extern void scene3d_sorted_queue_draw(void);
extern void scene3d_node_rest_matrix(s32, N_30AFD0 *);
extern void scene3d_node_matrix(s32, N_30AFD0 *);

/* 0x30A7E0 */
void scene3d_sorted_queue_draw(void) {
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
                blend_mode_mix();
                on = 0;
            }
        } else if (!on) {
            blend_mode_add();
            on = 1;
        }
        z = *q;
        y = *p;
        D_01D320C0 = z;
        if (y->x->k) {
            scene3d_mesh_draw();
        } else {
            scene3d_mesh_draw_uv();
        }
        p++;
        q++;
    }
    if (on) {
        blend_mode_mix();
    }
}

/* 0x30AFD0 */
void scene3d_node_matrix(s32 a, N_30AFD0 *n) {
    M_30AB40 r;
    M_30AB40 m;
    O_30AB40 *o = n->o;
    s32 i;
    if (o->on) {
        if (n->up) {
            sceVu0CopyMatrix(&D_01D31F40, &n->up->m);
            sceVu0CopyVector(&D_01D31EB0, &n->up->v);
        } else {
            sceVu0UnitMatrix(&D_01D31F40);
            D_01D31EB0.v[0] = 0.0f;
            D_01D31EB0.v[1] = 0.0f;
            D_01D31EB0.v[2] = 0.0f;
            D_01D31EB0.v[3] = 0.0f;
        }
        sceVu0UnitMatrix(&m);
        sceVu0TransMatrix(&m, &m, &o->t);
        scene3d_matrix_scale(&m, &o->s);
        sceVu0UnitMatrix(&r);
        for (i = 0; i < 3; i++) {
            if (o->r[i] > 3.141421318054199f) {
                o->r[i] -= 6.282842636108398f * (f32)(s32)((3.141421318054199f + o->r[i]) / 6.282842636108398f);
            } else if (o->r[i] < -3.141421318054199f) {
                o->r[i] += 6.282842636108398f * (f32) - (s32)((o->r[i] - 3.141421318054199f) / 6.282842636108398f);
            }
        }
        sceVu0RotMatrixX(&r, &r, o->r[0]);
        sceVu0RotMatrixY(&r, &r, o->r[1]);
        sceVu0RotMatrixZ(&r, &r, o->r[2]);
        sceVu0MulMatrix(&m, &m, &r);
        sceVu0MulMatrix(&D_01D31F40, &D_01D31F40, &m);
        sceVu0AddVector(&D_01D31EB0, &D_01D31EB0, o->r);
        sceVu0CopyVector(&n->v, &D_01D31EB0);
        sceVu0CopyMatrix(&n->m, &D_01D31F40);
        if (n->kid) {
            scene3d_node_rest_matrix(a, n->kid);
        }
    } else if (n->kid) {
        scene3d_node_matrix(a, n->kid);
    }
    if (n->sib) {
        scene3d_node_matrix(a, n->sib);
    }
}
