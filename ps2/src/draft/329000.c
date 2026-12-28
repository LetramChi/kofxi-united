/* 0x329000-0x329FFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s32 D_01DCF088;
extern s32 D_01DCF090;
extern s8 g_demo_cut;
extern u8 game_mode;

extern s8 music_fade_out_step(void);
extern s8 demo_state(void);
extern void music_stop(void);
extern void object_set_function(void (*)(void), void *);
extern void task_rewind(void *);
extern void screen_fade_white(s32);
extern void screen_fade_black(s32);
extern void demo_end(void);
extern void players_all_out(void);
extern void demo_run_to_black(void *);
extern void demo_run_to_white(void *);
extern void gallery_demo_back(void);

/* 0x329310 */
void demo_run_to_black(void *t) {
    if (g_demo_cut && music_fade_out_step() == 0) {
        if (D_01DCF088 < 255) {
            D_01DCF088 += 2;
        }
        screen_fade_black(D_01DCF088);
        return;
    }
    D_01DCF088 = 0;
    g_demo_cut = 0;
    if (demo_state() == 0) {
        demo_end();
    }
    if (demo_state() == 5) {
        if (game_mode == 10) {
            object_set_function(gallery_demo_back, t);
            music_stop();
            players_all_out();
        } else {
            task_rewind(t);
        }
    }
}

/* 0x329560 */
void demo_run_to_white(void *t) {
    if (g_demo_cut && music_fade_out_step() == 0) {
        if (D_01DCF090 < 255) {
            D_01DCF090 += 2;
        }
        screen_fade_white(D_01DCF090);
        return;
    }
    D_01DCF090 = 0;
    g_demo_cut = 0;
    if (demo_state() == 0) {
        demo_end();
    }
    if (demo_state() == 5) {
        if (game_mode == 10) {
            object_set_function(gallery_demo_back, t);
            music_stop();
            players_all_out();
        } else {
            task_rewind(t);
        }
    }
}
