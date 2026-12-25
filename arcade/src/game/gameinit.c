/* gameinit.c - KOF XI's own start: the board's factory defaults, the operator menus' hooks,
 * the backup memory and the game's systems. Both functions are one file: SHC's register
 * allocator carries its state from one function to the next, and f_8C05B18C only matches
 * after f_8C05B098. @base 8C05B098 */
#include "kofxi.h"

extern long g_8C126CB4[];
extern unsigned char g_8C369E19;
extern unsigned char g_8C27D390;

void f_8C05B668(void);
long f_8C05BB70(void);
long f_8C05B820(void);
long f_8C05B4D8(long n);
long f_8C05B5A4(long n);
void f_8C05B748(void);
void f_8C05B7E8(void);
void f_8C05B6A8(void);
void f_8C05B6E6(void);
long f_8C091E4C(void);
void f_8C0D9F10(void);
void f_8C0D9C58(void);
void f_8C091EA0(void);
void f_8C092A60(void);
void f_8C081530(void);
void f_8C0B91D4(void);
void f_8C0BBDE4(void);
void f_8C0EA9E4(void);
void f_8C07A07C(void (*func)(void), long a, long b, long c, long d);
void f_8C079850(void);
void f_8C0B17B0(void);
void f_8C08D818(void);
void f_8C086AE8(void);
void f_8C07A1E4(void);
void f_8C0F1F76(void);
void f_8C0A007C(void);
void f_8C0CBFDE(void);

void f_8C05B098(void)
{
    SX_SM_GAME game;
    SX_SM_COIN coin;

    sxSysSetVideoMode(g_8C126CA8.mode);
    sxConfigMenuClearUser();
    game.a = 0;
    game.b = 0;
    game.c = 1;
    sxSmSetGame(game);
    coin.type = 0;
    coin.row = 1;
    coin.value = 0;
    coin.chute[0] = 0;
    coin.chute[1] = 0;
    sxSmSetCoin(coin);
    /* the languages each area offers */
    sxConfigSetLanguages(0, 3, 0, 1, 2);
    sxConfigSetLanguages(1, 3, 1, 2, 0);
    sxConfigSetLanguages(2, 3, 2, 0, 1);
    sxConfigSetLanguages(3, 3, 2, 0, 1);
}

long f_8C05B18C(void)
{
    long areas;
    long ok;
    long i;
    long unused[2];

    areas = sxConfigSetAreas(3, 0, 1, 3);
    sxClearMenuSetHighScore(f_8C05B668);
    sxConfigMenuSetGameSetting(f_8C05BB70);
    sxMenuClearKeys();
    sxMenuSetKeyNext(2);
    sxMenuSetKeyEnter(0x1F0);
    sxTestMenuSetIoTest(f_8C05B820);
    sxSramUtlInit(0x01234567, g_8C126CB4);
    for (i = 0; i <= 4; i++) {
        if ((ok = f_8C05B4D8(i)) != 0) {
            switch (i) {
            case 0:
                break;
            case 1:
                f_8C05B748();
                ok = f_8C05B5A4(1);
                break;
            case 2:
                f_8C05B7E8();
                ok = f_8C05B5A4(2);
                break;
            case 3:
                f_8C05B6A8();
                ok = f_8C05B5A4(3);
                break;
            case 4:
                f_8C05B6E6();
                ok = f_8C05B5A4(4);
                break;
            }
        }
    }
    if (f_8C091E4C() != 0) {
        return -1;
    }
    f_8C0D9F10();
    f_8C0D9C58();
    if (g_8C369E19 & 4) {
        sxCoinSettingSetNoContinue(0);
    } else {
        sxCoinSettingSetNoContinue(1);
    }
    f_8C091EA0();
    f_8C092A60();
    f_8C081530();
    f_8C0B91D4();
    f_8C0BBDE4();
    f_8C07A07C(f_8C0EA9E4, 0, 4, 0, 0);
    f_8C079850();
    f_8C0B17B0();
    njControl3D(32);
    njSetConstantAttr(-1, 0x800);
    f_8C08D818();
    f_8C086AE8();
    f_8C07A1E4();
    g_8C27D390 = 0;
    f_8C0F1F76();
    srand(syTmrGetCount());
    f_8C0A007C();
    f_8C0CBFDE();
    return 0;
}

/* the sizes of the blocks in the backup memory (backup.c), then the end */
long g_8C126CB4[7] = { 16, 12, 10, 160, 120, 0, 0 };
