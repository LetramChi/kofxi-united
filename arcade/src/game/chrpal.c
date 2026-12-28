/* chrpal.c - a fighter's state requests and palettes: the table of states and their
 * priorities, the palette files (%04x.PAL, ATTR.PAL), the flashing colours and turning
 * a point round another
 * @base 8C0CF05C */
#include "kofxi.h"
#include <mathf.h>

typedef struct {
    long unk[4];
    void *work;                 /* 16 */
} TASK;

/* a member of a team, as far as this file reads it */
typedef struct {
    char unk0[4];
    unsigned char b4;           /* 4: the character */
    char b5;                    /* 5: the colour */
    char b6;                    /* 6: the second colour */
} MEMBER;

/* a small request block */
typedef struct {
    short w0[3];                /* 0 */
    short w6;                   /* 6 */
    short w8;                   /* 8 */
    short w10;                  /* 10 */
    char b12;                   /* 12 */
    char b13;                   /* 13 */
    char b14;                   /* 14 */
} REQ;

/* a fighter's work area, as far as this file reads it */
typedef struct FIGHTER {
    short x;                    /* 0: x */
    short y;                    /* 2: y */
    float z;                    /* 4: z */
    char b8;                    /* 8 */
    char unk9[63];
    long frac_x;                /* 72 */
    long frac_y;                /* 76 */
    char unk80[60];
    char flips;                 /* 140 */
    char unk141[3];
    float scale_x;              /* 144 */
    float scale_y;              /* 148 */
    char unk152[4];
    long l156;                  /* 156 */
    void *p160;                 /* 160 */
    char unk164[32];
    long l196[4];               /* 196: the colour added to each part */
    char unk212[8];
    unsigned long id;           /* 220: side and member */
    char unk224[4];
    unsigned char b228;         /* 228 */
    char unk229[5];
    unsigned short chr;         /* 234: the character */
    char unk236[4];
    short new_action;           /* 240 */
    unsigned short queued_action; /* 242 */
    char unk244[380];
    long l624;                  /* 624 */
    char unk628[24];
    unsigned short w652[3];     /* 652: the states asked for */
    unsigned short w658;        /* 658: the state chosen */
    unsigned short w660;        /* 660: the state before */
    unsigned short w662;        /* 662: the angle of the flash */
    unsigned char b664;         /* 664 */
    unsigned char b665;         /* 665: the step */
    unsigned char b666;         /* 666: flags */
    unsigned char b667;         /* 667: the frame count */
    char x668[3][40];           /* 668 */
    char unk788[72];
    unsigned char b860;         /* 860 */
    unsigned char b861;         /* 861 */
    char unk862[6];
    long throws_who;            /* 868 */
    unsigned char throw_row;    /* 872 */
    char unk873[3];
    unsigned char is_thrown;    /* 876 */
    unsigned char b877;         /* 877 */
    char unk878[6];
    long thrown_by;             /* 884 */
    char unk888[44];
    unsigned short w932;        /* 932 */
    char unk934[230];
    long l1164[3];              /* 1164: flags */
    char unk1176[128];
    long hit_by;                /* 1304 */
    long opponent;              /* 1308 */
    char unk1312[16];
    long throw_flags;           /* 1328 */
    short w1332;                /* 1332 */
    char unk1334[70];
    char b1404;                 /* 1404 */
    char unk1405[95];
    TASK *own_task;             /* 1500: its own task */
    char end_flags[2];
    unsigned short w1506;       /* 1506 */
    char unk1508[8];
    short offset_x;             /* 1516 */
    short offset_y;             /* 1518 */
    char unk1520;
    unsigned char helper_slot;  /* 1521: its helper slot */
} FIGHTER;

/* a step of a state's colour cycle */
typedef struct {
    unsigned char b0;           /* 0: the bank: 0 the fighter's, 1 the attributes', 2 the flashes' */
    unsigned char b1;           /* 1: the row, 255 for the one asked for */
} STEP;

/* the colour request of a part */
typedef struct {
    char unk0[4];
    long l4;                    /* 4: the colour added */
    char unk8[11];
    char b19;                   /* 19: the colour asked for */
} PALREQ;

/* a team member, as the player's slot holds it (32 bytes) */
typedef struct {
    char b0;
    unsigned char b1;           /* 1: the character */
    char unk2[2];
    unsigned char b4;           /* 4: the character chosen */
    unsigned char b5;           /* 5: the colour */
    unsigned char b6;           /* 6: the second colour */
    char unk7[25];
} SLOT;

/* a player's slot, as far as this file reads it (504 bytes) */
typedef struct {
    char unk0[104];
    TASK *tasks[3];             /* 104: the members' tasks */
    char unk116[12];
    TASK *helper_controls[6];   /* 128: the members' helpers, two to a member */
    TASK *helpers[6];           /* 152: the members' parts, two to a member */
    char unk176[76];
    SLOT team[3];               /* 252 */
    char unk348[156];
} PLAYER;

int sprintf(char *s, const char *fmt, ...);
void syMemCopy2(void *d, void *s, long n);
char file_slots_status(long a, long b);
void file_load(char *name, char *buf, void **p);
void free_and_clear(void *p);
void file_slots_clear(void);
void palette_copy_pair(char *src, unsigned char a, unsigned char b, unsigned char c);
void fighter_color_forget(FIGHTER *f);
void fighter_color_ask(FIGHTER *f, long n);

extern short g_8C12F2C8[];
extern void *g_palette_file;
extern char g_file_slots[];
extern PLAYER g_teams[4];
FIGHTER *fighter_of(long attr);
char character_color_byte(unsigned short ch, unsigned char n);
char *character_misc_block(long ch, long n);
extern char g_8C12F310[];
long palette_upload_add(long offset, long count, void *data);
float njSin(long a);
float njCos(long a);

