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

extern unsigned char g_8C27CAA4;

void f_8C079850(void);
void f_8C079B32(void (*func)(TASK *t), TASK *t);
void f_8C079B50(TASK *t);
void f_8C07A118(void (*func)(void));
void f_8C0A0906(void);
void f_8C0950CC(long n);
void f_8C095750(void);
void f_8C0EA3AC(void);

void f_8C0A5F18(TASK *t);
void f_8C0A5F44(TASK *t);
void f_8C0A5F98(TASK *t);
void f_8C0A5FC8(TASK *t);

/* empty the tasks, cut the sound and go to part 2, with f_8C0EA3AC as its task */
void f_8C0A5EC8(TASK *t)
{
    long unused;

    f_8C079850();
    f_8C0A0906();
    f_8C0950CC(2);
    f_8C07A118(f_8C0EA3AC);
    f_8C079B32(f_8C0A5F18, t);
}

void f_8C0A5F18(TASK *t)
{
    f_8C095750();
    f_8C079B32(f_8C0A5F44, t);
}

void f_8C0A5F44(TASK *t)
{
    g_8C27CAA4 = 255;
    f_8C079850();
    f_8C0A0906();
    f_8C079B50(t);
}

void f_8C0A5F80(TASK *t)
{
    f_8C079B32(f_8C0A5F98, t);
}

void f_8C0A5F98(TASK *t)
{
    f_8C095750();
    f_8C079B32(f_8C0A5FC8, t);
}

/* a task that does nothing */
void f_8C0A5FC8(TASK *t)
{
}

