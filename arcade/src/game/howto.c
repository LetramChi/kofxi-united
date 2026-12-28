/* howto.c - the message window ("MESS TASK") and the how-to-play demo ("HowToDirector").
 * @base 8C081530 */
#include "kofxi.h"

/* a task of the game's scheduler: its work area at 16 */
typedef struct {
    long unk[4];
    void *work;
} TASK;

/* the message file as loaded: offsets from its start */
typedef struct {
    long l0;
    long l4;
    long l8;
    long l12;                   /* 12: the text */
    long l16;                   /* 16 */
    long l20;                   /* 20: the message window's data */
} MSGHDR;

/* a message window's work area (1596 bytes) */
typedef struct {
    short w0;                   /* 0: x */
    short w2;                   /* 2: y */
    char unk4[34];
    short w38;                  /* 38 */
    char unk40[1556];
} MESS;

/* the demo task's work area (216 bytes) */
typedef struct {
    TASK *t0;                   /* 0: its own task */
    char *p4;                   /* 4 */
    long l8;                    /* 8 */
    void *p12;                  /* 12 */
    char *p16;                  /* 16 */
    TASK *t20;                  /* 20: the task that waits on it */
    char b24;                   /* 24: how it is drawn */
    unsigned char b25;          /* 25: its slot */
    char unk26[154];
    short w180;                 /* 180 */
    char unk182[2];
    long l184;                  /* 184: flags */
    unsigned char b188;         /* 188 */
    char unk189[27];
} DEMO;

/* Ninja's NJS_TEXNAME, NJS_TEXLIST and the palette file's header */
typedef struct {
    void *filename;
    unsigned long attr;
    unsigned long texaddr;
} NJS_TEXNAME;

typedef struct {
    NJS_TEXNAME *textures;
    unsigned long nbTexture;
} NJS_TEXLIST;

typedef struct {
    void *palette;
    unsigned short mode;
    short bank;
    short offset;
    short count;
} NJS_PVPDATA;

typedef struct {
    unsigned char b0[4];
    unsigned char b4;           /* 4 */
} SETUP;

extern MSGHDR *g_demo_script;
extern char g_demo_running;
extern unsigned char g_sides_playing;
extern char *g_8C35BE8C;
extern SETUP g_game_settings;
extern unsigned long g_screen;
extern unsigned char g_language;   /* the language: 0 Japanese, 1 English, 2 Spanish */
extern unsigned char g_scene_ending;
extern long g_loaded_files[];

void syMemSet4(void *p, long v, long n);
void syMemSet(void *p, long v, long n);
void njTextureFilterMode(long mode);
TASK *task_start(void (*func)(TASK *t), const char *name, long prio, long size, TASK *parent);
void task_end(TASK *t);
void task_set(void (*func)(TASK *t), TASK *t);
char messages_are_loaded(void);
void message_font_load(void);
void message_window_start(TASK *t);
void demo_task_end(void);
short *demo_script_run(DEMO *w);
char demo_needs_font(long n);
void demo_read_start(DEMO *w);
char demo_is_read(void);
void demo_script_unpack(void);
void demo_pictures_free(void);
void demo_free(void);
char demo_file_is_read(void);
void demo_tasks_start(void);
void *demo_loading_stopped_at(void);
void demo_draw_picture(DEMO *w);
void demo_draw_box(DEMO *w);
void demo_draw_circle(DEMO *w);
void behind_pool_none(void);
char unpack_is_done(void);
void demo_kind_set(short n);
unsigned short pad_read(long port, long mode);
void players_give_records(void);
void screen_reset(void);
void tasks_clear(void);
void sounds_cut_all(void);
void join_forbid(void);
void scene_set_next(void (*func)(void));
void select_start(void);
void message_start(TASK *t);
void how_to_wait(TASK *t);
void how_to_end(TASK *t);
void how_to_director(TASK *t);
void how_to_movie_play(TASK *t);
void how_to_free(void);
void mode_reset(void);
void task_rewind(TASK *t);
void njSetBackColor(unsigned long c1, unsigned long c2, unsigned long c3);
void movies_clear(void);
long file_read(char *name);
void *unpack_lz(long h);
void free_and_clear(void *p);
void njSetTextureName(NJS_TEXNAME *texname, void *addr, unsigned long globalIndex, unsigned long attr);
void texture_queue_add(NJS_TEXLIST *tl);
void file_slots_clear(void);
long textures_are_loaded(void);
void nuLoadPaletteFile(char *name, NJS_PVPDATA *pvp);
void njSetPaletteMode(unsigned long mode);
void njSetPaletteData(long offset, long count, void *data);
void njSetTexture(NJS_TEXLIST *tl);
void njSetPaletteBankNum(unsigned long bank, long n);
short file_list_load(char **p, long n);
void movie_add_with_tables(long data, long start, NJS_TEXLIST *tl, long slot, long count);
void file_list_clear(void);
void join_allow(void);
void clips_reset(void);
TASK *clip_play(long i, long mode, long slot);
long clip_is_over(long a, long b);
void music_fade_out(void);
void njReleaseTexture(NJS_TEXLIST *texlist);
void movies_free(void);

