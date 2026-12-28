/* rndend.c - after a round: the next stage, what comes next (round, continue, ending) and
 * the task that goes on to it
 * From kofxi-atomiswave's src/game/rndend.c, the same game on another board. */
#include "game/kofxi.h"

float njRandom(void);         /* 0 to 1 */

/* a player's slot, as far as this file reads it (504 bytes) */
typedef struct {
    char unk0[10];
    unsigned char played_by;     /* 10 */
    char unkB[9];
    unsigned short wins;         /* 20: rounds won */
    char unk16[10];
    unsigned short w32;          /* 32 */
    unsigned short w34;          /* 34 */
    unsigned short w36;                   /* 36 */
    unsigned short w38;                   /* 38 */
    char unk28[28];
    int score;                   /* 68 */
    char unk48[512];
} PLAYER;                       /* 0x248 bytes; a field's name carries its place on the arcade */

extern PLAYER teams[4];

typedef struct TASK {
    int unk[4];
    void *work;                 /* 16 */
} TASK;

extern int g_round_flags;
unsigned char round_result(void);
extern char g_stage_number_as2;
extern unsigned char sides_in_play;
extern unsigned short scene;
unsigned char sides_by_cpu(void);
extern char g_story_step;
unsigned char sides_that_won(void);
void scores_check(void);
void wins_check(void);
extern unsigned short g_records_made;
void join_forbid_quiet(void);
void task_rewind(TASK *t);
void players_all_out(void);
void object_set_function(void (*func)(TASK *t), TASK *t);
void round_start(TASK *t);
void victory_start_as2(TASK *t);
void stage_end_hook(unsigned char a);
void coin_demo2_start(TASK *t);
void coin_demo_start(TASK *t);
void ranking_start(TASK *t);
void scene_next(TASK *t);
void select_start(TASK *t);
void board_error_start(TASK *t);
void leader_select_start(TASK *t);
void ending_start(TASK *t);
void staff_roll_start(TASK *t);
void bonus_start(TASK *t);
void demo_movie_start_after_round(TASK *t);
void middle_start(TASK *t);
void middle_boss_start(TASK *t);
void boss_before_start(TASK *t);
unsigned short credit_is_in(void);
int ending_earned(int a);
extern short g_wins_limit;
extern unsigned char g_sides_playing_as2;
extern unsigned char g_sides_out;
extern unsigned char g_setting_switches;
extern unsigned short g_scene_number_before;
void score_enter_name(unsigned char side);
void wins_enter_name(unsigned char side);
extern short g_continue_countdown[2];
void player_state3(unsigned char side);
extern unsigned char g_join_notices;
int score_place(int n);
int wins_place(unsigned short n);
extern char D_009BB828[4];
extern char g_wins_places[4];
extern char D_004155D8;
extern char D_004155D0;
extern unsigned char g_name_entry_wanted[4];
extern char D_009BB6F4[4][80];
extern short g_name_keys[4];
extern short g_name_stick_repeat[4];
extern short g_name_stick_idle[4];
extern short g_round_timer[5];
extern unsigned char g_continues_used[4];
int rand(void);
char *character_misc_block(int ch, int n);
extern char D_0035C2E0[];
void player_gives_up(unsigned char side);
void victory_start_kind1(TASK *t);
void continue_start_after_stage(TASK *t);
void players_out_state2(void);
void game_over_start_after_stage(TASK *t);
void players_out_state3(void);
void boss_after_start(TASK *t);
void name_entry_start(TASK *t);
unsigned short round_what_next(void);
extern unsigned char game_mode;       /* the mode */
void victory_screen_end(void);
extern unsigned short save_hidden_unlocked;
void unlock_by_hidden_count(void);
void gallery_unlock_by_win(void);
void gallery_demo_back(TASK *t);
void music_stop(void);
void rematch_start(TASK *t);
void room_leave_send(TASK *t);
void unlock_pictures_show(TASK *t);
void autosave_start(TASK *t);
int task_set_with_next(void (*fn)(TASK *t), void (*next)(TASK *t));
extern unsigned short g_unlocks_new;

