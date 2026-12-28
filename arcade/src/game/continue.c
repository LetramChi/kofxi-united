/* continue.c - "cntDemoDirector": the continue screen and its movies, and the choice of the
 * winning pose from the victory table
 * @base 8C0D3524 */
#include "kofxi.h"

typedef struct {
    long unk[4];
    void *work;                 /* 16 */
} TASK;

/* Ninja's NJS_TEXNAME and NJS_TEXLIST */
typedef struct {
    void *filename;
    unsigned long attr;
    unsigned long texaddr;
} NJS_TEXNAME;

typedef struct {
    NJS_TEXNAME *textures;
    unsigned long nbTexture;
} NJS_TEXLIST;

/* the board's credit setting, as far as this file reads it */
typedef struct {
    unsigned char b0;
    unsigned char b1;           /* 1: each player has its own credits */
    char unk2[16];
} SX_SETTING;

/* a player's credits (3 bytes) */
typedef struct {
    char b0;
    char b1;
    char b2;                    /* 2: a credit is in */
} SX_CREDITINFO;

/* a line of the victory table vstable.bin (4 bytes), ended by b0 = 255 */
typedef struct {
    unsigned char b0;           /* 0: the character */
    unsigned char b1;           /* 1: the one beaten, 255 for any */
    short w2;                   /* 2: the pose */
} VSLINE;

extern VSLINE *g_8C12F54C;
extern void *g_loaded_files[32];
extern unsigned char g_scene_ending;
extern unsigned char g_sides_out;
extern unsigned char g_credits_new_now;
extern unsigned char g_sides_count;
extern unsigned char g_sides_playing;
extern unsigned char g_language;
extern char g_8C27CAA2;
extern unsigned char g_join_forbidden;
extern unsigned char g_name_entry_wanted[];
extern unsigned char g_player_states[];
extern unsigned char g_credit_error;
extern unsigned short g_scene_number;
extern unsigned char g_setting_switches;

/* this file's data: the movies' settings, the pictures' files and texture lists */
unsigned long g_8C130458[2] = {
    0x02000200, 0x00400040
};
unsigned long g_8C130460[49] = {
    0x00000000, 0x00000001, 0x00400000, 0x00000040, 0x00000000, 0x00B00148,
    0x00180008, 0x00000000, 0x01580000, 0x000800B0, 0x00000010, 0x00000000,
    0x00E00000, 0x002800F0, 0x00000000, 0x00000000, 0x00500000, 0x00000070,
    0x00000000, 0x00000050, 0x00700050, 0x00000000, 0x00A00000, 0x00500000,
    0x00000070, 0x00000000, 0x000000F0, 0x00700050, 0x00000000, 0x01400000,
    0x00500000, 0x00000070, 0x00000000, 0x00000190, 0x00700050, 0x00000000,
    0x00000000, 0x00500070, 0x00000070, 0x00000000, 0x00700050, 0x00700050,
    0x00000000, 0x00A00000, 0x00500070, 0x00000070, 0x00000000, 0x007000F0,
    0x00700050
};
char *g_8C130524[2] = { "co_000.lz", "co_001.lz" };

/* the file's variables, in the order they have in RAM (8C3695F8-8C369644) */
long g_continue_count;
NJS_TEXNAME g_8C3695FC[2];
void *g_continue_files[2];                    /* the two pictures */
char g_continue_over;
long g_continue_count_frames;
long g_continue_step;
NJS_TEXNAME g_8C369628[1];
void *g_8C369634[2];
char g_service_over;
long g_service_step;

