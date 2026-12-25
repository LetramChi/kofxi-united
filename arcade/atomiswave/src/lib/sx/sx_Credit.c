/* sx_Credit Ver 0.90 (Atomiswave board library): coins into credits.
 * Work in progress. Every name here is ours. */
#include "sx_build.h"
typedef unsigned char  Uint8;
typedef signed char    Sint8;
typedef unsigned short Uint16;
typedef unsigned long  Uint32;
typedef signed long    Sint32;

/* the operator's coin settings */
typedef struct {
    Uint8 type;
    Uint8 mode;
    Uint8 unk_02;
    Uint8 chute[4];
    Uint8 rate[4];
    Uint8 bonus[4];
    Uint8 chuteType;
    /* a 17th byte (unk_10, the chute types the game allows) follows: here it is the first
     * byte of the credit save area, as the work areas are laid out (see sxCreditGetSetting) */
} SX_SYSTEM_SETTING;

typedef struct {
    Uint8  setting;
    Uint16 fraction;
    Uint16 coins;
    Uint8  unk_06;
} SX_CREDIT_CHUTE;

/* the module's work area */
typedef struct {
    Uint8  type;
    Uint8  flag[4];
    Uint8  unk_05;
    Uint8  mode;
    Uint8  rate;
    Uint8  bonus;
    Uint16 total;
    Uint16 credit;
    Uint8  unk_0E;
    Uint8  unk_0F;
    SX_CREDIT_CHUTE chute[4];
} SX_CREDIT;

/* what a game asks for each chute: credits, coins for a credit, coins towards the next */
typedef struct {
    Uint8 credit;
    Uint8 rate;
    Uint8 fraction;
} SX_CREDIT_INFO;

/* bookkeeping counters */
typedef struct {
    Uint32 item[4];
    Uint32 coinTotal;
    Uint32 coinCredit;
    Uint32 serviceCredit;
    Uint32 totalCredit;
    Uint32 coinGame;
    Uint32 serviceGame;
    Uint32 gameCount[4];
    Uint32 gameCredit[4];
} SX_BOOKKEEP;



/* what is kept in the backup RAM */
typedef struct {
    Uint8  unk_00;
    Uint8  unk_01;
    Uint8  modeOverride;
    Uint8  fraction[4];
    Uint8  credit;
    Uint32 coins[4];
    Uint32 total;
} SX_CREDIT_SAVE;


Sint32 sxBackupRestoreBook(Sint32 size);
void sxBackupRestoreSetting(Sint32 size);
Sint32 sxBackupRestoreCredit(Sint32 size);
void sxBookCountCoin(Sint32 what);
void sxBookClearAll(void);

typedef struct {
    Uint32 frame;
    Uint32 over;
} SX_SYSTEM_TIME;

extern SX_SYSTEM_TIME sxSysTime;

typedef struct {
    Uint32 frame;
    Uint32 over;
    Uint32 count;
} SX_SYSTEM_TIMES;

void sxSysGetTimes(SX_SYSTEM_TIMES *out);

typedef struct {
    Uint32 coin[4];
    Uint32 coinCredit;
    Uint32 serviceCredit;
    Uint32 coinGame;
    Uint32 serviceGame;
    Uint32 serviceGame2;
    Uint32 gameCount[4];
    Uint32 gameCredit[4];
    Uint32 setting;
    Uint32 frame;
    Uint32 count;
} SX_BOOK_REPORT1;

typedef struct {
    Uint32 coin[4];
    Uint32 coinCredit;
    Uint32 serviceCredit;
    Uint32 coinGame;
    Uint32 serviceGame;
    Uint32 serviceGame2;
    Uint32 gameCount[4];
    Uint32 gameCredit[4];
    Uint32 mode;
    Uint32 setting;
    Uint32 frame;
    Uint32 count;
} SX_BOOK_REPORT2;
extern Uint32 sxSysCount;

static void sxCreditUpdate(Uint8 chute, Uint8 kind);
static void sxCreditService(Uint8 chute);
Sint32 sxCreditTakeOne(Uint8 chute);
static Uint8 sxCreditGetChute(Uint8 chute);
static void sxBookCoinGame(void);
Sint32 sxCreditApply(Uint8 chute, Uint8 setting);
static void sxCreditClearEvent(void);
static void sxBookServiceGame(void);
void sxCreditNotify(Uint8 chute, Uint8 kind);
void sxBookCountGame(Uint32 chute);  /* sx_BackupBook: books a game played */

