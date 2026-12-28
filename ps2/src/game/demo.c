/* demo.c - "herDemoDirector": the task that loads and plays the challenger ("Rannyu") movie
 * with its texture. @base 8C0661BC */
#include "game/kofxi.h"

/* a task of the game's scheduler: its work area at 16 */
typedef struct {
    int unk[4];
    void *work;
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

extern unsigned char g_scene_ending;
extern int g_loaded_files[];

TASK *task_start(void (*func)(TASK *t), const char *name, int a, int b, int c);
void tasks_clear(void);
void object_set_function(void (*func)(TASK *t), TASK *t);
void task_rewind(TASK *t);
void movies_clear(void);
void movie_add(int a, int b, NJS_TEXLIST *tl, void *c, void *d, int e, int f);
void movies_free(void);
void clips_reset(void);
void clips_stop_all(void);
TASK *clip_play(int i, int mode, int slot);
int clip_is_over(int a, int b);
int textures_are_loaded(void);
void texture_queue_add(NJS_TEXLIST *tl);
void join_forbid(void);
void scene_number_set(int n);
void players_give_records(void);
void sounds_cut_all(void);
void file_slots_clear(void);
int file_read(char *name);
void free_and_clear(void *p);
void file_list_clear(void);
short file_list_load(char **p, int n);
void file_list_free(void);
void scene_after_stage(void);
void screen_reset(void);
void mode_reset(void);
void *unpack_lz(int h);
void task_after_current_set(void (*func)(void));
void njSetTextureName(NJS_TEXNAME *texname, void *addr, unsigned int globalIndex, unsigned int attr);
void njReleaseTexture(NJS_TEXLIST *texlist);

void demo_movie_wait(TASK *t);
void demo_movie_end(TASK *t);
void demo_movie_load(TASK *t);
void demo_movie_play(TASK *t);
void demo_movie_free(void);

/* the file's variables, in the order they have in RAM (8C18EF14-8C18EF28) */
NJS_TEXNAME D_009BCF38[1];
void *D_009BCF30[1];
char g_demo_movie_step;                        /* the load task's step */
char D_009BCF20;                        /* set when the movie is over */

extern void *D_009BCF40[];

/* the same, also starting scene_after_stage */
void demo_movie_start_after_round(TASK *t)
{
    scene_number_set(778);
    players_give_records();
    screen_reset();
    tasks_clear();
    sounds_cut_all();
    njSetBackColor(0, 0, 0);
    task_after_current_set(scene_after_stage);
    D_009BCF20 = 0;
    g_demo_movie_step = 0;
    task_start(demo_movie_load, "herDemoDirector", 9, 4, 0)->work;
    object_set_function(demo_movie_wait, t);
}

/* wait for the movie to end */
void demo_movie_wait(TASK *t)
{
    if (D_009BCF20) {
        join_forbid();
        object_set_function(demo_movie_end, t);
    }
}

void demo_movie_end(TASK *t)
{
    g_scene_ending = 255;
    mode_reset();
    demo_movie_free();
    task_rewind(t);
}

/* the movie's picture (its size) and its clips */
short D_00364E38[][2] = { { 512, 512 } };
CLIPDEF D_00364E40[] = {
    { 0, 0, 0, 0, 0, 264, 64 }, { 0, 0, 0, 0, 64, 32, 56 }, { 0, 0, 0, 0, 120, 368, 64 },
    { 0, 0, 0, 0, 184, 200, 200 }, { 0, 0, 0, 376, 0, 8, 24 }, { 0, 0, 0, 376, 32, 8, 16 },
    { 0, 0, 0, 0, 200, 344, 40 }, { 0, 0, 0, 0, 240, 256, 40 }, { 0, 0, 0, 72, 160, 40, 16 },
    { 0, 0, 0, 112, 160, 40, 16 }, { 0, 0, 0, 152, 160, 40, 16 },
    { 0, 0, 0, 192, 160, 40, 16 }, { 0, 0, 0, 232, 160, 40, 16 },
    { 0, 0, 0, 272, 160, 40, 16 }, { 0, 0, 0, 312, 160, 40, 16 },
    { 0, 0, 0, 352, 160, 40, 16 }, { 0, 0, 0, 392, 160, 40, 16 },
    { 0, 0, 0, 432, 160, 48, 16 }, { 0, 0, 0, 72, 176, 64, 16 }, { 0, 0, 0, 40, 160, 8, 24 },
    { 0, 0, 0, 56, 160, 8, 16 }, { 0, 0, 0, 144, 176, 168, 8 }, { 0, 0, 1, 0, 48, 16, 16 },
    { 0, 0, 1, 16, 48, 16, 16 }, { 0, 0, 1, 32, 48, 16, 16 }, { 0, 0, 1, 48, 48, 16, 16 },
    { 0, 0, 1, 64, 48, 16, 16 }, { 0, 0, 1, 80, 48, 16, 16 }, { 0, 0, 1, 96, 48, 16, 16 },
    { 0, 0, 1, 112, 48, 16, 16 }, { 0, 0, 1, 0, 48, 16, 16 }, { 0, 0, 1, 16, 48, 16, 16 },
    { 0, 0, 1, 32, 48, 16, 16 }, { 0, 0, 1, 48, 48, 16, 16 }, { 0, 0, 1, 64, 48, 16, 16 },
    { 0, 0, 1, 80, 48, 16, 16 }, { 0, 0, 1, 96, 48, 16, 16 }, { 0, 0, 1, 112, 48, 16, 16 },
    { 0, 0, 1, 0, 48, 16, 16 }, { 0, 0, 1, 16, 48, 16, 16 }, { 0, 0, 1, 32, 48, 16, 16 },
    { 0, 0, 1, 48, 48, 16, 16 }, { 0, 0, 1, 64, 48, 16, 16 }, { 0, 0, 1, 80, 48, 16, 16 },
    { 0, 0, 1, 96, 48, 16, 16 }, { 0, 0, 1, 112, 48, 16, 16 }, { 0, 0, 1, 0, 48, 16, 16 },
    { 0, 0, 1, 16, 48, 16, 16 }, { 0, 0, 1, 32, 48, 16, 16 }, { 0, 0, 1, 48, 48, 16, 16 },
    { 0, 0, 1, 64, 48, 16, 16 }, { 0, 0, 1, 80, 48, 16, 16 }, { 0, 0, 1, 96, 48, 16, 16 },
    { 0, 0, 1, 112, 48, 16, 16 }, { 0, 0, 1, 0, 48, 16, 16 }, { 0, 0, 1, 16, 48, 16, 16 },
    { 0, 0, 1, 32, 48, 16, 16 }, { 0, 0, 1, 48, 48, 16, 16 }, { 0, 0, 1, 64, 48, 16, 16 },
    { 0, 0, 1, 80, 48, 16, 16 }, { 0, 0, 1, 96, 48, 16, 16 }, { 0, 0, 1, 112, 48, 16, 16 },
    { 0, 0, 1, 0, 48, 16, 16 }, { 0, 0, 1, 16, 48, 16, 16 }, { 0, 0, 1, 32, 48, 16, 16 },
    { 0, 0, 1, 48, 48, 16, 16 }, { 0, 0, 1, 64, 48, 16, 16 }, { 0, 0, 1, 80, 48, 16, 16 },
    { 0, 0, 1, 96, 48, 16, 16 }, { 0, 0, 1, 112, 48, 16, 16 }, { 0, 0, 1, 0, 48, 16, 16 },
    { 0, 0, 1, 16, 48, 16, 16 }, { 0, 0, 1, 32, 48, 16, 16 }, { 0, 0, 1, 48, 48, 16, 16 },
    { 0, 0, 1, 64, 48, 16, 16 }, { 0, 0, 1, 80, 48, 16, 16 }, { 0, 0, 1, 96, 48, 16, 16 },
    { 0, 0, 1, 112, 48, 16, 16 }, { 0, 0, 1, 0, 48, 16, 16 }, { 0, 0, 1, 16, 48, 16, 16 },
    { 0, 0, 1, 32, 48, 16, 16 }, { 0, 0, 1, 48, 48, 16, 16 }, { 0, 0, 1, 64, 48, 16, 16 },
    { 0, 0, 1, 80, 48, 16, 16 }, { 0, 0, 1, 96, 48, 16, 16 }, { 0, 0, 1, 112, 48, 16, 16 },
    { 0, 0, 1, 0, 48, 16, 16 }, { 0, 0, 1, 16, 48, 16, 16 }, { 0, 0, 1, 32, 48, 16, 16 },
    { 0, 0, 1, 48, 48, 16, 16 }, { 0, 0, 1, 64, 48, 16, 16 }, { 0, 0, 1, 80, 48, 16, 16 },
    { 0, 0, 1, 96, 48, 16, 16 }, { 0, 0, 1, 112, 48, 16, 16 }, { 0, 0, 1, 0, 48, 16, 16 },
    { 0, 0, 1, 16, 48, 16, 16 }, { 0, 0, 1, 32, 48, 16, 16 }, { 0, 0, 1, 48, 48, 16, 16 },
    { 0, 0, 1, 64, 48, 16, 16 }, { 0, 0, 1, 80, 48, 16, 16 }, { 0, 0, 1, 96, 48, 16, 16 },
    { 0, 0, 1, 112, 48, 16, 16 }, { 0, 0, 0, 0, 0, 40, 40 }, { 0, 0, 0, 40, 0, 40, 40 },
    { 0, 0, 0, 80, 0, 40, 40 }, { 0, 0, 0, 0, 0, 40, 40 }, { 0, 0, 0, 40, 0, 40, 40 },
    { 0, 0, 0, 80, 0, 40, 40 }, { 0, 0, 0, 0, 0, 40, 40 }, { 0, 0, 0, 40, 0, 40, 40 },
    { 0, 0, 0, 80, 0, 40, 40 }, { 0, 0, 0, 0, 0, 40, 40 }, { 0, 0, 0, 40, 0, 40, 40 },
    { 0, 0, 0, 80, 0, 40, 40 }, { 0, 0, 0, 0, 0, 40, 40 }, { 0, 0, 0, 40, 0, 40, 40 },
    { 0, 0, 0, 80, 0, 40, 40 }, { 0, 0, 0, 0, 0, 40, 40 }, { 0, 0, 0, 40, 0, 40, 40 },
    { 0, 0, 0, 80, 0, 40, 40 }, { 0, 0, 0, 0, 0, 40, 40 }, { 0, 0, 0, 40, 0, 40, 40 },
    { 0, 0, 0, 80, 0, 40, 40 }, { 0, 0, 0, 0, 0, 40, 40 }, { 0, 0, 0, 40, 0, 40, 40 },
    { 0, 0, 0, 80, 0, 40, 40 }, { 0, 0, 0, 0, 0, 40, 40 }, { 0, 0, 0, 40, 0, 40, 40 },
    { 0, 0, 0, 80, 0, 40, 40 }, { 0, 0, 0, 0, 0, 40, 40 }, { 0, 0, 0, 40, 0, 40, 40 },
    { 0, 0, 0, 80, 0, 40, 40 }, { 0, 0, 1, 16, 64, 16, 16 }, { 0, 0, 1, 32, 64, 16, 16 },
    { 0, 0, 1, 48, 64, 16, 16 }, { 0, 0, 1, 16, 64, 16, 16 }, { 0, 0, 1, 32, 64, 16, 16 },
    { 0, 0, 1, 48, 64, 16, 16 }, { 0, 0, 1, 16, 64, 16, 16 }, { 0, 0, 1, 32, 64, 16, 16 },
    { 0, 0, 1, 48, 64, 16, 16 }, { 0, 0, 1, 16, 64, 16, 16 }, { 0, 0, 1, 32, 64, 16, 16 },
    { 0, 0, 1, 48, 64, 16, 16 }, { 0, 0, 1, 16, 64, 16, 16 }, { 0, 0, 1, 32, 64, 16, 16 },
    { 0, 0, 1, 48, 64, 16, 16 }, { 0, 0, 1, 16, 64, 16, 16 }, { 0, 0, 1, 32, 64, 16, 16 },
    { 0, 0, 1, 48, 64, 16, 16 }, { 0, 0, 1, 16, 64, 16, 16 }, { 0, 0, 1, 32, 64, 16, 16 },
    { 0, 0, 1, 48, 64, 16, 16 }, { 0, 0, 1, 16, 64, 16, 16 }, { 0, 0, 1, 32, 64, 16, 16 },
    { 0, 0, 1, 48, 64, 16, 16 }, { 0, 0, 1, 16, 64, 16, 16 }, { 0, 0, 1, 32, 64, 16, 16 },
    { 0, 0, 1, 48, 64, 16, 16 }, { 0, 0, 1, 16, 64, 16, 16 }, { 0, 0, 1, 32, 64, 16, 16 },
    { 0, 0, 1, 48, 64, 16, 16 }, { 0, 0, 0, 0, 0, 40, 40 }, { 0, 0, 0, 40, 0, 40, 40 },
    { 0, 0, 0, 80, 0, 40, 40 }, { 0, 0, 0, 0, 0, 40, 40 }, { 0, 0, 0, 40, 0, 40, 40 },
    { 0, 0, 0, 80, 0, 40, 40 }, { 0, 0, 0, 0, 0, 40, 40 }, { 0, 0, 0, 40, 0, 40, 40 },
    { 0, 0, 0, 80, 0, 40, 40 }, { 0, 0, 0, 0, 0, 40, 40 }, { 0, 0, 0, 40, 0, 40, 40 },
    { 0, 0, 0, 80, 0, 40, 40 }, { 0, 0, 0, 0, 0, 40, 40 }, { 0, 0, 0, 40, 0, 40, 40 },
    { 0, 0, 0, 80, 0, 40, 40 }, { 0, 0, 0, 0, 0, 40, 40 }, { 0, 0, 0, 40, 0, 40, 40 },
    { 0, 0, 0, 80, 0, 40, 40 }, { 0, 0, 0, 0, 0, 40, 40 }, { 0, 0, 0, 40, 0, 40, 40 },
    { 0, 0, 0, 80, 0, 40, 40 }, { 0, 0, 0, 0, 0, 40, 40 }, { 0, 0, 0, 40, 0, 40, 40 },
    { 0, 0, 0, 80, 0, 40, 40 }, { 0, 0, 0, 0, 0, 40, 40 }, { 0, 0, 0, 40, 0, 40, 40 },
    { 0, 0, 0, 80, 0, 40, 40 }, { 0, 0, 0, 0, 0, 40, 40 }, { 0, 0, 0, 40, 0, 40, 40 },
    { 0, 0, 0, 80, 0, 40, 40 }, { 0, 0, 1, 16, 64, 16, 16 }, { 0, 0, 1, 32, 64, 16, 16 },
    { 0, 0, 1, 48, 64, 16, 16 }, { 0, 0, 1, 16, 64, 16, 16 }, { 0, 0, 1, 32, 64, 16, 16 },
    { 0, 0, 1, 48, 64, 16, 16 }, { 0, 0, 1, 16, 64, 16, 16 }, { 0, 0, 1, 32, 64, 16, 16 },
    { 0, 0, 1, 48, 64, 16, 16 }, { 0, 0, 1, 16, 64, 16, 16 }, { 0, 0, 1, 32, 64, 16, 16 },
    { 0, 0, 1, 48, 64, 16, 16 }, { 0, 0, 1, 16, 64, 16, 16 }, { 0, 0, 1, 32, 64, 16, 16 },
    { 0, 0, 1, 48, 64, 16, 16 }, { 0, 0, 1, 16, 64, 16, 16 }, { 0, 0, 1, 32, 64, 16, 16 },
    { 0, 0, 1, 48, 64, 16, 16 }, { 0, 0, 1, 16, 64, 16, 16 }, { 0, 0, 1, 32, 64, 16, 16 },
    { 0, 0, 1, 48, 64, 16, 16 }, { 0, 0, 1, 16, 64, 16, 16 }, { 0, 0, 1, 32, 64, 16, 16 },
    { 0, 0, 1, 48, 64, 16, 16 }, { 0, 0, 1, 16, 64, 16, 16 }, { 0, 0, 1, 32, 64, 16, 16 },
    { 0, 0, 1, 48, 64, 16, 16 }, { 0, 0, 1, 16, 64, 16, 16 }, { 0, 0, 1, 32, 64, 16, 16 },
    { 0, 0, 1, 48, 64, 16, 16 }, { 0, 0, 1, 0, 48, 16, 16 }, { 0, 0, 1, 16, 48, 16, 16 },
    { 0, 0, 1, 0, 48, 16, 16 }, { 0, 0, 1, 16, 48, 16, 16 }, { 0, 0, 1, 0, 48, 16, 16 },
    { 0, 0, 1, 16, 48, 16, 16 }, { 0, 0, 1, 0, 48, 16, 16 }, { 0, 0, 1, 16, 48, 16, 16 },
    { 0, 0, 1, 0, 48, 16, 16 }, { 0, 0, 1, 16, 48, 16, 16 }, { 0, 0, 1, 0, 48, 16, 16 },
    { 0, 0, 1, 16, 48, 16, 16 }, { 0, 0, 1, 0, 48, 16, 16 }, { 0, 0, 1, 16, 48, 16, 16 },
    { 0, 0, 1, 0, 48, 16, 16 }, { 0, 0, 1, 16, 48, 16, 16 }, { 0, 0, 1, 0, 48, 16, 16 },
    { 0, 0, 1, 16, 48, 16, 16 }, { 0, 0, 1, 0, 48, 16, 16 }, { 0, 0, 1, 16, 48, 16, 16 },
    { 0, 0, 1, 16, 64, 48, 16 }, { 0, 0, 1, 0, 48, 160, 16 }, { 0, 0, 1, 0, 48, 32, 16 }
};

char *D_00365BA8[] = { "RAND\\RAN_000.LZ" };
NJS_TEXLIST D_00365BB0 = { D_009BCF38, 1 };

/* "herDemoDirector": load the texture, then the movie, then hand over to demo_movie_play */
void demo_movie_load(TASK *t)
{
    unsigned short i;
    int h;
    char *p[1] = { "RAND\\RANNYU.MDP" };

    switch (g_demo_movie_step) {
    case 0:
        for (i = 0; i < 1; i++) {
            D_009BCF30[i] = 0;
        }
        movies_clear();
        g_demo_movie_step = 16;
    case 16:
        h = file_read(D_00365BA8[0]);
        D_009BCF30[0] = unpack_lz(h);
        free_and_clear(&h);
        g_demo_movie_step = 32;
        break;
    case 32:
        for (i = 0; i < 1; i++) {
            D_009BCF40[i] = D_009BCF30[i];
        }
        g_demo_movie_step = 33;
    case 33:
        texture_queue_add(&D_00365BB0);
        file_slots_clear();
        g_demo_movie_step = 34;
        file_list_clear();
        break;
    case 34:
        if (textures_are_loaded()) {
            g_demo_movie_step = 48;
        }
        break;
    case 48:
        if (file_list_load(p, 1)) {
            movie_add(g_loaded_files[0], 0, &D_00365BB0, D_00364E38, D_00364E40, 0, 0);
            g_demo_movie_step = 0;
            file_list_clear();
            object_set_function(demo_movie_play, t);
        }
        break;
    }
}

/* play the movie on a white background until it ends */
void demo_movie_play(TASK *t)
{
    int unused4;
    int unused0;

    switch (g_demo_movie_step) {
    case 0:
        njSetBackColor(0xFFFFFF, 0xFFFFFF, 0xFFFFFF);
        clips_reset();
        clip_play(0, 1, 0);
        g_demo_movie_step = 1;
        break;
    case 1:
        if (clip_is_over(0, 0)) {
            njSetBackColor(0, 0, 0);
            clips_stop_all();
            g_demo_movie_step = 48;
        } else {
            break;
        }
    case 48:
        D_009BCF20 = 1;
        break;
    }
}

/* free what the demo loaded */
void demo_movie_free(void)
{
    tasks_clear();
    njReleaseTexture(&D_00365BB0);
    movies_free();
    file_list_free();
    free_and_clear(D_009BCF30);
}
