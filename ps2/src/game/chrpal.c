/* chrpal.c - a fighter's state requests and palettes: the table of states and their
 * priorities, the palette files (%04x.PAL, ATTR.PAL), the flashing colours and turning
 * a point round another
 * From kofxi-atomiswave's src/game/chrpal.c, the same game on another board. */
#include "game/kofxi.h"
#include "game/lib.h"

typedef struct {
    int unk[4];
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
    int frac_x;                /* 72 */
    int frac_y;                /* 76 */
    char unk80[60];
    unsigned char flips;                 /* 140 */
    char unk141[3];
    float scale_x;              /* 144 */
    float scale_y;              /* 148 */
    char unk152[4];
    int l156;                  /* 156 */
    void *p160;                 /* 160 */
    char unk164[32];
    int l196[4];               /* 196: the colour added to each part */
    char unk212[8];
    unsigned int id;           /* 220: side and member */
    char unk224[4];
    unsigned char b228;         /* 228 */
    char unk229[5];
    unsigned short chr;         /* 234: the character */
    char unk236[4];
    short new_action;           /* 240 */
    unsigned short queued_action; /* 242 */
    char unk244[380];
    int l624;                  /* 624 */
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
    int throws_who;            /* 868 */
    unsigned char throw_row;    /* 872 */
    char unk873[3];
    unsigned char is_thrown;    /* 876 */
    unsigned char b877;         /* 877 */
    char unk878[6];
    int thrown_by;             /* 884 */
    char unk888[44];
    unsigned short w932;        /* 932 */
    char unk934[230];
    int l1164[3];              /* 1164: flags */
    char unk1176[128];
    int hit_by;                /* 1304 */
    int opponent;              /* 1308 */
    char unk1312[16];
    int throw_flags;           /* 1328 */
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
    int l4;                    /* 4: the colour added */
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
    char unk0[120];
    TASK *tasks[3];              /* 104: the members' tasks */ /* +0x78 here */
    char unk84[12];
    TASK *helper_controls[6];    /* 128: the members' helpers, two to a member */ /* +0x90 here */
    TASK *helpers[6];            /* 152: the members' parts, two to a member */ /* +0xA8 here */
    char unkC0[140];
    SLOT team[3];                /* 252 */ /* +0x14C here */
    char unk1AC[156];
} PLAYER;                       /* 0x248 bytes; a field's name carries its place on the arcade */

int sprintf(char *s, const char *fmt, ...);
void syMemCopy2(void *d, void *s, int n);
int file_slots_status(int a, int b);
void file_load(char *name, char *buf, void **p);
void free_and_clear(void *p);
void file_slots_clear(void);
void palette_copy_pair(char *src, unsigned char a, unsigned char b, unsigned char c);
void fighter_color_forget(FIGHTER *f);
void fighter_color_ask(FIGHTER *f, int n);

extern short D_0035C258[];
extern void *g_palette_file;
extern char g_file_slots[];
extern PLAYER teams[4];
FIGHTER *fighter_of(int attr);
unsigned char character_color_byte(unsigned short ch, unsigned char n);
char *character_misc_block(int ch, int n);
extern char D_0035C2E0[];
int palette_upload_add(int offset, int count, void *data);
float njSin(int a);
float njCos(int a);

/* a point (12 bytes) */
typedef struct {
    float x;
    float y;
    float z;
} VEC;

/* three angles in degrees */
typedef struct {
    int x;
    int y;
    int z;
} ANG;
void njSetPaletteMode(int mode);
void njSetPaletteData(int offset, int count, void *data);

/* a palette upload waiting for the frame's end (12 bytes) */
typedef struct {
    int offset;                /* 0 */
    int count;                 /* 4 */
    void *data;                 /* 8 */
} PALQ;

/* the work area of the palette viewer */
typedef struct {
    char b0;                    /* 0: the side */
    char unk1;
    short w2;                   /* 2: the member */
} PALVIEW;

