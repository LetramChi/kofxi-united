/* dbgtool.c - SNK's debug tools: the stage select, the sequence tool's settings, the
 * watched values, the action, camera and sound tools
 */
#include "game/kofxi.h"
#include "game/lib.h"

typedef struct TASK {
    int unk[2];
    void (*func)(struct TASK *t);   /* 8 */
    int unk12;
    void *work;                     /* 16 */
} TASK;

/* a hit, as a fighter keeps it (16 bytes) */
typedef struct {
    unsigned char b0;           /* 0 */
    unsigned char lvl;          /* 1: the attack's level */
    char unk2;
    unsigned char b3;           /* 3 */
    unsigned int id;           /* 4: the attacker's id */
    struct ftr *att;            /* 8: the attacker */
    unsigned char kind;         /* 12: the kind of hit */
    char unk13[3];
} HIT;

/* a fighter, as far as this file reads it */
/* a box of a fighter (10 bytes, from its byte 788 on) */
typedef struct {
    short x;                    /* 0 */
    short y;                    /* 2 */
    unsigned char lvl;          /* 4 */
    unsigned char b5;           /* 5 */
    unsigned char b6;           /* 6 */
    unsigned char w;            /* 7 */
    unsigned char h;            /* 8 */
    char unk9;
} BOX;

/* the motion a fighter plays (from its byte 616 on) */
typedef struct {
    char unk0[8];
    unsigned int l8;           /* 8: 624 */
    unsigned short w12;         /* 12: 628 */
    char unk14[8];
    unsigned char x22[10];      /* 22: 638 */
} MOT;

