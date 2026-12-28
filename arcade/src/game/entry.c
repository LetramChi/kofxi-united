/* entry.c - the match's settings and who is playing: the resets, the board's settings, and
 * once a frame a side joining or continuing, wherever the game is
 * @base 8C0D9C58 */
#include "kofxi.h"

typedef struct {
    long unk[4];
    void *work;                 /* 16 */
} TASK;

/* a player, as far as this file writes it (504 bytes) */
typedef struct {
    char unk0[10];
    unsigned char played_by;    /* 10: 1 a human, 2 the CPU */
    char unk11[9];
    unsigned short wins;        /* 20: the wins in a row */
    char unk22[46];
    long score;                 /* 68 */
    long combo_bonus;           /* 72 */
    long score_total;           /* 76: the score */
    char unk80[424];
} PLAYER;

/* the operator's settings, saved in the backup memory */
extern unsigned char g_8C189129;
extern unsigned char g_8C18912A;
extern unsigned char g_8C18912B;
extern unsigned char g_8C18912C;
extern unsigned char g_8C18912D;
extern unsigned char g_8C18912E;
extern unsigned char g_8C18912F;
extern unsigned char g_8C189130;
extern unsigned char g_8C189131;
extern unsigned char g_8C189132;
extern unsigned char g_8C189133;

extern long g_debug_tool_flags;
extern unsigned char g_join_forbidden;
extern unsigned char g_join_notices;
extern long g_8C27CA98;
extern char g_story_step;                /* the round's step */
extern unsigned char g_stage_number;
extern unsigned char g_8C27CA9E;
extern unsigned char g_8C27CA9F;
extern unsigned char g_8C27CAA1;
extern unsigned char g_8C27CAA2;
extern unsigned char g_scene_ending;       /* 255: a screen is already ending */
extern unsigned char g_sides_new;
extern unsigned char g_sides_playing;       /* the sides playing, a bit each */
extern unsigned char g_sides_out;
extern unsigned char g_side_joined;       /* the side that has just joined */
extern unsigned char g_credits_new_now;
extern unsigned char g_credits_new;       /* the sides with new credits */
extern unsigned short g_scene_number;      /* what the game is showing: kind and screen */
extern unsigned char g_player_states[];
extern unsigned char g_sides_count;       /* the sides */
extern long g_round_load_step;
extern PLAYER g_teams[4];
extern unsigned char g_score_places[];
extern unsigned char g_wins_places[];

void select_timers_default(void);
void scene_set_next(void (*func)(TASK *t));
void scene_go(void (*func)(TASK *t));
void level_from_setting(void);
void players_reset(void);
void players_state_keep(void);
void continue_count(unsigned char side);
void other_player_mark(unsigned char side);
void play_time_frame(void);
void join_forbid_quiet(void);
void players_give_records(void);
void sound_cursor(void);
#ifdef KOFXI_PORT             /* what it is; SHC gives the ROM's code with the other */
char side_may_continue(unsigned char side);
#else
long side_may_continue(unsigned char side);
#endif
#ifdef KOFXI_PORT             /* what it is; SHC gives the ROM's code with the other */
char side_has_credit(unsigned char side);
#else
long side_has_credit(unsigned char side);
#endif
void ranking_which(long a, long b);
void coin_demo_clear(void);
void sxCreditTakeOne(unsigned char side);

/* the screens to go to, and the ends of the ones being left */
void demo_movie_start_after_round(TASK *t);
void new_game(TASK *t);
void order_select_end(TASK *t);
void part_end(TASK *t);
void round_free(TASK *t);
void victory_end(TASK *t);
void continue_end(TASK *t);
void continue_service_start_after_stage(TASK *t);
void ranking_end(TASK *t);
void opening_end(TASK *t);
void boss_before_end(TASK *t);
void coin_demo_start(TASK *t);
void coin_demo_end(TASK *t);
void coin_demo2_start(TASK *t);
void coin_demo2_end(TASK *t);
void logo_end(TASK *t);
void middle_end(TASK *t);
void middle_boss_end(TASK *t);
void rating_end(TASK *t);

