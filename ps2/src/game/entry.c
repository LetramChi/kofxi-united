/* entry.c - the match's settings and who is playing: the resets, the board's settings, and
 * once a frame a side joining or continuing, wherever the game is
 * From kofxi-atomiswave's src/game/entry.c, the same game on another board. */
#include "game/kofxi.h"

typedef struct {
    int unk[4];
    void *work;                 /* 16 */
} TASK;

/* a player, as far as this file writes it (504 bytes) */
typedef struct {
    char unk0[10];
    unsigned char played_by;     /* 10: how the player plays */
    char unkB[9];
    unsigned short wins;         /* 20: the wins in a row */
    char unk16[46];
    int score;                   /* 68 */
    int combo_bonus;             /* 72 */
    int score_total;             /* 76: the score */
    char unk50[504];
} PLAYER;                       /* 0x248 bytes; a field's name carries its place on the arcade */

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

extern int g_debug_tool_flags;
extern unsigned char g_join_forbidden_as2;
extern unsigned char g_join_notices;
extern int D_009BDA10_2;
extern char g_story_step;                /* the round's step */
extern unsigned char g_stage_number_as2;
extern unsigned char D_009BD9F0;
extern unsigned char D_009BD9E8;
extern unsigned char D_009BD9E0;
extern unsigned char D_009BD9D8;
extern unsigned char g_scene_ending;       /* 255: a screen is already ending */
extern unsigned char g_sides_new;
extern unsigned char sides_in_play;       /* the sides playing, a bit each */
extern unsigned char g_sides_out;
extern unsigned char g_sides_playing_as2;       /* the side that has just joined */
extern unsigned char g_credits_new_now;
extern unsigned char g_credits_new;       /* the sides with new credits */
extern unsigned short scene;      /* what the game is showing: kind and screen */
extern unsigned char g_player_states[];
extern unsigned char g_sides_count;       /* the sides */
extern int g_round_load_step;
extern PLAYER teams[4];
extern unsigned char D_009BB828[];
extern unsigned char g_wins_places[];

void select_timers_default(void);
void task_after_current_set(void (*func)(TASK *t));
void task_set(void (*func)(TASK *t));
void wins_limit_from_setting(void);
void players_reset(void);
void players_state_keep(void);
void continue_count(unsigned char side);
void other_player_mark(unsigned char side);
void play_time_frame(void);
void join_forbid_quiet(void);
void players_give_records(void);
void sound_cursor(void);
int side_may_continue(unsigned char side);
int side_has_credit(unsigned char side);
void ranking_which(int a, int b);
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
void gauge_demo_end_as2(TASK *t);
void opening_end(TASK *t);
void boss_before_end(TASK *t);
void coin_demo_start(TASK *t);
void coin_demo_end(TASK *t);
void coin_demo2_start(TASK *t);
void coin_demo2_end(TASK *t);
void logo_end(TASK *t);
void boss_before_end_as4(TASK *t);
void boss_before_end_as5(TASK *t);
void warning_end_as2(TASK *t);

void side_join(unsigned char side);
void side_join_free(unsigned char side);
short D_0092F350;
extern unsigned char g_sides_playing;

/* back to nobody playing */
void game_reset(void)
{
    int i;

    g_debug_tool_flags = 0;
    sides_in_play = 0;
    g_sides_out = 0;
    scene = 0;
    g_sides_count = 2;
    g_story_step = 0;
    g_stage_number_as2 = 0;
    D_009BDA10_2 = 0;
    D_009BD9F0 = 0;
    D_009BD9E8 = 0;
    D_009BD9E0 = 0;
    D_009BD9D8 = 0;
    D_0092F350 = 0;
    g_credits_new_now = 0;
    g_credits_new = 0;
    g_scene_ending = 0;
    for (i = 0; i < 4; i++) {
        D_009BB828[i] = 255;
        g_wins_places[i] = 255;
    }
    ranking_which(0, 0);
    wins_limit_from_setting();
    players_reset();
    return;
}

/* the same, keeping the screen and the credits */
void game_reset_keep_screen(void)
{
    int i;

    g_debug_tool_flags = 0;
    sides_in_play = 0;
    g_sides_playing = 0;
    g_sides_out = 0;
    g_sides_count = 2;
    g_story_step = 0;
    g_stage_number_as2 = 0;
    D_009BD9F0 = 0;
    D_009BD9E8 = 0;
    D_009BD9E0 = 0;
    D_009BD9D8 = 0;
    D_0092F350 = 0;
    g_scene_ending = 0;
    for (i = 0; i < 4; i++) {
        D_009BB828[i] = 255;
        g_wins_places[i] = 255;
    }
    wins_limit_from_setting();
    players_reset();
    return;
}

/* the same, after a screen of its own */
void logos_back_after_screen(void)
{
    int i;

    g_debug_tool_flags = 0;
    sides_in_play = 0;
    g_sides_out = 0;
    scene = 0;
    g_sides_count = 2;
    g_story_step = 0;
    g_stage_number_as2 = 0;
    D_009BD9F0 = 0;
    D_009BD9E8 = 0;
    D_009BD9E0 = 0;
    D_009BD9D8 = 0;
    D_0092F350 = 0;
    for (i = 0; i < 4; i++) {
        D_009BB828[i] = 255;
        g_wins_places[i] = 255;
    }
    ranking_which(0, 0);
    wins_limit_from_setting();
    players_reset();
    return;
}
