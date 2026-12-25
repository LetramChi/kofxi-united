/*
 * sx_BackupBook - the long-term bookkeeping kept in the SRAM and the four pages of the
 * BOOKKEEPING menu that show it (DAILY PLAY, MONTHLY PLAY, DAILY COIN, MONTHLY COIN).
 *
 * Matches KOF XI (0x8C0FDD44 to 0x8C1024BC, 18,296 bytes), NGBC and NeoWave. The file name and
 * every sx... name here are ours: the file has no version string; it is linked just before
 * sx_SystemBackup, whose string is the next file's. Constants, initialised data and work
 * areas are laid out as in KOF XI (0x8C11510C, 0x8C1325D8, 0x8C38D3C0).
 *
 * Two records, each kept twice (offsets from the start of the SRAM, 0xA0200000):
 *   0x3B0, 0x464  play-time record, 180 bytes: "SXA_MVSPTIME", CRC-32, turn, then the play
 *                 time in frames of 28 days and 12 months
 *   0x518, 0xB3C  long-term record, 0x624 bytes: "SXA_MVSPINFO", turn, counts, 28 days of
 *                 40 bytes (CRC-32, weekday, date, plays, continues, four coin chutes,
 *                 service) and 12 months of 36 bytes (CRC-32 in place of the weekday)
 * A save goes to the copy that is not current. At start-up the copy with good CRCs and the
 * newer turn (0 after 0xFF counts as newer) wins; when both are bad the record starts afresh.
 * A date is day << 24 | month << 16 | year.
 *
 * The code from 0x8C1024BC on (saving the credits, the play time and the settings) is
 * sx_SystemBackup.c.
 */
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

#define LOCATION(x, y)  (((x) << 16) | (y))

/* the column headings of the four record pages */
const SX_MENU_TEXT sxBookTextDailyPlay[] = {
    { 8, 0xFFC0C0C0, LOCATION(5, 6), "DATE" },
    { 8, 0xFFC0C0C0, LOCATION(15, 6), "PLAY" },
    { 8, 0xFFC0C0C0, LOCATION(20, 6), "CONT" },
    { 8, 0xFFC0C0C0, LOCATION(25, 6), "AVE PLAY TIME" },
};
const Sint32 sxBookTextDailyPlayCount = 4;
const SX_MENU_TEXT sxBookTextMonthlyPlay[] = {
    { 8, 0xFFC0C0C0, LOCATION(3, 6), "DATE" },
    { 8, 0xFFC0C0C0, LOCATION(10, 6), "PLAY" },
    { 8, 0xFFC0C0C0, LOCATION(18, 6), "CONT" },
    { 8, 0xFFC0C0C0, LOCATION(25, 6), "AVE PLAY TIME" },
};
const Sint32 sxBookTextMonthlyPlayCount = 4;
const SX_MENU_TEXT sxBookTextDailyCoin[] = {
    { 8, 0xFFC0C0C0, LOCATION(5, 6), "DATE" },
    { 8, 0xFFC0C0C0, LOCATION(15, 6), "Co#A" },
    { 8, 0xFFC0C0C0, LOCATION(20, 6), "Co#B" },
    { 8, 0xFFC0C0C0, LOCATION(25, 6), "Co#C" },
    { 8, 0xFFC0C0C0, LOCATION(30, 6), "Co#D" },
    { 8, 0xFFC0C0C0, LOCATION(35, 6), "SRV" },
};
const SX_MENU_TEXT sxBookTextMonthlyCoin[] = {
    { 8, 0xFFC0C0C0, LOCATION(3, 6), "MONTH" },
    { 8, 0xFFC0C0C0, LOCATION(10, 6), "Co#A" },
    { 8, 0xFFC0C0C0, LOCATION(16, 6), "Co#B" },
    { 8, 0xFFC0C0C0, LOCATION(22, 6), "Co#C" },
    { 8, 0xFFC0C0C0, LOCATION(28, 6), "Co#D" },
    { 8, 0xFFC0C0C0, LOCATION(34, 6), "SRV" },
};
const Sint32 sxBookTextMonthlyCoinCount = 6;
const Sint32 sxBookTextDailyCoinCount = 6;
const Sint32 sxBookTitleCount = 1;

extern NJS_POINT2 sxBookFrame[8];
extern NJS_POINT2 sxBookGrid0[8];
extern NJS_POINT2 sxBookGrid1[6];
extern NJS_POINT2 sxBookGrid2[12];
extern NJS_POINT2 sxBookGrid3[10];
Uint32 sxSramCrc(void *data, Sint32 size);
Sint32 sxSysIsCounting(void);

typedef struct {
    Uint32 sum;
    Uint8  data[36];
} SX_LONGBOOK_DAY;

typedef struct {
    Uint32 sum;
    Uint8  data[32];
} SX_LONGBOOK_MONTH;

typedef struct {
    char  id[12];           /* "SXA_MVSPINFO" */
    Uint8 turn;             /* which of the two copies is newer */
    Uint8 unk_0d[3];
    Uint8 days;
    Uint8 months;
    SX_LONGBOOK_DAY day[28];
    SX_LONGBOOK_MONTH month[1];
} SX_LONGBOOK;

Sint32 sxLongBookSetSums(SX_LONGBOOK *book)
{
    Sint32 n;
    Uint32 sum;

    n = book->days;
    while (n--) {
        sum = sxSramCrc(book->day[n].data, 36);
        book->day[n].sum = sum;
    }
    n = book->months;
    while (n--) {
        sum = sxSramCrc(book->month[n].data, 32);
        book->month[n].sum = sum;
    }
    return 0;
}

Sint32 sxLongBookCheckSums(SX_LONGBOOK *book)
{
    Sint32 n;
    Uint32 sum;

    n = book->days;
    while (n--) {
        sum = sxSramCrc(book->day[n].data, 36);
        if (book->day[n].sum != sum) {
            return 1;
        }
    }
    n = book->months;
    while (n--) {
        sum = sxSramCrc(book->month[n].data, 32);
        if (book->month[n].sum != sum) {
            return 1;
        }
    }
    return 0;
}

Uint32 sxBackupGetDate(SYS_RTC_DATE *date)
{
    Uint32 value;

    do {
    } while (syRtcGetDate(date) & 1);
    value = ((date->day & 0xFF) << 24) + ((date->month & 0xFF) << 16) + date->year;
    return value;
}

/* the ruled table of a bookkeeping page: column lines of one of four layouts, then a box
 * around each of the rows; x, y and the scale are in screen units, a row is 16 high */
void sxBookDrawGrid(Float x, Float y, Float scale, Uint32 rows, Uint8 kind)
{
    NJS_POINT2 pts[50];
    Uint32 col[50];
    Uint32 i;
    Uint32 j;
    Uint32 count;
    NJS_POINT2 *frame;
    NJS_POINT2 *grid;

    frame = sxBookFrame;
    switch (kind) {
    case 0:
        grid = sxBookGrid0;
        count = 8;
        break;
    case 1:
        grid = sxBookGrid1;
        count = 6;
        break;
    case 2:
        grid = sxBookGrid2;
        count = 12;
        break;
    case 3:
        grid = sxBookGrid3;
        count = 10;
        break;
    }
    rows++;
    for (i = 0; i < 50; i++) {
        col[i] = 0xFFFFFFFF;
    }
    for (i = 0; i < 1; i++) {
        for (j = 0; j < count; j++) {
            pts[j].x = (grid[j].x + x) * scale;
            if (j & 1) {
                pts[j].y = (grid[j].y + rows * 16.0f + y) * scale;
            } else {
                pts[j].y = (grid[j].y + y) * scale;
            }
        }
        njDrawLineExStart(0.5f, col[0], 0);
        njDrawLine2DExSetList(pts, 1.0f, count);
        njDrawLineExEnd();
    }
    for (i = 0; i < rows; i++) {
        for (j = 0; j < 8; j++) {
            pts[j].x = (frame[j].x + x) * scale;
            pts[j].y = (frame[j].y + i * 16.0f + y) * scale;
        }
        njDrawLineExStart(0.5f, col[0], 0);
        njDrawLine2DExSetList(pts, 1.0f, 8);
        njDrawLineExEnd();
    }
}

typedef struct {
    Uint16 a;
    Uint16 b;
    Uint32 c;
    Uint32 d;
} SX_BOOK_COUNT;

void sxBookCountClear(SX_BOOK_COUNT *p);


typedef struct {
    Uint32 coin[4];
    Uint32 service;
} SX_BOOK_COINS;


/* a day as kept: its CRC, then the record */
typedef struct {
    Uint32 sum;
    SX_BOOK_DAY day;
} SX_BOOK_DAY_SAVE;

