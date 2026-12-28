/* ribbon.c - the ribbon with the name of the screen, over the menus: it comes in, waits and goes out (menu_ribbon_task).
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
extern unsigned char g_menu_step;
extern int g_menu_cursor;
extern unsigned char g_menu_which;
extern unsigned char g_menu_flags;
extern unsigned int g_menu_frames;
extern int g_menu_items_in;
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
extern void task_end(void *);
extern void menu_part_draw_depth(R *, int, int, int);
extern void challenge_title_draw(int, unsigned int);
#ifdef KOFXI_PORT
extern int port_practice_page(void);
#endif
void menu_ribbon_task(K *t)
{
    W *w = t->w;
    short x = w->x;
    short y = w->y;

    switch (w->st) {
    case 0:
        if (g_menu_step == 1) {
            y += 6;
            if (y >= 0x10) {
                y = 0x10;
                g_menu_flags |= 1;
                w->st++;
            }
        }
        break;
    case 1:
        if (game_mode == 8) {
            switch (g_menu_step) {
            case 3:
            case 4:
            case 5:
            case 7:
                w->st++;
                break;
            }
        } else {
            switch (g_menu_which) {
            case 15:
            case 16:
            case 17:
            case 18:
                if (g_menu_step >= 9) {
                    w->st++;
                }
                break;
            case 19:
                if (g_menu_step == 9) {
                    w->st++;
                } else if (g_menu_step >= 10) {
                    task_end(t);
                    return;
                }
                break;
            default:
                if (g_menu_step >= 3) {
                    w->st++;
                }
                break;
            }
        }
        break;
    case 2:
        y -= 6;
        if (y < -0x3F) {
            g_menu_flags |= 1;
            task_end(t);
            return;
        }
        break;
    }
    w->x = x;
    w->y = y;
#ifdef KOFXI_PORT
    if (game_mode == 8 && port_practice_page()) {       /* that page has its own: port/src/practice.c */
        return;
    }
#endif
    menu_part_draw_depth(&D_003D189C, w->x, y, -0x57B9);
    if (game_mode == 8) {
        menu_part_draw_depth(&D_003D189C, w->x, y, -0x57B9);
        menu_part_draw_depth(&D_003D18E4, x + 0x40, y, -0x57B9);
        menu_part_draw_depth(&D_003D18A8, x + 0x120, y, -0x57B9);
    } else if (game_mode == 7) {
        challenge_title_draw(x, y);
    } else {
        menu_part_draw_depth(&D_003D189C, w->x, y, -0x57B9);
        switch (g_menu_which) {
        case 0:
            menu_part_draw_depth(&D_003D18B4, x + 0x40, y, -0x57B9);
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 13:
            menu_part_draw_depth(&D_003D18C0, x + 0x40, y, -0x57B9);
            break;
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
            menu_part_draw_depth(&D_003D18D8, x + 0x40, y, -0x57B9);
            break;
        case 14:
        case 15:
        case 16:
        case 17:
            menu_part_draw_depth(&D_003D18CC, x + 0x40, y, -0x57B9);
            break;
        }
        menu_part_draw_depth(&D_003D18A8, x + 0x120, y, -0x57B9);
    }
}
