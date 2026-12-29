/* 0x330000-0x330FFF, part 3: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

typedef struct {
    s8 id;
    s8 st;
    s16 x;
    s16 y;
    s8 q[2];
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
} W_3303D0;
typedef struct {
    s8 a[16];
    W_3303D0 *w;
} K_3303D0;

extern s32 D_01DDE7C0;
extern s32 g_menu_items_in;
extern s32 g_menu_frames;
extern s32 g_menu_fade;
extern s32 g_menu_cursor;
extern s32 main_menu_column;
extern s32 main_menu_row;
extern s8 D_00404648[];
extern s8 main_menu_modes[][6];
extern u8 g_player_side;
extern u8 g_menu_flags;
extern u8 g_menu_step;
extern u8 game_mode;

extern K_3303D0 *task_start(void (*)(void), s8 *, s32, s32, s32);
extern s32 pad_missing(void);
extern s32 menu_button_held(s32, s32);
extern s8 menu_cursor_up_down(s8, s32);
extern s8 menu_cursor_left_right(s8, s32);
extern void music_play(s32);
extern void music_stop(void);
extern void sound_play(s32, s32);
extern void stage_free(void);
extern void game_variables_reset(void);
extern void heap_reset(void);
extern void scene3d_moving_show(void);
extern void scene3d_moving_hide(void);
extern void boot_game_start(void);
extern void files_forget_all(void);
extern void menu_screen_begin(void);
extern void menu_curtain_task(void);
extern void menu_item_slide_in(void (*)(void), s8, s8, s16, s32, s32);
extern void menu_item_slide_in_last(void (*)(void), s8, s8, s16, s32, s32);
extern void menu_state_clear(void);
extern void main_menu_item_task(void);
extern void menu_background_task(void);
extern void main_menu_mode_start(s8);
extern void task_main_menu(void);

#ifdef KOFXI_PORT
/* port/src/mainmenu.c: ATOMISWAVE over NETPLAY, the console's NETWORK MATCH */
extern int port_arcade_here;
extern void window_arcade(void);
extern void port_menu_move(int, s8 (*)(s8, s8), int);
/* and EXIT GAME under GAME OPTION, that asks first */
extern int port_exit_here;
extern int port_replays_here;           /* and REPLAYS under PRACTICE */
s32 netplay_comes(void);                /* he has asked for his room from PRACTICE */
static s32 comes;
extern int port_exit_asks(void);
extern void port_exit_ask(void);
extern void port_exit_answer(void);
extern void port_exit_no(void);
extern void port_netplay_task(void);
extern void port_menu_music(int);
extern s8 g_menu_which;
extern void task_set(void (*)(void));
#endif

