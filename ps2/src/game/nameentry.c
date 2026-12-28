/* nameentry.c - the screens between games that play a demo (the opening, the endings): each one
 * starts its demo, waits for its end or for a button, and closes it. And writing the name in the
 * tables of the best
 * From kofxi-atomiswave's src/game/nameentry.c, the same game on another board. */
#include "game/kofxi.h"

typedef struct TASK {
    void (*func)(struct TASK *t);
    char unk4[12];
    void *work;                 /* 16 */
} TASK;

/* a member as the tables see him */
typedef struct {
    char b0;
    unsigned char b1;           /* 1: the character */
    char unk2[30];
} MEMBER;

/* a side */
typedef struct {
    char unk0[20];
    unsigned short wins;         /* 20: wins in a row */
    char unk16[46];
    unsigned int score;          /* 68: the score */
    char unk48[260];
    MEMBER m[7];                 /* 252 */ /* +0x14C here */
    char unk22C[28];
} PLAYER;                       /* 0x248 bytes; a field's name carries its place on the arcade */

/* a place in the table of scores, and in the one of wins */
typedef struct {
    short chr[3];               /* 0: the team */
    char name[4];               /* 6 */
    unsigned int score;        /* 12 */
} RECORD;

typedef struct {
    short chr[3];
    char name[4];
    unsigned short wins;        /* 10 */
} RECORD2;

/* a name being written */
typedef struct {
    unsigned char b0;           /* 0: its step */
    char unk1;
    char name[4];               /* 2: the letters, by number */
    char unk6[20];
    short w26;                  /* 26: which one */
    short w28;                  /* 28: the letter under the cursor: 61 back, 62 end */
    short w30;
    short w32;                  /* 32: frames it stays once it is written */
    short w34;
    short w36;
    char unk38[6];
} ENTRY;

typedef struct {
    int l0;
    int l4;                    /* 4: 1 shown, 2 time over, 4 done, 8 written */
    char unk8[28];
    ENTRY n;                    /* 36 */
} NAMING;

typedef struct {
    short u;
    short v;
    short w;
    short h;
} CELL;

extern PLAYER teams[];
extern RECORD g_score_table[10];
extern RECORD2 g_wins_table[10];
extern unsigned char g_name_entry_wanted[4];     /* 1 writes his name for the score, 2 for the wins */
extern unsigned char g_sides_out;
extern unsigned short scene;       /* what the game is showing */
extern unsigned short g_scene_number_before;
extern unsigned char g_sides_count;        /* the sides */
extern unsigned int g_frame_count;        /* the frames */
extern unsigned short g_records_made;
extern unsigned char g_scene_ending;
extern unsigned char g_board_area;
extern char g_demo_running;                 /* the demo is running */
extern unsigned int g_demo_frames;        /* its frames */
extern char g_demo_over;                 /* it is over */
extern char g_demo_cut;                 /* it was cut */
extern CELL g_8C12EE44[];
extern CELL g_8C12EF1C[];
extern CELL D_00366230[];
extern char g_fixed_font[];               /* the font's texture */

int strcmp(const char *a, const char *b);
void leader_select_debug(TASK *t);
void tasks_clear(void);
void object_set_function(void (*func)(TASK *t), TASK *t);
void task_rewind(TASK *t);
void task_after_current_set(void (*func)(TASK *t));
void pads_clear(void);
unsigned short pad_read(int port, int kind);
void message_windows_clear(void);
void demo_start(TASK *t, int n);
int any_button_held(void);
void scene_number_set(int n);
void join_forbidden_by_mode(void);
void join_forbid(void);
void join_forbid_quiet(void);
void players_give_records(void);
void sounds_cut_all(void);
char music_fade_out_step(void);
void scene_next(TASK *t);
void fixed_font_palette(void);
void fixed_font_color(int col);
void scene_after_stage(TASK *t);
void demo_end(void);
void demo_state_clear(void);
char demo_state(void);
void draw_cell(CELL *c, void *tex, float x, float y, int a, int b, float z, float w, int col,
    int back);
void screen_fade_white(int alpha);
void screen_fade_black(int alpha);

