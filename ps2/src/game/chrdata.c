/* chrdata.c - loading the damage, sequence and command tables and each fighter's sound banks,
 * and reading the tables of a fighter's data
 */
#include "game/kofxi.h"

float njRandom(void);         /* 0 to 1 */

extern int g_file_slots[32];         /* the sizes of the files read */
/* loader.c: the files read in the background */
char file_slots_status(unsigned char a, unsigned char b);
void file_load(char *name, int *size, void *dst);
/* sndmem.c */
int sound_bank_load(char *name, int kind, int num);
void sound_multi_load(char *name);
int sprintf(char *s, const char *fmt, ...);
unsigned int strlen(const char *s);

extern void *g_reaction_table;            /* memstate.c: the damage tables */
extern void *g_reaction_scripts;
extern void *g_throw_scripts;

/* a fighter's data in memory */
typedef struct {
    char *p0;                   /* 0: the textures */
    int l4;                    /* 4 */
    int l8;                    /* 8 */
    int l12;                   /* 12 */
    int l16;                   /* 16 */
    char *p20;                  /* 20: the whole file */
    void *p24;                  /* 24 */
    void *p28;                  /* 28 */
    void *p32;                  /* 32 */
    void *p36;                  /* 36 */
    unsigned short *p40;        /* 40 */
    unsigned short *p44;        /* 44 */
    unsigned short *p48;        /* 48 */
    unsigned short *p52;        /* 52 */
    unsigned short *p56;        /* 56 */
    unsigned short *p60;        /* 60 */
    unsigned short *p64;        /* 64 */
    void *p68;                  /* 68 */
    void *p72;                  /* 72 */
    void *p76;                  /* 76 */
    void *p80;                  /* 80 */
    void *p84;                  /* 84 */
    void *p88;                  /* 88 */
    unsigned short *p92;        /* 92 */
    unsigned short *p96;        /* 96 */
    unsigned short *p100;       /* 100 */
    void *p104;                 /* 104 */
    unsigned short w108;        /* 108 */
    unsigned short w110;        /* 110 */
    unsigned short w112;        /* 112 */
    unsigned short w114;        /* 114 */
    short w116;                 /* 116 */
    char unk118[2];
    unsigned short *p120;       /* 120: the file's header */
    void *p124[6];              /* 124 */
    unsigned char b148;         /* 148 */
    char unk149[3];
} CHRDATA;

void *character_misc(unsigned short ch);
void *cpu_own_table(unsigned short ch);
void *cpu_odds(void);
void *cpu_levels(void);
void *character_commands(unsigned short ch);
char *character_motion_block(unsigned char a, unsigned char k);

/* an entry of 18 bytes of a fighter's table */
typedef struct {
    unsigned char b0, b1, b2, b3, b4, b5, b6, b7, b8, b9;
    char c10, c11, c12, c13;
    short w14;                  /* 14 */
    short w16;                  /* 16 */
} ENT18;
int pad_of(unsigned int id);
unsigned short pad_read(int p, int n);
unsigned char rival_team_kind_of(unsigned int id);
int rand(void);
int gdFsGetDrvStat(void);
int gdFsGetDirInfo(char *name, void *dir);
int gdFsOpen(char *name, void *dir);
int gdFsGetFileSize(int fh, int *size);
int gdFsSeek(int fh, int off, int whence);
int gdFsRead(int fh, int nsct, void *buf);
int ADXF_Close(int fh);
void *syMalloc(unsigned int size);
void syMallocStat(unsigned int *total, unsigned int *maxfree);

/* what this file reads of a fighter */
typedef struct {
    char unk0[234];
    unsigned short w234;        /* 234: the character */
} FTR;

FTR *rival_of(unsigned int id);
void *character_room(int ch);
void file_load_into(char *name, int *size, void *dst);
void file_slots_clear(void);
void file_slots_close(void);
void syFree(void *p);
void *syRealloc(void *p, unsigned int size);
void free_and_clear(void **p);
void *behind_read(char *name, int a, int b);
char behind_is_done(void);
void character_pictures_head(unsigned short ch, unsigned char slot);
void character_pixels_make(unsigned short ch, unsigned char slot);
void character_sections_find(unsigned short ch, unsigned char slot);
/* Ninja's texture lists */
typedef struct {
    void *filename;
    unsigned int attr;
    unsigned int texaddr;
} NJS_TEXNAME;