/* the long-term record, kept twice in the SRAM */
typedef struct {
    char  id[12];           /* "SXA_MVSPINFO" */
    Uint8 turn;             /* which of the two copies is newer */
    Uint8 unk_0d[3];
    Uint8 unk_10;
    Uint8 used;             /* months added up on the TOTAL lines */
    Uint8 days;             /* days kept */
    Uint8 months;           /* months kept */
    SX_BOOK_DAY_SAVE day[28];
    SX_BOOK_DAY month[12];
} SX_BOOK_FILE;

/* the play-time record, kept twice in the SRAM */
typedef struct {
    char   id[12];          /* "SXA_MVSPTIME" */
    Uint32 sum;             /* CRC-32 of data */
    Uint32 turn;
    SX_BOOK_TIMEDATA data;
} SX_BOOK_TIMEREC;

/* the work areas, declared here in the order they are laid out */
extern SX_BOOK_TIMEREC sxBookTime;
extern SX_BOOK_FILE sxBookFile;
extern Sint32 sxBookFileSide;       /* which copy of the long-term record is current */
extern Sint32 sxBookTimeSide;       /* and of the play-time record */
extern SX_BOOK_COUNT sxBookTotal;
extern SX_BOOK_COINS sxBookCoins;
static Uint8 sxBookSpare[56];
extern Sint32 sxBookFileState;
extern Sint32 sxBookError;
extern Sint32 sxBookWriteResult;
extern Sint32 sxBookWriteError;
extern char sxBookYearShort[16];
extern char sxBookYearText[8];

extern SX_BOOK_TIMEREC sxBookTime;
extern SX_BOOK_FILE sxBookFile;

void sxBookCountClear(SX_BOOK_COUNT *p)
{
    p->a = 0;
    p->b = 0;
    p->c = 0;
    p->d = 0;
}

/* the TOTAL line of the daily play page: plays, continues and the average play time */
void sxBookDrawPlayTotal(void)
{
    Uint32 i;
    SX_MENU_TEXT text;
    SX_BOOK_TIMEDATA *time;
    SX_BOOK_DAY_SAVE *days;
    SX_BOOK_DAY *day;
    SX_BOOK_COUNT *total;
    Uint32 hour;
    Uint32 min;
    Uint32 sec;
    Uint32 ave;
    Uint32 games;
    char buf[16];
    char num[8];
    Uint32 frames;
    Uint32 rest;
    Uint32 part;

    time = &sxBookTime.data;
    days = sxBookFile.day;
    day = sxBookFile.month;
    total = &sxBookTotal;
    total->a = 0;
    total->b = 0;
    total->c = 0;
    total->d = 0;
    for (i = 0; i < sxBookFile.used; i++) {
        games = day[i].play + day[i].cont;
        total->a += day[i].play;
        total->b += day[i].cont;
        total->c += total->a + total->b;
        ave = time->month[i] / games;
        total->d += ave;
    }
    if (total->c) {
        frames = total->d;
        hour = frames / 216000;
        rest = frames - hour * 216000;
        min = rest / 3600;
        part = rest % 3600;
        sec = part / 60;
    } else {
        hour = 0;
        min = 0;
        sec = 0;
    }
    sprintf(buf, "%dh%2dm%2ds", hour, min, sec);
    text.size = 8;
    text.color = 0xFFC0C0C0;
    text.loc = 0x001E0014;
    text.str = buf;
    sxMenuDraw(&text, 1);
    sprintf(num, "%7d", total->a > 9999999 ? 9999999 : total->a < 0 ? 0 : total->a);
    text.size = 8;
    text.color = 0xFFC0C0C0;
    text.loc = 0x00090014;
    text.str = num;
    sxMenuDraw(&text, 1);
    sprintf(num, "%7d", total->b > 9999999 ? 9999999 : total->b < 0 ? 0 : total->b);
    text.size = 8;
    text.color = 0xFFC0C0C0;
    text.loc = 0x00110014;
    text.str = num;
    sxMenuDraw(&text, 1);
    sprintf(num, "%s", "TOTAL");
    text.size = 8;
    text.color = 0xFFC0C0C0;
    text.loc = 0x00030014;
    text.str = num;
    sxMenuDraw(&text, 1);
}

/* the TOTAL line of the daily coin page */
void sxBookDrawCoinTotal(void)
{
    Uint32 i;
    SX_MENU_TEXT text;
    SX_BOOK_DAY *day;
    SX_BOOK_COINS *total;
    char buf[24];

    day = sxBookFile.month;
    total = &sxBookCoins;
    total->coin[0] = 0;
    total->coin[1] = 0;
    total->coin[2] = 0;
    total->coin[3] = 0;
    total->service = 0;
    for (i = 0; i < sxBookFile.used; i++) {
        total->coin[0] += day[i].coin[0];
        total->coin[1] += day[i].coin[1];
        total->coin[2] += day[i].coin[2];
        total->coin[3] += day[i].coin[3];
        total->service += day[i].service;
    }
    sprintf(buf, "%5d", total->coin[0] > 99999 ? 99999 : total->coin[0] < 0 ? 0 : total->coin[0]);
    text.size = 8;
    text.color = 0xFFC0C0C0;
    text.loc = 0x00090014;
    text.str = buf;
    sxMenuDraw(&text, 1);
    sprintf(buf, "%5d", total->coin[1] > 99999 ? 99999 : total->coin[1] < 0 ? 0 : total->coin[1]);
    text.size = 8;
    text.color = 0xFFC0C0C0;
    text.loc = 0x000F0014;
    text.str = buf;
    sxMenuDraw(&text, 1);
    sprintf(buf, "%5d", total->coin[2] > 99999 ? 99999 : total->coin[2] < 0 ? 0 : total->coin[2]);
    text.size = 8;
    text.color = 0xFFC0C0C0;
    text.loc = 0x00150014;
    text.str = buf;
    sxMenuDraw(&text, 1);
    sprintf(buf, "%5d", total->coin[3] > 99999 ? 99999 : total->coin[3] < 0 ? 0 : total->coin[3]);
    text.size = 8;
    text.color = 0xFFC0C0C0;
    text.loc = 0x001B0014;
    text.str = buf;
    sxMenuDraw(&text, 1);
    sprintf(buf, "%5d", total->service > 99999 ? 99999 : total->service < 0 ? 0 : total->service);
    text.size = 8;
    text.color = 0xFFC0C0C0;
    text.loc = 0x00210014;
    text.str = buf;
    sxMenuDraw(&text, 1);
    sprintf(buf, "%s", "TOTAL");
    text.size = 8;
    text.color = 0xFFC0C0C0;
    text.loc = 0x00030014;
    text.str = buf;
    sxMenuDraw(&text, 1);
}

/* the DATE column: newest first, from record "count" down to record "last" + 1 */
void sxBookDrawDates(SX_BOOK_DAY_SAVE *days, Uint8 count, Uint8 last)
{
    Uint32 n;
    Uint32 row;
    Uint32 date;
    SX_MENU_TEXT text;
    Sint32 unused;
    SYS_RTC_DATE d;
    char buf[16];
    char yr[8];

    for (n = count, row = 0; n > last; n--, row += 2) {
        date = days[n - 1].day.date;
        d.day = date >> 24;
        d.month = date >> 16;
        d.year = date;
        sprintf(yr, "%d", d.year);
        sprintf(buf, "%2d/%2d/%s", d.day, d.month, &yr[2]);
        text.size = 8;
        text.color = 0xFFC0C0C0;
        text.loc = 0x00020000 | (row + 8);
        text.str = buf;
        sxMenuDraw(&text, 1);
    }
}

/* the weekday column, Sundays in red */
void sxBookDrawWeekdays(SX_BOOK_DAY_SAVE *days, Uint8 count, Uint8 last)
{
    Uint32 n;
    Uint32 row;
    SX_MENU_TEXT text;
    char buf[4];

    for (n = count, row = 0; n > last; n--, row += 2) {
        text.size = 8;
        text.color = 0xFFC0C0C0;
        text.loc = 0x000B0000 | (row + 8);
        switch (days[n - 1].day.wday) {
        case 0:
            strcpy(buf, "SUN");
            text.color = 0xFFC00000;
            break;
        case 1:
            strcpy(buf, "MON");
            break;
        case 2:
            strcpy(buf, "TUE");
            break;
        case 3:
            strcpy(buf, "WED");
            break;
        case 4:
            strcpy(buf, "THU");
            break;
        case 5:
            strcpy(buf, "FRI");
            break;
        case 6:
            strcpy(buf, "SAT");
            break;
        }
        text.str = buf;
        sxMenuDraw(&text, 1);
    }
}

