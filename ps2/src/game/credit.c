/* credit.c - the credits once a frame: who may join or continue, the "FREE PLAY" and credit
 * displays
 * From kofxi-atomiswave's src/game/credit.c, the same game on another board. */
#include "game/kofxi.h"

typedef struct {
    int unk[4];
    void *work;                 /* 16 */
} TASK;

/* the board's credit setting (17 bytes) */
typedef struct {
    char b0;                    /* 0: free play */
    char b1;                    /* 1: each player has its own credits */
    char unk2[15];
} SX_SETTING;

/* a player's coins and credits (8 bytes) */
typedef struct {
    char unk0[4];
    unsigned short w4;          /* 4: the credits */
    unsigned char b6;           /* 6: */
    char unk7;
} SX_CREDITSLOT;

/* the shared credits as the board counts them (3 bytes) */
typedef struct {
    unsigned char b0;           /* 0: the credits */
    unsigned char b1;           /* 1: the coins a credit takes */
    unsigned char b2;           /* 2: the coins put in towards the next */
} SX_CREDITINFO;

/* the credits (48 bytes) */
typedef struct {
    char unk0[7];
    unsigned char b7;           /* 7: */
    char unk8[2];
    unsigned short w10;         /* 10: the shared credits */
    char unk12[2];
    unsigned char b14;
    char unk15;
    SX_CREDITSLOT e[4];         /* 16: each player's */
} SX_CREDIT;

void func_0019F6F0(SX_SETTING *s);
void func_0019F700(SX_CREDIT *c);

/* a place on the screen */
typedef struct {
    float x;
    float y;
} POSF;

extern POSF g_8C1306C4[];              /* where each side's notice goes: with a credit */
extern POSF g_8C1306D4[];              /* to insert coins */
extern POSF g_8C1306E4[];
extern POSF g_8C1306F4[];
extern char g_8C12EE4C[];              /* the notices' sprites: "INSERT COIN" */
extern char D_00366148[];              /* "FREE PLAY" */
extern char D_00366150[];
extern char g_8C12EF24[];              /* "PRESS START" */
extern char D_009BD538[];
extern POSF D_00363730[];              /* where each side's notice goes in versus mode */
extern float D_00363740[];
extern int D_00363750[];
extern float g_8C13072C[];
extern float g_8C130734[];
extern float D_00363760[];
extern float D_00363790[];
/* where a side's countdown digits go */
typedef struct {
    POSF tens;
    POSF ones;
} DIGPOS;

extern DIGPOS D_00363770[];
extern char D_003660C0[][8];           /* the digits' sprites from [20] */
extern char D_00366158[];
extern char D_00366220[];
extern short D_009BDA80[2];            /* the join countdown: seconds, frames */
extern short D_009BDA78[2];            /* the continue countdown */
extern unsigned char sides_in_play;
extern unsigned char D_009BDAF0;
extern unsigned char D_009BDAB8[];

extern unsigned char D_009BDAD0;
extern unsigned char D_009BDAC8;
extern unsigned short scene;
extern unsigned char D_009BDAA0;
extern unsigned char D_009BDAE0;
extern unsigned char D_009BDAD8_2;
extern int D_009BDA70;
extern unsigned char D_009BDA58[];
extern unsigned char D_0092F360;

void sxCreditGetSetting(SX_SETTING *s);
void sxCreditGet(SX_CREDIT *c);
unsigned char sxCreditGetEvent(void);
int sxCoinGetError(void);
void func_0014E130(void);
int func_001502A0(int n);
void func_0017C2B0(void);
void func_00175E70(void);
void task_set(void (*func)(void));
void func_001A0700(void);
void sxCreditGetInfo(unsigned char port, SX_CREDITINFO *info);
extern char D_003661B0[];
extern char D_003661B8[];
void func_0019B800(unsigned int col);
void func_0019B810(int x, ...);
void func_001756A0(SX_CREDIT *cr);
void func_001756B0(SX_CREDIT *cr);
void func_001A0BE0(unsigned char side);
void func_001A0B80(unsigned char side);
int sxCreditIsReady(int port);
unsigned short func_00171CB0(int pad, int kind);
void func_001788C0(void *spr, void *tex, float x, float y, int a, int b, float z, float w,
                int c, int d);