typedef struct ftr {
    short x;                    /* 0 */
    short y;                    /* 2 */
    float z;                    /* 4 */
    char b8;                    /* 8 */
    char unk9;
    short last_x;               /* 10 */
    short last_y;               /* 12 */
    short motion_x;             /* 14 */
    char motion_y[2];
    short cam_x;                /* 18 */
    short w20;                  /* 20 */
    char unk22[2];
    int vx;                    /* 24 */
    int vy;                    /* 28 */
    int l32;                   /* 32 */
    char unk36[4];
    int l40;                   /* 40: where it holds who it carries */
    int l44;                   /* 44 */
    unsigned char b48;          /* 48 */
    unsigned char b49;          /* 49 */
    char unk50[10];
    short base_x;               /* 60 */
    short base_y;               /* 62 */
    int push_x;                /* 64 */
    int push_y;                /* 68 */
    int frac_x;                /* 72 */
    int frac_y;                /* 76 */
    union {
        int l;
        short w;
    } push;                     /* 80: how far it pushes */
    char unk84[56];
    unsigned char flips;        /* 140 */
    char unk141[3];
    float scale_x;              /* 144 */
    float scale_y;              /* 148 */
    char unk152[4];
    int l156;                  /* 156 */
    int l160;                  /* 160 */
    int l164;                  /* 164 */
    int l168;                  /* 168 */
    int l172;                  /* 172 */
    char unk176[4];
    int l180[4];               /* 180 */
    int l196[4];               /* 196 */
    short w212;                 /* 212 */
    short w214;                 /* 214 */
    char b216;                  /* 216 */
    char b217;                  /* 217 */
    char unk218[2];
    unsigned int id;           /* 220: its id */
    char unk224[4];
    unsigned int l228;         /* 228 */
    char unk232[2];
    unsigned short chr;         /* 234: its character */
    unsigned short action;      /* 236 */
    unsigned short last_action; /* 238 */
    short new_action;           /* 240: its action */
    unsigned short queued_action; /* 242: the action asked for */
    char queued_action2[2];
    unsigned char asked_state;  /* 246: a state asked for, 255 none */
    unsigned char form;         /* 247 */
    int effects;               /* 248 */
    char unk252[224];
    short w476;                 /* 476 */
    char unk478[38];
    unsigned char doing;        /* 516 */
    char unk517[97];
    short w614;                 /* 614 */
    MOT m;                      /* 616: the motion being played */
    char unk648[2];
    unsigned char b650;         /* 650 */
    char unk651;
    char x652[6];               /* 652 */
    unsigned short w658;        /* 658 */
    char unk660[4];
    char b664;                  /* 664 */
    char unk665[3];
    struct {
        char unk0[18];
        char b18;               /* 18 */
        char unk19[5];
        char x24[4];            /* 24 */
        char b28;               /* 28: how much it shows */
        char unk29[11];
    } x668[3];                  /* 668 */
    char x788[64];              /* 788: its boxes */
    char unk852[8];
    unsigned char b860;         /* 860 */
    unsigned char b861;         /* 861 */
    char unk862;
    unsigned char b863;         /* 863 */
    int l864;                  /* 864 */
    struct ftr *throws_who;     /* 868: who it throws */
    unsigned char throw_row;    /* 872: the throw's row */
    char unk873[3];
    unsigned char is_thrown;    /* 876: 2 while it is thrown */
    unsigned char b877;         /* 877 */
    unsigned char b878;         /* 878 */
    unsigned char attack_row;   /* 879 */
    int l880;                  /* 880 */
    struct ftr *thrown_by;      /* 884: who throws it */
    unsigned char b888;         /* 888: its kind */
    char unk889[3];
    short w892;                 /* 892 */
    short w894;                 /* 894 */
    char unk896;
    unsigned char b897;         /* 897 */
    char unk898[24];
    short w922;                 /* 922 */
    short w924;                 /* 924 */
    unsigned char b926;         /* 926 */
    unsigned char b927;         /* 927 */
    unsigned char b928;         /* 928 */
    unsigned char b929;         /* 929 */
    unsigned char b930;         /* 930 */
    char unk931;
    unsigned short w932;        /* 932 */
    char unk934[220];
    unsigned short w1154;       /* 1154 */
    char unk1156[8];
    unsigned int fl[3];        /* 1164 */
    unsigned int fl2[3];       /* 1176 */
    unsigned char b1188;        /* 1188 */
    char unk1189;
    char x1190[4];              /* 1190 */
    short w1194;                /* 1194 */
    char unk1196[2];
    short w1198;                /* 1198 */
    char unk1200[10];
    short w1210;                /* 1210 */
    short w1212;                /* 1212 */
    short w1214;                /* 1214 */
    char unk1216[2];
    short w1218;                /* 1218 */
    short w1220;                /* 1220 */
    short w1222;                /* 1222 */
    char unk1224[2];
    short w1226;                /* 1226 */
    char unk1228[30];
    unsigned char b1258;        /* 1258 */
    unsigned char b1259;        /* 1259 */
    char unk1260[4];
    unsigned char round_flags;  /* 1264: 128 out of the round */
    char b1265;                 /* 1265 */
    char b1266;                 /* 1266 */
    char b1267;                 /* 1267 */
    char b1268;                 /* 1268 */
    char b1269;                 /* 1269 */                 /* 1269 */
    char unk1270[22];
    short w1292;                /* 1292 */
    char unk1294[2];
    unsigned short *pc;         /* 1296: the script's next word */
    char b1300;                 /* 1300 */
    char unk1301[3];
    struct ftr *hit_by;         /* 1304: who hit it */
    struct ftr *opponent;       /* 1308 */
    HIT h;                      /* 1312: the hit it takes */
    unsigned int throw_flags;  /* 1328 */
    unsigned short w1332;       /* 1332 */
    char unk1334[2];
    unsigned int l1336;        /* 1336 */
    short w1340;                /* 1340 */
    char unk1342[2];
    unsigned char b1344;        /* 1344 */
    char unk1345[3];
    int (*t1348[6])(struct ftr *p); /* 1348: the tests that end the step */
    unsigned char b1372;        /* 1372 */
    char unk1373[3];
    int (*t1376[6])(struct ftr *p); /* 1376: the same, for the one it holds */
    char unk1400[4];
    char b1404;                 /* 1404 */
    char b1405;                 /* 1405 */
    char b1406;                 /* 1406 */
    unsigned char b1407;        /* 1407 */
    char unk1408[2];
    short w1410;                /* 1410 */
    char unk1412[2];
    char b1414;                 /* 1414 */
    char unk1415[21];
    unsigned char b1436;        /* 1436 */
    char unk1437[7];
    unsigned int l1444;        /* 1444 */
    char unk1448[52];
    TASK *own_task;             /* 1500: its own task */
    unsigned short end_flags;   /* 1504 */
    unsigned short w1506;       /* 1506 */
    unsigned char slot;         /* 1508 */
    char unk1509[7];
    short offset_x;             /* 1516 */
    short offset_y;             /* 1518 */
    char b1520;                 /* 1520 */
    char helper_slot;           /* 1521 */
    char unk1522[2];
    struct ftr *p1524;          /* 1524 */
    char x1528[4];              /* 1528 */
    char unk1532[12];
    short w1544;                /* 1544 */
    char unk1546[2];
} FTR;

