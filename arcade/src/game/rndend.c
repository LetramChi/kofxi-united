/* rndend.c - after a round: the next stage, what comes next (round, continue, ending) and
 * the task that goes on to it
 * @base 8C0CD7B0 */
#include "kofxi.h"

/* a player's slot, as far as this file reads it (504 bytes) */
typedef struct {
    char unk0[10];
    unsigned char played_by;    /* 10 */
    char unk11[9];
    unsigned short wins;        /* 20: rounds won */
    char unk22[10];
    unsigned short w32;         /* 32 */
    unsigned short w34;         /* 34 */
    short w36;                  /* 36 */
    short w38;                  /* 38 */
    char unk40[28];
    long score;                 /* 68 */
    char unk72[432];
} PLAYER;

extern PLAYER g_teams[4];

typedef struct TASK {
    long unk[4];
    void *work;                 /* 16 */
} TASK;

extern long g_round_flags;
unsigned char round_result(void);
extern char g_stage_number;
extern unsigned char g_sides_playing;
extern unsigned short g_scene_number;
unsigned char sides_by_cpu(void);
extern char g_story_step;
unsigned char sides_that_won(void);
void scores_check(void);
void wins_check(void);
extern unsigned short g_records_made;
void join_forbid_quiet(void);
void task_rewind(TASK *t);
void players_all_out(void);
void task_set(void (*func)(TASK *t), TASK *t);
void round_start(TASK *t);
void victory_start(TASK *t);
void stage_end_hook(unsigned char a);
void coin_demo2_start(TASK *t);
void coin_demo_start(TASK *t);
void ranking_start(TASK *t);
void attract_start(TASK *t);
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
#ifdef KOFXI_PORT             /* what it is; SHC gives the ROM's code with the other */
char credit_status(void);
#else
unsigned short credit_status(void);
#endif
long ending_earned(long a);
extern short g_wins_limit;
extern unsigned char g_side_joined;
extern unsigned char g_sides_out;
extern unsigned char g_setting_switches;
extern unsigned short g_scene_number_before;
void score_enter_name(unsigned char side);
void wins_enter_name(unsigned char side);
extern short g_continue_countdown[2];
void player_state3(unsigned char side);
extern unsigned char g_join_notices;
long score_place(long n);
long wins_place(short n);
extern char g_score_places[4];
extern char g_wins_places[4];
extern char g_8C369DE4;
extern char g_8C369DE5;
extern unsigned char g_name_entry_wanted[4];
extern char g_8C36A348[4][80];
extern short g_name_keys[4];
extern short g_name_stick_repeat[4];
extern short g_name_stick_idle[4];
extern short g_round_timer[5];
extern char g_continues_used[4];
int rand(void);
char *character_misc_block(long ch, long n);
extern char g_8C12F310[];
void player_gives_up(unsigned char a);
void victory_start_kind1(TASK *t);
void continue_start_after_stage(TASK *t);
void players_out_state2(void);
void game_over_start_after_stage(TASK *t);
void players_out_state3(void);
void boss_after_start(TASK *t);
void name_entry_start(TASK *t);
unsigned short round_what_next(void);

#ifdef KOFXI_PORT
int event_result(int what, int winner, void *task);
int event_next(void *task);
int select_goes(void *task);
#endif