void message_wait_read(TASK *t);
void message_wait_unpack(TASK *t);
void message_load_font(TASK *t);
void message_wait_font(TASK *t);
void message_begin(TASK *t);
void message_show(TASK *t);

/* the file's variables, in the order they have in RAM (8C217544-8C217924) */
char g_demo_over;
char g_demo_cut;
long g_demo_tasks[20];
unsigned char g_8C217598[180];          /* nothing refers to it */
TASK *g_message_tasks[15];
char g_8C217688;
NJS_TEXNAME g_8C21768C[9];
void *g_8C2176F8[9];
unsigned char g_8C21771C[2];            /* nothing refers to it */
short g_how_to_step;
char g_how_to_over;
unsigned char g_8C217721[1];            /* nothing refers to it */
char g_8C217722[514];

/* the message windows are all closed */
void message_windows_clear(void)
{
    syMemSet4(g_demo_tasks, 0, 80);
    g_demo_over = 0;
    g_8C217688 = 0;
}

/* where the text of the loaded message file is */
void message_text_find(DEMO *w)
{
    char *p;

    if (!g_demo_script) {
        return;
    }
    p = (char *)g_demo_script + g_demo_script->l12;
    w->p4 = p;
    w->p12 = p;
    p = (char *)g_demo_script + g_demo_script->l16;
    w->p16 = p;
}

void message_file_read(TASK *t)
{
    DEMO *w;

    w = t->work;
    demo_free();
    demo_read_start(w);
    if (!demo_is_read()) {
        g_demo_over = 1;
        g_demo_tasks[0] = 0;
        task_end(t);
        return;
    }
    task_set(message_wait_read, t);
}

void message_start(TASK *t)
{
    njTextureFilterMode(0);
    task_set(message_load_font, t);
}

void message_wait_read(TASK *t)
{
    "DFB Reading";              /* SNK's progress messages, printed by nothing */
    if (demo_file_is_read()) {
        behind_pool_none();
        demo_script_unpack();
        task_set(message_wait_unpack, t);
    }
}

void message_wait_unpack(TASK *t)
{
    DEMO *w;

    w = t->work;
    "DFB Extracting";
    if (unpack_is_done()) {
        demo_tasks_start();
        message_text_find(w);
        task_set(message_begin, t);
    }
}

void message_load_font(TASK *t)
{
    DEMO *w;
    long n;

    w = t->work;
    "Font Reading";
    n = w->b188;
    if (demo_needs_font(n)) {
        message_font_load();
        task_set(message_wait_font, t);
    } else {
        task_set(message_file_read, t);
    }
}

void message_wait_font(TASK *t)
{
    if (messages_are_loaded() == 1) {
        task_set(message_file_read, t);
    }
}

void message_wait_font_load(TASK *t)
{
    if (messages_are_loaded() == 1) {
        message_font_load();
        task_set(message_wait_font, t);
    }
}

void message_begin(TASK *t)
{
    long l12;
    long l8;
    long l4;
    DEMO *w;

    l4 = 0;
    w = t->work;
    task_set(message_show, t);
}

/* opens the message window over the loaded file */
void message_window_open(void)
{
    TASK *t;
    MESS *w;
    char *x;
    SETUP *q;
    long l4;
    char *p;

    x = 0;
    if (g_demo_script->l20) {
        g_demo_running = 1;
        q = &g_game_settings;
        p = (char *)g_demo_script + g_demo_script->l20;
        x = (char *)g_demo_script + g_demo_script->l20;
        g_8C35BE8C = x;
        g_screen &= 0x7FFFFFFF;
        t = task_start(message_window_start, "MESS TASK", 65, 1596, 0);
        w = t->work;
        g_message_tasks[0] = t;
        w->w0 = 16;
        w->w2 = 380;
        switch (q->b4) {
        case 0:
            w->w38 = 1;
            break;
        case 1:
            w->w38 = 0;
            break;
        case 2:
            w->w38 = 2;
            break;
        }
    }
}

