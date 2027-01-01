/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* menu_own.c - what is only of the console's version in the menu (menu.c, that is of the two): the box of the new versions, the keys of the dummy, and NETPLAY, that takes what is
 * pressed while it is open */
#if defined _WIN32 || defined WITH_SDL || defined MENU_BENCH
#include <stdio.h>
#include <string.h>
#include "port.h"
#include "pads.h"
#include "netplay.h"
#include "menu.h"
#include "menu_own.h"
#include "keys.h"
#include "leave.h"
#include "dummy.h"
#include "point.h"
#include "practice.h"
#include "update.h"
#include "curtain.h"
#include "release.h"

#ifdef _WIN32
#define EACH_SYSTEM(windows, linux_) windows
#else
#define EACH_SYSTEM(windows, linux_) linux_
#endif

void sound_volumes(void);
extern u32 gs_width;                    /* gs.c: 0 until the game has its first picture */
int port_exit_escape(void);             /* mainmenu.c */
int port_escape_backs(void);

const MENU_ROW menu_own_rows[1];
const int menu_own_count = 0;

const char *menu_own_idle(const OPTION *o, const char **says) { return 0; }
void menu_own_says(const OPTION *o, char *s, int size) {}
const char *menu_own_help(const OPTION *o) { return 0; }
int menu_own_turn(const OPTION *o) { return 0; }
void menu_own_changed(void) { sound_volumes(); }
const char *menu_own_card(void) { return window_card(); }
int menu_own_renderer(void) { return window_renderer(); }
int menu_own_playing(void) { return port_playing(); }
int menu_own_alone(void) { return 0; }
void menu_own_other(void) { window_arcade(); }
void menu_own_restart(void) { window_again(); }
int menu_own_waits(void) { return leave_asks(); }

int menu_own_key(int key, int *step)
{
    if (key == KEY_F5 || key == KEY_F8) point_asked = key == KEY_F5 ? POINT_KEEP : POINT_BACK, *step = 1;     /* it is done, and seen, with the next frame */
    if (key == KEY_F6 || key == KEY_F9) {
        if (!practice_dummy()) menu_notice("THE DUMMY", "ONLY IN PRACTICE");
        else if (key == KEY_F6) dummy_record();
        else dummy_play();
    }
    return key;
}

/* ---- a new version (update.c): a row of the menu, and a box by itself as soon as it is known, over whatever there is but a fight ---- */
static int news_x, news_y;                      /* the box's place in its layer, that covers the window to darken it */
static int news_net, news_stays;                /* it is NETPLAY that asks for it; the new one is ready, and could not be started */
static int news, news_at, news_for, news_said;      /* the box is seen; which of its three; pictures since it came; it has been seen, or its end was said */

static const char *look_says(char *s, int size)
{
    int u = update_state();

    *s = 0;
    if (u == UPDATE_THERE || u == UPDATE_READY) snprintf(s, size, "V%s", update_version());
    if (u == UPDATE_LOADS) snprintf(s, size, "%d%%", update_done());
    if (u == UPDATE_LATEST) snprintf(s, size, "YOU HAVE THE LAST");
    return u == UPDATE_ASKS ? "LOOKING..." : u == UPDATE_THERE ? "UPDATE NOW" : u == UPDATE_LOADS ? "DOWNLOADING" : u == UPDATE_READY ? "START IT NOW" : u == UPDATE_FAILED ? "TRY AGAIN" : "LOOK NOW";
}
static const char *look_helps(void)
{
    int u = update_state();
    return u == UPDATE_FAILED ? update_why() : u == UPDATE_READY ? "THE PROGRAM STARTS AGAIN. IF NOT, IT IS THERE THE NEXT TIME" : u == UPDATE_THERE || u == UPDATE_LOADS ?
           EACH_SYSTEM("THIS VERSION GOES TO BACKUP/KOFXI.EXE.OLD", "THIS VERSION GOES TO BACKUP/KOFXI-UNITED.OLD") : "ASKS GITHUB FOR THE LAST RELEASE";
}

