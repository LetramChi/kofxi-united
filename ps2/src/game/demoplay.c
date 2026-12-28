/* demoplay.c - the player of the scripted demos (opening, how to play, staff roll, middle and
 * boss scenes, endings, logo): reads a demo's script (dmo*.lz) and its pictures (dmo*.dmx) in
 * the background, a little each frame, and runs its objects
 * From kofxi-atomiswave's src/game/demoplay.c, the same game on another board. */
#include "game/kofxi.h"

typedef struct {
    int unk[4];
    void *work;                 /* 16 */
} TASK;

/* an object of the demo, as far as its script commands read it */
typedef struct {
    TASK *t0;                   /* 0: its task */
    int l4;                    /* 4: its data */
    short *p8;                  /* 8: the script's start */
    short *p12;                 /* 12: where the script is */
    int *l16;                  /* 16: the scripts' offsets */
    int l20;                   /* 20 */
    unsigned char b24;
    unsigned char b25;          /* 25: its slot */
    char unk26[2];
    unsigned int l28;          /* 28: its number, from bit 12 */
    short w32;                  /* 32 */
    char unk34[2];
    float f36;                  /* 36: x */
    float f40;                  /* 40: y */
    char unk44[4];
    short w48;                  /* 48: w */
    short w50;                  /* 50: h */
    short w52;                  /* 52: y */
    short w54;                  /* 54 */
    short w56;                  /* 56: x */
    short w58;                  /* 58 */
    short w60;                  /* 60 */
    short w62;                  /* 62 */
    short w64;                  /* 64 */
    short w66;                  /* 66 */
    unsigned char b68;
    unsigned char b69;
    short w70;                  /* 70 */
    short w72;                  /* 72 */
    char unk74[98];
    char b172;                  /* 172 */
    char unk173[3];
    int l176;                  /* 176 */
    unsigned short w180;        /* 180: frames left to wait */
    char unk182[2];
    int l184;                  /* 184: flags; 4 ends the frame's commands, 64 */
    unsigned char b188;         /* 188: the kind of demo */
    unsigned char b189;         /* 189: which one */
    char b190;                  /* 190: its sound */
    char unk191;
    char b192;                  /* 192: a box */
    char unk193[3];
    int l196;                  /* 196: its colour */
    char b200[6];               /* 200: its edges */
    char unk206[2];
    char b208[3];               /* 208: a circle */
    char unk211;
    unsigned short w212;        /* 212: its radius */
} DOBJ;

/* a demo's file: the kind and number it is for (8 bytes) */
typedef struct {
    char *name;                 /* 0 */
    unsigned char b4;           /* 4: the kind */
    unsigned char b5;           /* 5: the number */
} DEMOFILE;

/* the head of a demo's script */
typedef struct {
    int l0;
    unsigned short w4;          /* 4: its pictures */
    unsigned short w6;          /* 6: the size of a picture's name */
    int l8;                    /* 8: where the names start */
    int l12;                   /* 12: where the script starts */
    int l16;
    int l20;                   /* 20: it has text */
} DEMOHEAD;

/* the script's nth picture to read (w0) and to load as textures (w2), -1 at the end */
typedef struct {
    short w0;
    short w2;
} LOADPAIR;

/* Ninja's NJS_TEXLIST */
typedef struct {
    void *textures;
    int nbTexture;
} NJS_TEXLIST;

/* a picture's textures */
typedef struct {
    NJS_TEXLIST tl;
    unsigned int l8;           /* 8: its number, from bit 12 */
} DTEX;

/* where a picture is in the demo's file */
typedef struct {
    int l0;                    /* 0: its size */
    int l4;                    /* 4: where it starts */
} DPOS;

/* the head of an unpacked picture: its tiles, a grid of b20 by b21 */
typedef struct {
    int l0;
    int l4;                    /* 4: the global index of its first texture */
    int l8;
    int l12;                   /* 12: where the tiles start */
    short w16;                  /* 16: a tile's width */
    short w18;                  /* 18: a tile's height */
    unsigned char b20;          /* 20: tiles across */
    unsigned char b21;          /* 21: tiles down */
    char unk22[2];
    unsigned char b24;          /* 24: the textures' format */
} DPIC;

/* Ninja's NJS_TEXNAME, NJS_TEXINFO and NJS_TEXSURFACE, as this file reads them */
typedef struct {
    void *filename;
    unsigned int attr;
    unsigned int texaddr;
} NJS_TEXNAME;