NJS_TEXLIST g_8C13052C = { g_8C3695FC, 2 };
unsigned long g_8C130534[1] = {
    0x02000200
};
unsigned long g_8C130538[95] = {
    0x00000000, 0x00000000, 0x00E00000, 0x00000028, 0x00000000, 0x000000E8,
    0x002800A8, 0x00000000, 0x01980000, 0x00480000, 0x00000010, 0x00000000,
    0x000001E8, 0x00180008, 0x00000000, 0x01F80000, 0x00080000, 0x00000010,
    0x00000000, 0x00300000, 0x003800F8, 0x00000000, 0x00000000, 0x00F80070,
    0x00000038, 0x00000000, 0x00300100, 0x003800F8, 0x00000000, 0x01000000,
    0x00F80070, 0x00000038, 0x00000000, 0x00B00000, 0x003800F8, 0x00000000,
    0x00000000, 0x00F800F0, 0x00000038, 0x00000000, 0x00B00100, 0x003800F8,
    0x00000000, 0x01000000, 0x00F800F0, 0x00000038, 0x00000000, 0x01500000,
    0x003800F8, 0x00000000, 0x00000000, 0x00F80190, 0x00000038, 0x00000000,
    0x01500100, 0x003800F8, 0x00000000, 0x01000000, 0x00F80190, 0x00000038,
    0x00000000, 0x01300000, 0x00180010, 0x00000000, 0x00100000, 0x00100130,
    0x00000018, 0x00000000, 0x01300020, 0x00180010, 0x00000000, 0x00300000,
    0x00100130, 0x00000018, 0x00000000, 0x01300040, 0x00180010, 0x00000000,
    0x00500000, 0x00100130, 0x00000018, 0x00000000, 0x01300060, 0x00180010,
    0x00000000, 0x00700000, 0x00100130, 0x00000018, 0x00000000, 0x01300080,
    0x00180010, 0x00000000, 0x00900000, 0x00100130, 0x00000018
};
char *g_8C1306B4[1] = { "cs_000.lz" };
char *g_8C1306B8[1] = { "ContinueService_Movie.Mdp" };
NJS_TEXLIST g_8C1306BC = { g_8C369628, 1 };

TASK *task_start(void (*func)(TASK *t), const char *name, long prio, long size, TASK *parent);
void task_end(TASK *t);
void task_set(void (*func)(TASK *t), TASK *t);
void tasks_clear(void);
void scene_number_set(long n);
void players_give_records(void);
void join_forbid(void);
void sounds_cut_all(void);
void screen_reset(void);
unsigned short pad_read(long pad, long kind);
int rand(void);
void join_allow_side(unsigned char n);
void clips_reset(void);
void movies_free(void);
void clips_stop_all(void);
void clip_play(long n, long a, long b);
long clip_is_over(long n, long a);
void music_fade_out(void);
void sound_play(long n, long a);
void sxCreditGetSetting(SX_SETTING *s);
void sxCreditGet(void *c);
void sxCreditGetInfo(unsigned char port, SX_CREDITINFO *info);
long sxCreditIsReady(unsigned char port);
unsigned short pad_read_board(long pad, long kind);
void njReleaseTexture(NJS_TEXLIST *tl);
void *file_read(char *name);
void *unpack_lz(void *p);
void free_and_clear(void **pp);
void file_list_clear(void);
short file_list_load(char **p, long n);
long textures_are_loaded(void);
void texture_queue_add(NJS_TEXLIST *tl);
void movies_clear(void);
void movie_add(void *a, long b, NJS_TEXLIST *tl, void *c, void *d, long e, long f);
void njSetTextureName(NJS_TEXNAME *name, void *addr, unsigned long index, unsigned long attr);
void task_rewind(TASK *t);
void scene_set_next(void (*func)(TASK *t));
void file_slots_clear(void);
void mode_reset(void);
void camera_edges(void);
void scene_after_stage(TASK *t);

void continue_wait(TASK *t);
void continue_end(TASK *t);
void continue_service_wait(TASK *t);
void continue_service_end(TASK *t);
void continue_director(TASK *t);
void continue_play(TASK *t);
void continue_free(void);
void continue_service_director(TASK *t);
void continue_service_play(TASK *t);
void continue_service_free(void);

/* the winning pose of character ch over character vs: the one the table gives, the one the
 * buttons held pick (A to D, with E four further), or one of the four at random */
short victory_quote_pick(long pad, unsigned char ch, unsigned char vs, char fixed)
{
    short base;
    short u32;
    long u28;
    unsigned short key;
    short u24;
    long sel;
    short u18;
    short res;
    short found;
    short u12;
    long u8;
    VSLINE *p;
    VSLINE *q;

    base = 0;
    sel = -1;
    res = -1;
    found = 0;
    p = g_8C12F54C;
    PORT_ONLY(port_speakers(&ch, &vs);)
    if (fixed) {
        res = 506;
    } else {
        while (p->b0 != 255) {
            if (p->b0 == ch) {
                found = 1;
                q = p;
                break;
            }
            p++;
        }
        if (found) {
            while (p->b0 == ch) {
                if (p->b1 == vs) {
                    res = p->w2;
                    break;
                }
                if (p->b1 == 255) {
                    base = p->w2;
                }
                p++;
            }
        }
        key = pad_read(pad, 1);
        if (key & 0xF00) {
            if (key & 0x100) {
                sel = 0;
            } else if (key & 0x200) {
                sel = 1;
            } else if (key & 0x400) {
                sel = 2;
            } else if (key & 0x800) {
                sel = 3;
            }
            if (key & 0x1000) {
                sel += 4;
            }
            res = base + (short)sel;
        }
        if (res == -1) {
            res = base + rand() * 0.000244140625f;
        }
    }
    return res;
}