/* a point (12 bytes) */
typedef struct {
    float x;
    float y;
    float z;
} VEC;

/* three angles in degrees */
typedef struct {
    long x;
    long y;
    long z;
} ANG;
void njSetPaletteMode(long mode);
void njSetPaletteData(long offset, long count, void *data);

/* a palette upload waiting for the frame's end (12 bytes) */
typedef struct {
    long offset;                /* 0 */
    long count;                 /* 4 */
    void *data;                 /* 8 */
} PALQ;

/* the work area of the palette viewer */
typedef struct {
    char b0;                    /* 0: the side */
    char unk1;
    short w2;                   /* 2: the member */
} PALVIEW;

extern long g_debug_bits2[];
unsigned short pad_read_board(long a, long b);
long keyboard_function_key(void);
void *file_read(char *name);
long fixed_font_print(long x, ...);
void draw_rectangle(long x, long y, long w, long h, unsigned long col);
void debug_palettes(long x, long y, long row);
extern unsigned char g_character_helpers[][2][2];
long character_load(long n);
TASK *helper_start(TASK *t, unsigned char id, short x, short y);
float depth_next(long attr, char b);
void task_end(TASK *t);
void helpers_end(TASK *t);
void helpers_start(TASK *t);
long helpers_free_count(unsigned long attr);
long helper_find_free(unsigned long attr);
unsigned char *side_work(long side);
TASK *task_start(void (*func)(TASK *t), const char *name, long prio, long size, TASK *parent);
void helper_follow_owner(TASK *t);
void helper_control_frame(TASK *t);
void script_fighter_frame(TASK *t);
extern long g_8C12F420[];
extern long g_8C12F430[];
void helper_body_init(TASK *a, TASK *b);
void fighter_init(long attr, short ch, FIGHTER *f);
void sprite_source_clear(long *p);
long character_data(short ch);
extern char g_common_textures[];
void part_copy(void *d, void *s);
void throw_state_clear(FIGHTER *f);
void throw_escape_flags(FIGHTER *f);
void hit_marks_clear(FIGHTER *f);
void throw_reaction_flags(FIGHTER *f);
#ifdef KOFXI_PORT             /* what it is; SHC gives the ROM's code with the other */
short throw_can_escape(long a, FIGHTER *f, long b);
#else
long throw_can_escape(long a, FIGHTER *f, long b);
#endif
short throw_row(FIGHTER *f, long a, long b, unsigned short *c);
void action_start(FIGHTER *f);
void action_start_own(FIGHTER *f);
void helper_action_start(FIGHTER *f);
TASK *member_task_of(unsigned long attr);
void fighter_check_facing(FIGHTER *f);
void helper_control_hit(TASK *t);
void task_set(void (*func)(TASK *t), TASK *t);
unsigned short screen_edges_passed(FIGHTER *f);
short script_wait_action(FIGHTER *f);
void helper_commands(FIGHTER *f);
TASK *helper_body_task(unsigned long attr, unsigned char n);

/* a state a fighter can be asked for (12 bytes) */
typedef struct {
    unsigned char pri;          /* 0: the priority */
    unsigned char b1;           /* 1 */
    unsigned char b2;           /* 2 */
    unsigned char b3;           /* 3 */
    unsigned char *p4;          /* 4 */
    unsigned char b8;           /* 8: the steps */
    unsigned char b9;           /* 9: the frames a step */
    unsigned char b10;
    unsigned char b11;
} STATE;

extern unsigned char g_8C12F2D4[];
extern unsigned char g_8C12F2D8[];
extern unsigned char g_8C12F2DC[];
extern unsigned char g_8C12F2E0[];
extern unsigned char g_8C12F2E4[];
extern unsigned char g_8C12F2E8[];
extern unsigned char g_8C12F2F0[];
extern unsigned char g_8C12F2F4[];
extern unsigned char g_8C12F2F8[];
extern unsigned char g_8C12F2FC[];
extern unsigned char g_8C12F300[];
extern unsigned char g_8C12F304[];
extern unsigned char g_8C12F308[];
extern unsigned char g_8C12F30C[];