typedef struct {
    int l0;                    /* 0: Type */
    int l4;
    int l8;
    int l12;                   /* 12: nWidth */
    int l16;                   /* 16: nHeight */
} NJS_TEXSURFACE;

typedef struct {
    void *texaddr;
    NJS_TEXSURFACE texsurface;
    char unk24[12];
} NJS_TEXINFO;

typedef struct {
    int l0;
    short w4;
    short w6;
} TEXSIZE;

/* the work of "DMO_CLEAR_TASK" */
typedef struct {
    unsigned short w0;          /* 0: the demo's pictures */
    unsigned short w2;          /* 2: the next to free */
    unsigned char b4;           /* 4: the step */
} CLEARW;

extern DEMOHEAD *g_demo_script;           /* the demo's script */
extern DTEX g_demo_pictures[];
extern unsigned char game_language;
extern void *D_009BD514;
extern TASK *g_demo_tasks[80];
extern unsigned int g_frame_start;

/* what each kind of demo has: 1 its pictures in a file, 2 staff roll, 8 a choice of number */
const char D_003DD6E8[13] = { 0, 0, 0, 8, 11, 11, 11, 15, 0, 0, 0, 0, 1 };

/* the music of each demo */
const DEMOFILE g_demo_musics[15] = {
    { "demo_1", 7, 0 },
    { "demo_2", 7, 1 },
    { "demo_3", 7, 2 },
    { "demo_4", 7, 3 },
    { "demo_5", 7, 4 },
    { "demo_6", 7, 5 },
    { "demo_7", 7, 6 },
    { "demo_8", 7, 7 },
    { "demo_9", 7, 8 },
    { "demo_10", 7, 9 },
    { "demo_11", 7, 10 },
    { "demo_12", 7, 11 },
    { "demo_13", 4, 0 },
    { "demo_14", 5, 0 },
    { "demo_15", 6, 0 },
};

/* the memory each kind takes */
extern const int D_003DD7F0[15];

/* whether each kind reads its pictures from one file */
extern const char D_003DD830[15];

/* each kind's file of pictures */
char *D_003637A0[14] = {
    "dmoOpening_00.dmx", "", "dmoStaffRoll_02.dmx", "dmoMiddle_03.dmx", "dmoMiddleBoss_04.dmx",
    "dmoBossBefore_05.dmx", "dmoBossAfter_06.dmx", "", "dmoCoinIn.dmx", "dmoCoinIn.dmx",
    "", "dmoLogo.dmx", "", ""
};

/* the script of each demo */
extern const DEMOFILE g_demo_scripts[93];

void *g_demo_packed[128] = { 0 };         /* each picture, packed */
void *g_demo_unpacked[128] = { 0 };         /* and its unpacker */
void *g_demo_pool_memory = 0;                  /* the pool's memory */
short g_demo_unpacking = -1;                 /* the picture being unpacked */
char g_demo_reading = 0;                   /* one is being read */
short g_demo_loading = -1;
short D_003637E8 = -1;                 /* the one being read */
void *g_demo_file = 0;                  /* the file of pictures */
int D_009BA798 = 0;
char *D_009BA7A0 = 0;
void *g_demo_script_packed = 0;                  /* the script, packed */
short D_003637F0 = -1;
short g_demo_load_at = -1;
LOADPAIR *g_demo_loads = 0;
extern unsigned short g_8C131A54;
extern unsigned short g_8C131A56;
extern unsigned short g_8C131A58;
unsigned short D_009BA7C8 = 0;         /* the texture being loaded */

