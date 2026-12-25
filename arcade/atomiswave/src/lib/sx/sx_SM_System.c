/*
 * sx_SM_System - start, main loop and end of the operator's menu ("system menu").
 *
 * Matches KOF XI (0x8C0F88A8, 1116 bytes). Every sx... name here is ours: the library
 * was shipped without symbols.
 */
#include "sx_build.h"
typedef unsigned char  Uint8;
typedef signed char    Sint8;
typedef unsigned short Uint16;
typedef signed long    Sint32;
typedef unsigned long  Uint32;

/* Shinobi and Ninja. The two sb... routines are the board's own start and end of Shinobi
 * (0x8C05A8FC and 0x8C05A9C0 in KOF XI); gdFsIsTrayOpen (gdFsDmy, 0x8C020BD8) always returns 0 on the board. */
void sbInitSystemAw(void);
void sbExitSystemAw(void);
void njInitDevice(void);
void njInitSystem(Sint32 mode, Sint32 frame, Sint32 count);
Sint32 njCalcVertexBufferSize(void *info);
void njInitVertexBufferEx(void *info);
void njInitPrint(void *tex, Sint32 a, Sint32 b);
void njPrintSize(Sint32 size);
void njStartDraw(void);
void njRender(void);
void njWaitVBlank(void);
void *syMalloc(Uint32 size);
Sint32 gdFsIsTrayOpen(void);

/* the rest of the board library */
void sxSysInit(void);
void sxSysSetVideoMode(Sint32 mode);
void sxSysSetVolume(void);
void sxSysReset(void);
void sxInputInit(Uint8 *type, Sint32 arg);
void sxInputExec(void);
Sint32 sxCoinIsMeterBusy(void);
void sxCoinErrorReset(void);
void sxSoundTestInit(void);      /* sx_SoundTest: starts the sound library with its own bank */
void sxSoundTestExit(void);
Sint32 sxSystemMenuExec(void);

/* the SYSTEM SETTINGS page's values (sx_SystemSetting) */
typedef struct {
    Uint8 advertise;
    Uint8 area;
    Uint8 language;
    Uint8 audio;
    Uint8 volume;
} SX_SYSTEM_CONFIG;

/* the coin settings a game gives as its factory defaults */
typedef struct {
    Uint8 type;         /* 0: the two chutes set apart (the pair must be an allowed one), 1: together */
    Uint8 row;          /* 0 to 7 */
    Uint8 value;        /* 0 to 2 */
    Uint8 chute[2];     /* a line of the rate table: 0 to 9 or 45 to 49 */
} SX_SM_COIN;

typedef struct {
    Uint8 a;            /* 0 to 3 */
    Uint8 b;            /* 0 to 4 */
    Uint8 c;            /* 0 or 1 */
} SX_SM_GAME;

void sxConfigGet(SX_SYSTEM_CONFIG *out);

/* what njInitVertexBufferEx takes; only the layout is known */
typedef struct {
    void  *buffer;
    Sint32 size;
    Sint32 unk_08;
    Sint32 unk_0C;
    Sint32 unk_10;
    Sint32 unk_14;
    Sint32 unk_18;
    struct { Sint32 a, b, c, d, e, f; } pass[8];
} SX_SM_VERTEX;

extern Uint8 sxConfigLanguageTable[][7];    /* sx_SystemMenu: languages offered in each area */
extern Uint8 sxConfigLanguageIndex;
extern const Uint8 sxCreditPair[][12];   /* sx_Credit: which second-chute settings go with each first */

static const char *const sxSmVer = "\nsx_SM_System Ver " SXV_SM_SYSTEM "\n";

Sint32 sxSmActive = 0;

SX_SM_VERTEX sxSmVertex;
/* what the game gives as its factory settings; sx_SystemBackup uses them when a record is lost */
typedef struct {
    Uint8      gameSet;     /* game is given */
    Uint8      coinSet;     /* coin is given */
    SX_SM_GAME game;
    SX_SM_COIN coin;
} SX_SM_DEFAULT;
SX_SM_DEFAULT sxSmDefault;
#define sxSmGameSet sxSmDefault.gameSet
#define sxSmCoinSet sxSmDefault.coinSet
#define sxSmGame    sxSmDefault.game
#define sxSmCoin    sxSmDefault.coin

static void sxSmSetActive(void);