void side_join(unsigned char side);
void side_join_free(unsigned char side);

/* the file's variables, in the order they have in RAM (8C369E10-8C369E9C) */
/* and as the game uses them */
unsigned char g_game_settings;
unsigned char g_8C369E11;
unsigned char g_8C369E12;
unsigned char g_setting_wins_limit;
unsigned char g_language;
unsigned char g_board_area;
unsigned char g_8C369E16;
unsigned char g_8C369E17;
unsigned char g_8C369E18;
unsigned char g_setting_switches;               /* the switches, a bit each */
unsigned char g_8C369E1A;
short g_8C369E1C;
unsigned char g_8C369E1E[126];          /* nothing refers to it */

/* back to nobody playing */
void game_reset(void)
{
    long i;

    g_debug_tool_flags = 0;
    g_sides_playing = 0;
    g_sides_out = 0;
    g_scene_number = 0;
    g_sides_count = 2;
    g_story_step = 0;
    g_stage_number = 0;
    g_8C27CA98 = 0;
    g_8C27CA9E = 0;
    g_8C27CA9F = 0;
    g_8C27CAA1 = 0;
    g_8C27CAA2 = 0;
    g_8C369E1C = 0;
    g_credits_new_now = 0;
    g_credits_new = 0;
    g_scene_ending = 0;
    for (i = 0; i < 4; i++) {
        g_score_places[i] = 255;
        g_wins_places[i] = 255;
    }
    ranking_which(0, 0);
    level_from_setting();
    players_reset();
    return;
}

/* the same, keeping the screen and the credits */
void game_reset_keep_screen(void)
{
    long i;

    g_debug_tool_flags = 0;
    g_sides_playing = 0;
    g_sides_out = 0;
    g_sides_count = 2;
    g_story_step = 0;
    g_stage_number = 0;
    g_8C27CA9E = 0;
    g_8C27CA9F = 0;
    g_8C27CAA1 = 0;
    g_8C27CAA2 = 0;
    g_8C369E1C = 0;
    g_scene_ending = 0;
    for (i = 0; i < 4; i++) {
        g_score_places[i] = 255;
        g_wins_places[i] = 255;
    }
    level_from_setting();
    players_reset();
    return;
}

/* the same, after a screen of its own */
void game_reset_after_screen(void)
{
    long i;

    g_debug_tool_flags = 0;
    g_sides_playing = 0;
    g_sides_out = 0;
    g_scene_number = 0;
    g_sides_count = 2;
    g_story_step = 0;
    g_stage_number = 0;
    g_8C27CA9E = 0;
    g_8C27CA9F = 0;
    g_8C27CAA1 = 0;
    g_8C27CAA2 = 0;
    g_8C369E1C = 0;
    for (i = 0; i < 4; i++) {
        g_score_places[i] = 255;
        g_wins_places[i] = 255;
    }
    ranking_which(0, 0);
    level_from_setting();
    players_reset();
    return;
}

/* the game's settings from the operator's and the board's */
void game_settings_load(void)
{
    SX_SYSTEM_CONFIG c;

    sxConfigGet(&c);
    g_game_settings = g_8C189129;
    g_8C369E12 = 1;
    g_8C369E11 = g_8C18912B;
    g_setting_wins_limit = g_8C18912C;
    switch (g_8C189131) {
    case 0:
        break;
    case 1:
        g_setting_wins_limit = 4;
        break;
    }
    g_language = c.language;
    g_board_area = c.area;
    g_8C369E16 = c.volume;
    g_8C369E17 = g_8C189132;
    g_8C369E18 = g_8C189133;
    g_setting_switches = 0;
    switch (g_8C18912F) {
    case 0:
        break;
    case 1:
        g_setting_switches |= 1;
        break;
    }
    switch (g_8C189130) {
    case 0:
        break;
    case 1:
        g_setting_switches |= 2;
        break;
    }
    switch (g_8C18912D) {
    case 0:
        break;
    case 1:
        g_setting_switches |= 4;
        break;
    }
    switch (g_8C18912E) {
    case 0:
        break;
    case 1:
        g_setting_switches |= 8;
        break;
    }
    switch (g_8C18912A) {
    case 0:
        break;
    case 1:
        g_setting_switches |= 64;
        break;
    }
    switch (c.advertise) {
    case 0:
        g_setting_switches |= 32;
        break;
    case 1:
        break;
    }
    switch (c.audio) {
    case 1:
        g_setting_switches |= 16;
        break;
    case 0:
        break;
    }
    g_8C369E1A = 1;
}