void *syMallocMulti(void *pool, unsigned int size);
TASK *task_start(void (*func)(TASK *t), const char *name, int prio, int size, TASK *parent);
void *syReallocMulti(void *pool, void *p, int size);
unsigned int syTmrGetCount(void);
unsigned int syTmrDiffCount(unsigned int a, unsigned int b);
void nuLoadTextureReqStop(void);
void njReleaseTexture(void *tl);
void njSetTextureInfo(NJS_TEXINFO *info, void *tex, int type, int w, int h);
void njSetTextureName(NJS_TEXNAME *name, void *addr, unsigned int index, unsigned int attr);
unsigned int njCalcTexture(int flag);
unsigned int njCalcTextureSize2(TEXSIZE *s);
int njCheckAttrGlobalIndex(NJS_TEXLIST *tl, int n, int *a, int *b);
int njEntryTextureManageNum(NJS_TEXLIST *tl, int n, int a, int b, TEXSIZE *s, void **man);
int njLoadTextureManageNum(void *man, void *tex);
void njReleaseTextureManageNum(void *man);
void free_and_clear(void **pp);
void demo_slots_clear(void);
void behind_close(void **p);
void *behind_memory(void);
void behind_stop(void);
void behind_pool_none(void);
void unpack_cancel(void);
void fonts_free(void);
void sound_tables_free(int n);
void task_end(TASK *t);
void syMallocMultiDelete(void *pool);
void syFree(void *p);
char behind_is_done(void);
void syFreeMulti(void *pool, void *p);
void syMallocMultiCreate(void *pool, void *mem, int size);
void *syMalloc(unsigned int size);
void syMemSet(void *p, int c, int n);
void syMemSet2(void *p, short c, int n);
void syMemSet4(void *p, int c, int n);
void syMemSet32(void *p, int c, int n);
int syTmrMicroToCount(int us);
int gdFsRead(void *f, int sectors, void *buf);
int gdFsSeek(void *f, int pos, int whence);
int gdFsTell(void *f);
void njSetTexture(void *tl);
void njReleaseTextureNum(int n);
void demo_winner_team_read(DOBJ *o);
void file_slots_clear(void);
void sound_tables_load(char *a, char *name, int b);
void behind_pool_set(void *pool);
void *behind_read(char *name, int a, int b);
void *behind_open(char *name, void **p);
char behind_status(void **p);
void *behind_read_sectors(void **f, int skip, int n);
void *behind_file_open(char *name);
void unpack_stop(void);
char unpack_is_done(void);
void *unpack_start(void *p, int a, void *pool, void (*func)(void));

char demo_has_staff_roll(unsigned char kind);
char demo_has_choice(unsigned char kind);
int demo_loads_count(char *a);
void demo_loads_fill(char *p, int off);
void demo_picture_unpack(short i);
void *demo_picture_read(void **f, DPOS *e);
char *demo_picture_name(short i);
int frame_time_is_up(int t);
short demo_picture_was_read(short i, int c);
char *demo_music_name(char kind, char no);
short demo_next_to_load(void);
void demo_texture_list_fill(DTEX *a);
void demo_texture_tiles(DPIC *pic, NJS_TEXNAME *tex);
char demo_texture_list_make(unsigned short i);
int demo_texture_load(NJS_TEXLIST *tl, int n);
void demo_clear_task(TASK *t);

/* the file's variables, in the order they have in RAM (8C3697A4-8C369DE4) */
unsigned char g_demo_picture_flags[128];          /* each picture's flags */
char g_demo_picture_reading[128];                   /* the picture is being read */
int g_demo_pool[12];                    /* the demo's memory pool */
short g_demo_kind;                       /* the kind of demo */
char g_demo_picture_unpacking[128];                   /* the picture is being unpacked */
char g_demo_clear_step;                        /* the step of "DMO_CLEAR_TASK" */
void *g_demo_file_open;
char D_009BABE0[128];
DPOS D_009BA7E0[128];
int g_demo_time_a_frame;                        /* the time a frame's work may take */
short D_009BA7D0;

int func_0019F560(int bytes);

extern unsigned char D_009CB285;
extern unsigned char game_mode;
extern unsigned char game_language_as2;
extern char D_003DE658[];
void gallery_demo_number(int kind, int no);
void preloaded_free(void);
int func_001284A8(char *fmt, ...);
int disc_file_read_unpack(char *name, void *buf, int size);
int disc_file_read(char *name, void *buf);
void heap_split_by_file_table(void *pool, void *buf);
void file_slot_set(int n, void *p);
void *file_part(int n, int i);

/* frees *p and clears it */
void multi_free_and_clear(void **p)
{
    if (*p) {
        syFreeMulti(g_demo_pool, *p);
        *p = 0;
    }
}

char demo_has_picture_file(unsigned char kind)
{
    return D_003DD6E8[kind] & 1;
}

char demo_has_staff_roll(unsigned char kind)
{
    return D_003DD6E8[kind] & 2;
}

char demo_has_music(unsigned char kind)
{
    return D_003DD6E8[kind] & 4;
}

char demo_has_choice(unsigned char kind)
{
    return D_003DD6E8[kind] & 8;
}

/* finds which pictures the script loads and when */
void demo_loads_find(char *p)
{
    int off;

    off = 0;
    off = demo_loads_count(p);
    demo_loads_fill(p, off);
}