typedef struct {
    NJS_TEXNAME *textures;
    unsigned int nbTexture;
} NJS_TEXLIST;

typedef struct {
    int unk[9];
} NJS_TEXINFO;

void njSetTextureInfo(NJS_TEXINFO *info, void *tex, int type, int w, int h);
void njSetTextureName(NJS_TEXNAME *name, void *addr, unsigned int gidx, unsigned int attr);

extern unsigned char g_character_slot[128];   /* the slot of each fighter's data */
extern unsigned char g_character_load_slot[128];  /* the slot each fighter is being loaded to */
void character_slot_clear(CHRDATA *rec);          /* dbgtool.c: clear a slot */

/* the file's variables, in the order they have in RAM (8C35B158-8C35BD60) */
void *g_loaded_files[32];                   /* the files read by file_list_load */
CHRDATA g_characters[19];
unsigned char g_character_slot_next;               /* the next free slot */
void *g_sound_tables;                       /* the sound banks */
void *D_009BBC34;
void *D_009BBC38;
void *D_009BBC3C;
void *D_009BBC20;
void *D_009BBC24;
void *D_009BBC28;
void *D_009BBC2C;
void *g_demo_sounds1;
void *g_demo_sounds2;
void *g_demo_sounds3;
void *g_demo_sounds4;
void *g_motions;                       /* the command list */
void *D_009BBBF8;                       /* the sequence's levels and rates */
void *D_009BBBF0;

extern unsigned char game_mode;
extern unsigned char g_practice_control;
extern unsigned char g_practice_dummy_action;
extern unsigned char D_0092F35A;