void rating_start_as2(TASK *t);
void task_title(TASK *t);
void opening_end(TASK *t);
void boss_before_start(TASK *t);
void boss_before_wait(TASK *t);
void boss_before_end(TASK *t);
void boss_after_start(TASK *t);
void boss_after_wait(TASK *t);
void boss_before_end_as2(TASK *t);
void ending_start(TASK *t);
void ending_wait(TASK *t);
void ending_end(TASK *t);
void staff_roll_start(TASK *t);
void staff_roll_wait(TASK *t);
void boss_before_end_as3(TASK *t);
void coin_demo_clear(void);
void coin_demo_start(TASK *t);
void coin_demo_wait(TASK *t);
void coin_demo_end(TASK *t);
void coin_demo2_start(TASK *t);
void coin_demo2_wait(TASK *t);
void coin_demo2_end(TASK *t);
void rating_demo_start(TASK *t);
void logo_wait(TASK *t);
void logo_end(TASK *t);
void middle_start(TASK *t);
void middle_wait(TASK *t);
void boss_before_end_as4(TASK *t);
void middle_boss_start(TASK *t);
void middle_boss_wait(TASK *t);
void boss_before_end_as5(TASK *t);
void bonus_start(TASK *t);
void bonus_wait(TASK *t);
void bonus_end(TASK *t);
void warning_start(TASK *t);
void warning_wait(TASK *t);
void warning_end(TASK *t);
void rating_start(TASK *t);
void warning_wait_as2(TASK *t);
void warning_end_as2(TASK *t);
void name_entry_start(TASK *t);
void name_entry_wait(TASK *t);
void name_entry_end(TASK *t);
void name_entry_clear(void);
void name_entry_input(void);
int score_place(unsigned int score);
int wins_place(unsigned short wins);
void name_entry_side(unsigned char side);
void name_entry_insert(unsigned char side);
char name_not_allowed(char *name);
void name_entry_sticks(void);

int D_009BB6A0 = 0;                    /* how far each demo has faded */
int D_009BB698 = 0;

/* where each side writes his name */
extern short g_8C131E84[4];
extern short g_8C131E8C[4];

/* the names that are not allowed */
char D_003638A0[20][4] = {
    "69 ", " 69", "6 9", "ASS", "BUM",
    "CUM", "FAC", "FAG", "GAY", "JEW",
    "JIZ", "JAP", "KKK", "SEX", "WOG",
    "XXX", "XX ", " XX", "X X", "   ",
};

/* the letters, and the letter of each character */
extern char g_8C131EE4[64];

/* and where they are in the font's texture */
extern CELL g_8C131FA4[63];

/* the file's variables, in the order they have in RAM (8C36A320-8C36A4B0) */
unsigned short g_title_frames;              /* the frames of the title */
NAMING D_009BB6D0[4];
unsigned char D_009BB828[4];            /* the side's place in each table */
unsigned char g_wins_places[4];
short g_name_stick_idle[4];                    /* frames without the stick after a repeat */
short g_name_stick_repeat[4];                    /* and to the next one */
unsigned short g_name_keys[4];           /* the keys */
char D_009BB818;
short g_8C36A486[4];                    /* the time left */

extern unsigned char game_mode;       /* the mode */
extern char D_009BB6A8[];

extern char g_join_forbidden;
void preloaded_free(void);
void heap_reset(void);
void files_forget_all(void);
void common_sounds_load(int n);
void music_stop(void);

extern RECORD D_0092EDF0[10];
extern RECORD D_0092ED50[10];

extern RECORD2 D_0092EC50[10];

void task_title(TASK *t)
{
    if (g_demo_frames > 1450) {
        fixed_font_color(-1);
        draw_cell(D_00366230, g_fixed_font, 268.0f, 416.0f, 0, 1, 15.5f, 512.0f, -1, 0);
    }
    if (g_demo_running) {
        g_demo_frames++;
    }
    if (g_demo_over) {
        object_set_function(opening_end, t);
        join_forbid_quiet();
    }
    return;
}

void opening_end(TASK *t)
{
    if (demo_state() == 0) {
        demo_end();
    }
    if (demo_state() != 5) {
        return;
    }
    task_rewind(t);
    njSetBackColor(0, 0, 0);
    return;
}

void boss_before_start(TASK *t)
{
    pads_clear();
    tasks_clear();
    sounds_cut_all();
    join_forbidden_by_mode();
    njSetBackColor(0, 0, 0);
    scene_number_set(775);
    task_after_current_set(scene_after_stage);
    message_windows_clear();
    demo_start(t, 5);
    demo_state_clear();
    object_set_function(boss_before_wait, t);
    g_demo_frames = 0;
}

void story_demo_run_2(TASK *t);

void boss_before_wait(TASK *t)
{
    int skip = 0;

    if (g_demo_frames > 200) {
        skip = any_button_held();
    }
    if (g_demo_over || skip) {
        g_demo_cut = skip;
        object_set_function(story_demo_run_2, t);
        join_forbid();
    }
    if (g_demo_running) {
        g_demo_frames++;
    }
}

