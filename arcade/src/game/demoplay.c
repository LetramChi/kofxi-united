/* demoplay.c - the player of the scripted demos (opening, how to play, staff roll, middle and
 * boss scenes, endings, logo): reads a demo's script (dmo*.lz) and its pictures (dmo*.dmx) in
 * the background, a little each frame, and runs its objects
 * @base 8C0D77A4 */
#include "kofxi.h"

typedef struct {
    long unk[4];
    void *work;                 /* 16 */
} TASK;

/* an object of the demo, as far as its script commands read it */
typedef struct {
    TASK *t0;                   /* 0: its task */
    long l4;                    /* 4: its data */
    short *p8;                  /* 8: the script's start */
    short *p12;                 /* 12: where the script is */
    long *l16;                  /* 16: the scripts' offsets */
    long l20;                   /* 20 */
    unsigned char b24;
    unsigned char b25;          /* 25: its slot */
    char unk26[2];
    unsigned long l28;          /* 28: its number, from bit 12 */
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
    long l176;                  /* 176 */
    unsigned short w180;        /* 180: frames left to wait */
    char unk182[2];
    long l184;                  /* 184: flags; 4 ends the frame's commands, 64 */
    unsigned char b188;         /* 188: the kind of demo */
    unsigned char b189;         /* 189: which one */
    char b190;                  /* 190: its sound */
    char unk191;
    char b192;                  /* 192: a box */
    char unk193[3];
    long l196;                  /* 196: its colour */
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
    long l0;
    unsigned short w4;          /* 4: its pictures */
    unsigned short w6;          /* 6: the size of a picture's name */
    long l8;                    /* 8: where the names start */
    long l12;                   /* 12: where the script starts */
    long l16;
    long l20;                   /* 20: it has text */
} DEMOHEAD;

/* the script's nth picture to read (w0) and to load as textures (w2), -1 at the end */
typedef struct {
    short w0;
    short w2;
} LOADPAIR;

/* Ninja's NJS_TEXLIST */
typedef struct {
    void *textures;
    long nbTexture;
} NJS_TEXLIST;

/* a picture's textures */
typedef struct {
    NJS_TEXLIST tl;
    unsigned long l8;           /* 8: its number, from bit 12 */
} DTEX;

/* where a picture is in the demo's file */
typedef struct {
    long l0;                    /* 0: its size */
    long l4;                    /* 4: where it starts */
} DPOS;

/* the head of an unpacked picture: its tiles, a grid of b20 by b21 */
typedef struct {
    long l0;
    long l4;                    /* 4: the global index of its first texture */
    long l8;
    long l12;                   /* 12: where the tiles start */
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
    unsigned long attr;
    unsigned long texaddr;
} NJS_TEXNAME;

typedef struct {
    long l0;                    /* 0: Type */
    long l4;
    long l8;
    long l12;                   /* 12: nWidth */
    long l16;                   /* 16: nHeight */
} NJS_TEXSURFACE;

typedef struct {
    void *texaddr;
    NJS_TEXSURFACE texsurface;
    char unk24[12];
} NJS_TEXINFO;