/* the PLAY column */
void sxBookDrawPlays(SX_BOOK_DAY_SAVE *days, Uint8 count, Uint8 last)
{
    Uint32 n;
    Uint32 row;
    SX_MENU_TEXT text;
    char buf[8];

    for (n = count, row = 0; n > last; n--, row += 2) {
        sprintf(buf, "%4d", days[n - 1].day.play > 9999 ? 9999 : days[n - 1].day.play < 0 ? 0 : days[n - 1].day.play);
        text.size = 8;
        text.color = 0xFFC0C0C0;
        text.loc = 0x000F0000 | (row + 8);
        text.str = buf;
        sxMenuDraw(&text, 1);
    }
}

/* the CONT column */
void sxBookDrawConts(SX_BOOK_DAY_SAVE *days, Uint8 count, Uint8 last)
{
    Uint32 n;
    Uint32 row;
    SX_MENU_TEXT text;
    char buf[8];

    for (n = count, row = 0; n > last; n--, row += 2) {
        sprintf(buf, "%4d", days[n - 1].day.cont > 9999 ? 9999 : days[n - 1].day.cont < 0 ? 0 : days[n - 1].day.cont);
        text.size = 8;
        text.color = 0xFFC0C0C0;
        text.loc = 0x00140000 | (row + 8);
        text.str = buf;
        sxMenuDraw(&text, 1);
    }
}

/* the AVE PLAY TIME column: play time divided by games, as hours, minutes and seconds */
void sxBookDrawAverages(SX_BOOK_TIMEDATA *t, SX_BOOK_DAY_SAVE *days, Uint8 count, Uint8 last)
{
    Uint32 n;
    Uint32 row;
    SX_MENU_TEXT text;
    Uint32 hour;
    Uint32 min;
    Uint32 sec;
    char buf[16];
    Sint32 unused;
    Uint32 games;
    Uint32 frames;
    Uint32 rest;
    Uint32 part;

    for (n = count, row = 0; n > last; n--, row += 2) {
        games = days[n - 1].day.play + days[n - 1].day.cont;
        if (games) {
            frames = t->day[n - 1] / games;
            hour = frames / 216000;
            rest = frames - hour * 216000;
            min = rest / 3600;
            part = rest % 3600;
            sec = part / 60;
        } else {
            hour = 0;
            min = 0;
            sec = 0;
        }
        sprintf(buf, "%dh%2dm%2ds", hour, min, sec);
        text.size = 8;
        text.color = 0xFFC0C0C0;
        text.loc = 0x001E0000 | (row + 8);
        text.str = buf;
        sxMenuDraw(&text, 1);
    }
}

/* the four coin chutes and the service count, from records without their CRC */
void sxBookDrawCoinsMonth(SX_BOOK_DAY *days, Uint8 count, Uint8 last)
{
    Uint32 n;
    Uint32 row;
    SX_MENU_TEXT text;
    char buf[8];

    for (n = count, row = 0; n > last; n--, row += 2) {
        sprintf(buf, "%5d", days[n - 1].coin[0] > 99999 ? 99999 : days[n - 1].coin[0] < 0 ? 0 : days[n - 1].coin[0]);
        text.size = 8;
        text.color = 0xFFC0C0C0;
        text.loc = 0x00090000 | (row + 8);
        text.str = buf;
        sxMenuDraw(&text, 1);
        sprintf(buf, "%5d", days[n - 1].coin[1] > 99999 ? 99999 : days[n - 1].coin[1] < 0 ? 0 : days[n - 1].coin[1]);
        text.size = 8;
        text.color = 0xFFC0C0C0;
        text.loc = 0x000F0000 | (row + 8);
        text.str = buf;
        sxMenuDraw(&text, 1);
        sprintf(buf, "%5d", days[n - 1].coin[2] > 99999 ? 99999 : days[n - 1].coin[2] < 0 ? 0 : days[n - 1].coin[2]);
        text.size = 8;
        text.color = 0xFFC0C0C0;
        text.loc = 0x00150000 | (row + 8);
        text.str = buf;
        sxMenuDraw(&text, 1);
        sprintf(buf, "%5d", days[n - 1].coin[3] > 99999 ? 99999 : days[n - 1].coin[3] < 0 ? 0 : days[n - 1].coin[3]);
        text.size = 8;
        text.color = 0xFFC0C0C0;
        text.loc = 0x001B0000 | (row + 8);
        text.str = buf;
        sxMenuDraw(&text, 1);
        sprintf(buf, "%5d", days[n - 1].service > 99999 ? 99999 : days[n - 1].service < 0 ? 0 : days[n - 1].service);
        text.size = 8;
        text.color = 0xFFC0C0C0;
        text.loc = 0x00210000 | (row + 8);
        text.str = buf;
        sxMenuDraw(&text, 1);
    }
}

/* the same columns from the daily records */
void sxBookDrawCoinsDay(SX_BOOK_DAY_SAVE *days, Uint8 count, Uint8 last)
{
    Uint32 n;
    Uint32 row;
    SX_MENU_TEXT text;
    char buf[8];

    for (n = count, row = 0; n > last; n--, row += 2) {
        sprintf(buf, "%4d", days[n - 1].day.coin[0] > 9999 ? 9999 : days[n - 1].day.coin[0] < 0 ? 0 : days[n - 1].day.coin[0]);
        text.size = 8;
        text.color = 0xFFC0C0C0;
        text.loc = 0x000F0000 | (row + 8);
        text.str = buf;
        sxMenuDraw(&text, 1);
        sprintf(buf, "%4d", days[n - 1].day.coin[1] > 9999 ? 9999 : days[n - 1].day.coin[1] < 0 ? 0 : days[n - 1].day.coin[1]);
        text.size = 8;
        text.color = 0xFFC0C0C0;
        text.loc = 0x00140000 | (row + 8);
        text.str = buf;
        sxMenuDraw(&text, 1);
        sprintf(buf, "%4d", days[n - 1].day.coin[2] > 9999 ? 9999 : days[n - 1].day.coin[2] < 0 ? 0 : days[n - 1].day.coin[2]);
        text.size = 8;
        text.color = 0xFFC0C0C0;
        text.loc = 0x00190000 | (row + 8);
        text.str = buf;
        sxMenuDraw(&text, 1);
        sprintf(buf, "%4d", days[n - 1].day.coin[3] > 9999 ? 9999 : days[n - 1].day.coin[3] < 0 ? 0 : days[n - 1].day.coin[3]);
        text.size = 8;
        text.color = 0xFFC0C0C0;
        text.loc = 0x001E0000 | (row + 8);
        text.str = buf;
        sxMenuDraw(&text, 1);
        sprintf(buf, "%3d", days[n - 1].day.service > 999 ? 999 : days[n - 1].day.service < 0 ? 0 : days[n - 1].day.service);
        text.size = 8;
        text.color = 0xFFC0C0C0;
        text.loc = 0x00230000 | (row + 8);
        text.str = buf;
        sxMenuDraw(&text, 1);
    }
}

/* the month column of the monthly pages */
void sxBookDrawMonths(SX_BOOK_DAY *months, Uint8 count, Uint8 last)
{
    Uint32 n;
    Uint32 row;
    SX_MENU_TEXT text;
    char buf[12];
    Uint32 date;
    Sint32 unused;
    SYS_RTC_DATE d;

    for (n = count, row = 0; n > last; n--, row += 2) {
        memset(buf, 0, 10);
        date = months[n - 1].date;
        d.month = date >> 16;
        text.size = 8;
        text.color = 0xFFC0C0C0;
        text.loc = 0x00020000 | (row + 8);
        switch (d.month) {
        case 1:
            strcpy(buf, "Jan");
            break;
        case 2:
            strcpy(buf, "Feb");
            break;
        case 3:
            strcpy(buf, "Mar");
            break;
        case 4:
            strcpy(buf, "Apr");
            break;
        case 5:
            strcpy(buf, "May");
            break;
        case 6:
            strcpy(buf, "Jun");
            break;
        case 7:
            strcpy(buf, "Jul");
            break;
        case 8:
            strcpy(buf, "Aug");
            break;
        case 9:
            strcpy(buf, "Sep");
            break;
        case 10:
            strcpy(buf, "Oct");
            break;
        case 11:
            strcpy(buf, "Nov");
            break;
        case 12:
            strcpy(buf, "Dec");
            break;
        }
        text.str = buf;
        sxMenuDraw(&text, 1);
    }
}

extern char sxBookYearText[8];
extern char sxBookYearShort[16];

