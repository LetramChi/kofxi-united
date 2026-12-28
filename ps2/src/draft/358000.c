/* 0x358000-0x358FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 q[16];
    s32 *w;
} TK_358030;

extern s8 D_00405640[];
extern s8 D_00405658[];
extern s8 g_demo_over;
extern u16 g_unlocks_new;
extern u16 save_unlock_mask;
extern void *g_full_picture;

extern TK_358030 *task_start(void (*)(TK_358030 *), s8 *, s32, s32, s32);
extern s32 disc_file_read(s8 *, void *);
extern s32 sprintf(s8 *, s8 *, ...);
extern void *syMalloc(s32);
extern void tasks_clear(void);
extern void object_set_function(void (*)(TK_358030 *), s32);
extern void unlock_pictures_show(s32);
extern void unlock_picture_wait(TK_358030 *);
extern void unlock_picture_task(TK_358030 *);

/* 0x358030 */
void unlock_pictures_show(s32 arg) {
    u16 i;
    s8 name[0x40];
    tasks_clear();
    g_full_picture = syMalloc(0x140000);
    for (i = 0; i < 16; i++) {
        if (g_unlocks_new & (1 << i)) {
            g_unlocks_new &= (1 << i) ^ 0xFFFF;
            if (i < 14) {
                save_unlock_mask |= 1 << i;
            }
            break;
        }
    }
    sprintf(name, D_00405640, i);
    disc_file_read(name, g_full_picture);
    *task_start(unlock_picture_task, D_00405658, 2, 4, 0)->w = 0;
    g_demo_over = 0;
    object_set_function(unlock_picture_wait, arg);
}