/* counts the script's loads and frees and makes the table for them */
int demo_loads_count(char *a)
{
    unsigned int k = 0;
    unsigned int c = 0;
    int m = 0;
    int n = 0;
    unsigned int off = 0;
    char *p = 0;

    p = a;
    m = 0;
    p = p + 12;
    off = *(int *)p;
    p = a;
    p = (char *)(off + p);
    n = 0;
    do {
        c = *p;
        if ((9 == c || c == 10) && !D_009BA7A0) {
            D_009BA7A0 = p;
        }
        if (c == 21) {
            n++;
        } else if (c == 24) {
            m++;
        }
        if (9 == c || 28 == c) {
            p = 2 + p;
        } else {
            p = p + 4;
        }
    } while (c != 11);
    if (m < n) {
        k = n;
    } else {
        k = m;
    }
    g_demo_loads = syMallocMulti(g_demo_pool, (1 + k) * 4);
    syMemSet2(g_demo_loads, 0xFFFF, (1 + k) * sizeof(LOADPAIR) / 2);
    D_009BA7D0 = k;
    return off;
}

/* fills the table */
void demo_loads_fill(char *a, int off)
{
    char *p = 0;
    int c = 0;
    int n = 0;
    int m = 0;
    int x = 0;

    p = a;
    p += off;
    n = 0;
    m = 0;
    do {
        c = *p;
        if (c == 21) {
            p += 2;
            g_demo_loads[n].w0 = *(short *)p - 1;
            p += 2;
            n++;
        } else if (c == 24) {
            p += 2;
            g_demo_loads[m].w2 = *(short *)p - 1;
            p += 2;
            m++;
        } else if (c == 9 || c == 28) {
            p += 2;
        } else {
            p += 4;
        }
    } while (c != 11);
    p = 0;
    D_003637F0 = 0;
    g_demo_load_at = 0;
}

/* clears the player */
void demo_player_clear(void)
{
    int x = 0;

    g_demo_file = 0;
    g_demo_time_a_frame = syTmrMicroToCount(13200);
    D_003637E8 = -1;
    g_demo_unpacking = -1;
    g_demo_script = 0;
    D_009BA798 = 0;
    D_009BA7A0 = 0;
    syMemSet(g_demo_picture_reading, 0, 128);
    syMemSet(g_demo_picture_unpacking, 0, 128);
    syMemSet(g_demo_picture_flags, 0, 128);
    syMemSet(D_009BABE0, 0, 128);
    syMemSet(g_demo_pictures, 0, 1536);
    syMemSet4(g_demo_unpacked, 0, 128);
    syMemSet4(g_demo_packed, 0, 128);
    g_demo_loading = -1;
}

char demo_needs_font(short kind)
{
    return demo_has_choice(kind);
}

/* starts reading the script of the object's demo */
void demo_read_start(DOBJ *o)
{
    unsigned int i;
    int kind = o->b188;
    int no = -1;
    char *name = 0;
    void *buf;
    char *x;
    int size;
    int n;
    if ((D_009CB285 == 1) && (game_mode != 10)) {
        switch (kind) {
        case 3:

        case 4:

        case 5:

        case 6:
            return;
        }
    }
    if (demo_has_picture_file(kind)) {
        demo_winner_team_read(o);
        no = o->b189;
        for (i = 0; i < 107; i++) {
            if ((g_demo_scripts[i].b4 == kind) && (g_demo_scripts[i].b5 == no)) {
                name = g_demo_scripts[i].name;
                break;
            }
        }

    } else {
        for (i = 0; i < 107; i++) {
            if (g_demo_scripts[i].b4 == kind) {
                if (g_demo_scripts[i].b4 == 11) {
                    switch (game_language_as2) {
                    case 0:
                        name = g_demo_scripts[i].name;
                        break;

                    default:
                        name = g_demo_scripts[i + 1].name;
                    }

                } else {
                    name = g_demo_scripts[i].name;
                }
                break;
            }
        }
    }
    if (!name) {
        g_demo_script = 0;
        g_demo_script_packed = 0;
        return;
    }
    gallery_demo_number(kind, no);
    preloaded_free();
    func_001284A8("back up released\n");
    size = (D_003DD7F0[kind] + 31) & (~31);
    g_demo_pool_memory = syMalloc(size);
    if (!g_demo_pool_memory) {
        return;
    }
    syMallocMultiCreate(g_demo_pool, g_demo_pool_memory, size);
    if (demo_has_staff_roll(kind)) {
        x = demo_music_name(kind, no);
        file_slots_clear();
        sound_tables_load("", x, 3);
    }
    buf = syMallocMulti(g_demo_pool, size);
    if (D_003DE658[kind]) {
        n = disc_file_read_unpack(name, buf, size);
    } else {
        n = disc_file_read(name, buf);
    }
    syReallocMulti(g_demo_pool, buf, n);
    heap_split_by_file_table(g_demo_pool, buf);
    file_slot_set(0, buf);
    g_demo_script = file_part(0, 0);
}