void boss_before_end(TASK *t)
{
    if (g_demo_cut != 0 && music_fade_out_step() == 0) {
        if (D_009BB6A0 < 255) {
            D_009BB6A0 += 2;
        }
        screen_fade_white(D_009BB6A0);
        return;
    }
    D_009BB6A0 = 0;
    g_demo_cut = 0;
    if (demo_state() == 0) {
        demo_end();
    }
    if (demo_state() != 5) {
        return;
    }
    task_rewind(t);
}

void boss_after_start(TASK *t)
{
    pads_clear();
    tasks_clear();
    sounds_cut_all();
    join_forbid();
    njSetBackColor(0, 0, 0);
    scene_number_set(775);
    task_after_current_set(scene_after_stage);
    message_windows_clear();
    demo_start(t, 6);
    demo_state_clear();
    object_set_function(boss_after_wait, t);
    g_demo_over = 0;
    g_demo_frames = 0;
}

void story_demo_run(TASK *t);

void boss_after_wait(TASK *t)
{
    int skip = 0;

    if (g_demo_frames > 200) {
        skip = any_button_held();
    }
    if (g_demo_over || skip) {
        g_demo_cut = skip;
        object_set_function(story_demo_run, t);
        join_forbid();
    }
    if (g_demo_running) {
        g_demo_frames++;
    }
}

void ending_start(TASK *t)
{
    pads_clear();
    tasks_clear();
    sounds_cut_all();
    join_forbid();
    njSetBackColor(0, 0, 0);
    scene_number_set(775);
    message_windows_clear();
    demo_start(t, 7);
    demo_state_clear();
    object_set_function(ending_wait, t);
    g_demo_over = 0;
    g_demo_frames = 0;
}

void ending_wait(TASK *t)
{
    int skip = 0;

    if (g_demo_frames > 200) {
        skip = any_button_held();
    }
    if (g_demo_over || skip) {
        g_demo_cut = skip;
        object_set_function(ending_end, t);
        join_forbid();
    }
    if (g_demo_running) {
        g_demo_frames++;
    }
}

void ending_end(TASK *t)
{
    if (g_demo_cut != 0 && music_fade_out_step() == 0) {
        if (D_009BB698 < 255) {
            D_009BB698 += 2;
        }
        screen_fade_black(D_009BB698);
        return;
    }
    D_009BB698 = 0;
    g_demo_cut = 0;
    if (demo_state() == 0) {
        demo_end();
    }
    if (demo_state() != 5) {
        return;
    }
    tasks_clear();
    object_set_function(scene_after_stage, t);
}

void staff_roll_start(TASK *t)
{
    pads_clear();
    tasks_clear();
    sounds_cut_all();
    join_forbid();
    njSetBackColor(0xFFFFFF, 0xFFFFFF, 0xFFFFFF);
    scene_number_set(775);
    task_after_current_set(scene_after_stage);
    message_windows_clear();
    demo_start(t, 2);
    demo_state_clear();
    object_set_function(staff_roll_wait, t);
    g_demo_over = 0;
    g_demo_frames = 0;
}

void staff_roll_wait(TASK *t)
{
    int skip = 0;

    if (g_demo_frames > 200) {
        skip = any_button_held();
    }
    if (g_demo_over || skip) {
        g_demo_cut = skip;
        object_set_function(boss_before_end_as3, t);
        join_forbid();
    }
    if (g_demo_running) {
        g_demo_frames++;
    }
}

void coin_demo_start(TASK *t)
{
    tasks_clear();
    pads_clear();
    njSetBackColor(0, 0, 0);
    scene_number_set(512);
    task_after_current_set(scene_next);
    join_forbidden_by_mode();
    message_windows_clear();
    demo_start(t, 8);
    demo_state_clear();
    object_set_function(coin_demo_wait, t);
    g_title_frames = 0;
    g_demo_running = 0;
    return;
}

void coin_demo_wait(TASK *t)
{
    if (g_demo_running) {
        fixed_font_color(-1);
        draw_cell(D_00366230, g_fixed_font, 268.0f, 416.0f, 0, 1, 15.5f, 512.0f, -1, 0);
    }
    if (g_title_frames > 3600 || g_demo_over == 1) {
        object_set_function(coin_demo_end, t);
        join_forbid_quiet();
    }
    g_title_frames++;
}