/* starts the continue screen */
void continue_start(TASK *t)
{
    players_give_records();
    screen_reset();
    tasks_clear();
    sounds_cut_all();
    njSetBackColor(0, 0, 0);
    scene_number_set(772);
    join_forbid();
    g_continue_step = 0;
    g_continue_over = 0;
    task_start(continue_director, "cntDemoDirector", 9, 0, 0);
    task_set(continue_wait, t);
}

/* the same, going on to scene_after_stage */
void continue_start_after_stage(TASK *t)
{
    njSetBackColor(0, 0, 0);
    players_give_records();
    screen_reset();
    tasks_clear();
    sounds_cut_all();
    file_slots_clear();
    scene_number_set(772);
    scene_set_next(scene_after_stage);
    join_forbid();
    g_continue_over = 0;
    g_continue_step = 0;
    task_start(continue_director, "cntDemoDirector", 9, 0, 0);
    task_set(continue_wait, t);
}

/* waits for the continue screen to be done */
void continue_wait(TASK *t)
{
    if (g_continue_over) {
        join_forbid();
        task_set(continue_end, t);
    }
}

void continue_end(TASK *t)
{
    g_scene_ending = 255;
    mode_reset();
    continue_free();
    task_rewind(t);
}

/* starts the continue movie */
void continue_service_start(TASK *t)
{
    TASK *tk;
    long *w;

    players_give_records();
    screen_reset();
    tasks_clear();
    sounds_cut_all();
    njSetBackColor(0, 0, 0);
    scene_number_set(773);
    g_service_over = 0;
    tk = task_start(continue_service_director, "cntDemoDirector", 9, 4, 0);
    w = tk->work;
    g_service_step = 0;
    *w = -1;
    task_set(continue_service_wait, t);
    return;
}

/* the same, when the game asks for it and the side is not out of credits */
void continue_service_start_after_stage(TASK *t)
{
    unsigned char c;
    TASK *tk;
    long *w;

    screen_reset();
    players_give_records();
    tasks_clear();
    sounds_cut_all();
    njSetBackColor(0, 0, 0);
    scene_number_set(773);
    scene_set_next(scene_after_stage);
    g_service_over = 0;
    c = g_sides_out;
    c &= 3;
    join_forbid();
    if (g_setting_switches & 8) {
        if (c != 3) {
            tk = task_start(continue_service_director, "cntDemoDirector", 9, 4, 0);
            w = tk->work;
            g_service_step = 0;
            *w = -1;
            task_set(continue_service_wait, t);
            return;
        }
    }
    task_set(continue_service_end, t);
    return;
}

/* waits for the movie to be done */
void continue_service_wait(TASK *t)
{
    if (g_service_over) {
        join_forbid();
        task_set(continue_service_end, t);
    }
    camera_edges();
}

void continue_service_end(TASK *t)
{
    g_scene_ending = 255;
    mode_reset();
    continue_service_free();
    task_rewind(t);
}

/* the director: loads the pictures and the movie, then plays it */
void continue_director(TASK *t)
{
    long i;
    void *p;
    char *names[1] = { "Continue_Movie.Mdp" };

    switch (g_continue_step) {
    case 0:
        for (i = 0; i < 2; i++) {
            g_continue_files[i] = 0;
        }
        movies_clear();
        g_continue_count = 20;
        g_continue_count_frames = 0;
        g_continue_step = 16;
    case 16:
        p = file_read(g_8C130524[0]);
        g_continue_files[0] = unpack_lz(p);
        free_and_clear(&p);
        g_continue_step = 17;
        break;
    case 17:
        p = file_read(g_8C130524[1]);
        g_continue_files[1] = unpack_lz(p);
        free_and_clear(&p);
        g_continue_step = 32;
        break;
    case 32:
        for (i = 0; i < 2; i++) {
            njSetTextureName(&g_8C3695FC[i], g_continue_files[i], i + 16, 0x40800000);
        }
        g_continue_step = 33;
    case 33:
        texture_queue_add(&g_8C13052C);
        file_slots_clear();
        g_continue_step = 34;
        for (i = 0; i < 3; i++) {
            g_loaded_files[i] = 0;
        }
        break;
    case 34:
        if (textures_are_loaded()) {
            g_continue_step = 48;
        }
        break;
    case 48:
        if (file_list_load(names, 1)) {
            movie_add(g_loaded_files[0], 0, &g_8C13052C, g_8C130458, g_8C130460, 0, 0);
            g_continue_step = 0;
            file_list_clear();
            task_set(continue_play, t);
        }
        break;
    }
}

