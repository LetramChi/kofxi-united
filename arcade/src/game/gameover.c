/* gameover.c - "GamDemoDirector": the game over screen, its picture go_000.lz and its movie
 * GameOver_Movie.Mdp
 * @base 8C0D7374 */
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

extern unsigned char g_scene_ending;
extern void *g_loaded_files[32];

/* this file's data: the movie's settings, the picture's file and texture list */
unsigned long g_8C130DEC[1] = {
    0x00800080
};
unsigned long g_8C130DF0[511] = {
    0x00000000, 0x00000000, 0x00800000, 0x00000028, 0x00000000, 0x00280000,
    0x00280078, 0x00000000, 0x00000000, 0x00700050, 0x00000010, 0x00000000,
    0x00280078, 0x00180008, 0x00000000, 0x00780000, 0x00080040, 0x00000010,
    0x00000000, 0x000001B8, 0x00280018, 0x00000000, 0x01D00000, 0x00180000,
    0x00000028, 0x00000000, 0x000001E8, 0x00280018, 0x00000000, 0x02000000,
    0x00180000, 0x00000028, 0x00000000, 0x00000218, 0x00280018, 0x00000000,
    0x02300000, 0x00180000, 0x00000028, 0x00000000, 0x00000248, 0x00280018,
    0x00000000, 0x02600000, 0x00180000, 0x00000028, 0x00000000, 0x00000278,
    0x00280018, 0x00000000, 0x02900000, 0x00180000, 0x00000028, 0x00000000,
    0x003001B8, 0x00180018, 0x00000000, 0x01D00000, 0x00180030, 0x00000018,
    0x00000000, 0x003001E8, 0x00180018, 0x00000000, 0x02000000, 0x00180030,
    0x00000018, 0x00000000, 0x00300218, 0x00180018, 0x00000000, 0x02300000,
    0x00180030, 0x00000018, 0x00000000, 0x01080000, 0x00400038, 0x00000000,
    0x00380000, 0x00380108, 0x00000040, 0x00000000, 0x01080070, 0x00400038,
    0x00000000, 0x00A80000, 0x00380108, 0x00000040, 0x00000000, 0x010800E0,
    0x00400038, 0x00000000, 0x01180000, 0x00380108, 0x00000040, 0x00000000,
    0x01080150, 0x00400038, 0x00000000, 0x01880000, 0x00380108, 0x00000040,
    0x00000000, 0x010801C0, 0x00400038, 0x00000000, 0x01F80000, 0x00380108,
    0x00000040, 0x00000000, 0x00780150, 0x004800F8, 0x00000000, 0x01680000,
    0x00D80050, 0x00000028, 0x00000000, 0x02480128, 0x009800D8, 0x00000000,
    0x02000000, 0x00900248, 0x00000090, 0x00000000, 0x02680000, 0x00800090,
    0x00000000, 0x00900000, 0x00980268, 0x00000080, 0x00000000, 0x00C00128,
    0x00300078, 0x00000000, 0x01A80000, 0x009000C0, 0x00000030, 0x00000000,
    0x00F00130, 0x00180078, 0x00000000, 0x02B00000, 0x00780000, 0x00000020,
    0x00000000, 0x00000330, 0x00200080, 0x00000000, 0x02300000, 0x00900130,
    0x00000020, 0x00000000, 0x00280248, 0x007800A0, 0x00000000, 0x02E80000,
    0x00A00028, 0x00000078, 0x00000000, 0x00280388, 0x00200078, 0x00000000,
    0x03880000, 0x00780048, 0x00000020, 0x00000000, 0x00680390, 0x00200068,
    0x00000000, 0x02480000, 0x00E800A0, 0x00000030, 0x00000000, 0x00A00380,
    0x00300048, 0x00000000, 0x03300000, 0x005000A0, 0x00000030, 0x00000000,
    0x00D00240, 0x00300090, 0x00000000, 0x02D80000, 0x009800D0, 0x00000030,
    0x00000000, 0x01000230, 0x003000F0, 0x00000000, 0x03780000, 0x007800D0,
    0x00000020, 0x00000000, 0x01000320, 0x002800A0, 0x00000000, 0x02C00000,
    0x00900130, 0x00000020, 0x00000000, 0x02480290, 0x00400118, 0x00000000,
    0x00000000, 0x02800328, 0x000000A0, 0x00000000, 0x02E80160, 0x00400158,
    0x00000000, 0x02900000, 0x00C80288, 0x00000030, 0x00000000, 0x02E80000,
    0x00200078, 0x00000000, 0x00780000, 0x007802E8, 0x00000020, 0x00000000,
    0x02B802B8, 0x00880148, 0x00000000, 0x00000000, 0x00480150, 0x00000048,
    0x00000000, 0x01500048, 0x00480048, 0x00000000, 0x00900000, 0x00480150,
    0x00000048, 0x00000000, 0x015000D8, 0x00480048, 0x00000000, 0x01200000,
    0x00480150, 0x00000048, 0x00000000, 0x01500168, 0x00480048, 0x00000000,
    0x01B00000, 0x00480150, 0x00000048, 0x00000000, 0x015001F8, 0x00480048,
    0x00000000, 0x02400000, 0x00480150, 0x00000048, 0x00000000, 0x01500288,
    0x00480048, 0x00000000, 0x02D00000, 0x00480150, 0x00000048, 0x00000000,
    0x01500318, 0x00480048, 0x00000000, 0x03600000, 0x00480150, 0x00000048,
    0x00000000, 0x015003A8, 0x00480048, 0x00000000, 0x00000000, 0x00480198,
    0x00000048, 0x00000000, 0x01980048, 0x00480048, 0x00000000, 0x00900000,
    0x00480198, 0x00000048, 0x00000000, 0x019800D8, 0x00480048, 0x00000000,
    0x01200000, 0x00480198, 0x00000048, 0x00000000, 0x01980168, 0x00480048,
    0x00000000, 0x01B00000, 0x00480198, 0x00000048, 0x00000000, 0x019801F8,
    0x00480048, 0x00000000, 0x02400000, 0x00480198, 0x00000048, 0x00000000,
    0x01980288, 0x00480048, 0x00000000, 0x02D00000, 0x00480198, 0x00000048,
    0x00000000, 0x01980318, 0x00480048, 0x00000000, 0x03600000, 0x00480198,
    0x00000048, 0x00000000, 0x019803A8, 0x00480048, 0x00000000, 0x00000000,
    0x004801E0, 0x00000048, 0x00000000, 0x01E00048, 0x00480048, 0x00000000,
    0x00900000, 0x004801E0, 0x00000048, 0x00000000, 0x01E000D8, 0x00480048,
    0x00000000, 0x01200000, 0x004801E0, 0x00000048, 0x00000000, 0x01E00168,
    0x00480048, 0x00000000, 0x01B00000, 0x004801E0, 0x00000048, 0x00000000,
    0x01E001F8, 0x00480048, 0x00000000, 0x02400000, 0x004801E0, 0x00000048,
    0x00000000, 0x01E00288, 0x00480048, 0x00000000, 0x02D00000, 0x004801E0,
    0x00000048, 0x00000000, 0x01E00318, 0x00480048, 0x00000000, 0x03600000,
    0x004801E0, 0x00000048, 0x00000000, 0x02280000, 0x00200020, 0x00000000,
    0x00200000, 0x00200228, 0x00000020, 0x00000000, 0x02280040, 0x00200020,
    0x00000000, 0x00600000, 0x00200228, 0x00000020, 0x00000000, 0x02280080,
    0x00200020, 0x00000000, 0x00A00000, 0x00200228, 0x00000020, 0x00000000,
    0x022800C0, 0x00200020, 0x00000000, 0x00E00000, 0x00200228, 0x00000020,
    0x00000000, 0x02280100, 0x00200020, 0x00000000, 0x01200000, 0x00200228,
    0x00000020, 0x00000000, 0x02280140, 0x00200020, 0x00000000, 0x01600000,
    0x00200228, 0x00000020, 0x00000000, 0x02280180, 0x00200020, 0x00000000,
    0x01A00000, 0x00200228, 0x00000020, 0x00000000, 0x022801C0, 0x00200020,
    0x00000000, 0x01E00000, 0x00200228, 0x00000020, 0x00000000, 0x02280200,
    0x00200020, 0x00000000, 0x02200000, 0x00200228, 0x00000020, 0x00000000,
    0x02280240, 0x00200020, 0x00000000, 0x02600000, 0x00200228, 0x00000020,
    0x00000000, 0x02280280, 0x00200020, 0x00000000, 0x02A00000, 0x00200228,
    0x00000020, 0x00000000, 0x022802C0, 0x00200020, 0x00000000, 0x02E00000,
    0x00200228, 0x00000020, 0x00000000, 0x02280300, 0x00200020, 0x00000000,
    0x03200000, 0x00200228, 0x00000020, 0x00000000, 0x02280340, 0x00200020,
    0x00000000, 0x03600000, 0x00200228, 0x00000020, 0x00000000, 0x02280380,
    0x00200020, 0x00000000, 0x03A00000, 0x00200228, 0x00000020, 0x00000000,
    0x022803C0, 0x00200020, 0x00000000, 0x03E00000, 0x00200228, 0x00000020,
    0x00000000, 0x02480000, 0x00200020, 0x00000000, 0x00200000, 0x00200248,
    0x00000020, 0x00000000, 0x02480040, 0x00200020, 0x00000000, 0x00600000,
    0x00200248, 0x00000020, 0x00000000, 0x02480080, 0x00200020, 0x00000000,
    0x00A00000, 0x00200248, 0x00000020, 0x00000000, 0x024800C0, 0x00200020,
    0x00000000, 0x00E00000, 0x00200248, 0x00000020, 0x00000000, 0x02480100,
    0x00200020
};
char *g_8C1315EC[1] = { "go_000.lz" };