/* the year column of the monthly pages, as ".05" */
void sxBookDrawYears(SX_BOOK_DAY *months, Uint8 count, Uint8 last)
{
    Uint32 n;
    Uint32 row;
    Uint32 date;
    SX_MENU_TEXT text;
    Sint32 unused;
    SYS_RTC_DATE d;

    for (n = count, row = 0; n > last; n--, row += 2) {
        date = months[n - 1].date;
        d.day = date >> 24;
        d.month = date >> 16;
        d.year = date;
        sprintf(sxBookYearText, "%d", d.year);
        sprintf(sxBookYearShort, ".%s", &sxBookYearText[2]);
        text.size = 8;
        text.color = 0xFFC0C0C0;
        text.loc = 0x00050000 | (row + 8);
        text.str = sxBookYearShort;
        sxMenuDraw(&text, 1);
    }
}

/* the PLAY column of the monthly pages */
void sxBookDrawMonthPlays(SX_BOOK_DAY *months, Uint8 count, Uint8 last)
{
    Uint32 n;
    Uint32 row;
    SX_MENU_TEXT text;
    char buf[8];

    for (n = count, row = 0; n > last; n--, row += 2) {
        sprintf(buf, "%7d", months[n - 1].play > 9999999 ? 9999999 : months[n - 1].play < 0 ? 0 : months[n - 1].play);
        text.size = 8;
        text.color = 0xFFC0C0C0;
        text.loc = 0x00090000 | (row + 8);
        text.str = buf;
        sxMenuDraw(&text, 1);
    }
}

/* the CONT column of the monthly pages */
void sxBookDrawMonthConts(SX_BOOK_DAY *months, Uint8 count, Uint8 last)
{
    Uint32 n;
    Uint32 row;
    SX_MENU_TEXT text;
    char buf[8];

    for (n = count, row = 0; n > last; n--, row += 2) {
        sprintf(buf, "%7d", months[n - 1].cont > 9999999 ? 9999999 : months[n - 1].cont < 0 ? 0 : months[n - 1].cont);
        text.size = 8;
        text.color = 0xFFC0C0C0;
        text.loc = 0x00110000 | (row + 8);
        text.str = buf;
        sxMenuDraw(&text, 1);
    }
}

/* the AVE PLAY TIME column of the monthly pages */
void sxBookDrawMonthAverages(SX_BOOK_TIMEDATA *t, SX_BOOK_DAY *days, Uint8 count, Uint8 last)
{
    Uint32 n;
    Uint32 row;
    SX_MENU_TEXT text;
    Uint32 hour;
    Uint32 min;
    Uint32 sec;
    char buf[16];
    Sint32 unused;
    Uint32 games;
    Uint32 frames;
    Uint32 rest;
    Uint32 part;

    for (n = count, row = 0; n > last; n--, row += 2) {
        games = days[n - 1].play + days[n - 1].cont;
        if (games) {
            frames = t->month[n - 1] / games;
            hour = frames / 216000;
            rest = frames - hour * 216000;
            min = rest / 3600;
            part = rest % 3600;
            sec = part / 60;
        } else {
            hour = 0;
            min = 0;
            sec = 0;
        }
        sprintf(buf, "%dh%2dm%2ds", hour, min, sec);
        text.size = 8;
        text.color = 0xFFC0C0C0;
        text.loc = 0x001E0000 | (row + 8);
        text.str = buf;
        sxMenuDraw(&text, 1);
    }
}



void sxBookPageDailyPlay(SX_BOOK_TIMEDATA *t, SX_BOOK_DAY_SAVE *days, Uint8 count, Uint8 last)
{
    Uint32 kept;

    sxMenuDraw(sxBookTextDailyPlay, sxBookTextDailyPlayCount);
    kept = sxBookFile.days;
    sxBookDrawDates(days, count, last);
    sxBookDrawWeekdays(days, count, last);
    sxBookDrawPlays(days, count, last);
    sxBookDrawConts(days, count, last);
    sxBookDrawAverages(t, days, count, last);
}

void sxBookPageMonthlyPlay(SX_BOOK_TIMEDATA *t, SX_BOOK_DAY *months, Uint8 count, Uint8 last)
{
    sxMenuDraw(sxBookTextMonthlyPlay, sxBookTextMonthlyPlayCount);
    sxBookDrawYears(months, count, last);
    sxBookDrawMonths(months, count, last);
    sxBookDrawMonthPlays(months, count, last);
    sxBookDrawMonthConts(months, count, last);
    sxBookDrawMonthAverages(t, months, count, last);
}

void sxBookPageDailyCoin(SX_BOOK_TIMEDATA *t, SX_BOOK_DAY_SAVE *days, Uint8 count, Uint8 last)
{
    Uint32 kept;

    sxMenuDraw(sxBookTextDailyCoin, sxBookTextDailyCoinCount);
    kept = sxBookFile.days;
    sxBookDrawDates(days, count, last);
    sxBookDrawWeekdays(days, count, last);
    sxBookDrawCoinsDay(days, count, last);
}

void sxBookPageMonthlyCoin(SX_BOOK_TIMEDATA *t, SX_BOOK_FILE *file, Uint8 count, Uint8 last)
{
    Uint32 kept;

    sxMenuDraw(sxBookTextMonthlyCoin, sxBookTextMonthlyCoinCount);
    kept = file->months;
    sxBookDrawYears(file->month, count, last);
    sxBookDrawMonths(file->month, count, last);
    sxBookDrawCoinsMonth(file->month, count, last);
}

/* one of the four long-term pages: 0 daily play, 1 monthly play, 2 daily coin, 3 monthly coin */
void sxBookPage(SX_BOOK_TIMEDATA *t, SX_BOOK_FILE *file, Sint32 rows, Float scale, Uint8 kind, Uint8 count, Uint8 last)
{
    switch (kind) {
    case 0:
        sxBookDrawGrid(-7.0f, 43.0f, scale, 7, kind);
        sxBookPageDailyPlay(t, file->day, count, last);
        break;
    case 1:
        sxBookDrawGrid(-7.0f, 43.0f, scale, 7, kind);
        sxBookPageMonthlyPlay(t, file->month, count, last);
        break;
    case 2:
        sxBookDrawGrid(-7.0f, 43.0f, scale, 7, kind);
        sxBookPageDailyCoin(t, file->day, count, last);
        break;
    case 3:
        sxBookDrawGrid(-7.0f, 43.0f, scale, 7, kind);
        sxBookPageMonthlyCoin(t, file, count, last);
        break;
    }
}

/* put today's date and weekday on the newest day */
void sxBookStampDay(SX_BOOK_DAY_SAVE *days)
{
    Uint32 date;
    Sint32 unused;
    SYS_RTC_DATE d;

    date = sxBackupGetDate(&d);
    days[sxBookFile.days - 1].day.date = date;
    days[sxBookFile.days - 1].day.wday = d.dayofweek;
}

/* and today's date on the newest month */
void sxBookStampMonth(SX_BOOK_DAY *months)
{
    Uint32 date;
    Sint32 unused;
    SYS_RTC_DATE d;

    date = sxBackupGetDate(&d);
    months[sxBookFile.months - 1].date = date;
}


extern Sint32 sxBookFileSide;       /* which copy of the long-term record is current */
extern Sint32 sxBookTimeSide;       /* and of the play-time record */
extern Sint32 sxBookFileState;

/* read both copies of the play-time record and keep the good, newer one; 0 if one was good */
Sint32 sxBookLoadTime(SX_BOOK_TIMEREC *rec)
{
    Uint32 sum;
    Sint32 unused;
    Uint32 ofs;
    SX_BOOK_TIMEREC buf;
    SX_BOOK_TIMEREC *b;
    Sint32 badA;
    Sint32 badB;

    ofs = 0x3B0;
    b = &buf;
    sxSramReadAbs(0x3B0, rec, 180);
    sxSramReadAbs(0x464, b, 180);
    sum = sxSramCrc(&rec->data, 160);
    if (memcmp(rec, "SXA_MVSPTIME", 12) == 0) {
        if (sum == rec->sum) {
            badA = 0;
        } else {
            badA = 1;
        }
    } else {
        badA = 1;
    }
    sum = sxSramCrc(&b->data, 160);
    if (memcmp(b, "SXA_MVSPTIME", 12) == 0) {
        if (sum == b->sum) {
            badB = 0;
        } else {
            badB = 1;
        }
    } else {
        badB = 1;
    }
    if (!badA && !badB) {
        if (rec->turn > b->turn) {
            if (rec->turn == 0xFF && b->turn == 0) {
                sxBookTimeSide = 1;
            } else {
                sxBookTimeSide = 0;
            }
            return 0;
        } else if (rec->turn < b->turn) {
            if (rec->turn == 0 && b->turn == 0xFF) {
                sxBookTimeSide = 0;
            } else {
                sxBookTimeSide = 1;
            }
            memcpy(rec, b, 180);
            return 0;
        } else {
            sxBookFileSide = 0;
            return 0;
        }
    } else if (!badA && badB) {
        sxSramWriteAbs(0x464, rec, 180);
        return 0;
    } else if (badA && !badB) {
        sxSramWriteAbs(0x3B0, b, 180);
        memcpy(rec, b, 180);
        return 0;
    }
    return 1;
}

