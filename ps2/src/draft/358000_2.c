/* 0x358000-0x358FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 p[0x10];
    s32 *w;
} K_358140;

extern s8 D_00405640[];
extern s8 D_00405658[];
extern u8 g_demo_over;
extern void *g_full_picture;

extern K_358140 *task_start(void (*)(K_358140 *), s8 *, s32, s32, s32);
extern s32 sprintf(s8 *, s8 *, ...);
extern void *syMalloc(s32);
extern void tasks_clear(void);
extern void object_set_function(void (*)(K_358140 *), void *);
extern void disc_file_read(s8 *, void *);
extern void unlock_complete_picture_show(void *);
extern void unlock_complete_picture_wait(K_358140 *);
extern void unlock_picture_task(K_358140 *);

/* 0x358140 */
void unlock_complete_picture_show(void *a) {
    s8 b[0x40];
    K_358140 *t;
    tasks_clear();
    g_full_picture = syMalloc(0x140000);
    sprintf(b, D_00405640, 0x10);
    disc_file_read(b, g_full_picture);
    t = task_start(unlock_picture_task, D_00405658, 2, 4, 0);
    *t->w = 0;
    g_demo_over = 0;
    object_set_function(unlock_complete_picture_wait, a);
}
