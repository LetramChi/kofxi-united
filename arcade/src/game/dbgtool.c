/* dbgtool.c - SNK's debug tools: the stage select, the sequence tool's settings, the
 * watched values, the action, camera and sound tools
 * @base 8C0B91D4
 */
#include "kofxi.h"
#include <mathf.h>

typedef struct TASK {
    long unk[2];
    void (*func)(struct TASK *t);   /* 8 */
    long unk12;
    void *work;                     /* 16 */
} TASK;

/* a hit, as a fighter keeps it (16 bytes) */
typedef struct {
    unsigned char b0;           /* 0 */
    unsigned char lvl;          /* 1: the attack's level */
    char unk2;
    unsigned char b3;           /* 3 */
    unsigned long id;           /* 4: the attacker's id */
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
    unsigned long l8;           /* 8: 624 */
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
    long vx;                    /* 24 */
    long vy;                    /* 28 */
    long l32;                   /* 32 */
    char unk36[4];
    long l40;                   /* 40: where it holds who it carries */
    long l44;                   /* 44 */
    unsigned char b48;          /* 48 */
    unsigned char b49;          /* 49 */
    char unk50[10];
    short base_x;               /* 60 */
    short base_y;               /* 62 */
    long push_x;                /* 64 */
    long push_y;                /* 68 */
    long frac_x;                /* 72 */
    long frac_y;                /* 76 */
    union {
        long l;
        short w;
    } push;                     /* 80: how far it pushes */
    char unk84[56];
    unsigned char flips;        /* 140 */
    char unk141[3];
    float scale_x;              /* 144 */
    float scale_y;              /* 148 */
    char unk152[4];
    long l156;                  /* 156 */
    long l160;                  /* 160 */
    long l164;                  /* 164 */
    long l168;                  /* 168 */
    long l172;                  /* 172 */
    char unk176[4];
    long l180[4];               /* 180 */
    long l196[4];               /* 196 */
    short w212;                 /* 212 */
    short w214;                 /* 214 */
    char b216;                  /* 216 */
    char b217;                  /* 217 */
    char unk218[2];
    unsigned long id;           /* 220: its id */
    char unk224[4];
    unsigned long l228;         /* 228 */
    char unk232[2];
    unsigned short chr;         /* 234: its character */
    unsigned short action;      /* 236 */
    unsigned short last_action; /* 238 */
    short new_action;           /* 240: its action */
    unsigned short queued_action; /* 242: the action asked for */
    char queued_action2[2];
    unsigned char asked_state;  /* 246: a state asked for, 255 none */
    unsigned char form;         /* 247 */
    long effects;               /* 248 */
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
    long l864;                  /* 864 */
    struct ftr *throws_who;     /* 868: who it throws */
    unsigned char throw_row;    /* 872: the throw's row */
    char unk873[3];
    unsigned char is_thrown;    /* 876: 2 while it is thrown */
    unsigned char b877;         /* 877 */
    unsigned char b878;         /* 878 */
    unsigned char attack_row;   /* 879 */
    long l880;                  /* 880 */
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
    unsigned long fl[3];        /* 1164 */
    unsigned long fl2[3];       /* 1176 */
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
    unsigned long throw_flags;  /* 1328 */
    unsigned short w1332;       /* 1332 */
    char unk1334[2];
    unsigned long l1336;        /* 1336 */
    short w1340;                /* 1340 */
    char unk1342[2];
    unsigned char b1344;        /* 1344 */
    char unk1345[3];
    long (*t1348[6])(struct ftr *p); /* 1348: the tests that end the step */
    unsigned char b1372;        /* 1372 */
    char unk1373[3];
    long (*t1376[6])(struct ftr *p); /* 1376: the same, for the one it holds */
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
    unsigned long l1444;        /* 1444 */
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
    unsigned char b3;           /* 3: the member in play */
    char unk4;
    unsigned char members;      /* 5 */
    unsigned char won;          /* 6 */
    unsigned char hits;         /* 7 */
    char unk8[2];
    unsigned char played_by;    /* 10: 1 played by hand, 2 by the CPU */
    char unk11;
    unsigned long flags;        /* 12 */
    char unk16[2];
    unsigned short script_flags; /* 18 */
    char unk20[20];
    unsigned char order[3];     /* 40 */
    char unk43[41];
    TASK *floor_task;           /* 84 */
    TASK *side_task;            /* 88 */
    TASK *controls[3];          /* 92 */
    TASK *tasks[3];             /* 104 */
    char unk116[36];
    TASK *helpers[6];           /* 152 */
    TASK *bullet_controls[8];   /* 176: the partners' tasks */
    TASK *bullets[8];           /* 208 */
    TASK *afterimages[3];       /* 240: the members' afterimage tasks */
    MEMBER team[3];             /* 252 */
    char unk348[156];
} PLAYER;
extern PLAYER g_teams[4];

