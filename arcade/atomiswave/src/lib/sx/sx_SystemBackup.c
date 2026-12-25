/*
 * sx_SystemBackup - the board's own small records in the SRAM: the credits, the bookkeeping
 * counters, the total running time, the SYSTEM settings and the coin settings, each kept
 * twice with a CRC-32 and a name.
 *
 * Matches KOF XI (0x8C1024BC, 3,640 bytes), NGBC (0x8C12D1FC) and NeoWave (0x8C21DF70).
 * This is the file that carries the "sx_SystemBackup Ver 0.90" string (its constants are only
 * that string and its pointer, at 0x8C1153C0); the bookkeeping before it is sx_BackupBook.c.
 * Its literal pool closes at 0x8C1024BC. Every sx... name here is ours.
 *
 * Offsets from the start of the SRAM (0xA0200000); the second copy is "size" bytes on:
 *   0x0E0  "SXA_TOTAL_TIME"      32 bytes  frames run, overflow, count    (sx_System)
 *   0x120  "SXA_CREDIT_CONF"     40 bytes  coin settings, 17 bytes         (sx_Credit)
 *   0x1C0  "SXA_COIN_NUM"        40 bytes  coins and credits per chute     (sx_Credit)
 *   0x240  "SXA_SYSTEM_SETTING"  32 bytes  advertise, area, language,
 *                                          audio, volume                   (sx_SystemSetting)
 *   0x2C0  "SXA_CREDIT"          88 bytes  bookkeeping counters, 72 bytes  (sx_Credit)
 * Once a frame sxBackupExec writes the time, the counters and the credits to one copy and
 * flips to the other for the next frame. The settings are written to both copies when the
 * operator changes them. At start-up each record is read back; a copy that fails its CRC or
 * its name is passed over, and with both bad the record is cleared or, for the settings, set
 * from what the game gave in sxSmDefault. For the counters the copy with the higher
 * counts wins.
 *
 * Two oddities of the original, kept: the coin settings look for their second copy 88 bytes
 * on, though they are saved 40 apart; and the SYSTEM and coin settings are read once, where
 * the other records retry while the SRAM is busy.
 */
#include "sx_build.h"
typedef unsigned char  Uint8;
typedef signed char    Sint8;
typedef unsigned short Uint16;
typedef signed long    Sint32;
typedef unsigned long  Uint32;

typedef struct {
    Uint16 year;
    Uint8  month;
    Uint8  day;
    Uint8  hour;
    Uint8  minute;
    Uint8  second;
    Uint8  dayofweek;
} SYS_RTC_DATE;

typedef float Float;

typedef struct {
    Float x;
    Float y;
} NJS_POINT2;

Sint32 syRtcGetDate(SYS_RTC_DATE *date);
void njDrawLineExStart(Float r, Uint32 BaseColor, Sint32 Trans);
void njDrawLineExEnd(void);
void njDrawLine2DExSetList(NJS_POINT2 *vtx, Float ooz, Sint32 Count);

int sprintf(char *buf, const char *format, ...);
char *strcpy(char *dst, const char *src);
void *memset(void *dst, int value, unsigned long size);
void *memcpy(void *dst, const void *src, unsigned long size);
int memcmp(const void *a, const void *b, unsigned long size);
Sint32 sxSramReadAbs(Uint32 ofs, void *buf, Sint32 size);
Sint32 sxSramWriteAbs(Uint32 ofs, void *buf, Sint32 size);

/* one line of text on a menu page */
typedef struct {
    Uint16      size;
    Uint32      color;
    Sint32      loc;
    const char *str;
} SX_MENU_TEXT;

void sxMenuDraw(const SX_MENU_TEXT *text, Sint32 count);

/* one day of the long-term record (the part covered by its CRC) */
typedef struct {
    Uint32 wday;        /* 0 Sunday to 6 Saturday */
    Uint32 date;        /* day << 24 | month << 16 | year */
    Uint32 play;
    Uint32 cont;
    Uint32 coin[4];
    Uint32 service;
} SX_BOOK_DAY;

