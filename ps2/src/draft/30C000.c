/* 0x30C000-0x30CFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    f32 v[4];
} F_30AB40;
typedef struct {
    s8 a[0x158];
    s32 k;
} O_30BF50;
typedef struct {
    s8 a[16];
    O_30BF50 *o;
    s8 b[0xA4];
    s8 *d;
} N_30BF50;
typedef struct {
    s8 a[0x20];
    N_30BF50 *n;
    s32 cnt;
    u32 step;
    F_30AB40 (*f)[6];
} H_30BF50;
typedef struct P_30C060 {
    s32 a;
    struct P_30C060 *next;
    H_30BF50 *h;
    u32 cur;
    u32 t;
} P_30C060;
typedef struct {
    s8 a[12];
    P_30C060 *p;
} G_30C060;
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
typedef struct N_30C110 {
    struct N_30C110 *prev;
    struct N_30C110 *next;
    struct N_30C110 *child;
    struct N_30C110 *up;
    M_307C60 *m;
    s8 q[0xC];
    s8 mx[0x40];
    s8 m60[0x50];
    s32 kB0;
    s32 kB4;
    s32 kB8;
    s32 kBC;
} N_30C110;
typedef struct N_30C780 {
    struct N_30C780 *prev;
    struct N_30C780 *next;
    struct N_30C780 *child;
    struct N_30C780 *up;
    M_307C60 *m;
    s8 q[0xC];
    s8 mx[0x40];
    s8 m60[0x50];
    s32 kB0;
    s32 kB4;
    s32 kB8;
    s32 kBC;
} N_30C780;
typedef struct {
    u32 a;
    u32 b;
    u32 c;
} U_30C780;
typedef struct {
    u32 k[4];
} Q_30C780;
typedef struct {
    s8 q[0x20];
    N_30C780 *n;
    u32 cnt;
    s32 k28;
    U_30C780 *k2C;
    f32 *k30;
} O_30C780;

extern s8 D_01D11E00;
extern u8 *g_scene3d_texture_kinds;

extern s8 *memcpy(s8 *, s8 *, s32);
extern void scene3d_mesh_key_set(P_30C060 *, s32);
extern void scene3d_mesh_keys_frame(G_30C060 *);
extern void scene3d_texture_change(N_30C110 *, u32);
extern void texture_scroll_right(s8 *, s32);
extern void texture_scroll_left(s8 *, s32);
extern void texture_scroll_up(s8 *, s32);
extern void texture_scroll_down(s8 *, s32);
extern void scene3d_texture_scroll(s8 *);
extern void scene3d_textures_scroll_frame(s8 *);
extern void scene3d_uv_move(O_30C780 *);

/* 0x30C060 */
void scene3d_mesh_keys_frame(G_30C060 *g) {
    P_30C060 *p;
    u32 i;
    for (p = g->p; p; p = p->next) {
        i = p->t / p->h->step;
        if (i != p->cur) {
            scene3d_mesh_key_set(p, i);
            p->cur = i;
        }
        p->t++;
        if (p->t >= p->h->cnt * p->h->step) {
            p->t = 0;
        }
    }
}

/* 0x30C110 */
void scene3d_texture_change(N_30C110 *o, u32 k) {
    M_307C60 *m = o->m;
    u32 t, c;
    u64 *p;
    ((u32 *)m->k17C)[0x18] = k;
    t = k < 7 ? (k << 16) / 4 / 64 + 0x3480 : 0x3B80;
    c = k < 7 ? (k << 10) / 4 / 64 + 0x3E80 : 0x3E9C;
    p = (u64 *)o->kB4;
    if (m->k158) {
        if (g_scene3d_texture_kinds[k] == 8) {
            p[6] = (u64)t | (u64)4 << 14 | (u64)0x13 << 20 | (u64)8 << 26 | (u64)8 << 30 | (u64)1 << 34 | (u64)0 << 35 |
                   (u64)c << 37 | (u64)0 << 51 | (u64)0 << 55 | (u64)0 << 56 | (u64)1 << 61;
        } else {
            p[6] = (u64)t | (u64)4 << 14 | (u64)0x14 << 20 | (u64)8 << 26 | (u64)8 << 30 | (u64)1 << 34 | (u64)0 << 35 |
                   (u64)c << 37 | (u64)0 << 51 | (u64)0 << 55 | (u64)0 << 56 | (u64)1 << 61;
        }
    } else {
        if (g_scene3d_texture_kinds[k] == 8) {
            p[6] = (u64)t | (u64)4 << 14 | (u64)0x13 << 20 | (u64)8 << 26 | (u64)8 << 30 | (u64)1 << 34 | (u64)1 << 35 |
                   (u64)c << 37 | (u64)0 << 51 | (u64)0 << 55 | (u64)0 << 56 | (u64)1 << 61;
        } else {
            p[6] = (u64)t | (u64)4 << 14 | (u64)0x14 << 20 | (u64)8 << 26 | (u64)8 << 30 | (u64)1 << 34 | (u64)1 << 35 |
                   (u64)c << 37 | (u64)0 << 51 | (u64)0 << 55 | (u64)0 << 56 | (u64)1 << 61;
        }
    }
}