typedef struct {
    long l0;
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
extern unsigned char g_language;
extern void *g_8C35BE90;
extern TASK *g_demo_tasks[80];
extern unsigned long g_frame_start;

/* what each kind of demo has: 1 its pictures in a file, 2 staff roll, 8 a choice of number */
const char g_8C1123D0[13] = { 0, 0, 0, 8, 11, 11, 11, 15, 0, 0, 0, 0, 1 };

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
const long g_8C112458[15] = {
    9500000, 10000000, 9500000, 9500000, 9500000,
    9500000, 9500000, 9500000, 5000000, 5000000,
    9000000, 9000000, 9000000, 9000000, 9000000
};

/* whether each kind reads its pictures from one file */
const char g_8C112494[15] = { 1, 0, 1, 1, 1, 1, 1, 0, 1, 1, 0, 1, 0, 0, 0 };

/* each kind's file of pictures */
char *g_8C1315F8[14] = {
    "dmoOpening_00.dmx", "", "dmoStaffRoll_02.dmx", "dmoMiddle_03.dmx", "dmoMiddleBoss_04.dmx",
    "dmoBossBefore_05.dmx", "dmoBossAfter_06.dmx", "", "dmoCoinIn.dmx", "dmoCoinIn.dmx",
    "", "dmoLogo.dmx", "", ""
};

/* the script of each demo */
const DEMOFILE g_demo_scripts[93] = {
    { "dmoOpening_00_00.lz", 0, 0 },
    { "dmoHowToPlay_01_00.lz", 1, 0 },
    { "dmoStaffRoll_02_00.lz", 2, 0 },
    { "dmoMiddle_03_00.lz", 3, 0 },
    { "dmoMiddleBoss_04_00.lz", 4, 0 },
    { "dmoMiddleBoss_04_01.lz", 4, 1 },
    { "dmoMiddleBoss_04_02.lz", 4, 2 },
    { "dmoMiddleBoss_04_03.lz", 4, 3 },
    { "dmoMiddleBoss_04_04.lz", 4, 4 },
    { "dmoMiddleBoss_04_05.lz", 4, 5 },
    { "dmoMiddleBoss_04_06.lz", 4, 6 },
    { "dmoMiddleBoss_04_07.lz", 4, 7 },
    { "dmoMiddleBoss_04_08.lz", 4, 8 },
    { "dmoMiddleBoss_04_09.lz", 4, 9 },
    { "dmoMiddleBoss_04_10.lz", 4, 10 },
    { "dmoMiddleBoss_04_11.lz", 4, 19 },
    { "dmoMiddleBoss_04_12.lz", 4, 20 },
    { "dmoMiddleBoss_04_13.lz", 4, 18 },
    { "dmoMiddleBoss_04_11.lz", 4, 11 },
    { "dmoMiddleBoss_04_11.lz", 4, 12 },
    { "dmoMiddleBoss_04_16.lz", 4, 13 },
    { "dmoMiddleBoss_04_11.lz", 4, 14 },
    { "dmoMiddleBoss_04_11.lz", 4, 15 },
    { "dmoMiddleBoss_04_11.lz", 4, 16 },
    { "dmoMiddleBoss_04_11.lz", 4, 17 },
    { "dmoBossBefore_05_00.lz", 5, 0 },
    { "dmoBossBefore_05_01.lz", 5, 1 },
    { "dmoBossBefore_05_02.lz", 5, 2 },
    { "dmoBossBefore_05_03.lz", 5, 3 },
    { "dmoBossBefore_05_04.lz", 5, 4 },
    { "dmoBossBefore_05_05.lz", 5, 5 },
    { "dmoBossBefore_05_06.lz", 5, 6 },
    { "dmoBossBefore_05_07.lz", 5, 7 },
    { "dmoBossBefore_05_08.lz", 5, 8 },
    { "dmoBossBefore_05_09.lz", 5, 9 },
    { "dmoBossBefore_05_10.lz", 5, 10 },
    { "dmoBossBefore_05_11.lz", 5, 19 },
    { "dmoBossBefore_05_12.lz", 5, 20 },
    { "dmoBossBefore_05_13.lz", 5, 18 },
    { "dmoBossBefore_05_11.lz", 5, 11 },
    { "dmoBossBefore_05_11.lz", 5, 12 },
    { "dmoBossBefore_05_16.lz", 5, 13 },
    { "dmoBossBefore_05_11.lz", 5, 14 },
    { "dmoBossBefore_05_11.lz", 5, 15 },
    { "dmoBossBefore_05_11.lz", 5, 16 },
    { "dmoBossBefore_05_11.lz", 5, 17 },
    { "dmoBossAfter_06_00.lz", 6, 0 },
    { "dmoBossAfter_06_01.lz", 6, 1 },
    { "dmoBossAfter_06_02.lz", 6, 2 },
    { "dmoBossAfter_06_03.lz", 6, 3 },
    { "dmoBossAfter_06_04.lz", 6, 4 },
    { "dmoBossAfter_06_05.lz", 6, 5 },
    { "dmoBossAfter_06_06.lz", 6, 6 },
    { "dmoBossAfter_06_07.lz", 6, 7 },
    { "dmoBossAfter_06_08.lz", 6, 8 },
    { "dmoBossAfter_06_09.lz", 6, 9 },
    { "dmoBossAfter_06_10.lz", 6, 10 },
    { "dmoBossAfter_06_11.lz", 6, 19 },
    { "dmoBossAfter_06_12.lz", 6, 20 },
    { "dmoBossAfter_06_13.lz", 6, 18 },
    { "dmoBossAfter_06_11.lz", 6, 11 },
    { "dmoBossAfter_06_11.lz", 6, 12 },
    { "dmoBossAfter_06_16.lz", 6, 13 },
    { "dmoBossAfter_06_11.lz", 6, 14 },
    { "dmoBossAfter_06_11.lz", 6, 15 },
    { "dmoBossAfter_06_11.lz", 6, 16 },
    { "dmoBossAfter_06_11.lz", 6, 17 },
    { "dmoEnding_07_00.lz", 7, 0 },
    { "dmoEnding_07_01.lz", 7, 1 },
    { "dmoEnding_07_02.lz", 7, 2 },
    { "dmoEnding_07_03.lz", 7, 3 },
    { "dmoEnding_07_04.lz", 7, 4 },
    { "dmoEnding_07_05.lz", 7, 5 },
    { "dmoEnding_07_06.lz", 7, 6 },
    { "dmoEnding_07_07.lz", 7, 7 },
    { "dmoEnding_07_08.lz", 7, 8 },
    { "dmoEnding_07_09.lz", 7, 9 },
    { "dmoEnding_07_10.lz", 7, 10 },
    { "dmoEnding_07_11.lz", 7, 19 },
    { "dmoEnding_07_12.lz", 7, 20 },
    { "dmoEnding_07_13.lz", 7, 18 },
    { "dmoEnding_07_16.lz", 7, 13 },
    { "dmoCoinIn_08_00.lz", 8, 0 },
    { "dmoCoinIn_09_00.lz", 9, 0 },
    { "dmoLocation_10_00.lz", 10, 0 },
    { "dmoLogo_o.lz", 11, 0 },
    { "dmoLogo_o.lz", 11, 1 },
    { "dmoBonus_14.lz", 12, 11 },
    { "dmoBonus_15.lz", 12, 12 },
    { "dmoBonus_17.lz", 12, 14 },
    { "dmoBonus_18.lz", 12, 15 },
    { "dmoWarning.lz", 13, 0 },
    { "dmoRating.lz", 14, 0 },
};

void *g_demo_packed[128] = { 0 };         /* each picture, packed */
void *g_demo_unpacked[128] = { 0 };         /* and its unpacker */
void *g_demo_pool_memory = 0;                  /* the pool's memory */
short g_demo_unpacking = -1;                 /* the picture being unpacked */
char g_demo_reading = 0;                   /* one is being read */
short g_demo_loading = -1;
short g_8C131A3A = -1;                 /* the one being read */
void *g_demo_file = 0;                  /* the file of pictures */
long g_8C131A40 = 0;
char *g_8C131A44 = 0;
void *g_demo_script_packed = 0;                  /* the script, packed */
short g_8C131A4C = -1;
short g_demo_load_at = -1;
LOADPAIR *g_demo_loads = 0;
unsigned short g_8C131A54 = 0xFFFF;
unsigned short g_8C131A56 = 0;
unsigned short g_8C131A58 = 0;
unsigned short g_8C131A5A = 0;         /* the texture being loaded */

void *syMallocMulti(void *pool, unsigned long size);
TASK *task_start(void (*func)(TASK *t), const char *name, long prio, long size, TASK *parent);
void *syReallocMulti(void *pool, void *p, long size);
unsigned long syTmrGetCount(void);
unsigned long syTmrDiffCount(unsigned long a, unsigned long b);
void nuLoadTextureReqStop(void);
void njReleaseTexture(void *tl);
void njSetTextureInfo(NJS_TEXINFO *info, void *tex, long type, long w, long h);
void njSetTextureName(NJS_TEXNAME *name, void *addr, unsigned long index, unsigned long attr);
unsigned long njCalcTexture(long flag);
unsigned long njCalcTextureSize2(TEXSIZE *s);
long njCheckAttrGlobalIndex(NJS_TEXLIST *tl, long n, long *a, long *b);
long njEntryTextureManageNum(NJS_TEXLIST *tl, long n, long a, long b, TEXSIZE *s, void **man);
long njLoadTextureManageNum(void *man, void *tex);
void njReleaseTextureManageNum(void *man);
void free_and_clear(void **pp);
void demo_slots_clear(void);
void behind_close(void **p);
void *behind_memory(void);
void behind_stop(void);
void behind_pool_none(void);
void unpack_cancel(void);
void fonts_free(void);
void sound_tables_free(long n);
void task_end(TASK *t);
void syMallocMultiDelete(void *pool);
void syFree(void *p);
char behind_is_done(void);
void syFreeMulti(void *pool, void *p);
void syMallocMultiCreate(void *pool, void *mem, long size);
void *syMalloc(unsigned long size);
void syMemSet(void *p, long c, long n);
void syMemSet2(void *p, long c, long n);
void syMemSet4(void *p, long c, long n);
void syMemSet32(void *p, long c, long n);
long syTmrMicroToCount(long us);
long gdFsRead(void *f, long sectors, void *buf);
long gdFsSeek(void *f, long pos, long whence);
long gdFsTell(void *f);
void njSetTexture(void *tl);
void njReleaseTextureNum(long n);
void demo_object_winner_kind(DOBJ *o);
void file_slots_clear(void);
void sound_tables_load(char *a, char *name, long b);
void behind_pool_set(void *pool);
void *behind_read(char *name, long a, long b);
void *behind_open(char *name, void **p);
char behind_status(void **p);
void *behind_read_sectors(void **f, long skip, long n);
void *behind_file_open(char *name);
void unpack_stop(void);
char unpack_is_done(void);
void *unpack_start_pool(void *p, long a, void *pool, void (*func)(void));

char demo_has_staff_roll(unsigned char kind);
char demo_has_choice(unsigned char kind);
long demo_loads_count(char *p);
void demo_loads_fill(char *p, long off);
void demo_picture_unpack(short i);
void *demo_picture_read(void **f, DPOS *e);
char *demo_picture_name(short i);
char frame_time_is_up(long t);
short demo_picture_was_read(short i, long c);
char *demo_music_name(char kind, char no);
short demo_next_to_load(void);
void demo_texture_list_fill(DTEX *a);
void demo_texture_tiles(DPIC *pic, NJS_TEXNAME *tex);
char demo_texture_list_make(unsigned short i);
long demo_texture_load(NJS_TEXLIST *tl, long n);
void demo_clear_task(TASK *t);

/* the file's variables, in the order they have in RAM (8C3697A4-8C369DE4) */
unsigned char g_demo_picture_flags[128];          /* each picture's flags */
char g_demo_picture_reading[128];                   /* the picture is being read */
long g_demo_pool[12];                    /* the demo's memory pool */
short g_demo_kind;                       /* the kind of demo */
char g_demo_picture_unpacking[128];                   /* the picture is being unpacked */
char g_demo_clear_step;                        /* the step of "DMO_CLEAR_TASK" */
void *g_demo_file_open;
char g_8C36995C[128];
DPOS g_8C3699DC[128];
long g_demo_time_a_frame;                        /* the time a frame's work may take */
short g_8C369DE0;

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
    return g_8C1123D0[kind] & 1;
}

