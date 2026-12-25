/* entry.c - the match's settings and who is playing: the resets, the board's settings, and
 * once a frame a side joining or continuing, wherever the game is
 * From kofxi-atomiswave's src/game/entry.c, the same game on another board. */
#include "game/kofxi.h"

typedef struct {
    int unk[4];
    void *work;                 /* 16 */
} TASK;

/* a player, as far as this file writes it (504 bytes) */
typedef struct {
    char unk0[10];
    unsigned char b10;           /* 10: how the player plays */
    char unkB[9];
    unsigned short w20;          /* 20: the wins in a row */
    char unk16[46];
    int l68;                     /* 68 */
    int l72;                     /* 72 */
    int l76;                     /* 76: the score */
    char unk50[504];
} PLAYER;                       /* 0x248 bytes; a field's name carries its place on the arcade */

/* the operator's settings, saved in the backup memory */
extern unsigned char g_8C189129;
extern unsigned char g_8C18912A;
extern unsigned char g_8C18912B;
extern unsigned char g_8C18912C;
extern unsigned char g_8C18912D;
extern unsigned char g_8C18912E;
extern unsigned char g_8C18912F;
extern unsigned char g_8C189130;
extern unsigned char g_8C189131;
extern unsigned char g_8C189132;
extern unsigned char g_8C189133;

extern int D_009BA1F8;
extern unsigned char D_009BDAD8_2;
extern unsigned char D_009BDAF0;
extern int D_009BDA10_2;
extern char D_009BDA08;                /* the round's step */
extern unsigned char D_009BD9F8_2;
extern unsigned char D_009BD9F0;
extern unsigned char D_009BD9E8;
extern unsigned char D_009BD9E0;
extern unsigned char D_009BD9D8;
extern unsigned char D_009BD9D0;       /* 255: a screen is already ending */
extern unsigned char D_009BDB08;
extern unsigned char sides_in_play;       /* the sides playing, a bit each */
extern unsigned char D_009BDB00;
extern unsigned char D_009BDAF8_2;       /* the side that has just joined */
extern unsigned char D_009BDAD0;
extern unsigned char D_009BDAC8;       /* the sides with new credits */
extern unsigned short scene;      /* what the game is showing: kind and screen */
extern unsigned char D_009BDAB8[];
extern unsigned char D_009BDAA0;       /* the sides */
extern int D_009BDA48;
extern PLAYER teams[4];
extern unsigned char D_009BB828[];
extern unsigned char D_009BB820[];

void func_00130800(void);
void func_00156340(void (*func)(TASK *t));
void task_set(void (*func)(TASK *t));
void func_0019FDD0(void);
void func_001A0430(void);
void func_001A0790(void);
void func_001A0870(unsigned char side);
void func_001A08B0(unsigned char side);
void f_8C095398(void);
void func_001A0CF0(void);
void func_001A0D40(void);
void func_0014E0E0(void);
int f_8C0D4510(unsigned char side);
int f_8C0D4720(unsigned char side);
void func_001307E0(int a, int b);
void f_8C0EA068(void);
void sxCreditTakeOne(unsigned char side);

/* the screens to go to, and the ends of the ones being left */
void func_00193980(TASK *t);
void f_8C0668E4(TASK *t);
void func_001395B0(TASK *t);
void func_00163C10(TASK *t);
void func_00310DD0(TASK *t);
void func_0015DBF0(TASK *t);
void func_00170AE0(TASK *t);
void func_00170B20(TASK *t);
void func_00130130_2(TASK *t);
void func_0017BCA0(TASK *t);
void func_0017BE50(TASK *t);
void func_0017B4E0(TASK *t);
void func_0017B650(TASK *t);
void func_0017B6B0(TASK *t);
void func_0017B830(TASK *t);
void func_0017BAA0(TASK *t);
void func_0017BE50_4(TASK *t);
void func_0017BE50_5(TASK *t);
void func_003297D0_2(TASK *t);

void f_8C0DABC8(unsigned char side);
void f_8C0DACF4(unsigned char side);
short D_0092F350;
extern unsigned char D_009BDAF8;

/* back to nobody playing */
void func_00154700(void)
{
    int i;

    D_009BA1F8 = 0;
    sides_in_play = 0;
    D_009BDB00 = 0;
    scene = 0;
    D_009BDAA0 = 2;
    D_009BDA08 = 0;
    D_009BD9F8_2 = 0;
    D_009BDA10_2 = 0;
    D_009BD9F0 = 0;
    D_009BD9E8 = 0;
    D_009BD9E0 = 0;
    D_009BD9D8 = 0;
    D_0092F350 = 0;
    D_009BDAD0 = 0;
    D_009BDAC8 = 0;
    D_009BD9D0 = 0;
    for (i = 0; i < 4; i++) {
        D_009BB828[i] = 255;
        D_009BB820[i] = 255;
    }
    func_001307E0(0, 0);
    func_0019FDD0();
    func_001A0430();
    return;
}

/* the same, keeping the screen and the credits */
void func_00154800(void)
{
    int i;

    D_009BA1F8 = 0;
    sides_in_play = 0;
    D_009BDAF8 = 0;
    D_009BDB00 = 0;
    D_009BDAA0 = 2;
    D_009BDA08 = 0;
    D_009BD9F8_2 = 0;
    D_009BD9F0 = 0;
    D_009BD9E8 = 0;
    D_009BD9E0 = 0;
    D_009BD9D8 = 0;
    D_0092F350 = 0;
    D_009BD9D0 = 0;
    for (i = 0; i < 4; i++) {
        D_009BB828[i] = 255;
        D_009BB820[i] = 255;
    }
    func_0019FDD0();
    func_001A0430();
    return;
}

/* the same, after a screen of its own */
void func_001548D0(void)
{
    int i;

    D_009BA1F8 = 0;
    sides_in_play = 0;
    D_009BDB00 = 0;
    scene = 0;
    D_009BDAA0 = 2;
    D_009BDA08 = 0;
    D_009BD9F8_2 = 0;
    D_009BD9F0 = 0;
    D_009BD9E8 = 0;
    D_009BD9E0 = 0;
    D_009BD9D8 = 0;
    D_0092F350 = 0;
    for (i = 0; i < 4; i++) {
        D_009BB828[i] = 255;
        D_009BB820[i] = 255;
    }
    func_001307E0(0, 0);
    func_0019FDD0();
    func_001A0430();
    return;
}