const STATE g_8C111CF8[42] = {
    { 0, 0, 0, 255, 0, 0, 0, 0, 0 },
    { 2, 1, 0, 1, 0, 0, 0, 0, 0 },
    { 2, 1, 1, 0, 0, 0, 0, 0, 0 },
    { 2, 1, 1, 1, 0, 0, 0, 0, 0 },
    { 2, 1, 1, 2, 0, 0, 0, 0, 0 },
    { 2, 1, 1, 3, 0, 0, 0, 0, 0 },
    { 2, 1, 1, 4, 0, 0, 0, 0, 0 },
    { 2, 1, 1, 5, 0, 0, 0, 0, 0 },
    { 2, 1, 1, 6, 0, 0, 0, 0, 0 },
    { 2, 1, 1, 7, 0, 0, 0, 0, 0 },
    { 2, 1, 1, 8, 0, 0, 0, 0, 0 },
    { 2, 1, 1, 9, 0, 0, 0, 0, 0 },
    { 2, 1, 1, 10, 0, 0, 0, 0, 0 },
    { 2, 1, 1, 11, 0, 0, 0, 0, 0 },
    { 2, 1, 1, 12, 0, 0, 0, 0, 0 },
    { 2, 1, 1, 13, 0, 0, 0, 0, 0 },
    { 2, 1, 1, 14, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 7, 0, 0, 0, 0, 0 },
    { 1, 2, 0, 255, g_8C12F2D4, 2, 1, 0, 0 },
    { 1, 2, 0, 255, g_8C12F2D8, 2, 1, 0, 0 },
    { 1, 2, 0, 255, g_8C12F2DC, 2, 1, 0, 0 },
    { 1, 2, 0, 255, g_8C12F2E0, 2, 1, 0, 0 },
    { 1, 2, 0, 255, g_8C12F2E4, 2, 1, 0, 0 },
    { 1, 2, 0, 255, g_8C12F2E8, 4, 3, 0, 0 },
    { 3, 2, 0, 255, g_8C12F2F0, 2, 1, 0, 0 },
    { 3, 2, 0, 255, g_8C12F2F4, 2, 1, 0, 0 },
    { 3, 2, 0, 255, g_8C12F2F8, 2, 1, 0, 0 },
    { 3, 2, 0, 255, g_8C12F2FC, 2, 1, 0, 0 },
    { 3, 2, 0, 255, g_8C12F300, 2, 1, 0, 0 },
    { 3, 2, 0, 255, g_8C12F304, 2, 1, 0, 0 },
    { 1, 3, 0, 0, 0, 0, 0, 0, 0 },
    { 1, 3, 0, 0, 0, 0, 0, 0, 0 },
    { 1, 3, 0, 0, 0, 0, 0, 0, 0 },
    { 3, 2, 0, 255, g_8C12F308, 2, 3, 0, 0 },
    { 1, 3, 2, 0, 0, 0, 0, 0, 0 },
    { 1, 3, 2, 1, 0, 0, 0, 0, 0 },
    { 1, 3, 2, 2, 0, 0, 0, 0, 0 },
    { 1, 3, 2, 3, 0, 0, 0, 0, 0 },
    { 1, 3, 2, 4, 0, 0, 0, 0, 0 },
    { 1, 3, 2, 5, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 4, 0, 0, 0, 0, 0 },
    { 1, 2, 0, 255, g_8C12F30C, 2, 3, 0, 0 },
};

/* the variables, with their sizes at the end of the file: SHC sees no size here */
extern long g_attribute_colors_flags;
extern unsigned short g_palette_uploads_count;
extern PALQ g_palette_uploads[64];
extern long g_8C3654B8;
extern short g_palettes[];
extern short g_attribute_palette[];
extern short g_8C3688BC[];

/* a byte of a character's table 6, or of the default one */
char character_color_byte(unsigned short ch, unsigned char n)
{
    char *p;

    if (ch != 48) {
        if (n >= 15) {
            n &= 15;
        }
        p = character_misc_block(ch, 6);
        if (p) {
            return p[n];
        }
        return g_8C12F310[n];
    }
    return g_8C12F310[n];
}

/* the number of a side's member's object */
long member_palette_no(unsigned long attr)
{
    unsigned long side;
    unsigned long m;

    side = (attr & 12) >> 2;
    m = (attr & 48) >> 4;
    return (side * 3 + m) * 6 + 2;
}

long palette_request_clear(REQ *p, long n)
{
    long i;

    p->b12 = n;
    p->w6 = 0;
    p->w8 = 0;
    for (i = 0; i < 3; i++) {
        p->w0[i] = 0;
    }
    p->b13 = 0;
    p->b14 = 0;
    p->w10 = 0;
    return 1;
}

long fighter_color_init(FIGHTER *f, long n)
{
    f->b664 = n;
    f->w658 = 0;
    f->b665 = 0;
    f->b667 = 0;
    f->b666 = 0;
    f->w662 = 0;
    return 1;
}

void fighter_color_forget(FIGHTER *f)
{
    f->w658 = 0;
}

/* the flashing colours: the first of each row lit, the others not */
long attribute_colors_reset(void)
{
    unsigned long i;
    long j;
    unsigned short v;

    g_attribute_colors_flags = 0;
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 16; j++) {
            v = g_8C12F2C8[i];
            if (j) {
                v |= 0x8000;
            } else {
                v &= 32767;
            }
            g_8C3688BC[i * 16 + j] = v;
        }
    }
    return 1;
}

/* copies a character's two colours into palette bank a and a + 12 */
void palette_copy_pair(char *src, unsigned char a, unsigned char b, unsigned char c)
{
    long i;
    short *p;

    p = &g_palettes[a * 256];
    syMemCopy2(p, (short *)src + b * 256, 256);
    for (i = 0; i < 16; i++) {
        *p = 15855;
        p += 16;
    }
    p = &g_palettes[a * 256 + 3072];
    syMemCopy2(p, (short *)src + c * 256, 256);
    for (i = 0; i < 16; i++) {
        *p = 15855;
        p += 16;
    }
}

/* loads a member's palette file: 1 once in, -1 if it is not there, 0 while it loads */
long member_palette_load(MEMBER *m, char n)
{
    char buf[260];
    long u0[2];

    if (file_slots_status(0, 0) == -1) {
        sprintf(buf, "%04x.PAL", m->b4);
        file_load(buf, g_file_slots, &g_palette_file);
    }
    if (file_slots_status(0, 0) != -2) {
        if (g_palette_file) {
            palette_copy_pair(PORT_ONLY(1 ? port_colours(g_palette_file, m->b4) :) g_palette_file, n, m->b5, m->b6);
            free_and_clear(&g_palette_file);
            file_slots_clear();
            return 1;
        } else {
            file_slots_clear();
            return -1;
        }
    }
    return 0;
}

