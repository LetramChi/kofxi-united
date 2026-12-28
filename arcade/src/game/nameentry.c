/* nameentry.c - the screens between games that play a demo (the opening, the endings): each one
 * starts its demo, waits for its end or for a button, and closes it. And writing the name in the
 * tables of the best
 * @base 8C0E978C */
#include "kofxi.h"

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
    unsigned short wins;        /* 20: wins in a row */
    char unk22[46];
    unsigned long score;        /* 68: the score */
    char unk72[180];
    MEMBER m[7];                /* 252 */
    char unk476[28];
} PLAYER;

/* a place in the table of scores, and in the one of wins */
typedef struct {
    short chr[3];               /* 0: the team */
    char name[4];               /* 6 */
    unsigned long score;        /* 12 */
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
    long l0;
    long l4;                    /* 4: 1 shown, 2 time over, 4 done, 8 written */
    char unk8[28];
    ENTRY n;                    /* 36 */
} NAMING;

typedef struct {
    short u;
    short v;
    short w;
    short h;
} CELL;

extern PLAYER g_teams[];
extern RECORD g_score_table[10];
extern RECORD2 g_wins_table[10];
extern unsigned char g_name_entry_wanted[4];     /* 1 writes his name for the score, 2 for the wins */
extern unsigned char g_sides_out;
extern unsigned short g_scene_number;       /* what the game is showing */
extern unsigned short g_scene_number_before;
extern unsigned char g_sides_count;        /* the sides */
extern unsigned long g_frame_count;        /* the frames */
extern unsigned short g_records_made;
extern unsigned char g_scene_ending;
extern unsigned char g_board_area;
extern char g_demo_running;                 /* the demo is running */
extern unsigned long g_demo_frames;        /* its frames */
extern char g_demo_over;                 /* it is over */
extern char g_demo_cut;                 /* it was cut */
extern CELL g_8C12EE44[];
extern CELL g_8C12EF1C[];
extern CELL g_8C12EF3C[];
extern char g_fixed_font[];               /* the font's texture */

int strcmp(const char *a, const char *b);
void leader_select_debug(TASK *t);
void tasks_clear(void);
void task_set(void (*func)(TASK *t), TASK *t);
void task_rewind(TASK *t);
void scene_set_next(void (*func)(TASK *t));
void pads_clear(void);
unsigned short pad_read(long port, long kind);
void message_windows_clear(void);
void demo_start(TASK *t, long n);
long any_button_held(void);
void scene_number_set(long n);
void join_allow(void);
void join_forbid(void);
void join_forbid_quiet(void);
void players_give_records(void);
void sounds_cut_all(void);
char music_fade_step(void);
void attract_start(TASK *t);
void fixed_font_palette(void);
void fixed_font_color(long col);
void scene_after_stage(TASK *t);
void demo_end(void);
void demo_state_clear(void);
char demo_state(void);
void draw_cell(CELL *c, void *tex, float x, float y, long a, long b, float z, float w, long col,
    long back);
void screen_fade_white(long alpha);
void screen_fade_black(long alpha);

void opening_start(TASK *t);
void opening_wait(TASK *t);
void opening_end(TASK *t);
void boss_before_start(TASK *t);
void boss_before_wait(TASK *t);
void boss_before_end(TASK *t);
void boss_after_start(TASK *t);
void boss_after_wait(TASK *t);
void boss_after_end(TASK *t);
void ending_start(TASK *t);
void ending_wait(TASK *t);
void ending_end(TASK *t);
void staff_roll_start(TASK *t);
void staff_roll_wait(TASK *t);
void staff_roll_end(TASK *t);
void coin_demo_clear(void);
void coin_demo_start(TASK *t);
void coin_demo_wait(TASK *t);
void coin_demo_end(TASK *t);
void coin_demo2_start(TASK *t);
void coin_demo2_wait(TASK *t);
void coin_demo2_end(TASK *t);
void logo_start(TASK *t);
void logo_wait(TASK *t);
void logo_end(TASK *t);
void middle_start(TASK *t);
void middle_wait(TASK *t);
void middle_end(TASK *t);
void middle_boss_start(TASK *t);
void middle_boss_wait(TASK *t);
void middle_boss_end(TASK *t);
void bonus_start(TASK *t);
void bonus_wait(TASK *t);
void bonus_end(TASK *t);
void warning_start(TASK *t);
void warning_wait(TASK *t);
void warning_end(TASK *t);
void rating_start(TASK *t);
void rating_wait(TASK *t);
void rating_end(TASK *t);
void name_entry_start(TASK *t);
void name_entry_wait(TASK *t);
void name_entry_end(TASK *t);
void name_entry_clear(void);
void name_entry_input(void);
long score_place(unsigned long score);
long wins_place(unsigned short wins);
void name_entry_side(unsigned char side);
void name_entry_insert(unsigned char side);
char name_not_allowed(char *name);
void name_entry_sticks(void);

