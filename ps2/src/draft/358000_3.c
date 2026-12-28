/* 0x358000-0x358FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 p[0x10];
    s32 *w;
} K_358140;

extern s32 g_full_picture;
extern s8 g_demo_over;
extern u16 g_unlocks_new;
extern u16 save_unlock_mask;
extern u8 game_mode;

extern s32 gallery_complete(void);
extern void task_end(void *);
extern void object_set_function(void (*)(void), s32);
extern void task_after_current_set(void (*)(void));
extern void coin_demo2_start(void);
extern void autosave_start(void);
extern void full_picture_fade_set(s32);
extern void full_picture_add(void);
extern void challenge_menu_back(void);
extern void unlock_pictures_show(void);
extern void unlock_complete_picture_show(void);
extern void unlock_picture_wait(s32);
extern void unlock_complete_picture_wait(s32);
extern void unlock_picture_task(K_358140 *);
extern void syFree(s32);

/* 0x3581E0 */
void unlock_picture_wait(s32 arg0) {
    if (g_demo_over) {
        syFree(g_full_picture);
        if (g_unlocks_new) {
            object_set_function(unlock_pictures_show, arg0);
            return;
        }
        if (((save_unlock_mask & 0x3FFF) == 0x3FFF) && gallery_complete()) {
            object_set_function(unlock_complete_picture_show, arg0);
            return;
        }
        if (game_mode == 7) {
            task_after_current_set(challenge_menu_back);
        } else {
            task_after_current_set(coin_demo2_start);
        }
        object_set_function(autosave_start, arg0);
    }
}

/* 0x3582D0 */
void unlock_complete_picture_wait(s32 arg0) {
    if (g_demo_over) {
        syFree(g_full_picture);
        if (game_mode == 7) {
            task_after_current_set(challenge_menu_back);
        } else {
            task_after_current_set(coin_demo2_start);
        }
        object_set_function(autosave_start, arg0);
    }
}

/* 0x358350 */
void unlock_picture_task(K_358140 *arg0) {
    s32 *temp_s0 = arg0->w;
    full_picture_fade_set(*temp_s0);
    *temp_s0 += 1;
    full_picture_add();
    if ((*temp_s0) >= 0xC2U) {
        g_demo_over = 1;
        task_end(arg0);
    }
}