/* play time in frames of each day and month of the long-term record */
typedef struct {
    Uint32 day[28];
    Uint32 month[12];
} SX_BOOK_TIMEDATA;

Uint32 sxSramCrc(void *data, Sint32 size);
void sxBookCheck(void);

int strcmp(const char *a, const char *b);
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

SX_BOOKKEEP *sxBookGetPtr(void);
Sint32 sxBackupSaveTime(Uint32 ofs, Uint8 which);
Sint32 sxBackupSaveBook(Uint32 ofs, Uint8 which);
Sint32 sxBackupSaveCredit(Uint32 ofs, Uint8 which);

/* the board's own records kept in the SRAM below the long-term record; each has its data,
 * a CRC-32 and a name, is kept twice and goes to each copy in turn */
typedef struct {
    Uint32 data[18];        /* sx_Credit's bookkeeping */
    Uint32 sum;
    char   name[12];        /* "SXA_CREDIT" */
} SX_BACKUP_BOOK;


/* the total running time of the board */
typedef struct {
    Uint32 frame;
    Uint32 over;
    Uint32 count;
} SX_SYSTEM_TIMES;

typedef struct {
    SX_SYSTEM_TIMES data;
    Uint32 sum;
    char   name[16];        /* "SXA_TOTAL_TIME" */
} SX_BACKUP_TIME;

/* the operator's settings of the SYSTEM menu (sx_SystemSetting) */
typedef struct {
    Uint8 advertise;
    Uint8 area;
    Uint8 language;
    Uint8 audio;
    Uint8 volume;
} SX_SYSTEM_CONFIG;

typedef struct {
    SX_SYSTEM_CONFIG data;
    Uint32 sum;
    char   name[20];        /* "SXA_SYSTEM_SETTING" */
} SX_BACKUP_CONFIG;

/* what the game asks for when a record is missing (two flags, then the values) */
typedef struct {
    Uint8 configOn;
    Uint8 settingOn;
    Uint8 area;
    Uint8 language;
    Uint8 audio;
    Uint8 mode;
    Uint8 unk_10;
    Uint8 chuteType;
    Uint8 chute[2];
} SX_BACKUP_DEFAULT;

/* the coin settings (sx_Credit) */
typedef struct {
    Uint8 type;
    Uint8 mode;
    Uint8 unk_02;
    Uint8 chute[4];
    Uint8 rate[4];
    Uint8 bonus[4];
    Uint8 chuteType;
    Uint8 unk_10;
} SX_SYSTEM_SETTING;

typedef struct {
    SX_SYSTEM_SETTING data;
    Uint32 sum;
    char   name[16];        /* "SXA_CREDIT_CONF" */
} SX_BACKUP_SETTING;

/* the credits and the coins towards the next credit (sx_Credit) */
typedef struct {
    Uint8  setting;
    Uint16 fraction;
    Uint16 coins;
    Uint8  unk_06;
} SX_CREDIT_CHUTE;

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

typedef struct {
    Uint16 coins[4];
    Uint16 fraction[4];
    Uint16 total;
    Uint16 credit;
    Uint32 sum;
    char   name[16];        /* "SXA_COIN_NUM" */
} SX_BACKUP_CREDIT;

static const char *const sxSystemBackupVer = "\nsx_SystemBackup Ver " SXV_SYSTEMBACKUP "\n";

/* the names the records carry */
char sxBackupNameBook[] = "SXA_CREDIT";
char sxBackupNameTime[] = "SXA_TOTAL_TIME";
char sxBackupNameConfig[] = "SXA_SYSTEM_SETTING";
char sxBackupNameSetting[] = "SXA_CREDIT_CONF";
char sxBackupNameCredit[] = "SXA_COIN_NUM";
Uint8 sxBackupWhich = 0;            /* which copy the next frame writes */

SX_BACKUP_BOOK sxBackupBook;
SX_BACKUP_TIME sxBackupTime;
SX_BACKUP_CONFIG sxBackupConfig;
SX_BACKUP_SETTING sxBackupSetting;
SX_BACKUP_CREDIT sxBackupCredit;
Sint32 sxBackupResultCredit;        /* what the last save of each record returned */
Sint32 sxBackupResultBook;
Sint32 sxBackupResultTime;
Sint32 sxBackupOn;

