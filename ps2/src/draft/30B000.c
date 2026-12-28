/* 0x30B000-0x30BFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 p0[0x20];
    f32 v20[4];
    s8 p30[0x70];
    f32 rx;
    f32 ry;
    f32 rz;
    s8 pAC[4];
    s32 fr;
} CM_30B260;
typedef struct {
    s8 a[16];
} V_30B980;
typedef struct {
    s8 p[0xB0];
    V_30B980 x;
    V_30B980 y;
    V_30B980 z;
    s8 q[0x4C];
    u8 k[3];
    u8 n;
    s8 r[16];
    V_30B980 *t[3];
} O_30B980;
typedef struct {
    s8 p[16];
    O_30B980 *o;
    s8 q[0x9C];
    s32 t;
} E_30B980;
typedef struct {
    f32 at;
    s32 b;
} S_30BB90;
typedef struct {
    s8 p[0x118];
    V_30B980 *v;
} O_30BB90;
typedef struct {
    u8 b0;
    s8 p0[0xF];
    s8 p[0x14];
    s32 f;
    s8 q0[8];
    s8 m30[0x90];
    f32 rx[3];
    s8 q1[0x14];
    s8 vE0[0x10];
    f32 r[3];
    s8 q2[4];
    s8 v100[0x10];
    u32 k110;
    s32 k114;
    s32 k118;
    u32 n;
    s32 k120;
    s32 k124;
    s32 k128;
    s8 q3[0x14];
    s32 k140[3];
    s8 q4[4];
    s32 k150;
    s8 q5[4];
    s32 k158;
    s8 q6[0x20];
    s32 k17C;
    s32 k180;
    s32 k184;
} M_307C60;
typedef struct {
    s8 q[0x40];
    void *n40;
    s32 k44;
    void *n48;
    s32 k4C;
    s32 k50;
} B_30BDD0;
typedef struct N_30BDD0 {
    struct N_30BDD0 *prev;
    struct N_30BDD0 *next;
    struct N_30BDD0 *child;
    struct N_30BDD0 *up;
    M_307C60 *m;
    B_30BDD0 *b;
    s8 q[8];
    s8 mx[0x40];
    s8 m60[0x50];
    s32 kB0;
    s32 kB4;
    s32 kB8;
    s32 kBC;
} N_30BDD0;

extern CM_30B260 *D_01D34768;
extern CM_30B260 *D_01D34770;
extern CM_30B260 *D_01D34778;
extern V_30B980 D_01D11DD0;
extern f32 D_003C06D0[];
extern f32 D_003C06E0[];
extern f32 D_003C06F0[];
extern f32 D_003C0700[];
extern f32 D_01D31E70[];
extern f32 D_01D31EC0[];
extern f32 D_01D31F80[];
extern f32 D_01D31FC0[];
extern f32 D_01D32000[];
extern f32 D_01D32040[];
extern f32 D_01D32080[];
extern s16 g_stage_state;
extern s16 D_0092EFDA;
extern s16 camera_ptr;
extern s16 D_009BDB22;
extern s32 *D_01D34720;
extern s32 *D_01D34728;
extern s32 *D_01D34730;
extern s32 *D_01D34750;
extern s32 *D_01D34758;
extern s32 *D_01D34760;
extern s32 D_01D34738;
extern s32 D_01D34740;
extern s32 D_01D34748;
extern s32 D_01D34780;
extern s32 D_01D34788;
extern s32 D_01D34790;
extern s8 *D_01D378A0;
extern s8 g_scene3d_nodes[];
extern u8 g_options_display;

extern s32 ps2_FlushCache(s32);
extern s32 memcpy(s32, s32, s32);
extern void sceVu0MulMatrix(void *, void *, void *);
extern void sceVu0InversMatrix(void *, void *);
extern void sceVu0ScaleVector(void *, void *, f32);
extern void sceVu0TransMatrix(void *, void *, void *);
extern void sceVu0CopyVector(V_30B980 *, V_30B980 *);
extern void sceVu0UnitMatrix(void *);
extern void sceVu0RotMatrixZ(void *, void *, f32);
extern void sceVu0RotMatrixX(void *, void *, f32);
extern void sceVu0RotMatrixY(void *, void *, f32);
extern void sceVu0CameraMatrix(void *, void *, void *, void *);
extern void sceVu0ViewScreenMatrix(void *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
extern void scene3d_node_matrix(s32, s8 *);
extern void scene3d_matrices(s8 **);
extern void scene3d_camera(void);
extern void scene3d_vector_divide(void *, void *);
extern void scene3d_node_animate(u8, E_30B980 *);
extern void scene3d_vector_copy(V_30B980 *, V_30B980 *);
extern void scene3d_skins_reset(void);
extern void scene3d_skin_points_clear(O_30BB90 *, S_30BB90 *, s32);
extern void scene3d_skin_points_add(M_307C60 *, void *, s32, s32);
extern void scene3d_skin_tree(s32, N_30BDD0 *);

/* 0x30B230 */
void scene3d_matrices(s8 **arg0) {
    s8 *temp_a1;

    temp_a1 = *arg0;
    if (temp_a1 != NULL) {
        scene3d_node_matrix((s32)arg0, temp_a1);
    }
}