/* loads the palette of the attributes */
long attribute_palette_load(void)
{
    char buf[260];
    short *p;

    if (file_slots_status(0, 0) == -1) {
        sprintf(buf, "ATTR.PAL");
        file_load(buf, g_file_slots, &g_palette_file);
    }
    if (file_slots_status(0, 0) != -2) {
        if (g_palette_file) {
            p = g_attribute_palette;
            syMemCopy2(p, g_palette_file, 512);
            free_and_clear(&g_palette_file);
            file_slots_clear();
            return 1;
        } else {
            file_slots_clear();
            return -1;
        }
    }
    return 0;
}

/* turns the attributes' colours, one step every four frames */
long attribute_colors_turn(void)
{
    long i;
    long j;
    short v;
    short u4;
    long k;

    if (!(g_attribute_colors_flags & 1)) {
        if (g_8C3654B8 >= 4) {
            for (i = 0; i < 16; i++) {
                k = i * 16;
                v = (&g_attribute_palette[1])[k];
                for (j = 2; j < 16; j++) {
                    g_attribute_palette[k + j - 1] = g_attribute_palette[k + j];
                }
                (&g_attribute_palette[15])[k] = v;
            }
            g_8C3654B8 = 0;
        }
        g_8C3654B8++;
    }
    return 0;
}

/* chooses the state of highest priority among those asked for */
void fighter_color_choose(FIGHTER *f)
{
    long i;

    fighter_color_forget(f);
    for (i = 0; i < 3; i++) {
        fighter_color_ask(f, f->w652[i]);
    }
}

/* asks for state n: it is chosen if no state of higher priority was */
void fighter_color_ask(FIGHTER *f, long n)
{
    unsigned char cur;

    cur = f->w658;
    if (g_8C111CF8[cur].pri <= g_8C111CF8[n].pri) {
        f->w658 = n;
    }
}

void palette_request(REQ *p, long i, long v)
{
    p->w0[i] = v;
}

/* the colours of a part of a fighter for this frame: its palette row, from the state asked
 * for (kind, or 30 for the state of the fighter it belongs to); returns the row */
unsigned short fighter_color_row(FIGHTER *f, PALREQ *q, unsigned char base, unsigned char kind)
{
    unsigned char k;
    unsigned short w;
    unsigned short w2;
    long u44;
    STATE *st;
    STEP *e;
    unsigned char sel;
    char flag = 0;
    long u28;
    FIGHTER *g;
    unsigned long attr;
    long ch;
    long ch2;
    long off = 0;
    unsigned char v7;
    unsigned char v6;
    unsigned char v5;
    unsigned char s;
    unsigned char col;

    col = q->b19;
    if (!(f->b666 & 1)) {
        if (f->w660 != f->w658) {
            f->w662 = 0;
            f->b665 = 0;
            f->b667 = 0;
            for (k = 0; k < 4; k++) {
                f->l196[k] = 0;
            }
        }
    }
    if (kind == 30) {
        g = fighter_of(f->id);
        f->b665 = g->b665;
        st = &g_8C111CF8[g->w658];
    } else {
        st = &g_8C111CF8[kind];
    }
    if (f->id & 0x01E03C00 && f->w1506 & 0x8000) {
        attr = f->w1506 & 63;
        ch = g_teams[(attr & 12) >> 2].team[(attr & 48) >> 4].b1;
    } else if (f->id & 0x01E08000) {
        g = fighter_of(f->id);
        attr = g->id;
        ch = g->chr;
    } else {
        attr = f->id;
        ch = f->chr;
    }
    ch2 = g_teams[(attr & 12) >> 2].team[(attr & 48) >> 4].b1;
    if (ch != ch2) {
        attr = attr & -256 | f->b228;
        off = 3072;
    }
    v5 = character_color_byte(ch, col);
    v7 = v5 & 127;
    v6 = v5 >> 7 & 1;
    switch (attr & -256) {
    case 0x80000:
        col &= 15;
        w = base + v7;
        flag = 0;
        break;
    case 0x10000:
    case 0x20000:
    case 0x40000:
        w = base + col;
        flag = 0;
        break;
    case 16384:
        w = base + col;
        flag = 0;
        break;
    case 0x100000:
        col = 0;
        w = base + 1;
        w2 = ((attr & 12) >> 2) * 3 + ((attr & 48) >> 4);
        flag = 1;
        break;
    default:
        col &= 15;
        w = base + v7;
        w2 = ((attr & 12) >> 2) * 3 + ((attr & 48) >> 4);
        flag = 1;
        break;
    }
    if (flag) {
        if (!v6) {
            q->l4 = 0;
            palette_upload_add(w * 16, 16, &g_palettes[(w2 << 8) + col * 16 + off]);
        } else {
            switch (st->b1) {
            case 0:
                q->l4 = 0;
                palette_upload_add(w * 16, 16, &g_palettes[(w2 << 8) + col * 16 + off]);
                if (w == base + 1) {
                    break;
                }
                break;
            case 1:
                q->l4 = 0;
                switch (st->b2) {
                case 0:
                    palette_upload_add(w * 16, 16, &g_palettes[(w2 << 8) + st->b3 * 16 + off]);
                    break;
                case 1:
                    palette_upload_add(w * 16, 16, &g_attribute_palette[st->b3 * 16]);
                    break;
                case 2:
                    palette_upload_add(w * 16, 16, &g_8C3688BC[st->b3 * 16]);
                    break;
                }
                break;
            case 2:
                q->l4 = 0;
                if (!(f->b666 & 1)) {
                    f->b666 |= 1;
                    if (!(f->b667 % st->b9)) {
                        f->b665++;
                    }
                    f->b667++;
                }
                sel = f->b665 % st->b8;
                e = (STEP *)st->p4 + sel;
                switch (e->b0) {
                case 0:
                    if (e->b1 != 255) {
                        palette_upload_add(w * 16, 16, &g_palettes[(w2 << 8) + e->b1 * 16 + off]);
                    } else {
                        palette_upload_add(w * 16, 16, &g_palettes[(w2 << 8) + col * 16 + off]);
                    }
                    break;
                case 1:
                    palette_upload_add(w * 16, 16, &g_attribute_palette[e->b1 * 16]);
                    break;
                case 2:
                    palette_upload_add(w * 16, 16, &g_8C3688BC[e->b1 * 16]);
                    break;
                }
                break;
            case 3:
                if (!(f->b666 & 1)) {
                    f->b665++;
                }
                sel = f->b665 % 3;
                switch (st->b2) {
                case 0:
                    palette_upload_add(w * 16, 16, &g_palettes[(w2 << 8) + st->b3 * 16 + off]);
                    break;
                case 1:
                    palette_upload_add(w * 16, 16, &g_attribute_palette[st->b3 * 16]);
                    break;
                case 2:
                    palette_upload_add(w * 16, 16, &g_8C3688BC[st->b3 * 16]);
                    break;
                }
                if (sel == 1) {
                    if (!(f->b666 & 1)) {
                        f->w662 += 10;
                        f->w662 = f->w662 % 360;
                    }
                    s = fabsf(njSin(f->w662 * 182.04445f) * 200.0f);
                    q->l4 = s >> 1 << 8 | s << 16;
                }
                if (!(f->b666 & 1)) {
                    f->b666 |= 1;
                }
                break;
            }
        }
    }
    for (k = 0; k < 4; k++) {
        f->l196[k] = q->l4;
    }
    return w;
}