void sxBackupEnable(void)
{
    sxBackupOn = 1;
}

void sxBackupDisable(void)
{
    sxBackupOn = 0;
}

/* once a frame: save the play time, the bookkeeping and the credits to one copy */
void sxBackupExec(void)
{
    if (sxBackupOn) {
        sxBackupResultTime = sxBackupSaveTime(0xE0, sxBackupWhich);
        sxBackupResultBook = sxBackupSaveBook(0x2C0, sxBackupWhich);
        sxBackupResultCredit = sxBackupSaveCredit(0x1C0, sxBackupWhich);
        sxBookCheck();
    }
    sxBackupWhich = ~sxBackupWhich;
}

Sint32 sxBackupSaveBook(Uint32 ofs, Uint8 which)
{
    Sint32 ret;
    SX_BOOKKEEP *p;
    Sint32 unused;
    Uint32 size;

    size = 88;
    strcpy(sxBackupBook.name, sxBackupNameBook);
    p = sxBookGetPtr();
    memcpy(sxBackupBook.data, p, 72);
    sxBackupBook.sum = 0;
    sxBackupBook.sum = sxSramCrc(&sxBackupBook, size);
    if (which == 0) {
        ret = sxSramWriteAbs(ofs, &sxBackupBook, size);
    } else {
        ret = sxSramWriteAbs(ofs + size, &sxBackupBook, size);
    }
    return ret;
}

/* read one copy back; 0 and the data in out if it is good, 1 if not */
Sint32 sxBackupLoadBook(Uint32 ofs, void *out)
{
    Sint32 ret;
    Uint32 size;
    Uint32 sum;

    size = 88;
    do {
        ret = sxSramReadAbs(ofs, &sxBackupBook, size);
    } while (ret);
    switch (ret) {
    case -1:
    case -2:
    case -128:
        return ret;
    case 0:
        sum = sxBackupBook.sum;
        sxBackupBook.sum = 0;
        if (sxSramCrc(&sxBackupBook, size) == sum && strcmp(sxBackupBook.name, sxBackupNameBook) == 0) {
            memcpy(out, &sxBackupBook, 72);
            ret = 0;
        } else {
            ret = 1;
        }
        return ret;
    }
}

void sxBackupClearBook(SX_BOOKKEEP *book);

/* at start-up: take the good copy of the bookkeeping, or the one with the higher counts when
 * both are good; clear it when neither is */
Sint32 sxBackupRestoreBook(Uint32 ofs)
{
    Sint32 retA;
    Sint32 retB;
    Uint32 size;
    SX_BOOKKEEP b;
    SX_BOOKKEEP a;
    SX_BOOKKEEP *p;
    Sint32 useA;

    size = 88;
    useA = 1;
    p = sxBookGetPtr();
    retA = sxBackupLoadBook(ofs, &a);
    switch (retA) {
    case -1:
    case -2:
    case -128:
        return retA;
    case 0:
        retA = 0;
    }
    retB = sxBackupLoadBook(size + ofs, &b);
    switch (retB) {
    case -1:
    case -2:
    case -128:
        return retB;
    case 0:
        retB = 0;
    }
    if (retA == 0) {
        if (retB == 0) {
            if (a.coinTotal < b.coinTotal) {
                useA = 0;
            }
            if (a.serviceCredit < b.serviceCredit) {
                useA = 0;
            }
            if (a.coinGame < b.coinGame) {
                useA = 0;
            }
            if (a.serviceGame < b.serviceGame) {
                useA = 0;
            }
            if (useA == 0) {
                *p = b;
            } else {
                *p = a;
            }
            return 0;
        }
    }
    if (retA == 0) {
        *p = a;
        return 0;
    } else if (retB == 0) {
        *p = b;
        return 0;
    } else {
        sxBackupClearBook(p);
        return 1;
    }
}