extern int g_debug_bits2[];
unsigned short pad_read_board(int a, int b);
int keyboard_function_key(void);
void *file_read(char *name);
int fixed_font_print(int x, ...);
void draw_rectangle(int x, int y, int w, int h, unsigned int col);
void debug_palettes(int x, int y, int row);
extern unsigned char g_character_helpers[][2][2];
int character_load(int n);
TASK *helper_start(TASK *t, unsigned char id, short x, short y);
float depth_next(int attr, unsigned char b);
void task_end(TASK *t);
void helpers_end(TASK *t);
void helpers_start(TASK *t);
int helpers_free_count(unsigned int attr);
int helper_find_free(unsigned int attr);
unsigned char *side_work(int side);
TASK *task_start(void (*func)(TASK *t), const char *name, int prio, int size, TASK *parent);
void helper_follow_owner(TASK *t);
void helper_control_frame(TASK *t);
void script_fighter_frame(TASK *t);
extern int D_00361EF0[];
extern int D_00361F00[];
void helper_body_init(TASK *a, TASK *b);
void fighter_init(int attr, unsigned short ch, FIGHTER *f);
void sprite_source_clear(int *p);
int character_data(unsigned short ch);
extern char g_common_textures[];
void part_copy(void *d, void *s);
void throw_state_clear(FIGHTER *f);
void throw_escape_flags(FIGHTER *f);
void hit_marks_clear(FIGHTER *f);
void throw_reaction_flags(FIGHTER *f);
int throw_can_escape(int a, FIGHTER *f, int b);
short throw_row(FIGHTER *f, int a, int b, unsigned short *c);
void action_start(FIGHTER *f);
void action_start_own(FIGHTER *f);
void helper_action_start(FIGHTER *f);
TASK *member_task_of(unsigned int attr);
void fighter_check_facing(FIGHTER *f);
void helper_control_hit(TASK *t);
void object_set_function(void (*func)(TASK *t), TASK *t);
unsigned short screen_edges_passed(FIGHTER *f);
short script_wait_action(FIGHTER *f);
void helper_commands(FIGHTER *f);
TASK *helper_body_task(unsigned int attr, unsigned char n);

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

extern unsigned char D_0035C268[];
extern unsigned char D_0035C270[];
extern unsigned char D_0035C278[];
extern unsigned char D_0035C280[];
extern unsigned char D_0035C288[];
extern unsigned char D_0035C290[];
extern unsigned char D_0035C298[];
extern unsigned char D_0035C2A0[];
extern unsigned char D_0035C2A8[];
extern unsigned char D_0035C2B0[];
extern unsigned char D_0035C2B8[];
extern unsigned char D_0035C2C0[];
extern unsigned char D_0035C2C8[];
extern unsigned char D_0035C2D0[];

const STATE D_003DC1C0[42] = {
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
    { 1, 2, 0, 255, D_0035C268, 2, 1, 0, 0 },
    { 1, 2, 0, 255, D_0035C270, 2, 1, 0, 0 },
    { 1, 2, 0, 255, D_0035C278, 2, 1, 0, 0 },
    { 1, 2, 0, 255, D_0035C280, 2, 1, 0, 0 },
    { 1, 2, 0, 255, D_0035C288, 2, 1, 0, 0 },
    { 1, 2, 0, 255, D_0035C290, 4, 3, 0, 0 },
    { 3, 2, 0, 255, D_0035C298, 2, 1, 0, 0 },
    { 3, 2, 0, 255, D_0035C2A0, 2, 1, 0, 0 },
    { 3, 2, 0, 255, D_0035C2A8, 2, 1, 0, 0 },
    { 3, 2, 0, 255, D_0035C2B0, 2, 1, 0, 0 },
    { 3, 2, 0, 255, D_0035C2B8, 2, 1, 0, 0 },
    { 3, 2, 0, 255, D_0035C2C0, 2, 1, 0, 0 },
    { 1, 3, 0, 0, 0, 0, 0, 0, 0 },
    { 1, 3, 0, 0, 0, 0, 0, 0, 0 },
    { 1, 3, 0, 0, 0, 0, 0, 0, 0 },
    { 3, 2, 0, 255, D_0035C2C8, 2, 3, 0, 0 },
    { 1, 3, 2, 0, 0, 0, 0, 0, 0 },
    { 1, 3, 2, 1, 0, 0, 0, 0, 0 },
    { 1, 3, 2, 2, 0, 0, 0, 0, 0 },
    { 1, 3, 2, 3, 0, 0, 0, 0, 0 },
    { 1, 3, 2, 4, 0, 0, 0, 0, 0 },
    { 1, 3, 2, 5, 0, 0, 0, 0, 0 },
    { 1, 1, 0, 4, 0, 0, 0, 0, 0 },
    { 1, 2, 0, 255, D_0035C2D0, 2, 3, 0, 0 },
};