/* from sx_Input */
typedef struct {
    Uint8  meter;
    Uint32 on;
    Uint32 off;
    Uint32 press;
    Uint32 release;
} SX_INPUT_SYSTEM;

SX_INPUT_SYSTEM *sxInputGetSystem(void);
static void sxBookGame(Sint32 count, Uint8 game);


/* which second-chute settings may go with each first-chute setting (sx_CoinSetting), for
 * the common (Pair) and the per-chute (PairWide) tables; the first byte is the count */
const Uint8 sxCreditPair[10][12] = {
    { 0, 2, 5, 9, 45, 46, 47, 48, 49, 50, 51, 52 },
    { 1, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0 },
    { 0, 2, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0 },
    { 3, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0 },
    { 4, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0 },
    { 0, 5, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0 },
    { 6, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0 },
    { 1, 7, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0 },
    { 8, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0 },
    { 0, 2, 9, 45, 46, 47, 48, 49, 50, 51, 52, 0 },
};
const Uint8 sxCreditPairWide[46][17] = {
    { 0, 2, 5, 9, 14, 20, 27, 35, 44, 45, 46, 47, 48, 49, 50, 51, 52 },
    { 1, 7, 17, 31, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0, 0, 0 },
    { 0, 2, 9, 35, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0, 0, 0 },
    { 3, 16, 38, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0, 0, 0, 0 },
    { 4, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 5, 20, 44, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0, 0, 0 },
    { 6, 29, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0, 0, 0, 0, 0 },
    { 1, 7, 31, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0, 0, 0, 0 },
    { 8, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 2, 9, 35, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0, 0, 0 },
    { 10, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 11, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 12, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 13, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 14, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0, 0, 0, 0, 0 },
    { 15, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 3, 16, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0, 0, 0, 0, 0 },
    { 1, 17, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0, 0, 0, 0, 0 },
    { 18, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 19, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 5, 20, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0, 0, 0, 0 },
    { 21, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 22, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 23, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 24, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 25, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 26, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 27, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0, 0, 0, 0, 0 },
    { 28, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 29, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 30, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 1, 7, 31, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0, 0, 0, 0 },
    { 32, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 33, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 34, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 2, 9, 35, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0, 0, 0 },
    { 36, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 37, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 3, 38, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0, 0, 0, 0, 0 },
    { 39, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 40, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 41, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 42, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 43, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 5, 44, 45, 46, 47, 48, 49, 50, 51, 52, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};
/* the coin settings: coins, credits, coins to continue */
const Uint8 sxCreditRate[53][3] = {
    { 1, 1, 1 },
    { 2, 1, 1 },
    { 2, 1, 2 },
    { 3, 1, 1 },
    { 3, 1, 2 },
    { 3, 1, 3 },
    { 4, 1, 1 },
    { 4, 1, 2 },
    { 4, 1, 3 },
    { 4, 1, 4 },
    { 5, 1, 1 },
    { 5, 1, 2 },
    { 5, 1, 3 },
    { 5, 1, 4 },
    { 5, 1, 5 },
    { 6, 1, 1 },
    { 6, 1, 2 },
    { 6, 1, 3 },
    { 6, 1, 4 },
    { 6, 1, 5 },
    { 6, 1, 6 },
    { 7, 1, 1 },
    { 7, 1, 2 },
    { 7, 1, 3 },
    { 7, 1, 4 },
    { 7, 1, 5 },
    { 7, 1, 6 },
    { 7, 1, 7 },
    { 8, 1, 1 },
    { 8, 1, 2 },
    { 8, 1, 3 },
    { 8, 1, 4 },
    { 8, 1, 5 },
    { 8, 1, 6 },
    { 8, 1, 7 },
    { 8, 1, 8 },
    { 9, 1, 1 },
    { 9, 1, 2 },
    { 9, 1, 3 },
    { 9, 1, 4 },
    { 9, 1, 5 },
    { 9, 1, 6 },
    { 9, 1, 7 },
    { 9, 1, 8 },
    { 9, 1, 9 },
    { 1, 2, 1 },
    { 1, 3, 1 },
    { 1, 4, 1 },
    { 1, 5, 1 },
    { 1, 6, 1 },
    { 1, 7, 1 },
    { 1, 8, 1 },
    { 1, 9, 1 },
};
const Uint8 sxCreditStep[18] = { 0, 2, 5, 9, 14, 20, 27, 35, 44, 45, 46, 47, 48, 49, 50, 51, 52, 0 };

static const char *const sxCreditVer = "\nsx_Credit Ver " SXV_CREDIT "\n";

Uint8 sxCreditBusy = 0;

SX_CREDIT sxCredit;
SX_BOOKKEEP sxBook;
SX_SYSTEM_SETTING sxSetting;           /* 16 bytes; its 17th is sxCreditSaveUnk00 */
/* what is kept in the backup RAM; separate variables so that sx_CoinSetting can name the
 * mode override */
Uint8  sxCreditSaveUnk00;           /* also the 17th byte of sxSetting */
Uint8  sxCreditSaveUnk01;
Uint8  sxCreditModeOverride;        /* sx_CoinSetting */
Uint8  sxCreditSaveFraction[4];
Uint8  sxCreditSaveCredit;
Uint32 sxCreditSaveCoins[4];
Uint32 sxCreditSaveTotal;
static Uint32 sxCreditUnused[2];
Sint32 sxCreditBackupA;
Sint32 sxCreditBackupB;

void sxCreditInit(void)
{
    Uint8 i;
    Uint8 sel = 0;
    SX_SYSTEM_SETTING *set;

    sxCreditBackupA = sxBackupRestoreBook(0x2C0);
    sxBackupRestoreSetting(0x120);
    set = &sxSetting;
    switch (sxCreditModeOverride) {
    case 1:
        set->mode = 1;
        break;
    case 2:
        set->mode = 0;
        break;
    default:
        break;
    }
    sxCredit.type = set->type;
    sxCredit.mode = set->mode;
    sxCredit.unk_05 = set->unk_02;
    for (i = 0; i < 4; i++) {
        sxCredit.flag[i] = 0;
    }
    sxCredit.total = 0;
    sxCredit.credit = 0;
    sxCredit.unk_0E = 0;
    if (set->mode == 0) {
        if (set->rate[0] < set->rate[1]) {
            sel = 1;
        }
        sxCredit.rate = set->rate[sel];
        sxCredit.bonus = set->bonus[sel];
    } else {
        sxCredit.rate = set->rate[0];
        sxCredit.bonus = set->bonus[0];
    }
    for (i = 0; i < 4; i++) {
        if (set->mode == 1) {
            sxCredit.chute[i].setting = set->chute[0];
        } else {
            sxCredit.chute[i].setting = set->chute[i];
        }
        sxCredit.chute[i].fraction = 0;
        sxCredit.chute[i].coins = 0;
        sxCredit.chute[i].unk_06 = 0;
    }
    sxCreditBackupB = sxBackupRestoreCredit(0x1C0);
    for (i = 0; i < 4; i++) {
        sxCreditSaveCoins[i] = sxCredit.chute[i].coins;
        sxCreditSaveFraction[i] = sxCredit.chute[i].fraction;
    }
    sxCreditSaveCredit = sxCredit.credit;
    sxCreditSaveTotal = sxCredit.total;
    sxCreditUpdate(0, 0);
    sxCreditUpdate(1, 0);
    sxCreditUpdate(2, 0);
    sxCreditUpdate(3, 0);
}

void sxCreditGetInfo(Uint8 chute, SX_CREDIT_INFO *info)
{
    Uint8 setting;
    Uint8 rate;
    Sint32 unused;
    SX_CREDIT_CHUTE *ch;

    ch = &sxCredit.chute[chute];
    setting = ch->setting;
    switch (sxCredit.flag[chute]) {
    case 0:
        info->rate = sxCredit.rate;
        rate = sxCreditRate[setting][0];
        break;
    case 1:
        info->rate = sxCredit.bonus;
        rate = sxCreditRate[setting][2];
        break;
    }
    if (sxCredit.mode == 1) {
        info->credit = ch->fraction;
        info->fraction = ch->coins % rate;
    } else {
        info->credit = sxCredit.credit;
        if (sxCredit.flag[chute] == 1 && sxCredit.credit == 99) {
            info->fraction = 0;
        } else {
            info->fraction = sxCredit.total % info->rate;
        }
    }
}

Uint8 sxCreditGetMode(void)
{
    return sxCredit.mode;
}

void sxCreditNotify(Uint8 chute, Uint8 kind)
{
    if (kind == 0) {
        sxCreditUpdate(chute, sxCredit.flag[chute]);
    } else if (kind == 1) {
        sxCreditService(chute);
    }
}

void sxCreditGetSetting(SX_SYSTEM_SETTING *out)
{
    Uint8 i;
    SX_SYSTEM_SETTING *set;

    set = &sxSetting;
    out->type = set->type;
    out->mode = set->mode;
    out->chuteType = set->chuteType;
    ((Uint8 *)out)[16] = ((Uint8 *)set)[16];     /* unk_10 */
    for (i = 0; i < 4; i++) {
        out->chute[i] = set->chute[i];
        out->rate[i] = set->rate[i];
        out->bonus[i] = set->bonus[i];
    }
}

void sxCreditGet(SX_CREDIT *out)
{
    Uint8 i;

    out->type = sxCredit.type;
    out->mode = sxCredit.mode;
    for (i = 0; i < 4; i++) {
        out->flag[i] = sxCredit.flag[i];
    }
    out->unk_05 = sxCredit.unk_05;
    out->rate = sxCredit.rate;
    out->bonus = sxCredit.bonus;
    out->total = sxCredit.total;
    out->credit = sxCredit.credit;
    out->unk_0E = sxCredit.unk_0E;
    for (i = 0; i < 4; i++) {
        out->chute[i].setting = sxCredit.chute[i].setting;
        out->chute[i].fraction = sxCredit.chute[i].fraction;
        out->chute[i].coins = sxCredit.chute[i].coins;
        out->chute[i].unk_06 = sxCredit.chute[i].unk_06;
    }
}

static void sxBookTotal(void)
{
    sxBook.totalCredit = sxBook.coinCredit + sxBook.serviceCredit;
    if (sxBook.totalCredit >= 2000000000) {
        sxBook.totalCredit = 2000000000;
    }
}

SX_BOOKKEEP *sxBookGetPtr(void)
{
    return &sxBook;
}

SX_CREDIT *sxCreditGetPtr(void)
{
    return &sxCredit;
}

SX_CREDIT_CHUTE *sxCreditGetChutes(void)
{
    return sxCredit.chute;
}

/* Turn the coins of one chute into credits. kind 0 uses the chute's coin rate, kind 1 its
 * bonus rate. With separate credits per chute (mode 1) the credits stay with the chute;
 * otherwise the coins go into a common total. */
static void sxCreditUpdate(Uint8 chute, Uint8 kind)
{
    Uint8 setting;
    Uint8 coins;
    Uint8 credits;
    Uint8 unit;
    Uint8 scale;
    Uint8 rate;
    SX_CREDIT_CHUTE *ch;

    ch = &sxCredit.chute[chute];
    setting = ch->setting;
    switch (kind) {
    case 0:
        coins = sxCreditRate[setting][0];
        credits = sxCreditRate[setting][1];
        rate = sxCredit.rate;
        break;
    case 1:
        coins = sxCreditRate[setting][2];
        credits = sxCreditRate[setting][1];
        rate = sxCredit.bonus;
        break;
    default:
        return;
    }
    if (sxCredit.mode == 1) {
        if (ch->coins / coins) {
            ch->fraction = ch->coins / coins;
            if (ch->fraction > 99) {
                ch->fraction = 99;
            }
            if (sxCreditSaveFraction[chute] < ch->fraction && sxBook.item[chute] > sxCreditSaveCoins[chute]) {
                sxCredit.unk_0F = 2;
                sxBook.coinCredit += ch->fraction - sxCreditSaveFraction[chute];
                if (sxBook.coinCredit >= 2000000000) {
                    sxBook.coinCredit = 2000000000;
                }
            }
            sxCreditSaveFraction[chute] = ch->fraction;
            sxCreditSaveCoins[chute] = sxBook.item[chute];
            ch->unk_06 = 1;
        } else {
            sxCreditSaveFraction[chute] = 0;
            sxCreditSaveCoins[chute] = sxBook.item[chute];
            ch->fraction = 0;
            ch->unk_06 = 0;
        }
    } else {
        scale = rate;
        if (kind == 1 && sxCreditRate[sxCredit.chute[chute].setting][1] > 1) {
            if (sxCreditRate[sxCredit.chute[0].setting][0] > sxCreditRate[sxCredit.chute[1].setting][0]) {
                scale = scale * sxCreditRate[sxCredit.chute[0].setting][0];
            } else {
                scale = scale * sxCreditRate[sxCredit.chute[1].setting][0];
            }
            scale = scale / sxCredit.bonus;
        }
        unit = scale / coins;
        sxCredit.total += ch->coins * unit;
        if (sxCredit.total > sxCredit.rate * 99) {
            sxCredit.total = sxCredit.rate * 99;
        }
        if (sxCredit.total / rate) {
            sxCredit.credit = sxCredit.total / rate;
            if (sxCredit.credit > 99) {
                sxCredit.credit = 99;
            }
            if (sxCreditSaveCredit < sxCredit.credit && sxBook.coinTotal > sxCreditSaveTotal) {
                sxCredit.unk_0F = 2;
                sxBook.coinCredit += sxCredit.credit - sxCreditSaveCredit;
                if (sxBook.coinCredit >= 2000000000) {
                    sxBook.coinCredit = 2000000000;
                }
            }
            sxCreditSaveCredit = sxCredit.credit;
            sxCreditSaveTotal = sxBook.coinTotal;
            sxCredit.unk_0E = 1;
        } else {
            sxCreditSaveCredit = 0;
            sxCreditSaveTotal = sxBook.coinTotal;
            sxCredit.credit = 0;
            sxCredit.unk_0E = 0;
        }
        ch->coins = 0;
    }
    sxBookTotal();
}

/* A service credit: one press of a service switch is worth one credit */
static void sxCreditService(Uint8 chute)
{
    Uint8 unused1;
    Uint8 unused2;
    Uint8 setting;
    SX_CREDIT_CHUTE *ch;

    ch = &sxCredit.chute[chute];
    setting = ch->setting;
    if (sxCredit.type == 1) {
        return;
    }
    if (sxCredit.mode == 1) {
        switch (sxCredit.flag[chute]) {
        case 0:
            if (ch->fraction == 99) {
                return;
            }
            if (ch->fraction != 99) {
                ch->coins += sxCreditRate[setting][0];
                if (ch->coins > sxCredit.rate * 99) {
                    ch->coins = sxCredit.rate * 99;
                }
                sxCredit.unk_0F = 2;
            }
            ch->fraction = ch->coins / sxCreditRate[setting][0];
            break;
        case 1:
            if (ch->fraction == 99) {
                return;
            }
            if (ch->fraction != 99) {
                ch->coins += sxCreditRate[setting][2];
                if (ch->coins > sxCredit.rate * 99) {
                    ch->coins = sxCredit.rate * 99;
                }
                sxCredit.unk_0F = 2;
            }
            ch->fraction = ch->coins / sxCreditRate[setting][2];
            break;
        }
        ch->unk_06 = 1;
    } else {
        switch (sxCredit.flag[0]) {
        case 0:
            if (sxCredit.credit == 99) {
                return;
            }
            sxCredit.total += sxCredit.rate;
            if (sxCredit.total > sxCredit.rate * 99) {
                sxCredit.total = sxCredit.rate * 99;
            }
            sxCredit.credit = sxCredit.total / sxCredit.rate;
            sxCredit.unk_0F = 2;
            break;
        case 1:
            if (sxCredit.credit == 99) {
                return;
            }
            sxCredit.total += sxCredit.bonus;
            if (sxCredit.total > sxCredit.rate * 99) {
                sxCredit.total = sxCredit.rate * 99;
            }
            sxCredit.credit = sxCredit.total / sxCredit.bonus;
            sxCredit.unk_0F = 2;
            break;
        }
        if (sxCredit.credit != 99) {
            sxCredit.unk_0E = 1;
        }
    }
    sxBook.serviceCredit++;
    sxBookCountCoin(5);
    if (sxCredit.mode == 1) {
        sxCreditSaveFraction[chute]++;
    } else {
        sxCreditSaveCredit++;
    }
    if (sxBook.serviceCredit >= 2000000000) {
        sxBook.serviceCredit = 2000000000;
    }
    sxBookTotal();
}

/* A coin has dropped in a chute */
void sxCreditCoinIn(Uint8 chute)
{
    Uint8 setting;
    Uint8 count = 1;
    Uint8 unused;
    SX_CREDIT_CHUTE *ch;

    ch = &sxCredit.chute[chute];
    setting = ch->setting;
    if (sxCredit.type == 1) {
        return;
    }
    if (ch->coins != sxCredit.rate * 99) {
        sxCredit.chute[chute].coins += count * sxCreditRate[setting][1];
        if (sxCredit.chute[chute].coins > sxCredit.rate * 99) {
            sxCredit.chute[chute].coins = sxCredit.rate * 99;
            return;
        }
        if (sxCredit.total >= sxCredit.rate * 99) {
            return;
        }
        sxCredit.unk_0F = 1;
    }
}

/* Spend credits: 1 if there were enough, 0 if not */
Sint32 sxCreditUse(Uint8 chute, Sint32 count, Uint8 game)
{
    Uint8 i;

    sxCreditBusy = 1;
    if (sxCredit.mode == 1) {
        if (sxCredit.chute[chute].fraction < count) {
            sxCreditBusy = 0;
            return 0;
        }
        for (i = 0; i < count; i++) {
            sxCreditTakeOne(chute);
        }
    } else {
        if (sxCredit.total < count) {
            sxCreditBusy = 0;
            return 0;
        }
        for (i = 0; i < count; i++) {
            sxCreditTakeOne(chute);
        }
    }
    sxBookGame(count, game);
    sxCreditBusy = 0;
    return 1;
}

/* Take one credit for a game. 1 if it was there. */
Sint32 sxCreditTakeOne(Uint8 chute)
{
    SX_CREDIT_CHUTE *ch;
    SX_INPUT_SYSTEM *sys;
    Uint8 coins;
    Uint8 credits;
    Uint8 setting;
    Uint8 rate;

    sys = sxInputGetSystem();
    if ((sys->on & 0x2000) && sxCreditSaveUnk01 == 2) {
        return 0;
    }
    chute = sxCreditGetChute(chute);
    ch = &sxCredit.chute[chute];
    setting = ch->setting;
    switch (sxCredit.flag[chute]) {
    case 0:
        coins = sxCreditRate[setting][0];
        credits = sxCreditRate[setting][1];
        rate = sxCredit.rate;
        break;
    case 1:
        coins = sxCreditRate[setting][2];
        credits = sxCreditRate[setting][1];
        rate = sxCredit.bonus;
    }
    if (sxCredit.type == 1) {
        return 1;
    }
    if (sxCredit.mode == 1 && sxCredit.chute[chute].unk_06 == 1) {
        switch (sxCredit.flag[chute]) {
        case 0:
            ch->coins -= coins;
            break;
        case 1:
            ch->coins -= coins;
            break;
        }
        sxCreditNotify(chute, 0);
        if (!sxCredit.chute[chute].fraction) {
            sxCredit.chute[chute].unk_06 = 0;
        }
        if (!sxCredit.flag[chute]) {
            sxBookCoinGame();
        } else {
            sxBookServiceGame();
        }
        sxBookCountGame(chute);
        return 1;
    } else if (sxCredit.mode == 0 && sxCredit.unk_0E == 1) {
        switch (sxCredit.flag[chute]) {
        case 0:
            sxCredit.total -= rate;
            break;
        case 1:
            sxCredit.total -= rate;
            break;
        }
        sxCreditNotify(chute, 0);
        if (sxCredit.credit == 0) {
            sxCredit.unk_0E = 0;
        }
        if (!sxCredit.flag[chute]) {
            sxBookCoinGame();
        } else {
            sxBookServiceGame();
        }
        sxBookCountGame(chute);
        return 1;
    }
    return 0;
}

/* Is there a credit to start a game with? */
Sint32 sxCreditIsReady(Uint8 chute)
{
    Uint8 unused[3];
    SX_INPUT_SYSTEM *sys;

    sys = sxInputGetSystem();
    if ((sys->on & 0x2000) && sxCreditSaveUnk01 == 2) {
        return 0;
    }
    if (sxCredit.type == 1) {
        return 1;
    }
    if (sxCredit.mode == 1) {
        chute = sxCreditGetChute(chute);
        if (sxCredit.chute[chute].unk_06 == 1) {
        }
        return sxCredit.chute[chute].unk_06;
    } else {
        if (sxCredit.unk_0E == 1) {
        }
        return sxCredit.unk_0E;
    }
}

/* Are there this many credits? */
Sint32 sxCreditHas(Uint8 chute, Sint32 count)
{
    if (sxCredit.type == 1) {
        return 1;
    }
    if (sxCredit.mode == 1) {
        if (sxCredit.chute[chute].fraction >= count) {
            return 1;
        }
        return 0;
    } else {
        if (sxCredit.credit >= count) {
            return 1;
        }
        return 0;
    }
}

void sxCreditSetType(Uint8 type)
{
    sxCredit.type = type;
    sxSetting.type = type;
}

void sxCreditSetMode(Uint8 mode)
{
    sxCredit.mode = mode;
    sxSetting.mode = mode;
}

/* which rate a chute uses: 0 the coin rate, 1 the bonus rate. chute 4 means all of them */
void sxCreditSetFlag(Uint8 flag, Uint8 chute)
{
    Uint8 i;

    switch (chute = sxCreditGetChute(chute)) {
    case 0:
        sxCredit.flag[chute] = flag;
        sxCreditNotify(chute, 0);
        break;
    case 1:
        sxCredit.flag[chute] = flag;
        sxCreditNotify(chute, 0);
        break;
    case 4:
        for (i = 0; i < 4; i++) {
            sxCredit.flag[i] = flag;
        }
        sxCreditNotify(0, 0);
        break;
    case 2:
        sxCredit.flag[chute] = flag;
        sxCreditNotify(chute, 0);
        break;
    case 3:
        sxCredit.flag[chute] = flag;
        sxCreditNotify(chute, 0);
        break;
    default:
        break;
    }
}

void sxCreditSetUnk5(Uint8 value)
{
    sxCredit.unk_05 = value;
    sxSetting.unk_02 = value;
    if (!sxCredit.mode) {
        sxCreditApply(0, 0);
        sxCreditApply(1, 0);
    } else {
        sxCreditApply(0, 0);
    }
}

/* Choose a coin setting (a line of the rate table) for a chute. With one setting for the
 * whole cabinet (mode 1) only chute 0 may be given, and all four chutes take it. */
Sint32 sxCreditApply(Uint8 chute, Uint8 setting)
{
    Uint8 i;
    Uint8 mode;
    SX_SYSTEM_SETTING *set;

    set = &sxSetting;
    mode = sxCredit.mode;
    if (mode == 0) {
        set->chute[chute] = setting;
        sxCredit.chute[chute].setting = setting;
        if (chute == 0) {
            sxCredit.chute[2].setting = setting;
        } else {
            sxCredit.chute[3].setting = setting;
        }
        set->rate[chute] = sxCreditRate[setting][0];
        set->bonus[chute] = sxCreditRate[setting][2];
        if (set->rate[0] < set->rate[1]) {
            sxCredit.rate = set->rate[1];
        } else {
            sxCredit.rate = set->rate[0];
        }
        if (set->bonus[0] < set->bonus[1]) {
            sxCredit.bonus = set->bonus[1];
        } else {
            sxCredit.bonus = set->bonus[0];
        }
    } else if (mode == 1 && chute == 0) {
        set->rate[chute] = sxCreditRate[setting][0];
        for (i = 0; i < 4; i++) {
            set->chute[i] = setting;
            sxCredit.chute[i].setting = setting;
        }
        sxCredit.rate = sxCreditRate[setting][0];
        sxCredit.bonus = sxCreditRate[setting][2];
        for (i = 0; i < 4; i++) {
            set->rate[i] = sxCreditRate[setting][0];
            set->bonus[i] = sxCreditRate[setting][2];
        }
    } else {
        return 0;
    }
    return 1;
}

/* 1 once after the credits have changed */
Sint32 sxCreditGetEvent(void)
{
    Uint8 event;

    event = sxCredit.unk_0F;
    sxCreditClearEvent();
    return event ? 1 : 0;
}

static void sxCreditClearEvent(void)
{
    sxCredit.unk_0F = 0;
}

void sxCreditClear(void)
{
    Uint8 i;

    for (i = 0; i < 4; i++) {
        sxCredit.chute[i].coins = 0;
        sxCredit.chute[i].fraction = 0;
    }
    sxCredit.total = 0;
    sxCredit.credit = 0;
}


void sxBookClear(void)
{
    Uint8 i;

    sxBook.coinTotal = 0;
    sxBook.coinCredit = 0;
    sxBook.serviceCredit = 0;
    sxBook.totalCredit = 0;
    for (i = 0; i < 4; i++) {
        sxBook.item[i] = 0;
    }
    sxBook.coinGame = 0;
    sxBook.serviceGame = 0;
    for (i = 0; i < 4; i++) {
        sxBook.gameCount[i] = 0;
        sxBook.gameCredit[i] = 0;
    }
    sxSysTime.frame = 0;
    sxSysTime.over = 0;
    sxSysCount = 0;
    sxBookClearAll();
}

/* a coin has dropped: count it (every counter stops at 2,000,000,000) */
void sxBookkeepCoinIn(Uint8 chute)
{
    sxBook.item[chute]++;
    if (sxBook.item[chute] >= 2000000000) {
        sxBook.item[chute] = 2000000000;
    }
    sxBook.coinTotal++;
    if (sxBook.coinTotal >= 2000000000) {
        sxBook.coinTotal = 2000000000;
    }
    sxBookCountCoin(chute);
}

void sxBookkeepGet(SX_BOOKKEEP *out)
{
    Uint8 i;

    for (i = 0; i < 4; i++) {
        out->item[i] = sxBook.item[i];
    }
    out->coinTotal = sxBook.coinTotal;
    out->coinCredit = sxBook.coinCredit;
    out->serviceCredit = sxBook.serviceCredit;
    out->totalCredit = sxBook.totalCredit;
    for (i = 0; i < 4; i++) {
        out->gameCount[i] = sxBook.gameCount[i];
        out->gameCredit[i] = sxBook.gameCredit[i];
    }
}

static void sxBookCoinGame(void)
{
    if (sxCreditBusy == 1) {
        return;
    }
    sxBook.coinGame++;
    if (sxBook.coinGame >= 2000000000) {
        sxBook.coinGame = 2000000000;
    }
}

static void sxBookServiceGame(void)
{
    if (sxCreditBusy == 1) {
        return;
    }
    sxBook.serviceGame++;
    if (sxBook.serviceGame >= 2000000000) {
        sxBook.serviceGame = 2000000000;
    }
}

/* credits spent on a game of a given kind (0 to 3) */
static void sxBookGame(Sint32 count, Uint8 game)
{
    if (game > 3) {
        return;
    }
    sxBook.gameCredit[game] += count;
    if (sxBook.gameCredit[game] >= 2000000000) {
        sxBook.gameCredit[game] = 2000000000;
    }
    sxBook.gameCount[game]++;
    if (sxBook.gameCount[game] >= 2000000000) {
        sxBook.gameCount[game] = 2000000000;
    }
}

SX_SYSTEM_SETTING *sxSystemSettingGet(void)
{
    return &sxSetting;
}

void sxCreditSetTestMode(Uint8 mode)
{
    if (mode != 0 && mode != 1 && mode != 2) {
        return;
    }
    sxCreditSaveUnk01 = mode;
}

/* The same figures laid out for the long-term record. The older layout packs the
 * mode and the settings of two chutes in one word. */
void sxBookGetReport1(SX_BOOK_REPORT1 *out)
{
    Uint8 i;
    Uint32 value;
    SX_SYSTEM_TIMES times;

    value = 0;
    for (i = 0; i < 4; i++) {
        out->coin[i] = sxBook.item[i];
    }
    out->coinCredit = sxBook.coinCredit;
    out->serviceCredit = sxBook.serviceCredit;
    out->coinGame = sxBook.coinGame;
    out->serviceGame = sxBook.serviceGame;
    out->serviceGame2 = sxBook.serviceGame;
    for (i = 0; i < 4; i++) {
        out->gameCount[i] = sxBook.gameCount[i];
        out->gameCredit[i] = sxBook.gameCredit[i];
    }
    value = sxSetting.mode;
    value += sxSetting.chute[0] << 8;
    value += sxSetting.chute[1] << 16;
    out->setting = value;
    sxSysGetTimes(&times);
    out->frame = times.frame;
    out->count = times.count;
}

void sxBookGetReport2(SX_BOOK_REPORT2 *out)
{
    Uint8 i;
    Uint32 value;
    SX_SYSTEM_TIMES times;

    value = 0;
    for (i = 0; i < 4; i++) {
        out->coin[i] = sxBook.item[i];
    }
    out->coinCredit = sxBook.coinCredit;
    out->serviceCredit = sxBook.serviceCredit;
    out->coinGame = sxBook.coinGame;
    out->serviceGame = sxBook.serviceGame;
    out->serviceGame2 = sxBook.serviceGame;
    for (i = 0; i < 4; i++) {
        out->gameCount[i] = sxBook.gameCount[i];
        out->gameCredit[i] = sxBook.gameCredit[i];
    }
    value = sxSetting.chute[0];
    value += sxSetting.chute[1] << 8;
    value += sxSetting.chute[2] << 16;
    value += sxSetting.chute[3] << 24;
    out->mode = sxSetting.mode;
    out->setting = value;
    sxSysGetTimes(&times);
    out->frame = times.frame;
    out->count = times.count;
}

/* which chute's settings a coin slot really uses */
static Uint8 sxCreditGetChute(Uint8 chute)
{
    if (sxCredit.mode == 1) {
        if (sxSetting.chuteType == 2) {
            switch (chute) {
            case 0: chute = 0; break;
            case 1: chute = 1; break;
            case 2: chute = 2; break;
            case 3: chute = 3; break;
            default: break;
            }
        } else if (sxSetting.chuteType == 1) {
            switch (chute) {
            case 0: chute = 0; break;
            case 1: chute = 0; break;
            case 2: chute = 1; break;
            case 3: chute = 1; break;
            default: break;
            }
        } else {
            switch (chute) {
            case 0: chute = 0; break;
            case 1: chute = 1; break;
            case 2: chute = 0; break;
            case 3: chute = 1; break;
            default: break;
            }
        }
    }
    return chute;
}

void sxCreditSetModeOverride(Uint8 mode)
{
    if (mode != 1 && mode != 2) {
        return;
    }
    sxCreditModeOverride = mode;
    return;
}