/* after the movie: the countdown, the voice and the buttons that buy a continue */
void continue_play(TASK *t)
{
    long u8;
    unsigned short key;
    unsigned char i;
    long side;

    for (i = 0; i < g_sides_count; i++) {
        if ((1 << i) & g_sides_out) {
            side = i;
        }
    }
    switch (g_continue_step) {
    case 0:
        join_forbid();
        join_allow_side(side);
        njSetBackColor(0xFFFFFF, 0xFFFFFF, 0xFFFFFF);
        clips_reset();
        clip_play(0, 1, 0);
        g_continue_step = 1;
        break;
    case 1:
        if (clip_is_over(0, 0)) {
            clips_stop_all();
            g_continue_step = 16;
        } else {
            break;
        }
    case 16:
        key = pad_read(side, 2);
        if ((1 << side) & g_credits_new_now) {
            g_continue_count_frames = 0;
            g_continue_count = 20;
        }
        if ((key & 0x1F00) && g_continue_count <= 17) {
            g_continue_count_frames = 0;
            g_continue_count--;
        }
        if (g_continue_count_frames >= 60) {
            g_continue_count_frames = 0;
            g_continue_count--;
        }
        if (g_continue_count < 0) {
            clips_stop_all();
            g_continue_step = 32;
            g_continue_count = 0;
        } else {
            if (!g_continue_count_frames) {
                clips_stop_all();
                clips_reset();
                clip_play(1, 1, 0);
            }
            g_continue_count_frames++;
            break;
        }
    case 32:
        music_fade_out();
        clips_reset();
        clip_play(2, 1, 0);
        g_continue_step = 33;
        break;
    case 33:
        if (clip_is_over(2, 0)) {
            g_continue_step = 48;
        }
        break;
    case 48:
        g_continue_over = 1;
        break;
    }
}

/* frees the pictures and the movie */
void continue_free(void)
{
    tasks_clear();
    njReleaseTexture(&g_8C13052C);
    movies_free();
    free_and_clear(&g_continue_files[0]);
    free_and_clear(&g_continue_files[1]);
}

/* the director of the continue-service movie */
void continue_service_director(TASK *t)
{
    long i;
    void *p;
    long *w;

    w = t->work;
    switch (g_service_step) {
    case 0:
        for (i = 0; i < 2; i++) {
            g_8C369634[i] = 0;
        }
        movies_clear();
        g_service_step = 16;
    case 16:
        p = file_read(g_8C1306B4[0]);
        g_8C369634[0] = unpack_lz(p);
        free_and_clear(&p);
        g_service_step = 32;
    case 32:
        for (i = 0; i < 1; i++) {
            njSetTextureName(&g_8C369628[i], g_8C369634[i], i + 16, 0x40800000);
        }
        g_service_step = 33;
    case 33:
        texture_queue_add(&g_8C1306BC);
        file_slots_clear();
        g_service_step = 34;
        for (i = 0; i < 2; i++) {
            g_loaded_files[i] = 0;
            free_and_clear(&g_8C369634[i]);
        }
        break;
    case 34:
        if (textures_are_loaded()) {
            g_service_step = 48;
            file_slots_clear();
            file_list_clear();
            movies_clear();
        }
        break;
    case 48:
        if (file_list_load(g_8C1306B8, 1)) {
            for (i = 0; i < sizeof g_8C1306B8 / sizeof g_8C1306B8[0]; i++) {
                movie_add(g_loaded_files[i], 0, &g_8C1306BC, g_8C130534, g_8C130538, 0, 0);
            }
            file_list_clear();
            g_service_step = 0;
            task_set(continue_service_play, t);
        }
        break;
    }
}

