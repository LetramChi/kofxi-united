/* rndload.c - loading a round step by step: the next stage's picture, the fighters' and the
 * stage's files, the effects' palette
 * From kofxi-atomiswave's src/game/rndload.c, the same game on another board. */
#include "game/kofxi.h"

typedef struct TASK {
    int unk[4];
    void *work;                 /* 16 */
} TASK;

/* a member of a team (32 bytes) */
typedef struct {
    char b0;
    unsigned char chr;          /* 1: the character */
    char unk2[2];
    unsigned char b4;           /* 4: the character chosen */
    char unk5[3];
    short life;                 /* 8: its life */
    short red_life;             /* 10: the life shown */
    short stun;                 /* 12 */
    short guard;                /* 14 */
    unsigned char place;        /* 16 */
    char unk17[7];
    char b24;                   /* 24 */
    char b25;                   /* 25 */
    char unk26[6];
} MEMBER;

/* a player's slot (504 bytes) */
typedef struct {
    char unk0[1];
    char on_floor;               /* 1: the member on the floor */
    char unk2[1];
    unsigned char b3;            /* 3: the member on the floor */
    char unk4[1];
    unsigned char members;       /* 5: members in the team */
    char won;                    /* 6 */
    char hits;                   /* 7: hits in the combo */
    char b8;                     /* 8 */
    char unk9[1];
    unsigned char played_by;     /* 10: 1 for a human, 2 for the CPU */
    char unkB[1];
    int l12;                     /* 12 */
    char unk10[2];
    short script_flags;          /* 18 */
    char unk14[20];
    char order[3];               /* 40: the team order */
    char unk2B[13];
    int gauge[2];                /* 56: the two gauges' totals */
    char unk40[4];
    int score;                   /* 68 */
    int combo_bonus;             /* 72 */
    int score_total;             /* 76 */
    unsigned char b80;           /* 80 */
    char unk51[19];
    TASK *floor_task;            /* 84: the member on the floor's task */ /* +0x64 here */
    TASK *side_task;             /* 88 */ /* +0x68 here */
    TASK *controls[3];           /* 92 */ /* +0x6C here */
    TASK *tasks[3];              /* 104: the members' tasks */ /* +0x78 here */
    char unk84[12];
    int helper_controls[6];      /* 128 */ /* +0x90 here */
    int helpers[6];              /* 152 */ /* +0xA8 here */
    int l176[8];                 /* 176 */ /* +0xC0 here */
    char unkE0[32];
    int l208[8];                 /* 208 */ /* +0x100 here */
    char unk120[32];
    TASK *afterimages[3];        /* 240 */ /* +0x140 here */
    MEMBER team[3];              /* 252 */ /* +0x14C here */
    char unk1AC[150];
    char special_finishes;       /* 498 */ /* +0x242 here */
    char unk243[1];
    int l500;                    /* 500 */ /* +0x244 here */
} PLAYER;                       /* 0x248 bytes; a field's name carries its place on the arcade */

/* a fighter's work area, as far as this file reads it */
typedef struct {
    char unk0[4];
    float z;                    /* 4 */
    char b8;                    /* 8 */
    char unk9[131];
    char flips;                 /* 140 */
    char unk141[3];
    float scale_x;              /* 144 */
    float scale_y;              /* 148 */
    char unk152[4];
    char x156[64];              /* 156 */
    int id;                    /* 220 */
    char unk224[10];
    short chr;                  /* 234: the character */
    short action;               /* 236 */
    char unk238[4];
    short queued_action;        /* 242 */
    char queued_action2[2];
    char asked_state;           /* 246 */
    char unk247[917];
    int l1164[5];              /* 1164 */
    char unk1184[4];
    char b1188;                 /* 1188 */
    char unk1189[75];
    char round_flags;           /* 1264 */
} FIGHTER;

/* the work area of the member change task */
typedef struct {
    int side;                  /* 0 */
    int member;                /* 4 */
    int step;                  /* 8 */
} CHANGE;

typedef struct {
    void *filename;
    unsigned int attr;
    unsigned int texaddr;
} NJS_TEXNAME;