/* the same for the long-term record */
Sint32 sxBookLoadFile(SX_BOOK_FILE *file)
{
    Sint32 unused;
    Uint32 ofs;
    SX_BOOK_FILE buf;
    SX_BOOK_FILE *b;
    Sint32 badA;
    Sint32 badB;
    Sint32 ret;

    ofs = 0x518;
    b = &buf;
    sxSramReadAbs(0xB3C, b, 0x624);
    sxSramReadAbs(0x518, file, 0x624);
    if (memcmp(file, "SXA_MVSPINFO", 12) == 0) {
        if (sxLongBookCheckSums((SX_LONGBOOK *)file) == 0) {
            badA = 0;
        } else {
            badA = 1;
        }
    } else {
        badA = 1;
    }
    if (memcmp(b, "SXA_MVSPINFO", 12) == 0) {
        if (sxLongBookCheckSums((SX_LONGBOOK *)b) == 0) {
            badB = 0;
        } else {
            badB = 1;
        }
    } else {
        badB = 1;
    }
    if (!badA && !badB) {
        if (file->turn > b->turn) {
            if (file->turn == 0xFF && b->turn == 0) {
                sxBookFileSide = 1;
            } else {
                sxBookFileSide = 0;
            }
            sxBookFileState = 1;
            ret = 0;
        }
        if (file->turn < b->turn) {
            if (file->turn == 0 && b->turn == 0xFF) {
                sxBookFileSide = 0;
            } else {
                sxBookFileSide = 1;
            }
            sxBookFileState = 2;
            memcpy(file, b, 0x624);
            ret = 0;
        } else if (file->turn == b->turn) {
            sxBookFileSide = 0;
            sxBookFileState = 0;
            ret = 0;
        }
    } else if (!badA && badB) {
        sxBookFileState = -2;
        sxSramWriteAbs(0xB3C, file, 0x624);
        return 0;
    } else if (badA && !badB) {
        sxBookFileState = -1;
        sxSramWriteAbs(0x518, b, 0x624);
        memcpy(file, b, 0x624);
        return 0;
    } else {
        sxBookFileState = 12;
        ret = 1;
    }
    return ret;
}

/* a fresh play-time record, written to both copies */
void sxBookTimeInit(SX_BOOK_TIMEREC *rec)
{
    Uint32 i;
    SX_BOOK_TIMEDATA *p;

    p = &rec->data;
    rec->sum = 0;
    memcpy(rec, "SXA_MVSPTIME", 12);
    for (i = 0; i < 28; i++) {
        p->day[i] = 0;
    }
    for (i = 0; i < 12; i++) {
        p->month[i] = 0;
    }
    rec->sum = sxSramCrc(&rec->data, 160);
    rec->turn = 0;
    sxSramWriteAbs(0x3B0, rec, 180);
    sxSramWriteAbs(0x464, rec, 180);
}

/* a fresh long-term record holding one day and one month, both today, written to both copies */
void sxBookFileInit(SX_BOOK_FILE *file)
{
    Uint32 i;
    Uint32 date;
    Sint32 unused;
    SYS_RTC_DATE d;
    SX_BOOK_DAY_SAVE *day;
    SX_BOOK_DAY *month;

    day = file->day;
    month = file->month;
    memset(file, 0, 0x624);
    date = sxBackupGetDate(&d);
    file->unk_10 = 1;
    file->used = 1;
    file->days = 1;
    for (i = 0; i < 28; i++) {
        day[i].day.wday = 0;
        day[i].day.date = 0;
        day[i].day.play = 0;
        day[i].day.cont = 0;
        day[i].day.coin[0] = 0;
        day[i].day.coin[1] = 0;
        day[i].day.service = 0;
        day[i].day.coin[2] = 0;
        day[i].day.coin[3] = 0;
    }
    day[file->days - 1].day.date = date;
    day[file->days - 1].day.wday = d.dayofweek;
    file->months = 1;
    for (i = 0; i < 12; i++) {
        month[i].date = 0;
        month[i].play = 0;
        month[i].cont = 0;
        month[i].coin[0] = 0;
        month[i].coin[1] = 0;
        month[i].service = 0;
        month[i].coin[2] = 0;
        month[i].coin[3] = 0;
    }
    month[file->months - 1].date = date;
    file->turn = 0;
    month[file->months - 1].wday = 0;
    memcpy(file, "SXA_MVSPINFO", 12);
    sxLongBookSetSums((SX_LONGBOOK *)file);
    sxSramWriteAbs(0x518, file, 0x624);
    sxSramWriteAbs(0xB3C, file, 0x624);
}

/* has the day or the month changed since the newest record? if so start a new one */
void sxBookCheckDate(SX_BOOK_TIMEREC *t, SX_BOOK_FILE *file, Sint32 *newMonth, Sint32 *newDay)
{
    Sint32 unused;
    SYS_RTC_DATE d;
    Uint32 ym;
    Uint32 lastMonth;
    Uint32 today;
    Uint32 lastDay;

    sxBackupGetDate(&d);
    ym = (d.month << 16) + d.year;
    lastMonth = file->month[file->months - 1].date & 0x00FFFFFF;
    if (ym != lastMonth) {
        file->months++;
        file->used++;
        *newMonth = 1;
    } else {
        *newMonth = 0;
    }
    today = (d.day << 24) + (d.month << 16) + d.year;
    lastDay = file->day[file->days - 1].day.date;
    if (today != lastDay) {
        file->days++;
        file->unk_10++;
        *newDay = 1;
    } else {
        *newDay = 0;
    }
}

/* write the play-time record to the copy that is not current, and make it current */
void sxBookTimeSave(SX_BOOK_TIMEREC *rec)
{
    Uint32 ofs;
    Uint32 sumOfs;
    Uint32 dataOfs;

    if (sxBookTimeSide == 0) {
        ofs = 0x464;
        sumOfs = 0x470;
        dataOfs = 0x474;
    } else {
        ofs = 0x3B0;
        sumOfs = 0x3BC;
        dataOfs = 0x3C0;
    }
    sxBookTimeSide ^= 1;
    rec->sum = sxSramCrc(&rec->data, 160);
    rec->turn++;
    sxSramWriteAbs(ofs, rec, 180);
}

/* the same for the long-term record */
void sxBookFileSave(SX_BOOK_FILE *file)
{
    Sint32 unused;
    Uint32 ofs;

    if (sxBookFileSide == 0) {
        ofs = 0xB3C;
    } else {
        ofs = 0x518;
    }
    file->turn++;
    sxLongBookSetSums((SX_LONGBOOK *)file);
    sxSramWriteAbs(ofs, file, 0x624);
    sxBookFileSide ^= 1;
}

extern Sint32 sxBackupFlagA;
extern Sint32 sxBackupFlagB;

void sxBackupSetFlagA(void)
{
    sxBackupFlagA = 1;
}

void sxBackupClearFlagA(void)
{
    sxBackupFlagA = 0;
}

void sxBackupSetFlagB(void)
{
    sxBackupFlagB = 1;
}

void sxBackupClearFlagB(void)
{
    sxBackupFlagB = 0;
}

/* start both long-term records afresh */
void sxBookClearAll(void)
{
    SX_BOOK_FILE *file;
    SX_BOOK_TIMEREC *time;

    time = &sxBookTime;
    file = &sxBookFile;
    sxBookTimeInit(time);
    sxBookFileInit(file);
}

static void sxBookChanged(void);

/* once a frame while the books are open: start a new day or month in the long-term record
 * when the date has changed, dropping the oldest when it is full */