long g_8C131E6C = 0;                    /* how far each demo has faded */
long g_8C131E70 = 0;
long g_8C131E74 = 0;
long g_8C131E78 = 0;
long g_8C131E7C = 0;
long g_8C131E80 = 0;

/* where each side writes his name */
short g_8C131E84[4] = { 13, 476, 0, 0 };
short g_8C131E8C[4] = { -4, -4, 0, 0 };

/* the names that are not allowed */
char g_8C131E94[20][4] = {
    "69 ", " 69", "6 9", "ASS", "BUM",
    "CUM", "FAC", "FAG", "GAY", "JEW",
    "JIZ", "JAP", "KKK", "SEX", "WOG",
    "XXX", "XX ", " XX", "X X", "   ",
};

/* the letters, and the letter of each character */
char g_name_letters[64] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ1234567890!?\"#$%&'()[]:;,.<>+-*/=_ {}";
unsigned char g_8C131F24[128] = {
    60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60,
    60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60,
    60, 36, 38, 39, 40, 41, 42, 43, 44, 45, 56, 54, 50, 55, 51, 57,
    35, 26, 27, 28, 29, 30, 31, 32, 33, 34, 48, 49, 52, 58, 53, 37,
    60, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14,
    15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 46, 60, 47, 60, 59,
    60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60,
    60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60,
};

/* and where they are in the font's texture */
CELL g_8C131FA4[63] = {
    { 16, 32, 16, 16 }, { 32, 32, 16, 16 }, { 48, 32, 16, 16 }, { 64, 32, 16, 16 },
    { 80, 32, 16, 16 }, { 96, 32, 16, 16 }, { 112, 32, 16, 16 }, { 128, 32, 16, 16 },
    { 144, 32, 16, 16 }, { 160, 32, 16, 16 }, { 176, 32, 16, 16 }, { 192, 32, 16, 16 },
    { 208, 32, 16, 16 }, { 224, 32, 16, 16 }, { 240, 32, 16, 16 }, { 0, 48, 16, 16 },
    { 16, 48, 16, 16 }, { 32, 48, 16, 16 }, { 48, 48, 16, 16 }, { 64, 48, 16, 16 },
    { 80, 48, 16, 16 }, { 96, 48, 16, 16 }, { 112, 48, 16, 16 }, { 128, 48, 16, 16 },
    { 144, 48, 16, 16 }, { 160, 48, 16, 16 }, { 16, 16, 16, 16 }, { 32, 16, 16, 16 },
    { 48, 16, 16, 16 }, { 64, 16, 16, 16 }, { 80, 16, 16, 16 }, { 96, 16, 16, 16 },
    { 112, 16, 16, 16 }, { 128, 16, 16, 16 }, { 144, 16, 16, 16 }, { 0, 16, 16, 16 },
    { 16, 0, 16, 16 }, { 240, 16, 16, 16 }, { 32, 0, 16, 16 }, { 48, 0, 16, 16 },
    { 64, 0, 16, 16 }, { 80, 0, 16, 16 }, { 96, 0, 16, 16 }, { 112, 0, 16, 16 },
    { 128, 0, 16, 16 }, { 144, 0, 16, 16 }, { 176, 48, 16, 16 }, { 208, 48, 16, 16 },
    { 160, 16, 16, 16 }, { 176, 16, 16, 16 }, { 192, 0, 16, 16 }, { 224, 0, 16, 16 },
    { 192, 16, 16, 16 }, { 224, 16, 16, 16 }, { 176, 0, 16, 16 }, { 208, 0, 16, 16 },
    { 160, 0, 16, 16 }, { 240, 0, 16, 16 }, { 208, 16, 16, 16 }, { 240, 48, 16, 16 },
    { 0, 32, 16, 16 }, { 16, 64, 16, 16 }, { 32, 64, 16, 16 },
};

