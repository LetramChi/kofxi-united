/* sx_LongBook Ver 0.90, build of Dec 08 2003 15:55:19 (Atomiswave board library).
 *
 * Long-term bookkeeping: one record a day, up to 800, kept twice in the boot flash ROM
 * (sectors at 0xA0010000 and 0xA001C000) and rewritten when the date changes.
 *
 * Code: 1296 bytes, identical outside relocations to KOF XI 0x8C0FBBD8, NGBC 0x8C122AF8 and
 * NeoWave 0x8C20784C when built with SHC 5.1 Release 13 and the options in ./options.
 * Not reproduced yet: the module's data (the version string and its pointer, "SXABOOK").
 *
 * Every name here is ours; the originals are unknown. The functions in other modules are named
 * for what they appear to do: in KOF XI, sxBookkeepGet is 0x8C0F82C8, sxBookSum 0x8C105420,
 * sxBookAlloc 0x8C1052BC, sxBookLoad 0x8C1052EA and sxBookFree 0x8C105338. */
#include "sx_build.h"
typedef unsigned char  Uint8;
typedef unsigned short Uint16;
typedef unsigned long  Uint32;
typedef signed long    Sint32;

typedef struct _SYS_RTC_DATE {
    Uint16 year;
    Uint8  month;
    Uint8  day;
    Uint8  hour;
    Uint8  minute;
    Uint8  second;
    Uint8  dayofweek;
    Uint8  ageofmoon;
} SYS_RTC_DATE;

Sint32 syRtcGetDate(SYS_RTC_DATE *date);

#define SX_LONGBOOK_DAYS 800

typedef struct {
    Uint32 date;
    Uint32 value[4];
} SX_LONGBOOK_DAY;

typedef struct {
    char            id[7];
    Uint32          sum;
    Uint32          date;
    Uint32          count;
    SX_LONGBOOK_DAY day[SX_LONGBOOK_DAYS];
} SX_LONGBOOK_DATA;

typedef struct {
    Uint8            *area[2];
    SX_LONGBOOK_DATA *data;
    Sint32            side;
} SX_LONGBOOK;

typedef struct {
    Uint32 item[10];
    Uint32 value[4];
    Uint32 rest[4];
} SX_BOOKKEEP;

void sxBookkeepGet(SX_BOOKKEEP *book);
void sxBookAlloc(SX_LONGBOOK *book);
void sxBookLoad(SX_LONGBOOK *book);
void sxBookFree(SX_LONGBOOK *book);

char *sxLongBookId = "SXABOOK";

static const char *const sxLongBookVer = "\nsx_LongBook Ver " SXV_LONGBOOK "\n";

/* no code touches these: an initialised word and 40 bytes, then 2,100 bytes of work area */
Uint32 sxBookSum(SX_LONGBOOK_DATA *data);

static int FlashProgram(volatile Uint8 *addr, Uint8 data)
{
    Uint16 i;
    volatile Uint8 *cmd1 = (volatile Uint8 *)0xA0000555;
    volatile Uint8 *cmd2 = (volatile Uint8 *)0xA00002AA;

    *cmd1 = 0xAA;
    *cmd2 = 0x55;
    *cmd1 = 0xA0;
    *addr = data;
    for (i = 0; i < 0x7FFF; i++) {
        if (*addr == data) {
            return 1;
        }
    }
    return 0;
}

static char FlashRead(char *addr)
{
    return *addr;
}

static void FlashEraseSector(Uint8 sector)
{
    volatile Uint8 *top[5] = {
        (volatile Uint8 *)0xA0000000, (volatile Uint8 *)0xA0010000, (volatile Uint8 *)0xA0018000,
        (volatile Uint8 *)0xA001A000, (volatile Uint8 *)0xA001C000
    };
    Uint32 i;
    Uint8 c;

    *(volatile Uint8 *)0xA0000555 = 0xAA;
    for (i = 0; i < 10; i++) ;
    *(volatile Uint8 *)0xA00002AA = 0x55;
    for (i = 0; i < 10; i++) ;
    *(volatile Uint8 *)0xA0000555 = 0x80;
    for (i = 0; i < 10; i++) ;
    *(volatile Uint8 *)0xA0000555 = 0xAA;
    for (i = 0; i < 10; i++) ;
    *(volatile Uint8 *)0xA00002AA = 0x55;
    for (i = 0; i < 10; i++) ;
    *top[sector] = 0x30;
    for (i = 0; i < 10; i++) ;
    do {
        c = *top[sector];
    } while (c != 0xFF);
}

static void WriteByte(Uint8 *addr, Uint8 data)
{
    FlashProgram(addr, data);
}

char ReadByte(char *addr)
{
    return FlashRead(addr);
}

static void EraseArea(Uint8 no, SX_LONGBOOK *book)
{
    switch (no) {
    case 0:
        FlashEraseSector(1);
        break;
    case 1:
        FlashEraseSector(4);
        break;
    }
}

static Uint32 GetDate(void)
{
    SYS_RTC_DATE date;
    Uint32 d;

    do {
    } while (syRtcGetDate(&date) != 0);
    d = ((Uint32)(date.day & 0xFF) << 24) + ((Uint32)(date.month & 0xFF) << 16) + date.year;
    return d;
}

static void WriteArea(Uint8 no, SX_LONGBOOK *book)
{
    Uint32 i;
    Uint8 *dst;
    Uint8 *src;

    EraseArea(no, book);
    dst = book->area[no];
    src = (Uint8 *)book->data;
    for (i = 0; i < 0x4000; i++) {
        WriteByte(dst, *src);
        dst++;
        src++;
    }
}

static void Format(SX_LONGBOOK *book)
{
    SX_LONGBOOK_DATA *data;
    Uint32 i;
    Uint8 *p;

    data = book->data;
    p = (Uint8 *)data;
    for (i = 0; i < 0x4000; i++, p++) {
        *p = 0xFF;
    }
    for (i = 0; i < 7; i++) {
        data->id[i] = sxLongBookId[i];
    }
    data->date = GetDate();
    data->count = 0;
    data->day[0].date = data->date;
    data->sum = sxBookSum(data);
    WriteArea(0, book);
    WriteArea(1, book);
}

static void Update(SX_LONGBOOK *book)
{
    SX_LONGBOOK_DATA *data;
    Uint32 date;
    Uint32 n;
    SX_BOOKKEEP bk;
    char first;
    char second;

    data = book->data;
    date = GetDate();
    n = data->count % SX_LONGBOOK_DAYS;
    if (date != data->day[n].date) {
        sxBookkeepGet(&bk);
        data->day[n].value[0] = bk.value[0];
        data->day[n].value[1] = bk.value[1];
        data->day[n].value[2] = bk.value[2];
        data->day[n].value[3] = bk.value[3];
        data->count++;
        n = data->count % SX_LONGBOOK_DAYS;
        data->day[n].date = date;
        data->sum = sxBookSum(data);
        if (book->side == 0) {
            first = 1;
            second = 0;
        } else {
            first = 0;
            second = 1;
        }
        WriteArea(first, book);
        WriteArea(second, book);
    }
}

void sxLongBookUpdate(void)
{
    SX_LONGBOOK book;

    sxBookAlloc(&book);
    sxBookLoad(&book);
    if (book.side == -1) {
        Format(&book);
    } else {
        Update(&book);
    }
    sxBookFree(&book);
}