void coin_demo_end(TASK *t)
{
    if (demo_state() == 0) {
        demo_end();
    }
    if (demo_state() != 5) {
        return;
    }
    task_rewind(t);
}

void coin_demo2_start(TASK *t)
{
    tasks_clear();
    pads_clear();
    preloaded_free();
    heap_reset();
    files_forget_all();
    njSetBackColor(0, 0, 0);
    game_mode = 0;
    g_join_forbidden = 0;
    scene_number_set(513);
    task_after_current_set(scene_next);
    join_forbidden_by_mode();
    g_title_frames = 0;
    message_windows_clear();
    demo_start(t, 9);
    demo_state_clear();
    object_set_function(coin_demo2_wait, t);
    g_demo_running = 0;
    return;
}

void coin_demo2_wait(TASK *t)
{
    if (g_demo_running) {
        fixed_font_color(-1);
        draw_cell(D_00366230, g_fixed_font, 268.0f, 416.0f, 0, 1, 15.5f, 512.0f, -1, 0);
    }
    if (g_title_frames > 3600) {
        object_set_function(coin_demo2_end, t);
        join_forbid_quiet();
    }
    g_title_frames++;
}

void coin_demo2_end(TASK *t)
{
    if (demo_state() == 0) {
        demo_end();
    }
    if (demo_state() != 5) {
        return;
    }
    task_rewind(t);
}

void rating_demo_start(TASK *t)
{
    pads_clear();
    tasks_clear();
    sounds_cut_all();
    join_forbidden_by_mode();
    njSetBackColor(0, 0, 0);
    scene_number_set(256);
    task_after_current_set(rating_start_as2);
    message_windows_clear();
    demo_start(t, 0);
    demo_state_clear();
    object_set_function(task_title, t);
    g_demo_over = 0;
    g_demo_frames = 0;
    common_sounds_load(0);
}

void logo_end(TASK *t)
{
    njSetBackColor(0, 0, 0);
    if (demo_state() == 0) {
        demo_end();
    }
    if (demo_state() != 5) {
        return;
    }
    task_rewind(t);
}

void middle_start(TASK *t)
{
    pads_clear();
    tasks_clear();
    sounds_cut_all();
    join_forbidden_by_mode();
    njSetBackColor(0, 0, 0);
    scene_number_set(775);
    task_after_current_set(scene_after_stage);
    message_windows_clear();
    demo_start(t, 3);
    demo_state_clear();
    object_set_function(middle_wait, t);
    g_demo_over = 0;
    g_demo_frames = 0;
}

void demo_run_to_white(TASK *t);

void middle_wait(TASK *t)
{
    int skip = 0;

    if (g_demo_frames > 200) {
        skip = any_button_held();
    }
    if (g_demo_over || skip) {
        g_demo_cut = skip;
        object_set_function(demo_run_to_white, t);
        join_forbid();
    }
    if (g_demo_running) {
        g_demo_frames++;
    }
}

void middle_boss_start(TASK *t)
{
    pads_clear();
    tasks_clear();
    sounds_cut_all();
    join_forbidden_by_mode();
    njSetBackColor(0, 0, 0);
    scene_number_set(775);
    task_after_current_set(scene_after_stage);
    message_windows_clear();
    demo_start(t, 4);
    demo_state_clear();
    object_set_function(middle_boss_wait, t);
    g_demo_over = 0;
    g_demo_frames = 0;
}

void demo_run_to_black(TASK *t);

void middle_boss_wait(TASK *t)
{
    int skip = 0;

    if (g_demo_frames > 200) {
        skip = any_button_held();
    }
    if (g_demo_over || skip) {
        g_demo_cut = skip;
        object_set_function(demo_run_to_black, t);
        join_forbid();
    }
    if (g_demo_running) {
        g_demo_frames++;
    }
}

void bonus_start(TASK *t)
{
    pads_clear();
    tasks_clear();
    sounds_cut_all();
    join_forbid();
    njSetBackColor(0, 0, 0);
    scene_number_set(775);
    message_windows_clear();
    demo_start(t, 12);
    demo_state_clear();
    object_set_function(bonus_wait, t);
    g_demo_over = 0;
    g_demo_frames = 0;
}

void bonus_wait(TASK *t)
{
    int skip = 0;

    if (g_demo_frames > 200) {
        skip = any_button_held();
    }
    if (g_demo_over || skip) {
        object_set_function(bonus_end, t);
        join_forbid();
    }
    if (g_demo_running) {
        g_demo_frames++;
    }
}