/* the file's variables, in the order they have in RAM (8C369788-8C3697A4) */
void *g_8C369788[2];
NJS_TEXNAME g_8C369790[1];
short g_8C36979C;                       /* its frames */
char g_game_over_done;                        /* the screen is done */
long g_game_over_step;                        /* the director's step */

NJS_TEXLIST g_8C1315F0 = { g_8C369790, 1 };

TASK *task_start(void (*func)(TASK *t), const char *name, long prio, long size, TASK *parent);
void task_set(void (*func)(TASK *t), TASK *t);
void task_rewind(TASK *t);
void scene_set_next(void (*func)(TASK *t));
void scene_number_set(long n);
void players_give_records(void);
void join_forbid(void);
void screen_reset(void);
void mode_reset(void);
void scene_after_stage(TASK *t);
void *file_read(char *name);
void *unpack_lz(void *p);
void free_and_clear(void **pp);
void file_list_clear(void);
short file_list_load(char **p, long n);
long textures_are_loaded(void);
void texture_queue_add(NJS_TEXLIST *tl);
void movies_clear(void);
void movie_add(void *a, long b, NJS_TEXLIST *tl, void *c, void *d, long e, long f);
void file_slots_clear(void);
void clips_reset(void);
void movies_free(void);
void clip_play(long n, long a, long b);
long clip_is_over(long n, long a);
void njSetTextureName(NJS_TEXNAME *name, void *addr, unsigned long index, unsigned long attr);
void njReleaseTexture(NJS_TEXLIST *tl);