/* the same row in the arcade version's menu (united.h) */
const char *menu_news(char *value, int size, const char **help)
{
    *help = look_helps();
    return look_says(value, size);
}
int menu_news_go(void)
{
    if (update_state() == UPDATE_READY) return 1;
    if (update_state() == UPDATE_THERE) update_load();
    else if (update_state() != UPDATE_LOADS) news_said = 1, update_look();        /* the answer is in this page, and not in the box too */
    return 0;
}

#define NEWS_W 300
#define NEWS_H 118
static void news_draw(LAYER *l)
{
    static const char *const what[] = { "UPDATE NOW", "SKIP THIS VERSION", "REMIND ME LATER" };
    static const char *const net[] = { "UPDATE NOW", "BACK" };
    static const char *const help[] = { "THE GAME STARTS AGAIN WITH IT", "UNTIL THERE IS ANOTHER ONE", "THE NEXT TIME IT STARTS" };
    int u = update_state(), i;
    char s[60];

    over_box(l, 0, 0, NEWS_W, NEWS_H, 0xF40E0F13UL);
    over_box(l, 0, 0, NEWS_W, 2, C_ORANGE);
    over_write(l, 12, 12, 1, news_net ? "NETPLAY NEEDS THE LAST VERSION" : "NEW UPDATE AVAILABLE", C_ORANGE);
    snprintf(s, sizeof s, "V%s   YOU HAVE V" RELEASE, update_version());
    over_write(l, 12, 26, 1, s, C_WHITE);
    over_box(l, 10, 38, NEWS_W - 20, 1, 0xFF34363EUL);
    if (u == UPDATE_THERE) for (i = 0; i < 3 - news_net; i++) {
        if (i == news_at) over_box(l, 8, 45 + i * 14, NEWS_W - 16, 13, C_ORANGE);
        over_write(l, 14, 48 + i * 14, 1, news_net ? net[i] : what[i], i == news_at ? 0xFF101010UL : C_GREY);
    } else if (u == UPDATE_LOADS) {
        snprintf(s, sizeof s, "DOWNLOADING   %d%%", update_done());
        over_write(l, 14, 50, 1, s, C_WHITE);
        over_box(l, 14, 64, NEWS_W - 28, 6, 0xFF34363EUL);
        over_box(l, 14, 64, (NEWS_W - 28) * update_done() / 100, 6, C_ORANGE);
    } else over_write(l, 14, 50, 1, u == UPDATE_READY ? news_stays ? "READY: CLOSE THE GAME AND OPEN IT AGAIN" : "READY: IT STARTS AGAIN" : update_why(), C_WHITE);
    over_box(l, 10, NEWS_H - 26, NEWS_W - 20, 1, 0xFF34363EUL);
    over_write(l, 12, NEWS_H - 16, 1, u == UPDATE_THERE ? news_net && news_at ? "ALL THE PLAYERS NEED THE SAME ONE" : help[news_at] : u == UPDATE_LOADS ? "ESC: GO ON PLAYING MEANWHILE" : u == UPDATE_READY ? news_stays ? "ESC: BACK" : "" : "ESC: BACK. F1, UPDATES: TRY AGAIN", C_DIM);
}