/* empties the palette uploads */
void palette_uploads_clear(void)
{
    long i;

    g_palette_uploads_count = 0;
    for (i = 0; i < 64; i++) {
        g_palette_uploads[i].offset = 0;
        g_palette_uploads[i].count = 0;
        g_palette_uploads[i].data = 0;
    }
}

/* adds a palette upload, or changes the data of the same one already there */
long palette_upload_add(long offset, long count, void *data)
{
    long n;
    long i;

    n = g_palette_uploads_count;
    if (n == 64) {
        return -1;
    }
    for (i = 0; i < n; i++) {
        if (g_palette_uploads[i].offset == offset && g_palette_uploads[i].count == count) {
            if (g_palette_uploads[i].data == data) {
                return -1;
            } else {
                g_palette_uploads[i].data = data;
            }
            return -1;
        }
    }
    g_palette_uploads[n].offset = offset;
    g_palette_uploads[n].count = count;
    g_palette_uploads[n].data = data;
    g_palette_uploads_count++;
    return 0;
}

/* uploads the palettes */
void palette_uploads_do(void)
{
    long i;
    long n;
    PALQ *p;

    n = g_palette_uploads_count;
    for (i = 0; i < n; i++) {
        njSetPaletteMode(0);
        p = &g_palette_uploads[i];
        njSetPaletteData(p->offset, p->count, p->data);
    }
}

/* a flat rectangle */
void draw_rectangle(long x, long y, long w, long h, unsigned long col)
{
    NJS_POLYGON_VTX v[4];

    v[0].x = x;
    v[0].y = y;
    v[0].z = 16.5f;
    v[0].col = col;
    v[1].x = x;
    v[1].y = y + h;
    v[1].z = v[0].z;
    v[1].col = col;
    v[2].x = x + w;
    v[2].y = y;
    v[2].z = v[0].z;
    v[2].col = col;
    v[3].x = x + w;
    v[3].y = y + h;
    v[3].z = v[0].z;
    v[3].col = col;
    njDrawPolygon(v, 4, 1);
}

/* SNK's palette viewer: a row of the fighters' palettes and the same row of the second ones */
void debug_palettes(long x, long y, long row)
{
    long u48 = 0;
    long i = 0;
    long j = 0;
    long r;
    long g;
    long b;
    unsigned short v;
    short u24;
    long px;
    long py;
    long u8[2];
    unsigned long col;
    long idx;

    py = y;
    i = 0;
    for (i = 0; i < 16; i++) {
        px = x;
        for (j = 0; j < 16; j++) {
            idx = (row << 8) + i * 16 + j;
            v = g_palettes[idx];
            r = (v >> 10 & 31) << 3;
            g = (v >> 5 & 31) << 3;
            b = (v & 31) << 3;
            col = r << 16 | g << 8 | b | 0xFF000000;
            draw_rectangle(px, py, 8, 8, col);
            v = g_palettes[idx + 3072];
            r = (v >> 10 & 31) << 3;
            g = (v >> 5 & 31) << 3;
            b = (v & 31) << 3;
            col = r << 16 | g << 8 | b | 0xFF000000;
            draw_rectangle(px, py + 136, 8, 8, col);
            px += 8;
        }
        py += 8;
    }
}

void debug_palettes_start(TASK *t)
{
    PALVIEW *p;

    p = t->work;
    p->b0 = 0;
    p->w2 = 0;
    return;
}