void motion_set(short mot, MOT *m);
void motion_frame(FTR *c, TASK *t);
void draw_list_add(FTR *c);
unsigned short pad_read(long p, long n);
TASK *task_start(long func, const char *name, long prio, long size, TASK *parent);
extern unsigned long g_debug_bits[];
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
    long l0;                    /* 0 */
    unsigned short a[18];       /* 4 */
    unsigned short b[18];       /* 40 */
    unsigned short w76;         /* 76 */
    short w78;                  /* 78 */
} INPLOG;

/* the file's variables, in the order they have in RAM (8C35AB44-8C35B158) */
long g_8C35AB44[2];
unsigned long g_debug_tool_flags;
unsigned char g_debug_work[32];
unsigned char g_8C35AB70[4];
long g_8C35AB74;
unsigned char g_8C35AB78[4];            /* nothing refers to it */
long g_8C35AB7C;
HITLOG g_hit_logs[4];
INPLOG g_input_logs[4];
unsigned char g_character_slot[128];
unsigned char g_character_load_slot[128];

void debug_init(void)
{
    long i;

    for (i = 0; i < 3; i++) {
        g_debug_bits[i] = 0;
    }
    for (i = 0; i < 2; i++) {
        g_8C35AB44[i] = 0;
    }
    hit_logs_clear();
}

void debug_watch_start(void);
void debug_sequence_menu(void);
void hit_logs_draw(void);
void debug_command_list(void);

void debug_frame(void)
{
    debug_watch_start();
    debug_sequence_menu();
    hit_logs_draw();
    debug_command_list();
}

/* a test task: the pad steps the fighter's motion and moves it */
void debug_motion_task(TASK *t)
{
    FTR *c;
    unsigned short btn;
    unsigned short mot;

    c = t->work;
    btn = pad_read(2, 2);
    mot = c->m.w12;
    if (btn & 256) {
        mot = --mot % 1023;
        motion_set(mot, &c->m);
    }
    if (btn & 512) {
        mot = ++mot % 1023;
        motion_set(mot, &c->m);
    }
    btn = pad_read(2, 1);
    if (btn & 1) {
        c->y--;
    }
    if (btn & 2) {
        c->y++;
    }
    if (btn & 4) {
        c->x--;
    }
    if (btn & 8) {
        c->x++;
    }
    motion_frame(c, t);
    draw_list_add(c);
}

void njSetBackColor(unsigned long c1, unsigned long c2, unsigned long c3);
void njPrintColor(unsigned long c);
void njPrint(long loc, const char *fmt, ...);
unsigned short pad_read_board(long port, long which);
extern char g_stage_chosen;                 /* the stage chosen */