void bonus_end(TASK *t)
{
    if (demo_state() == 0) {
        demo_end();
    }
    if (demo_state() != 5) {
        return;
    }
    tasks_clear();
    object_set_function(scene_after_stage, t);
}

void warning_wait(TASK *t)
{
    int skip = 0;

    if (g_demo_over || skip) {
        g_demo_cut = skip;
        object_set_function(warning_end, t);
        join_forbid_quiet();
    }
    if (g_demo_running) {
        g_demo_frames++;
    }
}

void warning_end(TASK *t)
{
    if (demo_state() == 0) {
        demo_end();
    }
    if (demo_state() != 5) {
        return;
    }
    task_rewind(t);
    njSetBackColor(0, 0, 0);
    return;
}

void rating_start(TASK *t)
{
    pads_clear();
    tasks_clear();
    sounds_cut_all();
    join_forbidden_by_mode();
    njSetBackColor(0, 0, 0);
    scene_number_set(8);
    if (g_scene_number_before == 0) {
        task_after_current_set(scene_next);
    } else {
        task_after_current_set(leader_select_debug);
    }
    message_windows_clear();
    demo_start(t, 14);
    demo_state_clear();
    if (g_board_area == 1) {
        object_set_function(warning_wait_as2, t);
    } else {
        object_set_function(warning_end_as2, t);
    }
    g_demo_over = 0;
    g_demo_frames = 0;
}

void name_entry_start(TASK *t)
{
    int unk0[2];

    scene_number_set(780);
    players_give_records();
    tasks_clear();
    sounds_cut_all();
    njSetBackColor(0, 0, 0);
    task_after_current_set(scene_after_stage);
    name_entry_clear();
    object_set_function(name_entry_wait, t);
}

void name_entry_wait(TASK *t)
{
    unsigned char i;
    unsigned char n;

    n = 0;
    for (i = 0; i < g_sides_count; i++) {
        if (g_name_entry_wanted[i] & 3) {
            n++;
        }
    }
    if (!n) {
        join_forbid_quiet();
        object_set_function(name_entry_end, t);
    }
}

void name_entry_end(TASK *t)
{
    int unk0;

    g_scene_ending = 255;
    tasks_clear();
    sounds_cut_all();
    g_records_made &= 65532;
    task_rewind(t);
    return;
}

/* who has made a record, and starts writing his name */
void name_entry_clear(void)
{
    int i;
    int k;
    int rank;

    D_009BB818 = 0;
    g_records_made &= 3;
    for (i = 0; i < g_sides_count; i++) {
        for (k = 0; k < 2; k++) {
            if (g_sides_out & (1 << i)) {
                if (g_records_made & (1 << k)) {
                    if (game_mode == 6) {
                        rank = wins_place(teams[i].wins);
                        if (rank <= 9) {
                            g_name_entry_wanted[i] |= 2;
                            D_009BB6D0[i].n.b0 = 0;
                            g_name_keys[i] = 0;
                            g_name_stick_repeat[i] = 0;
                            D_009BB6A8[i] = 0;
                            g_name_stick_idle[i] = 0;
                        }
                    } else if (k == 0) {
                        rank = score_place(teams[i].score);
                        if (rank <= 9) {
                            g_name_entry_wanted[i] |= 1;
                            D_009BB6D0[i].n.b0 = 0;
                            g_name_keys[i] = 0;
                            g_name_stick_repeat[i] = 0;
                            D_009BB6A8[i] = 0;
                            g_name_stick_idle[i] = 0;
                        }
                    } else {
                        rank = wins_place(teams[i].wins);
                        if (rank <= 9) {
                            g_name_entry_wanted[i] |= 2;
                            D_009BB6D0[i].n.b0 = 0;
                            g_name_keys[i] = 0;
                            g_name_stick_repeat[i] = 0;
                            D_009BB6A8[i] = 0;
                            g_name_stick_idle[i] = 0;
                        }
                    }
                }
            }
        }
    }
}

void name_entry_input(void)
{
    unsigned char i;

    for (i = 0; i < g_sides_count; i++) {
        if (g_name_entry_wanted[i] & 3) {
            name_entry_side(i);
        }
    }
}

int score_place(unsigned int score)
{
    RECORD *p;
    int i;
    if (game_mode == 13) {
        goto last;
    }
    switch (game_mode) {
    case 1:
    case 3:
    case 5:
    case 7:
    last:
        return 10;
    }
    for (i = 0; i <= 9; i++) {
        if (game_mode == 4) {
            p = &D_0092EDF0[i];
        } else if (game_mode == 2) {
            p = &D_0092ED50[i];
        } else {
            p = &g_score_table[i];
        }
        if (p->score <= score) {
            return i;
        }
    }
    return 10;
}