/* the next stage, unless the game is over */
void stage_next(void)
{
    long u16;
    unsigned char b;
    char u14;
    char u13;
    unsigned char j;
    unsigned char i;
    char u10;
    char u9;
    char u8;
    long u4;
    long u0;

    b = round_result();
    if (!b) {
        g_stage_number++;
        for (i = 0; i < 4; i++) {
            if (1 << i & g_sides_playing) {
                break;
            }
        }
        for (j = 0; j < 4; j++) {
            if (!(1 << j & g_sides_playing)) {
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
    long u8[2];
    unsigned short s;
    unsigned char m;
    unsigned char w;
    char u3;
    unsigned char i;

    s = g_scene_number;
    if (s == 258) {
        return 1;
    }
    m = sides_by_cpu();
    m = m & 3;
    for (i = 0; i < 4; i++) {
        if (1 << i & g_sides_playing) {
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
    scores_check();
    wins_check();
    if (g_records_made & 3) {
        return 7;
    }
    return 4;
}

/* the round is over: goes on to what comes next */
PORT_ONLY(void replay_over(void);)
void round_scene_next(TASK *t)
{
    unsigned short s;
    unsigned short r;
    char u7;
    unsigned char m;
    char u5;
    unsigned char a;
    char b;
    char c;

    PORT_ONLY(replay_over();)
    join_forbid_quiet();
    m = sides_by_cpu();
    m = m & 3;
    s = g_scene_number;
    if (s == 258) {
        task_rewind(t);
        players_all_out();
        return;
    }
#ifdef KOFXI_PORT
    if (select_goes(t)) return;
#endif
    r = round_what_next();
#ifdef KOFXI_PORT
    if (event_result(r, !(sides_that_won() & 1), t)) return;        /* port/src/event.c */
#endif
    switch (r) {
    case 0:
        task_set(round_start, t);
        return;
    case 1:
        task_set(victory_start, t);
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
        task_set(victory_start_kind1, t);
        return;
    case 3:
        task_set(continue_start_after_stage, t);
        players_all_out();
        players_out_state2();
        return;
    case 4:
        task_set(game_over_start_after_stage, t);
        players_all_out();
        players_out_state3();
        return;
    case 5:
        task_set(victory_start, t);
        return;
    case 6:
        task_set(boss_after_start, t);
        g_story_step = 13;
        return;
    case 7:
        task_set(name_entry_start, t);
        players_all_out();
        return;
    default:
        task_set(victory_start, t);
        return;
    }
}

/* after the continue screen or a stage's end: where the game goes in each mode */
void scene_after_stage(TASK *t)
{
    unsigned short s;
    unsigned short r;
    unsigned char j;
    unsigned char i;
    unsigned char m;
    unsigned char w;
    unsigned char a;
    unsigned char b;
    unsigned char c;
    char u4;
    long x;

    join_forbid_quiet();
    m = sides_by_cpu();
    m = m & 3;
    for (i = 0; i < 4; i++) {
        if (!(1 << i & m)) {
            break;
        }
    }
    s = g_scene_number;
#ifdef KOFXI_PORT
    if (event_next(t)) return;
#endif
    switch (s) {
    case 1:
        r = credit_status();
        switch (r) {
        case 0:
            task_set(coin_demo2_start, t);
            return;
        case 1:
            task_set(coin_demo_start, t);
            return;
        case 2:
            task_set(ranking_start, t);
            return;
        default:
            task_set(ranking_start, t);
            return;
        }
    case 5:
        r = credit_status();
        switch (r) {
        case 0:
            task_set(coin_demo2_start, t);
            return;
        case 1:
            task_set(coin_demo_start, t);
            return;
        case 2:
            task_set(ranking_start, t);
            return;
        default:
            task_set(ranking_start, t);
            return;
        }
    case 7:
        r = credit_status();
        switch (r) {
        case 0:
            task_set(coin_demo2_start, t);
            return;
        case 1:
            task_set(coin_demo_start, t);
            return;
        case 2:
            task_set(attract_start, t);
            return;
        default:
            task_set(attract_start, t);
            return;
        }
    case 772:
        task_set(game_over_start_after_stage, t);
        players_all_out();
        players_out_state3();
        return;
    case 773:
        task_set(select_start, t);
        return;
    case 774:
        task_set(board_error_start, t);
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
            task_set(leader_select_start, t);
            return;
        case 9:
            task_set(leader_select_start, t);
            return;
        case 10:
            g_story_step = 8;
            task_set(leader_select_start, t);
            return;
        case 11:
            g_story_step = 6;
            task_set(leader_select_start, t);
            return;
        case 12:
            g_story_step = 7;
            task_set(leader_select_start, t);
            return;
        case 13:
            g_story_step = 14;
            task_set(ending_start, t);
            return;
        case 14:
            g_story_step = 15;
            task_set(staff_roll_start, t);
            return;
        case 15:
            g_story_step = 16;
            task_set(bonus_start, t);
            return;
        case 16:
            scores_check();
            wins_check();
            if (g_records_made & 3) {
                task_set(name_entry_start, t);
                players_all_out();
                return;
            }
            task_set(game_over_start_after_stage, t);
            players_all_out();
            players_out_state3();
            return;
        }
    case 776:
        if (!m) {
            a = sides_that_won();
            b = 1;
            c = 0;
            if (a & 1) {
                b = 0;
                c = 1;
            }
            if (g_wins_limit == -1 || g_teams[b].wins < g_wins_limit) {
                if (a == g_side_joined) {
                }
                if (g_stage_number == 3) {
                    x = ending_earned(b);
                    switch (x) {
                    case 0:
                        task_set(leader_select_start, t);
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
                        task_set(leader_select_start, t);
                        return;
                    }
                    task_set(demo_movie_start_after_round, t);
                    return;
                }
                if (g_stage_number == 4) {
                    switch (g_story_step) {
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                        g_story_step = 10;
                        task_set(middle_start, t);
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
                        task_set(leader_select_start, t);
                        return;
                    }
                }
                if (g_stage_number == 6) {
                    switch (g_story_step) {
                    case 0:
                    case 8:
                        g_story_step = 11;
                        task_set(middle_boss_start, t);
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
                        task_set(leader_select_start, t);
                        return;
                    }
                }
                if (g_stage_number == 7) {
                    switch (g_story_step) {
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                        g_story_step = 7;
                        task_set(leader_select_start, t);
                        return;
                    case 6:
                        g_story_step = 12;
                        task_set(boss_before_start, t);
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
                        task_set(leader_select_start, t);
                        return;
                    }
                }
                task_set(leader_select_start, t);
                return;
            }
            scores_check();
            wins_check();
            if (g_records_made & 3) {
                task_set(name_entry_start, t);
                players_all_out();
                return;
            }
            task_set(game_over_start_after_stage, t);
            players_all_out();
            players_out_state3();
            return;
        }
        w = round_result();
        switch (w) {
        case 0:
            if (g_stage_number == 3) {
                x = ending_earned(i);
                switch (x) {
                case 0:
                    task_set(leader_select_start, t);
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
                    task_set(leader_select_start, t);
                    return;
                }
                task_set(demo_movie_start_after_round, t);
                return;
            }
            if (g_stage_number == 4) {
                switch (g_story_step) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                    g_story_step = 10;
                    task_set(middle_start, t);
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
                    task_set(leader_select_start, t);
                    return;
                }
            }
            if (g_stage_number == 6) {
                switch (g_story_step) {
                case 0:
                case 8:
                    g_story_step = 11;
                    task_set(middle_boss_start, t);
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
                    task_set(leader_select_start, t);
                    return;
                }
            }
            if (g_stage_number == 7) {
                switch (g_story_step) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                    g_story_step = 7;
                    task_set(leader_select_start, t);
                    return;
                case 6:
                    g_story_step = 12;
                    task_set(boss_before_start, t);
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
                    task_set(leader_select_start, t);
                    return;
                }
            }
            task_set(leader_select_start, t);
            return;
        case 1:
        case 2:
            scores_check();
            wins_check();
            if (g_records_made & 3) {
                task_set(name_entry_start, t);
                players_all_out();
                return;
            }
            if (g_setting_switches & 4) {
                task_set(continue_start_after_stage, t);
                players_all_out();
                players_out_state2();
                return;
            }
            task_set(game_over_start_after_stage, t);
            players_all_out();
            players_out_state3();
            return;
        }
    case 777:
        task_set(select_start, t);
        return;
    case 778:
        m = 0;
        for (j = 0; j < 4; j++) {
            if (!(1 << j & g_sides_playing)) {
                m |= 1 << j;
            }
        }
        if (m & 3) {
            if (g_story_step == 1 || g_story_step == 2 || g_story_step == 3 || g_story_step == 4 || g_story_step == 5) {
                task_set(leader_select_start, t);
                return;
            }
        }
        task_set(select_start, t);
        return;
    case 779:
        task_set(leader_select_start, t);
        return;
    case 780:
        g_records_made = 0;
        if (g_setting_switches & 4) {
            if (g_story_step < 12) {
            if ((g_sides_out & 3) == 3) {
                task_set(game_over_start_after_stage, t);
                players_all_out();
                players_out_state3();
                return;
            }
            if (g_wins_limit != -1) {
                if (g_teams[0].wins >= g_wins_limit) {
                    task_set(game_over_start_after_stage, t);
                    players_all_out();
                    players_out_state3();
                    return;
                } else if (g_teams[1].wins >= g_wins_limit) {
                    task_set(game_over_start_after_stage, t);
                    players_all_out();
                    players_out_state3();
                    return;
                }
            }
            task_set(continue_start_after_stage, t);
            players_all_out();
            players_out_state2();
            return;
        }
        }
        task_set(game_over_start_after_stage, t);
        players_all_out();
        players_out_state3();
        return;
    case 781:
        task_set(leader_select_start, t);
        return;
    case 782:
        task_set(select_start, t);
        return;
    case 783:
        if (!m) {
            if (g_scene_number_before != 776) {
                task_set(game_over_start_after_stage, t);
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
            if (g_wins_limit == -1 || g_teams[b].wins < g_wins_limit) {
                if (a == g_side_joined) {
                }
                stage_end_hook(b);
                player_gives_up(c);
                task_set(leader_select_start, t);
                return;
            }
            scores_check();
            wins_check();
            if (g_records_made & 3) {
                task_set(name_entry_start, t);
                players_all_out();
                return;
            }
            task_set(game_over_start_after_stage, t);
            players_all_out();
            players_out_state3();
            return;
        }
        w = round_result();
        switch (w) {
        case 0:
            if (g_stage_number == 4) {
                switch (g_story_step) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                    g_story_step = 10;
                    task_set(middle_start, t);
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
                    task_set(leader_select_start, t);
                    return;
                }
            }
            if (g_stage_number == 6) {
                switch (g_story_step) {
                case 0:
                case 8:
                    g_story_step = 11;
                    task_set(middle_boss_start, t);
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
                    task_set(leader_select_start, t);
                    return;
                }
            }
            if (g_stage_number == 7) {
                switch (g_story_step) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                    g_story_step = 7;
                    task_set(leader_select_start, t);
                    return;
                case 6:
                    g_story_step = 12;
                    task_set(boss_before_start, t);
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
                    task_set(leader_select_start, t);
                    return;
                }
            }
            task_set(leader_select_start, t);
            return;
        case 1:
        case 2:
            scores_check();
            wins_check();
            if (g_records_made & 3) {
                task_set(name_entry_start, t);
                players_all_out();
                return;
            }
            if (g_setting_switches & 4) {
                task_set(continue_start_after_stage, t);
                players_all_out();
                players_out_state2();
                return;
            }
            task_set(game_over_start_after_stage, t);
            players_all_out();
            players_out_state3();
            return;
        }
    }
    task_set(game_over_start_after_stage, t);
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

    g_teams[side].played_by = 0;
    g_sides_playing &= ~(1 << side);
    g_sides_out |= 1 << side;
    score_enter_name(side);
    wins_enter_name(side);
    g_continue_countdown[0] = 0;
    g_continue_countdown[1] = 59;
    player_state3(side);
    g_join_notices |= 1 << side + 2;
}

/* the players' scores: which of them makes the ranking */
void scores_check(void)
{
    long i;
    long n;

    g_records_made &= 0xFFFE;
    for (i = 0; i < 4; i++) {
        if (1 << i & g_sides_playing) {
            n = score_place(g_teams[i].score);
            if (n <= 9) {
                g_records_made |= 1;
                g_score_places[i] = n;
                g_8C369DE4 = n + 1;
            }
        }
    }
}

/* the same for the rounds won */
void wins_check(void)
{
    long i;
    long n;

    g_records_made &= 0xFFFD;
    for (i = 0; i < 4; i++) {
        if (1 << i & g_sides_playing) {
            n = wins_place(g_teams[i].wins);
            if (n <= 9) {
                g_records_made |= 2;
                g_wins_places[i] = n;
                g_8C369DE5 = n + 1;
            }
        }
    }
}

/* a side's score makes the ranking: its name is entered */
void score_enter_name(unsigned char side)
{
    long n;

    n = score_place(g_teams[side].score);
    if (n <= 9) {
        g_name_entry_wanted[side] |= 1;
        g_score_places[side] = n;
        g_8C36A348[side][0] = 0;
        g_name_keys[side] = 0;
        g_name_stick_repeat[side] = 0;
        g_name_stick_idle[side] = 0;
    }
}

/* the same for the rounds won */
void wins_enter_name(unsigned char side)
{
    long n;

    n = wins_place(g_teams[side].wins);
    if (n <= 9) {
        g_name_entry_wanted[side] |= 2;
        g_wins_places[side] = n;
        g_8C36A348[side][0] = 0;
    }
}

/* the ending a side has earned: 1, 2, 3 or 4/5 at random */
long ending_earned(long side)
{
    PLAYER *p;
    long r;

    r = 0;
    p = &g_teams[side];
    if (p->w34 >= 2 && !p->w36 && p->w38 == 0 && g_round_timer[4] <= 10800 && !g_continues_used[side]) {
        r = 2;
    } else if (p->w34 + p->w32 >= 6 && !p->w36 && !p->w38) {
        if ((long)(rand() * 0.0006103515625f) % 2) {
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