void sxBookUpdate(void)
{
    SX_BOOK_FILE *file;
    SX_BOOK_TIMEREC *time;
    SX_BOOK_DAY_SAVE *days;
    SX_BOOK_DAY *months;
    SX_BOOK_TIMEDATA *t;
    Uint32 i;
    Sint32 counting;
    Sint32 newMonth;
    Sint32 newDay;
    Sint32 unused1;
    Sint32 unused2;

    if (sxBackupFlagB == 0 && sxBackupFlagA == 0) {
        return;
    }
    if (*(volatile Uint8 *)0xA05F7818 & 1) {
        return;
    }
    time = &sxBookTime;
    file = &sxBookFile;
    t = &time->data;
    days = file->day;
    months = file->month;
    counting = sxSysIsCounting();
    if (!counting) {
        sxBookCheckDate(time, file, &newMonth, &newDay);
        if (newDay) {
            if (sxBookFile.unk_10 > 28) {
                sxBookFile.unk_10 = 28;
                sxBookFile.days = 28;
                for (i = 0; i < sxBookFile.unk_10 - 1; i++) {
                    t->day[i] = t->day[i + 1];
                days[i].sum = days[i + 1].sum;
                days[i].day.wday = days[i + 1].day.wday;
                days[i].day.date = days[i + 1].day.date;
                days[i].day.play = days[i + 1].day.play;
                days[i].day.cont = days[i + 1].day.cont;
                days[i].day.coin[0] = days[i + 1].day.coin[0];
                days[i].day.coin[1] = days[i + 1].day.coin[1];
                days[i].day.coin[2] = days[i + 1].day.coin[2];
                days[i].day.coin[3] = days[i + 1].day.coin[3];
                days[i].day.service = days[i + 1].day.service;
                }
                t->day[i] = 0;
                sxBookTimeSave(time);
                sxBookTimeSave(time);
                i = sxBookFile.unk_10 - 1;
                days[i].day.play = 0;
                days[i].day.cont = 0;
                days[i].day.coin[0] = 0;
                days[i].day.coin[1] = 0;
                days[i].day.service = 0;
                days[i].day.coin[2] = 0;
                days[i].day.coin[3] = 0;
                sxBookStampDay(days);
                sxBookFileSave(file);
                sxBookFileSave(file);
            } else {
                sxBookTimeSave(time);
                sxBookTimeSave(time);
                sxBookStampDay(days);
                sxBookFileSave(file);
                sxBookFileSave(file);
            }
        }
        if (newMonth) {
            if (sxBookFile.used > 12) {
                sxBookFile.used = 12;
                sxBookFile.months = 12;
                for (i = 0; i < sxBookFile.used - 1; i++) {
                    t->month[i] = t->month[i + 1];
                months[i].date = months[i + 1].date;
                months[i].play = months[i + 1].play;
                months[i].cont = months[i + 1].cont;
                months[i].coin[0] = months[i + 1].coin[0];
                months[i].coin[1] = months[i + 1].coin[1];
                months[i].coin[2] = months[i + 1].coin[2];
                months[i].coin[3] = months[i + 1].coin[3];
                months[i].service = months[i + 1].service;
                }
                t->month[i] = 0;
                sxBookTimeSave(time);
                sxBookTimeSave(time);
                i = sxBookFile.used - 1;
                months[i].play = 0;
                months[i].cont = 0;
                months[i].coin[0] = 0;
                months[i].coin[1] = 0;
                months[i].service = 0;
                months[i].coin[2] = 0;
                months[i].coin[3] = 0;
                sxBookStampMonth(months);
                sxBookFileSave(file);
                sxBookFileSave(file);
            } else {
                sxBookTimeSave(time);
                sxBookTimeSave(time);
                sxBookStampMonth(months);
                sxBookFileSave(file);
                sxBookFileSave(file);
            }
        }
        if (newMonth || newDay) {
            sxBookChanged();
        }
    }
}

static void sxBookChanged(void)
{
}

void sxBookUnused(Sint32 x)
{
    Sint32 a;
    Sint32 b;
    Sint32 c;
}

extern Sint32 sxBookError;
extern Sint32 sxBookWriteError;

/* read the two long-term records at start-up; when either is lost both start afresh */
void sxBookInit(void)
{
    SX_BOOK_FILE *file;
    SX_BOOK_TIMEREC *time;

    time = &sxBookTime;
    file = &sxBookFile;
    sxBookFileSide = 0;
    sxBookTimeSide = 0;
    if (sxBookLoadTime(time)) {
        sxBookTimeInit(time);
        sxBookFileInit(file);
        sxBookChanged();
        sxBookError = -1;
    } else if (sxBookLoadFile(file)) {
        sxBookFileInit(file);
        sxBookTimeInit(time);
        sxBookChanged();
        sxBookError = -1;
    } else {
        sxBookError = 0;
        sxBookUnused((Sint32)file);
    }
    sxBookUpdate();
    sxBackupFlagB = 1;
}

/* add one frame of play to today and to this month, and write just those words and the CRC */
void sxBookAddTime(void)
{
    SX_BOOK_TIMEREC *time;
    SX_BOOK_FILE *file;
    SX_BOOK_TIMEDATA *t;
    Uint32 turnOfs;
    Uint32 sum;
    Uint32 sumOfs;
    Uint32 dataOfs;
    Uint32 dayOfs;
    Uint32 monthOfs;
    Sint32 err;

    time = &sxBookTime;
    file = &sxBookFile;
    t = &time->data;
    t->day[file->days - 1]++;
    t->month[file->months - 1]++;
    if (sxBookTimeSide == 0) {
        sumOfs = 0x470;
        dataOfs = 0x478;
        turnOfs = 0x474;
    } else {
        sumOfs = 0x3BC;
        dataOfs = 0x3C4;
        turnOfs = 0x3C0;
    }
    sxBookTimeSide ^= 1;
    dayOfs = dataOfs + (sxBookFile.days - 1) * 4;
    monthOfs = dataOfs + (sxBookFile.months - 1) * 4 + 112;
    sxBookWriteError = -1;
    sum = sxSramCrc(t, 160);
    if (sxSramWriteAbs(sumOfs, &sum, 4) == 0) {
        err = sxSramWriteAbs(dayOfs, &t->day[sxBookFile.days - 1], 4);
        err |= sxSramWriteAbs(monthOfs, &t->month[sxBookFile.months - 1], 4);
        time->turn++;
        err |= sxSramWriteAbs(turnOfs, &time->turn, 1);
        if (err == 0) {
            sxBookWriteError = 0;
        }
    }
}

/* write the counts and the newest day and month of the long-term record to one copy
 * (0: the second, else the first); a failed write puts the old CRC back and returns -1 */
Sint32 sxBookWriteNewest(SX_BOOK_FILE *file, Uint8 which)
{
    Uint32 ofs;
    Uint32 dayBase;
    Uint32 monthBase;
    Sint32 unused;
    Uint32 turnOfs;
    Uint8 d;
    Uint8 m;
    Sint32 err;
    Uint32 sum;
    Uint32 old;

    if (!which) {
        turnOfs = 0xB48;
    } else {
        turnOfs = 0x524;
    }
    file->turn++;
    err = sxSramWriteAbs(turnOfs, &file->turn, 8);
    if (err) {
        return -1;
    }
    if (!which) {
        dayBase = 0xB50;
        monthBase = 0xFB0;
    } else {
        dayBase = 0x52C;
        monthBase = 0x98C;
    }
    d = file->days + 0xFF;
    m = file->months + 0xFF;
    sum = sxSramCrc(&file->day[d].day, 36);
    old = file->day[d].sum;
    file->day[d].sum = sum;
    ofs = dayBase + d * 40;
    err = sxSramWriteAbs(ofs, &file->day[d], 40);
    if (err) {
        file->day[d].sum = old;
        return -1;
    }
    if (err == 0) {
        sum = sxSramCrc(&file->month[m].date, 32);
        old = file->month[m].wday;
        file->month[m].wday = sum;
        ofs = monthBase + m * 36;
        err = sxSramWriteAbs(ofs, &file->month[m], 36);
        if (err) {
            file->month[m].wday = old;
            return -1;
        }
    }
    return 0;
}

/* sx_Credit's work area, as sxCreditGet copies it */
typedef struct {
    Uint8  setting;
    Uint16 fraction;
    Uint16 coins;
    Uint8  unk_06;
} SX_CREDIT_CHUTE;

