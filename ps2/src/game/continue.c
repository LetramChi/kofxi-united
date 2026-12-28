/* continue.c - "cntDemoDirector": the continue screen and its movies, and the choice of the
 * winning pose from the victory table
 * From kofxi-atomiswave's src/game/continue.c, the same game on another board. */
#include "game/kofxi.h"

float njRandom(void);         /* 0 to 1 */

typedef struct {
    int unk[4];
    void *work;                 /* 16 */
} TASK;

/* Ninja's NJS_TEXNAME and NJS_TEXLIST */
typedef struct {
    void *filename;
    unsigned int attr;
    unsigned int texaddr;
} NJS_TEXNAME;

typedef struct {
    NJS_TEXNAME *textures;
    unsigned int nbTexture;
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

extern VSLINE *D_009B4108;
extern void *g_loaded_files[32];
extern unsigned char g_scene_ending;
extern unsigned char g_sides_out;
extern unsigned char g_credits_new_now;
extern unsigned char g_sides_count;
extern unsigned char sides_in_play;
extern unsigned char game_language;
extern char D_009BD9D8;
extern unsigned char g_join_forbidden_as2;
extern unsigned char g_name_entry_wanted[];
extern unsigned char g_player_states[];
extern unsigned char g_credit_error;
extern unsigned short scene;
extern unsigned char g_setting_switches;

/* this file's data: the movies' settings, the pictures' files and texture lists */
unsigned int D_00363340[2] = {
    0x02000200, 0x00400040
};
unsigned int D_00363350[49] = {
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
char *D_00363418[2] = { "CONT\\CO_000.LZ", "CONT\\CO_001.LZ" };

/* the file's variables, in the order they have in RAM (8C3695F8-8C369644) */
int g_continue_count;
NJS_TEXNAME D_009B4888[2];
void *g_continue_files[2];                    /* the two pictures */
char g_continue_over;
int g_continue_count_frames;
int g_continue_step;
NJS_TEXNAME D_009B4840[1];
void *D_009B4838[2];
char g_service_over;
int g_service_step;

/* the list begins 8 bytes before what the code fills */
NJS_TEXLIST D_00363420 = { (NJS_TEXNAME *)((char *)D_009B4888 - 8), 2 };
unsigned int D_00363428[1] = {
    0x02000200
};
unsigned int D_00363430[95] = {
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
char *D_003635B0[1] = { "CONT\\CS_000.LZ" };
char *D_003635B8[1] = { "CONT\\CSERV.MDP" };
NJS_TEXLIST D_003635C0 = { D_009B4840, 1 };

TASK *task_start(void (*func)(TASK *t), const char *name, int prio, int size, TASK *parent);
void task_end(TASK *t);
void object_set_function(void (*func)(TASK *t), TASK *t);
void tasks_clear(void);
void scene_number_set(int n);
void players_give_records(void);
void join_forbid(void);
void sounds_cut_all(void);
void screen_reset(void);
unsigned short pad_read(int pad, int kind);
int rand(void);
void join_allow_side(unsigned char n);
void clips_reset(void);
void movies_free(void);
void clips_stop_all(void);
void clip_play(int n, int a, int b);
int clip_is_over(int n, int a);
void music_fade_out(void);
void sound_play(int n, int a);
void sxCreditGetSetting(SX_SETTING *s);
void sxCreditGet(void *c);
void sxCreditGetInfo(unsigned char port, SX_CREDITINFO *info);
int sxCreditIsReady(unsigned char port);
unsigned short pad_read_board(int pad, int kind);
void njReleaseTexture(NJS_TEXLIST *tl);
void *file_read(char *name);
void *unpack_lz(void *p);
void free_and_clear(void **pp);
void file_list_clear(void);
short file_list_load(char **p, int n);
int textures_are_loaded(void);
void texture_queue_add(NJS_TEXLIST *tl);
void movies_clear(void);
void movie_add(void *a, int b, NJS_TEXLIST *tl, void *c, void *d, int e, int f);
void njSetTextureName(NJS_TEXNAME *name, void *addr, unsigned int index, unsigned int attr);
void task_rewind(TASK *t);
void task_after_current_set(void (*func)(TASK *t));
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

extern void *D_009B4848[1];

typedef struct {
    char unk0;
    unsigned char b1;
    char unk2[30];
} CTMEM;
typedef struct {
    char unk0[332];
    CTMEM team[3];
    char unk1AC[156];
} CTSLOT;
extern CTSLOT teams[];

extern unsigned char game_mode;
unsigned short match_quote_buttons(void);

/* the winning pose of character ch over character vs: the one the table gives, the one the
 * buttons held pick (A to D, with E four further), or one of the four at random */
short victory_quote_pick(int pad, unsigned char ch, unsigned char vs, int fixed)
{
    int base;
    short u32;
    int u28;
    unsigned short key;
    short u24;
    int sel;
    short u18;
    short res;
    short found;
    short u12;
    int u8;
    VSLINE *p;
    VSLINE *q;

    base = 0;
    sel = -1;
    res = -1;
    found = 0;
    p = D_009B4108;
    if (ch == 45) {
        if (teams[!pad].team[0].b1 == 13) {
            vs = 13;
        }
        if (teams[!pad].team[1].b1 == 13) {
            vs = 13;
        }
        if (teams[!pad].team[2].b1 == 13) {
            vs = 13;
        }
    }
    if (vs == 47) {
        vs = 30;
    }
    if (fixed != 0) {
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
        if (ch != 39) {
            key = pad_read(pad, 1);
            if (game_mode == 13) {
                key = match_quote_buttons();
            }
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
                res = (short)base + sel;
            }
            if (res == -1) {
                res = base + njRandom() * 8.0f;
            }
        }
    }
    return res;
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
    task_after_current_set(scene_after_stage);
    join_forbid();
    g_continue_over = 0;
    g_continue_step = 0;
    task_start(continue_director, "cntDemoDirector", 9, 0, 0);
    object_set_function(continue_wait, t);
}

/* waits for the continue screen to be done */
void continue_wait(TASK *t)
{
    if (g_continue_over) {
        join_forbid();
        object_set_function(continue_end, t);
    }
}

void continue_end(TASK *t)
{
    g_scene_ending = 255;
    mode_reset();
    continue_free();
    task_rewind(t);
}

/* the same, when the game asks for it and the side is not out of credits */
void continue_service_start_after_stage(TASK *t)
{
    unsigned char c;
    TASK *tk;
    int *w;

    screen_reset();
    players_give_records();
    tasks_clear();
    sounds_cut_all();
    njSetBackColor(0, 0, 0);
    scene_number_set(773);
    task_after_current_set(scene_after_stage);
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
            object_set_function(continue_service_wait, t);
            return;
        }
    }
    object_set_function(continue_service_end, t);
    return;
}