/* whether the script is read */
int demo_is_read(void)
{
    if (!g_demo_script) {
        return 0;
    } else {
        return 1;
    }
}

/* frees the pictures the script no longer wants, as many as the frame allows */
extern unsigned short D_00363800;     /* the picture left half way, */
extern unsigned short D_009BA7B8;     /* its texture, */
extern unsigned short D_009BA7C0;     /* and where to go on */

void demo_pictures_free(void)
{
    unsigned char m1;
    unsigned char m2;
    unsigned char m3;
    int i;
    int j;
    int max;
    int n;
    DTEX *a;
    NJS_TEXLIST *q;
    int lim;
    int k;
    unsigned char *r;
    unsigned short at;

    m1 = 188;
    r = 0;
    m3 = 10;
    a = 0;
    max = 0;
    k = 0;
    q = 0;
    m2 = 211;
    n = g_demo_script->w4;
    /* D_009BA7C0, by way of the variable after it: only so does its address come first, as in the original */
    at = *(unsigned short *)((unsigned char *)&D_009BA7C8 - 8);
    lim = g_demo_time_a_frame;
    if (at >= n) {
        at = D_009BA7C0 = 0;
    }
    for (i = at; i < n; i++) {
        r = &g_demo_picture_flags[i];
        if (!(*r & 64)) {
            continue;
        }
        if (!(*r & m3)) {
            continue;
        }
        if (!(*r & 128)) {
            continue;
        }
        if (!(*r & 8)) {
            if (*r & 2) {
                *r |= 8;
            }
            continue;
        }
        a = &g_demo_pictures[i];
        q = &a->tl;
        if (q->textures) {
            njSetTexture(q);
            if (i == D_00363800) {
                k = D_009BA7B8;
            }
            max = q->nbTexture;
            for (j = k; j < max; j++) {
                if (frame_time_is_up(lim)) {
                    D_009BA7B8 = j;
                    return;
                }
                func_0019F390(j);
            }
        }
        D_00363800 = 0xFFFF;
        D_009BA7B8 = 0;
        multi_free_and_clear(&q->textures);
        q->nbTexture = 0;
        a->l8 = 0;
        D_009BABE0[i] = 1;
        if (*r & 2) {
            multi_free_and_clear(&g_demo_unpacked[i]);
            multi_free_and_clear(&g_demo_packed[i]);
            *r &= m2;
        }
        *r &= m1;
        *r &= 0x7F;
        if (frame_time_is_up(lim)) {
            return;
        }
    }
    D_009BA7C0 = 0;
}

/* the next picture to read, or -1 */
short demo_next_to_read(short max)
{
    int n;
    int i;

    i = D_003637F0;
    if (i > D_009BA7D0) {
        return -1;
    }
    n = g_demo_loads[i].w0;
    if (n == -1) {
        return -1;
    }
    if (g_demo_picture_flags[n] & 64) {
        D_003637F0++;
        return -1;
    }
    if (g_demo_packed[n] || g_demo_unpacked[n]) {
        return -1;
    }
    return n;
}

/* reads pictures ahead, as many as the frame allows */
extern short demo_next_to_read(short n);
extern void heap_multi_stat(void *pool, unsigned int *used, unsigned int *left);
void demo_script_unpack(TASK *t)
{
    short k;
    short n;
    unsigned int **q;
    unsigned int used;
    unsigned int left;

    if (!g_demo_script) {
        return;
    }
    n = g_demo_script->w4;
    for (;;) {
        k = demo_next_to_read(n);
        if (k < 0) {
            break;
        }
        q = (unsigned int **)&g_demo_packed[k];
        *q = (unsigned int *)file_part(0, k + 1);
        heap_multi_stat(g_demo_pool, &used, &left);
        if (**q > left) {
            *q = 0;
            break;
        }
        demo_picture_unpack(k);
    }
}