typedef struct {
    Uint8  type;
    Uint8  flag[4];         /* per player: 0 a game paid for, else a continue */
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

void sxCreditGet(SX_CREDIT *out);

extern Sint32 sxBookWriteResult;

/* a game has started: count it as a play or a continue for today and this month */
void sxBookCountGame(Uint8 player)
{
    SX_CREDIT credit;
    SX_BOOK_FILE *file;
    SX_BOOK_DAY_SAVE *days;
    SX_BOOK_DAY *months;
    Uint8 d;
    Uint8 m;

    file = &sxBookFile;
    days = file->day;
    months = file->month;
    d = file->days + 0xFF;
    m = file->months + 0xFF;
    sxCreditGet(&credit);
    if (credit.flag[player] == 0) {
        days[d].day.play++;
        if (days[d].day.play >= 9999) {
            days[d].day.play = 9999;
        }
        months[m].play++;
        if (months[m].play >= 9999) {
            months[m].play = 9999;
        }
    } else {
        days[d].day.cont++;
        if (days[d].day.cont >= 9999) {
            days[d].day.cont = 9999;
        }
        months[m].cont++;
        if (months[m].cont > 9999) {
            months[m].cont = 9999;
        }
    }
}

/* when the newest day or month no longer matches its CRC, write them out again */
void sxBookCheck(void)
{
    SX_CREDIT unused1;
    SX_BOOK_FILE *file;
    Uint32 sum;
    Sint32 unused2[4];
    Uint8 d;
    Uint8 m;

    if (sxBackupFlagB == 0) {
        return;
    }
    file = &sxBookFile;
    m = file->months + 0xFF;
    d = file->days + 0xFF;
    sum = sxSramCrc(&file->day[d].day, 36);
    if (file->day[d].sum != sum) {
        goto rewrite;
    }
    sum = sxSramCrc(&file->month[m].date, 156);
    if (file->month[m].wday == sum) {
        goto rewrite;
    }
    return;
rewrite:
    sxBookWriteResult = -1;
    sxBookWriteResult = sxBookWriteNewest(file, sxBookFileSide);
    if (sxBookWriteResult == 0) {
        sxBookFileSide ^= 1;
    }
}

/* a coin has dropped: count it for today and this month (chute 5 and any other: service) */
void sxBookCountCoin(Uint8 chute)
{
    SX_BOOK_FILE *file;
    SX_BOOK_DAY_SAVE *days;
    SX_BOOK_DAY *months;

    file = &sxBookFile;
    days = file->day;
    months = file->month;
    switch (chute) {
    case 0:
        days[file->days - 1].day.coin[0]++;
        if (days[file->days - 1].day.coin[0] >= 9999999) {
            days[file->days - 1].day.coin[0] = 9999999;
        }
        months[file->months - 1].coin[0]++;
        if (months[file->months - 1].coin[0] >= 9999999) {
            months[file->months - 1].coin[0] = 9999999;
        }
        break;
    case 1:
        days[file->days - 1].day.coin[1]++;
        if (days[file->days - 1].day.coin[1] >= 9999999) {
            days[file->days - 1].day.coin[1] = 9999999;
        }
        months[file->months - 1].coin[1]++;
        if (months[file->months - 1].coin[1] >= 9999999) {
            months[file->months - 1].coin[1] = 9999999;
        }
        break;
    case 2:
        days[file->days - 1].day.coin[2]++;
        if (days[file->days - 1].day.coin[2] >= 9999999) {
            days[file->days - 1].day.coin[2] = 9999999;
        }
        months[file->months - 1].coin[2]++;
        if (months[file->months - 1].coin[2] >= 9999999) {
            months[file->months - 1].coin[2] = 9999999;
        }
        break;
    case 3:
        days[file->days - 1].day.coin[3]++;
        if (days[file->days - 1].day.coin[3] >= 9999999) {
            days[file->days - 1].day.coin[3] = 9999999;
        }
        months[file->months - 1].coin[3]++;
        if (months[file->months - 1].coin[3] >= 9999999) {
            months[file->months - 1].coin[3] = 9999999;
        }
        break;
    case 5:
    default:
        days[file->days - 1].day.service++;
        if (days[file->days - 1].day.service >= 9999999) {
            days[file->days - 1].day.service = 9999999;
        }
        months[file->months - 1].service++;
        if (months[file->months - 1].service >= 9999999) {
            months[file->months - 1].service = 9999999;
        }
        break;
    }
}

Sint32 sxSysGetScreenType(void);
void njSetBackColor(Uint32 a, Uint32 b, Uint32 c);
Sint8 sxMenuInput(void);

extern SX_MENU_TEXT sxBookTitle[1];
extern Uint32 sxBookPageNo;
extern const SX_MENU_TEXT sxMenuFrameB[];
extern const Sint32 sxMenuFrameBCount;
extern const SX_MENU_TEXT sxMenuExitText[];
extern const Sint32 sxMenuExitTextCount;

/* the DAILY PLAY DATA page of the BOOKKEEPING menu, seven days at a time, newest first;
 * returns 0 when the operator leaves it */
Sint32 sxBookMenuDailyPlay(void)
{
    Sint32 unused;
    Sint32 rem;
    Uint32 i;
    Sint32 pages;
    SX_BOOK_TIMEREC *time;
    SX_BOOK_FILE *file;
    SX_BOOK_TIMEDATA *t;
    char buf[256];
    Uint8 n;
    Uint8 last[4];
    Uint8 first[4];
    Float scale;

    scale = sxSysGetScreenType();
    time = &sxBookTime;
    file = &sxBookFile;
    t = &time->data;
    pages = file->days / 7;
    rem = file->days % 7;
    njSetBackColor(0, 0, 0);
    sprintf(buf, "%s%d", "DAILY PLAY DATA", sxBookPageNo + 1);
    sxBookTitle[0].loc = 0x00020001;
    sxBookTitle[0].str = buf;
    sxMenuDraw(sxBookTitle, 1);
    if (pages) {
        n = sxBookFile.unk_10;
        for (i = 0; i < pages; i++, n -= 7) {
            first[i] = n + 0xF9;
            last[i] = n + 0xFF;
        }
        if (n) {
            first[i] = 0;
            last[i] = n + 0xFF;
        }
    } else {
        first[0] = 0;
        last[0] = sxBookFile.unk_10 + 0xFF;
    }
    if (sxBookFile.unk_10 > (sxBookPageNo + 1) * 7) {
        sxBookPage(t, file, 7, scale, 0, last[sxBookPageNo] + 1, first[sxBookPageNo]);
        if (pages == sxBookPageNo) {
            sxMenuDraw(sxMenuExitText, sxMenuExitTextCount);
        } else {
            sxMenuDraw(sxMenuFrameB, sxMenuFrameBCount);
        }
        if (sxMenuInput() == 2) {
            sxBookPageNo++;
            return 1;
        } else {
            return 1;
        }
    } else if (rem || last[sxBookPageNo]) {
        sxBookPage(t, file, rem, scale, 0, last[sxBookPageNo] + 1, first[sxBookPageNo]);
        sxMenuDraw(sxMenuExitText, sxMenuExitTextCount);
        if (sxMenuInput() == 2) {
            sxBookPageNo = 0;
            return 0;
        } else {
            return 1;
        }
    } else {
        sxBookPageNo = 0;
        return 0;
    }
}

/* the MONTHLY PLAY DATA page, six months at a time, with the TOTAL line on the last page */
extern Uint32 sxBookPageMonth;

Sint32 sxBookMenuMonthlyPlay(void)
{
    Sint32 unused;
    Sint32 rem;
    Uint32 i;
    Sint32 pages;
    SX_BOOK_TIMEREC *time;
    SX_BOOK_FILE *file;
    SX_BOOK_TIMEDATA *t;
    char buf[256];
    Uint8 n;
    Uint8 last[4];
    Uint8 first[4];
    Float scale;

    scale = sxSysGetScreenType();
    time = &sxBookTime;
    file = &sxBookFile;
    t = &time->data;
    pages = (file->months - 1) / 6;
    rem = file->months % 6;
    njSetBackColor(0, 0, 0);
    sprintf(buf, "%s%d", "MONTHLY PLAY DATA", sxBookPageMonth + 1);
    sxBookTitle[0].loc = 0x00010001;
    sxBookTitle[0].str = buf;
    sxMenuDraw(sxBookTitle, 1);
    if (pages) {
        n = sxBookFile.used;
        for (i = 0; i < pages; i++, n -= 6) {
            first[i] = n + 0xFA;
            last[i] = n + 0xFF;
        }
        if (n) {
            first[i] = 0;
            last[i] = n + 0xFF;
        }
    } else {
        first[0] = 0;
        last[0] = sxBookFile.used + 0xFF;
    }
    if (sxBookFile.used > (sxBookPageMonth + 1) * 6) {
        sxBookPage(t, file, 7, scale, 1, last[sxBookPageMonth] + 1, first[sxBookPageMonth]);
        if (pages == sxBookPageMonth) {
            if (rem == 0) {
                sxBookDrawPlayTotal();
            }
            sxMenuDraw(sxMenuExitText, sxMenuExitTextCount);
        } else {
            sxMenuDraw(sxMenuFrameB, sxMenuFrameBCount);
        }
        if (sxMenuInput() == 2) {
            sxBookPageMonth++;
            return 1;
        } else {
            return 1;
        }
    } else if (rem || last[sxBookPageMonth]) {
        sxBookPage(t, file, rem, scale, 1, last[sxBookPageMonth] + 1, first[sxBookPageMonth]);
        if (pages == sxBookPageMonth) {
            sxBookDrawPlayTotal();
            sxMenuDraw(sxMenuExitText, sxMenuExitTextCount);
        } else {
            sxMenuDraw(sxMenuFrameB, sxMenuFrameBCount);
        }
        if (sxMenuInput() == 2) {
            sxBookPageMonth = 0;
            return 0;
        } else {
            return 1;
        }
    } else {
        sxBookPageMonth = 0;
        return 0;
    }
}

/* the DAILY COIN DATA page */
extern Uint32 sxBookPageCoin;

Sint32 sxBookMenuDailyCoin(void)
{
    Sint32 unused;
    Sint32 rem;
    Uint32 i;
    Sint32 pages;
    SX_BOOK_TIMEREC *time;
    SX_BOOK_FILE *file;
    SX_BOOK_TIMEDATA *t;
    char buf[256];
    Uint8 n;
    Uint8 last[4];
    Uint8 first[4];
    Float scale;

    scale = sxSysGetScreenType();
    time = &sxBookTime;
    file = &sxBookFile;
    t = &time->data;
    pages = file->days / 7;
    rem = file->days % 7;
    njSetBackColor(0, 0, 0);
    sprintf(buf, "%s%d", "DAILY COIN DATA", sxBookPageCoin + 1);
    sxBookTitle[0].loc = 0x00020001;
    sxBookTitle[0].str = buf;
    sxMenuDraw(sxBookTitle, 1);
    if (pages) {
        n = sxBookFile.unk_10;
        for (i = 0; i < pages; i++, n -= 7) {
            first[i] = n + 0xF9;
            last[i] = n + 0xFF;
        }
        if (n) {
            first[i] = 0;
            last[i] = n + 0xFF;
        }
    } else {
        first[0] = 0;
        last[0] = sxBookFile.unk_10 + 0xFF;
    }
    if (sxBookFile.unk_10 > (sxBookPageCoin + 1) * 7) {
        sxBookPage(t, file, 7, scale, 2, last[sxBookPageCoin] + 1, first[sxBookPageCoin]);
        if (pages == sxBookPageCoin) {
            sxMenuDraw(sxMenuExitText, sxMenuExitTextCount);
        } else {
            sxMenuDraw(sxMenuFrameB, sxMenuFrameBCount);
        }
        if (sxMenuInput() == 2) {
            sxBookPageCoin++;
            return 1;
        } else {
            return 1;
        }
    } else if (last[sxBookPageCoin] || rem) {
        sxBookPage(t, file, rem, scale, 2, last[sxBookPageCoin] + 1, first[sxBookPageCoin]);
        sxMenuDraw(sxMenuExitText, sxMenuExitTextCount);
        if (sxMenuInput() == 2) {
            sxBookPageCoin = 0;
            return 0;
        } else {
            return 1;
        }
    } else {
        sxBookPageCoin = 0;
        return 0;
    }
}


/* the MONTHLY COIN DATA page */
extern Uint32 sxBookPageMonthCoin;

Sint32 sxBookMenuMonthlyCoin(void)
{
    Sint32 unused;
    Sint32 rem;
    Uint32 i;
    Sint32 pages;
    SX_BOOK_TIMEREC *time;
    SX_BOOK_FILE *file;
    SX_BOOK_TIMEDATA *t;
    char buf[256];
    Uint8 n;
    Uint8 last[4];
    Uint8 first[4];
    Float scale;

    scale = sxSysGetScreenType();
    time = &sxBookTime;
    file = &sxBookFile;
    t = &time->data;
    pages = (file->months - 1) / 6;
    rem = file->months % 6;
    njSetBackColor(0, 0, 0);
    sprintf(buf, "%s%d", "MONTHLY COIN DATA", sxBookPageMonthCoin + 1);
    sxBookTitle[0].loc = 0x00010001;
    sxBookTitle[0].str = buf;
    sxMenuDraw(sxBookTitle, 1);
    if (pages) {
        n = sxBookFile.used;
        for (i = 0; i < pages; i++, n -= 6) {
            first[i] = n + 0xFA;
            last[i] = n + 0xFF;
        }
        if (n) {
            first[i] = 0;
            last[i] = n + 0xFF;
        }
    } else {
        first[0] = 0;
        last[0] = sxBookFile.used + 0xFF;
    }
    if (sxBookFile.used > (sxBookPageMonthCoin + 1) * 6) {
        sxBookPage(t, file, 7, scale, 3, last[sxBookPageMonthCoin] + 1, first[sxBookPageMonthCoin]);
        if (pages == sxBookPageMonthCoin) {
            if (rem == 0) {
                sxBookDrawCoinTotal();
            }
            sxMenuDraw(sxMenuExitText, sxMenuExitTextCount);
        } else {
            sxMenuDraw(sxMenuFrameB, sxMenuFrameBCount);
        }
        if (sxMenuInput() == 2) {
            sxBookPageMonthCoin++;
            return 1;
        } else {
            return 1;
        }
    } else if (rem || last[sxBookPageMonthCoin]) {
        sxBookPage(t, file, rem, scale, 3, last[sxBookPageMonthCoin] + 1, first[sxBookPageMonthCoin]);
        if (pages == sxBookPageMonthCoin) {
            sxBookDrawCoinTotal();
            sxMenuDraw(sxMenuExitText, sxMenuExitTextCount);
        } else {
            sxMenuDraw(sxMenuFrameB, sxMenuFrameBCount);
        }
        if (sxMenuInput() == 2) {
            sxBookPageMonthCoin = 0;
            return 0;
        } else {
            return 1;
        }
    } else {
        sxBookPageMonthCoin = 0;
        return 0;
    }
}

void sxBookNop(void)
{
}

/* the initialised data and the work areas, in the order they are laid out */
SX_MENU_TEXT sxBookTitle[1] = {
    { 16, 0xFF00C000, LOCATION(2, 1), "DAILY PLAY DATA1" },
};
/* the frame of a page and the column lines of each page, as line lists */
NJS_POINT2 sxBookFrame[8] = { { 20.0f, 0.5f }, { 315.0f, 0.5f }, { 20.0f, 16.5f }, { 315.0f, 16.5f }, { 20.5f, 0.5f }, { 20.5f, 16.5f }, { 315.5f, 0.5f }, { 315.5f, 16.5f } };
NJS_POINT2 sxBookGrid0[8] = { { 90.5f, 16.0f }, { 90.5f, 0.0f }, { 122.5f, 0.0f }, { 122.5f, 0.0f }, { 162.5f, 0.0f }, { 162.5f, 0.0f }, { 202.5f, 0.0f }, { 202.5f, 0.0f } };
NJS_POINT2 sxBookGrid1[6] = { { 74.5f, 0.0f }, { 74.5f, 0.0f }, { 138.5f, 0.0f }, { 138.5f, 0.0f }, { 202.5f, 0.0f }, { 202.5f, 0.0f } };
NJS_POINT2 sxBookGrid2[12] = { { 90.5f, 16.0f }, { 90.5f, 0.0f }, { 122.5f, 0.0f }, { 122.5f, 0.0f }, { 162.5f, 0.0f }, { 162.5f, 0.0f }, { 202.5f, 0.0f }, { 202.5f, 0.0f }, { 242.5f, 0.0f }, { 242.5f, 0.0f }, { 282.5f, 0.0f }, { 282.5f, 0.0f } };
NJS_POINT2 sxBookGrid3[10] = { { 74.5f, 0.0f }, { 74.5f, 0.0f }, { 122.5f, 0.0f }, { 122.5f, 0.0f }, { 170.5f, 0.0f }, { 170.5f, 0.0f }, { 218.5f, 0.0f }, { 218.5f, 0.0f }, { 266.5f, 0.0f }, { 266.5f, 0.0f } };
Sint32 sxBackupFlagA = 0;
Sint32 sxBackupFlagB = 0;
Uint32 sxBookPageNo = 0;
Uint32 sxBookPageMonth = 0;
Uint32 sxBookPageCoin = 0;
Uint32 sxBookPageMonthCoin = 0;

SX_BOOK_TIMEREC sxBookTime;
SX_BOOK_FILE sxBookFile;
Sint32 sxBookFileSide;
Sint32 sxBookTimeSide;
SX_BOOK_COUNT sxBookTotal;
SX_BOOK_COINS sxBookCoins;
Sint32 sxBookFileState;
Sint32 sxBookError;
Sint32 sxBookWriteResult;
Sint32 sxBookWriteError;
char sxBookYearShort[16];
char sxBookYearText[8];
