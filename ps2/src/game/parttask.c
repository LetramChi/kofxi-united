/* parttask.c - the tasks that hand over to another part of the game: cut everything, go to
 * part 2 and start its task, or wait doing nothing.
 */
#include "game/kofxi.h"

/* a task of the game's scheduler: its work area at 16 */
typedef struct {
    int unk[4];
    void *work;
} TASK;

extern unsigned char g_scene_ending;

void tasks_clear(void);
void object_set_function(void (*func)(TASK *t), TASK *t);
void task_rewind(TASK *t);
void task_after_current_set(void (*func)(void));
void sounds_cut_all(void);
void scene_number_set(int n);
void join_forbidden_by_mode(void);
void rating_demo_start(void);

void attract_wait(TASK *t);
void part_end(TASK *t);
void attract_wait_as2(TASK *t);
void part_end_as2(TASK *t);

/* empty the tasks, cut the sound and go to part 2, with rating_demo_start as its task */
void scene_next(TASK *t)
{
    int unused;

    tasks_clear();
    sounds_cut_all();
    scene_number_set(2);
    task_after_current_set(rating_demo_start);
    object_set_function(attract_wait, t);
}

void attract_wait(TASK *t)
{
    join_forbidden_by_mode();
    object_set_function(part_end, t);
}

void part_end(TASK *t)
{
    g_scene_ending = 255;
    tasks_clear();
    sounds_cut_all();
    task_rewind(t);
}

#ifdef NON_MATCHING
/* probably 0x350940, not matching yet */
void part2_start(TASK *t)
{
    object_set_function(attract_wait_as2, t);
}
#endif
