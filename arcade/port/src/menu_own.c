/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* menu_own.c - what is only of the arcade version in the menu (menu.c, that is of the two): the board, the event mode, the PS2 version's characters and the replay that is seen */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "system.h"
#include "menu.h"
#include "menu_own.h"
#include "point.h"
#include "replay.h"
#include "gpu.h"
#include "report.h"
#include "united.h"
#include "leave.h"
#include "net.h"

extern unsigned short g_scene_number;   /* the scene; 0x3..: from the choice of the characters on */
int training_join(void);                /* only.c: the player that is not there comes in; 0: both are */
int select_ask(void);                   /* event.c */

static void joins(void) { if (!training_join()) menu_notice("BOTH PLAYERS ARE ALREADY IN", 0); }
static void selects(void) { if (!select_ask()) menu_notice("CHARACTER SELECT", options.event ? "NOT IN THE EVENT MODE" : "ONLY IN A FIGHT"); }
static void tests(void) { if (!board_testing()) board_test(); }
const MENU_ROW menu_own_rows[] = {
    { TRAINING, &options.swap, "THE OTHER PLAYER JOINS", "PUTS A CREDIT AND PRESSES THE OTHER SIDE'S START", joins },
    { TRAINING, &options.swap, "CHARACTER SELECT", "LEAVES THE FIGHT, TO CHOOSE THE CHARACTERS AGAIN", selects },
    { BOARD, 0, "TEST MENU", "THE GAME'S OWN (F2): COINS, LANGUAGE AND THE REST. LEAVES THE FIGHT", tests },
};
const int menu_own_count = sizeof menu_own_rows / sizeof *menu_own_rows;

const char *menu_own_idle(const OPTION *o, const char **says)
{
    if (!options.event || (o->value != &options.free_play && o->value != &options.vs_mode)) return 0;
    *says = "ON";
    return "ALWAYS ON IN THE EVENT MODE";
}
void menu_own_says(const OPTION *o, char *s, int size)
{
    if (o->value != &options.ps2) return;
    if (!port_ps2_there()) snprintf(s, size, "ADD THEM...");
    else if (options.ps2 != port_ps2()) strncat(s, " (RESTART)", size - strlen(s) - 1);
}
const char *menu_own_help(const OPTION *o)
{
    if (o->value != &options.ps2) return 0;
    return port_ps2_there() ? options.ps2 != port_ps2() ? "CHANGES WITH RESTART GAME" : "MAI, ROBERT, MR. BIG, GEESE, HOTARU, TUNG AND EX KYO" : "FROM YOUR .ISO OF THE PS2 GAME (JAPAN). THE GAME STARTS AGAIN";
}
int menu_own_turn(const OPTION *o)
{
    if (o->value != &options.ps2 || port_ps2_there()) return 0;
    menu_shut();                        /* a window to choose the disc's image, and the game starts again */
    if (guest_add()) board_again();
    return 1;
}
void menu_own_changed(void) { board_apply(); }

const char *menu_own_card(void) { return gpu_name(); }
int menu_own_renderer(void) { return options.renderer; }
int menu_own_playing(void) { return (g_scene_number & 0xFF00) == 0x300; }
void menu_own_restart(void) { board_again(); }
int menu_own_waits(void) { return leave_asks(); }
int menu_own_draw(LAYER *l, int sw, int sh) { (void)l, (void)sw, (void)sh; return 0; }
#ifdef KOFXI_UNITED
int menu_own_alone(void) { return united->alone; }
void menu_own_other(void) { united_leave(); }
const char *menu_own_news(char *value, int size, const char **help)
{
    const char *what = united->news(value, size, help);
    if (net_on()) snprintf(value, size, "-----"), *help = "NOT ONLINE";
    return what;
}
void menu_own_news_go(void) { if (!net_on() && united->news_go()) menu_shut(), united_new(); }
#else
int menu_own_alone(void) { return 1; }
void menu_own_other(void) {}
const char *menu_own_news(char *value, int size, const char **help) { *value = 0, *help = ""; return ""; }
void menu_own_news_go(void) {}
#endif

int menu_own_frame(int key, unsigned long now, const MOUSE *m, int toggle)
{
    (void)m;
    if (!toggle) switch (leave_frame(key, now)) {
    case LEAVE_WAITS: return 1;
    case LEAVE_PLAYS: window_passes = 1; return 0;
#ifdef KOFXI_UNITED
    case LEAVE_GOES: if (united->alone) options_save(), exit(0); united_leave(); return 1;
#endif
    }
    if (key == KEY_ESC && !leave_here()) menu_notice("F1", "MENU");
    if (toggle) leave_no();
    return -1;
}

int menu_own_key(int key, int *step)
{
    if (replay_playing() && (key == KEY_F5 || key == KEY_F8 || key == KEY_BACKSPACE)) {
        menu_notice("NOT IN A REPLAY", 0);
        return 0;
    }
    if (key == KEY_F5 || key == KEY_F8) {
        if (options.event) menu_notice("TRAINING POINT", "NOT IN THE EVENT MODE");
        else if (key == KEY_F5) menu_notice("TRAINING POINT", point_keep() ? "KEPT" : "ONLY IN A FIGHT");
        else if (!point_back()) menu_notice("TRAINING POINT", "NONE YET. F5 KEEPS ONE");
        else *step = 1;                 /* to see it */
    }
    return key;
}