void sxBackupClearBook(SX_BOOKKEEP *book)
{
    Uint8 i;

    for (i = 0; i < 4; i++) {
        book->item[i] = 0;
    }
    book->coinTotal = 0;
    book->coinCredit = 0;
    book->serviceCredit = 0;
    book->totalCredit = 0;
    book->coinGame = 0;
    book->serviceGame = 0;
    for (i = 0; i < 4; i++) {
        book->gameCount[i] = 0;
        book->gameCredit[i] = 0;
    }
}


SX_SYSTEM_TIMES *sxSysGetTime(void);



Sint32 sxBackupSaveTime(Uint32 ofs, Uint8 which)
{
    Sint32 ret;
    SX_SYSTEM_TIMES *p;
    Uint32 size;

    size = 32;
    strcpy(sxBackupTime.name, sxBackupNameTime);
    p = sxSysGetTime();
    memcpy(&sxBackupTime.data, p, 12);
    sxBackupTime.sum = 0;
    sxBackupTime.sum = sxSramCrc(&sxBackupTime, size);
    if (which == 0) {
        ret = sxSramWriteAbs(ofs, &sxBackupTime, size);
    } else {
        ret = sxSramWriteAbs(size + ofs, &sxBackupTime, size);
    }
    return ret;
}

Sint32 sxBackupLoadTime(Uint32 ofs)
{
    Sint32 ret;
    SX_SYSTEM_TIMES *p;
    Uint32 size;
    Uint32 sum;

    size = 32;
    p = sxSysGetTime();
    do {
        ret = sxSramReadAbs(ofs, &sxBackupTime, size);
    } while (ret);
    switch (ret) {
    case -1:
    case -2:
    case -128:
        return ret;
    case 0:
        sum = sxBackupTime.sum;
        sxBackupTime.sum = 0;
        if (sxSramCrc(&sxBackupTime, size) == sum && strcmp(sxBackupTime.name, sxBackupNameTime) == 0) {
            memcpy(p, &sxBackupTime.data, 12);
            ret = 0;
        } else {
            ret = 1;
        }
        return ret;
    }
}

void sxBackupClearTime(SX_SYSTEM_TIMES *t);

Sint32 sxBackupRestoreTime(Uint32 ofs)
{
    Sint32 ret;
    Uint32 size;
    SX_SYSTEM_TIMES *p;

    size = 32;
    p = sxSysGetTime();
    ret = sxBackupLoadTime(ofs);
    switch (ret) {
    case 0:
        ret = 0;
    case -1:
    case -2:
    case -128:
        return ret;
    }
    ret = sxBackupLoadTime(size + ofs);
    switch (ret) {
    case 0:
        ret = 0;
    case -1:
    case -2:
    case -128:
        return ret;
    }
    sxBackupClearTime(p);
    return 1;
}

void sxBackupClearTime(SX_SYSTEM_TIMES *t)
{
    t->frame = 0;
    t->over = 0;
    t->count = 0;
}


SX_SYSTEM_CONFIG *sxConfigGetPtr(void);



/* both copies at once */
Sint32 sxBackupSaveConfig(Uint32 ofs)
{
    Sint32 ret;
    SX_SYSTEM_CONFIG *p;
    Uint32 size;

    size = 32;
    strcpy(sxBackupConfig.name, sxBackupNameConfig);
    p = sxConfigGetPtr();
    memcpy(&sxBackupConfig.data, p, 5);
    sxBackupConfig.sum = 0;
    sxBackupConfig.sum = sxSramCrc(&sxBackupConfig, size);
    ret = sxSramWriteAbs(ofs, &sxBackupConfig, size);
    switch (ret) {
    case 0:
        ret = sxSramWriteAbs(size + ofs, &sxBackupConfig, size);
    case -1:
    case -2:
    case -128:
        return ret;
    }
}