/* after the continue-service movie: the voices, then a button picks the service */
void continue_service_play(TASK *t)
{
    long u96;
    unsigned short key = 0;
    short u92;
    long kind;
    long *w;
    long tbl[3][7] = {
        { 1, 0, 2, 3, 4, 5, 0 },
        { 7, 6, 8, 9, 10, 11, 0 },
        { 13, 12, 14, 15, 16, 17, 0 }
    };

    w = t->work;
    switch (g_language) {
    case 0:
        kind = 0;
        break;
    case 1:
        kind = 1;
        break;
    case 2:
        kind = 2;
        break;
    default:
        kind = 0;
        break;
    }
    switch (g_service_step) {
    case 0:
        njSetBackColor(0xFFFFFF, 0xFFFFFF, 0xFFFFFF);
        clips_reset();
        *w = tbl[kind][0];
        clip_play(*w, 1, 0);
        g_continue_count_frames = 60;
        g_continue_count = 9;
        g_service_step = 1;
    case 1:
        if (clip_is_over(*w, 0)) {
            clips_stop_all();
            g_service_step = 16;
        } else {
            break;
        }
    case 16:
        clips_reset();
        *w = tbl[kind][1];
        clip_play(*w, 1, 0);
        g_service_step = 17;
    case 17:
        if (g_sides_playing & 1) {
            key = pad_read(0, 2);
        } else if (g_sides_playing & 2) {
            key = pad_read(1, 2);
        } else if (g_sides_playing & 4) {
            key = pad_read(2, 2);
        } else if (g_sides_playing & 8) {
            key = pad_read(3, 2);
        }
        if (g_continue_count_frames < 0) {
            g_continue_count_frames = 60;
            g_continue_count--;
        }
        g_continue_count_frames--;
        if (g_continue_count < 0) {
            key |= 0x800;
            g_continue_count = 0;
        }
        if (key & 0x700) {
            if (key & 0x100) {
                g_8C27CAA2 = 1;
                *w = tbl[kind][2];
            } else if (key & 0x200) {
                g_8C27CAA2 = 2;
                *w = tbl[kind][3];
            } else if (key & 0x400) {
                g_8C27CAA2 = 4;
                *w = tbl[kind][4];
            }
            g_service_step = 32;
        } else if (key & 0x800) {
            g_8C27CAA2 = 0;
            *w = tbl[kind][5];
            g_service_step = 32;
        }
        break;
    case 32:
        sound_play(294, 0);
        music_fade_out();
        clip_play(*w, 1, 0);
        g_service_step = 33;
        break;
    case 33:
        if (clip_is_over(*w, 0)) {
            njSetBackColor(0, 0, 0);
            g_service_step = 48;
        }
        break;
    case 48:
        g_service_over = 1;
        break;
    }
}

/* frees the continue-service movie */
void continue_service_free(void)
{
    tasks_clear();
    njReleaseTexture(&g_8C1306BC);
    movies_free();
}

/* whether side may continue now: 0 no, 1 or 2 by the first rule, 3 or 4 by the second,
 * 5 or 6 by its start button */
char side_may_continue(unsigned char side)
{
    long r;
    unsigned short key;
    SX_SETTING set;
    unsigned char cr[48];
    SX_INPUT_SYSTEM *sys;
    SX_CREDITINFO info[2];

    sxCreditGetSetting(&set);
    sxCreditGet(cr);
    if (!set.b1) {
        sxCreditGetInfo(0, &info[side]);
    } else {
        sxCreditGetInfo(side, &info[side]);
    }
    if (!((1 << side) & g_join_forbidden)) {
        if (!(g_name_entry_wanted[side] & 3)) {
            if (g_player_states[side] == 0 || g_player_states[side] == 2) {
                sys = sxInputGetSystem();
                if (g_credit_error == 1) {
                    if (sxCreditIsReady(side) == 1) {
                        return 1;
                    } else {
                        return 2;
                    }
                } else if (g_credit_error == 2) {
                    if (sxCreditIsReady(side) == 1) {
                        return 3;
                    } else {
                        return 4;
                    }
                }
                if (sys->off & 0x2000) {
                    key = pad_read_board(side, 2);
                    if (sxCreditIsReady(side) == 1) {
                        if (key & 0x2000) {
                            r = sxCreditIsReady(side);
                            if (r == 1) {
                                return 5;
                            } else {
                                return 6;
                            }
                        }
                    } else {
                        if (g_scene_number != 512 && g_scene_number != 513) {
                            if (cr[7] != 1 && info[side].b2 && (key & 0x2000)) {
                                return 6;
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}

/* whether side, not playing, has a credit: 1 or 2, else 0 */
char side_has_credit(unsigned char side)
{
    long r;
    long u4;
    long u0;

    if (!g_player_states[side]) {
        if (sxCreditIsReady(side) == 1) {
            r = sxCreditIsReady(side);
            if (r == 1) {
                return 1;
            } else {
                return 2;
            }
        }
    }
    return 0;
}