int wins_place(unsigned short wins)
{
    RECORD2 *p;
    int i;
    if (game_mode == 13) {
        goto last;
    }
    switch (game_mode) {
    case 1:
    case 3:
    case 5:
    case 7:
    last:
        return 10;
    }
    for (i = 0; i <= 9; i++) {
        if (game_mode == 6) {
            p = &D_0092EC50[i];
        } else {
            p = &g_wins_table[i];
        }
        if (p->wins <= wins) {
            return i;
        }
    }
    return 10;
}

/* a side writing his name: 1 score, 2 wins */
extern short D_00363888[4];
extern short D_00363890[4];
extern char g_name_letters[64];
extern CELL D_00363930[63];
extern CELL D_00366210[];
extern CELL D_00366138[];
extern short D_009BB810[4];             /* the time left */
extern unsigned short scene_as2;
extern unsigned char g_options_display;
void sound_play(int id, int n);
/* a side writing his name: 1 score, 2 wins */
void name_entry_side(unsigned char side)
{
    NAMING *w;
    ENTRY *n;
    unsigned short keys;
    char name[4];
    char bad;
    unsigned char k;
    unsigned char i;
    short y;

    w = &D_009BB6D0[side];
    n = &w->n;
    if (w->l4 & 2) {
        n->b0 = 32;
        w->l4 &= ~2;
    }
    name_entry_sticks();
    switch (n->b0) {
    case 0:
        name_entry_insert(side);
        n->b0 = 16;
    case 16:
        n->w34 = side * 320 + 114;
        n->w36 = -4;
        n->name[0] = 0;
        n->name[1] = 60;
        n->name[2] = 60;
        n->name[3] = 60;
        n->w26 = 0;
        n->w28 = 0;
        n->w30 = 30;
        w->l4 = 0;
        D_009BB810[side] = 1200;
        n->b0 = 17;
        break;
    case 17:
        keys = g_name_keys[side];
        if (keys & 2) {
            sound_play(0x125, 0);
            n->w28++;
            if (n->w28 > 62) {
                if (n->w26 <= 2) {
                    n->w28 = 0;
                } else {
                    n->w28 = 61;
                }
            }
        }
        if (keys & 1) {
            sound_play(0x125, 0);
            n->w28--;
            k = 61;
            if (n->w26 <= 2) {
                k = 0;
            }
            if (n->w28 < k) {
                n->w28 = 62;
            }
        }
        if (keys & 7936) {
            switch (n->w28) {
            case 61:
                sound_play(0x13E, 0);
                n->name[n->w26] = 60;
                n->w26--;
                if (n->w26 < 0) {
                    n->w26 = 0;
                }
                break;
            case 62:
                sound_play(0x126, 0);
                n->w28 = 60;
                n->b0 = 32;
                break;
            default:
                sound_play(0x126, 0);
                n->w26++;
                if (n->w26 >= 3) {
                    n->w28 = 62;
                }
                break;
            }
        }
        break;
    case 32:
        for (i = n->w26; i < 4; i++) {
            n->name[i] = 60;
        }
        for (i = 0; i < 4; i++) {
            if (n->name[i] == 61 || n->name[i] == 62) {
                n->name[i] = 60;
            }
        }
        name[0] = g_name_letters[n->name[0]];
        name[1] = g_name_letters[n->name[1]];
        name[2] = g_name_letters[n->name[2]];
        name[3] = 0;
        bad = name_not_allowed(name);
        switch (bad) {
        case 0:
        case 1:
            n->name[0] = 10;
            n->name[1] = 14;
            n->name[2] = 5;
            break;
        case 2:
            break;
        }
        n->b0 = 33;
    case 33:
        if (g_name_entry_wanted[side] & 1) {
            if (game_mode == 4) {
                D_0092EDF0[D_009BB828[side]].name[0] = g_name_letters[n->name[0]];
                D_0092EDF0[D_009BB828[side]].name[1] = g_name_letters[n->name[1]];
                D_0092EDF0[D_009BB828[side]].name[2] = g_name_letters[n->name[2]];
                D_0092EDF0[D_009BB828[side]].name[3] = 0;
            } else if (game_mode == 2) {
                D_0092ED50[D_009BB828[side]].name[0] = g_name_letters[n->name[0]];
                D_0092ED50[D_009BB828[side]].name[1] = g_name_letters[n->name[1]];
                D_0092ED50[D_009BB828[side]].name[2] = g_name_letters[n->name[2]];
                D_0092ED50[D_009BB828[side]].name[3] = 0;
            } else {
                g_score_table[D_009BB828[side]].name[0] = g_name_letters[n->name[0]];
                g_score_table[D_009BB828[side]].name[1] = g_name_letters[n->name[1]];
                g_score_table[D_009BB828[side]].name[2] = g_name_letters[n->name[2]];
                g_score_table[D_009BB828[side]].name[3] = 0;
            }
        }
        if (g_name_entry_wanted[side] & 2) {
            if (game_mode == 6) {
                D_0092EC50[g_wins_places[side]].name[0] = g_name_letters[n->name[0]];
                D_0092EC50[g_wins_places[side]].name[1] = g_name_letters[n->name[1]];
                D_0092EC50[g_wins_places[side]].name[2] = g_name_letters[n->name[2]];
                D_0092EC50[g_wins_places[side]].name[3] = 0;
            } else {
                g_wins_table[g_wins_places[side]].name[0] = g_name_letters[n->name[0]];
                g_wins_table[g_wins_places[side]].name[1] = g_name_letters[n->name[1]];
                g_wins_table[g_wins_places[side]].name[2] = g_name_letters[n->name[2]];
                g_wins_table[g_wins_places[side]].name[3] = 0;
            }
        }
        w->l4 |= 8;
        w->l4 |= 4;
        n->w32 = 180;
        n->b0 = 48;
        break;
    case 48:
        n->w32--;
        if (n->w32 < 0) {
            g_name_entry_wanted[side] &= 254;
            g_name_entry_wanted[side] |= 4;
            g_name_entry_wanted[side] &= 253;
            g_name_entry_wanted[side] |= 8;
            n->b0 = 32;
            return;
        }
    }
    if (!(w->l4 & 8)) {
        n->name[n->w26] = n->w28;
    }
    y = D_00363890[side];
    y += (short)(g_options_display ? 8 : 20);
    if (scene_as2 == 780) {
        y += 16;
    }
    draw_cell(D_00366210, g_fixed_font, (float)D_00363888[side], (float)y, 0, 1, 17.0f, 512.0f, -1, 0);
    draw_cell(D_00366138, g_fixed_font, (float)(D_00363888[side] + 80), (float)y, 0, 1, 17.0f, 512.0f, -1, 0);
    for (k = 0; k < 4; k++) {
        if (k == n->w26) {
            if (w->l4 & 1) {
                y = D_00363890[side] + 6;
                y += (short)(g_options_display ? 8 : 20);
                if (scene_as2 == 780) {
                    y += 16;
                }
                draw_cell(&D_00363930[n->name[k]], g_fixed_font, (float)(D_00363888[side] + 96 + (k * 16)), (float)y, 0, 1, 17.0f, 512.0f, -1, 0);
            }
            continue;
        }
        y = D_00363890[side] + 6;
        y += (short)(g_options_display ? 8 : 20);
        if (scene_as2 == 780) {
            y += 16;
        }
        draw_cell(&D_00363930[n->name[k]], g_fixed_font, (float)(D_00363888[side] + 96 + (k * 16)), (float)y, 0, 1, 17.0f, 512.0f, -1, 0);
    }
    if (!(w->l4 & 4)) {
        D_009BB810[side]--;
        if (D_009BB810[side] < 0) {
            w->l4 |= 2;
            w->l4 |= 4;
        }
        if (g_frame_count % 5 == 0) {
            w->l4 ^= 1;
        }
    } else {
        w->l4 |= 1;
    }
}