/* a team member (team.c) */
typedef struct {
    char unk0[4];
    unsigned char b4;           /* 4: its character */
    char unk5[3];
    unsigned short w8;          /* 8 */
    short w10;                  /* 10 */
    unsigned short stun;        /* 12: its stun gauge */
    unsigned short guard;       /* 14: its guard gauge */
    char unk16[8];
    unsigned char b24;          /* 24 */
    unsigned char b25;          /* 25 */
    char unk26[6];
} MEMBER;

/* a player's slot (team.c) */
typedef struct {
    char unk0[3];
    unsigned char b3;            /* 3: the member in play */
    char unk4[1];
    unsigned char members;       /* 5 */
    unsigned char won;           /* 6 */
    unsigned char hits;          /* 7 */
    char unk8[2];
    unsigned char played_by;     /* 10: 1 played by hand, 2 by the CPU */
    char unkB[1];
    unsigned int flags;          /* 12 */
    char unk10[2];
    unsigned short script_flags; /* 18 */
    char unk14[20];
    unsigned char order[3];      /* 40 */
    char unk2B[57];
    TASK *floor_task;            /* 84 */ /* +0x64 here */
    TASK *side_task;             /* 88 */ /* +0x68 here */
    TASK *controls[3];           /* 92 */ /* +0x6C here */
    TASK *tasks[3];              /* 104 */ /* +0x78 here */
    char unk84[36];
    TASK *helpers[6];            /* 152 */ /* +0xA8 here */
    TASK *t176[8];               /* 176: the partners' tasks */ /* +0xC0 here */
    char unkE0[32];
    TASK *t208[8];               /* 208 */ /* +0x100 here */
    char unk120[32];
    TASK *afterimages[3];        /* 240: the members' afterimage tasks */ /* +0x140 here */
    MEMBER team[3];              /* 252 */ /* +0x14C here */
    char unk1AC[156];
} PLAYER;                       /* 0x248 bytes; a field's name carries its place on the arcade */
extern PLAYER teams[4];

void motion_set(short mot, MOT *m);
void motion_frame(FTR *c, TASK *t);
void draw_list_add(FTR *c);
unsigned short pad_read(int p, int n);
TASK *task_start(int func, const char *name, int prio, int size, TASK *parent);
extern unsigned int g_debug_bits[];
void hit_logs_clear(void);

/* one hit as the hit log keeps it (14 bytes) */
typedef struct {
    short w0;                   /* 0: the damage */
    short w2;                   /* 2 */
    short w4;                   /* 4: the combo count */
    unsigned char b6;           /* 6 */
    unsigned char b7;           /* 7 */
    unsigned char b8;           /* 8 */
    char unk9;
    short w10;                  /* 10 */
    short w12;                  /* 12 */
} HITREC;

/* a side's hit log (230 bytes) */
typedef struct {
    short n;                    /* 0: the hits kept */
    short max;                  /* 2: the longest combo */
    short sum;                  /* 4: the combo's damage */
    HITREC rec[16];             /* 6 */
} HITLOG;

/* a side's input log for the command display (80 bytes) */
typedef struct {
    int l0;                    /* 0 */
    unsigned short a[18];       /* 4 */
    unsigned short b[18];       /* 40 */
    unsigned short w76;         /* 76 */
    short w78;                  /* 78 */
} INPLOG;

/* the file's variables, in the order they have in RAM (8C35AB44-8C35B158) */
int D_009BA200[2];
HITLOG g_hit_logs[4];
unsigned char g_character_slot[128];
unsigned char g_character_load_slot[128];

void debug_init(void)
{
    int i;

    for (i = 0; i < 3; i++) {
        g_debug_bits[i] = 0;
    }
    for (i = 0; i < 2; i++) {
        D_009BA200[i] = 0;
    }
    hit_logs_clear();
}

void debug_watch_start(void);
void attack_boxes_frame_as2(void);
void body_boxes_frame_as2(void);
void pushes_frame_as2(void);

void debug_frame(void)
{
    attack_boxes_frame_as2();
    body_boxes_frame_as2();
    pushes_frame_as2();
}

