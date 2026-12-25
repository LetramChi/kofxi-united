/* tagpass.c - a fighter's pass while his team is being tagged (func_00186220). Its place is player.c, but the original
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
    short w0;
    short w2;
    char unk4[68];
    int l72;
    int l76;
    char unk80[60];
    unsigned char b140;
    char unk141[15];
    int l156;
    char unk160[60];
    unsigned int l220;
    int l224;
    int l228;
    unsigned short w232;
    unsigned short w234;
    unsigned short w236;
    unsigned short w238;
    unsigned short w240;
    unsigned short w242;
    unsigned short w244;
    unsigned char b246;
    unsigned char b247;
    char unk248[264];
    unsigned char *p512;
    char b516;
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
    unsigned char b1264;
    char unk1265[5];
    short w1270;
    unsigned short w1272;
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
    char b1521;
    char unk1522[6];
    char x1528[8];
} OBJ;
typedef struct {
    char unk0;
    unsigned char b1;
    char unk2[6];
    short w8;
    short w10;
    short w12;
    short w14;
    char b16;
    char unk17[7];
    char b24;
    char b25;
    char unk26[6];
} MEMBER;
typedef struct {
    char unk0[3];
    unsigned char b3;
    char unk4[1];
    unsigned char b5;
    char unk6[1];
    char b7;
    char unk8[4];
    int l12;
    unsigned char b16;
    char unk11[7];
    unsigned short w24;
    unsigned short w26;
    char unk1C[12];
    unsigned char b40[3];
    char b43;
    char unk2C[2];
    short w44;
    short w46[3];
    short w52;
    char unk38[4];
    int l60;
    char unk40[36];
    TASK *t84;
    TASK *t88;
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
TASK *func_00189F20(int player);
void func_00186E70(OBJ *p);
void func_00185FB0(OBJ *p);
PADW *func_00189EC0(int id);
short func_0018B070(OBJ *p);
void func_0016ABF0(OBJ *p);
void func_0016ABF0(OBJ *p);
void func_00185FB0(OBJ *p);
/* a fighter task pass while the team is being tagged */
void func_00186220(TASK *t)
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
    nt = func_00189F20(a->l220);
    q = nt->work;
    pw = func_00189EC0(q->l220);
    port = (a->l220 & 12) >> 2;
    tt = teams[port].t84;
    fl = tt->work;
    func_00186E70(q);
    if (q->w236 == 81) {
        q->b246 = 8;
    } else if (q->w236 == 159 || (q->fl2[0] & 0x10000000)) {
        if (fl == q) {
            q->b246 = 2;
            q->w240 = 0;
            func_0016ABF0(q);
            q->fl2[0] &= 0xEFFFFFFF;
            pw->b22 &= 252;
            go = 0;
        } else {
            q->fl2[0] &= 0xEFFFFFFF;
            q->b246 = 8;
            go = 0;
        }
    } else if (q->w236 == 0) {
        if (fl == q) {
            q->b246 = 2;
            pw->b22 &= 252;
        } else {
            q->fl2[0] &= 0xEFFFFFFF;
            q->b246 = 8;
            go = 0;
        }
    } else if (q->w236 == 5) {
        if (fl == q) {
            q->b246 = 2;
            pw->b22 &= 252;
        } else {
            q->fl2[0] &= 0xEFFFFFFF;
            q->b246 = 8;
            go = 0;
        }
    } else if (q->fl[2] & 1) {
        q->b246 = 2;
        pw->b22 &= 252;
    } else if (q->fl[2] & 512) {
        q->b246 = 2;
        pw->b22 &= 252;
    }
    if (go) {
        if ((act = func_0018B070(q)) != -1) {
            q->w240 = act;
            func_0016ABF0(q);
        }
    }
    func_00185FB0(q);
    return;
}