char demo_has_staff_roll(unsigned char kind)
{
    return g_8C1123D0[kind] & 2;
}

char demo_has_music(unsigned char kind)
{
    return g_8C1123D0[kind] & 4;
}

char demo_has_choice(unsigned char kind)
{
    return g_8C1123D0[kind] & 8;
}

/* finds which pictures the script loads and when */
void demo_loads_find(char *p)
{
    long off;

    off = 0;
    off = demo_loads_count(p);
    demo_loads_fill(p, off);
}

/* counts the script's loads and frees and makes the table for them */
long demo_loads_count(char *a)
{
    char *p = 0;
    long c = 0;
    long n = 0;
    long m = 0;
    long k = 0;
    long off = 0;

    p = a;
    p += 12;
    off = *(long *)p;
    p = a;
    p = (char *)((long)p + off);
    n = 0;
    m = 0;
    do {
        c = *p;
        if ((c == 9 || c == 10) && !g_8C131A44) {
            g_8C131A44 = p;
        }
        if (c == 21) {
            n++;
        } else if (c == 24) {
            m++;
        }
        if (c == 9 || c == 28) {
            p += 2;
        } else {
            p += 4;
        }
    } while (c != 11);
    if (n > m) {
        k = n;
    } else {
        k = m;
    }
    g_demo_loads = syMallocMulti(g_demo_pool, (k + 1) * 4);
    syMemSet2(g_demo_loads, 0xFFFF, (k + 1) * sizeof(LOADPAIR) / 2);
    g_8C369DE0 = k;
    return off;
}

