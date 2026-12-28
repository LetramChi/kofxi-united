/* tagpass.c - a fighter's pass while his team is being tagged (fighter_task_while_tagged). Its place is player.c, but the original
 * compiled it in a longer file (docs/matching.md, "The size of the file") */
#include "game/kofxi.h"

typedef struct TASK {
    int unk[4];
    void *work;
    int unk20[2];
    struct TASK *t28;
} TASK;
typedef struct {
    char unk0[73];
    char b73;
    char unk74[1];
    char b75;
    char unk76[13];
    char b89;
    char unk90[1];
    char b91;
    char unk92[42];
    short s134;
    short s136;
    char unk138[1];
    unsigned char kind;
    char unk140[4];
    unsigned short w144;
    char unk146[6];
} FDRAW;
typedef struct {
    short a0;
    short a2;
    short a4;
    short a6;
    short a8;
    short a10;
    short a12;
    short a14;
    short a16;
    short a18;
    short a20;
    short a22;
    short a24;
    short a26;
    short a28;
    short a30;
    short a32;
    short a34;
    short a36;
    short a38;
    short a40;
    short a42;
    short a44;
    short k;
    short n;
    short reload;
    short a52[2][3];
    char b64;
    char b65;
    char b66;
    char b67;
    char b68;
    char b69;
    short a70;
    short a72;
} RPT;
typedef struct {
    short x;
    short y;
    char unk4[68];
    int frac_x;
    int frac_y;
    char unk80[60];
    unsigned char flips;
    char unk141[15];
    int l156;
    char unk160[60];
    unsigned int id;
    int l224;
    int l228;
    unsigned short w232;
    unsigned short chr;
    unsigned short action;
    unsigned short last_action;
    unsigned short new_action;
    unsigned short queued_action;
    unsigned short queued_action2;
    unsigned char asked_state;
    unsigned char form;
    char unk248[264];
    unsigned char *voice_script;
    char doing;
    char unk517[95];
    unsigned char b612;
    char unk613[3];
    char x616[8];
    int l624;
    char unk628[13];
    unsigned char b641;
    char unk642[10];
    int l652;
    char unk656[2];
    unsigned short w658;
    short w660;
    char unk662[6];
    char x668[8];
    char unk676[112];
    FDRAW draw;
    char unk940[64];
    unsigned char b1004;
    char unk1005[151];
    char x1156[8];
    int fl[3];
    int fl2[3];
    unsigned char b1188;
    char unk1189[1];
    RPT g;
    unsigned char round_flags;
    char unk1265[5];
    short voice_timer;
    unsigned short voice;
    short w1274;
    short w1276;
    short w1278;
    short w1280;
    short w1282;
    char unk1284[3];
    unsigned char b1287;
    char unk1288[4];
    short w1292;
    char unk1294[42];
    unsigned int l1336;
    char unk1340[65];
    char b1405;
    char unk1406[100];
    short w1506;
    char unk1508[13];
    char helper_slot;
    char unk1522[6];
    char x1528[8];
} OBJ;
typedef struct {
    char unk0;
    unsigned char chr;
    char unk2[6];
    short life;
    short red_life;
    short stun;
    short guard;
    char place;
    char unk17[7];
    char b24;
    char b25;
    char unk26[6];
} MEMBER;
typedef struct {
    char unk0[3];
    unsigned char b3;
    char unk4[1];
    unsigned char members;
    char won[1];
    char hits;
    char unk8[4];
    int l12;
    unsigned char b16;
    char unk11[7];
    unsigned short w24;
    unsigned short w26;
    char unk1C[12];
    unsigned char order[3];
    char won_how;
    char unk2C[2];
    short w44;
    short w46[3];
    short w52;
    char gauge[4];
    int l60;
    char unk40[36];
    TASK *floor_task;
    TASK *side_task;
    TASK *sub[3];
    TASK *tasks[3];
    char unk84[200];
    MEMBER team[3];
    char unk1AC[148];
    short w496;
    char unk242[6];
} PLAYER;
typedef struct {
    unsigned char id;
    char pad1[3];
    unsigned char st[3];
    char pad7[3];
    unsigned char last[3];
    char pad13[3];
    unsigned char cur[3];
    unsigned char b19;
    short w20;
    unsigned char b22;
    char pad23;
    short w24;
    short w26;
    unsigned short w28;
    char buf[2];
} PADW;
extern PLAYER teams[4];
TASK *member_task_of(int player);
void fighter_frame_begin(OBJ *p);
void fighter_effects_frame(OBJ *p);
PADW *side_work_of(int id);
short actions_idle(OBJ *p);
void action_start(OBJ *p);
void action_start(OBJ *p);
void fighter_effects_frame(OBJ *p);
/* a fighter task pass while the team is being tagged */
void fighter_task_while_tagged(TASK *t)
{
    PADW *pw;
    OBJ *a;
    short act;
    unsigned int port;
    TASK *tt;
    TASK *nt;
    OBJ *q;
    unsigned char go = 1;
    OBJ *fl;
    a = t->work;
    nt = member_task_of(a->id);
    q = nt->work;
    pw = side_work_of(q->id);
    port = (a->id & 12) >> 2;
    tt = teams[port].floor_task;
    fl = tt->work;
    fighter_frame_begin(q);
    if (q->action == 81) {
        q->asked_state = 8;
    } else if (q->action == 159 || (q->fl2[0] & 0x10000000)) {
        if (fl == q) {
            q->asked_state = 2;
            q->new_action = 0;
            action_start(q);
            q->fl2[0] &= 0xEFFFFFFF;
            pw->b22 &= 252;
            go = 0;
        } else {
            q->fl2[0] &= 0xEFFFFFFF;
            q->asked_state = 8;
            go = 0;
        }
    } else if (q->action == 0) {
        if (fl == q) {
            q->asked_state = 2;
            pw->b22 &= 252;
        } else {
            q->fl2[0] &= 0xEFFFFFFF;
            q->asked_state = 8;
            go = 0;
        }
    } else if (q->action == 5) {
        if (fl == q) {
            q->asked_state = 2;
            pw->b22 &= 252;
        } else {
            q->fl2[0] &= 0xEFFFFFFF;
            q->asked_state = 8;
            go = 0;
        }
    } else if (q->fl[2] & 1) {
        q->asked_state = 2;
        pw->b22 &= 252;
    } else if (q->fl[2] & 512) {
        q->asked_state = 2;
        pw->b22 &= 252;
    }
    if (go) {
        if ((act = actions_idle(q)) != -1) {
            q->new_action = act;
            action_start(q);
        }
    }
    fighter_effects_frame(q);
    return;
}