void func_00174C70(SX_SETTING *set, SX_CREDIT *cr);
void func_00174CF0(SX_SETTING *set, SX_CREDIT *cr);
void func_00174F40(SX_SETTING *set, SX_CREDIT *cr);
void f_8C0D586C(SX_SETTING *set, SX_CREDIT *cr);
void f_8C0D523C(SX_SETTING *set, SX_CREDIT *cr, float x, float y, int side);
void f_8C0D537C(SX_SETTING *set, SX_CREDIT *cr, float x, float y, int side);
void func_00175160(int side, float x, float y);
void func_001754E0(int side, float x, float y);

/* the file's variables, in the order they have in RAM (8C369644-8C369688) */
unsigned char D_009B9E58;

/* whether a credit is in: 0 none or free play, 1 one, 2 not yet */
/* whether a credit is in: none is needed here */
unsigned short func_00174C40(void)
{
    SX_SETTING set;
    SX_CREDIT cr;

    func_0019F6F0(&set);
    func_0019F700(&cr);
    return 0;
}

/* the credit display, when the game shows one */
void func_00174C70(SX_SETTING *set, SX_CREDIT *cr)
{
    char u0[28];

    if (D_009BDAE0 & 2) {
        return;
    }
    if (!(scene & 0xFF00)) {
        return;
    }
    if ((scene & 0xFF00) != 0x300) {
        if (!(D_009BDA70 & 64)) {
            return;
        }
        func_00174CF0(set, cr);
    } else {
        func_00174F40(set, cr);
    }
}

