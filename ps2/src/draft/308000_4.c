/* 0x308000-0x308FFF, part 4: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 p[32];
    void *r;
} O_308980;
typedef struct N_308980 {
    s32 a;
    struct N_308980 *next;
    O_308980 *o;
} N_308980;
typedef struct N_3089D0 {
    s32 a;
    struct N_3089D0 *next;
    O_308980 *o;
} N_3089D0;
typedef struct N_308A80 {
    s32 a;
    struct N_308A80 *next;
    O_308980 *o;
} N_308A80;

extern N_308980 *D_01D347AC;
extern N_3089D0 *D_01D347B0;
extern N_308A80 *D_01D347B8;
extern s8 g_scene3d_lists[];

extern void *scene3d_object_find(void *, O_308980 *);
extern void scene3d_motions_link(void);
extern void scene3d_uv_motions_link(void);
extern void scene3d_color_motions_link(void);

/* 0x308980 */
void scene3d_motions_link(void) {
    N_308980 *n;
    for (n = D_01D347AC; n; n = n->next) {
        n->o->r = scene3d_object_find(g_scene3d_lists, n->o);
    }
}

/* 0x3089D0 */
void scene3d_uv_motions_link(void) {
    N_3089D0 *n;
    for (n = D_01D347B0; n; n = n->next) {
        n->o->r = scene3d_object_find(g_scene3d_lists, n->o);
    }
}

/* 0x308A80 */
void scene3d_color_motions_link(void) {
    N_308A80 *n;
    for (n = D_01D347B8; n; n = n->next) {
        n->o->r = scene3d_object_find(g_scene3d_lists, n->o);
    }
}
