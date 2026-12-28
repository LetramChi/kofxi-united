/* 0x30A000-0x30AFFF, part 5: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 p[0x24];
    s32 f;
    s8 q[0x130];
    s32 z;
} M_30A910;
typedef struct {
    s8 p[16];
    M_30A910 *m;
} O_30A910;

extern O_30A910 *D_01D33DC0[];
extern s32 D_01D11DE0;
extern s32 D_01D11DE4;
extern s32 D_01D11DE8;
extern s32 D_01D33BA8;
extern s32 D_01D34738;
extern s32 D_01D34740;
extern s32 D_01D34748;
extern s8 *D_01D320C0;
extern s8 D_01D32000[];
extern s8 D_01D32040[];
extern s8 D_01D32080[];

extern void scene3d_mesh_draw(O_30A910 *);
extern void scene3d_mesh_draw_whole(O_30A910 *);
extern void scene3d_mesh_draw_uv(O_30A910 *);
extern void scene3d_mesh_draw_whole_uv(O_30A910 *);
extern void scene3d_queue_tree(s32, s8 *, s32);
extern void scene3d_sorted_queue_clear(void);
extern void scene3d_queue_clear(void);
extern void scene3d_sorted_queue_draw(void);
extern void scene3d_queue_draw(void);
extern void scene3d_scenes_draw(s8 **);

/* 0x30A910 */
void scene3d_queue_draw(void) {
    O_30A910 **p = D_01D33DC0;
    while (D_01D33BA8--) {
        while (!*p) {
            p++;
        }
        if ((*p)->m->f & 0x8000000) {
            if ((*p)->m->z) {
                scene3d_mesh_draw_whole(*p);
            } else {
                scene3d_mesh_draw_whole_uv(*p);
            }
        } else {
            if ((*p)->m->z) {
                scene3d_mesh_draw(*p);
            } else {
                scene3d_mesh_draw_uv(*p);
            }
        }
        p++;
    }
}

/* 0x30AA00 */
void scene3d_scenes_draw(s8 **arg0) {
    scene3d_sorted_queue_clear();
    if ((D_01D34738 != -1) && (D_01D11DE0 == 0)) {
        D_01D320C0 = D_01D32000;
        scene3d_queue_clear();
        scene3d_queue_tree((s32)arg0, *arg0, 1 << D_01D34738);
        scene3d_queue_draw();
    }
    if ((D_01D34740 != -1) && (D_01D11DE4 == 0)) {
        D_01D320C0 = D_01D32040;
        scene3d_queue_clear();
        scene3d_queue_tree((s32)arg0, *arg0, 1 << D_01D34740);
        scene3d_queue_draw();
    }
    if ((D_01D34748 != -1) && (D_01D11DE8 == 0)) {
        D_01D320C0 = D_01D32080;
        scene3d_queue_clear();
        scene3d_queue_tree((s32)arg0, *arg0, 1 << D_01D34748);
        scene3d_queue_draw();
    }
    scene3d_sorted_queue_draw();
}
