/* rndload.c - loading a round step by step: the next stage's picture, the fighters' and the
 * stage's files, the effects' palette
 * @base 8C0CC818 */
#include "kofxi.h"

typedef struct TASK {
    long unk[4];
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
    char unk16[8];
    char b24;                   /* 24 */
    char b25;                   /* 25 */
    char unk26[6];
} MEMBER;

/* a player's slot (504 bytes) */
typedef struct {
    char unk0;
    char on_floor;              /* 1: the member on the floor */
    char unk2;
    unsigned char b3;           /* 3: the member on the floor */
    char unk4;
    unsigned char members;      /* 5: members in the team */
    char won;                   /* 6 */
    char hits;                  /* 7: hits in the combo */
    char b8;                    /* 8 */
    char unk9;
    unsigned char played_by;    /* 10: 1 for a human, 2 for the CPU */
    char unk11;
    long l12;                   /* 12 */
    char unk16[2];
    short script_flags;         /* 18 */
    char unk20[20];
    char order[3];              /* 40: the team order */
    char unk43[13];
    long gauge[2];              /* 56: the two gauges' totals */
    char unk64[4];
    long score;                 /* 68 */
    long combo_bonus;           /* 72 */
    long score_total;           /* 76 */
    unsigned char b80;          /* 80 */
    char unk81[3];
    TASK *floor_task;           /* 84: the member on the floor's task */
    TASK *side_task;            /* 88 */
    TASK *controls[3];          /* 92 */
    TASK *tasks[3];             /* 104: the members' tasks */
    char unk116[12];
    long helper_controls[6];    /* 128 */
    long helpers[6];            /* 152 */
    long bullet_controls[8];    /* 176 */
    long bullets[8];            /* 208 */
    TASK *afterimages[3];       /* 240 */
    MEMBER team[3];             /* 252 */
    char unk348[150];
    char special_finishes;      /* 498 */
    char unk499;
    long l500;                  /* 500 */
} PLAYER;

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
    long id;                    /* 220 */
    char unk224[10];
    short chr;                  /* 234: the character */
    short action;               /* 236 */
    char unk238[4];
    short queued_action;        /* 242 */
    char queued_action2[2];
    char asked_state;           /* 246 */
    char unk247[917];
    long l1164[5];              /* 1164 */
    char unk1184[4];
    char b1188;                 /* 1188 */
    char unk1189[75];
    char round_flags;           /* 1264 */
} FIGHTER;

/* the work area of the member change task */
typedef struct {
    long side;                  /* 0 */
    long member;                /* 4 */
    long step;                  /* 8 */
} CHANGE;

typedef struct {
    void *filename;
    unsigned long attr;
    unsigned long texaddr;
} NJS_TEXNAME;

typedef struct {
    NJS_TEXNAME *textures;
    unsigned long nbTexture;
} NJS_TEXLIST;

