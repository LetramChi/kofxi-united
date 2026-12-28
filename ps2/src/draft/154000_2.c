/* 0x154000-0x154FFF, part 2: a first draft, made by a program (m2c) from the assembly and corrected until it compiles
 * to the same bytes. To be rewritten with real names and structures; see docs/matching.md. */

#include "game/types.h"

extern s16 g_stage_flags;
extern s16 camera_ptr;
extern s16 D_009BDB22;
extern s16 g_camera_corner;
extern s16 D_009BDB3E;
extern s32 D_009BDA20;
extern s32 g_round_load_step;
extern s32 g_round_flags;
extern s8 D_003DD148[];
extern s8 g_story_step;
extern u16 D_0092F108;
extern u16 D_0092F10A;
extern u16 scene;
extern u8 g_stage_loaded;
extern u8 g_fade_flags;
extern u8 g_scene_ending;
extern u8 g_sides_count;
extern u8 g_credits_hidden;
extern u8 g_sides_playing;
extern u8 sides_in_play;
extern u8 g_command_play_mode;
extern u8 g_pause_side;
extern u8 game_mode;
extern void *g_scene3d_file;

extern s32 side_credit_check(u8);
extern s32 sprintf(s8 *, s8 *, ...);
extern void *syMalloc(s32);
extern void gauge_demo_end(void);
extern void select_timers_default(void);
extern void order_select_end(void);
extern void stage_size_load(void);
extern void stage_blank_start(s32);
extern void sides_join_frame(void);
extern void side_join(u8);
extern void task_after_current_set(void (*)(void));
extern void victory_end(void);
extern void part_end(void);
extern void continue_end(void);
extern void continue_service_start_after_stage(void);
extern void story_demo_run_2(void);
extern void coin_demo_start(void);
extern void coin_demo2_start(void);
extern void coin_demo2_end(void);
extern void logo_end(void);
extern void opening_end(void);
extern void demo_movie_start_after_round(void);
extern void players_state_keep(void);
extern void continue_count(u8);
extern void other_player_mark(u8);
extern void func_001A0900(void);
extern void join_forbid_quiet(void);
extern void players_give_records(void);
extern void disc_file_read(s8 *, void *);
extern void heap_reset(void);
extern void pause_menu_open(void);
extern void scene3d_load(void);
extern void round_free(void);
extern void demo_run_to_black(void);
extern void demo_run_to_white(void);
extern void warning_end(void);
extern void files_forget_all(void);
extern void main_menu_start(void);
extern void njSetBackColor(s32, s32, s32);
extern void task_set(void (*)(void));

/* 0x154310 */
void stage_blank_start(s32 n) {
    s8 b[64];
    void *p;
    heap_reset();
    files_forget_all();
    njSetBackColor(0, 0, 0);
    g_stage_loaded = 9;
    D_009BDA20 = 1;
    stage_size_load();
    g_camera_corner = D_0092F108 - 0x140;
    D_009BDB3E = D_0092F10A - 0xF0;
    camera_ptr = 0x1C0;
    D_009BDB22 = 0xE0;
    g_stage_flags = 0;
    g_fade_flags = 0;
    sprintf(b, D_003DD148, n);
    p = syMalloc(0x380000);
    g_scene3d_file = p;
    disc_file_read(b, p);
    scene3d_load();
}