/* 0x30C350 */
void texture_scroll_right(s8 *arg0, s32 arg1) {
    s32 var_s4;
    s32 temp_s3;
    s8 *var_s1;
    s8 *var_s2;

    var_s1 = arg0;
    temp_s3 = 0x100 - arg1;
    memcpy(&D_01D11E00, var_s1, 0x10000);
    var_s4 = 0;
    var_s2 = &D_01D11E00;
    do {
        memcpy(&var_s1[arg1], var_s2, temp_s3);
        memcpy(var_s1, &var_s2[temp_s3], arg1);
        var_s4 += 1;
        var_s2 += 0x100;
        var_s1 += 0x100;
    } while (var_s4 < 0x100);
}

/* 0x30C3F0 */
void texture_scroll_left(s8 *arg0, s32 arg1) {
    s32 var_s4;
    s32 temp_s3;
    s8 *var_s1;
    s8 *var_s2;

    var_s1 = arg0;
    temp_s3 = 0x100 - arg1;
    memcpy(&D_01D11E00, var_s1, 0x10000);
    var_s4 = 0;
    var_s2 = &D_01D11E00;
    do {
        memcpy(&var_s1[temp_s3], var_s2, arg1);
        memcpy(var_s1, &var_s2[arg1], temp_s3);
        var_s4 += 1;
        var_s2 += 0x100;
        var_s1 += 0x100;
    } while (var_s4 < 0x100);
}

/* 0x30C490 */
void texture_scroll_up(s8 *arg0, s32 arg1) {
    s32 temp_s1;
    s32 temp_s2;

    memcpy(&D_01D11E00, arg0, 0x10000);
    temp_s2 = arg1 << 8;
    temp_s1 = (0x100 - arg1) << 8;
    memcpy(arg0, &D_01D11E00 + temp_s2, temp_s1);
    memcpy(arg0 + temp_s1, &D_01D11E00, temp_s2);
}

/* 0x30C520 */
void texture_scroll_down(s8 *arg0, s32 arg1) {
    s32 temp_s1;
    s32 temp_s2;

    memcpy(&D_01D11E00, arg0, 0x10000);
    temp_s1 = arg1 << 8;
    temp_s2 = (0x100 - arg1) << 8;
    memcpy(arg0, &D_01D11E00 + temp_s2, temp_s1);
    memcpy(arg0 + temp_s1, &D_01D11E00, temp_s2);
}

/* 0x30C700 */
void scene3d_textures_scroll_frame(s8 *arg0) {
    s8 *temp_a0;
    u32 temp_a1;
    s8 *var_s0;

    var_s0 = FIELD(arg0, s8 *, 0x14);
    if (var_s0 != NULL) {
        do {
            if (!(FIELD(var_s0, s32, 0xC) & 0x10000000)) {
                temp_a1 = FIELD(var_s0, u32, 0x10) + 1;
                FIELD(var_s0, u32, 0x10) = temp_a1;
                temp_a0 = FIELD(var_s0, s8 *, 8);
                if (temp_a1 >= (u32)FIELD(temp_a0, u32, 4)) {
                    scene3d_texture_scroll(temp_a0);
                    FIELD((s32)var_s0, u32, 0x10) = 0U;
                }
            }
            var_s0 = FIELD(var_s0, s8 *, 4);
        } while (var_s0 != NULL);
    }
}

/* 0x30C780 */
void scene3d_uv_move(O_30C780 *o) {
    N_30C780 *n = o->n;
    u32 i, cnt;
    f32 f;
    U_30C780 *s;
    Q_30C780 *d;
    if (n->m->k158 == 0) {
        return;
    }
    f = o->k30[n->kB0];
    s = o->k2C;
    d = (Q_30C780 *)n->kB8 + 1;
    cnt = o->cnt;
    for (i = 0; i < cnt; i++, s++, d += 9) {
        d[0].k[3] = (u32)(f * s->a);
        d[3].k[3] = (u32)(f * s->b);
        d[6].k[3] = (u32)(f * s->c);
    }
}