typedef struct {
    NJS_TEXNAME *textures;
    unsigned int nbTexture;
} NJS_TEXLIST;

void round_files_reset(void);
int round_files_load(void);
void stage_start(void);
void camera_center(void);
void links_clear(void);
void round_pose_reset(void);
void stage_effects_clear(void);
void clips_reset(void);
void clip_sprites_depth(int a, int b, float x, float y);
extern PLAYER teams[4];
void free_and_clear(void *p);
void file_list_clear(void);
void njReleaseTexture(void *tl);
void file_list_free(void);
void next_stage_picture_free(void);
extern int D_01DC0390;
short file_list_load(void *p, int a);
extern char *g_8C12F2B4[];
extern char *g_8C12F2B8[];
extern void *g_loaded_files[];
void *unpack_lz(void *p);
void njSetTextureName(NJS_TEXNAME *t, void *addr, int n, unsigned int attr);
extern NJS_TEXLIST D_003D0C60;
extern short D_003D0A20[][2];
extern CLIPDEF D_003D0A30[];
void texture_queue_add(void *tl);
int textures_are_loaded(void);
void file_slots_clear(void);
void movie_add(void *p, int a, void *b, void *c, void *d, int e, int f);
unsigned short clip_mark(int a, int b);
void clip_play(int a, int b, int c);
extern char g_stage;
void movies_clear(void);
void character_slots_clear(void);
void stage_of_round(void);
extern char g_hud_load_step;
extern char g_character_effects_step;
void join_forbidden_by_mode(void);
int stage_load(void);
int hud_load(void);
int motions_load(void);
int attribute_palette_load(void);
int common_data_load(void);
int fighters_files_load(unsigned char *step);
int njCalcTexture(int a);
int character_effects_load(unsigned char ch);
int character_load(unsigned short n);
void syMallocStat(unsigned int *a, unsigned int *b);
unsigned char member_files_load(MEMBER *m, unsigned char n);
int character_data(int ch);
void njSetTextureInfo(void *info, void *tex, int attr, int w, int h);
extern char D_009B9DD0[];
extern NJS_TEXNAME D_009B6DD0[1024];
extern NJS_TEXLIST g_common_textures;
void nuLoadTexture(NJS_TEXLIST *tl);
extern int g_texture_queue_at;
int member_palette_load(MEMBER *m, unsigned char n);
int helper_load(unsigned short ch, int a);
void character_textures_make(int ch, void *tl, void *a, void *b, int size);
extern NJS_TEXLIST g_effect_textures;
void character_sections_keep(int ch);
int debug_palette_load(const char *name);
unsigned char other_side(int side);
void member_files_free(MEMBER *m, char n);
unsigned char rival_pick_random(int side);
extern int g_round_flags;
void fighter_init(int attr, short ch, FIGHTER *f);
void movement_place(FIGHTER *f, void *data, int size);
extern void *g_round_places[][3];
float depth_next(int attr, char b);
short character_misc_word(short ch);
void gauge_rates_load(int attr, short ch, FIGHTER *f, int side, int member);
void sprite_source_set(void *p, void *q, int n);
void task_end(TASK *t);
unsigned char round_result(void);
unsigned char sides_by_cpu(void);
unsigned char sides_that_won(void);
void scores_check(void);
void wins_check(void);
void join_forbid_quiet(void);
void task_rewind(TASK *t);
void players_all_out(void);
void object_set_function(void (*func)(TASK *t), TASK *t);
void round_start(TASK *t);
void victory_start_as2(TASK *t);
void stage_end_hook(char a);
void player_gives_up(char a);
void victory_start_kind1(TASK *t);
void continue_start_after_stage(TASK *t);
void players_out_state2(void);
void game_over_start_after_stage(TASK *t);
void players_out_state3(void);
void boss_after_start(TASK *t);
void name_entry_start(TASK *t);
unsigned short round_what_next(void);
int clip_is_over(int a, int b);

/* the file's variables, in the order they have in RAM (8C35C138-8C3651B0) */
int D_01DC0388;
char D_01DC7010[9216];
char D_01DC0410[27656];
NJS_TEXNAME D_01DC0400[1];
void *D_01DC03F8[1];
unsigned char g_next_stage_step;
unsigned char D_01DC03E8;
unsigned char g_round_files_step;
unsigned char g_member_files_step;
MEMBER *g_loading_members[6];
unsigned int g_loading_tasks[6];

