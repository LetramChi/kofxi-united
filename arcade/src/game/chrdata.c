/* chrdata.c - loading the damage, sequence and command tables and each fighter's sound banks,
 * and reading the tables of a fighter's data
 * @base 8C0BC034
 */
#include "kofxi.h"

extern long g_file_slots[32];         /* the sizes of the files read */
/* loader.c: the files read in the background */
char file_slots_status(unsigned char a, unsigned char b);
void file_load(char *name, long *size, void *dst);
/* sndmem.c */
long sound_bank_load(char *name, long kind, long num);
void sound_multi_load(char *name);
int sprintf(char *s, const char *fmt, ...);
unsigned long strlen(const char *s);

extern void *g_reaction_table;            /* memstate.c: the damage tables */
extern void *g_reaction_scripts;
extern void *g_throw_scripts;

/* a fighter's data in memory */
typedef struct {
    char *p0;                   /* 0: the textures */
    long l4;                    /* 4 */
    long l8;                    /* 8 */
    long l12;                   /* 12 */
    long l16;                   /* 16 */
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
long pad_of(unsigned long id);
unsigned short pad_read(long p, long n);
unsigned char rival_team_kind_of(unsigned long id);
int rand(void);
long gdFsGetDrvStat(void);
long gdFsGetDirInfo(char *name, void *dir);
long gdFsOpen(char *name, void *dir);
long gdFsGetFileSize(long fh, long *size);
long gdFsSeek(long fh, long off, long whence);
long gdFsRead(long fh, long nsct, void *buf);
long gdFsClose(long fh);
void *syMalloc(unsigned long size);
void syMallocStat(unsigned long *total, unsigned long *maxfree);

/* what this file reads of a fighter */
typedef struct {
    char unk0[234];
    unsigned short w234;        /* 234: the character */
} FTR;

FTR *rival_of(unsigned long id);
void *character_room(long ch);
void file_load_into(char *name, long *size, void *dst);
void file_slots_clear(void);
void file_slots_close(void);
void syFree(void *p);
void *syRealloc(void *p, unsigned long size);
void free_and_clear(void **p);
void *behind_read(char *name, long a, long b);
char behind_is_done(void);
void character_pictures_head(unsigned short ch, unsigned char slot);
void character_pixels_make(unsigned short ch, unsigned char slot);
void character_sections_find(unsigned short ch, unsigned char slot);
/* Ninja's texture lists */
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
    long unk[9];
} NJS_TEXINFO;

void njSetTextureInfo(NJS_TEXINFO *info, void *tex, long type, long w, long h);
void njSetTextureName(NJS_TEXNAME *name, void *addr, unsigned long gidx, unsigned long attr);

extern unsigned char g_character_slot[128];   /* the slot of each fighter's data */
extern unsigned char g_character_load_slot[128];  /* the slot each fighter is being loaded to */
void character_slot_clear(CHRDATA *rec);          /* dbgtool.c: clear a slot */

/* the file's variables, in the order they have in RAM (8C35B158-8C35BD60) */
void *g_loaded_files[32];                   /* the files read by file_list_load */
CHRDATA g_characters[19];
unsigned char g_character_slot_next;               /* the next free slot */
void *g_sound_tables;                       /* the sound banks */
void *g_8C35BD28;
void *g_8C35BD2C;
void *g_8C35BD30;
void *g_8C35BD34;
void *g_8C35BD38;
void *g_8C35BD3C;
void *g_8C35BD40;
void *g_demo_sounds1;
void *g_demo_sounds2;
void *g_demo_sounds3;
void *g_demo_sounds4;
void *g_motions;                       /* the command list */
void *g_8C35BD58;                       /* the sequence's levels and rates */
void *g_8C35BD5C;

long common_data_load(void)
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
        file_load(buf, &g_file_slots[3], &g_8C35BD58);
        sprintf(buf, "SeqRate.SPB");
        file_load(buf, &g_file_slots[4], &g_8C35BD5C);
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

long motions_load(void)
{
    char buf[64];
    char c;

    if (file_slots_status(0, 0) == -1) {
        sprintf(buf, "CMNDLIST.cib");
        file_load(buf, &g_file_slots[0], &g_motions);
    }
    c = file_slots_status(0, 0);
    if (c == -1 || c == -6) {
        g_file_slots[0] = -1;
        return 1;
    }
    return 0;
}