/* the stage select */
void debug_stage_select(void)
{
    long port = 0;
    unsigned long btn;

    njSetBackColor(0, 0xFFFF00, 0);
    njPrint(0x30002, "STAGE SELECT");
    btn = pad_read_board(port, 2);
    if (btn & 4) {
        if (--g_stage_chosen < 0) {
            g_stage_chosen = 8;
        }
    }
    if (btn & 8) {
        if (++g_stage_chosen > 8) {
            g_stage_chosen = 0;
        }
    }
    switch (g_stage_chosen) {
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

/* starts the debug tools' task, once */
void debug_watch_start(void)
{
    TASK *t;

    if (g_debug_bits[0] & 0x4000000) {
        if (!(g_debug_tool_flags & 1)) {
            t = task_start((long)debug_watch_task, " ", 62, 0, 0);
            if (t) {
                g_debug_tool_flags = g_debug_tool_flags | 1;
            }
        }
    }
}

/* a value shown next to a fighter */
typedef struct {
    unsigned long col;
    char name[16];
    unsigned char size;         /* 20: hex digits */
    char pad21[3];
    unsigned long val;          /* 24 */
} WATCH;

/* prints the names of n watched values at x, y */
void debug_print_names(long x, long y, WATCH *w, long n)
{
    long i;
    WATCH *p;

    p = w;
    for (i = 0; i < n; i++) {
        njPrintColor(p->col);
        njPrint(x << 16 | (y + i), "%s", p->name);
        p++;
    }
}

/* the tools' menu */
typedef struct {
    long n;
    char *names[6];
} TOOLMENU;
TOOLMENU g_8C12C5C0 = {
    4, { "ACTION TOOL", "CAMER TOOL", "SOUND TOOL", "ACTION TOOL", "ACTION TOOL", "ACTION TOOL" }
};

/* the values watched for a fighter */
WATCH g_debug_watch[36] = {
    { 0xFFFFFFFF, "CTRL TYPE  ", 2, { 0 }, 0 },
    { 0xFFFFFFFF, "CHAR TYPE  ", 4, { 0 }, 0 },
    { 0xFFFFFFFF, "ACT  CODE  ", 4, { 0 }, 0 },
    { 0xFFFFFFFF, "CONDITION  ", 4, { 0 }, 0 },
    { 0xFFFFFFFF, " OLD COND  ", 4, { 0 }, 0 },
    { 0xFFFFFFFF, "    STYLE  ", 4, { 0 }, 0 },
    { 0xFFFFFFFF, "     MODE  ", 4, { 0 }, 0 },
    { 0xFFFF0000, "RED  LIFE  ", 4, { 0 }, 0 },
    { 0xFF11FD43, "     LIFE  ", 4, { 0 }, 0 },
    { 0xFF11FD43, "REC  LIFE  ", 4, { 0 }, 0 },
    { 0xFF11FD43, "REC  TIME  ", 4, { 0 }, 0 },
    { 0xFF0000FF, "GRD  LIFE  ", 4, { 0 }, 0 },
    { 0xFF0000FF, "GREC LIFE  ", 4, { 0 }, 0 },
    { 0xFF0000FF, "GREC TIME  ", 4, { 0 }, 0 },
    { 0xFF00FF00, "PIYO LIFE  ", 4, { 0 }, 0 },
    { 0xFF00FF00, "PREC LIFE  ", 4, { 0 }, 0 },
    { 0xFF00FF00, "PREC TIME  ", 4, { 0 }, 0 },
    { 0xFFFFFFFF, "  CTRLFLG  ", 4, { 0 }, 0 },
    { 0xFFFFFFFF, "STATUS0 H  ", 4, { 0 }, 0 },
    { 0xFFFFFFFF, "STATUS0 L  ", 4, { 0 }, 0 },
    { 0xFFFFFFFF, "STATUS1 H  ", 4, { 0 }, 0 },
    { 0xFFFFFFFF, "STATUS1 L  ", 4, { 0 }, 0 },
    { 0xFFFFFFFF, "STATUS2 H  ", 4, { 0 }, 0 },
    { 0xFFFFFFFF, "STATUS2 L  ", 4, { 0 }, 0 },
    { 0xFFFFFFFF, "CHKFLG0 H  ", 4, { 0 }, 0 },
    { 0xFFFFFFFF, "CHKFLG0 L  ", 4, { 0 }, 0 },
    { 0xFFFFFFFF, "CHKFLG1 H  ", 4, { 0 }, 0 },
    { 0xFFFFFFFF, "CHKFLG1 L  ", 4, { 0 }, 0 },
    { 0xFFFFFFFF, " ACT FLG3  ", 2, { 0 }, 0 },
    { 0xFFFFFFFF, "  SPSKILL  ", 2, { 0 }, 0 },
    { 0xFFFFFFFF, "SKILL NO   ", 4, { 0 }, 0 },
    { 0xFFFF0000, "JDG SPECIAL", 2, { 0 }, 0 },
    { 0xFFFF0000, "JDG FIT DIS", 2, { 0 }, 0 },
    { 0xFFFF0000, "DOKO MODE  ", 4, { 0 }, 0 },
    { 0xFFFF0000, "HIT MUTE   ", 2, { 0 }, 0 },
    { 0xFFFF0000, "THROW MUTE ", 2, { 0 }, 0 },
};

/* a pad's work (team.c), as far as this file reads it */
typedef struct {
    char unk0[4];
    unsigned char x4[4];        /* 4: each member's controller */
} PADW;
PADW *side_work(long side);

/* shows a fighter's watched values at x, y */
void debug_watch_fighter(FTR *a, long x, long y)
{
    long i;
    long s;
    long m;
    long unused;
    PADW *pv;
    PLAYER *pl;
    MEMBER *mem;
    char *q;

    s = (a->id & 12) >> 2;
    m = (a->id & 48) >> 4;
    pl = &g_teams[s];
    mem = &pl->team[m];
    q = a->x1190;
    i = 0;
    if ((pv = side_work((a->id & 12) >> 2)) != 0) {
        g_debug_watch[i++].val = pv->x4[(a->id & 48) >> 4];
    } else {
        g_debug_watch[i++].val = 85;
    }
    g_debug_watch[i++].val = a->chr;
    g_debug_watch[i++].val = a->m.w12;
    g_debug_watch[i++].val = a->action;
    g_debug_watch[i++].val = a->last_action;
    g_debug_watch[i++].val = a->form;
    g_debug_watch[i++].val = a->effects;
    g_debug_watch[i++].val = mem->w10;
    g_debug_watch[i++].val = mem->w8;
    g_debug_watch[i++].val = a->w1198;
    g_debug_watch[i++].val = a->w1194;
    g_debug_watch[i++].val = mem->guard;
    g_debug_watch[i++].val = a->w1226;
    g_debug_watch[i++].val = a->w1222;
    g_debug_watch[i++].val = mem->stun;
    g_debug_watch[i++].val = a->w1218;
    g_debug_watch[i++].val = a->w1214;
    g_debug_watch[i++].val = a->flips;
    g_debug_watch[i++].val = (unsigned short)(a->fl[0] >> 16);
    g_debug_watch[i++].val = (unsigned short)a->fl[0];
    g_debug_watch[i++].val = (unsigned short)(a->fl[1] >> 16);
    g_debug_watch[i++].val = (unsigned short)a->fl[1];
    g_debug_watch[i++].val = (unsigned short)(a->fl[2] >> 16);
    g_debug_watch[i++].val = (unsigned short)a->fl[2];
    g_debug_watch[i++].val = (unsigned short)(a->fl2[0] >> 16);
    g_debug_watch[i++].val = (unsigned short)a->fl2[0];
    g_debug_watch[i++].val = (unsigned short)(a->fl2[1] >> 16);
    g_debug_watch[i++].val = (unsigned short)a->fl2[1];
    g_debug_watch[i++].val = a->m.x22[3];
    g_debug_watch[i++].val = a->b1188;
    g_debug_watch[i++].val = a->w1154;
    g_debug_watch[i++].val = a->b928;
    g_debug_watch[i++].val = a->b930;
    g_debug_watch[i++].val = a->w476;
    g_debug_watch[i++].val = a->w922;
    g_debug_watch[i++].val = a->w924;
    for (i = 0; i < sizeof(g_debug_watch) / sizeof(g_debug_watch[0]); i++) {
        njPrintColor(g_debug_watch[i].col);
        switch (g_debug_watch[i].size) {
        case 2:
            njPrint(x << 16 | (y + i), "%02XH", g_debug_watch[i].val);
            break;
        case 4:
            njPrint(x << 16 | (y + i), "%04XH", g_debug_watch[i].val);
            break;
        case 8:
            njPrint(x << 16 | (y + i), "%08XH", g_debug_watch[i].val);
            break;
        }
    }
}

void task_end(TASK *t);               /* end a task */

/* the debug tools' task: the watched values of every member in play */
void debug_watch_task(TASK *t)
{
    long i;
    unsigned char k;
    TASK *tk;
    FTR *a;
    long pad[7];
    long x;
    long y;

    if (!(g_debug_bits[0] & 0x4000000)) {
        task_end(t);
        g_debug_tool_flags = g_debug_tool_flags & -2;
        return;
    }
    x = 0;
    y = 14;
    debug_print_names(x, y, g_debug_watch, 36);
    x += 12;
    for (i = 0; i < 3; i++) {
        k = g_teams[0].order[i];
        tk = g_teams[0].tasks[k];
        if (tk) {
            a = tk->work;
            debug_watch_fighter(a, x, y);
        }
        x += 6;
    }
    x = 69;
    y = 14;
    debug_print_names(x, y, g_debug_watch, 36);
    x -= 6;
    for (i = 0; i < 3; i++) {
        k = g_teams[1].order[i];
        tk = g_teams[1].tasks[k];
        if (tk) {
            a = tk->work;
            debug_watch_fighter(a, x, y);
        }
        x -= 6;
    }
}

/* one setting of the sequence tool: its value and its bounds */
typedef struct {
    short v;
    short min;
    short max;
} SEQSET;

char g_debug_setting = 0;                    /* the setting chosen */
SEQSET g_debug_settings[12] = {
    { 0, 0, 7 },
    { 0, 0, 7 },
    { 0, 0, 6 },
    { 0, 0, 1 },
    { 0, 0, 1 },
    { 0, 0, 1 },
    { 0, 0, 1 },
    { 0, 0, 1 },
    { 0, 0, 255 },
    { 0, 0, 1 },
    { 0, 0, 1 },
    { 0, 0, 1 },
};
char g_debug_work_at = 0;                    /* the work byte chosen */

extern unsigned char g_cpu_level_setting;
extern unsigned char g_cpu_stage_setting;
extern unsigned short g_cpu_time;
extern long g_8C131E30;
extern short g_8C131E34;
extern long g_8C131E38;
extern long g_8C131E40;
extern unsigned char g_sides_playing;

/* the sequence tool: the stage and game levels, the timer, who plays each side, the test
 * modes and 32 work bytes */
void debug_sequence_menu(void)
{
    unsigned short btn;
    long i;
    long j;
    FTR *a;
    TASK *t;
    long k;
    char *side[2] = { "HUMAN", "CPU" };
    char onoff[2][4] = { "OFF", "ON" };

    if (g_debug_bits[1] & 64) {
        g_8C35AB70[0] = 255;
        btn = pad_read_board(2, 2);
        if (!g_8C35AB7C) {
            if (btn & 1) {
                g_debug_setting--;
            }
            if (btn & 2) {
                g_debug_setting++;
            }
            if (g_debug_setting < 0) {
                g_debug_setting = 11;
            }
            if (g_debug_setting >= 12u) {
                g_debug_setting = 0;
            }
            if (btn & 256) {
                g_debug_settings[g_debug_setting].v--;
            }
            if (btn & 2048) {
                g_debug_settings[g_debug_setting].v -= 16;
            }
            if (btn & 512) {
                g_debug_settings[g_debug_setting].v++;
            }
            if (btn & 4096) {
                g_debug_settings[g_debug_setting].v += 16;
            }
            if (g_debug_settings[g_debug_setting].v < g_debug_settings[g_debug_setting].min) {
                g_debug_settings[g_debug_setting].v = g_debug_settings[g_debug_setting].max;
            }
            if (g_debug_settings[g_debug_setting].v > g_debug_settings[g_debug_setting].max) {
                g_debug_settings[g_debug_setting].v = g_debug_settings[g_debug_setting].min;
            }
            if (btn & 8192) {
                if (g_debug_setting == 11) {
                    g_8C35AB7C = 1;
                }
            }
        } else {
            if (btn & 1) {
                g_debug_work_at -= 8;
            }
            if (btn & 2) {
                g_debug_work_at += 8;
            }
            if (btn & 4) {
                g_debug_work_at--;
            }
            if (btn & 8) {
                g_debug_work_at++;
            }
            g_debug_work_at &= 31;
            if (btn & 256) {
                g_debug_work[g_debug_work_at]--;
            }
            if (btn & 512) {
                g_debug_work[g_debug_work_at]++;
            }
            if (btn & 2048) {
                g_debug_work[g_debug_work_at] -= 16;
            }
            if (btn & 4096) {
                g_debug_work[g_debug_work_at] += 16;
            }
            if (btn & 8192) {
                g_8C35AB7C = 0;
            }
        }
        g_cpu_level_setting = g_debug_settings[0].v;
        g_cpu_stage_setting = g_debug_settings[1].v;
        g_cpu_time = g_debug_settings[2].v * 10;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 3; j++) {
                t = g_teams[i].tasks[j];
                if (t) {
                    a = t->work;
                    a->id &= -769;
                    if ((&g_debug_settings[3])[i].v) {
                        a->id |= 512;
                        g_teams[i].played_by = 2;
                        g_sides_playing &= ~(1 << i);
                    } else {
                        a->id |= 256;
                        g_teams[i].played_by = 1;
                        g_sides_playing |= 1 << i;
                    }
                }
            }
        }
        g_8C131E30 = g_debug_settings[7].v;
        g_8C131E34 = g_debug_settings[8].v;
        g_8C131E38 = g_debug_settings[9].v;
        g_8C35AB74 = g_debug_settings[11].v;
        g_8C131E40 = g_debug_settings[10].v;
        njPrintColor(-1);
        njPrint(0x150018, "SEQUENCE TOOL");
        njPrint(g_debug_setting + 26 | 0x140000, ">");
        njPrint(0x15001A, "Stage Level   : %d", g_cpu_level_setting);
        njPrint(0x15001B, "Game Level    : %d", g_cpu_stage_setting);
        njPrint(0x15001C, "GameTimer     : %d", g_cpu_time);
        for (i = 0; i < 4; i++) {
            njPrint(i + 29 | 0x150000, "%dP Side Mode  : %s", i + 1, side[(&g_debug_settings[3])[i].v]);
        }
        njPrintColor(0xFFFF0000);
        njPrint(0x150021, "TestPlayMode  : %s", onoff[g_8C131E30]);
        njPrint(0x150022, "TestPlayNo    : %X", (unsigned short)g_8C131E34);
        njPrint(0x150023, "AutoGuardMode : %s", onoff[g_8C131E38]);
        njPrint(0x150024, "FirstGuardMode: %s", onoff[g_8C131E40]);
        njPrint(0x150025, "WorkPlaydMode : %s", onoff[g_8C35AB74]);
        for (i = 0; i < 4; i++) {
            njPrintColor(0xFFFF0000);
            njPrint(i + 38 | 0x150000, "Work:");
            for (j = 0; j < 8; j++) {
                k = i * 8 + j;
                if (k == g_debug_work_at) {
                    njPrintColor(0xFF00FF00);
                } else {
                    njPrintColor(0xFFFF0000);
                }
                njPrint((j * 3 + 26) << 16 | (i + 38), " %02X", g_debug_work[k]);
            }
        }
    } else {
        g_8C35AB7C = 0;
        g_debug_work_at = 0;
    }
    return;
}

