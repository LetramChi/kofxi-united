/* 0x33B000-0x33BFFF: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the
 * same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    char k0[3];
    unsigned char b3;
    char k4[0x148];
    struct {
        char k0;
        unsigned char b1;
        char k2[30];
    } m[3];
    char k1AC[0x9C];
} P_33B1A0;
typedef struct {
    unsigned char a;
    unsigned char b;
    unsigned short n;
    unsigned char k[1200];
} W_33B1A0;
typedef struct {
    unsigned short n;
    unsigned char k[1200];
} R_33B1A0;
typedef struct {
    unsigned char a;
    unsigned short b;
    R_33B1A0 *p;
    int c;
} V_33B1A0;

extern P_33B1A0 teams[];
extern R_33B1A0 D_009CB290[][49];
extern V_33B1A0 g_command_plays[];
extern W_33B1A0 g_command_records[];
extern char D_00404B90[];
extern int D_009BD590;
extern int g_round_load_step;
extern int g_menu_fade;
extern int D_01DDE8B0;
extern int D_01DDE8B8;
extern int g_command_edit_row;
extern int g_pause_cursor;
extern unsigned char D_009CB24A;
extern unsigned char g_command_play_mode;
extern unsigned char g_paused;
extern unsigned char g_menu_flags;
extern unsigned char g_menu_step;
extern unsigned char D_01DDE868[];
extern unsigned char D_01DDE878;
extern unsigned char D_01DDE888;

extern /* opens the command list for the side n */ void command_record_frame(int);
extern void *memcpy(void *, void *, unsigned int);
extern void *memset(void *, int, unsigned int);
extern void task_start(void (*)(void *), char *, int, int, int);
extern void pause_menu_open(void);
extern void menu_curtain_task(void *);
extern void command_record_hook_none(void);
extern void command_play_clear(void);
extern void practice_hook_none(void);

/* 0x33B1A0 */
/* opens the command list for the side n */
void command_record_frame(int n) {
    unsigned char c;
    R_33B1A0 *r;
    int o = !n;
    if (g_command_play_mode == 9) {
        switch (D_01DDE8B8) {
        case 0:
            if (g_paused) {
                return;
            }
            if (g_command_records[o].a == 0) {
                g_command_records[n].a = 1;
                g_command_records[n].n = 0;
                o = teams[n].b3;
                g_command_records[n].b = teams[n].m[o].b1;
            }
            g_menu_step = 0;
            return;
        case 3:
            if (D_009BD590 == 0) {
                command_play_clear();
                o = teams[n].b3;
                g_command_records[n].b = (c = teams[n].m[o].b1);
                r = &D_009CB290[n][c];
                memcpy(g_command_records[n].k, r->k, 1200);
                g_command_records[n].n = r->n;
                g_command_records[n].a = 0;
                g_command_plays[n].a = 0;
                g_command_plays[n].b = 0;
                g_command_plays[n].p = r;
                g_command_play_mode = 9;
                g_command_edit_row = 0;
                D_01DDE8B0 = 0;
                D_01DDE878 = c;
                pause_menu_open();
            } else {
                g_menu_step = 0;
                g_pause_cursor = 0;
                D_01DDE888 = 0;
            }
            break;
        }
        return;
    }
    switch (D_009CB24A) {
    case 0:
        return;
    case 1:
        if (!g_paused) {
            g_round_load_step = 0;
            g_menu_fade = 0;
            task_start(menu_curtain_task, D_00404B90, 0, 0, 0);
            g_menu_step = 8;
            g_menu_flags = 0;
            g_paused = 1;
            memset(D_01DDE868, 0xFF, 11);
        }
        break;
    case 2:
        g_command_play_mode = (n) ? (2) : (1);
        pause_menu_open();
        break;
    }
}

/* 0x33B4E0 */
void command_record_hook_none(void) {
}

/* 0x33BA40 */
void practice_hook_none(void) {
}