int voice_ready_always(unsigned short ch, unsigned char n, unsigned char k);
int member_voice_in_play_poll(unsigned short ch, unsigned char n, unsigned char k);
void voice_banks_forget(void);
int common_sounds_read_poll(int n);
int stage_voice_read_poll(char stage);
extern char g_stage_loaded;            /* the stage */

extern int D_01DC0380;
void heap_stat_print(void);
int func_001284A8(const char *fmt, ...);

extern short D_01DCF370;
int hud_files_load_step(void);

void *file_load_unpacked(char *name, int size);
void file_slot_set(int n, void *p);
void *file_part(int n, int i);

void next_stage_picture_reset(void)
{
    g_next_stage_step = 0;
}

/* loads the next stage's picture, a step a frame; 1 once it is in */
int next_stage_picture_load(void)
{
    unsigned int i;
    void *p;

    switch (g_next_stage_step) {
    case 0:
        file_list_clear();
        g_next_stage_step = 16;
        D_01DC0390 = 0;
    case 16:
        p = file_load_unpacked("PACK\\LOAD.GRC", 0x100000);
        file_slot_set(3, p);
        for (i = 0; i <= 0; i++) {
            D_01DC03F8[i] = file_part(3, i + 1);
        }
        file_list_free();
        g_next_stage_step = 32;
        break;
    case 32:
        for (i = 0; i <= 0; i++) {
            D_01DC0400[i].texaddr = (int)D_01DC03F8[i];
        }
        g_next_stage_step = 33;
    case 33:
        texture_queue_add(&D_003D0C60);
        g_next_stage_step = 34;
        break;
    case 34:
        if (!textures_are_loaded()) {
            break;
        }
        file_list_clear();
        file_slots_clear();
        g_next_stage_step = 48;
        break;
    case 48:
        movie_add(file_part(3, 0), 0, &D_003D0C60, D_003D0A20, D_003D0A30, 0, 384);
        file_list_clear();
        g_next_stage_step = 64;
        break;
    case 64:
        return 1;
    }
    return 0;
}

extern void *D_00405320[1];

void scePrintf(void *p);

extern NJS_TEXLIST room_leave_reply_wait_2;

void network_fade_out_slow_then(void *tl);

/* frees the next stage's picture */
void next_stage_picture_free(void)
{
    unsigned int i;

    for (i = 0; i < 1; i++) {
        scePrintf(&D_00405320[i]);
    }
    network_fade_out_slow_then(&room_leave_reply_wait_2);
}

#ifdef NON_MATCHING
/* 0x3208D0, not matching yet */
void round_files_reset(void)
{
    g_round_files_step = 0;
}
#endif