void njSetBackColor(unsigned int c1, unsigned int c2, unsigned int c3);
void njPrintColor(unsigned int c);
void njPrint(int loc, const char *fmt, ...);
unsigned short pad_read_board(int port, int which);
extern char g_stage_chosen_as2;                 /* the stage chosen */

/* the stage select */
void debug_stage_select(void)
{
    int port = 0;
    unsigned int btn;

    njSetBackColor(0, 0xFFFF00, 0);
    njPrint(0x30002, "STAGE SELECT");
    btn = pad_read_board(port, 2);
    if (btn & 4) {
        if (--g_stage_chosen_as2 < 0) {
            g_stage_chosen_as2 = 8;
        }
    }
    if (btn & 8) {
        if (++g_stage_chosen_as2 > 8) {
            g_stage_chosen_as2 = 0;
        }
    }
    switch (g_stage_chosen_as2) {
    case 0:
        njPrint(0x50004, "00_CAMBODIA");
        break;
    case 1:
        njPrint(0x50004, "01_JAPAN");
        break;
    case 2:
        njPrint(0x50004, "02_AMERICA");
        break;
    case 3:
        njPrint(0x50004, "03_RUSSIAN");
        break;
    case 4:
        njPrint(0x50004, "04_SOUTH");
        break;
    case 5:
        njPrint(0x50004, "05_ITALY");
        break;
    case 6:
        njPrint(0x50004, "06_SPAIN");
        break;
    case 7:
        njPrint(0x50004, "07_BOSS1");
        break;
    case 8:
        njPrint(0x50004, "08_BOSS2");
        break;
    }
}

void debug_watch_task(TASK *t);

/* a value shown next to a fighter */
typedef struct {
    unsigned int col;
    char name[16];
    unsigned char size;         /* 20: hex digits */
    char pad21[3];
    unsigned int val;          /* 24 */
} WATCH;

/* the tools' menu */
typedef struct {
    int n;
    char *names[6];
} TOOLMENU;

/* a pad's work (team.c), as far as this file reads it */
typedef struct {
    char unk0[4];
    unsigned char x4[4];        /* 4: each member's controller */
} PADW;
PADW *side_work(int side);

void task_end(TASK *t);               /* end a task */

/* one setting of the sequence tool: its value and its bounds */
typedef struct {
    short v;
    short min;
    short max;
} SEQSET;

extern unsigned char g_cpu_level_setting;
extern unsigned char g_cpu_stage_setting;
extern unsigned short g_cpu_time;
extern int g_8C131E30;
extern short g_8C131E34;
extern int g_8C131E38;
extern int g_8C131E40;
extern unsigned char sides_in_play;

/* clears the four hit logs */
void hit_logs_clear(void)
{
    int j;
    int i;

    for (i = 0; i < 4; i++) {
        g_hit_logs[i].n = 0;
        g_hit_logs[i].max = 0;
        g_hit_logs[i].sum = 0;
        for (j = 0; j < 16; j++) {
            g_hit_logs[i].rec[j].w0 = 0;
            g_hit_logs[i].rec[j].w2 = 0;
            g_hit_logs[i].rec[j].b6 = 0;
            g_hit_logs[i].rec[j].b7 = 0;
            g_hit_logs[i].rec[j].w4 = 0;
        }
    }
}

/* adds a hit to side i's log, dropping the oldest when it is full */
void hit_log_add(int i, HITREC *h)
{
    int j;
    int n;
    HITLOG *p;

    p = &g_hit_logs[i];
    n = p->n;
    if (n >= 16) {
        n = 15;
        p->n = 15;
        for (j = 1; j < 16; j++) {
            p->rec[j - 1].w0 = p->rec[j].w0;
            p->rec[j - 1].w2 = p->rec[j].w2;
            p->rec[j - 1].b6 = p->rec[j].b6;
            p->rec[j - 1].b7 = p->rec[j].b7;
            p->rec[j - 1].w4 = p->rec[j].w4;
            p->rec[j - 1].b8 = p->rec[j].b8;
            p->rec[j - 1].w10 = p->rec[j].w10;
            p->rec[j - 1].w12 = p->rec[j].w12;
        }
    }
    p->rec[n].w0 = (*h).w0;
    p->rec[n].w2 = (*h).w2;
    p->rec[n].b6 = (*h).b6;
    p->rec[n].b7 = (*h).b7;
    p->rec[n].w4 = (*h).w4;
    p->rec[n].b8 = (*h).b8;
    p->rec[n].w10 = (*h).w10;
    p->rec[n].w12 = (*h).w12;
    p->n++;
    if (p->max < h->w4) {
        p->max = h->w4;
    }
    if (h->w4 <= 1) {
        p->sum = h->w0;
    } else {
        p->sum += h->w0;
    }
}