extern signed char g_challenge;
void waiting_game_restart();
void match_end(TASK *t);
void leader_select_start(TASK *t);
void select_start_as2(TASK *t);

/* the next stage, unless the game is over */
void stage_next(void)
{
    int u16;
    unsigned char b;
    char u14;
    char u13;
    unsigned char j;
    unsigned char i;
    char u10;
    char u9;
    char u8;
    int u4;
    int u0;

    b = round_result();
    if (!b) {
        g_stage_number_as2++;
        for (i = 0; i < 4; i++) {
            if (sides_in_play & (1 << i)) {
                break;
            }
        }
        for (j = 0; j < 4; j++) {
            if (!(sides_in_play & (1 << j))) {
                break;
            }
        }
        return;
    }
    return;
}

/* what comes after the round: 1 the next round, 2 the ending, 4 the continue... */
unsigned short round_what_next(void)
{
    int u8[2];
    unsigned short s;
    unsigned char m;
    unsigned char w;
    char u3;
    unsigned char i;

    s = scene;
    if (s == 258) {
        return 1;
    }
    m = sides_by_cpu();
    m = m & 3;
    for (i = 0; i < 4; i++) {
        if (sides_in_play & (1 << i)) {
            break;
        }
    }
    if (m) {
        w = round_result();
        if (!(g_round_flags & 0x10000)) {
            switch (w) {
            case 0:
                if (g_story_step == 7) {
                    return 6;
                }
                return 1;
            case 1:
                return 1;
            case 2:
                return 1;
            }
        }
        switch (w) {
        case 0:
            if (g_story_step == 7) {
                return 6;
            }
            return 1;
        case 1:
            return 1;
        case 2:
            return 1;
        }
    }
    w = sides_that_won();
    if (w) {
        return 2;
    }
    if (game_mode == 1 || game_mode == 3 || game_mode == 5) {
        victory_screen_end();
        return 8;
    }
    scores_check();
    wins_check();
    if (g_records_made & 3) {
        return 7;
    }
    return 4;
}

/* the round is over: goes on to what comes next */
void round_scene_next(TASK *t)
{
    unsigned short s;
    unsigned short r;
    char u7;
    unsigned char m;
    char u5;
    unsigned char a;
    unsigned char b;
    unsigned char c;

    join_forbid_quiet();
    sides_by_cpu();
    if (scene == 258) {
        task_rewind(t);
        players_all_out();
        return;
    }
    r = round_what_next();
    if (game_mode == 13 || game_mode == 14) {
        switch (r) {
        case 1:
        case 2:
            if (game_mode == 14) {
                a = round_result();
                if (a) {
                    waiting_game_restart();
                    return;
                }
            } else {
                object_set_function(match_end, t);
                return;
            }
            break;
        case 4:
            if (game_mode == 14) {
                object_set_function(waiting_game_restart, t);
                return;
            }
            object_set_function(match_end, t);
            return;
        }
    }
    switch (r) {
    case 0:
        object_set_function(round_start, t);
        return;
    case 1:
        if (game_mode == 7 && g_challenge == 8) {
            object_set_function(leader_select_start, t);
            return;
        }
        object_set_function(victory_start_as2, t);
        return;
    case 2:
        a = sides_that_won();
        b = 1;
        c = 0;
        if (a & 1) {
            b = 0;
            c = 1;
        }
        stage_end_hook(b);
        player_gives_up(c);
        object_set_function(victory_start_kind1, t);
        return;
    case 3:
        object_set_function(continue_start_after_stage, t);
        players_all_out();
        players_out_state2();
        return;
    case 4:
        object_set_function(game_over_start_after_stage, t);
        players_all_out();
        players_out_state3();
        return;
    case 5:
        object_set_function(victory_start_as2, t);
        return;
    case 6:
        object_set_function(boss_after_start, t);
        g_story_step = 13;
        return;
    case 7:
        object_set_function(name_entry_start, t);
        players_all_out();
        return;
    case 8:
        object_set_function(select_start_as2, t);
        return;
    case 9:
        object_set_function(leader_select_start, t);
        return;
    default:
        object_set_function(victory_start_as2, t);
        return;
    }
}

