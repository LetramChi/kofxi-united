/* padplay.c - the practice's recorded pad: a side's keys, kept while recording and given back when it
 * plays (command_play_buttons). In a file of its own because the original compiled it in a longer one
 * (docs/matching.md, "The size of the file") */
#include "game/kofxi.h"

extern unsigned char g_practice_control;
extern unsigned char g_practice_dummy_action;
extern unsigned char D_009CB242;
extern char g_practice_counter;
extern unsigned char g_practice_life;
extern unsigned char D_009CB245;
extern unsigned char g_practice_gauges;
extern unsigned char g_practice_teams;
extern unsigned char g_practice_stage;
extern char D_009CB24A;
extern unsigned char g_practice_side;
extern unsigned char g_menu_step;
extern unsigned char g_menu_flags;
typedef struct {
    char a[0x8C];
    unsigned char v8C;
} O;
typedef struct {
    char q[0x10];
    O *o;
} TK;
extern unsigned char D_009BDB53[][0x248];
typedef struct {
    TK *t[0x92];
} TT;
extern TT g_team_member_tasks[];
typedef struct {
    unsigned short n;
    unsigned short d[1];
} P1;
typedef struct {
    unsigned short m;
    unsigned short n;
    unsigned short d[1];
} P2;
typedef struct {
    unsigned char st;
    unsigned short i;
    P1 *a;
    P2 *b;
} Q;
extern Q g_command_plays[];
typedef struct {
    unsigned char st;
    unsigned short i;
    unsigned short d[0x258];
} L;
extern L g_command_records[];
typedef struct {
    unsigned short x;
    unsigned short y;
    unsigned short w;
    unsigned short h;
    unsigned char z;
    char p[3];
} R;
extern int g_network_state;
extern unsigned char game_mode;
extern unsigned char g_command_play_mode;
extern void menu_text_draw(int, int, char *, unsigned int);
extern char D_00404E18[];
extern char D_00404E20[];
extern char D_00404E30[];
extern char D_00404DF0[][3];
extern int D_01DDE8E0;
extern int g_command_edit_row;
extern int D_009BD590;
extern R D_003D2778;
extern void menu_part_draw(R *, int, char);
extern void pause_menu_open(void);
unsigned short command_play_buttons(int n, unsigned short k)
{
    L *r;
    Q *q;
    unsigned short b;
    unsigned int w;
    char left;
    r = &g_command_records[n];
    q = &g_command_plays[n];
    if (n >= 2) {
        return k;
    }
    if (g_network_state & 0xFF000000) {
        return k;
    }
    if (g_team_member_tasks[n].t[D_009BDB53[n][0]] == 0) {
        return k;
    }
    left = (g_team_member_tasks[n].t[D_009BDB53[n][0]]->o->v8C & 2) != 0;
    if (game_mode == 8 && g_command_play_mode == 9) {
        switch (r->st) {
        case 0:
            break;
        case 1:
            if (k == 0) {
                if (game_mode == 8) {
                    menu_text_draw(n * 0x170 + 0x20, 0x10, D_00404E18, 0);
                }
                return k;
            }
            r->st = 2;
        case 2:
            b = k;
            if (!left && (b & 0xC)) {
                b ^= 0xC;
            }
            r->d[r->i] = b;
            r->i++;
            if (r->i >= 600) {
                r->i = 599;
                r->st = 0;
                g_command_play_mode = 9;
                pause_menu_open();
            }
            if (game_mode == 8) {
                D_01DDE8E0 = 0;
                menu_text_draw(n * 0x170 + 0x20, 0x10, D_00404E20, 0);
                menu_text_draw(n * 0x170 + 0xE0, 0x10, D_00404DF0[10 - r->i / 60], (char)D_01DDE8E0);
            }
            return k;
        }
        switch (q->st) {
        case 0:
            break;
        case 3:
            if (r->st == 0 && game_mode == 8) {
                menu_text_draw(n * 0x170 + 0x20, 0x10, D_00404E30, 0);
            }
            if (k) {
                q->st = 0;
            } else {
                w = q->b->d[q->i];
                b = w;
                if (!left && (b & 0xC)) {
                    b ^= 0xC;
                }
                k = (unsigned short)(w & 0x3F00) | (b & 0xFF);
                q->i++;
                g_command_edit_row = q->i;
                if (q->i > q->b->n) {
                    q->i = q->b->n;
                    g_command_edit_row = q->i;
                    q->st = 0;
                    q->i = 0;
                }
            }
            break;
        }
        return k;
    }
    switch (q->st) {
    case 0:
        if (k && D_009BD590 == 0 && game_mode == 8 && g_practice_control == 0 && D_009CB242 == 7 && n == (g_practice_side ^ 1)) {
            return 0;
        }
        break;
    case 3:
        if (k && !(game_mode == 8 && g_practice_control == 0 && D_009CB242 == 7 && n == (g_practice_side ^ 1))) {
            q->st = 0;
            break;
        }
        if (game_mode == 8) {
            menu_part_draw(&D_003D2778, n * 0x170 + 0x20, 0x10);
        }
        w = q->a->d[q->i];
        b = w;
        if (!left && (b & 0xC)) {
            b ^= 0xC;
        }
        k = (unsigned short)(w & 0x3F00) | (b & 0xFF);
        q->i++;
        if (q->i > q->a->n) {
            q->st = 0;
        }
        break;
    }
    return k;
}