/* the palette viewer's task: picks a side and member, loads another colour, shows it */
void debug_palettes_task(TASK *t)
{
    PALVIEW *p;
    long u348 = 0;
    long u344 = 0;
    long u340 = 0;
    long u336 = 0;
    unsigned short keys;
    short u332;
    char buf2[64];
    long data;
    void *pal;
    char name[256];
    long idx;

    p = t->work;
    if (g_debug_bits2[0] & 128) {
        keys = pad_read_board(2, 2);
        if (keys & 1) {
            p->b0--;
            if (p->b0 <= -1) {
                p->b0 = 3;
            }
        }
        if (keys & 2) {
            p->b0++;
            if (p->b0 >= 4) {
                p->b0 = 0;
            }
        }
        if (keys & 4) {
            p->w2--;
            if (p->w2 <= -1) {
                p->w2 = 2;
            }
        }
        if (keys & 8) {
            p->w2++;
            if (p->w2 >= 3) {
                p->w2 = 0;
            }
        }
        data = keyboard_function_key();
        if (data != -1) {
            sprintf(name, "%04x.PAL", g_teams[p->b0].team[p->w2].b4);
            pal = file_read(name);
            if (pal) {
                idx = p->b0 * 3 + p->w2;
                g_teams[p->b0].team[p->w2].b5 = data;
                g_teams[p->b0].team[p->w2].b6 = data;
                palette_copy_pair(pal, idx, data, data);
                free_and_clear(&pal);
            }
        }
        sprintf(buf2, "SIDE %02d:%02d:%02X", p->b0, p->w2, g_teams[p->b0].team[p->w2].b5);
        fixed_font_print(2, 6, buf2);
        debug_palettes(10, 128, p->b0 * 4 + p->w2);
    }
}

/* the task of a member's part n */
long helper_task(unsigned long attr, unsigned char n)
{
    unsigned char side;
    unsigned char m;
    long r;

    side = (attr & 12) >> 2;
    m = (attr & 48) >> 4 << 1;
    r = (long)g_teams[side].helpers[m + n];
    if (r) {
        return r;
    }
    return 0;
}

/* its work area */
void *helper_work(unsigned long attr, unsigned char n)
{
    TASK *t;

    t = (TASK *)helper_task(attr, n);
    if (t) {
        return t->work;
    }
    return 0;
}

/* sets the value at 242 of a member's part n */
long helper_ask_action(unsigned long attr, unsigned char n, short v)
{
    unsigned char side;
    unsigned char m;
    short u8;
    TASK *t;
    FIGHTER *w;

    if (attr & 768) {
        side = (attr & 12) >> 2;
        m = (attr & 48) >> 4 << 1;
        t = g_teams[side].helpers[m + n];
        if (!t) {
            return 0;
        }
        w = t->work;
        w->queued_action = v;
    }
    return 1;
}

/* the free helpers of a member */
long helpers_free_count(unsigned long attr)
{
    long i;
    long cnt;
    unsigned char side;
    unsigned char m;

    side = (attr & 12) >> 2;
    m = (attr & 48) >> 4 << 1;
    cnt = 0;
    for (i = m; i < m + 2; i++) {
        if (!g_teams[side].helper_controls[i]) {
            cnt++;
        }
    }
    return cnt;
}

/* the first free helper of a member */
long helper_find_free(unsigned long attr)
{
    long i;
    unsigned char side;
    unsigned char m;

    side = (attr & 12) >> 2;
    m = (attr & 48) >> 4 << 1;
    for (i = m; i < m + 2; i++) {
        if (!g_teams[side].helper_controls[i]) {
            return i;
        }
    }
    return i;
}

/* whether a character's helper n is loaded (or it has none) */
long helper_load(long ch, unsigned char n)
{
    unsigned char id;

    id = g_character_helpers[ch][n][0];
    if (id != 255) {
        if (character_load(id)) {
            return 1;
        }
    } else {
        return 1;
    }
    return 0;
}

/* starts a fighter's helpers */
void helpers_start(TASK *t)
{
    long i;
    TASK *tk;
    FIGHTER *f;
    unsigned char id;

    f = t->work;
    for (i = 0; i < 2; i++) {
        id = g_character_helpers[f->chr][i][0];
        if (id != 255) {
            tk = helper_start(t, id, 0, 0);
            if (tk) {
                f = tk->work;
                f->new_action = 0;
                if (g_character_helpers[f->chr][i][1]) {
                    f->b8 = 1;
                } else {
                    f->b8 = 2;
                }
                f->z = depth_next(f->id, f->b8);
            }
        }
    }
}

/* ends a fighter's helpers and parts */
void helpers_end(TASK *t)
{
    long i;
    unsigned char side;
    unsigned char m;
    TASK *tk;
    FIGHTER *f;

    f = t->work;
    side = (f->id & 12) >> 2;
    m = (f->id & 48) >> 4 << 1;
    for (i = m; i < m + 2; i++) {
        tk = g_teams[side].helper_controls[i];
        if (tk) {
            task_end(tk);
            g_teams[side].helper_controls[i] = 0;
        }
        tk = g_teams[side].helpers[i];
        if (tk) {
            task_end(tk);
            g_teams[side].helpers[i] = 0;
        }
    }
}

/* starts a fighter's helpers again */
void helpers_restart(TASK *t)
{
    helpers_end(t);
    helpers_start(t);
}