/* after the continue screen or a stage's end: where the game goes in each mode */
/* after the continue screen or a stage's end: where the game goes in each mode */
void scene_after_stage(TASK *t)
{
    unsigned char j;
    unsigned char c;
    char u4;
    unsigned short r;
    unsigned char i;
    unsigned char w;
    unsigned char m;
    unsigned char b;
    int x;
    unsigned short s;
    unsigned char a;

    join_forbid_quiet();
    m = sides_by_cpu() & 3;
    for (i = 0; i < 4; i++) {
        if (!(m & (1 << i))) {
            break;
        }
    }
    s = scene;
    if (game_mode == 13 || game_mode == 14) {
        switch (s) {
        case 776:
            object_set_function(rematch_start, t);
            return;
        case 778:
            object_set_function(room_leave_send, t);
            return;
        }
    }
    switch (s) {
    case 1:
        r = credit_is_in();
        switch (r) {
        case 0:
            object_set_function(coin_demo2_start, t);
            return;
        case 1:
            object_set_function(coin_demo_start, t);
            return;
        case 2:
            object_set_function(ranking_start, t);
            return;
        default:
            object_set_function(ranking_start, t);
            return;
        }
    case 5:
        r = credit_is_in();
        switch (r) {
        case 0:
            if (g_unlocks_new) {
                object_set_function(unlock_pictures_show, t);
                return;
            }
            task_set_with_next(autosave_start, coin_demo2_start);
            return;
        case 1:
            object_set_function(coin_demo_start, t);
            return;
        case 2:
            object_set_function(ranking_start, t);
            return;
        default:
            object_set_function(ranking_start, t);
            return;
        }
    case 7:
        r = credit_is_in();
        switch (r) {
        case 0:
            object_set_function(coin_demo2_start, t);
            return;
        case 1:
            object_set_function(coin_demo_start, t);
            return;
        case 2:
            object_set_function(scene_next, t);
            return;
        default:
            object_set_function(scene_next, t);
            return;
        }
    case 772:
        object_set_function(game_over_start_after_stage, t);
        players_all_out();
        players_out_state3();
        return;
    case 773:
        object_set_function(select_start, t);
        return;
    case 774:
        object_set_function(board_error_start, t);
        return;
    case 775:
        switch (g_story_step) {
        case 0:
            g_story_step = 0;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            object_set_function(leader_select_start, t);
            return;
        case 9:
            object_set_function(leader_select_start, t);
            return;
        case 10:
            g_story_step = 8;
            object_set_function(leader_select_start, t);
            return;
        case 11:
            g_story_step = 6;
            object_set_function(leader_select_start, t);
            return;
        case 12:
            g_story_step = 7;
            object_set_function(leader_select_start, t);
            return;
        case 13:
            g_story_step = 14;
            object_set_function(ending_start, t);
            return;
        case 14:
            if (game_mode == 10) {
                object_set_function(gallery_demo_back, t);
                music_stop();
                players_all_out();
                return;
            }
            g_story_step = 15;
            object_set_function(staff_roll_start, t);
            return;
        case 15:
            if (game_mode == 10) {
                object_set_function(gallery_demo_back, t);
                music_stop();
                players_all_out();
                return;
            }
            if (game_mode == 0 || game_mode == 4) {
                gallery_unlock_by_win();
            }
            g_story_step = 16;
            object_set_function(bonus_start, t);
            return;
        case 16:
            scores_check();
            wins_check();
            if (g_records_made & 3) {
                object_set_function(name_entry_start, t);
                players_all_out();
                return;
            }
            object_set_function(game_over_start_after_stage, t);
            players_all_out();
            players_out_state3();
            return;
        }
    case 776:
        if (!m) {
            if (game_mode == 1 || game_mode == 3 || game_mode == 5) {
                victory_screen_end();
                object_set_function(select_start, t);
                return;
            }
            a = sides_that_won();
            b = 1;
            c = 0;
            if (a & 1) {
                b = 0;
                c = 1;
            }
            if (g_wins_limit == -1 || teams[b].wins < g_wins_limit) {
                if (g_stage_number_as2 == 3) {
                    x = ending_earned(b);
                    switch (x) {
                    case 0:
                        object_set_function(leader_select_start, t);
                        return;
                    case 1:
                        g_story_step = 1;
                        break;
                    case 2:
                        g_story_step = 2;
                        break;
                    case 3:
                        g_story_step = 3;
                        break;
                    case 4:
                        g_story_step = 4;
                        break;
                    case 5:
                        g_story_step = 5;
                        break;
                    default:
                        object_set_function(leader_select_start, t);
                        return;
                    }
                    object_set_function(demo_movie_start_after_round, t);
                    return;
                }
                if (g_stage_number_as2 == 4) {
                    switch (g_story_step) {
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                        g_story_step = 10;
                        object_set_function(middle_start, t);
                        return;
                    case 6:
                    case 7:
                    case 8:
                    case 9:
                    case 10:
                    case 11:
                    case 12:
                    case 13:
                    case 14:
                    case 15:
                    case 16:
                    default:
                        g_story_step = 8;
                        object_set_function(leader_select_start, t);
                        return;
                    }
                }
                if (g_stage_number_as2 == 6) {
                    switch (g_story_step) {
                    case 0:
                    case 8:
                        g_story_step = 11;
                        object_set_function(middle_boss_start, t);
                        return;
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                    case 6:
                    case 7:
                    case 9:
                    case 10:
                    case 11:
                    case 12:
                    case 13:
                    case 14:
                    case 15:
                    case 16:
                    default:
                        g_story_step = 6;
                        object_set_function(leader_select_start, t);
                        return;
                    }
                }
                if (g_stage_number_as2 == 7) {
                    switch (g_story_step) {
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                        g_story_step = 7;
                        object_set_function(leader_select_start, t);
                        return;
                    case 6:
                        g_story_step = 12;
                        object_set_function(boss_before_start, t);
                        return;
                    case 7:
                    case 8:
                    case 9:
                    case 10:
                    case 11:
                    case 12:
                    case 13:
                    case 14:
                    case 15:
                    case 16:
                    default:
                        g_story_step = 7;
                        object_set_function(leader_select_start, t);
                        return;
                    }
                }
                object_set_function(leader_select_start, t);
                return;
            }
            scores_check();
            wins_check();
            if (g_records_made & 3) {
                object_set_function(name_entry_start, t);
                players_all_out();
                return;
            }
            object_set_function(game_over_start_after_stage, t);
            players_all_out();
            players_out_state3();
            return;
        }
        w = round_result();
        switch (w) {
        case 0:
            if (g_stage_number_as2 == 3) {
                x = ending_earned(i);
                switch (x) {
                case 0:
                    object_set_function(leader_select_start, t);
                    return;
                case 1:
                    g_story_step = 1;
                    break;
                case 2:
                    g_story_step = 2;
                    break;
                case 3:
                    g_story_step = 3;
                    break;
                case 4:
                    g_story_step = 4;
                    break;
                case 5:
                    g_story_step = 5;
                    break;
                default:
                    object_set_function(leader_select_start, t);
                    return;
                }
                object_set_function(demo_movie_start_after_round, t);
                return;
            }
            if (g_stage_number_as2 == 4) {
                switch (g_story_step) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                    g_story_step = 10;
                    object_set_function(middle_start, t);
                    return;
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                case 14:
                case 15:
                case 16:
                default:
                    g_story_step = 8;
                    object_set_function(leader_select_start, t);
                    return;
                }
            }
            if (g_stage_number_as2 == 6) {
                switch (g_story_step) {
                case 0:
                case 8:
                    g_story_step = 11;
                    object_set_function(middle_boss_start, t);
                    return;
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                case 14:
                case 15:
                case 16:
                default:
                    g_story_step = 6;
                    object_set_function(leader_select_start, t);
                    return;
                }
            }
            if (g_stage_number_as2 == 7) {
                switch (g_story_step) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                    g_story_step = 7;
                    object_set_function(leader_select_start, t);
                    return;
                case 6:
                    g_story_step = 12;
                    object_set_function(boss_before_start, t);
                    return;
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                case 14:
                case 15:
                case 16:
                default:
                    g_story_step = 7;
                    object_set_function(leader_select_start, t);
                    return;
                }
            }
            object_set_function(leader_select_start, t);
            return;
        case 1:
        case 2:
            scores_check();
            wins_check();
            if (g_records_made & 3) {
                if (game_mode == 6) {
                    save_hidden_unlocked++;
                    unlock_by_hidden_count();
                }
                object_set_function(name_entry_start, t);
                players_all_out();
                return;
            }
            if (g_setting_switches & 4) {
                object_set_function(continue_start_after_stage, t);
                players_all_out();
                players_out_state2();
                return;
            }
            object_set_function(game_over_start_after_stage, t);
            players_all_out();
            players_out_state3();
            return;
        }
    case 777:
        object_set_function(select_start, t);
        return;
    case 778:
        m = 0;
        for (j = 0; j < 4; j++) {
            if (!(sides_in_play & 1 << j)) {
                m |= 1 << j;
            }
        }
        if (m & 3) {
            if (g_story_step == 1 || g_story_step == 2 || g_story_step == 3 || g_story_step == 4 || g_story_step == 5) {
                object_set_function(leader_select_start, t);
                return;
            }
        }
        object_set_function(select_start, t);
        return;
    case 779:
        object_set_function(leader_select_start, t);
        return;
    case 780:
        g_records_made = 0;
        if (g_setting_switches & 4) {
            if (g_story_step < 12) {
            if ((g_sides_out & 3) == 3) {
                object_set_function(game_over_start_after_stage, t);
                players_all_out();
                players_out_state3();
                return;
            }
            if (g_wins_limit != -1) {
                if (teams[0].wins >= g_wins_limit) {
                    object_set_function(game_over_start_after_stage, t);
                    players_all_out();
                    players_out_state3();
                    return;
                } else if (teams[1].wins >= g_wins_limit) {
                    object_set_function(game_over_start_after_stage, t);
                    players_all_out();
                    players_out_state3();
                    return;
                }
            }
            object_set_function(continue_start_after_stage, t);
            players_all_out();
            players_out_state2();
            return;
        }
        }
        object_set_function(game_over_start_after_stage, t);
        players_all_out();
        players_out_state3();
        return;
    case 781:
        object_set_function(leader_select_start, t);
        return;
    case 782:
        object_set_function(select_start, t);
        return;
    case 783:
        if (!m) {
            if (g_scene_number_before != 776) {
                object_set_function(game_over_start_after_stage, t);
                players_all_out();
                players_out_state3();
                return;
            }
            a = sides_that_won();
            b = 1;
            c = 0;
            if (a & 1) {
                b = 0;
                c = 1;
            }
            if (g_wins_limit == -1 || teams[b].wins < g_wins_limit) {
                stage_end_hook(b);
                player_gives_up(c);
                object_set_function(leader_select_start, t);
                return;
            }
            scores_check();
            wins_check();
            if (g_records_made & 3) {
                object_set_function(name_entry_start, t);
                players_all_out();
                return;
            }
            object_set_function(game_over_start_after_stage, t);
            players_all_out();
            players_out_state3();
            return;
        }
        w = round_result();
        switch (w) {
        case 0:
            if (g_stage_number_as2 == 4) {
                switch (g_story_step) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                    g_story_step = 10;
                    object_set_function(middle_start, t);
                    return;
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                case 14:
                case 15:
                case 16:
                default:
                    g_story_step = 8;
                    object_set_function(leader_select_start, t);
                    return;
                }
            }
            if (g_stage_number_as2 == 6) {
                switch (g_story_step) {
                case 0:
                case 8:
                    g_story_step = 11;
                    object_set_function(middle_boss_start, t);
                    return;
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                case 14:
                case 15:
                case 16:
                default:
                    g_story_step = 6;
                    object_set_function(leader_select_start, t);
                    return;
                }
            }
            if (g_stage_number_as2 == 7) {
                switch (g_story_step) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                    g_story_step = 7;
                    object_set_function(leader_select_start, t);
                    return;
                case 6:
                    g_story_step = 12;
                    object_set_function(boss_before_start, t);
                    return;
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                case 14:
                case 15:
                case 16:
                default:
                    g_story_step = 7;
                    object_set_function(leader_select_start, t);
                    return;
                }
            }
            object_set_function(leader_select_start, t);
            return;
        case 1:
        case 2:
            scores_check();
            wins_check();
            if (g_records_made & 3) {
                object_set_function(name_entry_start, t);
                players_all_out();
                return;
            }
            if (g_setting_switches & 4) {
                object_set_function(continue_start_after_stage, t);
                players_all_out();
                players_out_state2();
                return;
            }
            object_set_function(game_over_start_after_stage, t);
            players_all_out();
            players_out_state3();
            return;
        }
    }
    object_set_function(game_over_start_after_stage, t);
    players_all_out();
    players_out_state3();
    return;
}

