/* parttask.c - the tasks that hand over to another part of the game: cut everything, go to
 * part 2 and start its task, or wait doing nothing.
 */
#include "game/kofxi.h"

/* a task of the game's scheduler: its work area at 16 */
typedef struct {
    int unk[4];
    void *work;
} TASK;

extern unsigned char D_009BD9D0;

void func_00155A10(void);
void func_00155DA0(void (*func)(TASK *t), TASK *t);
void func_00155DC0(TASK *t);
void func_00156340(void (*func)(void));
void func_0014D1F0(void);
void func_001A0530(int n);
void func_001A0C00(void);
void func_0017BB20(void);

void func_00163BD0(TASK *t);
void func_00163C10(TASK *t);
void func_00163BD0_2(TASK *t);
void func_00163C10_2(TASK *t);

/* empty the tasks, cut the sound and go to part 2, with func_0017BB20 as its task */
void scene_next(TASK *t)
{
    int unused;

    func_00155A10();
    func_0014D1F0();
    func_001A0530(2);
    func_00156340(func_0017BB20);
    func_00155DA0(func_00163BD0, t);
}

void func_00163BD0(TASK *t)
{
    func_001A0C00();
    func_00155DA0(func_00163C10, t);
}

void func_00163C10(TASK *t)
{
    D_009BD9D0 = 255;
    func_00155A10();
    func_0014D1F0();
    func_00155DC0(t);
}

#ifdef NON_MATCHING
/* probably 0x350940, not matching yet */
void f_8C0A5F80(TASK *t)
{
    func_00155DA0(func_00163BD0_2, t);
}
#endif
