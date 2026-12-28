/* 0x153000-0x153FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef union {
    struct {
        u32 ofs : 24;
        u32 ty : 8;
    } b;
    u32 w;
} EN_153640;
typedef struct {
    u32 n;
    EN_153640 e[1];
} HD_153640;

extern HD_153640 *D_0092EF70;
extern s32 g_stage_file;
extern s32 D_0092EF68;
extern s8 *D_0092EF78;
extern s8 *D_0092EF80;
extern s8 *D_0092EF88;
extern s8 g_stage_textures[];
extern s8 D_003DD118[];
extern s8 D_003DD130[];
extern s8 g_stage_loaded;
extern void *D_0092EF58;
extern void *g_scene3d_file;

extern s32 stage_picture_file_load(void);
extern s32 stage_3d_file_load(void);
extern s32 file_part(s32, s32);
extern s32 sprintf(s8 *, s8 *, ...);
extern void *syMalloc(s32);
extern void disc_file_read_checked(s8 *, void *, s32);
extern void scene3d_load(void);
extern void movie_add_with_tables(void *, s32, void *, s32, s32);
extern void file_slot_set(s32, void *);

/* 0x153640 */
s32 stage_picture_file_load(void) {
    s8 nm[0x20];
    u32 i;
    HD_153640 *p;
    u32 n;
    sprintf(nm, D_003DD118, g_stage_loaded);
    D_0092EF58 = syMalloc(0x380000);
    disc_file_read_checked(nm, D_0092EF58, 0x380000);
    file_slot_set(4, D_0092EF58);
    D_0092EF70 = (HD_153640 *)file_part(4, 0);
    D_0092EF68 = file_part(4, 1);
    if (g_stage_loaded == 4) {
        g_stage_file = file_part(4, 2);
    } else {
        g_stage_file = 0;
    }
    p = D_0092EF70;
    n = p->n;
    for (i = 0; i < n; i++) {
        u32 o = p->e[i].b.ofs;
        switch ((p->e[i].w >> 24) & 0xFF) {
        case 0:
            D_0092EF88 = ((s8 *)p) + o;
            break;
        case 1:
            D_0092EF80 = ((s8 *)p) + o;
            break;
        case 2:
            D_0092EF78 = ((s8 *)p) + o;
            break;
        case 3:
            movie_add_with_tables(p, 3, g_stage_textures, 1, 0x100);
            break;
        }
    }
    return 1;
}

/* 0x1537D0 */
s32 stage_3d_file_load(void) {
    s8 nm[0x20];
    sprintf(nm, D_003DD130, g_stage_loaded - 8);
    g_scene3d_file = syMalloc(0x380000);
    disc_file_read_checked(nm, g_scene3d_file, 0x380000);
    scene3d_load();
    return 1;
}