void stage_end_hook(unsigned char a)
{
}

/* a player gives up: the side is out and the CPU takes it */
void player_gives_up(unsigned char side)
{
    char z = 0;

    teams[side].played_by = 0;
    sides_in_play &= ~(1 << side);
    g_sides_out |= 1 << side;
    score_enter_name(side);
    wins_enter_name(side);
    g_continue_countdown[0] = 0;
    g_continue_countdown[1] = 59;
    player_state3(side);
    g_join_notices |= (1 << side) << 2;
}

/* the players' scores: which of them makes the ranking */
void scores_check(void)
{
    int i;
    int n;

    g_records_made &= 0xFFFE;
    for (i = 0; i < 4; i++) {
        if (sides_in_play & (1 << i)) {
            n = score_place(teams[i].score);
            if (n <= 9) {
                g_records_made |= 1;
                D_009BB828[i] = n;
                D_004155D8 = n + 1;
            }
        }
    }
}

/* the same for the rounds won */
void wins_check(void)
{
    int i;
    int n;

    g_records_made &= 0xFFFD;
    if (game_mode == 0 || game_mode == 6) {
        for (i = 0; i < 4; i++) {
            if (sides_in_play & 1 << i) {
                n = wins_place(teams[i].wins);
                if (n <= 9) {
                    g_records_made |= 2;
                    g_wins_places[i] = n;
                    D_004155D0 = n + 1;
                }
            }
        }
    }
}