/* clears the four hit logs */
void hit_logs_clear(void)
{
    long j;
    long i;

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

/* clears one */
void hit_log_clear(long i)
{
    long j;
    long unused;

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

/* adds a hit to side i's log, dropping the oldest when it is full */
void hit_log_add(long i, HITREC *h)
{
    long j;
    long n;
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

/* the hit logs of the two sides */
void hit_logs_draw(void)
{
    long j = 0;
    long i = 0;
    long xs[2] = { 5, 42 };

    if (g_debug_bits[2] & 256) {
        njPrintColor(-1);
        for (i = 0; i < 2; i++) {
            njPrint(xs[i] << 16 | 14, "%3dHIT %3d ", g_hit_logs[i].max, g_hit_logs[i].sum);
            for (j = 0; j < g_hit_logs[i].n; j++) {
                switch (g_hit_logs[i].rec[j].b8) {
                case 0:
                    njPrintColor(-1);
                    break;
                case 1:
                    njPrintColor(0xFFFF0000);
                    break;
                case 2:
                    njPrintColor(0xFF0000FF);
                    break;
                case 3:
                    njPrintColor(0xFF00FFFF);
                    break;
                default:
                    njPrintColor(-1);
                    break;
                }
                njPrint(xs[i] << 16 | (j + 15), "DM %2d %3d(%3d%%) %3d %3d", g_hit_logs[i].rec[j].w4,
                        g_hit_logs[i].rec[j].w0, g_hit_logs[i].rec[j].w2, g_hit_logs[i].rec[j].w10,
                        g_hit_logs[i].rec[j].w12);
            }
        }
    }
}

unsigned short *motions_table(void);
unsigned char motion_state_flags(long ch, unsigned char a, short b);
void fixed_font_color(unsigned long col);
void fixed_font_print_scaled(long x, ...);

/* draws command k of the command list as button icons from x, y; returns its length */
long draw_command_icons(short x, short y, long k, long colmode)
{
    long n;
    unsigned short *p;
    unsigned short *base;
    unsigned short h;
    short u24;
    short u22;
    short u20;
    unsigned short cnt;
    short u16;
    short u14;
    short u12;
    unsigned short r;
    unsigned short w8;
    unsigned short btn;
    unsigned short w4;
    short fl;

    base = motions_table();
    if (!base) {
        return 0;
    }
    cnt = *base;
    if (!(cnt > k)) {
        return 0;
    }
    h = (base + k)[1] / 2;
    p = base + h;
    r = *p++;
    for (n = r - 1; n >= 0; n--) {
        w4 = *p++;
        fl = (w4 & 4064) >> 5;
        w8 = *p++;
        btn = *p++;
        if (fl) {
            fixed_font_color(0xFFFF0000);
        } else {
            switch (colmode) {
            case 0:
                fixed_font_color(-1);
                break;
            case 1:
                fixed_font_color(0xFFFCB212);
                break;
            case 2:
                fixed_font_color(0xFF11FD43);
                break;
            }
        }
        switch (btn) {
        case 0:
            fixed_font_print_scaled(x + n, y, 15.5f, 16, "N");
            break;
        case 1:
            fixed_font_print_scaled(x + n, y, 15.5f, 16, "r");
            break;
        case 2:
            fixed_font_print_scaled(x + n, y, 15.5f, 16, "v");
            break;
        case 4:
            fixed_font_print_scaled(x + n, y, 15.5f, 16, "t");
            break;
        case 8:
            fixed_font_print_scaled(x + n, y, 15.5f, 16, "p");
            break;
        case 16:
            fixed_font_print_scaled(x + n, y, 15.5f, 16, "s");
            break;
        case 32:
            fixed_font_print_scaled(x + n, y, 15.5f, 16, "q");
            break;
        case 64:
            fixed_font_print_scaled(x + n, y, 15.5f, 16, "u");
            break;
        case 128:
            fixed_font_print_scaled(x + n, y, 15.5f, 16, "w");
            break;
        case 49:
            fixed_font_print_scaled(x + n, y, 15.5f, 16, "r");
            break;
        case 194:
            fixed_font_print_scaled(x + n, y, 15.5f, 16, "v");
            break;
        case 84:
            fixed_font_print_scaled(x + n, y, 15.5f, 16, "t");
            break;
        case 168:
            fixed_font_print_scaled(x + n, y, 15.5f, 16, "p");
            break;
        case 21:
            fixed_font_print_scaled(x + n, y, 15.5f, 16, "s");
            break;
        case 41:
            fixed_font_print_scaled(x + n, y, 15.5f, 16, "q");
            break;
        case 70:
            fixed_font_print_scaled(x + n, y, 15.5f, 16, "u");
            break;
        case 138:
            fixed_font_print_scaled(x + n, y, 15.5f, 16, "w");
            break;
        case 256:
            fixed_font_print_scaled(x + n, y, 15.5f, 12, "A");
            break;
        case 512:
            fixed_font_print_scaled(x + n, y, 15.5f, 12, "B");
            break;
        case 1024:
            fixed_font_print_scaled(x + n, y, 15.5f, 12, "C");
            break;
        case 2048:
            fixed_font_print_scaled(x + n, y, 15.5f, 12, "D");
            break;
        case 4096:
            fixed_font_print_scaled(x + n, y, 15.5f, 12, "E");
            break;
        case 8192:
            fixed_font_print_scaled(x + n, y, 15.5f, 12, "S");
            break;
        }
    }
    return r;
}

/* clears side i's input log */
void input_log_clear(long i)
{
    long j;
    long unused;

    for (j = 0; j < 18; j++) {
        g_input_logs[i].a[j] = 0;
        g_input_logs[i].b[j] = 0;
    }
    g_input_logs[i].l0 = 0;
    g_input_logs[i].w76 = 0;
    g_input_logs[i].w78 = 0;
}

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
int command_read(long ch, long idx, CMD *c);

/* the command list of each side's member and the input log */
void debug_command_list(void)
{
    long i;
    long j;
    long cnt;
    unsigned short btn;
    CMD c;
    long n;
    PLAYER *pl;
    unsigned short ch;
    long p;
    long k;
    long st;
    long m;
    long w;

    if (g_debug_bits[2] & 0x10000) {
        for (i = 0; i < 2; i++) {
            pl = &g_teams[i];
            ch = pl->team[pl->b3].b4;
            n = command_read(ch, 0, &c);
            btn = pad_read(i, 1);
            if (btn & 8192) {
                btn = pad_read(i, 7);
                if (btn & 1) {
                    g_input_logs[i].w78--;
                }
                if (btn & 2) {
                    g_input_logs[i].w78++;
                }
                if (g_input_logs[i].w78 < 0) {
                    g_input_logs[i].w78 = 0;
                }
                if (g_input_logs[i].w78 >= n - 1) {
                    g_input_logs[i].w78 = n - 1;
                }
            }
            k = 0;
            m = 0;
            for (j = 0; j < n; j++) {
                command_read(ch, j, &c);
                if (c.b33 == 0) {
                    if (c.w4 >= 35) {
                        if (m >= g_input_logs[i].w78) {
                            p = i * 20 + 1;
                            st = motion_state_flags(ch, 0, c.w0) & 240;
                            switch (st) {
                            case 0:
                            case 16:
                            case 32:
                            case 48:
                            case 64:
                                w = draw_command_icons(p, k + 7, c.w4 - 35, 0);
                                fixed_font_color(-1);
                                break;
                            case 80:
                                w = draw_command_icons(p, k + 7, c.w4 - 35, 1);
                                fixed_font_color(0xFFFCB212);
                                break;
                            case 96:
                                w = draw_command_icons(p, k + 7, c.w4 - 35, 2);
                                fixed_font_color(0xFF11FD43);
                                break;
                            default:
                                w = draw_command_icons(p, k + 7, c.w4 - 35, 0);
                                fixed_font_color(-1);
                                break;
                            }
                            p += w;
                            fixed_font_print_scaled(p, k + 7, 15.5f, 16, "+");
                            cnt = 0;
                            p++;
                            if (c.w8 & 256) {
                                fixed_font_print_scaled(p + cnt, k + 7, 15.5f, 12, "A");
                                cnt++;
                            }
                            if (c.w8 & 512) {
                                fixed_font_print_scaled(p + cnt, k + 7, 15.5f, 12, "B");
                                cnt++;
                            }
                            if (c.w8 & 1024) {
                                fixed_font_print_scaled(p + cnt, k + 7, 15.5f, 12, "C");
                                cnt++;
                            }
                            if (c.w8 & 2048) {
                                fixed_font_print_scaled(p + cnt, k + 7, 15.5f, 12, "D");
                                cnt++;
                            }
                            if (c.w8 & 4096) {
                                fixed_font_print_scaled(p + cnt, k + 7, 15.5f, 12, "E");
                                cnt++;
                            }
                            if (c.w8 & 8192) {
                                fixed_font_print_scaled(p + cnt, k + 7, 15.5f, 12, "S");
                                cnt++;
                            }
                            if (++k >= 17) {
                                break;
                            }
                        } else {
                            m++;
                        }
                    }
                }
            }
        }
    }
    if (g_debug_bits[2] & 0x8000) {
        for (i = 0; i < 2; i++) {
            btn = pad_read(i, 2);
            if (btn & 8192) {
                input_log_clear(i);
            }
            btn = pad_read(i, 1);
            if (g_input_logs[i].w76 != btn) {
                if (g_input_logs[i].l0 == 18) {
                    for (j = 1; j < 18; j++) {
                        g_input_logs[i].a[j - 1] = g_input_logs[i].a[j];
                        g_input_logs[i].b[j - 1] = g_input_logs[i].b[j];
                    }
                    g_input_logs[i].l0 = 17;
                }
                g_input_logs[i].a[g_input_logs[i].l0] = btn;
                g_input_logs[i].b[g_input_logs[i].l0] = 0;
                if ((g_input_logs[i].w76 & 255) == (btn & 255)) {
                    g_input_logs[i].b[g_input_logs[i].l0] = 1;
                }
                if ((g_input_logs[i].w76 & 16128) == (btn & 16128)) {
                    g_input_logs[i].b[g_input_logs[i].l0] = 2;
                }
                g_input_logs[i].w76 = btn;
                g_input_logs[i].l0++;
            }
        }
        i = 0;
        for (i = 0; i < 2; i++) {
            for (j = 0; j < g_input_logs[i].l0; j++) {
                if (g_input_logs[i].b[j] & 1) {
                    fixed_font_color(0xFFFF0000);
                } else {
                    fixed_font_color(-1);
                }
                switch (g_input_logs[i].a[j] & 255) {
                case 0:
                    fixed_font_print_scaled(i * 20 + j + 1, 26, 15.5f, 16, "N");
                    break;
                case 1:
                    fixed_font_print_scaled(i * 20 + j + 1, 26, 15.5f, 16, "r");
                    break;
                case 2:
                    fixed_font_print_scaled(i * 20 + j + 1, 26, 15.5f, 16, "v");
                    break;
                case 4:
                    fixed_font_print_scaled(i * 20 + j + 1, 26, 15.5f, 16, "t");
                    break;
                case 8:
                    fixed_font_print_scaled(i * 20 + j + 1, 26, 15.5f, 16, "p");
                    break;
                case 5:
                    fixed_font_print_scaled(i * 20 + j + 1, 26, 15.5f, 16, "s");
                    break;
                case 9:
                    fixed_font_print_scaled(i * 20 + j + 1, 26, 15.5f, 16, "q");
                    break;
                case 6:
                    fixed_font_print_scaled(i * 20 + j + 1, 26, 15.5f, 16, "u");
                    break;
                case 10:
                    fixed_font_print_scaled(i * 20 + j + 1, 26, 15.5f, 16, "w");
                    break;
                }
                cnt = 0;
                if (g_input_logs[i].b[j] & 2) {
                    fixed_font_color(0xFFFF0000);
                } else {
                    fixed_font_color(-1);
                }
                if (g_input_logs[i].a[j] & 256) {
                    fixed_font_print_scaled(i * 20 + j + 1, 25 - cnt, 15.5f, 12, "A");
                    cnt++;
                }
                if (g_input_logs[i].a[j] & 512) {
                    fixed_font_print_scaled(i * 20 + j + 1, 25 - cnt, 15.5f, 12, "B");
                    cnt++;
                }
                if (g_input_logs[i].a[j] & 1024) {
                    fixed_font_print_scaled(i * 20 + j + 1, 25 - cnt, 15.5f, 12, "C");
                    cnt++;
                }
                if (g_input_logs[i].a[j] & 2048) {
                    fixed_font_print_scaled(i * 20 + j + 1, 25 - cnt, 15.5f, 12, "D");
                    cnt++;
                }
                if (g_input_logs[i].a[j] & 4096) {
                    fixed_font_print_scaled(i * 20 + j + 1, 25 - cnt, 15.5f, 12, "E");
                    cnt++;
                }
                if (g_input_logs[i].a[j] & 8192) {
                    fixed_font_print_scaled(i * 20 + j + 1, 25 - cnt, 15.5f, 12, "S");
                    cnt++;
                }
            }
        }
    }
}

/* a sound tool slot (152 bytes) */
typedef struct {
    long l0[5];                 /* 0 */
    long x20[22];               /* 20 */
    short w108;                 /* 108 */
    short w110;                 /* 110 */
    short w112;                 /* 112 */
    short w114;                 /* 114 */
    short w116;                 /* 116 */
    char unk118[2];
    long l120;                  /* 120 */
    long l124[6];               /* 124 */
    unsigned char b148;         /* 148 */
    char unk149[3];
} SNDSLOT;
extern SNDSLOT g_characters[19];
extern char g_character_slot_next;
void character_slot_clear(SNDSLOT *p);

void character_slots_clear(void)
{
    long i;
    long unused;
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
    long i;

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

extern long g_sound_tables;
extern long g_8C35BD28;
extern long g_8C35BD2C;
extern long g_8C35BD30;
extern long g_8C35BD34;
extern long g_8C35BD38;
extern long g_8C35BD3C;
extern long g_8C35BD40;
extern long g_demo_sounds1;
extern long g_demo_sounds2;
extern long g_demo_sounds3;
extern long g_demo_sounds4;

void sound_tables_clear(long k)
{
    switch (k) {
    case 0:
        g_sound_tables = 0;
        g_8C35BD28 = 0;
        g_8C35BD2C = 0;
        g_8C35BD30 = 0;
        break;
    case 1:
        g_8C35BD34 = 0;
        g_8C35BD38 = 0;
        g_8C35BD3C = 0;
        g_8C35BD40 = 0;
        break;
    case 2:
        g_demo_sounds1 = 0;
        g_demo_sounds2 = 0;
        g_demo_sounds3 = 0;
        g_demo_sounds4 = 0;
        break;
    }
}