/* start everything the menu needs; mode is the Ninja video mode */
void sxSmInit(Uint8 *type, Sint32 mode)
{
    Sint32 i;
    SX_SYSTEM_CONFIG config;

    sbInitSystemAw();
    sxSysSetVideoMode(mode);
    njInitDevice();
    njInitSystem(mode, 0, 1);
    sxSmVertex.unk_0C = 0;
    sxSmVertex.unk_10 = 1;
    sxSmVertex.pass[0].a = 0;
    sxSmVertex.pass[0].b = -256;
    sxSmVertex.pass[0].c = 0;
    sxSmVertex.pass[0].d = 0x10000;
    sxSmVertex.pass[0].e = 0;
    sxSmVertex.pass[0].f = 0;
    sxSmVertex.unk_14 = 0x80;
    sxSmVertex.unk_18 = 0x80;
    sxSmVertex.unk_08 = 0xE0000;
    sxSmVertex.size = njCalcVertexBufferSize(&sxSmVertex);
    sxSmVertex.buffer = syMalloc(sxSmVertex.size);
    njInitVertexBufferEx(&sxSmVertex);
    njInitPrint(0, 0, 0);
    njPrintSize(16);
    if (gdFsIsTrayOpen() == 0) {
        sxSysInit();
        sxSoundTestInit();
        sxSysSetVolume();
        sxInputInit(type, mode);
        sxSmSetActive();
    }
    /* find where the current language is in its area's list */
    sxConfigLanguageIndex = 0;
    sxConfigGet(&config);
    for (i = 0; i < 7; i++) {
        if ((Sint8)config.language == (Sint8)sxConfigLanguageTable[config.area][i]) {
            break;
        }
        sxConfigLanguageIndex++;
    }
}

void sxSmExit(void)
{
    sxSoundTestExit();
    sbExitSystemAw();
    sxSysReset();
}

/* the whole operator's menu: returns when EXIT is chosen, after resetting the board */
void sxSmMain(Uint8 *type, Sint32 mode)
{
    sxSmInit(type, mode);
    while (1) {
        if ((Uint8)sxCoinIsMeterBusy() == 0) {
            sxCoinErrorReset();
        }
        sxInputExec();
        njStartDraw();
        if (!sxSystemMenuExec()) {
            break;
        }
        njRender();
        njWaitVBlank();
    }
    sxSmExit();
}

/* Both setters take the structure by value and return 0, or a negative number that tells
 * which member was out of range. */
Sint32 sxSmSetGame(SX_SM_GAME game)
{
    if (game.a != 0 && game.a != 1 && game.a != 2 && game.a != 3) {
        return -1;
    }
    sxSmGame.a = game.a;
    if (game.b != 0 && game.b != 1 && game.b != 2 && game.b != 3 && game.b != 4) {
        return -2;
    }
    sxSmGame.b = game.b;
    if (game.c != 0 && game.c != 1) {
        return -3;
    }
    sxSmGame.c = game.c;
    sxSmGameSet = 1;
    return 0;
}

Sint32 sxSmSetCoin(SX_SM_COIN coin)
{
    Uint8 i;
    Uint8 found;

    found = 0;
    if (coin.type != 0 && coin.type != 1) {
        return -1;
    }
    sxSmCoin.type = coin.type;
    if (coin.row > 7) {
        return -6;
    }
    sxSmCoin.row = coin.row;
    if (coin.value != 0 && coin.value != 1 && coin.value != 2) {
        return -2;
    }
    sxSmCoin.value = coin.value;
    if ((coin.chute[0] > 9 && coin.chute[0] < 45) || coin.chute[0] > 49) {
        return -3;
    }
    sxSmCoin.chute[0] = coin.chute[0];
    if ((coin.chute[1] > 9 && coin.chute[1] < 45) || coin.chute[1] > 49) {
        return -4;
    }
    sxSmCoin.chute[1] = coin.chute[1];
    if (coin.type == 0) {
        for (i = 0; i < 12; i++) {
            if (sxCreditPair[sxSmCoin.chute[0]][i] == sxSmCoin.chute[1]) {
                found = 1;
                break;
            }
        }
        if (sxSmCoin.chute[0] >= 45 && (sxSmCoin.chute[1] <= 9 || (sxSmCoin.chute[1] >= 45 && sxSmCoin.chute[1] <= 49))) {
            found = 1;
        }
        if (found == 0) {
            return -5;
        }
    }
    sxSmCoinSet = 1;
    return 0;
}

static void sxSmSetActive(void)
{
    sxSmActive = 1;
}

Sint32 sxSmIsActive(void)
{
    return sxSmActive;
}