/* a side's score makes the ranking: its name is entered */
void score_enter_name(unsigned char side)
{
    int n;

    n = score_place(teams[side].score);
    if (n <= 9) {
        g_name_entry_wanted[side] |= 1;
        D_009BB828[side] = n;
        D_009BB6F4[side][0] = 0;
        g_name_keys[side] = 0;
        g_name_stick_repeat[side] = 0;
        g_name_stick_idle[side] = 0;
    }
}

/* the same for the rounds won */
void wins_enter_name(unsigned char side)
{
    int n;

    n = wins_place(teams[side].wins);
    if (n <= 9) {
        g_name_entry_wanted[side] |= 2;
        g_wins_places[side] = n;
        D_009BB6F4[side][0] = 0;
    }
}

/* the ending a side has earned: 1, 2, 3 or 4/5 at random */
int ending_earned(int side)
{
    PLAYER *p;
    int r;

    r = 0;
    p = &teams[side];
    if (p->w34 >= 2 && !p->w36 && p->w38 == 0 && g_round_timer[4] <= 10800 && !g_continues_used[side]) {
        r = 2;
    } else if (p->w34 + p->w32 >= 6 && !p->w36 && !p->w38) {
        if ((int)(njRandom() * 20.0f) % 2) {
            r = 4;
        } else {
            r = 5;
        }
    } else if (p->w34 >= 1 && g_round_timer[4] <= 10800 && g_continues_used[side] == 0) {
        r = 1;
    } else {
        r = 3;
    }
    return r;
}