/* 1: the box is there and the game waits */
static int news_frame(int key, unsigned long fresh, const MOUSE *m)
{
    const LAYER *l = &over[OVER_MENU];
    int u = update_state(), ok, back;

    if (!news && netplay_on()) {                /* he may have skipped it, or never looks: for NETPLAY it is needed */
        if (!netplay_first() || !update_newer() || !gs_width) return 0;
        news = news_net = 1, news_at = news_for = 0;
        if (news_said < 1) news_said = 1;
        window_cursor(1);
    }
    if (!news) {
        if (u == UPDATE_READY && news_said < 2) {       /* it came while the game went on */
            char s[60];
            news_said = 2;
            snprintf(s, sizeof s, "V%s IS READY: IT STARTS THE NEXT TIME", update_version());
            menu_notice(s, 0);
        }
        if (news_said || u != UPDATE_THERE || options.updates != UPDATES_ASK || options.skipped == update_number()) return 0;
        if (port_playing() || curtain > 0 || !gs_width) return 0;               /* a fight ends first; and there has to be a picture to see it on: without one nothing is shown, and the game would wait in black */
        news = news_said = 1, news_at = news_for = 0, menu_redraw();
        window_cursor(1);
    }
    menu_redraw();
    ok = key == KEY_ENTER || fresh & PAD_A, back = key == KEY_ESC || fresh & PAD_B || m->right;
    if (u == UPDATE_READY && !news_stays) {
        news_said = 2;
        if (++news_for > 60) news = news_net, window_cursor(0), window_other(), news_stays = 1;       /* it only comes back if it could not */
        return 1;
    }
    if (u == UPDATE_THERE) {
        if (key == KEY_UP || fresh & PAD_UP || m->wheel > 0) news_at = (news_at + 2 - news_net) % (3 - news_net);
        if (key == KEY_DOWN || fresh & PAD_DOWN || m->wheel < 0) news_at = (news_at + 1) % (3 - news_net);
        if (m->left) {
            int x = (m->x - l->x) / l->times - news_x, y = (m->y - l->y) / l->times - news_y - 45;
            if (x >= 8 && x < NEWS_W - 8 && y >= 0 && y < 42 - 14 * news_net) news_at = y / 14, ok = 1;
        }
        if (++news_for < 30) return 1;          /* who was pressing for something else does not choose here */
        if (ok && !news_at) { news_for = 0, update_load(); return 1; }
        if (ok && news_at == 1 && !news_net) options.skipped = update_number(), options_save();
        if (!ok && !back) return 1;
    } else if (!back && !(ok && (u == UPDATE_FAILED || u == UPDATE_READY))) return 1;
    if (news_net) netplay_shut();
    news = news_net = 0;
    window_cursor(0);
    return 1;
}
const char *menu_own_news(char *value, int size, const char **help) { return menu_news(value, size, help); }
void menu_own_news_go(void) { if (menu_news_go()) menu_shut(), window_other(); }

int menu_own_draw(LAYER *l, int sw, int sh)
{
    int gx, gy, gw, gh, k;

    if (!news) return 0;
    over_place(sw, sh, &gx, &gy, &gw, &gh);
    k = gw / (NEWS_W + 60) < gh / (NEWS_H + 60) ? gw / (NEWS_W + 60) : gh / (NEWS_H + 60);
    l->times = k < 1 ? 1 : k;
    k = l->times;
    if (!over_size(l, (sw + k - 1) / k, (sh + k - 1) / k)) return 1;
    over_box(l, 0, 0, l->w, l->h, 0x900A0A12UL);
    news_x = (gx + (gw - NEWS_W * k) / 2) / k, news_y = (gy + (gh - NEWS_H * k) / 2) / k;
    if (news_x >= 0 && news_y >= 0 && news_x + NEWS_W <= l->w && news_y + NEWS_H <= l->h) {
        LAYER box = *l;
        box.dots += news_y * l->w + news_x;
        box.h = NEWS_H;
        news_draw(&box);
    }
    l->x = l->y = 0;
    return 1;
}

int menu_own_frame(int key, unsigned long now, const MOUSE *m, int toggle)
{
    if (news_frame(key_means(key, !options.confirm), now, m)) return 1;
    if (netplay_on() && !toggle) {
        netplay_input(netplay_letters() ? key : key_means(key, !options.confirm), pads_mean(now));
        return 0;
    }
    if (toggle) leave_no();
    else if (leave_frame(key, now)) return 1;
    if (key == KEY_ESC && !leave_here() && !port_escape_backs() && !port_exit_escape()) menu_notice("F1", "MENU");
    return -1;
}
#endif