/* 0x154AB0 */
void sides_join_frame(void) {
    u8 i;
    u8 m = 0;
    s32 r;
    u16 hi;
    for (i = 0; i < g_sides_count; i++) {
        r = side_credit_check(i);
        if (r == 0) {
            continue;
        }
        hi = scene & 0xFF00;
        if (game_mode == 14) {
            if (hi != 0x300) {
                return;
            }
            if (scene != 0x303) {
                return;
            }
            if (g_scene_ending == 0xFF) {
                return;
            }
            if (!(g_round_flags & 4)) {
                return;
            }
            if (g_round_flags & 0x20180) {
                break;
            }
            pause_menu_open();
            return;
        }
        switch (hi) {
        case 0:
            switch (scene) {
            case 0:
            case 1:
                break;
            case 2:
                if (m != 1) {
                    if (r & 1) {
                        task_after_current_set(coin_demo2_start);
                        m = 1;
                    } else {
                        task_after_current_set(coin_demo_start);
                        m = 2;
                    }
                    if (g_scene_ending != 0xFF) {
                        join_forbid_quiet();
                        task_set(part_end);
                    }
                }
                break;
            case 4:
                if (m != 1) {
                    if (r & 1) {
                        task_after_current_set(coin_demo2_start);
                        m = 1;
                    } else {
                        task_after_current_set(coin_demo_start);
                        m = 2;
                    }
                    if (g_scene_ending != 0xFF) {
                        join_forbid_quiet();
                        task_set(logo_end);
                    }
                }
                break;
            case 3:
            case 5:
            case 6:
            case 7:
                break;
            case 8:
                if (m != 1) {
                    if (r & 1) {
                        task_after_current_set(coin_demo2_start);
                        m = 1;
                    } else {
                        task_after_current_set(coin_demo_start);
                        m = 2;
                    }
                    if (g_scene_ending != 0xFF) {
                        join_forbid_quiet();
                        task_set(warning_end);
                    }
                }
                break;
            }
            break;
        case 0x100:
            switch (scene) {
            case 0x100:
                if (m != 1) {
                    if (r & 1) {
                        task_after_current_set(coin_demo2_start);
                        m = 1;
                        if (g_scene_ending != 0xFF) {
                            join_forbid_quiet();
                            task_set(opening_end);
                        }
                    } else {
                        task_after_current_set(coin_demo_start);
                        task_after_current_set(main_menu_start);
                        m = 2;
                        if (g_scene_ending != 0xFF) {
                            join_forbid_quiet();
                            task_set(opening_end);
                        }
                    }
                }
                break;
            case 0x104:
                if (m != 1) {
                    if (r & 1) {
                        task_after_current_set(coin_demo2_start);
                        m = 1;
                        if (g_scene_ending != 0xFF) {
                            g_round_load_step = 0;
                            join_forbid_quiet();
                            task_set(order_select_end);
                        }
                    } else {
                        task_after_current_set(coin_demo_start);
                        m = 2;
                        if (g_scene_ending != 0xFF) {
                            g_round_load_step = 0;
                            join_forbid_quiet();
                            task_set(order_select_end);
                        }
                    }
                }
                break;
            case 0x102:
                if (m != 1) {
                    if (r & 1) {
                        task_after_current_set(coin_demo2_start);
                        m = 1;
                        if (g_scene_ending != 0xFF) {
                            g_round_load_step = 0;
                            join_forbid_quiet();
                            task_set(round_free);
                        }
                    } else {
                        task_after_current_set(coin_demo_start);
                        m = 2;
                        if (g_scene_ending != 0xFF) {
                            g_round_load_step = 0;
                            join_forbid_quiet();
                            task_set(round_free);
                        }
                    }
                }
                break;
            case 0x103:
                if (m != 1) {
                    if (r & 1) {
                        task_after_current_set(coin_demo2_start);
                        m = 1;
                        if (g_scene_ending != 0xFF) {
                            join_forbid_quiet();
                            task_set(gauge_demo_end);
                        }
                    } else {
                        task_after_current_set(coin_demo_start);
                        m = 2;
                        if (g_scene_ending != 0xFF) {
                            join_forbid_quiet();
                            task_set(gauge_demo_end);
                        }
                    }
                }
                break;
            case 0x101:
            case 0x105:
                break;
            case 0x106:
                if (m != 1) {
                    if (r & 1) {
                        task_after_current_set(coin_demo2_start);
                        m = 1;
                    } else {
                        task_after_current_set(coin_demo_start);
                        m = 2;
                    }
                }
                break;
            }
            break;
        case 0x200:
            switch (scene) {
            case 0x201:
                g_credits_hidden |= 2;
                task_after_current_set(main_menu_start);
                if (g_scene_ending != 0xFF) {
                    task_set(coin_demo2_end);
                }
                break;
            case 0x202:
                break;
            }
            break;
        case 0x300:
            if (game_mode == 6) {
                if (!(sides_in_play & (1 << i))) {
                    break;
                }
            }
            if (game_mode == 7) {
                if (!(sides_in_play & (1 << i))) {
                    break;
                }
            }
            if (game_mode == 8) {
                if (!(sides_in_play & (1 << i))) {
                    break;
                }
                if ((g_command_play_mode == 9) && (g_pause_side != i)) {
                    break;
                }
            }
            if (game_mode == 13) {
                if (!(sides_in_play & (1 << i))) {
                    break;
                }
            }
            if (game_mode == 14) {
                if (!(sides_in_play & (1 << i))) {
                    break;
                }
            }
            switch (scene & 0xFFFF) {
            case 0x302:
                if (r == 5) {
                    if (!(sides_in_play & (1 << i))) {
                        side_join(i);
                        continue_count(i);
                        g_sides_playing = 0;
                        g_sides_playing |= 1 << i;
                        task_after_current_set(demo_movie_start_after_round);
                        if (g_scene_ending != 0xFF) {
                            g_round_load_step = 0;
                            join_forbid_quiet();
                            task_set(order_select_end);
                        }
                    }
                }
                break;
            case 0x303:
                if (r == 5) {
                    if (!(sides_in_play & (1 << i))) {
                        njSetBackColor(0xFF0000, 0xFF0000, 0xFF0000);
                        side_join(i);
                        continue_count(i);
                        g_sides_playing = 0;
                        g_sides_playing |= 1 << i;
                        task_after_current_set(demo_movie_start_after_round);
                        if (g_scene_ending != 0xFF) {
                            g_round_load_step = 0;
                            join_forbid_quiet();
                            task_set(round_free);
                        }
                    } else if (((g_scene_ending != 0xFF) && (g_round_flags & 4)) && (!(g_round_flags & 0x20180))) {
                        pause_menu_open();
                    }
                }
                break;
            case 0x307:
                if (r == 5) {
                    switch (g_story_step) {
                    case 0:
                        break;
                    case 10:
                        if (!(sides_in_play & (1 << i))) {
                            side_join(i);
                            continue_count(i);
                            g_sides_playing = 0;
                            g_sides_playing |= 1 << i;
                            g_story_step = 8;
                            task_after_current_set(demo_movie_start_after_round);
                            if (g_scene_ending != 0xFF) {
                                join_forbid_quiet();
                                task_set(demo_run_to_white);
                            }
                        }
                        break;
                    case 11:
                        if (!(sides_in_play & (1 << i))) {
                            side_join(i);
                            continue_count(i);
                            g_sides_playing = 0;
                            g_sides_playing |= 1 << i;
                            g_story_step = 6;
                            task_after_current_set(demo_movie_start_after_round);
                            if (g_scene_ending != 0xFF) {
                                join_forbid_quiet();
                                task_set(demo_run_to_black);
                            }
                        }
                        break;
                    case 12:
                        if (!(sides_in_play & (1 << i))) {
                            side_join(i);
                            continue_count(i);
                            g_sides_playing = 0;
                            g_sides_playing |= 1 << i;
                            g_story_step = 7;
                            task_after_current_set(demo_movie_start_after_round);
                            if (g_scene_ending != 0xFF) {
                                join_forbid_quiet();
                                task_set(story_demo_run_2);
                            }
                        }
                        break;
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                    case 6:
                    case 7:
                    case 8:
                    case 9:
                    case 13:
                    case 14:
                    case 15:
                    case 16:
                        break;
                    }
                }
                break;
            case 0x308:
                if (r == 5) {
                    if (!(sides_in_play & (1 << i))) {
                        side_join(i);
                        continue_count(i);
                        g_round_load_step = 0;
                        g_sides_playing = 0;
                        g_sides_playing |= 1 << i;
                        task_after_current_set(demo_movie_start_after_round);
                        if (g_scene_ending != 0xFF) {
                            join_forbid_quiet();
                            task_set(victory_end);
                        }
                    }
                }
                break;
            case 0x300:
            case 0x309:
                if (r == 5) {
                    if (!(sides_in_play & (1 << i))) {
                        side_join(i);
                        continue_count(i);
                        players_give_records();
                    }
                }
                break;
            case 0x301:
                if (r == 5) {
                    if (!(sides_in_play & (1 << i))) {
                        side_join(i);
                        continue_count(i);
                        players_give_records();
                        select_timers_default();
                    }
                }
                break;
            case 0x304:
                if (r == 5) {
                    if (!(sides_in_play & (1 << i))) {
                        side_join(i);
                        continue_count(i);
                        other_player_mark(i);
                        task_after_current_set(continue_service_start_after_stage);
                        if (g_scene_ending != 0xFF) {
                            join_forbid_quiet();
                            task_set(continue_end);
                        }
                    }
                }
                break;
            case 0x305:
            case 0x306:
            case 0x30A:
            case 0x30B:
            case 0x30C:
            case 0x30D:
            case 0x30E:
            case 0x30F:
                break;
            }
            break;
        case 0xFF00:
            break;
        }
    }
    func_001A0900();
    players_state_keep();
}
