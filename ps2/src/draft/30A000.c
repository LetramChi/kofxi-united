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

extern s32 g_dma_gif;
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

extern s32 sceVu0UnitMatrix(s8 *);
extern s32 scene3d_box_off_screen(void *);
extern s32 scene3d_node_rest_matrix(s32 *, s32);
extern s32 scene3d_node_base_matrix(s32 *, s32);
extern void sceDmaSend(s32, s32);
extern void sceVu0MulMatrix(void *, void *, void *);
extern void ps2_FlushCache(s32);
extern void scene3d_texture_use(s32);
extern void scene3d_points_to_screen(void *, void *, s32, s32);
extern void scene3d_points_to_packet_48(s32, void *, s32, s32);
extern void scene3d_points_to_packet_32(s32, void *, s32, s32);
extern void scene3d_mesh_draw_whole(O_30A190 *);
extern void scene3d_mesh_draw_uv(O_30A190 *);
extern void scene3d_mesh_draw_whole_uv(O_30A190 *);
extern void scene3d_sorted_queue_clear(void);
extern void scene3d_queue_clear(void);
extern void scene3d_rest_matrices(s32 *);
extern void scene3d_base_matrices(s32 *);

/* 0x30A190 */
void scene3d_mesh_draw_whole(O_30A190 *o) {
    M_30A190 *m = o->m;
    s32 k;
    if (m->n) {
        sceVu0MulMatrix(D_01D31F00, D_01D320C0, o->mx);
        if (o->m->f & 0x4000000) {
            sceVu0MulMatrix(D_01D31F00, D_01D31F00, D_01D31EC0);
        }
        D_01D21E18 += m->n;
        k = m->k118;
        if (k == 0) {
            k = m->k114;
        }
        scene3d_points_to_screen(D_01D21E50, D_01D31F00, k, m->k110);
        scene3d_texture_use(m->k17C);
        k = m->n;
        scene3d_points_to_packet_48(o->kB8, D_01D21E50, m->k120, k);
        D_01D21E30 += m->n;
        ps2_FlushCache(0);
        sceDmaSend(g_dma_gif, o->kB4);
        D_01D21E10++;
    }
}

/* 0x30A2B0 */
void scene3d_mesh_draw_uv(O_30A190 *o) {
    M_30A190 *m = o->m;
    s32 k;
    if (m->n) {
        sceVu0MulMatrix(D_01D31F00, D_01D320C0, o->mx);
        if (o->m->f & 0x4000000) {
            sceVu0MulMatrix(D_01D31F00, D_01D31F00, D_01D31EC0);
        }
        if (m->k118 || !scene3d_box_off_screen((s8 *)m + 0x30)) {
            D_01D21E18 += m->n;
            k = m->k118;
            if (k == 0) {
                k = m->k114;
            }
            scene3d_points_to_screen(D_01D21E50, D_01D31F00, k, m->k110);
            scene3d_texture_use(m->k17C);
            k = m->n;
            scene3d_points_to_packet_32(o->kB8, D_01D21E50, m->k120, k);
            D_01D21E30 += m->n;
            ps2_FlushCache(0);
            sceDmaSend(g_dma_gif, o->kB4);
            D_01D21E10++;
        }
    }
}

/* 0x30A3F0 */
void scene3d_mesh_draw_whole_uv(O_30A190 *o) {
    M_30A190 *m = o->m;
    s32 k;
    if (m->n) {
        sceVu0MulMatrix(D_01D31F00, D_01D320C0, o->mx);
        if (o->m->f & 0x4000000) {
            sceVu0MulMatrix(D_01D31F00, D_01D31F00, D_01D31EC0);
        }
        D_01D21E18 += m->n;
        k = m->k118;
        if (k == 0) {
            k = m->k114;
        }
        scene3d_points_to_screen(D_01D21E50, D_01D31F00, k, m->k110);
        scene3d_texture_use(m->k17C);
        k = m->n;
        scene3d_points_to_packet_32(o->kB8, D_01D21E50, m->k120, k);
        D_01D21E30 += m->n;
        ps2_FlushCache(0);
        sceDmaSend(g_dma_gif, o->kB4);
        D_01D21E10++;
    }
}

/* 0x30A730 */
void scene3d_sorted_queue_clear(void) {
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
void scene3d_queue_clear(void) {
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
void scene3d_rest_matrices(s32 *arg0) {
    s32 temp_a1;

    sceVu0UnitMatrix(D_01D31F40);
    D_01D31EB0 = 0;
    D_01D31EB4 = 0;
    D_01D31EB8 = 0;
    D_01D31EBC = 0;
    temp_a1 = *arg0;
    if (temp_a1 != 0) {
        scene3d_node_rest_matrix(arg0, temp_a1);
    }
}

/* 0x30AF70 */
void scene3d_base_matrices(s32 *arg0) {
    s32 temp_a1;

    sceVu0UnitMatrix(D_01D31F40);
    D_01D31EB0 = 0;
    D_01D31EB4 = 0;
    D_01D31EB8 = 0;
    D_01D31EBC = 0;
    temp_a1 = *arg0;
    if (temp_a1 != 0) {
        scene3d_node_base_matrix(arg0, temp_a1);
    }
}