void round_files_reset(void);
long round_files_load(void);
void stage_start(void);
void camera_center(void);
void links_clear(void);
void round_pose_reset(void);
void stage_effects_clear(void);
void clips_reset(void);
void clip_sprites_depth(long a, long b, float x, float y);
extern PLAYER g_teams[4];
void free_and_clear(void *p);
void file_list_clear(void);
void njReleaseTexture(void *tl);
void file_list_free(void);
void next_stage_picture_free(void);
extern long g_8C35C130;
short file_list_load(void *p, long a);
extern char *g_8C12F2B4[];
extern char *g_8C12F2B8[];
extern void *g_loaded_files[];
void *unpack_lz(void *p);
void njSetTextureName(NJS_TEXNAME *t, void *addr, long n, unsigned long attr);
extern NJS_TEXLIST g_8C12F2BC;
extern short g_8C12F15C[][2];
extern CLIPDEF g_8C12F164[];
void texture_queue_add(void *tl);
long textures_are_loaded(void);
void file_slots_clear(void);
void movie_add(void *p, long a, void *b, void *c, void *d, long e, long f);
unsigned short clip_mark(long a, long b);
void clip_play(long a, long b, long c);
extern char g_stage;
void movies_clear(void);
void character_slots_clear(void);
void stage_of_round(void);
extern char g_hud_load_step;
extern char g_character_effects_step;
void join_allow(void);
#ifdef KOFXI_PORT             /* what it is; SHC gives the ROM's code with the other */
short stage_load(void);
#else
long stage_load(void);
#endif
long hud_load(void);
long motions_load(void);
long attribute_palette_load(void);
long common_data_load(void);
long fighters_files_load(unsigned char *step);
long njCalcTexture(long a);
long character_effects_load(unsigned char ch);
long character_load(long n);
void syMallocStat(unsigned long *a, unsigned long *b);
unsigned char member_files_load(MEMBER *m, char n);
long character_data(long ch);
void njSetTextureInfo(void *info, void *tex, long attr, long w, long h);
extern char g_8C21B1D0[];
extern NJS_TEXNAME g_8C2181D0[1024];
extern NJS_TEXLIST g_common_textures;
void nuLoadTexture(NJS_TEXLIST *tl);
extern long g_texture_queue_at;
long member_palette_load(MEMBER *m, char n);
long helper_load(long ch, long a);
void character_textures_make(long ch, void *tl, void *a, void *b, long size);
extern NJS_TEXLIST g_effect_textures;
void character_sections_keep(long ch);
long debug_palette_load(const char *name);
unsigned char other_side(long side);
void member_files_free(MEMBER *m, char n);
unsigned char rival_pick_random(long side);
extern long g_round_flags;
void fighter_init(long attr, short ch, FIGHTER *f);
void movement_place(FIGHTER *f, void *data, long size);
extern void *g_round_places[][3];
float depth_next(long attr, char b);
short character_misc_word(short ch);
void gauge_rates_load(long attr, short ch, FIGHTER *f, long side, long member);
void sprite_source_set(void *p, void *q, long n);
void task_end(TASK *t);
unsigned char round_result(void);
unsigned char sides_by_cpu(void);
unsigned char sides_that_won(void);
void scores_check(void);
void wins_check(void);
void join_forbid_quiet(void);
void task_rewind(TASK *t);
void players_all_out(void);
void task_set(void (*func)(TASK *t), TASK *t);
void round_start(TASK *t);
void victory_start(TASK *t);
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
long clip_is_over(long a, long b);

/* the file's variables, in the order they have in RAM (8C35C138-8C3651B0) */
long g_8C35C138;
char g_8C35C13C[9216];
char g_8C35E53C[27656];
NJS_TEXNAME g_8C365144[1];
unsigned char g_8C365150[36];           /* nothing refers to it */
void *g_8C365174[1];
unsigned char g_next_stage_step;
unsigned char g_8C365179;
unsigned char g_round_files_step;
unsigned char g_member_files_step;
MEMBER *g_loading_members[6];
long g_loading_tasks[6];
long g_member_change_running;

void next_stage_picture_reset(void)
{
    g_next_stage_step = 0;
}

/* loads the next stage's picture, a step a frame; 1 once it is in */
long next_stage_picture_load(void)
{
    unsigned long i;
    void *p;

    switch (g_next_stage_step) {
    case 0:
        file_list_clear();
        g_next_stage_step = 16;
        g_8C35C130 = 0;
    case 16:
        if (file_list_load(g_8C12F2B4, 1)) {
            for (i = 0; i < 1; i++) {
                p = g_loaded_files[i];
                g_8C365174[i] = unpack_lz(p);
            }
            file_list_free();
            g_next_stage_step = 32;
        }
        break;
    case 32:
        for (i = 0; i < 1; i++) {
            njSetTextureName(&g_8C365144[i], g_8C365174[i], i + 48, 0x40800000);
        }
        g_next_stage_step = 33;
    case 33:
        texture_queue_add(&g_8C12F2BC);
        g_next_stage_step = 34;
        break;
    case 34:
        if (!textures_are_loaded()) {
            break;
        }
        file_list_clear();
        for (i = 0; i < 1; i++) {
            free_and_clear(&g_8C365174[i]);
        }
        file_slots_clear();
        g_next_stage_step = 48;
        break;
    case 48:
        if (file_list_load(g_8C12F2B8, 1)) {
            for (i = 0; i < 1; i++) {
                movie_add(g_loaded_files[i], 0, &g_8C12F2BC, g_8C12F15C, g_8C12F164, 0, 384);
            }
            file_list_clear();
            g_next_stage_step = 64;
        }
        break;
    case 64:
        return 1;
    }
    return 0;
}