/* starts a helper of a fighter (an animal): its control task and its body */
TASK *helper_start(TASK *t, unsigned char id, short x, short y)
{
    short u36;
    TASK *ctl;
    TASK *tk;
    FIGHTER *f;
    FIGHTER *w;
    struct { char unk0[4]; unsigned char b4[4]; } *p;
    char flag;
    char u12[3];
    FIGHTER *w2;
    long slot;
    unsigned char side;
    char u2;
    short cnt;

    flag = 0;
    f = t->work;
    side = (f->id & 12) >> 2;
    cnt = helpers_free_count(f->id);
    if (!cnt) {
        return 0;
    }
    p = (void *)side_work((f->id & 12) >> 2);
    if (p) {
        if (p->b4[(f->id & 48) >> 4] == 5) {
            flag = 1;
        }
    }
    if (flag) {
        ctl = task_start(helper_follow_owner, "ANIMAL_CTL", g_8C12F420[side], 1548, t);
    } else {
        ctl = task_start(helper_control_frame, "ANIMAL_CTL", g_8C12F420[side], 1548, t);
    }
    if (!ctl) {
        return 0;
    }
    slot = helper_find_free(f->id);
    g_teams[side].helper_controls[slot] = ctl;
    w = ctl->work;
    w->id = *(unsigned char *)&f->id | 0x8000;
    w->helper_slot = slot;
    tk = task_start(script_fighter_frame, "ANIMAL", g_8C12F430[side], 1548, t);
    if (!tk) {
        task_end(ctl);
        return 0;
    }
    g_teams[side].helpers[slot] = tk;
    f = tk->work;
    f->own_task = tk;
    f->chr = id;
    f->helper_slot = slot;
    helper_body_init(tk, t);
    if (flag) {
        f->queued_action = 11;
    } else {
        f->queued_action = 0;
    }
    PORT_ONLY(w2 = f;)          /* SHC does the left side first */
    (w2 = f)->x = w2->x + x;
    w2->y = w2->y + y;
    return tk;
}

/* a helper's body takes the place and look of its control */
void helper_body_init(TASK *a, TASK *b)
{
    long i;
    FIGHTER *g;
    FIGHTER *f;
    long attr;
    short ch;

    f = a->work;
    g = b->work;
    attr = *(unsigned char *)&g->id | 0x8000;
    ch = f->chr;
    fighter_init(attr, ch, f);
    f->scale_x = g->scale_x;
    f->scale_y = g->scale_y;
    f->offset_x = 0;
    f->offset_y = 0;
    f->flips = g->flips;
    f->flips |= 60;
    f->x = g->x;
    f->y = g->y;
    f->frac_x = 0;
    f->frac_y = 0;
    f->z = g->z + -0.0010000001f;
    sprite_source_clear(&f->l156);
    f->l156 = character_data(f->chr);
    f->p160 = g_common_textures;
    for (i = 0; i < 3; i++) {
        part_copy(f->x668[i], g->x668[i]);
    }
}

/* a member's part n */
TASK *helper_body_task(unsigned long attr, unsigned char n)
{
    long side;

    side = (attr & 12) >> 2;
    return g_teams[side].helpers[n];
}

/* a helper's control reads the commands of its owner */
void helper_commands(FIGHTER *f)
{
    unsigned short a;
    short r;
    FIGHTER *g;
    long p;
    short v;

    a = 0;
    r = -1;
    if (f->is_thrown == 1) {
        throw_state_clear(f);
        f->hit_by = f->thrown_by;
        v = f->b877 & 127;
        throw_escape_flags(f);
        p = f->hit_by;
        f->l1164[2] |= 1;
        f->throw_flags |= 1;
        hit_marks_clear(f);
        f->w1332 = a;
        return;
    }
    if (f->b860 == 1) {
        throw_state_clear(f);
        f->hit_by = f->throws_who;
        p = f->hit_by;
        v = f->b861 & 127;
        if (f->throw_row >= 112) {
            f->opponent = f->throws_who;
            r = throw_row(f, 0, f->throw_row - 112, &a);
            switch ((a & 0xC000) >> 14) {
            case 0:
                g = g_teams[(f->id & 12) >> 2].tasks[(f->id & 48) >> 4]->work;
                g->new_action = r;
                action_start(g);
                break;
            case 1:
                f->new_action = r;
                action_start_own(f);
                break;
            case 2:
                f->new_action = r;
                action_start_own(f);
                break;
            case 3:
                f->new_action = r;
                helper_action_start(f);
                break;
            }
        }
        throw_reaction_flags(f);
        if (!throw_can_escape(f->throws_who, f, f->b861)) {
            f->l1164[2] |= 0x80000;
        }
        hit_marks_clear(f);
        return;
    }
}

/* a helper's control: follows its body and the owner's state */
void helper_control_frame(TASK *t)
{
    short s;
    short u76;
    TASK *x;
    FIGHTER *xw;
    TASK *tk;
    FIGHTER *f;
    FIGHTER *g;
    long u4[13];
    struct { char unk0[4]; unsigned char b4[4]; } *q;

    f = t->work;
    tk = helper_body_task(f->id, f->helper_slot);
    g = tk->work;
    x = member_task_of(g->id);
    xw = x->work;
    fighter_check_facing(g);
    q = (void *)side_work((g->id & 12) >> 2);
    if (g->b1404 >= 0) {
        task_set(helper_control_hit, t);
    } else if (q->b4[(g->id & 48) >> 4] == 5) {
        if (screen_edges_passed(g)) {
            task_set(helper_follow_owner, t);
            g->l624 |= 4;
            g->w932 |= 128;
            g->queued_action = 11;
        }
    } else {
        g->l624 &= -5;
        g->w932 &= 0xFF7F;
    }
    helper_commands(g);
    s = script_wait_action(g);
    if (s != -1) {
        g->new_action = s;
        helper_action_start(g);
        return;
    }
    if (g->queued_action != 0xFFFF) {
        g->new_action = g->queued_action;
        helper_action_start(g);
    }
}