void message_show(TASK *t)
{
    DEMO *w;
    void *r;

    w = t->work;
    if (!g_demo_running) {
        r = demo_loading_stopped_at();
        if (r) {
            w->w180 = 1;
            w->l184 &= ~16;
            w->p12 = r;
            g_demo_running = 1;
        }
    }
    demo_pictures_free();
    if (w->l184 & 1) {
        g_demo_over = 1;
        g_demo_tasks[0] = 0;
        task_end(t);
    } else {
        demo_script_run(w);
    }
    if (g_screen & 0x80000000) {
        demo_task_end();
    }
}

/* a message window's task */
void demo_object_task(TASK *t)
{
    short *r;
    TASK *t2;
    DEMO *w2;
    DEMO *w;

    w = t->work;
    r = demo_script_run(w);
    if (!(w->l184 & 64)) {
        switch (w->b24) {
        case 0:
            demo_draw_picture(w);
            break;
        case 1:
            demo_draw_box(w);
            break;
        case 2:
            demo_draw_circle(w);
            break;
        }
    }
    if (w->l184 & 128) {
        w->l184 |= 64;
        w->l184 &= ~128;
    }
    if (*r == 13) {
        t2 = w->t20;
        w2 = t2->work;
        w2->l184 |= 1;
        g_demo_tasks[w->b25] = 0;
        task_end(t);
        return;
    }
    if (*r == 12) {
        g_demo_tasks[w->b25] = 0;
        task_end(t);
        return;
    }
}

/* starts the demo task for message n; parent waits for it */
void demo_start(TASK *parent, short n)
{
    TASK *t;
    DEMO *w;

    t = task_start(message_start, "DEMO_D_TASK", 0, 216, 0);
    syMemSet(t->work, 0, 216);
    g_demo_tasks[0] = (long)t;
    w = t->work;
    w->t0 = t;
    w->t20 = parent;
    w->b188 = n;
    demo_kind_set(n);
}

/* whether a player in the game holds a button */
long any_button_held(void)
{
    long i;
    long m;

    m = 0;
    for (i = 0; i < 4; i++) {
        if (1 << i & g_sides_playing) {
            m |= pad_read(i, 2);
            m = m & ~0x2000;
        }
    }
    if (m & 0x1F00) {
        return 1;
    }
    return 0;
}

void how_to_start(TASK *t)
{
    players_give_records();
    screen_reset();
    tasks_clear();
    sounds_cut_all();
    g_how_to_step = 0;
    g_how_to_over = 0;
    task_start(how_to_director, "HowToDirector", 9, 4, 0);
    task_set(how_to_wait, t);
}

void how_to_start_before_select(TASK *t)
{
    players_give_records();
    screen_reset();
    tasks_clear();
    sounds_cut_all();
    g_how_to_step = 0;
    g_how_to_over = 0;
    task_start(how_to_director, "HowToDirector", 9, 4, 0);
    scene_set_next(select_start);
    task_set(how_to_wait, t);
}

void how_to_wait(TASK *t)
{
    if (g_how_to_over) {
        join_forbid();
        task_set(how_to_end, t);
    }
}

/* the end of the demo: free it and hand back */
void how_to_end(TASK *t)
{
    g_scene_ending = 255;
    mode_reset();
    how_to_free();
    task_rewind(t);
}

/* the how-to screens of each language */
char *g_8C12A740[9] = {
    "HOW_000.LZ", "HOW_ASH_000.LZ", "HOW_OZ_000.LZ", "HOW_EL_000.LZ", "HOW_ASH_001.LZ",
    "HOW_ASH_002.LZ", "HOW_EFC_000_16.LZ", "HOW_EL_001.LZ", "HOW_EL_002.LZ",
};
char *g_8C12A764[9] = {
    "HOW_001.LZ", "HOW_ASH_000.LZ", "HOW_OZ_000.LZ", "HOW_EL_000.LZ", "HOW_ASH_001.LZ",
    "HOW_ASH_002.LZ", "HOW_EFC_000_16.LZ", "HOW_EL_001.LZ", "HOW_EL_002.LZ",
};
char *g_8C12A788[9] = {
    "HOW_002.LZ", "HOW_ASH_000.LZ", "HOW_OZ_000.LZ", "HOW_EL_000.LZ", "HOW_ASH_001.LZ",
    "HOW_ASH_002.LZ", "HOW_EFC_000_16.LZ", "HOW_EL_001.LZ", "HOW_EL_002.LZ",
};
NJS_TEXLIST g_8C12A7AC = { g_8C21768C, 9 };
NJS_PVPDATA g_8C12A7B4 = { g_8C217722, 0, 0, 0, 0 };

#define HOW_TEX (sizeof(g_8C12A740) / sizeof(g_8C12A740[0]))