/* the file's variables, in the order they have in RAM (8C36A320-8C36A4B0) */
unsigned short g_title_frames;              /* the frames of the title */
NAMING g_8C36A324[4];
unsigned char g_score_places[4];            /* the side's place in each table */
unsigned char g_wins_places[4];
short g_name_stick_idle[4];                    /* frames without the stick after a repeat */
short g_name_stick_repeat[4];                    /* and to the next one */
unsigned short g_name_keys[4];           /* the keys */
unsigned char g_8C36A484[1];            /* nothing refers to it */
char g_8C36A485;
short g_8C36A486[4];                    /* the time left */
unsigned char g_8C36A48E[34];           /* nothing refers to it */

void opening_start(TASK *t)
{
    pads_clear();
    tasks_clear();
    sounds_cut_all();
    join_allow();
    njSetBackColor(0, 0, 0);
    scene_number_set(256);
    scene_set_next(rating_start);
    message_windows_clear();
    demo_start(t, 0);
    demo_state_clear();
    task_set(opening_wait, t);
    g_demo_over = 0;
    g_demo_frames = 0;
}

void opening_wait(TASK *t)
{
    if (g_demo_frames > 1450) {
        fixed_font_color(-1);
        draw_cell(g_8C12EF3C, g_fixed_font, 268.0f, 416.0f, 0, 1, 15.5f, 512.0f, -1, 0);
    }
    if (g_demo_running) {
        g_demo_frames++;
    }
    if (g_demo_over) {
        task_set(opening_end, t);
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
    join_allow();
    njSetBackColor(0, 0, 0);
    scene_number_set(775);
    scene_set_next(scene_after_stage);
    message_windows_clear();
    demo_start(t, 5);
    demo_state_clear();
    task_set(boss_before_wait, t);
    g_demo_frames = 0;
}

void boss_before_wait(TASK *t)
{
    long skip = 0;

    if (g_demo_frames > 200) {
        skip = any_button_held();
    }
    if (g_demo_over || skip) {
        g_demo_cut = skip;
        task_set(boss_before_end, t);
        join_forbid();
    }
    if (g_demo_running) {
        g_demo_frames++;
    }
}

void boss_before_end(TASK *t)
{
    if (g_demo_cut != 0 && music_fade_step() == 0) {
        if (g_8C131E6C < 255) {
            g_8C131E6C += 2;
        }
        screen_fade_black(g_8C131E6C);
        return;
    }
    g_8C131E6C = 0;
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
    scene_set_next(scene_after_stage);
    message_windows_clear();
    demo_start(t, 6);
    demo_state_clear();
    task_set(boss_after_wait, t);
    g_demo_over = 0;
    g_demo_frames = 0;
}

void boss_after_wait(TASK *t)
{
    long skip = 0;

    if (g_demo_frames > 200) {
        skip = any_button_held();
    }
    if (g_demo_over || skip) {
        g_demo_cut = skip;
        task_set(boss_after_end, t);
        join_forbid();
    }
    if (g_demo_running) {
        g_demo_frames++;
    }
}

void boss_after_end(TASK *t)
{
    if (g_demo_cut != 0 && music_fade_step() == 0) {
        if (g_8C131E70 < 255) {
            g_8C131E70 += 2;
        }
        screen_fade_black(g_8C131E70);
        return;
    }
    g_8C131E70 = 0;
    g_demo_cut = 0;
    if (demo_state() == 0) {
        demo_end();
    }
    if (demo_state() != 5) {
        return;
    }
    task_rewind(t);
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
    task_set(ending_wait, t);
    g_demo_over = 0;
    g_demo_frames = 0;
}

void ending_wait(TASK *t)
{
    long skip = 0;

    if (g_demo_frames > 200) {
        skip = any_button_held();
    }
    if (g_demo_over || skip) {
        g_demo_cut = skip;
        task_set(ending_end, t);
        join_forbid();
    }
    if (g_demo_running) {
        g_demo_frames++;
    }
}

void ending_end(TASK *t)
{
    if (g_demo_cut != 0 && music_fade_step() == 0) {
        if (g_8C131E74 < 255) {
            g_8C131E74 += 2;
        }
        screen_fade_black(g_8C131E74);
        return;
    }
    g_8C131E74 = 0;
    g_demo_cut = 0;
    if (demo_state() == 0) {
        demo_end();
    }
    if (demo_state() != 5) {
        return;
    }
    tasks_clear();
    task_set(scene_after_stage, t);
}

void staff_roll_start(TASK *t)
{
    pads_clear();
    tasks_clear();
    sounds_cut_all();
    join_forbid();
    njSetBackColor(0xFFFFFF, 0xFFFFFF, 0xFFFFFF);
    scene_number_set(775);
    scene_set_next(scene_after_stage);
    message_windows_clear();
    demo_start(t, 2);
    demo_state_clear();
    task_set(staff_roll_wait, t);
    g_demo_over = 0;
    g_demo_frames = 0;
}

void staff_roll_wait(TASK *t)
{
    long skip = 0;

    if (g_demo_frames > 200) {
        skip = any_button_held();
    }
    if (g_demo_over || skip) {
        g_demo_cut = skip;
        task_set(staff_roll_end, t);
        join_forbid();
    }
    if (g_demo_running) {
        g_demo_frames++;
    }
}

void staff_roll_end(TASK *t)
{
    if (g_demo_cut != 0 && music_fade_step() == 0) {
        if (g_8C131E78 < 255) {
            g_8C131E78 += 2;
        }
        screen_fade_white(g_8C131E78);
        return;
    }
    g_8C131E78 = 0;
    g_demo_cut = 0;
    if (demo_state() == 0) {
        demo_end();
    }
    if (demo_state() != 5) {
        return;
    }
    task_rewind(t);
}

void coin_demo_clear(void)
{
    g_title_frames = 0;
}

void coin_demo_start(TASK *t)
{
    tasks_clear();
    pads_clear();
    njSetBackColor(0, 0, 0);
    scene_number_set(512);
    scene_set_next(attract_start);
    join_allow();
    message_windows_clear();
    demo_start(t, 8);
    demo_state_clear();
    task_set(coin_demo_wait, t);
    g_title_frames = 0;
    g_demo_running = 0;
    return;
}

void coin_demo_wait(TASK *t)
{
    if (g_demo_running) {
        fixed_font_color(-1);
        draw_cell(g_8C12EF3C, g_fixed_font, 268.0f, 416.0f, 0, 1, 15.5f, 512.0f, -1, 0);
    }
    if (g_title_frames > 3600 || g_demo_over == 1) {
        task_set(coin_demo_end, t);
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
    njSetBackColor(0, 0, 0);
    scene_number_set(513);
    scene_set_next(attract_start);
    join_allow();
    g_title_frames = 0;
    message_windows_clear();
    demo_start(t, 9);
    demo_state_clear();
    task_set(coin_demo2_wait, t);
    g_demo_running = 0;
    return;
}

void coin_demo2_wait(TASK *t)
{
    if (g_demo_running) {
        fixed_font_color(-1);
        draw_cell(g_8C12EF3C, g_fixed_font, 268.0f, 416.0f, 0, 1, 15.5f, 512.0f, -1, 0);
    }
    if (g_title_frames > 3600) {
        task_set(coin_demo2_end, t);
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

PORT_ONLY(int port_no_logos(void);)      /* the logos, before the opening. They are seen only in the tests, that count frames */
void logo_start(TASK *t)
{
    tasks_clear();
    pads_clear();
    scene_number_set(4);
    join_allow();
    scene_set_next(opening_start);
#ifdef KOFXI_PORT
    if (port_no_logos()) { task_rewind(t); return; }
#endif
    message_windows_clear();
    demo_start(t, 11);
    demo_state_clear();
    g_demo_over = 0;
    g_demo_frames = 0;
    njSetBackColor(0, 0, 0);
    task_set(logo_wait, t);
}

void logo_wait(TASK *t)
{
    if (g_demo_over) {
        task_set(logo_end, t);
        join_forbid_quiet();
    }
    g_demo_frames++;
    return;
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
    join_allow();
    njSetBackColor(0, 0, 0);
    scene_number_set(775);
    scene_set_next(scene_after_stage);
    message_windows_clear();
    demo_start(t, 3);
    demo_state_clear();
    task_set(middle_wait, t);
    g_demo_over = 0;
    g_demo_frames = 0;
}

void middle_wait(TASK *t)
{
    long skip = 0;

    if (g_demo_frames > 200) {
        skip = any_button_held();
    }
    if (g_demo_over || skip) {
        g_demo_cut = skip;
        task_set(middle_end, t);
        join_forbid();
    }
    if (g_demo_running) {
        g_demo_frames++;
    }
}

void middle_end(TASK *t)
{
    if (g_demo_cut != 0 && music_fade_step() == 0) {
        if (g_8C131E7C < 255) {
            g_8C131E7C += 2;
        }
        screen_fade_white(g_8C131E7C);
        return;
    }
    g_8C131E7C = 0;
    g_demo_cut = 0;
    if (demo_state() == 0) {
        demo_end();
    }
    if (demo_state() != 5) {
        return;
    }
    task_rewind(t);
}

void middle_boss_start(TASK *t)
{
    pads_clear();
    tasks_clear();
    sounds_cut_all();
    join_allow();
    njSetBackColor(0, 0, 0);
    scene_number_set(775);
    scene_set_next(scene_after_stage);
    message_windows_clear();
    demo_start(t, 4);
    demo_state_clear();
    task_set(middle_boss_wait, t);
    g_demo_over = 0;
    g_demo_frames = 0;
}

void middle_boss_wait(TASK *t)
{
    long skip = 0;

    if (g_demo_frames > 200) {
        skip = any_button_held();
    }
    if (g_demo_over || skip) {
        g_demo_cut = skip;
        task_set(middle_boss_end, t);
        join_forbid();
    }
    if (g_demo_running) {
        g_demo_frames++;
    }
}

void middle_boss_end(TASK *t)
{
    if (g_demo_cut != 0 && music_fade_step() == 0) {
        if (g_8C131E80 < 255) {
            g_8C131E80 += 2;
        }
        screen_fade_black(g_8C131E80);
        return;
    }
    g_8C131E80 = 0;
    g_demo_cut = 0;
    if (demo_state() == 0) {
        demo_end();
    }
    if (demo_state() != 5) {
        return;
    }
    task_rewind(t);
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
    task_set(bonus_wait, t);
    g_demo_over = 0;
    g_demo_frames = 0;
}

void bonus_wait(TASK *t)
{
    long skip = 0;

    if (g_demo_frames > 200) {
        skip = any_button_held();
    }
    if (g_demo_over || skip) {
        task_set(bonus_end, t);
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
    task_set(scene_after_stage, t);
}

PORT_ONLY(int replay_begins(void *task);)
void warning_start(TASK *t)
{
    PORT_ONLY(if (replay_begins(t)) return;)
#ifdef KOFXI_PORT                       /* who plays goes to the opening at once */
    if (port_no_logos()) {
        scene_number_set(7);
        fixed_font_palette();
        task_set(attract_start, t);      /* also with credits or in free play, that go to the title */
        return;
    }
#endif
    pads_clear();
    tasks_clear();
    sounds_cut_all();
    join_allow();
    njSetBackColor(0, 0, 0);
    scene_number_set(7);
    fixed_font_palette();
    scene_set_next(scene_after_stage);
    message_windows_clear();
    demo_start(t, 13);
    demo_state_clear();
    if (g_board_area == 0) {
        task_set(warning_wait, t);
    } else {
        task_set(warning_end, t);
    }
    g_demo_over = 0;
    g_demo_frames = 0;
}

void warning_wait(TASK *t)
{
    long skip = 0;

    if (g_demo_over || skip) {
        g_demo_cut = skip;
        task_set(warning_end, t);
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
    join_allow();
    njSetBackColor(0, 0, 0);
    scene_number_set(8);
    if (g_scene_number_before == 0) {
        scene_set_next(attract_start);
    } else {
        scene_set_next(leader_select_debug);
    }
    message_windows_clear();
    demo_start(t, 14);
    demo_state_clear();
    if (g_board_area == 1) {
        task_set(rating_wait, t);
    } else {
        task_set(rating_end, t);
    }
    g_demo_over = 0;
    g_demo_frames = 0;
}

void rating_wait(TASK *t)
{
    long skip = 0;

    if (g_demo_over || skip) {
        g_demo_cut = skip;
        task_set(rating_end, t);
        join_forbid_quiet();
    }
    if (g_demo_running) {
        g_demo_frames++;
    }
}

void rating_end(TASK *t)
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

void name_entry_start(TASK *t)
{
    long unk0[2];

    scene_number_set(780);
    players_give_records();
    tasks_clear();
    sounds_cut_all();
    njSetBackColor(0, 0, 0);
    scene_set_next(scene_after_stage);
    name_entry_clear();
    task_set(name_entry_wait, t);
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
        task_set(name_entry_end, t);
    }
}

void name_entry_end(TASK *t)
{
    long unk0;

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
    long i;
    long k;
    long rank;

    g_8C36A485 = 0;
    g_records_made &= 3;
    for (i = 0; i < g_sides_count; i++) {
        for (k = 0; k < 2; k++) {
            if ((1 << i) & g_sides_out) {
                if ((1 << k) & g_records_made) {
                    if (k == 0) {
                        rank = score_place(g_teams[i].score);
                        if (rank <= 9) {
                            g_name_entry_wanted[i] |= 1;
                            g_8C36A324[i].n.b0 = 0;
                            g_name_keys[i] = 0;
                            g_name_stick_repeat[i] = 0;
                            g_name_stick_idle[i] = 0;
                        }
                    } else {
                        rank = wins_place(g_teams[i].wins);
                        if (rank <= 9) {
                            g_name_entry_wanted[i] |= 2;
                            g_8C36A324[i].n.b0 = 0;
                            g_name_keys[i] = 0;
                            g_name_stick_repeat[i] = 0;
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

/* the place of a score among the ten best, 10 when it is not one */
long score_place(unsigned long score)
{
    RECORD *p;
    long i;

    for (i = 0; i <= 9; i++) {
        p = &g_score_table[i];
        if (p->score <= score) {
            return i;
        }
    }
    i = 10;
    return i;
    return;
}

/* the place of a run of wins */
long wins_place(unsigned short wins)
{
    RECORD2 *p;
    long i;

    for (i = 0; i <= 9; i++) {
        p = &g_wins_table[i];
        if (p->wins <= wins) {
            return i;
        }
    }
    i = 10;
    return i;
    return;
}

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
    long unk4[4];
    short unk2;
    short y;

    w = &g_8C36A324[side];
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
        g_8C36A486[side] = 1200;
        n->b0 = 17;
        break;
    case 17:
        keys = g_name_keys[side];
        if (keys & 2) {
            n->w28++;
            if (n->w28 > 62) {
                if (n->w26 < 3) {
                    n->w28 = 0;
                } else {
                    n->w28 = 61;
                }
            }
        }
        if (keys & 1) {
            n->w28--;
            k = 61;
            if (n->w26 < 3) {
                k = 0;
            }
            if (n->w28 < k) {
                n->w28 = 62;
            }
        }
        if (keys & 7936) {
            switch (n->w28) {
            case 61:
                n->name[n->w26] = 60;
                n->w26--;
                if (n->w26 < 0) {
                    n->w26 = 0;
                }
                break;
            case 62:
                n->w28 = 60;
                n->b0 = 32;
                break;
            default:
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
        case 1:
        case -1:
            n->name[0] = 10;
            n->name[1] = 14;
            n->name[2] = 5;
            break;
        case 0:
        default:
            break;
        }
        n->b0 = 33;
    case 33:
        if (g_name_entry_wanted[side] & 1) {
            g_score_table[g_score_places[side]].name[0] = g_name_letters[n->name[0]];
            g_score_table[g_score_places[side]].name[1] = g_name_letters[n->name[1]];
            g_score_table[g_score_places[side]].name[2] = g_name_letters[n->name[2]];
            g_score_table[g_score_places[side]].name[3] = 0;
        }
        if (g_name_entry_wanted[side] & 2) {
            g_wins_table[g_wins_places[side]].name[0] = g_name_letters[n->name[0]];
            g_wins_table[g_wins_places[side]].name[1] = g_name_letters[n->name[1]];
            g_wins_table[g_wins_places[side]].name[2] = g_name_letters[n->name[2]];
            g_wins_table[g_wins_places[side]].name[3] = 0;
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
    y = g_8C131E8C[side];
    if (g_scene_number == 780) {
        y += 16;
    }
    draw_cell(g_8C12EF1C, g_fixed_font, (float)g_8C131E84[side], (float)y, 0, 1, 17.0f, 512.0f, -1, 0);
    draw_cell(g_8C12EE44, g_fixed_font, (float)(g_8C131E84[side] + 80), (float)y, 0, 1, 17.0f, 512.0f, -1, 0);
    for (k = 0; k < 4; k++) {
        if (k == n->w26) {
            if (w->l4 & 1) {
                y = g_8C131E8C[side] + 6;
                if (g_scene_number == 780) {
                    y += 16;
                }
                draw_cell(&g_8C131FA4[n->name[k]], g_fixed_font, (float)(g_8C131E84[side] + (k << 4) + 96), (float)y, 0, 1, 17.0f, 512.0f, -1, 0);
            }
            continue;
        }
        y = g_8C131E8C[side] + 6;
        if (g_scene_number == 780) {
            y += 16;
        }
        draw_cell(&g_8C131FA4[n->name[k]], g_fixed_font, (float)(g_8C131E84[side] + (k << 4) + 96), (float)y, 0, 1, 17.0f, 512.0f, -1, 0);
    }
    if (!(w->l4 & 4)) {
        g_8C36A486[side]--;
        if (g_8C36A486[side] < 0) {
            w->l4 |= 2;
            w->l4 |= 4;
        }
        if (g_frame_count % 20 == 0) {
            w->l4 ^= 1;
        }
    } else {
        w->l4 |= 1;
    }
}

/* make room in the tables and put the side in them, still without a name */
void name_entry_insert(unsigned char side)
{
    long i;
    long at;
    long at2;
    RECORD a;
    RECORD2 b;

    for (i = 0; i < 3; i++) {
        a.chr[i] = g_teams[side].m[i].b1;
        b.chr[i] = g_teams[side].m[i].b1;
    }
    a.name[0] = 32;
    a.name[1] = 32;
    a.name[2] = 32;
    a.name[3] = 32;
    b.name[0] = 32;
    b.name[1] = 32;
    b.name[2] = 32;
    b.name[3] = 32;
    a.score = g_teams[side].score;
    b.wins = g_teams[side].wins;
    at = g_score_places[side];
    at2 = g_wins_places[side];
    if (g_name_entry_wanted[side] & 1) {
        for (i = 9; i > -1; i--) {
            if (i < 9 && i >= 0) {
                (g_score_table + 1)[i].chr[0] = g_score_table[i].chr[0];
                (g_score_table + 1)[i].chr[1] = g_score_table[i].chr[1];
                (g_score_table + 1)[i].chr[2] = g_score_table[i].chr[2];
                (g_score_table + 1)[i].name[0] = g_score_table[i].name[0];
                (g_score_table + 1)[i].name[1] = g_score_table[i].name[1];
                (g_score_table + 1)[i].name[2] = g_score_table[i].name[2];
                (g_score_table + 1)[i].name[3] = 0;
                (g_score_table + 1)[i].score = g_score_table[i].score;
            }
            if (i == at) {
                break;
            }
        }
        g_score_table[at].chr[0] = a.chr[0];
        g_score_table[at].chr[1] = a.chr[1];
        g_score_table[at].chr[2] = a.chr[2];
        g_score_table[at].name[0] = a.name[0];
        g_score_table[at].name[1] = a.name[1];
        g_score_table[at].name[2] = a.name[2];
        g_score_table[at].name[3] = a.name[3];
        g_score_table[at].score = a.score;
    }
    if (g_name_entry_wanted[side] & 2) {
        for (i = 9; i > -1; i--) {
            if (i < 9 && i >= 0) {
                (g_wins_table + 1)[i].chr[0] = g_wins_table[i].chr[0];
                (g_wins_table + 1)[i].chr[1] = g_wins_table[i].chr[1];
                (g_wins_table + 1)[i].chr[2] = g_wins_table[i].chr[2];
                (g_wins_table + 1)[i].name[0] = g_wins_table[i].name[0];
                (g_wins_table + 1)[i].name[1] = g_wins_table[i].name[1];
                (g_wins_table + 1)[i].name[2] = g_wins_table[i].name[2];
                (g_wins_table + 1)[i].name[3] = 0;
                (g_wins_table + 1)[i].wins = g_wins_table[i].wins;
            }
            if (i == at2) {
                break;
            }
        }
        g_wins_table[at2].chr[0] = b.chr[0];
        g_wins_table[at2].chr[1] = b.chr[1];
        g_wins_table[at2].chr[2] = b.chr[2];
        g_wins_table[at2].name[0] = b.name[0];
        g_wins_table[at2].name[1] = b.name[1];
        g_wins_table[at2].name[2] = b.name[2];
        g_wins_table[at2].name[3] = 0;
        g_wins_table[at2].wins = b.wins;
    }
}

/* whether a name is one of those that are not allowed */
char name_not_allowed(char *name)
{
    char bad;
    long r;
    unsigned char i;

    bad = 0;
    for (i = 0; i < 20; i++) {
        r = strcmp(g_8C131E94[i], name);
        if (r == 0) {
            bad = 1;
            break;
        }
    }
    return bad;
    return;
}

/* the sticks and buttons, the stick repeating */
void name_entry_sticks(void)
{
    unsigned char i;
    unsigned short on;
    unsigned short hit;
    unsigned short unk4;
    unsigned short but;
    unsigned short start;

    for (i = 0; i < g_sides_count; i++) {
        on = pad_read(i, 1);
        start = on;
        but = pad_read(i, 2);
        hit = but;
        on &= 15;
        hit &= 15;
        but &= 3840;
        start &= 12288;
        g_name_keys[i] = 0;
        if (g_name_stick_idle[i] > 0) {
            g_name_stick_idle[i]--;
        }
        if (g_name_stick_idle[i] <= 0) {
            if (hit) {
                g_name_keys[i] = hit;
                g_name_stick_repeat[i] = 16;
            }
        }
        g_name_stick_repeat[i]--;
        if (g_name_stick_repeat[i] <= 0) {
            g_name_stick_repeat[i] = 16;
            g_name_keys[i] |= on;
            if (on & 15) {
                g_name_stick_idle[i] = 2;
            }
        }
        g_name_keys[i] |= but;
        g_name_keys[i] |= start;
    }
}