/* loads what a round needs, a step a frame; 1 once all is in */
int round_files_load(void)
{
    int u72[64];
    int size[6];
    int i;
    int k;
    int n;
    int tbl[17] = { 5, 6, 7, 8, 9, 10, 11, 12, 13, 16, 17, 18, 19, 20, 21, 22, 23 };

    if (clip_mark(0, 0) != 0xFFFF) {
        clip_play(tbl[g_stage_loaded], 1, 0);
    }
    D_01DC0380++;
    switch (g_round_files_step) {
    case 0:
        movies_clear();
        clips_reset();
        links_clear();
        round_pose_reset();
        stage_effects_clear();
        file_slots_clear();
        character_slots_clear();
        stage_of_round();
        next_stage_picture_reset();
        D_01DCF370 = 0;
        g_hud_load_step = 0;
        D_01DC03E8 = 0;
        g_character_effects_step = 0;
        D_01DC0388 = 1;
        D_01DC0380 = 0;
        for (i = 0; i < 2; i++) {
            for (k = 0; k < 3; k++) {
                n = i * 3 + k;
                g_loading_tasks[n] = n;
                g_loading_members[n] = &teams[i].team[k];
                size[n] = character_size(teams[i].team[k].chr);
            }
        }
        g_round_files_step++;
        break;
    case 1:
        join_forbidden_by_mode();
        if (next_stage_picture_load()) {
            clip_sprites_depth(256, 383, 2.6f, 0.0001f);
            clip_sprites_depth(384, 511, 15.0f, 0.01f);
            clip_play(1, 1, 0);
            clip_play(0, 1, 0);
            g_round_files_step++;
#ifdef KOFXI_PORT
            {
                void port_loads_seen(void);
                port_loads_seen();
            }
#endif
        }
        break;
    case 2:
        if (stage_load()) {
            g_round_files_step = 13;
        }
        break;
    case 3:
        stage_start();
        camera_center();
        g_round_files_step++;
        break;
    case 4:
        if (hud_load()) {
            g_round_files_step++;
        }
        break;
    case 5:
        if (hud_files_load_step()) {
            g_round_files_step++;
        }
        break;
    case 6:
        if (motions_load()) {
            g_round_files_step++;
        }
        break;
    case 7:
        if (attribute_palette_load()) {
            g_round_files_step++;
        }
        break;
    case 8:
        if (common_data_load()) {
            g_round_files_step++;
        }
        break;
    case 9:
        if (fighters_files_load(&D_01DC03E8)) {
            g_round_files_step++;
        }
        break;
    case 10:
#ifdef KOFXI_PORT                       /* LOADING SCREENS */
        {
            int port_loads_wait(void);
            if (port_loads_wait()) {
                break;
            }
        }
#endif
        clip_play(14, 1, 0);
        g_round_files_step++;
        break;
    case 11:
        if (clip_is_over(14, 0)) {
            g_round_files_step++;
        }
        break;
    case 12:
        D_01DC0388 = 0;
        heap_stat_print();
        func_001284A8("lodGameLoadDirector %i\n", D_01DC0380);
        return 1;
    case 13:
        if (stage_voice_read_poll(g_stage_loaded)) {
            g_round_files_step = 3;
        }
        break;
    }
    return 0;
}

/* loads the fighters' files and the effects' textures, a step a frame; 1 once all is in */
int fighters_files_load(unsigned char *step)
{
    int i;
    int u28[2];
    int x;
    int u16[2];
    int *p;
    unsigned int a;
    unsigned int b;
    int t;

    switch (*step) {
    case 0:
        t = njCalcTexture(1);
        if (character_effects_load(48)) {
            voice_banks_forget();
            (*step)++;
        }
        t = njCalcTexture(1);
        break;
    case 1:
        if (common_sounds_read_poll(2)) {
            *step = 3;
        }
        break;
    case 2:
        if (stage_voice_read_poll(g_stage_loaded)) {
            *step = 3;
        }
        break;
    case 3:
        if (character_load(49)) {
            syMallocStat(&a, &b);
            D_01DC0390 = a;
            g_member_files_step = 0;
            (*step)++;
        }
        break;
    case 4:
        if (member_files_load(g_loading_members[0], g_loading_tasks[0])) {
            g_member_files_step = 0;
            (*step)++;
        }
        break;
    case 5:
        if (member_files_load(g_loading_members[1], g_loading_tasks[1])) {
            g_member_files_step = 0;
            (*step)++;
        }
        break;
    case 6:
        if (member_files_load(g_loading_members[2], g_loading_tasks[2])) {
            g_member_files_step = 0;
            (*step)++;
        }
        break;
    case 7:
        if (member_files_load(g_loading_members[3], g_loading_tasks[3])) {
            g_member_files_step = 0;
            (*step)++;
        }
        break;
    case 8:
        if (member_files_load(g_loading_members[4], g_loading_tasks[4])) {
            g_member_files_step = 0;
            (*step)++;
        }
        break;
    case 9:
        if (member_files_load(g_loading_members[5], g_loading_tasks[5])) {
            g_member_files_step = 0;
            (*step)++;
        }
        break;
    case 10:
        syMallocStat(&a, &b);
        p = (int *)character_data(teams[0].team[0].chr);
        x = *p;
        njSetTextureInfo(D_009B9DD0, 0, 1280, 8, 128);
        for (i = 0; i < 1024; i++) {
            njSetTextureName(&D_009B6DD0[i], D_009B9DD0, i + 256, 0x08800000);
        }
        g_common_textures.nbTexture = 1024;
        nuLoadTexture(&g_common_textures);
        *step = 11;
        break;
    case 11:
        if (textures_are_loaded()) {
            (*step)++;
        } else {
            break;
        }
    case 12:
        return 1;
    case 13:
        break;
    }
    return 0;
}