/* 0x30B260 */
void scene3d_camera(void) {
    f32 v[4];
    f32 m[16];
    f32 dx;
    f32 dy;
    sceVu0ViewScreenMatrix(D_01D31F80, 568.66f, 1.0f, 1.0f, 2048.0f, 2048.0f, -2000.0f, 268435456.0f, 0.0001f, 10000.0f);
    dx = camera_ptr - 448;
    dy = D_009BDB22 - 224;
    dx -= g_stage_state;
    dy -= D_0092EFDA;
    D_003C06F0[0] = (D_003C06E0[0] = (dx * 45.0f) / 448.0f);
    D_003C06F0[1] = (D_003C06E0[1] = (-(3.5f * dy)) / 55.0f);
    D_003C06E0[1] = D_003C06E0[1] + 14.5f;
    if (D_01D34778) {
        sceVu0CameraMatrix(D_01D31FC0, D_003C06F0, D_003C0700, D_003C06D0);
        sceVu0UnitMatrix(m);
        scene3d_vector_divide(v, D_01D34778->v20);
        sceVu0ScaleVector(v, v, -1.0f);
        sceVu0TransMatrix(m, m, v);
        sceVu0RotMatrixZ(m, m, -D_01D34778->rz);
        sceVu0RotMatrixY(m, m, -D_01D34778->ry);
        sceVu0RotMatrixX(m, m, -D_01D34778->rx);
        sceVu0MulMatrix(D_01D31FC0, D_01D31FC0, m);
    } else {
        sceVu0CameraMatrix(D_01D31FC0, D_003C06E0, D_003C0700, D_003C06D0);
    }
    if (g_options_display) {
        sceVu0MulMatrix(D_01D31FC0, D_01D31FC0, D_01D31E70);
    }
    sceVu0MulMatrix(D_01D32080, D_01D31F80, D_01D31FC0);
    sceVu0UnitMatrix(D_01D31EC0);
    if (D_01D34778) {
        sceVu0RotMatrixX(D_01D31EC0, D_01D31EC0, D_01D34778->rx);
        sceVu0RotMatrixY(D_01D31EC0, D_01D31EC0, D_01D34778->ry);
        sceVu0RotMatrixZ(D_01D31EC0, D_01D31EC0, D_01D34778->rz);
    }
    if (D_01D34770) {
        sceVu0CameraMatrix(D_01D31FC0, D_003C06F0, D_003C0700, D_003C06D0);
        sceVu0UnitMatrix(m);
        scene3d_vector_divide(v, D_01D34770->v20);
        sceVu0ScaleVector(v, v, -1.0f);
        sceVu0TransMatrix(m, m, v);
        sceVu0RotMatrixZ(m, m, -D_01D34770->rz);
        sceVu0RotMatrixY(m, m, -D_01D34770->ry);
        sceVu0RotMatrixX(m, m, -D_01D34770->rx);
        sceVu0MulMatrix(D_01D31FC0, D_01D31FC0, m);
    } else {
        sceVu0CameraMatrix(D_01D31FC0, D_003C06E0, D_003C0700, D_003C06D0);
    }
    if (g_options_display) {
        sceVu0MulMatrix(D_01D31FC0, D_01D31FC0, D_01D31E70);
    }
    sceVu0MulMatrix(D_01D32040, D_01D31F80, D_01D31FC0);
    if (D_01D34768) {
        sceVu0CameraMatrix(D_01D31FC0, D_003C06F0, D_003C0700, D_003C06D0);
        sceVu0UnitMatrix(m);
        scene3d_vector_divide(v, D_01D34768->v20);
        sceVu0ScaleVector(v, v, -1.0f);
        sceVu0TransMatrix(m, m, v);
        sceVu0RotMatrixZ(m, m, -D_01D34768->rz);
        sceVu0RotMatrixY(m, m, -D_01D34768->ry);
        sceVu0RotMatrixX(m, m, -D_01D34768->rx);
        sceVu0MulMatrix(D_01D31FC0, D_01D31FC0, m);
    } else {
        sceVu0CameraMatrix(D_01D31FC0, D_003C06E0, D_003C0700, D_003C06D0);
    }
    if (g_options_display) {
        sceVu0MulMatrix(D_01D31FC0, D_01D31FC0, D_01D31E70);
    }
    sceVu0MulMatrix(D_01D32000, D_01D31F80, D_01D31FC0);
    if (D_01D34730) {
        if (D_01D34778->fr == 0) {
            D_01D34748 = D_01D34790;
            D_01D34730 = D_01D34760;
        } else if ((*D_01D34730) == D_01D34778->fr) {
            D_01D34730++;
            D_01D34748++;
        }
    }
    if (D_01D34728) {
        if (!D_01D34770->fr) {
            D_01D34740 = D_01D34788;
            D_01D34728 = D_01D34758;
        } else if ((*D_01D34728) == D_01D34770->fr) {
            D_01D34728++;
            D_01D34740++;
        }
    }
    if (D_01D34720) {
        if (D_01D34768->fr == 0) {
            D_01D34738 = D_01D34780;
            D_01D34720 = D_01D34750;
        } else if ((*D_01D34720) == D_01D34768->fr) {
            D_01D34720++;
            D_01D34738++;
        }
    }
}

