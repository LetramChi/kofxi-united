/* parttask.c - the tasks that hand over to another part of the game: cut everything, go to
 * part 2 and start its task, or wait doing nothing.
 * @base 8C0A5EC8
 */
#include "kofxi.h"

/* a task of the game's scheduler: its work area at 16 */
typedef struct {
    long unk[4];
    void *work;
} TASK;

extern unsigned char g_scene_ending;

void tasks_clear(void);
void task_set(void (*func)(TASK *t), TASK *t);
void task_rewind(TASK *t);
void scene_set_next(void (*func)(void));
void sounds_cut_all(void);
void scene_number_set(long n);
void join_allow(void);
void logo_start(void);

void attract_wait(TASK *t);
void part_end(TASK *t);
void part2_wait(TASK *t);
void part2_nothing(TASK *t);

/* empty the tasks, cut the sound and go to part 2, with logo_start as its task */
void attract_start(TASK *t)
{
    long unused;

    tasks_clear();
    sounds_cut_all();
    scene_number_set(2);
    scene_set_next(logo_start);
    task_set(attract_wait, t);
}

void attract_wait(TASK *t)
{
    join_allow();
    task_set(part_end, t);
}

void part_end(TASK *t)
{
    g_scene_ending = 255;
    tasks_clear();
    sounds_cut_all();
    task_rewind(t);
}

void part2_start(TASK *t)
{
    task_set(part2_wait, t);
}

void part2_wait(TASK *t)
{
    join_allow();
    task_set(part2_nothing, t);
}

/* a task that does nothing */
void part2_nothing(TASK *t)
{
}