/* a picture is unpacked: frees the packed one */
void demo_picture_unpacked(void)
{
    int i;

    i = g_demo_unpacking;
    if (g_demo_picture_unpacking[i]) {
        if (g_demo_packed[i]) {
            syFreeMulti(g_demo_pool, g_demo_packed[i]);
            g_demo_packed[i] = 0;
        }
        g_demo_picture_unpacking[i] = 0;
        g_demo_picture_flags[i] |= 64;
        g_demo_picture_flags[i] &= 239;
        g_demo_unpacking = -1;
    }
    D_003637F0++;
}

/* starts unpacking picture i, or the first one read if -1 */
void demo_picture_unpack(short i)
{
    int j;
    int n;

    n = g_demo_script->w4;
    if (i < -1 || i >= n) {
        return;
    }
    if (unpack_is_done()) {
        if (g_demo_unpacking >= 0) {
            return;
        }
        if (i < 0) {
            for (j = 0; j < n; j++) {
                if (!g_demo_packed[j]) {
                    continue;
                }
                if (!g_demo_picture_reading[j]) {
                    i = j;
                    break;
                }
            }
            if (i < 0) {
                return;
            }
        }
        if (!g_demo_unpacked[i]) {
            g_demo_unpacked[i] = unpack_start(g_demo_packed[i], g_demo_time_a_frame, g_demo_pool, demo_picture_unpacked);
            if (g_demo_unpacked[i]) {
                g_demo_picture_unpacking[i] = 1;
                g_demo_picture_flags[i] |= 16;
                g_demo_unpacking = i;
            } else {
                g_demo_picture_unpacking[i] = 0;
                g_demo_picture_flags[i] &= 239;
                g_demo_unpacking = -1;
            }
        }
    }
}

/* opens the file of pictures and reads where each one is */
void *demo_file_open(char *name)
{
    int u36;
    void *buf;
    char *tbl;
    int n;
    int sz;
    int u16;
    int i;
    int *a;
    int *b;
    void *f;

    f = behind_file_open(name);
    sz = func_0019F560(2);
    buf = syMallocMulti(g_demo_pool, sz * 2048);
    if (buf) {
        syMemSet32(buf, 0, (sz * 2048) >> 5);
        gdFsRead(f, sz, buf);
    } else {
        return 0;
    }
    n = *(unsigned short *)buf;
    syFreeMulti(g_demo_pool, buf);
    buf = 0;
    sz = func_0019F560(n * 12 + 4);
    tbl = syMallocMulti(g_demo_pool, sz * 2048);
    if (tbl) {
        syMemSet32(tbl, 0, (sz * 2048) >> 5);
        gdFsSeek(f, 0, 1);
        gdFsRead(f, sz, tbl);
    } else {
        return 0;
    }
    a = (int *)(tbl + 8);
    b = (int *)(tbl + 12);
    for (i = 0; i < n; i++) {
        D_009BA7E0[i].l4 = a[i * 3];
        D_009BA7E0[i].l0 = b[i * 3];
    }
    syFreeMulti(g_demo_pool, tbl);
    tbl = 0;
    return f;
}

/* loads the unpacked pictures' textures, one at a time, as many as the frame allows */
void demo_textures_task(TASK *t)
{
    unsigned int lim = g_demo_time_a_frame;
    int i;
    DTEX *a;
    int n;
    int cur;

    cur = g_demo_loading;
    for (;;) {
        if (cur >= 0) {
            a = &g_demo_pictures[cur];
            n = a->tl.nbTexture;
            do {
                if (!!frame_time_is_up(lim)) {
                    return;
                }
                D_009BA7C8++;
            } while (D_009BA7C8 < n);
            g_demo_picture_flags[cur] &= 254;
            g_demo_picture_flags[cur] |= 32;
            g_demo_loading = -1;
            g_demo_load_at++;
        }
        D_009BA7C8 = 0;
        i = demo_next_to_load();
        g_demo_loading = i;
        if (i < 0) {
            return;
        }
        if (demo_texture_list_make(i) == 0) {
            return;
        }
        a = &g_demo_pictures[i];
        if ((a->l8 >> 12) - 1 == i) {
            demo_texture_list_fill(a);
        } else {
            g_demo_loading = -1;
            g_demo_picture_flags[i] |= 128;
            multi_free_and_clear(&g_demo_unpacked[i]);
            multi_free_and_clear(&a->tl.textures);
            g_demo_load_at++;
        }
        if (frame_time_is_up(lim)) {
            return;
        }
        cur = g_demo_loading;
    }
}

