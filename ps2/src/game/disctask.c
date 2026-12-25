/* disctask.c - a file read from the disc by a task: finds it, gives it memory and starts reading (func_0032CC50).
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
extern int D_009BD3A0;
extern int func_0011B970(int);
extern int func_0011C658(void);
extern int func_001A4270(char *, int *, int *, int *);
extern int func_0011C3A8(int, int, int, MD *);
extern int printf(char *, ...);
extern char D_00404590[];
extern char D_004045B0[];
extern char D_004045D0[];
extern void func_00155CA0(K *);
extern void func_00155DA0(void (*)(K *), K *);
extern void syFree(int);
extern int syMalloc(int);
extern int func_001A44B0(int, int, int, char *);
extern void func_001A58D0(void);
extern int func_001A4C80(int);
extern int func_0011C188(unsigned short);
extern void func_0032CC50(K *);
extern void func_0032CBA0(K *);
void func_0032CC50(K *t)
{
    int a;
    int b;
    F *w = t->w;
    int c;
    MD m;
    int n;
    w->h38++;
    if (func_0011B970(1) == 0) {
        if (func_0011C658()) {
            func_001A4270(w->name, &a, &b, &c);
            m.a = 30;
            m.b = 1;
            m.c = 0;
            while (0 == func_0011C3A8(a, c, w->k3C, &m))
                ;

        } else {
            if (D_009BD3A0) {
                D_009BD3A0--;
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
                func_001A58D0();
            } else {
                w->k40 = w->k3C;
                w->k40 += 4;
                w->k44 = *w->p24;
                w->k48 = 0;
                w->k30 = n;
                w->h38 = 0;
                func_00155DA0(func_0032CBA0, t);
            }
        }
    }
}