/* frees the next stage's picture */
void next_stage_picture_free(void)
{
    unsigned long i;

    for (i = 0; i < 1; i++) {
        free_and_clear(&g_8C365174[i]);
    }
    njReleaseTexture(&g_8C12F2BC);
}

void round_files_reset(void)
{
    g_round_files_step = 0;
}

/* loads what a round needs, a step a frame; 1 once all is in */
long round_files_load(void)
{
    long u72[64];
    long size[6];
    long i;
    long k;
    long n;
    long tbl[9] = { 5, 6, 7, 8, 9, 10, 11, 12, 13 };

    if (clip_mark(0, 0) != 0xFFFF) {
        clip_play(tbl[g_stage], 1, 0);
    }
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
        g_hud_load_step = 0;
        g_8C365179 = 0;
        g_character_effects_step = 0;
        g_8C35C138 = 1;
        for (i = 0; i < 2; i++) {
            for (k = 0; k < 3; k++) {
                n = i * 3 + k;
                g_loading_tasks[n] = n;
                g_loading_members[n] = &g_teams[i].team[k];
                size[n] = character_size(g_teams[i].team[k].chr);
            }
        }
        g_round_files_step++;
        break;
    case 1:
        join_allow();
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
            g_round_files_step++;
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
        if (motions_load()) {
            g_round_files_step++;
        }
        break;
    case 6:
        if (attribute_palette_load()) {
            g_round_files_step++;
        }
        break;
    case 7:
        if (common_data_load()) {
            g_round_files_step++;
        }
        break;
    case 8:
        if (fighters_files_load(&g_8C365179)) {
            g_round_files_step++;
        }
        break;
    case 9:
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
    case 10:
        if (clip_is_over(14, 0)) {
            g_round_files_step++;
        }
        break;
    case 11:
        g_8C35C138 = 0;
        return 1;
    }
    return 0;
}