/* the same when the owner's state makes the helper follow it */
void helper_follow_owner(TASK *t)
{
    short s;
    FIGHTER *x;
    TASK *tk;
    FIGHTER *f;
    FIGHTER *g;

    f = t->work;
    tk = helper_body_task(f->id, f->helper_slot);
    g = tk->work;
    x = fighter_of(g->id);
    fighter_check_facing(g);
    g->x = x->x;
    g->frac_x = 0;
    g->flips = x->flips;
    s = script_wait_action(g);
    if (s != -1) {
        g->new_action = s;
        helper_action_start(g);
        return;
    }
    if (g->queued_action != 0xFFFF) {
        g->new_action = g->queued_action;
        helper_action_start(g);
    }
    if (x->l1164[0] & 0x8000) {
        g->l624 |= 4;
        g->w932 |= 128;
    } else {
        g->l624 &= -5;
        g->w932 &= 0xFF7F;
        task_set(helper_control_frame, t);
    }
}

/* a helper's control while the helper is hit */
void helper_control_hit(TASK *t)
{
    short s;
    short u72;
    TASK *x;
    FIGHTER *xw;
    TASK *tk;
    FIGHTER *f;
    FIGHTER *g;
    long u0[13];

    f = t->work;
    tk = helper_body_task(f->id, f->helper_slot);
    g = tk->work;
    x = member_task_of(g->id);
    xw = x->work;
    fighter_check_facing(g);
    g->l624 |= 4;
    g->w932 |= 128;
    helper_commands(g);
    s = script_wait_action(g);
    if (s != -1) {
        g->new_action = s;
        helper_action_start(g);
        return;
    }
    if (!g->b1404) {
        g->l624 |= 4;
        g->w932 |= 128;
        if (!(g->l1164[2] & 0x10000)) {
            g->queued_action = 11;
        }
        g->l1164[2] |= 0x10000;
    } else {
        g->b1404--;
        if (g->b1404 & 2) {
            g->l624 &= -5;
        } else {
            g->l624 |= 4;
        }
    }
    if (g->queued_action != 0xFFFF) {
        g->new_action = g->queued_action;
        helper_action_start(g);
    }
}

/* turns point p round base by the angles ang (x, y, z, in degrees) into out */
void point_turn(VEC *base, VEC *p, ANG *ang, VEC *out)
{
    VEC a;
    VEC b;
    VEC c;
    VEC d;
    float s0;
    float c0;
    float s1;
    float c1;
    float s2;
    float c2;

    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
    b.x = 0.0f;
    b.y = 0.0f;
    b.z = 0.0f;
    c.x = 0.0f;
    c.y = 0.0f;
    c.z = 0.0f;
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    d.x = p->x - base->x;
    d.y = p->y - base->y;
    d.z = p->z - base->z;
    s0 = njSin(ang->x * 182.04445f);
    c0 = njCos(ang->x * 182.04445f);
    s1 = njSin(ang->y * 182.04445f);
    c1 = njCos(ang->y * 182.04445f);
    s2 = njSin(ang->z * 182.04445f);
    c2 = njCos(ang->z * 182.04445f);
    a.x = d.x;
    a.y = d.y * c0 - d.z * s0;
    a.z = d.y * s0 + d.z * c0;
    b.x = a.z * s1 + a.x * c1;
    b.y = a.y;
    b.z = a.z * c1 - a.x * s1;
    c.x = b.x * c2 - b.y * s2;
    c.y = b.x * s2 + b.y * c2;
    c.z = b.z;
    out->x = c.x;
    out->y = c.y;
    out->z = c.z;
    out->x += base->x;
    out->y += base->y;
    out->z += base->z;
}

/* the data */
void *g_palette_file = 0;
short g_8C12F2C8[] = { 32767, 0, 31744, 31, 992, 32736 };
unsigned char g_8C12F2D4[4] = { 0, 255, 1, 15 };
unsigned char g_8C12F2D8[4] = { 0, 255, 1, 16 };
unsigned char g_8C12F2DC[4] = { 0, 255, 1, 17 };
unsigned char g_8C12F2E0[4] = { 0, 255, 0, 3 };
unsigned char g_8C12F2E4[4] = { 0, 255, 0, 4 };
unsigned char g_8C12F2E8[8] = { 0, 5, 0, 6, 0, 7, 0, 6 };
unsigned char g_8C12F2F0[4] = { 0, 255, 2, 0 };
unsigned char g_8C12F2F4[4] = { 0, 255, 2, 1 };
unsigned char g_8C12F2F8[4] = { 0, 255, 2, 2 };
unsigned char g_8C12F2FC[4] = { 0, 255, 2, 3 };
unsigned char g_8C12F300[4] = { 0, 255, 2, 4 };
unsigned char g_8C12F304[4] = { 0, 255, 2, 5 };
unsigned char g_8C12F308[4] = { 0, 255, 0, 4 };
unsigned char g_8C12F30C[4] = { 0, 0, 0, 3 };
char g_8C12F310[] = { -128, -127, 2, 3, 4, 5, 6, 7, 2, 3, 4, 5, 6, 7, 2, 3 };
unsigned char g_character_helpers[][2][2] = {
    { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } },
    { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } },
    { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } }, { { 40, 0 }, { 255, 0 } },
    { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } },
    { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } },
    { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } },
    { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } },
    { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } },
    { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } },
    { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } },
    { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } },
    { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } },
    { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } },
    { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } },
    { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } },
    { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } },
    { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } },
    { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } },
    { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } },
    { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } },
    { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } }, { { 255, 0 }, { 255, 0 } },
    { { 255, 0 }, { 255, 0 } }
};
long g_8C12F420[] = { 23, 24, 25, 26 };
long g_8C12F430[] = { 27, 28, 29, 30 };

/* the file's variables, in the order they have in RAM (8C3651B0-8C36897C) */
long g_attribute_colors_flags;
unsigned short g_palette_uploads_count;
PALQ g_palette_uploads[64];
long g_8C3654B8;
short g_palettes[6144];
short g_attribute_palette[512];
short g_8C3688BC[96];