/* fills the table */
void demo_loads_fill(char *a, long off)
{
    char *p = 0;
    long c = 0;
    long n = 0;
    long m = 0;
    long x = 0;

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
    g_8C131A4C = 0;
    g_demo_load_at = 0;
}

/* clears the player */
void demo_player_clear(void)
{
    long x = 0;

    g_demo_file = 0;
    g_demo_time_a_frame = syTmrMicroToCount(13200);
    g_8C131A3A = -1;
    g_demo_unpacking = -1;
    g_demo_script = 0;
    g_8C131A40 = 0;
    g_8C131A44 = 0;
    syMemSet(g_demo_picture_reading, 0, 128);
    syMemSet(g_demo_picture_unpacking, 0, 128);
    syMemSet(g_demo_picture_flags, 0, 128);
    syMemSet(g_8C36995C, 0, 128);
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
    unsigned long i;
    long kind = -1;
    long no = -1;
    char *name = 0;
    char *x = 0;

    kind = o->b188;
    if (demo_has_picture_file(kind)) {
        demo_object_winner_kind(o);
        no = o->b189;
        for (i = 0; i < sizeof g_demo_scripts / sizeof g_demo_scripts[0]; i++) {
            if (g_demo_scripts[i].b4 == kind && g_demo_scripts[i].b5 == no) {
                name = g_demo_scripts[i].name;
                break;
            }
        }
    } else {
        for (i = 0; i < sizeof g_demo_scripts / sizeof g_demo_scripts[0]; i++) {
            if (g_demo_scripts[i].b4 == kind) {
                if (g_demo_scripts[i].b4 == 11) {
                    switch (g_language) {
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
    g_demo_pool_memory = syMalloc((g_8C112458[kind] + 31) & ~31);
    if (!g_demo_pool_memory) {
        return;
    }
    syMallocMultiCreate(g_demo_pool, g_demo_pool_memory, (g_8C112458[kind] + 31) & ~31);
    if (demo_has_staff_roll(kind)) {
        x = demo_music_name(kind, no);
        file_slots_clear();
        sound_tables_load("", x, 3);
    }
    behind_pool_set(g_demo_pool);
    g_demo_script_packed = behind_read(name, 254, 13200);
}

/* whether the script is read */
long demo_is_read(void)
{
    if (!g_demo_script_packed) {
        return 0;
    } else {
        return 1;
    }
}

/* unpacks the script */
void demo_script_unpack(void)
{
    unpack_stop();
    g_demo_script = unpack_start_pool(g_demo_script_packed, 13200, g_demo_pool, 0);
}

/* frees the pictures the script no longer wants, as many as the frame allows */
void demo_pictures_free(void)
{
    unsigned char m1 = 188;
    unsigned char m2 = 211;
    unsigned char m3 = 10;
    long i;
    long j;
    long max = 0;
    long n = g_demo_script->w4;
    DTEX *a = 0;
    NJS_TEXLIST *q = 0;
    long lim = g_demo_time_a_frame;
    long k = 0;
    unsigned char *r = 0;

    if (g_8C131A58 >= n) {
        g_8C131A58 = 0;
    }
    for (i = g_8C131A58; i < n; i++) {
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
            if (i == g_8C131A54) {
                k = g_8C131A56;
            }
            max = q->nbTexture;
            for (j = k; j < max; j++) {
                if (frame_time_is_up(lim)) {
                    g_8C131A56 = j;
                    return;
                }
                njReleaseTextureNum(j);
            }
        }
        g_8C131A54 = 0xFFFF;
        g_8C131A56 = 0;
        multi_free_and_clear(&q->textures);
        q->nbTexture = 0;
        a->l8 = 0;
        g_8C36995C[i] = 1;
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
    g_8C131A58 = 0;
}

/* the next picture to read, or -1 */
short demo_next_to_read(short max)
{
    long n;
    long i;

    i = g_8C131A4C;
    if (i > g_8C369DE0) {
        return -1;
    }
    n = g_demo_loads[i].w0;
    if (n == -1) {
        return -1;
    }
    if (g_demo_picture_flags[n] & 64) {
        g_8C131A4C++;
        return -1;
    }
    if (g_demo_packed[n] || g_demo_unpacked[n]) {
        return -1;
    }
    return n;
}

/* reads pictures ahead, as many as the frame allows */
void demo_read_task(TASK *t)
{
    long lim = g_demo_time_a_frame;
    long c;
    long i;
    long n = 0;
    char *p = 0;

    if (!g_demo_script) {
        return;
    }
    n = g_demo_script->w4;
    for (;;) {
        if (g_demo_reading) {
            i = g_8C131A3A;
            while (!(c = behind_status(&g_demo_file_open))) {
                if (frame_time_is_up(lim)) {
                    return;
                }
            }
            if (!demo_picture_was_read(i, c)) {
                return;
            }
            if (g_demo_unpacking >= 0) {
                return;
            }
        }
        i = demo_next_to_read(n);
        if (i >= 0) {
            if (g_8C112494[g_demo_kind]) {
                g_demo_packed[i] = demo_picture_read(&g_demo_file, &g_8C3699DC[i]);
                g_demo_file_open = g_demo_file;
            } else {
                p = demo_picture_name(i);
                do {
                    if (frame_time_is_up(lim)) {
                        return;
                    }
                    g_demo_packed[i] = behind_open(p, &g_demo_file_open);
                } while (!g_demo_packed[i]);
            }
            if (g_demo_packed[i]) {
                g_demo_picture_reading[i] = 1;
            } else {
                g_demo_picture_reading[i] = 0;
            }
            g_demo_reading = g_demo_picture_reading[i];
            if (g_demo_reading) {
                g_8C131A3A = i;
            }
            p = 0;
        } else {
            g_8C131A3A = -1;
            demo_picture_unpack(-1);
            return;
        }
        if (frame_time_is_up(lim)) {
            return;
        }
    }
}

/* a picture is unpacked: frees the packed one */
void demo_picture_unpacked(void)
{
    long i;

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
    g_8C131A4C++;
}

/* starts unpacking picture i, or the first one read if -1 */
void demo_picture_unpack(short i)
{
    long j;
    long n;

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
            g_demo_unpacked[i] = unpack_start_pool(g_demo_packed[i], g_demo_time_a_frame, g_demo_pool, demo_picture_unpacked);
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
    long u36;
    void *buf;
    char *tbl;
    long n;
    long sz;
    long u16;
    long i;
    long *a;
    long *b;
    void *f;

    f = behind_file_open(name);
    sz = 1;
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
    sz = (n * 12 + 2051) >> 11;
    tbl = syMallocMulti(g_demo_pool, sz * 2048);
    if (tbl) {
        syMemSet32(tbl, 0, (sz * 2048) >> 5);
        gdFsSeek(f, 0, 0);
        gdFsRead(f, sz, tbl);
    } else {
        return 0;
    }
    a = (long *)(tbl + 8);
    b = (long *)(tbl + 12);
    for (i = 0; i < n; i++) {
        g_8C3699DC[i].l4 = a[i * 3];
        g_8C3699DC[i].l0 = b[i * 3];
    }
    syFreeMulti(g_demo_pool, tbl);
    tbl = 0;
    return f;
}

/* starts reading the picture at e from the file */
void *demo_picture_read(void **f, DPOS *e)
{
    unsigned long len;
    unsigned long pos;
    unsigned long cur;
    void *r;

    if (*f) {
        len = (unsigned long)(e->l0 + 2047) >> 11;
        pos = (unsigned long)(e->l4 + 2047) >> 11;
        cur = gdFsTell(*f);
        r = behind_read_sectors(f, pos - cur, len);
        if (r) {
            return r;
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

/* the name of picture i in the script */
char *demo_picture_name(short i)
{
    char *p = 0;
    char *r = 0;

    p = (char *)g_demo_script + g_demo_script->l8 + (g_demo_script->w6 + 4) * i;
    r = p + 4;
    p = 0;
    return r;
}

/* loads the unpacked pictures' textures, one at a time, as many as the frame allows */
void demo_textures_task(TASK *t)
{
    long lim = g_demo_time_a_frame;
    long i;
    long r;
    DTEX *a;
    NJS_TEXLIST *q;
    void *tex;
    long n;
    long cur;

    cur = g_demo_loading;
    for (;;) {
        if (cur >= 0) {
            a = &g_demo_pictures[cur];
            q = &a->tl;
            tex = q->textures;
            n = q->nbTexture;
            do {
                if (frame_time_is_up(lim)) {
                    return;
                }
                r = demo_texture_load(q, g_8C131A5A);
                if (r == -10) {
                    g_8C131A40 = 1;
                    return;
                }
                if (r == -1) {
                    nuLoadTextureReqStop();
                    njReleaseTexture(q);
                    if (tex) {
                        syFreeMulti(g_demo_pool, tex);
                        tex = 0;
                        q->textures = 0;
                    }
                    g_demo_load_at++;
                    g_demo_loading = -1;
                    return;
                }
            } while (++g_8C131A5A < n);
            g_demo_unpacked[cur] = syReallocMulti(g_demo_pool, g_demo_unpacked[cur], 48);
            g_demo_picture_flags[cur] &= 254;
            g_demo_picture_flags[cur] |= 32;
            g_demo_loading = -1;
            g_demo_load_at++;
        }
        g_8C131A5A = 0;
        i = demo_next_to_load();
        g_demo_loading = i;
        if (i < 0) {
            return;
        }
        if (!demo_texture_list_make(i)) {
            return;
        }
        a = &g_demo_pictures[i];
        if ((a->l8 >> 12) - 1 == i) {
            demo_texture_list_fill(a);
        } else {
            g_demo_loading = -1;
            q = &a->tl;
            g_demo_picture_flags[i] |= 128;
            multi_free_and_clear(&g_demo_unpacked[i]);
            multi_free_and_clear(&q->textures);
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
    long n;
    long i;

    i = g_demo_load_at;
    if (i > g_8C369DE0) {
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
        if (g_8C36995C[n]) {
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
    long n;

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
    long attr = 0x40800000;
#ifdef KOFXI_PORT
    extern unsigned long port_infos[256 * 9];
    NJS_TEXINFO *info = (NJS_TEXINFO *)port_infos;
#else
    NJS_TEXINFO info[256];
#endif
    DPIC *p = 0;
    long type;
    unsigned long base;
    long off;
    long i;
    long n;
    long size;
    long w;
    long h;
    char *q = 0;

    p = pic;
    n = p->b20 * p->b21;
    w = p->w16;
    h = p->w18;
    size = bpp * w * h;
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

/* memory for the texture list of pic */
void *demo_texture_memory(DPIC *pic)
{
    void *r;
    long n;
    long sz = 12;

    n = pic->b20 * pic->b21;
    r = syMallocMulti(g_demo_pool, (n * sz + 31) & ~31);
    return r;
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
    long sz = 12;
    long n;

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

/* loads texture n of tl: 1 done, -1 failed, -10 no room */
long demo_texture_load(NJS_TEXLIST *tl, long n)
{
    long r;
    long x;
    long y;
    TEXSIZE s;
    void *addr;
    void *man;
    NJS_TEXINFO *info;
    NJS_TEXSURFACE *surf;
    unsigned long room;

    room = njCalcTexture(1);
    if (!tl->textures) {
        return -1;
    }
    info = ((NJS_TEXNAME *)tl->textures)[n].filename;
    surf = &info->texsurface;
    s.w4 = surf->l12;
    s.w6 = surf->l16;
    s.l0 = surf->l0;
    addr = info->texaddr;
    if (njCalcTextureSize2(&s) + 10 > room) {
        return -10;
    }
    r = njCheckAttrGlobalIndex(tl, n, &x, &y);
    if (r) {
        return r;
    }
    r = njEntryTextureManageNum(tl, n, x, y, &s, &man);
    if (r) {
        return r;
    }
    if (njLoadTextureManageNum(man, addr) < 0) {
        njReleaseTextureManageNum(man);
        return -1;
    }
    return 1;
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

long demo_file_is_read(void)
{
    if (behind_is_done() == 1) {
        return 1;
    } else {
        return 0;
    }
}

/* the script is unpacked: starts the tasks that read the pictures and load their textures */
void demo_tasks_start(void)
{
    multi_free_and_clear(&g_demo_script_packed);
    unpack_stop();
    demo_loads_find((char *)g_demo_script);
    behind_pool_set(g_demo_pool);
    g_demo_tasks[78] = task_start(demo_read_task, "DEMO_BEHIND_READ", 254, 0, 0);
    g_demo_tasks[79] = task_start(demo_textures_task, "DEMO_BEHIND_VTRANS", 253, 0, 0);
    if (g_8C112494[g_demo_kind]) {
        g_demo_file = demo_file_open(g_8C1315F8[g_demo_kind]);
    }
}

/* whether the frame has used up lim */
char frame_time_is_up(long lim)
{
    unsigned long now;
    unsigned long d;
    unsigned long t0;

    t0 = g_frame_start;
    now = syTmrGetCount();
    d = syTmrDiffCount(t0, now);
    if (d >= lim) {
        return -1;
    } else {
        return 0;
    }
}

/* picture i is read (c 1) or failed (-1): on to unpacking it */
short demo_picture_was_read(short i, long c)
{
    if (i < 0) {
        PORT_ONLY(return i;)
        return;
    }
    if (g_8C112494[g_demo_kind] && g_demo_file_open == g_demo_file) {
        g_demo_reading = 0;
        g_demo_picture_reading[i] = 0;
        if (c == -1) {
            multi_free_and_clear(&g_demo_packed[i]);
            demo_picture_unpack(-1);
            return 0;
        } else {
            demo_picture_unpack(i);
            return 1;
        }
    } else {
        if (g_demo_file_open) {
            behind_close(&g_demo_file_open);
            g_demo_file_open = 0;
        }
        g_demo_picture_reading[i] = 0;
        g_demo_reading = 0;
        demo_picture_unpack(i);
        return 1;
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
    long i;
    long j;
    long n;
    long lim = g_demo_time_a_frame;
    CLEARW *w = t->work;

    switch (w->b4) {
    case 1:
        unpack_cancel();
        nuLoadTextureReqStop();
        if (g_demo_reading) {
            behind_close(&g_demo_file_open);
        }
        if (g_8C112494[g_demo_kind]) {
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
                g_8C35BE90 = 0;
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
        g_8C35BE90 = 0;
        fonts_free();
    }
    if (demo_has_staff_roll(g_demo_kind)) {
        sound_tables_free(3);
    }
    g_demo_unpacking = -1;
    g_demo_reading = 0;
    g_demo_loading = -1;
    g_demo_file_open = 0;
    g_8C131A3A = -1;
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
    unsigned long i;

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
    if (g_8C131A40) {
        return g_8C131A44;
    }
    if (g_demo_loads[g_demo_load_at].w2 == -1) {
        return g_8C131A44;
    } else {
        return 0;
    }
}

void demo_kind_set(short kind)
{
    g_demo_kind = kind;
}