Sint32 sxBackupLoadConfig(Uint32 ofs)
{
    Sint32 ret;
    SX_SYSTEM_CONFIG *p;
    Uint32 size;
    Uint32 sum;

    size = 32;
    p = sxConfigGetPtr();
    ret = sxSramReadAbs(ofs, &sxBackupConfig, size);
    switch (ret) {
    case -1:
    case -2:
    case -128:
        return ret;
    case 0:
        sum = sxBackupConfig.sum;
        sxBackupConfig.sum = 0;
        if (sxSramCrc(&sxBackupConfig, size) == sum && strcmp(sxBackupConfig.name, sxBackupNameConfig) == 0) {
            memcpy(p, &sxBackupConfig.data, 5);
            ret = 0;
        } else {
            ret = 1;
        }
        return ret;
    }
}


extern SX_BACKUP_DEFAULT sxSmDefault;    /* sx_SM_System */

void sxBackupDefaultConfig(SX_SYSTEM_CONFIG *config);

Sint32 sxBackupRestoreConfig(Uint32 ofs)
{
    Sint32 ret;
    Uint32 size;
    SX_SYSTEM_CONFIG *p;

    size = 32;
    p = sxConfigGetPtr();
    ret = sxBackupLoadConfig(ofs);
    switch (ret) {
    case 0:
        ret = 0;
    case -1:
    case -2:
    case -128:
        return ret;
    }
    ret = sxBackupLoadConfig(size + ofs);
    switch (ret) {
    case 0:
        ret = 0;
    case -1:
    case -2:
    case -128:
        return ret;
    }
    sxBackupDefaultConfig(p);
    return 1;
}

void sxBackupDefaultConfig(SX_SYSTEM_CONFIG *config)
{
    if (sxSmDefault.configOn == 1) {
        config->area = sxSmDefault.area;
        config->language = sxSmDefault.language;
        config->audio = sxSmDefault.audio;
    } else {
        config->area = 0;
        config->language = 0;
        config->audio = 0;
    }
    config->advertise = 0;
    config->volume = 15;
    sxBackupSaveConfig(0x240);
}


SX_SYSTEM_SETTING *sxSystemSettingGet(void);
Sint32 sxCreditApply(Uint8 chute, Uint8 setting);



/* both copies at once */
Sint32 sxBackupSaveSetting(Uint32 ofs)
{
    Sint32 ret;
    SX_SYSTEM_SETTING *p;
    Uint32 size;

    size = 40;
    strcpy(sxBackupSetting.name, sxBackupNameSetting);
    p = sxSystemSettingGet();
    memcpy(&sxBackupSetting.data, p, 17);
    sxBackupSetting.sum = 0;
    sxBackupSetting.sum = sxSramCrc(&sxBackupSetting, size);
    ret = sxSramWriteAbs(ofs, &sxBackupSetting, size);
    switch (ret) {
    case 0:
        ret = sxSramWriteAbs(size + ofs, &sxBackupSetting, size);
    case -1:
    case -2:
    case -128:
        return ret;
    }
}

Sint32 sxBackupLoadSetting(Uint32 ofs)
{
    Sint32 ret;
    SX_SYSTEM_SETTING *p;
    Uint32 size;
    Uint32 sum;

    size = 40;
    p = sxSystemSettingGet();
    ret = sxSramReadAbs(ofs, &sxBackupSetting, size);
    switch (ret) {
    case -1:
    case -2:
    case -128:
        return ret;
    case 0:
        sum = sxBackupSetting.sum;
        sxBackupSetting.sum = 0;
        if (sxSramCrc(&sxBackupSetting, size) == sum && strcmp(sxBackupSetting.name, sxBackupNameSetting) == 0) {
            memcpy(p, &sxBackupSetting.data, 17);
            ret = 0;
        } else {
            ret = 1;
        }
        return ret;
    }
}

void sxBackupDefaultSetting(SX_SYSTEM_SETTING *set);

/* the second copy is looked for 88 bytes on, not 40: the two copies are written 40 apart */
Sint32 sxBackupRestoreSetting(Uint32 ofs)
{
    Sint32 ret;
    Uint32 size;
    SX_SYSTEM_SETTING *p;

    size = 88;
    p = sxSystemSettingGet();
    ret = sxBackupLoadSetting(ofs);
    switch (ret) {
    case 0:
        ret = 0;
    case -1:
    case -2:
    case -128:
        return ret;
    }
    ret = sxBackupLoadSetting(size + ofs);
    switch (ret) {
    case 0:
        ret = 0;
    case -1:
    case -2:
    case -128:
        return ret;
    }
    sxBackupDefaultSetting(p);
    return 1;
}