long sound_tables_load(char *snd, char *obj, long mode)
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
                file_load(buf, &g_file_slots[1], &g_8C35BD28);
            }
            break;
        case 1:
            if (snd && strlen(snd)) {
                sprintf(buf, "%s.snb", snd);
                file_load(buf, &g_file_slots[0], &g_8C35BD34);
                sprintf(buf, "%s.osb", snd);
                file_load(buf, &g_file_slots[2], &g_8C35BD3C);
            }
            if (obj && strlen(obj)) {
                sprintf(buf, "%s.snb", obj);
                file_load(buf, &g_file_slots[1], &g_8C35BD38);
                sprintf(buf, "%s.osb", obj);
                file_load(buf, &g_file_slots[3], &g_8C35BD40);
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

PORT_ONLY(void *port_motions(void *table);)
void *motions_table(void)
{
    PORT_ONLY(return port_motions(g_motions);)
    return g_motions;
}

void *common_sound_table(void)
{
    return g_sound_tables;
}

void *common_effect_table(void)
{
    return g_8C35BD28;
}

void *common_music_table(void)
{
    return g_8C35BD2C;
}

void *common_music_table2(void)
{
    return g_8C35BD30;
}

void *stage_table1(void)
{
    return g_8C35BD34;
}

void *stage_sound_table(void)
{
    return g_8C35BD38;
}

void *stage_table3(void)
{
    return g_8C35BD3C;
}

void *stage_table4(void)
{
    return g_8C35BD40;
}

void *demo_sound_table1(void)
{
    return g_demo_sounds1;
}

void *demo_sound_table2(void)
{
    return g_demo_sounds2;
}

void *demo_sound_table3(void)
{
    return g_demo_sounds3;
}

void *demo_sound_table4(void)
{
    return g_demo_sounds4;
}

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

short throw_row_words(unsigned short ch, unsigned char n, unsigned char k, short *out)
{
    short v;
    short *p;
    long x;

    p = (short *)character_throws(ch, n);
    p += k * 3;
    v = p[0];
    *out = v;
    return p[2];
}

void *character_script_table(unsigned short ch, unsigned long flags)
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

char *character_script(unsigned long flags, unsigned short ch, unsigned char k)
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

void *character_table72(unsigned short ch)
{
    unsigned char i;

    i = g_character_slot[ch];
    return g_characters[i].p72;
}

void *character_table76(unsigned short ch)
{
    unsigned char i;

    i = g_character_slot[ch];
    return g_characters[i].p76;
}

char character_misc_byte(unsigned short ch, short b, unsigned char k)
{
    char *q;
    char *r;
    unsigned short v;

    if ((q = character_misc(ch)) != 0) {
        r = q + 6;
        v = *(unsigned short *)r;
        r = q + v;
    }
    return r[k];
}

void *character_table80(unsigned short ch)
{
    unsigned char i;

    i = g_character_slot[ch];
    return g_characters[i].p80;
}

void *character_table84(unsigned short ch)
{
    unsigned char i;

    i = g_character_slot[ch];
    return g_characters[i].p84;
}

char *cpu_character_table(unsigned long flags, unsigned short ch, unsigned char k)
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

char *character_voice_script(unsigned long flags, unsigned short ch, unsigned char k)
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
    return g_8C35BD58;
}

void *cpu_odds(void)
{
    return g_8C35BD5C;
}

char *cpu_character_block(unsigned long flags, unsigned short ch, unsigned char n, unsigned char k)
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

long motion_attribute(unsigned long flags, unsigned short ch, unsigned char k)
{
    unsigned short *p;
    short x;
    unsigned short v;

    if ((p = (unsigned short *)character_misc_block(ch, 1)) != 0) {
        v = p[k];
        if (flags & 256) {
            return (unsigned char)(v >> 8);
        } else {
            return (unsigned char)v;
        }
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

char motion_byte(unsigned long flags, unsigned short ch, unsigned char k, unsigned short idx, unsigned char mode)
{
    char *q;
    char *r;
    short x;
    long v;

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
    long a;
    short *q;
    long b;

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

char pose_from_buttons(unsigned char mode, unsigned long id, unsigned short ch)
{
    long u44;
    unsigned short *q;
    long u36;
    unsigned short n;
    unsigned short e;
    long i;
    unsigned char k;
    short u24;
    FTR *f;
    unsigned char sub;
    char res;
    unsigned char sel;
    char list[5];
    unsigned char cnt;
    char ok;
    unsigned short m;
    long pad;
    char rnd;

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
                    m = m & (256 << i);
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
                list[i] = -1;
                if (e & (256 << i)) {
                    list[cnt] = i;
                    cnt++;
                }
            }
            k = rand() * (float)cnt * 3.0517578125e-05f;
            res = list[k];
        }
    } else {
        res = 0;
    }
    return res;
}

