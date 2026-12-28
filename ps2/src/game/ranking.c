/* ranking.c - "RankingDirector": the ranking screen, its pictures ra_*.lz and its movie
 * Ranking_Movie.Mdp
 * From kofxi-atomiswave's src/game/ranking.c, the same game on another board. */
#include "game/kofxi.h"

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

extern unsigned short g_scene_number_before;
extern unsigned char g_scene_ending;
extern void *g_loaded_files[32];

/* the file's variables, in the order they have in RAM (8C369DE4-8C369E10) */
char D_004155D8;                        /* the kinds of ranking to show: the first */
char D_004155D0;                        /* and the second */
NJS_TEXNAME D_004155F8[2];
void *D_004155E0[2];                    /* the two pictures */
unsigned char g_ranking_over;                        /* the screen is done */
unsigned char g_ranking_step;               /* the director's step */

/* this file's data: the texture list and the files' names */
/* the list begins 8 bytes before what the code fills */
NJS_TEXLIST D_0035C428 = { (NJS_TEXNAME *)((char *)D_004155F8 - 8), 2 };
char *D_0035C430[2] = { "RANKING\\RA_000.LZ", "RANKING\\RA_001.LZ" };
char *D_0035C438[1] = { "RANKING\\RANKING.MDP" };

TASK *task_start(void (*func)(TASK *t), const char *name, int prio, int size, TASK *parent);
void object_set_function(void (*func)(TASK *t), TASK *t);
void task_rewind(TASK *t);
void tasks_clear(void);
void task_after_current_set(void (*func)(TASK *t));
void scene_set_name(const char *name);
void scene_number_set(int n);
void join_forbidden_by_mode(void);
void join_forbid(void);
void players_give_records(void);
void sounds_cut_all(void);
void scene_next(TASK *t);
void file_slots_clear(void);
void rating_start(TASK *t);
void screen_reset(void);
void mode_reset(void);
void *file_read(char *name);
void *unpack_lz(void *p);
void free_and_clear(void **pp);
void file_list_clear(void);
void file_list_free(void);
short file_list_load(char **p, int n);
int textures_are_loaded(void);
void texture_queue_add(NJS_TEXLIST *tl);
void movies_clear(void);
void movie_add_with_tables(void *a, int b, NJS_TEXLIST *tl, int c, int d);
void movies_free(void);
void clips_reset(void);
void clip_sprites_depth(int first, int last, float z0, float dz);
void clips_stop_all(void);
void clip_play(int n, int a, int b);
int clip_is_over(int n, int a);
void logos_back_after_screen(void);
void njSetTextureName(NJS_TEXNAME *name, void *addr, unsigned int index, unsigned int attr);
void njReleaseTexture(NJS_TEXLIST *tl);

void ranking_wait(TASK *t);
void gauge_demo_end_as2(TASK *t);
void ranking_director(TASK *t);
void ranking_play(TASK *t);
void ranking_free(void);

/* starts it in the game, and what comes after it */
void ranking_start(TASK *t)
{
    scene_number_set(259);
    players_give_records();
    join_forbidden_by_mode();
    screen_reset();
    tasks_clear();
    sounds_cut_all();
    g_ranking_step = 0;
    g_ranking_over = 0;
    task_start(ranking_director, "RankingDirector", 9, 4, 0);
    scene_set_name("DEBUG RANKING");
    njSetBackColor(0, 0, 0);
    if (g_scene_number_before == 5) {
        task_after_current_set(rating_start);
    } else {
        task_after_current_set(scene_next);
    }
    object_set_function(ranking_wait, t);
}

/* waits for the screen to be done */
void ranking_wait(TASK *t)
{
    if (g_ranking_over) {
        join_forbid();
        object_set_function(gauge_demo_end_as2, t);
    }
}

/* the director: loads the pictures and the movie, then plays it */
void ranking_director(TASK *t)
{
    char u24[64];
    int k = 5;
    int i;
    int u4[3];
    void *p;

    switch (g_ranking_step) {
    case 0:
        clip_sprites_depth(1, 100, 0.0f, 0.5f);
        g_ranking_step++;
    case 1:
        for (i = 0; i < 2; i++) {
            p = file_read(D_0035C430[i]);
            D_004155E0[i] = unpack_lz(p);
            free_and_clear(&p);
        }
    case 2:
        for (i = 0; i < 2; i++) {
            D_004155F8[i].filename = D_004155E0[i];
        }
        g_ranking_step++;
        break;
    case 3:
        texture_queue_add(&D_0035C428);
        g_ranking_step++;
        break;
    case 4:
        if (textures_are_loaded()) {
            g_ranking_step++;
            file_slots_clear();
            file_list_clear();
            movies_clear();
        }
        break;
    case 5:
        if (file_list_load(D_0035C438, 1)) {
            for (i = 0; i < sizeof D_0035C438 / sizeof D_0035C438[0]; i++) {
                movie_add_with_tables(g_loaded_files[i], 0, &D_0035C428, 0, 0);
            }
            file_list_clear();
            g_ranking_step = 0;
            object_set_function(ranking_play, t);
        }
        break;
    }
}

/* after loading: the movie's parts for the two rankings, one after the other */
void ranking_play(TASK *t)
{
    int first[11] = { 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23 };
    int second[11] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };

    switch (g_ranking_step) {
    case 0:
        join_forbidden_by_mode();
        njSetBackColor(0xFFFFFF, 0xFFFFFF, 0xFFFFFF);
        clips_reset();
        clip_play(24, 1, 0);
        g_ranking_step = 1;
        break;
    case 1:
        if (clip_is_over(24, 0)) {
            clips_stop_all();
            g_ranking_step = 2;
        } else {
            break;
        }
    case 2:
        clip_play(first[D_004155D8], 1, 0);
        g_ranking_step = 3;
        break;
    case 3:
        if (clip_is_over(first[D_004155D8], 0)) {
            clips_stop_all();
            g_ranking_step = 4;
        } else {
            break;
        }
    case 4:
        clip_play(25, 1, 0);
        g_ranking_step = 5;
        break;
    case 5:
        if (clip_is_over(25, 0)) {
            clips_stop_all();
            njSetBackColor(0, 0, 0);
            g_ranking_step = 16;
        } else {
            break;
        }
    case 16:
        njSetBackColor(0xFFFFFF, 0xFFFFFF, 0xFFFFFF);
        clips_reset();
        clip_play(11, 1, 0);
        g_ranking_step = 17;
        break;
    case 17:
        if (clip_is_over(11, 0)) {
            clips_stop_all();
            g_ranking_step = 18;
        } else {
            break;
        }
    case 18:
        clip_play(second[D_004155D0], 1, 0);
        g_ranking_step = 19;
        break;
    case 19:
        if (clip_is_over(second[D_004155D0], 0)) {
            clips_stop_all();
            g_ranking_step = 20;
        } else {
            break;
        }
    case 20:
        clip_play(12, 1, 0);
        g_ranking_step = 21;
        break;
    case 21:
        if (clip_is_over(12, 0)) {
            njSetBackColor(0, 0, 0);
            clips_stop_all();
            g_ranking_step = 32;
        } else {
            break;
        }
    case 32:
        g_ranking_over = 1;
        break;
    }
    return;
}

/* frees the pictures and the movie */
void ranking_free(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        free_and_clear(&D_004155E0[i]);
    }
    njReleaseTexture(&D_0035C428);
    movies_free();
    file_list_free();
}

/* sets which rankings to show */
void ranking_which(int a, int b)
{
    D_004155D8 = a;
    D_004155D0 = b;
}