/* the variables, with their sizes at the end of the file: SHC sees no size here */
extern int g_attribute_colors_flags;
extern unsigned short g_palette_uploads_count;
extern PALQ g_palette_uploads[64];
extern int D_004151F0;
extern short g_8C3654BC[];
extern unsigned short g_attribute_palette[];
extern short D_00411D20[];

extern unsigned char D_009BDCA0;
extern unsigned char D_009BDEE8;
extern unsigned char D_0035C2F0[];
extern void *g_palette_file;
void *file_part(int a, int b);
void fighter_palette_load(void *p, unsigned char n, int a, unsigned char b, unsigned char c);

/* a byte of a character's table 6, or of the default one */
unsigned char character_color_byte(unsigned short ch, unsigned char n)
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
        return D_0035C2E0[n];
    }
    return D_0035C2E0[n];
}

/* the number of a side's member's object */
int member_palette_no(unsigned int attr)
{
    unsigned int side;
    unsigned int m;

    side = (attr & 12) >> 2;
    m = (attr & 48) >> 4;
    return (side * 3 + m) * 6 + 2;
}

int palette_request_clear(REQ *p, int n)
{
    int i;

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

void fighter_color_forget(FIGHTER *f)
{
    f->w658 = 0;
}

/* the flashing colours: the first of each row lit, the others not */
int attribute_colors_reset(void)
{
    int i;
    int j;
    unsigned short v;

    g_attribute_colors_flags = 0;
    for (i = 0; (unsigned int)i < 6; i++) {
        for (j = 0; j < 16; j++) {
            v = D_0035C258[i];
            if (j) {
                v |= 0x8000;
            } else {
                v &= 32767;
            }
            D_00411D20[i * 16 + j] = v;
        }
    }
    return 1;
}

int member_palette_load(MEMBER *m, unsigned char n)
{
#ifndef KOFXI_PORT                      /* the PC port: the same character twice in a team (SAME CHARACTERS) has two colours */
    switch (n) {
    case 1:
    case 2:
        if (D_009BDCA0 == m->b4) {
            return;
        }
        break;
    case 4:
    case 5:
        if (D_009BDEE8 == m->b4) {
            return;
        }
        break;
    case 0:
    case 3:
        break;
    }
#endif

    g_palette_file = file_part(5, D_0035C2F0[m->b4]);
    fighter_palette_load(g_palette_file, n, m->b4, m->b5, m->b6);
    return 1;
}

#ifdef NON_MATCHING
/* 0x12EDD0, not matching yet */
/* loads the palette of the attributes */
int attribute_palette_load(void)
{
    char buf[260];
    short *p;

    if (file_slots_status(0, 0) == -1) {
    }
    if (file_slots_status(0, 0) != -2) {
        if (!g_palette_file) {
            return -1;
        } else {
            p = (short *)g_attribute_palette;
            return 1;
        }
    }
    return 0;
}
#endif

/* turns the attributes' colours, one step every four frames */
int attribute_colors_turn(void)
{
    int i;
    int j;
    unsigned short v;
    short u4;
    int k;

    if (!(g_attribute_colors_flags & 1)) {
        if (D_004151F0 >= 4) {
            for (i = 0; i < 16; i++) {
                k = i * 16;
                v = (&g_attribute_palette[1])[k];
                for (j = 2; j < 16; j++) {
                    g_attribute_palette[k + j - 1] = g_attribute_palette[k + j];
                }
                (&g_attribute_palette[15])[k] = v;
            }
            D_004151F0 = 0;
        }
        D_004151F0++;
    }
    return 0;
}

/* chooses the state of highest priority among those asked for */
void fighter_color_choose(FIGHTER *f)
{
    int i;

    fighter_color_forget(f);
    for (i = 0; i < 3; i++) {
        fighter_color_ask(f, f->w652[i]);
    }
}

/* asks for state n: it is chosen if no state of higher priority was */
void fighter_color_ask(FIGHTER *f, int n)
{
    unsigned char cur;

    cur = f->w658;
    if (D_003DC1C0[cur].pri <= D_003DC1C0[n].pri) {
        f->w658 = n;
    }
}

void palette_request(REQ *p, int i, int v)
{
    p->w0[i] = v;
}

/* the colours of a part of a fighter for this frame: its palette row, from the state asked
 * for (kind, or 30 for the state of the fighter it belongs to); returns the row */
extern unsigned short g_palettes[];
extern unsigned short *D_00411DE0;
extern float game_fabsf(float x);
extern float sine_degrees(int a);
unsigned short *fighter_color_row(FIGHTER *f, PALREQ *q, unsigned char base, unsigned char kind)
{
    unsigned char v6;
    unsigned short flag = 0;
    unsigned char k;
    int ch;
    int u44;
    FIGHTER *g;
    int ch2;
    STATE *st;
    unsigned int attr;
    unsigned char s;
    int x;
    STEP *e;
    unsigned char v5;
    unsigned char col;
    unsigned short *p = 0;
    unsigned char sel;
    unsigned short w2;
    int u28;
    int off = 0;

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
        st = (void *)&D_003DC1C0[g->w658];
    } else {
        st = (void *)&D_003DC1C0[kind];
    }
    if (f->id & 0x01E03C00 && f->w1506 & 0x8000) {
        attr = f->w1506 & 63;
        ch = teams[(attr & 12) >> 2].team[(attr & 48) >> 4].b1;
    } else if (f->id & 0x01E08000) {
        g = fighter_of(f->id);
        attr = g->id;
        ch = g->chr;
    } else {
        attr = f->id;
        ch = f->chr;
    }
    ch2 = teams[(attr & 12) >> 2].team[(attr & 48) >> 4].b1;
    if (ch != ch2) {
        attr = attr & -256 | f->b228;
        off = 3072;
    }
    v5 = character_color_byte(ch, col);
    v6 = v5 >> 7 & 1;
    switch (attr & -256) {
    case 0x80000:
        col &= 15;
        flag = 0;
        break;
    case 0x10000:
    case 0x20000:
    case 0x40000:
        p = D_00411DE0 + col * 16;
        flag = 0;
        break;
    case 16384:
        flag = 0;
        break;
    case 0x100000:
        col = 0;
        w2 = ((attr & 12) >> 2) * 3 + ((attr & 48) >> 4);
        flag = 1;
        break;
    default:
        col &= 15;
        w2 = ((attr & 12) >> 2) * 3 + ((attr & 48) >> 4);
        flag = 1;
        break;
    }
    if (flag) {
        if (!v6) {
            q->l4 = 0;
            p = &g_palettes[(col << 4) + (w2 << 8) + off];
        } else {
            switch (st->b1) {
            case 0:
                q->l4 = 0;
                p = &g_palettes[(col << 4) + (w2 << 8) + off];
                break;
            case 1:
                q->l4 = 0;
                switch (st->b2) {
                case 0:
                    p = &g_palettes[st->b3 * 16 + w2 * 256 + off];
                    break;
                case 1:
                    p = &g_attribute_palette[st->b3 * 16];
                    break;
                case 2:
                    p = &D_00411D20[st->b3 * 16];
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
                        p = &g_palettes[(e->b1 << 4) + (w2 << 8) + off];
                    } else {
                        p = &g_palettes[(col << 4) + (w2 << 8) + off];
                    }
                    break;
                case 1:
                    p = &g_attribute_palette[e->b1 * 16];
                    break;
                case 2:
                    p = &D_00411D20[e->b1 * 16];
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
                    p = &g_palettes[st->b3 * 16 + w2 * 256 + off];
                    break;
                case 1:
                    p = &g_attribute_palette[st->b3 * 16];
                    break;
                case 2:
                    p = &D_00411D20[st->b3 * 16];
                    break;
                }
                if (sel == 1) {
                    if (!(f->b666 & 1)) {
                        f->w662 += 10;
                        f->w662 = f->w662 % 360;
                    }
                    s = game_fabsf(200.0f * sine_degrees(f->w662));
x = (unsigned int)s >> 1 << 8;                     q->l4 = s << 16 | x;
                }
                if (!(f->b666 & 1)) {
                    f->b666 |= 1;
                }
                break;
            }
        }
    }
    f->l196[0] = q->l4;
    f->l196[1] = q->l4;
    f->l196[2] = q->l4;
    f->l196[3] = q->l4;
    return p;
}