/* "HowToDirector": load the screens and their palettes, then the movie, then play it */
void how_to_director(TASK *t)
{
    long i;
    long h;
    char *names[3] = {
        "HowToPlay_J_Movie.Mdp", "HowToPlay_E_Movie.Mdp", "HowToPlay_S_Movie.Mdp",
    };
    char **pp;
    char *pal[4] = {
        "HOW_EFC_000_16.pvp", "HOW_ASH_000.pvp", "HOW_EL_000.pvp", "HOW_OZ_000.pvp",
    };
    short ofs[4] = { 0x80, 0x100, 0x200, 0x300 };
    short bank[9] = { 0, 16, 48, 32, 16, 16, 8, 32, 32 };

    switch (g_how_to_step) {
    case 0:
        njSetBackColor(0, 0, 0);
        for (i = 0; i < HOW_TEX; i++) {
            g_8C2176F8[i] = 0;
        }
        movies_clear();
        g_how_to_step = 16;
    case 16:
        for (i = 0; i < HOW_TEX; i++) {
            switch (g_language) {
            case 0:
                h = file_read(g_8C12A740[i]);
                break;
            case 1:
                h = file_read(g_8C12A764[i]);
                break;
            case 2:
                h = file_read(g_8C12A788[i]);
                break;
            default:
                h = file_read(g_8C12A740[i]);
                break;
            }
            g_8C2176F8[i] = unpack_lz(h);
            free_and_clear(&h);
        }
        g_how_to_step = 32;
        break;
    case 32:
        for (i = 0; i < HOW_TEX; i++) {
            njSetTextureName(&g_8C21768C[i], g_8C2176F8[i], i + 16, 0x40800000);
        }
        g_how_to_step = 33;
    case 33:
        texture_queue_add(&g_8C12A7AC);
        file_slots_clear();
        g_how_to_step = 34;
        for (i = 0; i < 3; i++) {
            g_loaded_files[i] = 0;
        }
        break;
    case 34:
        if (textures_are_loaded()) {
            for (i = 0; i < HOW_TEX; i++) {
                free_and_clear(&g_8C2176F8[i]);
            }
            for (i = 0; i < 4; i++) {
                nuLoadPaletteFile(pal[i], &g_8C12A7B4);
                njSetPaletteMode(g_8C12A7B4.mode);
                njSetPaletteData(ofs[i], g_8C12A7B4.count, g_8C217722);
            }
            njSetTexture(&g_8C12A7AC);
            for (i = 0; i < HOW_TEX; i++) {
                njSetPaletteBankNum(i, bank[i]);
            }
            g_how_to_step = 48;
        }
        break;
    case 48:
        switch (g_language) {
        case 0:
            pp = &names[0];
            break;
        case 1:
            pp = &names[1];
            break;
        case 2:
            pp = &names[2];
            break;
        default:
            pp = &names[0];
            break;
        }
        if (file_list_load(pp, 1)) {
            movie_add_with_tables(g_loaded_files[0], 0, &g_8C12A7AC, 0, 0);
            g_how_to_step = 0;
            file_list_clear();
            task_set(how_to_movie_play, t);
        }
        break;
    }
}

/* play the movie on a white background until it ends or a button is pressed */
void how_to_movie_play(TASK *t)
{
    long l8;
    unsigned short m;
    short w4;
    long n;

    m = 0;
    switch (g_language) {
    case 0:
        n = 6;
        break;
    case 1:
        n = 6;
        break;
    case 2:
        n = 6;
        break;
    default:
        n = 6;
        break;
    }
    switch (g_how_to_step) {
    case 0:
        join_allow();
        njSetBackColor(0xFFFFFF, 0xFFFFFF, 0xFFFFFF);
        clips_reset();
        clip_play(n, 1, 0);
        clip_play(9, 1, 0);
        g_how_to_step = 1;
        break;
    case 1:
        if (g_sides_playing & 1) {
            m |= pad_read(0, 2);
        }
        if (g_sides_playing & 2) {
            m |= pad_read(1, 2);
        }
        if (g_sides_playing & 4) {
            m |= pad_read(2, 2);
        }
        if (g_sides_playing & 8) {
            m |= pad_read(3, 2);
        }
        if (m & 0x1F00) {
            g_how_to_step = 32;
        }
        if (clip_is_over(n, 0)) {
            g_how_to_step = 32;
        } else {
            break;
        }
    case 32:
        music_fade_out();
        clip_play(8, 1, 0);
        g_how_to_step = 33;
        break;
    case 33:
        if (clip_is_over(8, 0)) {
            g_how_to_step = 48;
        } else {
            break;
        }
    case 48:
        njSetBackColor(0, 0, 0);
        g_how_to_over = 1;
        break;
    }
}

/* free what the how-to loaded */
void how_to_free(void)
{
    tasks_clear();
    njReleaseTexture(&g_8C12A7AC);
    movies_free();
}
