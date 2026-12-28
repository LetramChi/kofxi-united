/* 0x308000-0x308FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 a[32];
    s8 b[32];
    s32 x;
    s32 y;
    s32 z;
} O_3088A0;
typedef struct N_3088A0 {
    s32 a;
    struct N_3088A0 *next;
    O_3088A0 *o;
} N_3088A0;
typedef struct {
    s32 p[4];
    s8 *o;
    s32 r;
    s8 q[0xA8];
} E_3088A0;

extern E_3088A0 g_scene3d_nodes[];
extern N_3088A0 *D_01D347A8;
extern s8 g_scene3d_lists[];

extern s32 scene3d_motion_find(void *, s8 *, s32);
extern s32 scene3d_object_find(void *, s8 *);
extern s32 scene3d_node_last(s32);
extern void scene3d_skins_link(void);

/* 0x3088A0 */
void scene3d_skins_link(void) {
    N_3088A0 *n;
    E_3088A0 *e;
    for (n = D_01D347A8; n; n = n->next) {
        n->o->x = scene3d_object_find(g_scene3d_lists, n->o->a);
        n->o->y = scene3d_object_find(g_scene3d_lists, n->o->b);
        n->o->z = scene3d_node_last(n->o->x);
    }
    for (e = g_scene3d_nodes; e->o; e++) {
        e->r = scene3d_motion_find(g_scene3d_lists, e->o, 0);
        if (scene3d_motion_find(g_scene3d_lists, e->o, 1)) {
            *(s32 *)1 = 1;
        }
    }
}