/* the next picture whose textures to load, or -1 */
short demo_next_to_load(void)
{
    int n;
    int i;

    i = g_demo_load_at;
    if (i > D_009BA7D0) {
        return -1;
    }
    n = g_demo_loads[i].w2;
    if (n == -1) {
        return -1;
    }
    if (g_demo_picture_flags[n] & 32) {
        g_demo_load_at++;
        return -1;
    }
    if (!g_demo_unpacked[n]) {
        if (D_009BABE0[n]) {
            g_demo_load_at++;
        }
        return -1;
    }
    if (g_demo_picture_unpacking[n]) {
        return -1;
    }
    if (g_demo_pictures[n].tl.textures) {
        g_demo_load_at++;
        return -1;
    }
    return n;
}

/* fills the texture list of picture a */
void demo_texture_list_fill(DTEX *a)
{
    void *tex;
    int n;

    n = (a->l8 >> 12) - 1;
    tex = a->tl.textures;
    demo_texture_tiles(g_demo_unpacked[n], tex);
}

/* one texture for each tile of pic.
 * SNK's mistake: the list keeps the address of info, which is gone when this returns, and the tiles
 * may be loaded in later frames, if this one has no time left. The board got away with it; on a PC
 * the stack below has been used by then. In the port, info stays. */
void demo_texture_tiles(DPIC *pic, NJS_TEXNAME *tex)
{
    unsigned short bpp = 2;
    int attr = 0x40800000;
    NJS_TEXINFO info[256];
    DPIC *p = 0;
    int type;
    unsigned int base;
    int off;
    int i;
    int n;
    int size;
    int w;
    int h;
    char *q = 0;

    p = pic;
    n = p->b20 * p->b21;
    w = p->w16;
    h = p->w18;
    size = w * h * bpp;
    base = p->l4;
    off = p->l12;
    type = p->b24 | 256;
    q = (char *)p + off;
    for (i = 0; i < n; i++) {
        njSetTextureInfo(&info[i], q, type, w, h);
        njSetTextureName(&tex[i], &info[i], base + i, attr);
        q += size;
    }
    p = 0;
}

/* starts the task that waits for the demo to be read */
void demo_clear_start(void)
{
    CLEARW *w;

    w = task_start(demo_clear_task, "DMO_CLEAR_TASK", 250, 6, 0)->work;
    w->w2 = 0;
    w->b4 = 1;
    w->w0 = 0;
    g_demo_clear_step = 1;
}

/* makes the texture list of picture i */
char demo_texture_list_make(unsigned short i)
{
    DPIC *pic;
    DTEX *a;
    NJS_TEXLIST *q;
    void *p;
    int sz = 12;
    int n;

    if (g_demo_picture_unpacking[i]) {
        return 0;
    }
    a = &g_demo_pictures[i];
    q = &a->tl;
    if (!q->textures) {
        pic = g_demo_unpacked[i];
        n = pic->b20 * pic->b21;
        sz *= n;
        p = syMallocMulti(g_demo_pool, (sz + 31) & ~31);
        if (p) {
            q->textures = p;
            q->nbTexture = n;
            a->l8 = pic->l4;
            return 1;
        } else {
            return 0;
        }
    } else {
        if (!a->l8) {
            return 0;
        } else {
            return 1;
        }
    }
}

void *demo_picture_data(unsigned short i)
{
    return g_demo_unpacked[i];
}

/* frees the demo's memory and clears the player */
void demo_free(void)
{
    free_and_clear(&g_demo_pool_memory);
    unpack_stop();
    demo_player_clear();
    g_demo_file_open = 0;
    demo_slots_clear();
}

void demo_script_unpack(TASK *t);

/* the script is unpacked: starts the tasks that read the pictures and load their textures */
void demo_tasks_start(void)
{
    multi_free_and_clear(&g_demo_script_packed);
    unpack_stop();
    demo_loads_find((char *)g_demo_script);
    behind_pool_set(g_demo_pool);
    g_demo_tasks[78] = task_start(demo_script_unpack, "DEMO_BEHIND_READ", 254, 0, 0);
    g_demo_tasks[79] = task_start(demo_textures_task, "DEMO_BEHIND_VTRANS", 253, 0, 0);
    if (D_003DD830[g_demo_kind]) {
        g_demo_file = demo_file_open(D_003637A0[g_demo_kind]);
    }
}

/* whether the frame has used up lim */
int frame_time_is_up(int lim)
{
    unsigned int now;
    unsigned int d;
    unsigned int t0;

    t0 = g_frame_start;
    now = syTmrGetCount();
    d = syTmrDiffCount(t0, now);
    if (d >= lim) {
        return -1;
    } else {
        return 0;
    }
}