unsigned short *motions_table(void);
unsigned char motion_state_flags(int ch, unsigned char a, unsigned short b);
void fixed_font_color(unsigned int col);
void fixed_font_print_scaled(int x, ...);

/* a command as read from the character data */
typedef struct {
    short w0;                   /* 0: the move */
    unsigned short w2;          /* 2 */
    unsigned short w4;          /* 4: its command in the list */
    short w6;                   /* 6 */
    unsigned short w8;          /* 8: its buttons */
    char unk10[23];
    unsigned char b33;          /* 33: 1 hidden */
    char unk34[10];
} CMD;
int command_read(int ch, int idx, CMD *c);

/* a sound tool slot (152 bytes) */
typedef struct {
    int l0[5];                 /* 0 */
    int x20[22];               /* 20 */
    short w108;                 /* 108 */
    short w110;                 /* 110 */
    short w112;                 /* 112 */
    short w114;                 /* 114 */
    short w116;                 /* 116 */
    char unk118[2];
    int l120;                  /* 120 */
    int l124[6];               /* 124 */
    unsigned char b148;         /* 148 */
    char unk149[3];
} SNDSLOT;
extern SNDSLOT g_characters[19];
extern char g_character_slot_next;
void character_slot_clear(SNDSLOT *p);

void character_slots_clear(void)
{
    int i;
    int unused;
    SNDSLOT *p;

    for (i = 0; i < 128; i++) {
        g_character_slot[i] = 255;
        g_character_load_slot[i] = 255;
    }
    for (i = 0; i < 19; i++) {
        p = &g_characters[i];
        character_slot_clear(p);
    }
    g_character_slot_next = 0;
    return;
}

void character_slot_clear(SNDSLOT *p)
{
    int i;

    p->w108 = 0;
    p->b148 = 0;
    p->w110 = 0;
    p->w116 = 0;
    p->w112 = 0;
    p->w114 = 0;
    p->l120 = 0;
    for (i = 0; i < 6; i++) {
        p->l124[i] = 0;
    }
    p->x20[0] = 0;
    p->x20[1] = 0;
    p->x20[2] = 0;
    p->x20[3] = 0;
    p->x20[4] = 0;
    p->x20[5] = 0;
    p->x20[6] = 0;
    p->x20[7] = 0;
    p->x20[8] = 0;
    p->x20[9] = 0;
    p->x20[10] = 0;
    p->x20[11] = 0;
    p->x20[12] = 0;
    p->x20[13] = 0;
    p->x20[14] = 0;
    p->x20[15] = 0;
    p->x20[16] = 0;
    p->x20[17] = 0;
    p->x20[18] = 0;
    p->x20[19] = 0;
    p->x20[20] = 0;
    p->x20[21] = 0;
    p->l0[0] = 0;
    p->l0[1] = 0;
    p->l0[2] = 0;
    p->l0[3] = 0;
    p->l0[4] = 0;
    return;
}

extern int g_sound_tables;
extern int D_009BBC34;
extern int D_009BBC38;
extern int D_009BBC3C;
extern int D_009BBC20;
extern int D_009BBC24;
extern int D_009BBC28;
extern int D_009BBC2C;
extern int g_demo_sounds1;
extern int g_demo_sounds2;
extern int g_demo_sounds3;
extern int g_demo_sounds4;

void sound_tables_clear(int k)
{
    switch (k) {
    case 0:
        g_sound_tables = 0;
        D_009BBC34 = 0;
        D_009BBC38 = 0;
        D_009BBC3C = 0;
        break;
    case 1:
        D_009BBC20 = 0;
        D_009BBC24 = 0;
        D_009BBC28 = 0;
        D_009BBC2C = 0;
        break;
    case 2:
        g_demo_sounds1 = 0;
        g_demo_sounds2 = 0;
        g_demo_sounds3 = 0;
        g_demo_sounds4 = 0;
        break;
    }
}