/* once a frame: a side that may join or continue does, from whatever is showing */
void joins_frame(void)
{
    unsigned char i;
    unsigned char other;
    unsigned char done;
    long unused;
    long r;
    unsigned short kind;
    unsigned short screen;

    done = 0;
    for (i = 0; i < g_sides_count; i++) {
        r = side_may_continue(i);
        if (!r) {
            continue;
        }
        kind = g_scene_number & 0xFF00;
        screen = g_scene_number;
        switch (kind) {
        case 0:
            switch (screen) {
            case 0:
                break;
            case 1:
                break;
            case 2:
                if (done == 1) {
                    break;
                }
                if (r & 1) {
                    scene_set_next(coin_demo2_start);
                    done = 1;
                } else {
                    scene_set_next(coin_demo_start);
                    done = 2;
                }
                if (g_scene_ending != 255) {
                    join_forbid_quiet();
                    scene_go(part_end);
                }
                break;
            case 4:
                if (done == 1) {
                    break;
                }
                if (r & 1) {
                    scene_set_next(coin_demo2_start);
                    done = 1;
                } else {
                    scene_set_next(coin_demo_start);
                    done = 2;
                }
                if (g_scene_ending != 255) {
                    join_forbid_quiet();
                    scene_go(logo_end);
                }
                break;
            case 5:
            case 6:
            case 7:
                break;
            case 8:
                if (done == 1) {
                    break;
                }
                if (r & 1) {
                    scene_set_next(coin_demo2_start);
                    done = 1;
                } else {
                    scene_set_next(coin_demo_start);
                    done = 2;
                }
                if (g_scene_ending != 255) {
                    join_forbid_quiet();
                    scene_go(rating_end);
                }
                break;
            }
            break;
        case 256:
            switch (screen) {
            case 256:
                if (done == 1) {
                    break;
                }
                if (r & 1) {
                    scene_set_next(coin_demo2_start);
                    done = 1;
                    if (g_scene_ending != 255) {
                        join_forbid_quiet();
                        scene_go(opening_end);
                    }
                } else {
                    scene_set_next(coin_demo_start);
                    done = 2;
                    if (g_scene_ending != 255) {
                        join_forbid_quiet();
                        scene_go(opening_end);
                    }
                }
                break;
            case 260:
                if (done == 1) {
                    break;
                }
                if (r & 1) {
                    scene_set_next(coin_demo2_start);
                    done = 1;
                    if (g_scene_ending != 255) {
                        g_round_load_step = 0;
                        join_forbid_quiet();
                        scene_go(order_select_end);
                    }
                } else {
                    scene_set_next(coin_demo_start);
                    done = 2;
                    if (g_scene_ending != 255) {
                        g_round_load_step = 0;
                        join_forbid_quiet();
                        scene_go(order_select_end);
                    }
                }
                break;
            case 258:
                if (done == 1) {
                    break;
                }
                if (r & 1) {
                    scene_set_next(coin_demo2_start);
                    done = 1;
                    if (g_scene_ending != 255) {
                        g_round_load_step = 0;
                        join_forbid_quiet();
                        scene_go(round_free);
                    }
                } else {
                    scene_set_next(coin_demo_start);
                    done = 2;
                    if (g_scene_ending != 255) {
                        g_round_load_step = 0;
                        join_forbid_quiet();
                        scene_go(round_free);
                    }
                }
                break;
            case 259:
                if (done == 1) {
                    break;
                }
                if (r & 1) {
                    scene_set_next(coin_demo2_start);
                    done = 1;
                    if (g_scene_ending != 255) {
                        join_forbid_quiet();
                        scene_go(ranking_end);
                    }
                } else {
                    scene_set_next(coin_demo_start);
                    done = 2;
                    if (g_scene_ending != 255) {
                        join_forbid_quiet();
                        scene_go(ranking_end);
                    }
                }
                break;
            case 261:
                break;
            case 262:
                if (done == 1) {
                    break;
                }
                if (r & 1) {
                    scene_set_next(coin_demo2_start);
                    done = 1;
                } else {
                    scene_set_next(coin_demo_start);
                    done = 2;
                }
                break;
            }
            break;
        case 512:
            switch (screen) {
            case 512:
                if (r & 1) {
                    scene_set_next(coin_demo2_start);
                    if (g_scene_ending != 255) {
                        join_forbid_quiet();
                        scene_go(coin_demo_end);
                    }
                } else {
                    coin_demo_clear();
                }
                break;
            case 513:
                if (r == 5) {
                    if (!((1 << i) & g_sides_playing)) {
                        side_join(i);
                        if (g_setting_wins_limit == 4) {
                            other = (i + 1) & 1;
                            if (!((1 << other) & g_sides_playing)) {
                                side_join_free(other);
                            }
                        }
                        scene_set_next(new_game);
                        if (g_scene_ending != 255) {
                            join_forbid_quiet();
                            scene_go(coin_demo2_end);
                        }
                    }
                } else {
                    if (r & 1) {
                        coin_demo_clear();
                    } else {
                        coin_demo_clear();
                    }
                }
                break;
            }
            break;
        case 768:
            switch (screen) {
            case 774:
            case 778:
                break;
            case 770:
                if (r == 5) {
                    if (!((1 << i) & g_sides_playing)) {
                        side_join(i);
                        continue_count(i);
                        g_side_joined = 0;
                        g_side_joined |= 1 << i;
                        scene_set_next(demo_movie_start_after_round);
                        if (g_scene_ending != 255) {
                            g_round_load_step = 0;
                            join_forbid_quiet();
                            scene_go(order_select_end);
                        }
                    }
                }
                break;
            case 771:
                if (r == 5) {
                    if (!((1 << i) & g_sides_playing)) {
                        njSetBackColor(0xFF0000, 0xFF0000, 0xFF0000);
                        side_join(i);
                        continue_count(i);
                        g_side_joined = 0;
                        g_side_joined |= 1 << i;
                        scene_set_next(demo_movie_start_after_round);
                        if (g_scene_ending != 255) {
                            g_round_load_step = 0;
                            join_forbid_quiet();
                            scene_go(round_free);
                        }
                    }
                }
                break;
            case 775:
                if (r == 5) {
                    switch (g_story_step) {
                    case 10:
                        if (!((1 << i) & g_sides_playing)) {
                            side_join(i);
                            continue_count(i);
                            g_side_joined = 0;
                            g_side_joined |= 1 << i;
                            g_story_step = 8;
                            scene_set_next(demo_movie_start_after_round);
                            if (g_scene_ending != 255) {
                                join_forbid_quiet();
                                scene_go(middle_end);
                            }
                        }
                        break;
                    case 11:
                        if (!((1 << i) & g_sides_playing)) {
                            side_join(i);
                            continue_count(i);
                            g_side_joined = 0;
                            g_side_joined |= 1 << i;
                            g_story_step = 6;
                            scene_set_next(demo_movie_start_after_round);
                            if (g_scene_ending != 255) {
                                join_forbid_quiet();
                                scene_go(middle_boss_end);
                            }
                        }
                        break;
                    case 12:
                        if (!((1 << i) & g_sides_playing)) {
                            side_join(i);
                            continue_count(i);
                            g_side_joined = 0;
                            g_side_joined |= 1 << i;
                            g_story_step = 7;
                            scene_set_next(demo_movie_start_after_round);
                            if (g_scene_ending != 255) {
                                join_forbid_quiet();
                                scene_go(boss_before_end);
                            }
                        }
                        break;
                    case 0:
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
            case 776:
                if (r == 5) {
                    if (!((1 << i) & g_sides_playing)) {
                        side_join(i);
                        continue_count(i);
                        g_round_load_step = 0;
                        g_side_joined = 0;
                        g_side_joined |= 1 << i;
                        scene_set_next(demo_movie_start_after_round);
                        if (g_scene_ending != 255) {
                            join_forbid_quiet();
                            scene_go(victory_end);
                        }
                    }
                }
                break;
            case 779:
                break;
            case 773:
                break;
            case 768:
            case 777:
                if (r == 5) {
                    if (!((1 << i) & g_sides_playing)) {
                        side_join(i);
                        continue_count(i);
                        players_give_records();
                    }
                }
                break;
            case 769:
                if (r == 5) {
                    if (!((1 << i) & g_sides_playing)) {
                        side_join(i);
                        continue_count(i);
                        players_give_records();
                        select_timers_default();
                    }
                }
                break;
            case 772:
                if (r == 5) {
                    if (!((1 << i) & g_sides_playing)) {
                        side_join(i);
                        continue_count(i);
                        other_player_mark(i);
                        scene_set_next(continue_service_start_after_stage);
                        if (g_scene_ending != 255) {
                            join_forbid_quiet();
                            scene_go(continue_end);
                        }
                    }
                }
                break;
            case 780:
            case 781:
            case 782:
            case 783:
                break;
            }
            break;
        case 65280:
            switch (screen) {
            case 65280:
                break;
            }
            break;
        }
    }
    play_time_frame();
    players_state_keep();
}

/* side joins, taking its credit */
void side_join(unsigned char side)
{
    sxCreditTakeOne(side);
    g_sides_playing |= 1 << side;
    g_sides_new |= 1 << side;
    g_player_states[side] = 1;
    g_join_notices &= ~((1 << (side + 2)) | (1 << side));
    g_teams[side].played_by = 1;
    g_teams[side].score = 0;
    g_teams[side].combo_bonus = 0;
    g_teams[side].score_total = 0;
    g_teams[side].wins = 0;
    g_score_places[side] = 255;
    g_wins_places[side] = 255;
    ranking_which(0, 0);
    g_8C27CAA2 = 0;
    sound_cursor();
}

/* side joins with the other's credit */
void side_join_free(unsigned char side)
{
    g_sides_playing |= 1 << side;
    g_sides_new |= 1 << side;
    g_player_states[side] = 1;
    g_join_notices &= ~((1 << (side + 2)) | (1 << side));
    g_teams[side].played_by = 1;
    g_teams[side].score = 0;
    g_teams[side].combo_bonus = 0;
    g_teams[side].score_total = 0;
    g_teams[side].wins = 0;
    g_score_places[side] = 255;
    g_wins_places[side] = 255;
    g_8C27CAA2 = 0;
    sound_cursor();
}

/* a new credit takes the attract mode to the title */
void credit_to_title(void)
{
    long r;
    unsigned short kind;
    unsigned short screen;
    unsigned char i;

    if (g_credits_new) {
        if (!(g_join_forbidden & 3)) {
            if (g_scene_ending != 255) {
                for (i = 0; i < g_sides_count; i++) {
                    r = side_has_credit(i);
                    kind = g_scene_number & 0xFF00;
                    screen = g_scene_number;
                    switch (kind) {
                    case 0:
                        switch (screen) {
                        case 0:
                            g_credits_new = 0;
                            break;
                        case 1:
                            g_credits_new = 0;
                            break;
                        case 2:
                            if (r & 1) {
                                scene_set_next(coin_demo2_start);
                            } else {
                                scene_set_next(coin_demo_start);
                            }
                            if (g_scene_ending != 255) {
                                join_forbid_quiet();
                                scene_go(part_end);
                            }
                            g_credits_new = 0;
                            break;
                        case 4:
                            if (r & 1) {
                                scene_set_next(coin_demo2_start);
                            } else {
                                scene_set_next(coin_demo_start);
                            }
                            if (g_scene_ending != 255) {
                                join_forbid_quiet();
                                scene_go(logo_end);
                            }
                            g_credits_new = 0;
                            break;
                        case 5:
                        case 6:
                        case 7:
                            g_credits_new = 0;
                            break;
                        case 8:
                            if (r & 1) {
                                scene_set_next(coin_demo2_start);
                            } else {
                                scene_set_next(coin_demo_start);
                            }
                            if (g_scene_ending != 255) {
                                join_forbid_quiet();
                                scene_go(rating_end);
                            }
                            g_credits_new = 0;
                            break;
                        }
                        break;
                    case 256:
                        switch (screen) {
                        case 256:
                            if (r & 1) {
                                scene_set_next(coin_demo2_start);
                                if (g_scene_ending != 255) {
                                    join_forbid_quiet();
                                    scene_go(opening_end);
                                }
                            } else {
                                scene_set_next(coin_demo_start);
                                if (g_scene_ending != 255) {
                                    join_forbid_quiet();
                                    scene_go(opening_end);
                                }
                            }
                            g_credits_new = 0;
                            break;
                        case 260:
                            if (r & 1) {
                                scene_set_next(coin_demo2_start);
                                if (g_scene_ending != 255) {
                                    g_round_load_step = 0;
                                    join_forbid_quiet();
                                    scene_go(order_select_end);
                                }
                            } else {
                                scene_set_next(coin_demo_start);
                                if (g_scene_ending != 255) {
                                    g_round_load_step = 0;
                                    join_forbid_quiet();
                                    scene_go(order_select_end);
                                }
                            }
                            g_credits_new = 0;
                            break;
                        case 258:
                            if (r & 1) {
                                scene_set_next(coin_demo2_start);
                                if (g_scene_ending != 255) {
                                    g_round_load_step = 0;
                                    join_forbid_quiet();
                                    scene_go(round_free);
                                }
                            } else {
                                scene_set_next(coin_demo_start);
                                if (g_scene_ending != 255) {
                                    g_round_load_step = 0;
                                    join_forbid_quiet();
                                    scene_go(round_free);
                                }
                            }
                            g_credits_new = 0;
                            break;
                        case 259:
                            if (r & 1) {
                                scene_set_next(coin_demo2_start);
                                if (g_scene_ending != 255) {
                                    join_forbid_quiet();
                                    scene_go(ranking_end);
                                }
                            } else {
                                scene_set_next(coin_demo_start);
                                if (g_scene_ending != 255) {
                                    join_forbid_quiet();
                                    scene_go(ranking_end);
                                }
                            }
                            g_credits_new = 0;
                            break;
                        case 261:
                            g_credits_new = 0;
                            break;
                        case 262:
                            g_credits_new = 0;
                            break;
                        }
                        g_credits_new = 0;
                        break;
                    case 512:
                        switch (screen) {
                        case 512:
                            g_credits_new = 0;
                            break;
                        case 513:
                            g_credits_new = 0;
                            break;
                        }
                        g_credits_new = 0;
                        break;
                    case 768:
                        switch (screen) {
                        case 768:
                        case 769:
                        case 770:
                        case 771:
                        case 772:
                        case 773:
                        case 774:
                        case 775:
                        case 776:
                        case 777:
                        case 778:
                        case 779:
                        case 780:
                        case 781:
                        case 782:
                        case 783:
                            g_credits_new = 0;
                            break;
                        }
                        g_credits_new = 0;
                        break;
                    case 65280:
                        switch (screen) {
                        case 65280:
                            g_credits_new = 0;
                            break;
                        }
                        g_credits_new = 0;
                        break;
                    }
                }
            }
        }
    }
}
