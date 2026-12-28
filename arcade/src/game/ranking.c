/* ranking.c - "RankingDirector": the ranking screen, its pictures ra_*.lz and its movie
 * Ranking_Movie.Mdp
 * @base 8C0D9520 */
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

extern unsigned short g_scene_number_before;
extern unsigned char g_scene_ending;
extern void *g_loaded_files[32];

/* the file's variables, in the order they have in RAM (8C369DE4-8C369E10) */
char g_8C369DE4;                        /* the kinds of ranking to show: the first */
char g_8C369DE5;                        /* and the second */
NJS_TEXNAME g_8C369DE8[2];
void *g_8C369E00[2];                    /* the two pictures */
char g_ranking_over;                        /* the screen is done */
unsigned char g_ranking_step;               /* the director's step */
unsigned char g_8C369E0A[6];            /* nothing refers to it */

/* this file's data: the texture list and the files' names */
NJS_TEXLIST g_8C131A5C = { g_8C369DE8, 2 };
char *g_8C131A64[2] = { "ra_000.lz", "ra_001.lz" };
char *g_8C131A6C[1] = { "Ranking_Movie.Mdp" };

TASK *task_start(void (*func)(TASK *t), const char *name, long prio, long size, TASK *parent);
void task_set(void (*func)(TASK *t), TASK *t);
void task_rewind(TASK *t);
void tasks_clear(void);
void scene_set_next(void (*func)(TASK *t));
void scene_set_name(const char *name);
void scene_number_set(long n);
void join_allow(void);
void join_forbid(void);
void players_give_records(void);
void sounds_cut_all(void);
void attract_start(TASK *t);
void file_slots_clear(void);
void rating_start(TASK *t);
void screen_reset(void);
void mode_reset(void);
void *file_read(char *name);
void *unpack_lz(void *p);
void free_and_clear(void **pp);
void file_list_clear(void);
void file_list_free(void);
short file_list_load(char **p, long n);
long textures_are_loaded(void);
void texture_queue_add(NJS_TEXLIST *tl);
void movies_clear(void);
void movie_add_with_tables(void *a, long b, NJS_TEXLIST *tl, long c, long d);
void movies_free(void);
void clips_reset(void);
void clip_sprites_depth(long first, long last, float z0, float dz);
void clips_stop_all(void);
void clip_play(long n, long a, long b);
long clip_is_over(long n, long a);
void game_reset_after_screen(void);
void njSetTextureName(NJS_TEXNAME *name, void *addr, unsigned long index, unsigned long attr);
void njReleaseTexture(NJS_TEXLIST *tl);

void ranking_wait(TASK *t);
void ranking_end(TASK *t);
void ranking_director(TASK *t);
void ranking_play(TASK *t);
void ranking_free(void);

/* starts the ranking screen from the debug menu */
void ranking_start_debug(TASK *t)
{
    players_give_records();
    screen_reset();
    tasks_clear();
    sounds_cut_all();
    g_ranking_step = 0;
    g_ranking_over = 0;
    task_start(ranking_director, "RankingDirector", 9, 4, 0);
    scene_set_name("DEBUG RANKING");
    njSetBackColor(0, 0, 0);
    task_set(ranking_wait, t);
}

/* starts it in the game, and what comes after it */
void ranking_start(TASK *t)
{
    scene_number_set(259);
    players_give_records();
    join_allow();
    screen_reset();
    tasks_clear();
    sounds_cut_all();
    g_ranking_step = 0;
    g_ranking_over = 0;
    task_start(ranking_director, "RankingDirector", 9, 4, 0);
    scene_set_name("DEBUG RANKING");
    njSetBackColor(0, 0, 0);
    if (g_scene_number_before == 5) {
        scene_set_next(rating_start);
    } else {
        scene_set_next(attract_start);
    }
    task_set(ranking_wait, t);
}

/* waits for the screen to be done */
void ranking_wait(TASK *t)
{
    if (g_ranking_over) {
        join_forbid();
        task_set(ranking_end, t);
    }
}

void ranking_end(TASK *t)
{
    g_scene_ending = 255;
    mode_reset();
    ranking_free();
    game_reset_after_screen();
    task_rewind(t);
    return;
}

/* the director: loads the pictures and the movie, then plays it */
void ranking_director(TASK *t)
{
    char u24[64];
    long k = 5;
    long i;
    long u4[3];
    void *p;

    switch (g_ranking_step) {
    case 0:
        clip_sprites_depth(1, 100, 0.0f, 0.5f);
        g_ranking_step++;
    case 1:
        for (i = 0; i < 2; i++) {
            p = file_read(g_8C131A64[i]);
            g_8C369E00[i] = unpack_lz(p);
            PORT_ONLY(if (i == 0) port_rank_picture(g_8C369E00[0]);)
            free_and_clear(&p);
        }
    case 2:
        for (i = 0; i < 2; i++) {
            njSetTextureName(&g_8C369DE8[i], g_8C369E00[i], i + 16, 0x40800000);
        }
        g_ranking_step++;
        break;
    case 3:
        texture_queue_add(&g_8C131A5C);
        g_ranking_step++;
        break;
    case 4:
        if (textures_are_loaded()) {
            for (i = 0; i < 2; i++) {
                free_and_clear(&g_8C369E00[i]);
            }
            g_ranking_step++;
            file_slots_clear();
            file_list_clear();
            movies_clear();
        }
        break;
    case 5:
        if (file_list_load(g_8C131A6C, 1)) {
            for (i = 0; i < sizeof g_8C131A6C / sizeof g_8C131A6C[0]; i++) {
                movie_add_with_tables(g_loaded_files[i], 0, &g_8C131A5C, 0, 0);
            }
            file_list_clear();
            g_ranking_step = 0;
            task_set(ranking_play, t);
        }
        break;
    }
}

/* after loading: the movie's parts for the two rankings, one after the other */
void ranking_play(TASK *t)
{
    long first[11] = { 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23 };
    long second[11] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };

    switch (g_ranking_step) {
    case 0:
        join_allow();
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
        clip_play(first[g_8C369DE4], 1, 0);
        g_ranking_step = 3;
        break;
    case 3:
        if (clip_is_over(first[g_8C369DE4], 0)) {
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
        clip_play(second[g_8C369DE5], 1, 0);
        g_ranking_step = 19;
        break;
    case 19:
        if (clip_is_over(second[g_8C369DE5], 0)) {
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
    long i;

    for (i = 0; i < 2; i++) {
        free_and_clear(&g_8C369E00[i]);
    }
    njReleaseTexture(&g_8C131A5C);
    movies_free();
    file_list_free();
}

/* sets which rankings to show */
void ranking_which(long a, long b)
{
    g_8C369DE4 = a;
    g_8C369DE5 = b;
}