/* loads a member's files, a step a frame; 1 once they are in */
unsigned char member_files_load(MEMBER *m, unsigned char n)
{
    long ch;
    if (m->chr == 255) {
        m->chr = 0;
    }
    ch = m->chr;
    switch (g_member_files_step) {
    case 0:
        if (character_load(ch)) {
            g_member_files_step++;
        }
        break;

    case 1:
        if (((-1) == g_texture_queue_at) && member_palette_load(m, n)) {
            g_member_files_step++;
        }
        break;

    case 2:
        if (helper_load(ch, 0)) {
            g_member_files_step += 1;
        }
        break;

    case 3:
        if (helper_load(ch, 1)) {
            g_member_files_step++;
        }
        break;

    case 4:
        if (voice_ready_always(ch, (unsigned int)n, (unsigned int)m->place)) {
            g_member_files_step = 5;
        }
        break;

    case 5:
        if (member_voice_in_play_poll(ch, (unsigned int)n, (short)m->place)) {
            g_member_files_step = 0;
            return 1;
        }
        break;
    }

    return 0;
}

/* loads the effects of a character: their textures, then their palette */
int character_effects_load(unsigned char ch)
{
    int u;

    switch (g_character_effects_step) {
    case 0:
        if (character_load(ch)) {
            character_textures_make(ch, &g_effect_textures, D_01DC7010, D_01DC0410, 16384);
            g_character_effects_step++;
        }
        break;
    case 1:
        texture_queue_add(&g_effect_textures);
        g_character_effects_step++;
        break;
    case 2:
        if (g_texture_queue_at != -1) {
            break;
        }
        g_character_effects_step++;
        break;
    case 3:
        if (debug_palette_load("PAL\\EFC.PAL")) {
            g_character_effects_step++;
        }
        break;
    case 4:
        g_character_effects_step = 0;
        return 1;
    default:
        g_character_effects_step = 0;
        break;
    }
    return 0;
}

/* the data */
NJS_TEXLIST g_effect_textures = { D_01DC7010, 1 };
short D_003D0A20[][2] = { { 512, 256 }, { 1536, 704 } };
CLIPDEF D_003D0A30[] = {
    { 0, 0, 0, 0, 0, 352, 112 }, { 0, 0, 0, 352, 0, 88, 88 }, { 0, 0, 0, 440, 0, 56, 56 },
    { 0, 0, 0, 0, 112, 176, 80 }, { 0, 0, 0, 176, 112, 144, 72 },
    { 0, 0, 0, 176, 184, 56, 24 }, { 0, 0, 0, 232, 184, 88, 24 },
    { 0, 0, 0, 320, 184, 56, 24 }, { 0, 0, 0, 376, 184, 128, 24 }, { 0, 0, 0, 0, 208, 80, 24 },
    { 0, 0, 0, 80, 208, 136, 24 }, { 0, 0, 0, 216, 208, 120, 24 },
    { 0, 0, 0, 336, 208, 152, 24 }, { 0, 0, 0, 0, 232, 232, 24 },
    { 0, 0, 0, 320, 112, 56, 24 }, { 0, 0, 0, 376, 112, 64, 24 },
    { 0, 0, 0, 440, 112, 72, 24 }, { 0, 0, 0, 320, 136, 64, 24 },
    { 0, 0, 0, 384, 136, 64, 24 }, { 0, 0, 0, 448, 136, 64, 24 },
    { 0, 0, 0, 320, 160, 56, 24 }, { 0, 0, 0, 376, 160, 64, 24 },
    { 0, 0, 0, 440, 160, 40, 24 }, { 0, 0, 1, 0, 0, 1536, 704 }
};
NJS_TEXLIST D_003D0C60 = { D_01DC0400, 1 };