void game_over_wait(TASK *t);
void game_over_end(TASK *t);
void game_over_director(TASK *t);
void game_over_play(TASK *t);
void game_over_free(void);

/* starts the game over screen */
void game_over_start(TASK *t)
{
    njSetBackColor(0, 0, 0);
    screen_reset();
    players_give_records();
    task_start(game_over_director, "GamDemoDirector", 9, 0, 0);
    g_game_over_step = 0;
    g_game_over_done = 0;
    join_forbid();
    task_set(game_over_wait, t);
}

/* the same, going on to scene_after_stage */
void game_over_start_after_stage(TASK *t)
{
    njSetBackColor(0, 0, 0);
    screen_reset();
    players_give_records();
    scene_number_set(774);
    task_start(game_over_director, "GamDemoDirector", 9, 0, 0);
    g_game_over_step = 0;
    g_game_over_done = 0;
    join_forbid();
    scene_set_next(scene_after_stage);
    task_set(game_over_wait, t);
}

/* waits for the screen to be done, counting its frames */
void game_over_wait(TASK *t)
{
    if (g_game_over_done) {
        join_forbid();
        task_set(game_over_end, t);
    }
    g_8C36979C++;
}

void game_over_end(TASK *t)
{
    g_scene_ending = 255;
    mode_reset();
    game_over_free();
    task_rewind(t);
}

/* the director: loads the picture and the movie, then plays it */
void game_over_director(TASK *t)
{
    long i;
    void *p;
    char *names[1] = { "GameOver_Movie.Mdp" };

    switch (g_game_over_step) {
    case 0:
        for (i = 0; i < 2; i++) {
            g_8C369788[i] = 0;
        }
        movies_clear();
        g_game_over_step = 16;
    case 16:
        p = file_read(g_8C1315EC[0]);
        g_8C369788[0] = unpack_lz(p);
        free_and_clear(&p);
        g_game_over_step = 32;
        break;
    case 32:
        for (i = 0; i < 1; i++) {
            njSetTextureName(&g_8C369790[i], g_8C369788[i], i + 16, 0x40800000);
        }
        g_game_over_step = 33;
    case 33:
        texture_queue_add(&g_8C1315F0);
        file_slots_clear();
        file_list_clear();
        g_game_over_step = 34;
        break;
    case 34:
        if (textures_are_loaded()) {
            for (i = 0; i < 1; i++) {
                free_and_clear(&g_8C369788[0]);
            }
            g_game_over_step = 48;
        }
        break;
    case 48:
        if (file_list_load(names, 1)) {
            movie_add(g_loaded_files[0], 0, &g_8C1315F0, g_8C130DEC, g_8C130DF0, 0, 0);
            g_game_over_step = 0;
            file_list_clear();
            task_set(game_over_play, t);
        }
        break;
    }
}

/* after the movie: the voice, then done */
void game_over_play(TASK *t)
{
    long u4;
    long u0;

    switch (g_game_over_step) {
    case 0:
        njSetBackColor(0xFFFFFF, 0xFFFFFF, 0xFFFFFF);
        clips_reset();
        clip_play(0, 1, 0);
        g_game_over_step = 1;
        break;
    case 1:
        if (clip_is_over(0, 0)) {
            g_game_over_step = 48;
        }
        break;
    case 48:
        g_game_over_done = 1;
        break;
    }
}

/* frees the picture and the movie */
void game_over_free(void)
{
    njReleaseTexture(&g_8C1315F0);
    movies_free();
}