/* waits for the movie to be done */
void continue_service_wait(TASK *t)
{
    if (g_service_over) {
        join_forbid();
        object_set_function(continue_service_end, t);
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
    int i;
    void *p;
    char *names[1] = { "CONT\\CONT.MDP" };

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
        p = file_read(D_00363418[0]);
        g_continue_files[0] = unpack_lz(p);
        free_and_clear(&p);
        g_continue_step = 17;
        break;
    case 17:
        p = file_read(D_00363418[1]);
        g_continue_files[1] = unpack_lz(p);
        free_and_clear(&p);
        g_continue_step = 32;
        break;
    case 32:
        for (i = 0; i < 2; i++) {
            D_009B4888[i].filename = g_continue_files[i];
        }
        g_continue_step = 33;
    case 33:
        texture_queue_add(&D_00363420);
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
            movie_add(g_loaded_files[0], 0, &D_00363420, D_00363340, D_00363350, 0, 0);
            g_continue_step = 0;
            file_list_clear();
            object_set_function(continue_play, t);
        }
        break;
    }
}

/* after the movie: the countdown, the voice and the buttons that buy a continue */
void continue_play(TASK *t)
{
    int u8;
    unsigned short key;
    unsigned char i;
    int side;

    for (i = 0; i < g_sides_count; i++) {
        if (g_sides_out & (1 << i)) {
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
        if (g_credits_new_now & (1 << side)) {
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
    njReleaseTexture(&D_00363420);
    movies_free();
    free_and_clear(&g_continue_files[0]);
    free_and_clear(&g_continue_files[1]);
}

/* the director of the continue-service movie */
void continue_service_director(TASK *t)
{
    int i;
    void *p;
    int *w;

    w = t->work;
    switch (g_service_step) {
    case 0:
        for (i = 0; i < 2; i++) {
            D_009B4838[i] = 0;
        }
        movies_clear();
        g_service_step = 16;
    case 16:
        p = file_read(D_003635B0[0]);
        D_009B4838[0] = unpack_lz(p);
        free_and_clear(&p);
    case 32:
        for (i = 0; i < 1; i++) {
            D_009B4848[i] = D_009B4838[i];
        }
        g_service_step = 33;
    case 33:
        texture_queue_add(&D_003635C0);
        file_slots_clear();
        g_service_step = 34;
        for (i = 0; i < 2; i++) {
            g_loaded_files[i] = 0;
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
        if (file_list_load(D_003635B8, 1)) {
            for (i = 0; i < sizeof D_003635B8 / sizeof D_003635B8[0]; i++) {
                movie_add(g_loaded_files[i], 0, &D_003635C0, D_00363428, D_00363430, 0, 0);
            }
            file_list_clear();
            g_service_step = 0;
            object_set_function(continue_service_play, t);
        }
        break;
    }
}

/* after the continue-service movie: the voices, then a button picks the service */
void continue_service_play(TASK *t)
{
    int u96;
    unsigned short key = 0;
    short u92;
    int kind;
    int *w;
    int tbl[3][7] = {
        { 1, 0, 2, 3, 4, 5, 0 },
        { 7, 6, 8, 9, 10, 11, 0 },
        { 13, 12, 14, 15, 16, 17, 0 }
    };

    w = t->work;
    switch (game_language) {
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
        if (sides_in_play & 1) {
            key = pad_read(0, 2);
        } else if (sides_in_play & 2) {
            key = pad_read(1, 2);
        } else if (sides_in_play & 4) {
            key = pad_read(2, 2);
        } else if (sides_in_play & 8) {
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
                D_009BD9D8 = 1;
                *w = tbl[kind][2];
            } else if (key & 0x200) {
                D_009BD9D8 = 2;
                *w = tbl[kind][3];
            } else if (key & 0x400) {
                D_009BD9D8 = 4;
                *w = tbl[kind][4];
            }
            g_service_step = 32;
        } else if (key & 0x800) {
            D_009BD9D8 = 0;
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
    njReleaseTexture(&D_003635C0);
    movies_free();
}
