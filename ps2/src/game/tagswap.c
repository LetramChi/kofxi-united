/* tagswap.c - tags the member on the floor out and the next one in (func_001859F0). In a file of its own because the
 * original compiled it in a longer one (docs/matching.md, "The size of the file") */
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
TASK *func_00189F60_2(unsigned int id);
void func_001859F0(PADW *w, short r);
unsigned char func_00189E10(int id);
void func_00185EB0(int id, int a, int b);
void func_00185F10(int id);
extern short D_009BDB1C;
extern short D_009BDB1E;
void func_001732C0(unsigned char side, int n);
/* tags the floor member out and the next one in */
void func_001859F0(PADW *w, short r)
{
    short d;
    unsigned char cur;
    unsigned char nxt;
    unsigned char lo;
    unsigned char hi;
    TASK *tn1;
    TASK *tn2;
    OBJ *bn;
    OBJ *qn;
    TASK *tc1;
    TASK *tc2;
    OBJ *ac;
    OBJ *qc;
    TASK *ot;
    short *x;
    unsigned short tA[4] = {64, 83, 72, 76};
    int tB[4] = {3, 10, 12, 3};
    int tC[4] = {4, 11, 13, 9};
    PLAYER *pa;
    PLAYER *pb;

    pa = &teams[w->id];
    pb = &teams[func_00189E10(w->id)];
    hi = (r & 240) >> 4;
    lo = (r & 15) + 1;
    cur = teams[w->id].b3;
    nxt = teams[w->id].b40[lo];
    tc1 = teams[w->id].sub[cur];
    ac = tc1->work;
    tc2 = teams[w->id].tasks[cur];
    qc = tc2->work;
    tn1 = teams[w->id].sub[nxt];
    bn = tn1->work;
    tn2 = teams[w->id].tasks[nxt];
    qn = tn2->work;
    ot = func_00189F60_2(qn->l220);
    x = ot->work;
    if (tc1 == 0) {
        return;
    }
    if (tc2 == 0) {
        return;
    }
    if (tn1 == 0) {
        return;
    }
    if (tn2 == 0) {
        return;
    }
    w->last[cur] = tC[hi];
    qc->draw.w144 = qc->draw.w144 | 32;
    qc->draw.b73 = 0;
    qc->draw.b75 = 0;
    qc->draw.b89 = 0;
    qc->draw.b91 = 0;
    w->last[nxt] = tB[hi];
    qn->w242 = tA[hi];
    qn->draw.w144 = qn->draw.w144 & ~32;
    qn->draw.w144 = qn->draw.w144 & ~0x80;
    qn->draw.b73 = 0;
    qn->draw.b75 = 0;
    qn->draw.b89 = 0;
    qn->draw.b91 = 0;
    w->b19 = qc->b140;
    func_001732C0(w->id, 16);
    switch (hi) {
    case 0:
    case 2:
        w->w20 = pa->w496;
        d = 820;
        if (w->b19 & 2) {
            d = -d;
        }
        qn->w0 = w->w20 + d;
        qn->b140 = w->b19;
        break;
    case 1:
        w->w20 = pb->w496;
        d = 820;
        if (w->b19 & 2) {
            d = -d;
        }
        qn->w0 = w->w20 + d;
        qn->b140 = w->b19;
        break;
    case 3:
        d = 820;
        qn->b140 = w->b19 & ~2;
        if (qc->w0 < pb->w496) {
            w->w20 = D_009BDB1C;
            qn->w0 = w->w20 - d;
            qn->b140 |= 2;
        } else {
            w->w20 = D_009BDB1E;
            qn->w0 = w->w20 + d;
        }
        break;
    default:
        w->w20 = pa->w496;
        d = 820;
        if (w->b19 & 2) {
            d = -d;
        }
        qn->w0 = w->w20 + d;
        qn->b140 = w->b19;
        break;
    }
    qn->w2 = 672;
    qn->l72 = 0;
    qn->l76 = 0;
    teams[w->id].t84 = tn2;
    teams[w->id].b3 = nxt;
    teams[w->id].w52 = 600;
    if (hi == 3) {
        func_00185F10(w->id);
    } else {
        func_00185EB0(w->id, 0, lo);
    }
}
