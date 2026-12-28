/* disctask.c - a file read from the disc by a task: finds it, gives it memory and starts reading (file_read_wait_unpack).
 * In a file of its own because the original compiled it in a longer one (docs/matching.md, "The size of the file") */
#include "game/kofxi.h"

typedef struct {
    int k0;
    char name[0x20];
    int *p24;
    int *p28;
    unsigned char b2C;
    int k30;
    int k34;
    unsigned short h38;
    int k3C;
    int k40;
    int k44;
    char k48;
} F;
typedef struct {
    char a[16];
    F *w;
} K;
typedef struct {
    unsigned char a;
    unsigned char b;
    unsigned char c;
    unsigned char d;
} MD;
extern int g_file_handles_open;
extern int sceCdSync(int);
extern int sceCdGetError(void);
extern int disc_file_find(char *, int *, int *, int *);
extern int sceCdRead(int, int, int, MD *);
extern int printf(char *, ...);
extern char D_00404590[];
extern char D_004045B0[];
extern char D_004045D0[];
extern void task_end(K *);
extern void object_set_function(void (*)(K *), K *);
extern void syFree(int);
extern int syMalloc(int);
extern int unpack_part(int, int, int, char *);
extern void heap_stat_print(void);
extern int heap_alloc_from_top(int);
extern int sceCdDiskReady(unsigned short);
extern void file_read_wait_unpack(K *);
extern void file_unpack_step(K *);
void file_read_wait_unpack(K *t)
{
    int a;
    int b;
    F *w = t->w;
    int c;
    MD m;
    int n;
    w->h38++;
    if (sceCdSync(1) == 0) {
        if (sceCdGetError()) {
            disc_file_find(w->name, &a, &b, &c);
            m.a = 30;
            m.b = 1;
            m.c = 0;
            while (0 == sceCdRead(a, c, w->k3C, &m))
                ;

        } else {
            if (g_file_handles_open) {
                g_file_handles_open--;
            }
            printf((char *)((int)D_004045B0), w->name, w->h38);
            n = *(int *)w->k3C;
            if (n & 0x7FF) {
                n = (n & ~0x7FF) + 0x800;
            }
            switch (w->b2C) {
            case 0:
                *w->p24 = syMalloc(n);
                break;

            case 1:
                break;
            }

            if (0 == (*w->p24)) {
                heap_stat_print();
            } else {
                w->k40 = w->k3C;
                w->k40 += 4;
                w->k44 = *w->p24;
                w->k48 = 0;
                w->k30 = n;
                w->h38 = 0;
                object_set_function(file_unpack_step, t);
            }
        }
    }
}