void sxBackupDefaultSetting(SX_SYSTEM_SETTING *set)
{
    Uint8 i;

    if (sxSmDefault.settingOn == 1) {
        set->mode = sxSmDefault.mode;
        set->chuteType = sxSmDefault.chuteType;
        set->unk_10 = sxSmDefault.unk_10;
        set->chute[0] = sxSmDefault.chute[0];
        set->chute[1] = sxSmDefault.chute[1];
    } else {
        set->mode = 0;
        set->chuteType = 0;
        set->unk_10 = 3;
        for (i = 0; i < 4; i++) {
            set->chute[i] = 0;
        }
    }
    set->type = 0;
    set->unk_02 = 0;
    sxCreditApply(0, set->chute[0]);
    sxCreditApply(1, set->chute[1]);
    sxBackupSaveSetting(0x120);
}



SX_CREDIT *sxCreditGetPtr(void);



Sint32 sxBackupSaveCredit(Uint32 ofs, Uint8 which)
{
    Sint32 ret;
    SX_CREDIT *p;
    Uint32 size;
    Uint8 i;

    size = 40;
    strcpy(sxBackupCredit.name, sxBackupNameCredit);
    p = sxCreditGetPtr();
    for (i = 0; i < 4; i++) {
        sxBackupCredit.coins[i] = p->chute[i].coins;
        sxBackupCredit.fraction[i] = p->chute[i].fraction;
    }
    sxBackupCredit.total = p->total;
    sxBackupCredit.credit = p->credit;
    sxBackupCredit.sum = 0;
    sxBackupCredit.sum = sxSramCrc(&sxBackupCredit, size);
    if (which == 0) {
        ret = sxSramWriteAbs(ofs, &sxBackupCredit, size);
    } else {
        ret = sxSramWriteAbs(size + ofs, &sxBackupCredit, size);
    }
    return ret;
}

Sint32 sxBackupLoadCredit(Uint32 ofs)
{
    Sint32 ret;
    SX_CREDIT *p;
    Uint32 size;
    Uint32 sum;
    Uint8 i;

    size = 40;
    p = sxCreditGetPtr();
    do {
        ret = sxSramReadAbs(ofs, &sxBackupCredit, size);
    } while (ret);
    switch (ret) {
    case -1:
    case -2:
    case -128:
        return ret;
    case 0:
        sum = sxBackupCredit.sum;
        sxBackupCredit.sum = 0;
        if (sxSramCrc(&sxBackupCredit, size) == sum && strcmp(sxBackupCredit.name, sxBackupNameCredit) == 0) {
            for (i = 0; i < 4; i++) {
                p->chute[i].coins = sxBackupCredit.coins[i];
                p->chute[i].fraction = sxBackupCredit.fraction[i];
            }
            p->total = sxBackupCredit.total;
            p->credit = sxBackupCredit.credit;
            ret = 0;
        } else {
            ret = 1;
        }
        return ret;
    }
}

void sxBackupClearCredit(SX_CREDIT *credit);

Sint32 sxBackupRestoreCredit(Uint32 ofs)
{
    Sint32 ret;
    Uint32 size;
    SX_CREDIT *p;

    size = 40;
    p = sxCreditGetPtr();
    ret = sxBackupLoadCredit(ofs);
    switch (ret) {
    case 0:
        ret = 0;
    case -1:
    case -2:
    case -128:
        return ret;
    }
    ret = sxBackupLoadCredit(size + ofs);
    switch (ret) {
    case 0:
        ret = 0;
    case -1:
    case -2:
    case -128:
        return ret;
    }
    sxBackupClearCredit(p);
    return 1;
}

void sxBackupClearCredit(SX_CREDIT *credit)
{
    Uint8 i;

    for (i = 0; i < 4; i++) {
        credit->chute[i].coins = 0;
        credit->chute[i].fraction = 0;
    }
    credit->total = 0;
    credit->credit = 0;
}