/* the notice under each side: insert coin, press start or free play */
extern POSF D_003636F0[];
void func_00174CF0(SX_SETTING *set, SX_CREDIT *cr)
{
    int i;
    int j;
    int n;
    float x;
    float y;

    if (D_009BDAD8_2 & 3) {
        if ((unsigned char)set->b0 == 0) {
            if ((unsigned char)set->b1 != 0) {
                for (i = 0; i < D_009BDAA0; i++) {
                    x = D_003636F0[i + 2].x;
                    y = D_003636F0[i + 2].y;
                    n = 0;
                    for (j = 0; j < D_009BDAA0; j++) {
                        if (cr->e[j].b6 != 1 && cr->e[j].w4 <= 0) {
                            n++;
                        }
                    }
                    if (n >= 2) {
                        func_001788C0(D_00366150, D_009BD538, 272.0f, 328.0f, 0, 1, 17.0f, 512.0f, -1, 0);
                    } else {
                        func_001788C0(D_00366150, D_009BD538, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
                    }
                }
            } else {
                func_001788C0(D_00366150, D_009BD538, 278.0f, 328.0f, 0, 1, 17.0f, 512.0f, -1, 0);
            }
        } else {
            func_001788C0(D_00366150, D_009BD538, 278.0f, 328.0f, 0, 1, 17.0f, 512.0f, -1, 0);
        }
    } else {
        func_001788C0(D_00366148, D_009BD538, 250.0f, 328.0f, 0, 1, 17.0f, 512.0f, -1, 0);
    }
}

/* the notices in versus mode, one for each side */
void func_00174F40(SX_SETTING *set, SX_CREDIT *cr)
{
    int i;
    float x;
    float y;

    for (i = 0; i < D_009BDAA0; i++) {
        if (D_009BDAD8_2 & (1 << i)) {
            if (!(sides_in_play & (1 << i))) {
                if (!(D_009BDA70 & 64)) {
                    return;
                }
                x = D_00363730[i].x;
                y = D_00363730[i].y;
                y += 20.0f;
                func_001788C0(D_00366150, D_009BD538, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
            }
        } else {
            if (D_00363750[D_009BDAB8[i]] != 255) {
                if (!D_009BDAF0) {
                    if (D_009BDA70 & 64) {
                        x = D_00363740[i];
                        y = -4.0f;
                        y += 20.0f;
                        func_001788C0(D_00366148, D_009BD538, x - 28.0f, y, 0, 1, 17.0f, 512.0f, -1, 0);
                    }
                }
                if (D_009BDAF0 & (1 << i)) {
                    func_00175160(i, x, y);
                } else if (D_009BDAF0 & ((1 << i) << 2)) {
                    func_001754E0(i, x, y);
                }
            }
        }
    }
}

/* a side's countdown to join: the seconds left, counted down a frame at a time, and start
 * cuts it short */
void func_00175160(int side, float x, float y)
{
    int tens;
    int ones;
    unsigned short key;

    key = 0;
    x = D_00363760[side];
    y = -4.0f;
    func_001788C0(D_00366158, D_009BD538, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
    if (D_009B9E58 == 1) {
        if (sxCreditIsReady(side) == 1) {
            D_009BDA80[0] = 20;
            D_009BDA80[1] = 60;
        }
    } else if (D_009B9E58 == 2) {
        if (sxCreditIsReady(side) == 1) {
            D_009BDA80[0] = 20;
            D_009BDA80[1] = 60;
        }
    }
    tens = D_009BDA80[0] / 10;
    ones = D_009BDA80[0] % 10;
    x = D_00363770[side].tens.x;
    y = D_00363770[side].tens.y;
    if (tens) {
        func_001788C0(D_003660C0[tens + 20], D_009BD538, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
    }
    x = D_00363770[side].ones.x;
    y = D_00363770[side].ones.y;
    func_001788C0(D_003660C0[ones + 20], D_009BD538, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
    if (--D_009BDA80[1] < 0) {
        D_009BDA80[1] = 59;
        if (--D_009BDA80[0] < 0) {
            D_009BDA80[0] = 0;
            D_009BDAF0 &= ~(1 << side);
            D_009BDAF0 |= (1 << side) << 2;
            func_001A0BE0(side);
            D_009BDA78[0] = 0;
            D_009BDA78[1] = 59;
        }
    }
    key = func_00171CB0(side, 2);
    key &= 0x1F00;
    if (D_009BDA80[0] <= 17) {
        if (key) {
            if (--D_009BDA80[0] < 0) {
                D_009BDA80[0] = 0;
                D_009BDA80[1] = 0;
                D_009BDAF0 &= ~(1 << side);
                D_009BDAF0 |= (1 << side) << 2;
                func_001A0BE0(side);
                D_009BDA78[0] = 0;
                D_009BDA78[1] = 59;
            } else {
                D_009BDA80[1] = 59;
            }
        }
    }
}

/* a side's countdown after joining */
void func_001754E0(int side, float x, float y)
{
    x = D_00363790[side];
    y = -4.0f;
    func_001788C0(D_00366220, D_009BD538, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
    if (--D_009BDA78[1] < 0) {
        D_009BDA78[1] = 59;
        if (--D_009BDA78[0] < 0) {
            D_009BDA78[0] = 0;
            D_009BDAF0 &= ~((1 << side) << 2);
            func_001A0B80(side);
        }
    }
}

#ifdef NON_MATCHING
/* 0x1756A0, not matching yet */
/* "CREDIT" and the shared credits, with the coins towards the next one */
void func_001756A0(SX_CREDIT *cr)
{
    unsigned char tens;
    unsigned char ones;
    float x;
    float y;
    SX_CREDITINFO info;

    sxCreditGetInfo(0, &info);
    x = 256.0f;
    y = 464.0f;
    func_001788C0(D_003661B0, D_009BD538, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
    if (cr->b7 != 1) {
        if (info.b2) {
            x = 356.0f;
            y = 464.0f;
            func_001788C0(D_003660C0[info.b2 + 32], D_009BD538, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
            x = 364.0f;
            y = 464.0f;
            func_001788C0(D_003661B8, D_009BD538, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
            x = 372.0f;
            y = 464.0f;
            func_001788C0(D_003660C0[info.b1 + 32], D_009BD538, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
        } else if (!info.b0) {
            x = 356.0f;
            y = 464.0f;
            func_001788C0(D_003660C0[info.b2 + 32], D_009BD538, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
            x = 364.0f;
            y = 464.0f;
            func_001788C0(D_003661B8, D_009BD538, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
            x = 372.0f;
            y = 464.0f;
            func_001788C0(D_003660C0[info.b1 + 32], D_009BD538, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
        }
    }
    tens = info.b0 / 10;
    ones = info.b0 % 10;
    if (tens) {
        x = 330.0f;
        y = 464.0f;
        func_001788C0(D_003660C0[tens + 32], D_009BD538, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
    }
    if (cr->b7 != 1 && !info.b0) {
        return;
    }
    x = 340.0f;
    y = 464.0f;
    func_001788C0(D_003660C0[ones + 32], D_009BD538, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
}
#endif

/* "CREDIT" for each player and each one's credits and coins */
void func_001756B0(SX_CREDIT *cr)
{
    unsigned char tens;
    unsigned char ones;
    float x;
    float y;
    SX_CREDITINFO info[2];

    sxCreditGetInfo(0, &info[0]);
    sxCreditGetInfo(1, &info[1]);
    x = 44.0f;
    y = 464.0f;
    func_001788C0(D_003661B0, D_009BD538, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
    x = 492.0f;
    if (cr->b7 != 1) {
        x = 444.0f;
    }
    y = 464.0f;
    func_001788C0(D_003661B0, D_009BD538, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
    if (cr->b7 != 1) {
        if (info[0].b2 != 0) {
            x = 152.0f;
            y = 464.0f;
            func_001788C0(D_003660C0[info[0].b2 + 32], D_009BD538, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
            x = 164.0f;
            y = 464.0f;
            func_001788C0(D_003661B8, D_009BD538, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
            x = 176.0f;
            y = 464.0f;
            func_001788C0(D_003660C0[info[0].b1 + 32], D_009BD538, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
        } else if (!info[0].b0) {
            x = 152.0f;
            y = 464.0f;
            func_001788C0(D_003660C0[info[0].b2 + 32], D_009BD538, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
            x = 164.0f;
            y = 464.0f;
            func_001788C0(D_003661B8, D_009BD538, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
            x = 176.0f;
            y = 464.0f;
            func_001788C0(D_003660C0[info[0].b1 + 32], D_009BD538, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
        }
        if (info[1].b2 != 0) {
            x = 552.0f;
            y = 464.0f;
            func_001788C0(D_003660C0[info[1].b2 + 32], D_009BD538, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
            x = 564.0f;
            y = 464.0f;
            func_001788C0(D_003661B8, D_009BD538, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
            x = 576.0f;
            y = 464.0f;
            func_001788C0(D_003660C0[info[1].b1 + 32], D_009BD538, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
        } else if (!info[1].b0) {
            x = 552.0f;
            y = 464.0f;
            func_001788C0(D_003660C0[info[1].b2 + 32], D_009BD538, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
            x = 564.0f;
            y = 464.0f;
            func_001788C0(D_003661B8, D_009BD538, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
            x = 576.0f;
            y = 464.0f;
            func_001788C0(D_003660C0[info[1].b1 + 32], D_009BD538, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
        }
    }
    tens = info[0].b0 / 10;
    ones = info[0].b0 % 10;
    if (tens) {
        x = 116.0f;
        y = 464.0f;
        func_001788C0(D_003660C0[tens + 32], D_009BD538, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
    }
    if (cr->b7 != 1) {
        if (info[0].b0) {
            x = 128.0f;
            y = 464.0f;
            func_001788C0(D_003660C0[ones + 32], D_009BD538, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
        }
    } else {
        x = 128.0f;
        y = 464.0f;
        func_001788C0(D_003660C0[ones + 32], D_009BD538, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
    }
    tens = info[1].b0 / 10;
    ones = info[1].b0 % 10;
    if (cr->b7 != 1) {
        if (tens) {
            x = 516.0f;
            y = 464.0f;
            func_001788C0(D_003660C0[tens + 32], D_009BD538, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
        }
        if (info[1].b0) {
            x = 528.0f;
            y = 464.0f;
            func_001788C0(D_003660C0[ones + 32], D_009BD538, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
        }
    } else {
        if (tens) {
            x = 564.0f;
            y = 464.0f;
            func_001788C0(D_003660C0[tens + 32], D_009BD538, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
        }
        x = 576.0f;
        y = 464.0f;
        func_001788C0(D_003660C0[ones + 32], D_009BD538, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
    }
}

/* a coin error: back to the attract mode, unless already there */
void func_00175E70(void)
{
    if (scene != 6) {
        task_set(func_001A0700);
    }
}

/* the data */
extern POSF g_8C1306C4[];
extern POSF g_8C1306D4[];
extern POSF g_8C1306E4[];
extern POSF g_8C1306F4[];
POSF D_00363730[] = { { 64.0f, -4.0f }, { 488.0f, -4.0f } };
float D_00363740[] = { 64.0f, 488.0f };
int D_00363750[] = { 254, 255, 254, 254 };
float D_00363760[] = { 14.0f, 508.0f };
DIGPOS D_00363770[] = { { { 100.0f, 26.0f }, { 113.0f, 26.0f } }, { { 594.0f, 26.0f }, { 607.0f, 26.0f } } };
float D_00363790[] = { 64.0f, 504.0f };