/* frees all of picture i */
void demo_picture_free(unsigned short i)
{
    DTEX *a;
    NJS_TEXLIST *q;

    if (i >= 128) {
        return;
    }
    a = &g_demo_pictures[i];
    q = &a->tl;
    if (q->textures) {
        njReleaseTexture(q);
        multi_free_and_clear(&q->textures);
    }
    g_demo_picture_flags[i] &= 223;
    if (a) {
        a->l8 = 0;
    }
    multi_free_and_clear(&g_demo_unpacked[i]);
    multi_free_and_clear(&g_demo_packed[i]);
    g_demo_picture_reading[i] = 0;
    g_demo_picture_unpacking[i] = 0;
    g_demo_picture_flags[i] = 0;
}

/* "DMO_CLEAR_TASK": stops the reading and frees the demo, over as many frames as it takes */
void demo_clear_task(TASK *t)
{
    int i;
    int j;
    int n;
    int lim = g_demo_time_a_frame;
    CLEARW *w = t->work;

    switch (w->b4) {
    case 1:
        unpack_cancel();
        nuLoadTextureReqStop();
        if (g_demo_reading) {
            behind_close(&g_demo_file_open);
        }
        if (D_003DD830[g_demo_kind]) {
            behind_close(&g_demo_file);
        }
        w->b4 = 2;
        g_demo_clear_step = 2;
        if (frame_time_is_up(lim)) {
            return;
        }
    case 2:
        multi_free_and_clear(&g_demo_script_packed);
        if (g_demo_script) {
            if (behind_memory() == g_demo_script && behind_is_done() != 1) {
                behind_stop();
                multi_free_and_clear((void **)&g_demo_script);
                break;
            }
            if (g_demo_script->l20) {
                fonts_free();
                D_009BD514 = 0;
            }
            w->w0 = g_demo_script->w4;
            multi_free_and_clear((void **)&g_demo_loads);
            multi_free_and_clear((void **)&g_demo_script);
        } else {
            break;
        }
        w->b4 = 3;
        g_demo_clear_step = 3;
        if (frame_time_is_up(lim)) {
            return;
        }
    case 3:
        j = w->w2;
        n = w->w0;
        for (i = j; i < n; i++) {
            demo_picture_free(i);
            if (frame_time_is_up(lim)) {
                w->w2 = i + 1;
                return;
            }
        }
        w->b4 = 4;
        g_demo_clear_step = 4;
    default:
        break;
    }
    if (g_demo_pool_memory) {
        syMallocMultiDelete(g_demo_pool);
        syFree(g_demo_pool_memory);
        g_demo_pool_memory = 0;
    }
    if (demo_has_choice(g_demo_kind)) {
        D_009BD514 = 0;
        fonts_free();
    }
    if (demo_has_staff_roll(g_demo_kind)) {
        sound_tables_free(3);
    }
    g_demo_unpacking = -1;
    g_demo_reading = 0;
    g_demo_loading = -1;
    g_demo_file_open = 0;
    D_003637E8 = -1;
    w->b4 = 5;
    g_demo_clear_step = 5;
    task_end(t);
    behind_pool_none();
}

void demo_state_clear(void)
{
    g_demo_clear_step = 0;
}

char demo_state(void)
{
    return g_demo_clear_step;
}

/* the name of the demo's music */
char *demo_music_name(char kind, char no)
{
    unsigned int i;

    if (demo_has_music(kind)) {
        for (i = 0; i < sizeof g_demo_musics / sizeof g_demo_musics[0]; i++) {
            if (g_demo_musics[i].b4 == kind && g_demo_musics[i].b5 == no) {
                return g_demo_musics[i].name;
            }
        }
    } else {
        for (i = 0; i < sizeof g_demo_musics / sizeof g_demo_musics[0]; i++) {
            if (g_demo_musics[i].b4 == kind) {
                return g_demo_musics[i].name;
            }
        }
    }
    return 0;
}

/* where in the script loading stopped: for lack of room, or at the end */
char *demo_loading_stopped_at(void)
{
    if (D_009BA798) {
        return D_009BA7A0;
    }
    if (g_demo_loads[g_demo_load_at].w2 == -1) {
        return D_009BA7A0;
    } else {
        return 0;
    }
}

void demo_kind_set(short kind)
{
    g_demo_kind = kind;
}