/* make room in the tables and put the side in them, still without a name */
extern RECORD D_0092EDF0[];
extern RECORD D_0092ED50[];
extern RECORD2 D_0092EC50[];
void name_entry_insert(unsigned char side)
{
    RECORD2 *q;
    RECORD2 b;
    int i;
    RECORD *p;
    RECORD a;
    int at;
    int at2;

    for (i = 0; i < 3; i++) {
        a.chr[i] = teams[side].m[i].b1;
        b.chr[i] = teams[side].m[i].b1;
    }
    a.name[0] = 32;
    a.name[1] = 32;
    a.name[2] = 32;
    a.name[3] = 32;
    b.name[0] = 32;
    b.name[1] = 32;
    b.name[2] = 32;
    b.name[3] = 32;
    a.score = teams[side].score;
    b.wins = teams[side].wins;
    at = D_009BB828[side];
    at2 = g_wins_places[side];
    if (g_name_entry_wanted[side] & 1) {
        if (game_mode == 4) {
            p = D_0092EDF0;
        } else if (game_mode == 2) {
            p = D_0092ED50;
        } else {
            p = g_score_table;
        }
        for (i = 9; i > -1; i--) {
            if (i < 9 && i >= 0) {
                (p + 1)[i].chr[0] = p[i].chr[0];
                (p + 1)[i].chr[1] = p[i].chr[1];
                (p + 1)[i].chr[2] = p[i].chr[2];
                (p + 1)[i].name[0] = p[i].name[0];
                (p + 1)[i].name[1] = p[i].name[1];
                (p + 1)[i].name[2] = p[i].name[2];
                (p + 1)[i].name[3] = 0;
                (p + 1)[i].score = p[i].score;
            }
            if (i == at) {
                break;
            }
        }
        p[at].chr[0] = a.chr[0];
        p[at].chr[1] = a.chr[1];
        p[at].chr[2] = a.chr[2];
        p[at].name[0] = a.name[0];
        p[at].name[1] = a.name[1];
        p[at].name[2] = a.name[2];
        p[at].name[3] = a.name[3];
        p[at].score = a.score;
    }
    if (g_name_entry_wanted[side] & 2) {
        if (game_mode == 6) {
            q = D_0092EC50;
        } else {
            q = g_wins_table;
        }
        for (i = 9; i > -1; i--) {
            if (i < 9 && i >= 0) {
                (q + 1)[i].chr[0] = q[i].chr[0];
                (q + 1)[i].chr[1] = q[i].chr[1];
                (q + 1)[i].chr[2] = q[i].chr[2];
                (q + 1)[i].name[0] = q[i].name[0];
                (q + 1)[i].name[1] = q[i].name[1];
                (q + 1)[i].name[2] = q[i].name[2];
                (q + 1)[i].name[3] = 0;
                (q + 1)[i].wins = q[i].wins;
            }
            if (i == at2) {
                break;
            }
        }
        q[at2].chr[0] = b.chr[0];
        q[at2].chr[1] = b.chr[1];
        q[at2].chr[2] = b.chr[2];
        q[at2].name[0] = b.name[0];
        q[at2].name[1] = b.name[1];
        q[at2].name[2] = b.name[2];
        q[at2].name[3] = 0;
        q[at2].wins = b.wins;
    }
}

