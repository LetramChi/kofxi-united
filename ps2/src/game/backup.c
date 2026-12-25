/* backup.c - KOF XI's four blocks in the board's backup memory (sx_SramUtl): 1 the game
 * settings, 2 five more settings, 3 and 4 the two score tables, with their defaults.
 * From kofxi-atomiswave's src/game/backup.c, the same game on another board. */
#include "game/kofxi.h"

/* the arcade keeps the four blocks in one struct; here they are four variables */
extern BACKUP_SETTINGS D_0092EF40;   /* block 1 */
extern unsigned short D_0092EF30[5]; /* block 2: the shot of each button */
extern SCORE16 D_0092EE90[10];       /* block 3 */
extern SCORE12 D_0092ECD0[10];       /* block 4 */

extern SCORE16 D_0035E4C0[10];      /* the defaults, in D */
extern SCORE12 D_0035E560[10];

void func_001507A0(void);

extern SCORE16 D_0092EDF0[10];
extern SCORE16 D_0092ED50[10];
extern SCORE12 D_0092EC50[10];
extern SCORE12 D_0035E5E0[10];

int func_001502A0(int n)
{
    int ret;
    int i;
    unsigned short *p;

    switch (n) {
    case 0:
        break;
    case 1:
        ret = sxSramUtlSave(1, &D_0092EF40, 12);
        break;
    case 2:
        p = D_0092EF30;
        for (i = 0; i < 5; i++, p++) {
            if (*p >= 5) {
                func_001507A0();
            }
        }
        ret = sxSramUtlSave(2, D_0092EF30, 10);
        break;
    case 3:
        ret = sxSramUtlSave(3, D_0092EE90, 160);
        break;
    case 4:
        ret = sxSramUtlSave(4, D_0092ECD0, 120);
        break;
    }
    return ret;
}

void func_001503E0(void);
void func_00150570(void);

/* the operator menu's "clear high scores" */
void func_001503A0(void)
{
    int ret;

    func_001503E0();
    func_00150570();
    ret = func_001502A0(3);
    ret = func_001502A0(4);
}

void func_001503E0(void)
{
    int i;

    for (i = 0; i < 10; i++) {
        D_0092EE90[i] = D_0035E4C0[i];
        D_0092EDF0[i] = D_0035E4C0[i];
        D_0092ED50[i] = D_0035E4C0[i];
    }
}

void func_00150570(void)
{
    int i;

    for (i = 0; i < 10; i++) {
        D_0092ECD0[i] = D_0035E560[i];
        D_0092EC50[i] = D_0035E5E0[i];
    }
}

void func_001507A0(void)
{
    D_0092EF30[0] = 0;
    D_0092EF30[1] = 1;
    D_0092EF30[2] = 2;
    D_0092EF30[3] = 3;
    D_0092EF30[4] = 4;
}

/* the data */
SCORE16 D_0035E4C0[10] = {
    { { 0, 1, 2 }, "SNK", 1000000 },
    { { 3, 4, 5 }, "SNK", 900000 },
    { { 6, 7, 8 }, "SNK", 800000 },
    { { 9, 10, 11 }, "SNK", 700000 },
    { { 12, 13, 14 }, "SNK", 600000 },
    { { 15, 16, 17 }, "SNK", 500000 },
    { { 18, 19, 20 }, "SNK", 400000 },
    { { 21, 22, 23 }, "SNK", 300000 },
    { { 24, 25, 26 }, "SNK", 200000 },
    { { 27, 28, 29 }, "SNK", 100000 }
};
SCORE12 D_0035E560[10] = {
    { { 30, 31, 32 }, "KOF", 10 },
    { { 27, 28, 29 }, "KOF", 9 },
    { { 24, 25, 26 }, "KOF", 8 },
    { { 21, 22, 23 }, "KOF", 7 },
    { { 18, 19, 20 }, "KOF", 6 },
    { { 0, 1, 2 }, "KOF", 5 },
    { { 3, 4, 5 }, "KOF", 4 },
    { { 6, 7, 8 }, "KOF", 3 },
    { { 9, 10, 11 }, "KOF", 2 },
    { { 12, 13, 14 }, "KOF", 1 }
};
