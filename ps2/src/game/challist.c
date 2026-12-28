/* challist.c - the list of challenges, a row of ten at a time (challenge_menu_list_task). In a file of its own because the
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
extern void menu_quad_add(int, int, int, int, int, int, int, int, int, int, int, int);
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
extern void task_end(void *);
extern unsigned char g_menu_step;
extern void menu_item_move(void);
extern unsigned char save_challenges[];
#ifdef KOFXI_PORT                       /* with what the player's options open; the save keeps its own */
extern unsigned char *port_challenges(void);
#define save_challenges port_challenges()
#endif
extern int D_003D9800[];
extern R D_003D9700[];
extern R D_003D9778[];
extern void menu_part_draw(R *, int, int);
extern void menu_part_draw_depth_alpha(R *, int, int, int, int);
extern void menu_part_draw_sized(R *, int, int, int, int, int, int);
void challenge_menu_list_task(K *t)
{
    W *w;
    int y;
    int x;
    int x2;
    int i;
    int n;
    int y2;
    int j;
    if (g_menu_step == 10) {
        task_end(t);
        return;
    }
    menu_item_move();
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
            menu_part_draw(&D_003D9700[D_003D9800[save_challenges[n]]], x, y);
            menu_quad_add(x, y2, -0x57CD, 0x20, 0x20, n % 8 * 32, n / 8 * 32 + 0xC0, 0x20, 0x20, 0xFF, 0, 1);
            x += 0x30;
        }
        break;
    case 4:
        if (g_menu_step == 3) {
            for (i = 0; i < 4; i++) {
                menu_part_draw(&D_003D9700[i + 17], x, y);
                x += 0x40;
            }
        } else {
            x2 = x + 0x80;
            for (i = 2; i < 4; i++) {
                menu_part_draw(&D_003D9700[i + 17], x2, y);
                x2 += 0x40;
            }
        }
        break;
    case 5:
        menu_part_draw(D_003D9778, x, y);
        menu_part_draw_depth_alpha(&D_003D9700[0], x, y, -0x57D8, 0xA0);
        menu_part_draw_sized(&D_003D9700[1], x + 0x20, y, -0x57D8, 0x40, 0x20, 0xA0);
        menu_part_draw_depth_alpha(&D_003D9700[2], x + 0x60, y, -0x57D8, 0xA0);
        break;
    }
}