/* whether a name is one of those that are not allowed */
char name_not_allowed(char *name)
{
    char bad;
    int r;
    unsigned char i;

    bad = 2;
    for (i = 0; i < 20; i++) {
        r = strcmp(D_003638A0[i], name);
        if (r == 0) {
            bad = 0;
            break;
        }
    }
    return bad;
    return;
}

/* the sticks and buttons, the stick repeating */
extern unsigned short D_00363B28[];
void name_entry_sticks(void)
{
    unsigned short hit;
    unsigned short on;
    unsigned short k;
    unsigned short t;
    unsigned char i;

    for (i = 0; i < g_sides_count; i++) {
        on = pad_read(i, 1);
        hit = pad_read(i, 2);
        g_name_keys[i] = 0;
        if (g_name_stick_idle[i] > 0) {
            g_name_stick_idle[i]--;
        }
        if (g_name_stick_idle[i] <= 0) {
            t = hit & 15;
            if (t) {
                g_name_keys[i] = t;
                ((unsigned char *)D_009BB6A8)[i] = 0;
                g_name_stick_repeat[i] = D_00363B28[(((unsigned char *)D_009BB6A8)[i] & 0x30) >> 4];
            }
        }
        k = on;
        if ((unsigned short)(on & 15) & 15) {
            ((unsigned char *)D_009BB6A8)[i]++;
            if (((unsigned char *)D_009BB6A8)[i] > 0x3F) {
                ((unsigned char *)D_009BB6A8)[i] = 0x3F;
            }
        } else {
            ((unsigned char *)D_009BB6A8)[i] = 0;
        }
        if (--g_name_stick_repeat[i] <= 0) {
            g_name_stick_repeat[i] = D_00363B28[(((unsigned char *)D_009BB6A8)[i] & 0x30) >> 4];
            g_name_keys[i] |= k & 15;
            if ((unsigned short)(on & 15) & 15) {
                g_name_stick_idle[i] = 1;
            }
        }
        g_name_keys[i] |= hit & 0xF00;
        g_name_keys[i] |= on & 0x3000;
    }
}