long character_misc_row(unsigned short ch, unsigned short idx, short *out)
{
    unsigned short *p;
    unsigned short n;

    if ((p = (unsigned short *)character_misc_block(ch, 12)) != 0) {
        n = *p++;
        if (idx < n) {
            p += idx * 5;
        l1:                     /* a label: SHC forgets what its registers hold */
            out[0] = *p++;
            out[1] = *p++;
            out[2] = *p++;
            out[3] = *p++;
            out[4] = *p++;
            return 1;
        }
    }
    return 0;
}

short character_misc_rows(unsigned short ch)
{
    short u8;
    unsigned short *p;
    short v;

    v = 0;
    if ((p = (unsigned short *)character_misc_block(ch, 12)) != 0) {
        v = *p++;
        return v;
    }
    return v;
}

void *file_read(char *name)
{
    long fh;
    long dir[2];
    long u20;
    long size;
    long stat;
    long u8;
    long err;
    void *buf;

    u20 = 0;
    buf = 0;
    stat = gdFsGetDrvStat();
    if ((err = gdFsGetDirInfo(name, dir)) == 0) {
        if ((fh = gdFsOpen(name, 0)) != 0) {
            gdFsGetFileSize(fh, &size);
            size = (size + 2047) >> 11;
            buf = syMalloc(size << 11);
            if (buf) {
                gdFsSeek(fh, 0, 0);
                gdFsRead(fh, size, buf);
            }
            gdFsClose(fh);
        }
    }
    return buf;
}

void *file_read_into(char *name, void *buf)
{
    long fh;
    long dir[2];
    long u16;
    long size;
    long stat;
    long u4;
    long err;

    u16 = 0;
    stat = gdFsGetDrvStat();
    if ((err = gdFsGetDirInfo(name, dir)) == 0) {
        if ((fh = gdFsOpen(name, 0)) != 0) {
            gdFsGetFileSize(fh, &size);
            size = (size + 2047) >> 11;
            if (buf) {
                gdFsSeek(fh, 0, 0);
                gdFsRead(fh, size, buf);
            }
            gdFsClose(fh);
        }
    }
    return buf;
}

long character_parts_wide(unsigned short ch)
{
    unsigned char i;

    i = g_character_slot[ch];
    return g_characters[i].w110;
}

long character_load_pictures(unsigned short ch)
{
    unsigned char slot;
    long u96[3];
    char buf[64];
    char u8[24];
    char c;
    CHRDATA *rec;

    slot = g_character_slot_next;
    if (g_character_slot[ch] == 255) {
        g_character_load_slot[ch] = slot;
        rec = &g_characters[slot];
        switch (rec->b148) {
        case 0:
            if (file_slots_status(0, 0) == -1) {
                g_characters[slot].p120 = 0;
                if (ch == 48) {
                    sprintf(buf, "%04x.FCB", ch);
                    file_load(buf, &g_file_slots[0], &g_characters[slot].p120);
                } else {
                    sprintf(buf, "%04x.UNI", ch);
                    g_characters[slot].p120 = character_room(ch);
                    file_load_into(buf, &g_file_slots[0], &g_characters[slot].p120);
                }
            }
            c = file_slots_status(0, g_characters[slot].w108 + 2);
            if (c == -1 || c == -6) {
                g_file_slots[0] = -1;
                g_file_slots[1] = -1;
                g_file_slots[2] = -1;
                g_file_slots[3] = -1;
                g_file_slots[4] = -1;
                rec->b148++;
            } else if (c < -2) {
                return 1;
            }
            break;
        case 1:
            if (file_slots_status(0, 4) == -1) {
                if (ch == 48) {
                    character_pictures_head(ch, slot);
                } else {
                    character_sections_find(ch, slot);
                }
            }
            if (ch == 48) {
                c = file_slots_status(0, 1);
                if (c == -1 || c == -6) {
                    if (file_slots_status(2, g_characters[slot].w108 + 2) == -1) {
                        character_pixels_make(ch, slot);
                    }
                }
                c = file_slots_status(0, g_characters[slot].w108 + 2);
                if (c == -1 || c == -6) {
                    g_character_slot[ch] = slot;
                    g_character_slot_next++;
                    file_slots_clear();
                    return 1;
                }
            } else {
                c = file_slots_status(0, g_characters[slot].w108 + 2);
                if (c == -1 || c == -6) {
                    g_character_slot[ch] = slot;
                    g_character_slot_next++;
                    file_slots_clear();
                    return 1;
                }
            }
        }
        return 0;
    }
    return 1;
}

