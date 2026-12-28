/* number8.c - a number of eight digits in a frame, without its leading zeros */
#include "game/kofxi.h"

typedef struct {
    unsigned short x;
    unsigned short y;
    unsigned short w;
    unsigned short h;
    unsigned char z;
    char p[3];
} R;
extern void menu_quad_add(int, int, int, int, int, int, int, int, int, int, int, int);
extern R D_003D2620;
extern void menu_part_draw_stretched(R *, int, int, int, int);
/* n on x, y: eight digits of 16 by 16, two in a byte's place of the sheet */
void menu_score_draw(int x, unsigned int y, int n)
{
    int i;
    int d;
    int q;
    int f;

    menu_part_draw_stretched(&D_003D2620, x, y, 0x80, 0x10);
    f = 0;
    for (d = 10000000, i = 0; i < 8; i++, x += 16) {
        q = n / d;
        n %= d;
        d /= 10;
        if (q || (!q && f)) {
            menu_quad_add(x, y - 14, -0x57CD, 16, 16, (unsigned int)(q % 16) * 16, q / 16 * 16 + 0x150, 16, 16, 0xFF, 0,
                          3);
            f = 1;
        }
    }
}
