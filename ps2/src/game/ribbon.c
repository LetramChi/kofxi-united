/* ribbon.c - the ribbon with the name of the screen, over the menus: it comes in, waits and goes out (func_00330970).
 * In a file of its own because the original compiled it in a longer one (docs/matching.md, "The size of the file") */
#include "game/kofxi.h"

typedef struct {
    unsigned short x;
    unsigned short y;
    unsigned short w;
    unsigned short h;
    unsigned char z;
    char p[3];
} R;
typedef struct {
    char id;
    char st;
    short x;
    short y;
} W;
typedef struct {
    char a[16];
    W *w;
} K;
extern unsigned char D_01DDE818;
extern int D_01DDE808;
extern unsigned char D_01DDE820;
extern unsigned char D_01DDE810;
extern unsigned int D_01DDE7D0;
extern int D_01DDE7C8;
extern int main_menu_row;
extern int main_menu_column;
extern R D_003D189C;
extern R D_003D18E4;
extern R D_003D18A8;
extern R D_003D18B4;
extern R D_003D18C0;
extern R D_003D18D8;
extern R D_003D18CC;
extern unsigned char game_mode;
extern void func_00155CA0(void *);
extern void func_00302C50(R *, int, int, int);
extern void func_00352EE0(int, unsigned int);
void func_00330970(K *t)
{
    W *w = t->w;
    short x = w->x;
    short y = w->y;

    switch (w->st) {
    case 0:
        if (D_01DDE818 == 1) {
            y += 6;
            if (y >= 0x10) {
                y = 0x10;
                D_01DDE810 |= 1;
                w->st++;
            }
        }
        break;
    case 1:
        if (game_mode == 8) {
            switch (D_01DDE818) {
            case 3:
            case 4:
            case 5:
            case 7:
                w->st++;
                break;
            }
        } else {
            switch (D_01DDE820) {
            case 15:
            case 16:
            case 17:
            case 18:
                if (D_01DDE818 >= 9) {
                    w->st++;
                }
                break;
            case 19:
                if (D_01DDE818 == 9) {
                    w->st++;
                } else if (D_01DDE818 >= 10) {
                    func_00155CA0(t);
                    return;
                }
                break;
            default:
                if (D_01DDE818 >= 3) {
                    w->st++;
                }
                break;
            }
        }
        break;
    case 2:
        y -= 6;
        if (y < -0x3F) {
            D_01DDE810 |= 1;
            func_00155CA0(t);
            return;
        }
        break;
    }
    w->x = x;
    w->y = y;
    func_00302C50(&D_003D189C, w->x, y, -0x57B9);
    if (game_mode == 8) {
        func_00302C50(&D_003D189C, w->x, y, -0x57B9);
        func_00302C50(&D_003D18E4, x + 0x40, y, -0x57B9);
        func_00302C50(&D_003D18A8, x + 0x120, y, -0x57B9);
    } else if (game_mode == 7) {
        func_00352EE0(x, y);
    } else {
        func_00302C50(&D_003D189C, w->x, y, -0x57B9);
        switch (D_01DDE820) {
        case 0:
            func_00302C50(&D_003D18B4, x + 0x40, y, -0x57B9);
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 13:
            func_00302C50(&D_003D18C0, x + 0x40, y, -0x57B9);
            break;
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
            func_00302C50(&D_003D18D8, x + 0x40, y, -0x57B9);
            break;
        case 14:
        case 15:
        case 16:
        case 17:
            func_00302C50(&D_003D18CC, x + 0x40, y, -0x57B9);
            break;
        }
        func_00302C50(&D_003D18A8, x + 0x120, y, -0x57B9);
    }
}
