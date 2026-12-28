/* 0x30B000-0x30BFFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} V_307B90;
typedef struct {
    s8 pad[0x24];
    s32 flags;
    s8 p2[0x10C];
    u32 n;
} O_30BA60;
typedef struct {
    s8 pad[0x10];
    O_30BA60 *o;
    s8 p2[0x9C];
    s32 t;
    s8 p3[12];
} E_30BA60;
typedef struct {
    f32 at;
    f32 b;
} S_30BCC0;
typedef struct {
    s8 a[16];
} V_30B980;
typedef struct {
    s8 p[0x114];
    V_30B980 *w;
    V_30B980 *v;
} O_30BCC0;

extern E_30BA60 g_scene3d_nodes[];

extern /* copy four words (Sony's, in assembler) */
    asm void
    scene3d_vector_copy(void *, void *);
extern s32 scene3d_skin_points_clear(s32, s32, s32);
extern void sceVu0ApplyMatrix(V_30B980 *, void *, V_30B980 *);
extern void sceVu0DivVector(V_307B90 *, V_307B90 *, f32);
extern void sceVu0AddVector(V_30B980 *, V_30B980 *, V_30B980 *);
extern void sceVu0ScaleVector(V_30B980 *, V_30B980 *, f32);
extern void sceVu0CopyVector(V_307B90 *, void *);
extern void scene3d_vector_divide(V_307B90 *, s8 *);
extern void scene3d_node_animate(s32, E_30BA60 *);
extern void scene3d_nodes_animate(s32);
extern void scene3d_skin_tree_clear(s32, void *);
extern void scene3d_skin_points_add(O_30BCC0 *, void *, S_30BCC0 *, s32);

/* 0x30B940 */
void scene3d_vector_divide(V_307B90 *v, s8 *o) {
    sceVu0CopyVector(v, o + 0x30);
    sceVu0DivVector(v, v, v->w);
}

/* 0x30BA50 */
/* copy four words (Sony's sceVu0CopyVector, in assembler) */
asm void scene3d_vector_copy(void *d, void *s) {
    .set noreorder lq a2, 0(a1)jr ra sq a2, 0(a0)
}

/* 0x30BA60 */
void scene3d_nodes_animate(s32 a) {
    E_30BA60 *e;
    for (e = g_scene3d_nodes; e->o; e++) {
        scene3d_node_animate(a, e);
        if (!(e->o->flags & 0x10000000)) {
            e->t++;
            if ((u32)e->t >= e->o->n) {
                e->t = 0;
                if (e->o->flags & 0x20000000) {
                    e->o->flags |= 0x10000000;
                }
            }
        }
    }
}

/* 0x30BC40 */
void scene3d_skin_tree_clear(s32 arg0, void *arg1) {
    s32 temp_a2;
    void *temp_a1;
    void *temp_a1_2;
    void *temp_v1;

    temp_v1 = FIELD(arg1, void *, 0x14);
    if (temp_v1 != NULL) {
        temp_a2 = FIELD(temp_v1, s32, 0x4C);
        if (temp_a2 != 0) {
            scene3d_skin_points_clear(FIELD(FIELD(temp_v1, void *, 0x40), s32, 0x10), FIELD(temp_v1, s32, 0x50), temp_a2);
        }
    }
    temp_a1 = FIELD(arg1, void *, 8);
    if (temp_a1 != NULL) {
        scene3d_skin_tree_clear(arg0, temp_a1);
    }
    temp_a1_2 = FIELD(arg1, void *, 4);
    if (temp_a1_2 != NULL) {
        scene3d_skin_tree_clear(arg0, temp_a1_2);
    }
}

/* 0x30BCC0 */
void scene3d_skin_points_add(O_30BCC0 *o, void *m, S_30BCC0 *s, s32 n) {
    V_30B980 t;
    V_30B980 *v = o->v;
    V_30B980 *w = o->w;
    u32 i;
    f32 k;
    while (n--) {
        i = s->at;
        k = s->b;
        k /= 100.0f;
        s++;
        sceVu0ApplyMatrix(&t, m, &w[i]);
        sceVu0ScaleVector(&t, &t, k);
        sceVu0AddVector(&v[i], &v[i], &t);
    }
}
