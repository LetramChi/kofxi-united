/* frame.c - what main() calls once a frame (game_frame: the game's systems, then whether to
 * leave for the test menu) and on the way out (vblank_nothing, which does nothing). @base 8C05B404 */
#include "kofxi.h"

/* the game's mode; in 0, 1, 0x30E and 0x30F the test switch is not looked at */
extern unsigned short g_scene_number;

void pads_frame(void);
void credits_frame(void);
void joins_frame(void);
void credit_to_title(void);
void texture_users_clear(void);
void scene_run(void);
void tasks_run(void);
void draw_frame(void);
void stage_objects_draw(void);
void attribute_colors_turn(void);
void draw_list_draw(void);
void pads_release(void);

long vblank_nothing(void)
{
    return 0;
}

long game_frame(void)
{
    long ret;
    long unused[4];

    pads_frame();
    credits_frame();
    joins_frame();
    credit_to_title();
    texture_users_clear();
    scene_run();
    tasks_run();
    draw_frame();
    stage_objects_draw();
    attribute_colors_turn();
    draw_list_draw();
    pads_release();
    ret = 0;
    if (g_scene_number != 0 && g_scene_number != 1 && g_scene_number != 0x30E && g_scene_number != 0x30F) {
        ret = sxSysCheckTest();
    }
    return ret;
}