long character_load(unsigned short ch)
{
    unsigned char slot;
    long u96[3];
    char buf[64];
    char u8[24];
    char c;
    CHRDATA *rec;

    slot = g_character_slot_next;
    if (g_character_slot[ch] == 255) {
        g_character_load_slot[ch] = slot;
        rec = &g_characters[slot];
        switch (rec->b148) {
        case 0:
            g_characters[slot].p120 = 0;
            sprintf(buf, "%04x.UNI", ch);
            g_characters[slot].p120 = behind_read(buf, 254, 13200);
            rec->b148++;
            break;
        case 1:
            if (behind_is_done() == 1) {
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

void character_pictures_head(unsigned short ch, unsigned char slot)
{
    char buf[64];

    g_characters[slot].w108 = g_characters[slot].p120[0];
    g_characters[slot].w110 = g_characters[slot].p120[1];
    g_characters[slot].w112 = g_characters[slot].p120[2];
    g_characters[slot].w114 = g_characters[slot].p120[3];
    g_characters[slot].l12 = g_characters[slot].p120[4];
    g_characters[slot].l16 = g_characters[slot].p120[5];
    g_characters[slot].w116 = g_characters[slot].p120[6];
    free_and_clear((void **)&g_characters[slot].p120);
    g_characters[slot].p120 = 0;
    file_slots_clear();
    g_characters[slot].l8 = 1280;
    sprintf(buf, "%04x.ACB", ch);
    file_load(buf, &g_file_slots[0], &g_characters[slot].p24);
    sprintf(buf, "%04x.CVB", ch);
    file_load(buf, &g_file_slots[1], &g_characters[slot].p28);
    g_characters[slot].p36 = 0;
    g_characters[slot].p32 = 0;
    g_characters[slot].p40 = 0;
    g_characters[slot].p44 = 0;
    g_characters[slot].p48 = 0;
    g_characters[slot].p52 = 0;
    g_characters[slot].p56 = 0;
    g_characters[slot].p60 = 0;
    g_characters[slot].p64 = 0;
    g_characters[slot].p68 = 0;
    g_characters[slot].p72 = 0;
    g_characters[slot].p76 = 0;
    g_characters[slot].p80 = 0;
    g_characters[slot].p84 = 0;
    g_characters[slot].p88 = 0;
}

void character_pixels_make(unsigned short ch, unsigned char slot)
{
    char buf[64];
    long i;

    g_characters[slot].l4 = g_characters[slot].w108;
    g_characters[slot].p0 = syMalloc((g_characters[slot].w108 * g_characters[slot].w110 * 32 + 31) & ~31);
    if (g_characters[slot].p0) {
        for (i = 0; i < g_characters[slot].w108; i++) {
            g_characters[slot].p124[i] = g_characters[slot].p0 + g_characters[slot].w110 * i * 32;
            sprintf(buf, "%04X_%03X.TXB", ch, i);
            file_load_into(buf, &g_file_slots[i] + 2, &g_characters[slot].p124[i]);
        }
    } else {
    }
}

void character_sections_find(unsigned short ch, unsigned char slot)
{
    unsigned long i;
    unsigned short *hdr;
    char *base;
    unsigned long n;
    unsigned long e;
    unsigned long type;
    unsigned long off;

    g_characters[slot].l8 = 1280;
    g_characters[slot].p20 = (char *)g_characters[slot].p120;
    g_characters[slot].p120 = 0;
    base = g_characters[slot].p20;
    n = *(unsigned long *)base;
    for (i = 0; i < n; i++) {
        e = ((unsigned long *)base + i)[1];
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
}

void character_textures_make(unsigned short ch, NJS_TEXLIST *list, NJS_TEXNAME *name, NJS_TEXINFO *info, long gidx)
{
    unsigned char slot;
    long i;
    long j;
    long k;
    char *p;

    slot = g_character_slot[ch];
    g_characters[slot].w110 = g_characters[slot].w110 / 16;
    g_characters[slot].w112 = g_characters[slot].w112 / 16;
    g_characters[slot].w114 = g_characters[slot].w114 * 16;
    g_characters[slot].l16 = g_characters[slot].l16 * 16;
    k = 0;
    for (i = 0; i < g_characters[slot].w108; i++) {
        p = g_characters[slot].p0 + g_characters[slot].w110 * i * 512;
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

void character_pixels_free(unsigned short ch)
{
    long u12;
    unsigned char slot;
    char u0[11];

    slot = g_character_slot[ch];
    free_and_clear((void **)g_characters[slot].p0);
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
        free_and_clear(&g_8C35BD28);
        free_and_clear(&g_8C35BD2C);
        free_and_clear(&g_8C35BD30);
        break;
    case 1:
        free_and_clear(&g_8C35BD34);
        free_and_clear(&g_8C35BD38);
        free_and_clear(&g_8C35BD3C);
        free_and_clear(&g_8C35BD40);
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

void common_data_free(void)
{
    free_and_clear(&g_motions);
    free_and_clear(&g_reaction_table);
    free_and_clear(&g_throw_scripts);
    free_and_clear(&g_reaction_scripts);
    free_and_clear(&g_8C35BD58);
    free_and_clear(&g_8C35BD5C);
}

void free_and_clear(void **p)
{
    if (*p) {
        syFree(*p);
        *p = 0;
    }
}

long file_list_clear(void)
{
    long i;

    for (i = 0; i < 32; i++) {
        g_loaded_files[i] = 0;
    }
    return 0;
}

long file_list_load(char **list, long n)
{
    long i;
    char **q;
    char c;

    if (file_slots_status(0, n + 255L) == -1) {
        q = list;
        for (i = 0; i < n; i++) {
            file_load(*q, &g_file_slots[i], &g_loaded_files[i]);
            q++;
        }
    }
    c = file_slots_status(0, n + 255L);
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
    long i;

    for (i = 0; i < 32; i++) {
        free_and_clear(&g_loaded_files[i]);
    }
}

long file_fits(char *name)
{
    long fh;
    long dir[2];
    long size;
    long stat;
    long u12;
    long err;
    unsigned long total;
    unsigned long maxfree;

    stat = gdFsGetDrvStat();
    if ((err = gdFsGetDirInfo(name, dir)) == 0) {
        if ((fh = gdFsOpen(name, 0)) != 0) {
            gdFsGetFileSize(fh, &size);
            size = (size + 2047) >> 11;
            syMallocStat(&total, &maxfree);
            gdFsClose(fh);
            if (maxfree >= size << 11) {
                return 1;
            }
        }
    }
    return 0;
}

long character_sections_keep(unsigned short ch)
{
    unsigned char slot;
    unsigned long i;
    char u32[72];
    unsigned short *hdr;
    char *base;
    unsigned long n;
    unsigned long e;
    unsigned long type;
    unsigned long off;
    long u4;
    CHRDATA *rec;

    if (g_character_slot[ch] != 255) {
        slot = g_character_load_slot[ch];
        rec = &g_characters[slot];
        base = rec->p20;
        n = *(unsigned long *)base;
        for (i = 0; i < n; i++) {
            e = ((unsigned long *)base + i)[1];
            type = (unsigned char)(e >> 24);
            off = e & 0xFFFFFF;
            if (type == 22) {
                rec->p20 = syRealloc(rec->p20, off);
                break;
            }
        }
        base = g_characters[slot].p20;
        n = *(unsigned long *)base;
        for (i = 0; i < n; i++) {
            e = ((unsigned long *)base + i)[1];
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
            g_characters[slot].p0 = 0;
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
        return 1;
    }
    return 0;
}