/* empties the palette uploads */
void palette_uploads_clear(void)
{
    int i;

    g_palette_uploads_count = 0;
    for (i = 0; i < 64; i++) {
        g_palette_uploads[i].offset = 0;
        g_palette_uploads[i].count = 0;
        g_palette_uploads[i].data = 0;
    }
}

/* adds a palette upload, or changes the data of the same one already there */
int palette_upload_add(int offset, int count, void *data)
{
    int n;
    int i;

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

/* the task of a member's part n */
int helper_task(unsigned int attr, unsigned char n)
{
    unsigned char side;
    unsigned char m;
    int r;

    side = (attr & 12) >> 2;
    m = (attr & 48) >> 4 << 1;
    r = (int)teams[side].helpers[m + n];
    if (r) {
        return r;
    }
    return 0;
}

/* its work area */
void *helper_work(unsigned int attr, unsigned char n)
{
    TASK *t;

    t = (TASK *)helper_task(attr, n);
    if (t) {
        return t->work;
    }
    return 0;
}

/* the free helpers of a member */
int helpers_free_count(unsigned int attr)
{
    int i;
    int cnt;
    unsigned char side;
    unsigned char m;

    side = (attr & 12) >> 2;
    m = (attr & 48) >> 4 << 1;
    cnt = 0;
    for (i = m; i < m + 2; i++) {
        if (!teams[side].helper_controls[i]) {
            cnt++;
        }
    }
    return (short)cnt;
}

/* the first free helper of a member */
int helper_find_free(unsigned int attr)
{
    int i;
    unsigned char side;
    unsigned char m;

    side = (attr & 12) >> 2;
    m = (attr & 48) >> 4 << 1;
    for (i = m; i < m + 2; i++) {
        if (!teams[side].helper_controls[i]) {
            return i;
        }
    }
    return i;
}

/* whether a character's helper n is loaded (or it has none) */
int helper_load(int ch, unsigned char n)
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
    int i;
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

/* starts a helper of a fighter (an animal): its control task and its body */
TASK *helper_start(TASK *t, unsigned char id, short x, short y)
{
    short u36;
    TASK *ctl;
    TASK *tk;
    FIGHTER *f;
    FIGHTER *w;
    struct { char unk0[4]; unsigned char b4[4]; } *p;
    unsigned char flag;
    char u12[3];
    FIGHTER *w2;
    int slot;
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
        ctl = task_start(helper_follow_owner, "ANIMAL_CTL", D_00361EF0[side], 1548, t);
    } else {
        ctl = task_start(helper_control_frame, "ANIMAL_CTL", D_00361EF0[side], 1548, t);
    }
    if (!ctl) {
        return 0;
    }
    slot = helper_find_free(f->id);
    teams[side].helper_controls[slot] = ctl;
    w = ctl->work;
    w->id = *(unsigned char *)&f->id | 0x8000;
    w->helper_slot = slot;
    tk = task_start(script_fighter_frame, "ANIMAL", D_00361F00[side], 1548, t);
    if (!tk) {
        task_end(ctl);
        return 0;
    }
    teams[side].helpers[slot] = tk;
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
    f->x = f->x + x;
    f->y = f->y + y;
    return tk;
}

