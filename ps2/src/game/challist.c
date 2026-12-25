/* challist.c - the list of challenges, a row of ten at a time (func_00352B30). In a file of its own because the
 * original compiled it in a longer one (docs/matching.md, "The size of the file") */
#include "game/kofxi.h"

typedef struct {
    unsigned short x;
    unsigned short y;
    unsigned short w;
    unsigned short h;
    unsigned char z;
    char pd[3];
} R;
extern void func_00302EA0(int, int, int, int, int, int, int, int, int, int, int, int);
typedef struct {
    char id;
    char st;
    short x;
    short y;
    char p[10];
    int cnt;
} W;
typedef struct {
    char a[16];
    W *w;
} K;
extern void func_00155CA0(void *);
extern unsigned char D_01DDE818;
extern void func_00330220(void);
extern unsigned char save_challenges[];
#ifdef KOFXI_PORT                       /* with what the player's options open; the save keeps its own */
extern unsigned char *port_challenges(void);
#define save_challenges port_challenges()
#endif
extern int D_003D9800[];
extern R D_003D9700[];
extern R D_003D9778[];
extern void func_00302AE0(R *, int, int);
extern void func_00302CB0(R *, int, int, int, int);
extern void func_00302B40(R *, int, int, int, int, int, int);
void func_00352B30(K *t)
{
    W *w;
    int y;
    int x;
    int x2;
    int i;
    int n;
    int y2;
    int j;
    if (D_01DDE818 == 10) {
        func_00155CA0(t);
        return;
    }
    func_00330220();
    w = t->w;
    x = w->x;
    y = w->y;
    switch (w->id) {
    case 0:
    case 1:
    case 2:
    case 3:
        for (i = 0, y2 = y - 16; i < 10; i++) {
            n = i + w->id * 10;
            func_00302AE0(&D_003D9700[D_003D9800[save_challenges[n]]], x, y);
            func_00302EA0(x, y2, -0x57CD, 0x20, 0x20, n % 8 * 32, n / 8 * 32 + 0xC0, 0x20, 0x20, 0xFF, 0, 1);
            x += 0x30;
        }
        break;
    case 4:
        if (D_01DDE818 == 3) {
            for (i = 0; i < 4; i++) {
                func_00302AE0(&D_003D9700[i + 17], x, y);
                x += 0x40;
            }
        } else {
            x2 = x + 0x80;
            for (i = 2; i < 4; i++) {
                func_00302AE0(&D_003D9700[i + 17], x2, y);
                x2 += 0x40;
            }
        }
        break;
    case 5:
        func_00302AE0(D_003D9778, x, y);
        func_00302CB0(&D_003D9700[0], x, y, -0x57D8, 0xA0);
        func_00302B40(&D_003D9700[1], x + 0x20, y, -0x57D8, 0x40, 0x20, 0xA0);
        func_00302CB0(&D_003D9700[2], x + 0x60, y, -0x57D8, 0xA0);
        break;
    }
}