/* 0x3303D0 */
void task_main_menu(void) {
    W_3303D0 *w;
    s32 k;
#ifdef KOFXI_PORT
    if (g_menu_step != 2) {
        port_exit_no();
    }
#endif
    switch (g_menu_step) {
    case 0:
        menu_screen_begin();
        g_menu_cursor = main_menu_modes[main_menu_column][main_menu_row];
        D_01DDE7C0 = 3;
        w = task_start(menu_background_task, D_00404648, 0, 0x34, 0)->w;
        w->v8 = g_menu_cursor;
        w->v10 = 0x5A;
        w->vC = 1;
        w->v10 = 0;
        w->v14 = 0;
        w->v18 = 0;
        scene3d_moving_hide();
        g_menu_step++;
#ifdef KOFXI_PORT
        port_menu_music(0);
#else
        music_play(15);
#endif
        break;
    case 9:
        menu_screen_begin();
        g_menu_cursor = main_menu_modes[main_menu_column][main_menu_row];
        D_01DDE7C0 = 3;
        scene3d_moving_show();
        g_menu_step = 1;
#ifdef KOFXI_PORT
        port_menu_music(0);             /* if it has not been stopped, it goes on */
#else
        music_play(15);
#endif
        break;
    case 1:
        if ((g_menu_frames & 3) == 0 && g_menu_items_in < 6) {
            if (g_menu_items_in == 5) {
#ifdef KOFXI_PORT
                menu_item_slide_in(main_menu_item_task, 0, 11, -0x120, 0x180, 0x20);
#endif
                menu_item_slide_in_last(main_menu_item_task, 0, g_menu_items_in, -0x120, g_menu_items_in * 32 + 0xC0, 0x20);
            } else {
                menu_item_slide_in(main_menu_item_task, 0, g_menu_items_in, -0x120, g_menu_items_in * 32 + 0xC0, 0x20);
            }
            g_menu_items_in++;
        }
        if ((g_menu_frames & 3) == 0) {
            D_01DDE7C0--;
#ifdef KOFXI_PORT
            if (D_01DDE7C0 == 2) {
                menu_item_slide_in(main_menu_item_task, 1, 10, 0x280, 0x180, 0x160);
            }
            if (D_01DDE7C0 == -1) {
                menu_item_slide_in(main_menu_item_task, 1, 9, 0x280, 0x100, 0x160);
            }
#endif
            if (D_01DDE7C0 >= 0) {
                menu_item_slide_in(main_menu_item_task, 1, D_01DDE7C0 + 6, 0x280, D_01DDE7C0 * 32 + 0x120, 0x160);
            }
        }
        if ((g_menu_flags & 1) && (g_menu_flags & 2)) {
            g_menu_step++;
        }
        g_menu_frames++;
        break;
    case 2:
#ifdef KOFXI_PORT
        if (port_exit_asks()) {
            port_exit_answer();
            break;
        }
        k = main_menu_row;
        main_menu_row = menu_cursor_up_down(main_menu_row, 6);
        port_menu_move(k, (s8 (*)(s8, s8))menu_cursor_left_right, pad_missing());
        g_menu_cursor = port_arcade_here || port_exit_here || port_replays_here ? 20 : main_menu_modes[main_menu_column][main_menu_row];
        if (comes = netplay_comes()) {
            port_arcade_here = port_exit_here = port_replays_here = 0;
            main_menu_row = 3;
            main_menu_column = 1;
            g_menu_cursor = 12;
        }
        if (main_menu_row < 3 && pad_missing() && !port_arcade_here) {
#else
        main_menu_row = menu_cursor_up_down(main_menu_row, 6);
        main_menu_column = menu_cursor_left_right(main_menu_column, 2);
        g_menu_cursor = main_menu_modes[main_menu_column][main_menu_row];
        if (main_menu_row < 3 && pad_missing()) {
#endif
            main_menu_column = 0;
            g_menu_cursor = main_menu_modes[0][main_menu_row];
        }
        k = 0;
#ifdef KOFXI_PORT
        if (comes) {
            k = 1;
        } else
#endif
        if (menu_button_held(0x2000, 1)) {
            k = 1;
        } else if (menu_button_held(0x2000, 2)) {
            k = 2;
        } else if (menu_button_held(0x4000, 3)) {
            g_menu_step++;
            sound_play(0x13E, 0);
            stage_free();
            game_variables_reset();
            heap_reset();
            files_forget_all();
            boot_game_start();
            music_stop();
            break;
        }
        if (k == 0) {
            break;
        }
        if ((g_menu_cursor == 1 || g_menu_cursor == 3 || g_menu_cursor == 5) && pad_missing()) {
            break;
        }
        sound_play(0x126, 0);
#ifdef KOFXI_PORT
        if (port_exit_here) {
            port_exit_ask();
            break;
        }
        if (port_arcade_here) {
            window_arcade();
            break;
        }
        if (port_replays_here) {
            g_menu_cursor = 12;         /* it goes as NETPLAY does */
        }
        if (g_menu_cursor == 12 || g_menu_cursor == 11 || g_menu_cursor == 7 || g_menu_cursor == 10) {
            port_menu_music(1);         /* the menu's goes on in its screens */
        } else
#endif
        music_stop();
        g_player_side = k - 1;
        menu_state_clear();
        scene3d_moving_show();
#ifdef KOFXI_PORT
        if (!(g_menu_cursor == 12 || g_menu_cursor == 11 || g_menu_cursor == 7 || g_menu_cursor == 10)) {
#else
        if (!(g_menu_cursor == 11 || g_menu_cursor == 7 || g_menu_cursor == 10)) {
#endif
            task_start(menu_curtain_task, D_00404648, 0, 0, 0);
            g_menu_fade = 0;
            g_menu_step = 4;
        } else {
            g_menu_step = 5;
        }
        break;
    case 4:
        if (g_menu_flags & 0xC) {
            game_mode = g_menu_cursor;
            main_menu_mode_start(g_player_side);
            main_menu_row = 0;
            main_menu_column = 0;
            g_menu_step = 10;
        }
        break;
    case 5:
        if ((g_menu_flags & 1) && (g_menu_flags & 2)) {
#ifdef KOFXI_PORT
            if (g_menu_cursor == 12) {
                task_set(port_netplay_task);
                g_menu_which = 1;
                break;
            }
#endif
            game_mode = g_menu_cursor;
            main_menu_mode_start(g_player_side);
            g_menu_step = 0;
        }
        break;
    }
}