/* 0x30B980 */
void scene3d_node_animate(u8 a, E_30B980 *e) {
    O_30B980 *o = e->o;
    u32 i;
    if (o->n) {
        for (i = 0; i < 3; i += 1) {
            u8 k = o->k[i];
            if (k) {
                V_30B980 *v = o->t[i];
                v += e->t;
                if (k == 1) {
                    scene3d_vector_copy(&o->z, v);
                } else if (k == 2) {
                    scene3d_vector_copy(&o->y, v);
                } else {
                    scene3d_vector_copy(&o->x, v);
                }
            }
        }
    }
}

/* 0x30BB20 */
void scene3d_skins_reset(void) {
    s8 *var_s0;
    s32 temp_a0;
    s8 *var_v1;

    var_s0 = g_scene3d_nodes;
    ps2_FlushCache(0);
    var_v1 = D_01D378A0;
    if (var_v1 != NULL) {
        do {
            temp_a0 = FIELD(var_v1, s32, 0x118);
            if (temp_a0 != 0) {
                memcpy(temp_a0, FIELD(var_v1, s32, 0x114), FIELD(var_v1, s32, 0x110) * 0x10);
            }
            var_s0 += 0xC0;
            var_v1 = FIELD(var_s0, s8 *, 0x10);
        } while (var_v1 != NULL);
    }
}

/* 0x30BB90 */
void scene3d_skin_points_clear(O_30BB90 *o, S_30BB90 *s, s32 n) {
    u32 t2337;
    V_30B980 *v = o->v;
    while (n--) {
        t2337 = s->at;
        s++;
        sceVu0CopyVector(&v[t2337], &D_01D11DD0);
    }
}

/* 0x30BDD0 */
void scene3d_skin_tree(s32 a, N_30BDD0 *o) {
    B_30BDD0 *b;
    s8 m180[0x40], m140[0x40], m100[0x40], mC0[0x40], m80[0x40], m40[0x40];
    b = o->b;
    if (b && b->k4C) {
        sceVu0InversMatrix(m140, ((N_30BDD0 *)b->n40)->mx);
        sceVu0MulMatrix(m100, m140, ((N_30BDD0 *)b->n48)->mx);
        sceVu0InversMatrix(m140, ((N_30BDD0 *)b->n48)->mx);
        sceVu0MulMatrix(mC0, m140, o->mx);
        sceVu0InversMatrix(m140, o->m60);
        sceVu0MulMatrix(m80, m140, ((N_30BDD0 *)b->n48)->m60);
        sceVu0InversMatrix(m40, m100);
        sceVu0MulMatrix(m180, m100, mC0);
        sceVu0MulMatrix(m180, m180, m80);
        sceVu0MulMatrix(m180, m180, m40);
        scene3d_skin_points_add(((N_30BDD0 *)b->n40)->m, m180, b->k50, b->k4C);
    }
    if (o->child) {
        scene3d_skin_tree(a, o->child);
    }
    if (o->next) {
        scene3d_skin_tree(a, o->next);
    }
}