#ifdef NON_MATCHING
/* 0x18D640, not matching yet */
int common_data_load(void)
{
    char buf[64];
    char c;

    if (file_slots_status(0, 4) == -1) {
        sprintf(buf, "dmg_divi.dsb");
        file_load(buf, &g_file_slots[0], &g_reaction_table);
        sprintf(buf, "dmg_cmn.dmb");
        file_load(buf, &g_file_slots[1], &g_throw_scripts);
        sprintf(buf, "dmg_sys.dmb");
        file_load(buf, &g_file_slots[2], &g_reaction_scripts);
        sprintf(buf, "SequenceLevel.LVB");
        file_load(buf, &g_file_slots[3], &D_009BBBF8);
        sprintf(buf, "SeqRate.SPB");
        file_load(buf, &g_file_slots[4], &D_009BBBF0);
    }
    c = file_slots_status(0, 4);
    if (c == -1 || c == -6) {
        g_file_slots[0] = -1;
        g_file_slots[1] = -1;
        g_file_slots[2] = -1;
        g_file_slots[3] = -1;
        g_file_slots[4] = -1;
        return 1;
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
/* 0x18D6C0, not matching yet */
int motions_load(void)
{
    char buf[64];
    unsigned char c;

    if (file_slots_status(0, 0) == -1) {
    }
    c = file_slots_status(0, 0);
    if (c == -1 || c == -6) {
        g_file_slots[0] = -1;
        return 1;
    }
    return 0;
}
#endif

#ifdef NON_MATCHING
/* 0x18D6F0, not matching yet */
int sound_tables_load(char *snd, char *obj, int mode)
{
    char buf[64];
    char c;

    if (file_slots_status(0, 3) == -1) {
        switch (mode) {
        case 0:
            sound_multi_load("Port00_15.MLT");
            if (snd && strlen(snd)) {
                sprintf(buf, "%s.snb", snd);
                file_load(buf, &g_file_slots[0], &g_sound_tables);
            }
            if (obj && strlen(obj)) {
                sprintf(buf, "%s.osb", obj);
                sound_bank_load(buf, 0x42534F53, 0);
                sprintf(buf, "%s.snb", obj);
                file_load(buf, &g_file_slots[1], &D_009BBC34);
            }
            break;
        case 1:
            if (snd && strlen(snd)) {
                sprintf(buf, "%s.snb", snd);
                file_load(buf, &g_file_slots[0], &D_009BBC20);
                sprintf(buf, "%s.osb", snd);
                file_load(buf, &g_file_slots[2], &D_009BBC28);
            }
            if (obj && strlen(obj)) {
                sprintf(buf, "%s.snb", obj);
                file_load(buf, &g_file_slots[1], &D_009BBC24);
                sprintf(buf, "%s.osb", obj);
                file_load(buf, &g_file_slots[3], &D_009BBC2C);
            }
            break;
        case 2:
            if (snd && strlen(snd)) {
                sprintf(buf, "%s.snb", snd);
                file_load(buf, &g_file_slots[0], &g_demo_sounds1);
                sprintf(buf, "%s.osb", snd);
                file_load(buf, &g_file_slots[2], &g_demo_sounds3);
            }
            if (obj && strlen(obj)) {
                sprintf(buf, "%s.snb", obj);
                file_load(buf, &g_file_slots[1], &g_demo_sounds2);
                sprintf(buf, "%s.osb", obj);
                sound_bank_load(buf, 0x42534F53, 1);
            }
            break;
        case 3:
            if (snd && strlen(snd)) {
                sprintf(buf, "%s.snb", snd);
                file_load(buf, &g_file_slots[0], &g_demo_sounds1);
                sprintf(buf, "%s.osb", snd);
                file_load(buf, &g_file_slots[2], &g_demo_sounds3);
            }
            if (obj && strlen(obj)) {
                sprintf(buf, "%s.snb", obj);
                file_load(buf, &g_file_slots[1], &g_demo_sounds2);
                sprintf(buf, "%s.osb", obj);
                file_load(buf, &g_file_slots[3], &g_demo_sounds4);
            }
            break;
        }
    }
    c = file_slots_status(0, 3);
    if (c == -1 || c == -6) {
        g_file_slots[0] = -1;
        g_file_slots[1] = -1;
        g_file_slots[2] = -1;
        g_file_slots[3] = -1;
        return 1;
    }
    return 0;
}
#endif

void *motions_table(void)
{
    return g_motions;
}

void *common_sound_table(void)
{
    return g_sound_tables;
}

void *common_effect_table(void)
{
    return D_009BBC34;
}

#ifdef NON_MATCHING
/* probably 0x351C80, not matching yet */
void *common_music_table(void)
{
    return D_009BBC38;
}
#endif

#ifdef NON_MATCHING
/* probably 0x351C80, not matching yet */
void *common_music_table2(void)
{
    return D_009BBC3C;
}
#endif

#ifdef NON_MATCHING
/* probably 0x351C80, not matching yet */
void *stage_table1(void)
{
    return D_009BBC20;
}
#endif

void *stage_sound_table(void)
{
    return D_009BBC24;
}

#ifdef NON_MATCHING
/* probably 0x351C80, not matching yet */
void *stage_table3(void)
{
    return D_009BBC28;
}
#endif

#ifdef NON_MATCHING
/* probably 0x351C80, not matching yet */
void *stage_table4(void)
{
    return D_009BBC2C;
}
#endif

#ifdef NON_MATCHING
/* probably 0x351C80, not matching yet */
void *demo_sound_table1(void)
{
    return g_demo_sounds1;
}
#endif

#ifdef NON_MATCHING
/* probably 0x351C80, not matching yet */
void *demo_sound_table2(void)
{
    return g_demo_sounds2;
}
#endif

#ifdef NON_MATCHING
/* probably 0x351C80, not matching yet */
void *demo_sound_table3(void)
{
    return g_demo_sounds3;
}
#endif

#ifdef NON_MATCHING
/* probably 0x351C80, not matching yet */
void *demo_sound_table4(void)
{
    return g_demo_sounds4;
}
#endif

void *character_table88(unsigned short ch)
{
    unsigned char i;

    i = g_character_slot[ch];
    return g_characters[i].p88;
}

void *character_parts(unsigned short ch)
{
    unsigned char i;

    i = g_character_slot[ch];
    return g_characters[i].p28;
}

void *character_motions(unsigned short ch)
{
    unsigned char i;

    i = g_character_slot[ch];
    return g_characters[i].p24;
}

char *character_throws(unsigned short ch, unsigned char a)
{
    unsigned char i;
    unsigned short *t;
    unsigned short o;
    char *r;

    i = g_character_slot[ch];
    t = g_characters[i].p64;
    o = t[a];
    r = (char *)t;
    r += o;
    return r;
}

short throw_row_word1(unsigned short ch, unsigned char n, unsigned char k)
{
    short *p;

    p = (short *)character_throws(ch, n);
    p += k * 3;
    return p[1];
}

void *character_script_table(unsigned short ch, unsigned int flags)
{
    unsigned char i;

    i = g_character_slot[ch];
    if (flags & 0x8300) {
        return g_characters[i].p40;
    }
    if (flags & 0x600C00) {
        return g_characters[i].p48;
    }
    if (flags & 0x1803000) {
        return g_characters[i].p56;
    }
    PORT_ONLY(return 0;)
}

char *character_script(unsigned int flags, unsigned short ch, unsigned char k)
{
    unsigned char i;
    unsigned short *p;
    unsigned short v;

    i = g_character_slot[ch];
    if (flags & 0x8300) {
        p = g_characters[i].p44;
    }
    if (flags & 0x600C00) {
        p = g_characters[i].p52;
    }
    if (flags & 0x1803000) {
        p = g_characters[i].p60;
    }
    if ((v = p[k]) == 0xFFFF) {
        v = p[0];
    }
    return (char *)p + v;
}

void *character_links(unsigned short ch)
{
    unsigned char i;

    i = g_character_slot[ch];
    return g_characters[i].p36;
}

CHRDATA *character_data(unsigned short ch)
{
    unsigned char i;

    i = g_character_slot[ch];
    return &g_characters[i];
}

char *cpu_character_table(unsigned int flags, unsigned short ch, unsigned char k)
{
    unsigned char i;
    unsigned short *p;
    unsigned short v;

    i = g_character_slot[ch];
    p = g_characters[i].p92;
    if (p) {
        if ((v = p[k]) == 0xFFFF) {
            v = p[0];
        }
        return (char *)p + v;
    }
    return 0;
}

char *character_voice_script(unsigned int flags, unsigned short ch, unsigned char k)
{
    unsigned char i;
    unsigned short *p;
    unsigned short v;

    i = g_character_slot[ch];
    if (flags & 0x8300) {
        p = g_characters[i].p96;
    }
    if (flags & 0x600C00) {
        p = g_characters[i].p100;
    }
    if (flags & 0x1803000) {
        return 0;
    }
    if (p) {
        if ((v = p[k]) == 0xFFFF) {
            v = p[0];
        }
        return (char *)p + v;
    }
    return 0;
}

void *cpu_own_table(unsigned short ch)
{
    unsigned char i;

    i = g_character_slot[ch];
    return g_characters[i].p104;
}

void *cpu_levels(void)
{
    return D_009BBBF8;
}

void *cpu_odds(void)
{
    return D_009BBBF0;
}

char *cpu_character_block(unsigned int flags, unsigned short ch, unsigned char n, unsigned char k)
{
    char *q;
    char *r;
    unsigned short v;

    if ((q = cpu_character_table(flags, ch, n)) != 0) {
        r = (char *)((unsigned short *)q + k);
        v = *(unsigned short *)r;
        r = q + v;
        return r;
    }
    return 0;
}

char *cpu_odds_block(unsigned char a, unsigned char k)
{
    char *q;
    char *r;
    unsigned short v;

    if (a == 255) {
        q = cpu_odds();
    } else {
        q = cpu_own_table(a);
    }
    if (q) {
        r = (char *)((unsigned short *)q + k);
        v = *(unsigned short *)r;
        r = q + v;
        return r;
    }
    return 0;
}

char *cpu_level_block(unsigned char k)
{
    char *q;
    char *r;
    unsigned short v;

    if ((q = cpu_levels()) != 0) {
        r = (char *)((unsigned short *)q + k);
        v = *(unsigned short *)r;
        r = q + v;
        return r;
    }
    return 0;
}

void *character_commands(unsigned short ch)
{
    unsigned char i;

    i = g_character_slot[ch];
    return g_characters[i].p32;
}

char *character_command_block(unsigned char a, unsigned char k)
{
    char *q;
    char *r;
    unsigned short v;

    if ((q = character_commands(a)) != 0) {
        r = (char *)((unsigned short *)q + k);
        v = *(unsigned short *)r;
        r = q + v;
        return r;
    }
    return 0;
}

void *character_misc(unsigned short ch)
{
    unsigned char i;

    i = g_character_slot[ch];
    return g_characters[i].p68;
}

char *character_misc_block(unsigned char a, unsigned char k)
{
    char *q;
    char *r;
    unsigned short v;

    if ((q = character_misc(a)) != 0) {
        r = (char *)((unsigned short *)q + k);
        v = *(unsigned short *)r;
        if (v != 0xFFFF) {
            r = q + v;
            return r;
        }
        return 0;
    }
    return 0;
}

short motion_attribute(unsigned int flags, unsigned short ch, unsigned char k)
{
    unsigned short *p;
    short x;
    unsigned short v;

    if ((p = (unsigned short *)character_misc_block(ch, 1)) != 0) {
        v = p[k];
        if (game_mode == 8) {
            if (g_practice_control == 0 && g_practice_dummy_action == 11 || g_practice_control == 2) {
                return (short)(v & 255);
            }
            return (short)((v >> 8) & 255);
        }
        if (flags & 256) {
            return (short)((v >> 8) & 255);
        }
        if (game_mode == 7) {
            return (short)(v & 255);
        }
        if (D_0092F35A == 1) {
            return (short)((v >> 8) & 255);
        }
        if (D_0092F35A == 3) {
            return (short)((v >> 8) & 255);
        }
        return (short)(v & 255);
    }
    return 0;
}

short attack_value(unsigned short ch, unsigned short n, unsigned char k)
{
    ENT18 *q;
    short *p;
    short v;

    v = 0;
    if ((q = (ENT18 *)character_misc_block(ch, 0)) != 0) {
        q += n;
        switch (k) {
        case 0:
            v = q->b1;
            break;
        case 1:
            v = q->b0;
            break;
        case 2:
            v = q->b3;
            break;
        case 3:
            v = q->b2;
            break;
        case 4:
            v = q->b5;
            break;
        case 5:
            v = q->b4;
            break;
        case 6:
            v = q->b7;
            break;
        case 7:
            v = q->b6;
            break;
        case 8:
            v = q->b9;
            break;
        case 9:
            v = q->b8;
            break;
        case 10:
            v = q->c11;
            break;
        case 11:
            v = q->c10;
            break;
        case 12:
            v = q->c13;
            break;
        case 13:
            v = q->c12;
            break;
        case 14:
            p = &q->w14;
            v = *p;
            break;
        case 15:
            p = &q->w16;
            v = *p;
            break;
        }
    }
    return v;
}

unsigned char motion_byte(unsigned int flags, unsigned short ch, unsigned char k, unsigned short idx, unsigned char mode)
{
    char *q;
    char *r;
    short x;
    int v;

    x = 0;
    switch (mode) {
    case 0:
        if (flags & 0x8300) {
            if ((q = character_motion_block(ch, 0)) != 0) {
                v = ((unsigned short *)q)[k];
                if (v == 0xFFFF) {
                    v = *(unsigned short *)q;
                }
                r = q + v;
                return r[idx];
            }
        } else if (flags & 0x600C00) {
            if ((q = character_motion_block(ch, 1)) != 0) {
                return q[idx];
            }
        } else {
            return 0;
        }
        break;
    case 1:
        if (flags & 0x8300) {
            if ((q = character_motion_block(ch, 2)) != 0) {
                v = ((unsigned short *)q)[k];
                if (v == 0xFFFF) {
                    v = *(unsigned short *)q;
                }
                r = q + v;
                return r[idx];
            }
        } else if (flags & 0x600C00) {
            if ((q = character_motion_block(ch, 3)) != 0) {
                return q[idx];
            }
        } else {
            return 0;
        }
        break;
    }
    return 0;
}

short character_misc_word(unsigned short ch)
{
    short *p;

    if ((p = (short *)character_misc_block(ch, 11)) != 0) {
        return *p;
    }
    return 0;
}

char *character_motion_block(unsigned char a, unsigned char k)
{
    char *q;
    char *r;
    unsigned short v;

    if ((q = character_table88(a)) != 0) {
        r = (char *)((unsigned short *)q + k);
        v = *(unsigned short *)r;
        r = q + v;
        return r;
    }
    return 0;
}

short *motion_triplet(unsigned short ch, unsigned char mode, unsigned char k)
{
    int a;
    short *q;
    int b;

    switch (mode) {
    case 0:
        if ((q = (short *)character_misc_block(ch, 3)) != 0) {
            return q + k * 3;
        }
        break;
    case 1:
        if ((q = (short *)character_misc_block(ch, 4)) != 0) {
            return q + k * 3;
        }
        break;
    }
    return 0;
}

unsigned char pose_from_buttons(unsigned char mode, unsigned int id, unsigned short ch)
{
    int u44;
    unsigned short *q;
    int u36;
    unsigned short n;
    unsigned short e;
    int i;
    unsigned char k;
    short u24;
    FTR *f;
    unsigned char sub;
    unsigned char res;
    unsigned char sel;
    unsigned char list[5];
    unsigned char cnt;
    unsigned char ok;
    unsigned short m;
    int pad;
    unsigned char rnd;

    m = 0;
    pad = pad_of(id);
    m = pad_read(pad, 1) & 3840;
    switch (mode) {
    case 0:
        q = (unsigned short *)character_misc_block(ch, 7);
        rnd = 0;
        break;
    case 1:
        q = (unsigned short *)character_misc_block(ch, 8);
        rnd = 0;
        break;
    case 2:
        q = (unsigned short *)character_misc_block(ch, 9);
        rnd = 1;
        break;
    case 3:
        q = (unsigned short *)character_misc_block(ch, 10);
        rnd = 0;
        break;
    }
    if (q) {
        n = *q++;
        for (i = 0; i < n; i++) {
            e = *q++;
            ok = 0;
            if ((e & 0x8000) && !(id & 512)) {
                continue;
            }
            switch (sel = (e >> 6) & 3) {
            case 0:
                ok = 1;
                break;
            case 1:
                sub = rival_team_kind_of(id);
                if ((e & 63) == sub) {
                    ok = 1;
                    break;
                }
                break;
            case 2:
                f = rival_of(id);
                if ((e & 63) == f->w234) {
                    ok = 1;
                    break;
                }
                break;
            case 3:
                ok = 1;
                break;
            }
            if (ok) {
                break;
            }
        }
        if (n <= i) {
            return 0;
        }
        if (!rnd) {
            m = 0;
        }
        if (m) {
            for (i = 0; i < 4; i++) {
                if (m & (256 << i)) {
                    m &= (256 << i);
                    res = i;
                }
            }
            if (!(e & m)) {
                res = 0;
            }
        } else {
            res = 0;
            cnt = 0;
            for (i = 0; i < 5; i++) {
                *(signed char *)&list[i] = -1;
                if (e & (256 << i)) {
                    list[cnt] = i;
                    cnt++;
                }
            }
            k = njRandom() * (float)cnt;
            res = list[k];
        }
    } else {
        res = 0;
    }
    return res;
}

#ifdef NON_MATCHING
/* 0x18E750, not matching yet */
void *file_read(char *name)
{
    int dir[2];
    int u20;
    int size;
    int fh;
    int stat;
    int u8;
    int err;
    void *buf;

    u20 = 0;
    stat = gdFsGetDrvStat();
    buf = 0;
    if ((err = gdFsGetDirInfo(name, dir)) == 0) {
        if ((fh = gdFsOpen(name, 0)) != 0) {
            buf = syMalloc(size << 11);
            size = (size + 2047) >> 11;
            if (buf) {
            }
            ADXF_Close(fh);
        }
    }
    return buf;
}
#endif

extern unsigned char character_slot_free_find(void);
extern void character_file_name(char *buf, int ch);
extern void *file_part(int bank, int n);
extern void *preloaded_find(int ch);
extern void preloaded_forget(int ch);
extern void *heap_block_size(void *p);
extern void *syMalloc_as2(int size);
int character_load(unsigned short ch)
{
    void *p;
    char buf[64];
    CHRDATA *rec;
    unsigned char slot;

    slot = character_slot_free_find();
    if (g_character_slot[ch] == 255) {
        g_character_load_slot[ch] = slot;
        rec = &g_characters[slot];
        switch (rec->b148) {
        case 0:
            if ((signed char)file_slots_status(0, 0) != -1) {
                return 0;
            }
            g_characters[slot].p120 = 0;
            character_file_name(buf, ch);
            if (ch == 0x30) {
                g_characters[slot].p120 = file_part(5, 12);
                rec->b148 = 2;
            } else if (ch == 0x31) {
                g_characters[slot].p120 = file_part(5, 13);
                rec->b148 = 2;
            } else if (ch == 0x28) {
                g_characters[slot].p120 = file_part(5, 11);
                rec->b148 = 2;
            } else {
                p = preloaded_find(ch);
                if (p) {
                    g_characters[slot].p120 = heap_block_size(p);
                    preloaded_forget(ch);
                    rec->b148 = 2;
                } else {
                    g_characters[slot].p120 = syMalloc_as2(0x183800);
                    file_load_into(buf, g_file_slots, &g_characters[slot].p120);
                    rec->b148++;
                }
            }
            break;
        case 1:
            if ((signed char)file_slots_status(0, 0) != -2) {
                file_slots_clear();
                rec->b148++;
            }
            break;
        case 2:
            character_sections_find(ch, slot);
            g_character_slot[ch] = slot;
            g_character_slot_next++;
            file_slots_clear();
            return 1;
        }
        return 0;
    }
    return 1;
}

#ifdef KOFXI_PORT
void port_character(int ch, void *motions);      /* port/src/arcade_data.c */
#endif

void character_sections_find(unsigned short ch, unsigned char slot)
{
    unsigned int i;
    unsigned short *hdr;
    char *base;
    unsigned int n;
    unsigned int e;
    unsigned int type;
    unsigned int off;

    g_characters[slot].l8 = 1280;
    g_characters[slot].p20 = (char *)g_characters[slot].p120;
    g_characters[slot].p120 = 0;
    base = g_characters[slot].p20;
    n = *(unsigned int *)base;
    for (i = 0; i < n; i++) {
        e = ((unsigned int *)base + i)[1];
        type = (unsigned char)(e >> 24);
        off = e & 0xFFFFFF;
        switch (type) {
        case 0:
            g_characters[slot].p36 = (void *)(base + off);
            break;
        case 1:
            g_characters[slot].p32 = (void *)(base + off);
            break;
        case 2:
            g_characters[slot].p64 = (void *)(base + off);
            break;
        case 3:
            g_characters[slot].p68 = (void *)(base + off);
            break;
        case 4:
            g_characters[slot].p40 = (void *)(base + off);
            break;
        case 5:
            g_characters[slot].p44 = (void *)(base + off);
            break;
        case 6:
            g_characters[slot].p48 = (void *)(base + off);
            break;
        case 7:
            g_characters[slot].p52 = (void *)(base + off);
            break;
        case 8:
            g_characters[slot].p56 = (void *)(base + off);
            break;
        case 9:
            g_characters[slot].p60 = (void *)(base + off);
            break;
        case 10:
            g_characters[slot].p24 = (void *)(base + off);
            break;
        case 11:
            g_characters[slot].p28 = (void *)(base + off);
            break;
        case 12:
            hdr = (unsigned short *)(base + off);
            g_characters[slot].w108 = hdr[0];
            g_characters[slot].w110 = hdr[1];
            g_characters[slot].w112 = hdr[2];
            g_characters[slot].w114 = hdr[3];
            g_characters[slot].l12 = hdr[4];
            g_characters[slot].l16 = hdr[5];
            g_characters[slot].w116 = hdr[6];
            break;
        case 22:
            g_characters[slot].l4 = g_characters[slot].w108;
            g_characters[slot].l4 = g_characters[slot].w110;
            g_characters[slot].p0 = base + off;
            break;
        case 13:
            g_characters[slot].p80 = (void *)(base + off);
            break;
        case 14:
            g_characters[slot].p72 = (void *)(base + off);
            break;
        case 15:
            g_characters[slot].p84 = (void *)(base + off);
            break;
        case 16:
            g_characters[slot].p76 = (void *)(base + off);
            break;
        case 17:
            g_characters[slot].p88 = (void *)(base + off);
            break;
        case 18:
            g_characters[slot].p92 = (void *)(base + off);
            break;
        case 19:
            g_characters[slot].p96 = (void *)(base + off);
            break;
        case 20:
            g_characters[slot].p100 = (void *)(base + off);
            break;
        }
    }
    PORT_ONLY(port_character(ch, g_characters[slot].p24);)
}

void character_textures_make(unsigned short ch, NJS_TEXLIST *list, NJS_TEXNAME *name, NJS_TEXINFO *info, int gidx)
{
    unsigned char slot;
    int i;
    int j;
    int k;
    char *p;

    slot = g_character_slot[ch];
    g_characters[slot].w110 = g_characters[slot].w110 / 16;
    g_characters[slot].w112 = g_characters[slot].w112 / 16;
    g_characters[slot].w114 = g_characters[slot].w114 * 16;
    g_characters[slot].l16 = g_characters[slot].l16 * 16;
    k = 0;
    for (i = 0; i < g_characters[slot].w108; i++) {
        p = g_characters[slot].p0 + g_characters[slot].w110 * 16 * i * 32;
        for (j = 0; j < g_characters[slot].w110; j++) {
            if (g_characters[slot].w112 <= g_characters[slot].w110 * i + j) {
                break;
            }
            njSetTextureInfo(info, p, 1280, g_characters[slot].l12, g_characters[slot].l16);
            njSetTextureName(name, info, gidx + k, 0x40800000);
            p += g_characters[slot].w114;
            info++;
            name++;
            k++;
        }
    }
    list->nbTexture = g_characters[slot].w112;
}

void character_free(unsigned short ch)
{
    unsigned char slot;
    char u4[16];
    CHRDATA *rec;

    slot = g_character_load_slot[ch];
    if (slot != 255) {
        rec = &g_characters[slot];
        if (rec->p20) {
            free_and_clear((void **)&rec->p20);
        }
        if (rec->p120) {
            free_and_clear((void **)&rec->p120);
        }
        character_slot_clear(rec);
        g_character_slot[ch] = 255;
        g_character_load_slot[ch] = 255;
    }
}

void sound_tables_free(unsigned short mode)
{
    switch (mode) {
    case 0:
        free_and_clear(&g_sound_tables);
        free_and_clear(&D_009BBC34);
        free_and_clear(&D_009BBC38);
        free_and_clear(&D_009BBC3C);
        break;
    case 1:
        free_and_clear(&D_009BBC20);
        free_and_clear(&D_009BBC24);
        free_and_clear(&D_009BBC28);
        free_and_clear(&D_009BBC2C);
        break;
    case 2:
        free_and_clear(&g_demo_sounds1);
        free_and_clear(&g_demo_sounds2);
        free_and_clear(&g_demo_sounds3);
        free_and_clear(&g_demo_sounds4);
        break;
    case 3:
        free_and_clear(&g_demo_sounds1);
        free_and_clear(&g_demo_sounds2);
        free_and_clear(&g_demo_sounds3);
        free_and_clear(&g_demo_sounds4);
        break;
    }
    file_slots_close();
}

#ifdef NON_MATCHING
/* 0x32D1D0, not matching yet */
void hud_files_free(void)
{
}
#endif

void free_and_clear(void **p)
{
    if (*p) {
        syFree(*p);
        *p = 0;
    }
}

int file_list_clear(void)
{
    int i;

    for (i = 0; i < 32; i++) {
        g_loaded_files[i] = 0;
    }
    return 0;
}

int file_list_load(char **list, int n)
{
    int i;
    char **q;
    char c;

    if (file_slots_status(0, n - 1) == -1) {
        q = list;
        for (i = 0; i < n; i++) {
            file_load(*q, &g_file_slots[i], &g_loaded_files[i]);
            q++;
        }
    }
    c = file_slots_status(0, n - 1);
    if (c == -1 || c == -6) {
        file_slots_close();
        file_slots_clear();
        return 1;
    }
    if (c < -2) {
        return 0;
    }
    return 0;
}

void file_list_free(void)
{
    int i;

    for (i = 0; i < 32; i++) {
        free_and_clear(&g_loaded_files[i]);
    }
}