/* a helper's body takes the place and look of its control */
void helper_body_init(TASK *a, TASK *b)
{
    int i;
    FIGHTER *g;
    FIGHTER *f;
    int attr;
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
    f->z = g->z - 0.0010000001f;
    sprite_source_clear(&f->l156);
    f->l156 = character_data(f->chr);
    f->p160 = g_common_textures;
    for (i = 0; i < 3; i++) {
        part_copy(f->x668[i], g->x668[i]);
    }
}

/* a member's part n */
TASK *helper_body_task(unsigned int attr, unsigned char n)
{
    int side;

    side = (attr & 12) >> 2;
    return teams[side].helpers[n];
}

/* a helper's control reads the commands of its owner */
void helper_commands(FIGHTER *f)
{
    unsigned short a;
    short r;
    FIGHTER *g;
    int p;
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
                g = teams[(f->id & 12) >> 2].tasks[(f->id & 48) >> 4]->work;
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
    int u4[13];
    struct { char unk0[4]; unsigned char b4[4]; } *q;

    f = t->work;
    tk = helper_body_task(f->id, f->helper_slot);
    g = tk->work;
    x = member_task_of(g->id);
    xw = x->work;
    fighter_check_facing(g);
    q = (void *)side_work((g->id & 12) >> 2);
    if (g->b1404 >= 0) {
        object_set_function(helper_control_hit, t);
    } else if (q->b4[(g->id & 48) >> 4] == 5) {
        if (screen_edges_passed(g)) {
            object_set_function(helper_follow_owner, t);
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
        object_set_function(helper_control_frame, t);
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
    int u0[13];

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

typedef struct { float x; float y; float z; } P3; extern float sine_degrees(int); extern float cosine_degrees(int);
/* turns point p round base by the angles ang (x, y, z, in degrees) into out */
void point_turn(P3 *base, P3 *p, int *ang, P3 *out)
{
    float x;
    float z;
    float s0;
    float c0;
    float s1;
    float y;
    float x1;
    float c1;
    float s2;
    float y1;
    float z1;
    float c2;

    out->x = 0;
    out->y = 0;
    out->z = 0;
    x = p->x - base->x;
    y = p->y - base->y;
    z = p->z - base->z;
    s0 = sine_degrees(ang[0]);
    c0 = cosine_degrees(ang[0]);
    s1 = sine_degrees(ang[1]);
    c1 = cosine_degrees(ang[1]);
    s2 = sine_degrees(ang[2]);
    c2 = cosine_degrees(ang[2]);
    y1 = y * c0 - z * s0;
    z1 = y * s0 + z * c0;
    x1 = z1 * s1 + x * c1;
    out->x = x1 * c2 - y1 * s2;
    out->y = x1 * s2 + y1 * c2;
    out->z = z1 * c1 - x * s1;
    out->x += base->x;
    out->y += base->y;
    out->z += base->z;
}

/* the data */
extern void *g_palette_file;
short D_0035C258[] = { 32767, 0, 31744, 31, 992, 32736 };
unsigned char D_0035C268[4] = { 0, 255, 1, 15 };
unsigned char D_0035C270[4] = { 0, 255, 1, 16 };
unsigned char D_0035C278[4] = { 0, 255, 1, 17 };
unsigned char D_0035C280[4] = { 0, 255, 0, 3 };
unsigned char D_0035C288[4] = { 0, 255, 0, 4 };
unsigned char D_0035C290[8] = { 0, 5, 0, 6, 0, 7, 0, 6 };
unsigned char D_0035C298[4] = { 0, 255, 2, 0 };
unsigned char D_0035C2A0[4] = { 0, 255, 2, 1 };
unsigned char D_0035C2A8[4] = { 0, 255, 2, 2 };
unsigned char D_0035C2B0[4] = { 0, 255, 2, 3 };
unsigned char D_0035C2B8[4] = { 0, 255, 2, 4 };
unsigned char D_0035C2C0[4] = { 0, 255, 2, 5 };
unsigned char D_0035C2C8[4] = { 0, 255, 0, 4 };
unsigned char D_0035C2D0[4] = { 0, 0, 0, 3 };
char D_0035C2E0[] = { -128, -127, 2, 3, 4, 5, 6, 7, 2, 3, 4, 5, 6, 7, 2, 3 };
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
int D_00361EF0[] = { 23, 24, 25, 26 };
int D_00361F00[] = { 27, 28, 29, 30 };

/* the file's variables, in the order they have in RAM (8C3651B0-8C36897C) */
int g_attribute_colors_flags;
unsigned short g_palette_uploads_count;
PALQ g_palette_uploads[64];
int D_004151F0;
short g_8C3654BC[6144];
unsigned short g_attribute_palette[512];
short D_00411D20[96];