/* loads the fighters' files and the effects' textures, a step a frame; 1 once all is in */
long fighters_files_load(unsigned char *step)
{
    long i;
    long u28[2];
    long x;
    long u16[2];
    long *p;
    unsigned long a;
    unsigned long b;
    long t;

    switch (*step) {
    case 0:
        t = njCalcTexture(1);
        if (character_effects_load(48)) {
            *step = 3;
        }
        t = njCalcTexture(1);
        break;
    case 3:
        if (character_load(49)) {
            syMallocStat(&a, &b);
            g_8C35C130 = a;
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
        p = (long *)character_data(g_teams[0].team[0].chr);
        x = *p;
        njSetTextureInfo(g_8C21B1D0, 0, 1280, 8, 128);
        for (i = 0; i < 1024; i++) {
            njSetTextureName(&g_8C2181D0[i], g_8C21B1D0, i + 256, 0x08800000);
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
unsigned char member_files_load(MEMBER *m, char n)
{
    unsigned short ch;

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
        if (g_texture_queue_at != -1) {
            break;
        }
        if (member_palette_load(m, n)) {
            g_member_files_step++;
        }
        break;
    case 2:
        if (helper_load(ch, 0)) {
            g_member_files_step++;
        }
        break;
    case 3:
        if (helper_load(ch, 1)) {
            g_member_files_step = 0;
            return 1;
        }
        break;
    }
    return 0;
}

/* loads the effects of a character: their textures, then their palette */
long character_effects_load(unsigned char ch)
{
    long u;

    switch (g_character_effects_step) {
    case 0:
        if (character_load(ch)) {
            character_textures_make(ch, &g_effect_textures, g_8C35C13C, g_8C35E53C, 16384);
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
        character_sections_keep(ch);
        g_character_effects_step++;
        break;
    case 3:
        if (debug_palette_load("EFC.PAL")) {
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

/* a member change: loads the new member's files and puts it on its slot */
void member_change_task(TASK *t)
{
    long i;
    long u36[9];
    FIGHTER *f2;
    long attr;
    unsigned short ch;
    short u24;
    TASK *tk;
    CHANGE *w;
    FIGHTER *f;
    PLAYER *p;
    unsigned short old;
    short u4;
    long ok;

    w = t->work;
    switch (w->step) {
    case 0:
        p = &g_teams[w->side];
        tk = p->tasks[w->member];
        f = tk->work;
        f->round_flags |= 8;
        g_member_change_running = w->side * 3 + w->member;
        g_loading_tasks[g_member_change_running] = g_member_change_running;
        g_loading_members[g_member_change_running] = &g_teams[w->side].team[w->member];
        old = p->team[w->member].b4;
        ok = 1;
        for (i = 0; i < 3; i++) {
            if (g_teams[other_side(w->side)].team[i].b4 == old) {
                ok = 0;
                break;
            }
        }
        if (ok) {
            member_files_free(g_loading_members[g_member_change_running], g_loading_tasks[g_member_change_running]);
        }
        p->team[w->member].b4 = rival_pick_random(w->side);
        p->team[w->member].chr = p->team[w->member].b4;
        w->step++;
        break;
    case 1:
        if (member_files_load(g_loading_members[g_member_change_running], g_loading_tasks[g_member_change_running])) {
            w->step++;
        }
        break;
    case 2:
        p = &g_teams[w->side];
        tk = p->tasks[w->member];
        f = tk->work;
        f->round_flags &= 247;
        if (!(g_round_flags & 0x10100)) {
            p->team[w->member].life = 112;
            p->team[w->member].red_life = p->team[w->member].life;
            p->team[w->member].stun = 112;
            p->team[w->member].guard = 112;
            attr = w->side & 3 | w->side << 2 & 12 | w->member << 4 & 48 | 512;
            ch = p->team[w->member].chr;
            tk = p->controls[w->member];
            f2 = tk->work;
            f2->id = attr;
            f2->chr = ch;
            f2->asked_state = 5;
            f2->action = 5;
            tk = p->tasks[w->member];
            f = tk->work;
            fighter_init(attr, ch, f);
            movement_place(f, g_round_places[w->side][w->member], 672);
            f->b8 = 0;
            f->z = depth_next(f->id, f->b8);
            f->scale_x = 2.0f;
            f->scale_y = 2.0f;
            f->l1164[4] |= 256;
            f->b1188 = character_misc_word(f->chr) >> 8;
            gauge_rates_load(attr, ch, f, w->side, w->member);
            f->flips = 60;
            if (!w->side) {
                f->flips |= 2;
            }
            sprite_source_set(&f->x156[0], &g_common_textures, character_data(p->team[w->member].chr));
            f->round_flags = 0;
            f->queued_action = 87;
            f->action = 87;
        }
        w->step++;
        break;
    case 3:
        task_end(t);
        break;
    }
}

/* the data */
NJS_TEXLIST g_effect_textures = { g_8C35C13C, 1 };
short g_8C12F15C[][2] = { { 512, 256 }, { 1536, 704 } };
CLIPDEF g_8C12F164[] = {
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
char *g_8C12F2B4[] = { "next_stage.lz" };
char *g_8C12F2B8[] = { "Load_Movie.Mdp" };
NJS_TEXLIST g_8C12F2BC = { g_8C365144, 1 };
