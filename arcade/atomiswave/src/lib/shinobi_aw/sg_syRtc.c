/*
 * sg_syRtc - the real-time clock: a count of seconds from 1950-01-01 kept in the AICA's RTC
 * registers (0xA0710000), read through syG2Read and checked by reading it again, refreshed from a
 * vertical-blank chain handler; conversions between the count and a date, the day of the week and
 * the age of the moon. The Atomiswave build of the Dreamcast Shinobi module sg_syRtc (syRtc 1.03
 * against the Katana libraries' 1.02).
 *
 * Matches KOF XI (0x8C039E40), NGBC (0x8C022CC0) and NeoWave (0x8C019100), with its data. The
 * retry loops of syRtcGetCountForce have to be written as do/while with the condition in the
 * while (`while (!ok && retry++ < 50)`) to give the ROM's registers. The names are those of the Dreamcast module and sg_syrtc.h.
 */
#pragma section SG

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

Sint32 syG2Read(void *g2, void *mem, Sint32 width, Sint32 count, Sint32 g2mode, Sint32 memmode);
Sint32 syG2Write(void *mem, void *g2, Sint32 width, Sint32 count, Sint32 memmode, Sint32 g2mode);
void *syChainAddHandler(Sint32 id, void (*func)(void), Uint32 pri, void *arg);
void syChainDeleteHandler(void *handle);

#define RTC_HI      ((void *)0xA0710000)
#define RTC_LO      ((void *)0xA0710004)
#define RTC_WRITE   ((void *)0xA0710008)

const char *const sygRtcBuild = "\nsyRtc Ver 1.03 Build:Oct 13 2000 11:41:43\n";

volatile Uint32  sygRtcCount;
volatile Sint32  sygRtcStat;
void            *sygRtcChain;
volatile Sint32  sygRtcChangeStatFlag;
Uint32          *sygRtcDbgLogAddr;
Uint32          *sygRtcDbgLogMax;

void syRtcExecServer(void);
void syRtcCountToDate(Uint32 count, SYS_RTC_DATE *date);
void syRtcDateToCount(const SYS_RTC_DATE *date, Uint32 *count);
Uint32 syRtcGetAndCheckCount(Uint32 count);
Uint32 syRtcGetCountForce(void);
Sint32 syRtcAicaGetCount(Uint32 *count);
Sint32 syRtcAicaSetWriteFlag(void);
Sint32 syRtcAicaSetDateLo(Uint32 lo);
Sint32 syRtcAicaSetDateHi(Uint32 hi);
Uint8 syRtcMakeDayOfWeek(Uint16 year, Uint8 month, Uint8 day);
Uint8 syRtcMakeAgeOfMoon(const SYS_RTC_DATE *date);
void syRtcDbgWriteLog(Uint32 value);

Sint32 syRtcInit(void)
{
    sygRtcCount = syRtcGetCountForce();
    sygRtcStat = 0;
    syRtcExecServer();
    sygRtcChain = syChainAddHandler(0x900, syRtcExecServer, 92, 0);
    return 0;
}

void syRtcFinish(void)
{
    sygRtcCount = 0;
    syChainDeleteHandler(sygRtcChain);
}

void syRtcExecServer(void)
{
    if (!(sygRtcStat & 1)) {
        sygRtcCount = syRtcGetAndCheckCount(sygRtcCount);
    }
    if (sygRtcStat & 2) {
        sygRtcCount = syRtcGetCountForce();
    }
}

Sint32 syRtcGetDate(SYS_RTC_DATE *date)
{
    Uint32 count;

    if ((sygRtcStat & 1) == 1) {
        count = syRtcGetCountForce();
        syRtcCountToDate(count, date);
        sygRtcCount = count;
    } else {
        syRtcCountToDate(sygRtcCount, date);
    }
    date->dayofweek = syRtcMakeDayOfWeek(date->year, date->month, date->day);
    date->ageofmoon = syRtcMakeAgeOfMoon(date);
    return sygRtcStat;
}

Sint32 syRtcSetDate(const SYS_RTC_DATE *date)
{
    Uint32 count;
    Uint32 now;
    Sint32 ret;

    syRtcDateToCount(date, &count);
    ret = syRtcAicaSetWriteFlag();
    if (ret == 0) {
        ret = syRtcAicaSetDateLo((Uint16)count);
        if (ret == 0) {
            ret = syRtcAicaSetDateHi((Uint16)(count >> 16));
            if (ret == 0) {
                now = syRtcGetCountForce();
                if (now == count || now == count + 1) {
                    sygRtcCount = now;
                    ret = 0;
                } else {
                    ret = -1;
                }
            }
        }
    }
    return ret;
}

void syRtcSetServerMode(const Sint32 mode)
{
    sygRtcStat = mode;
}

Sint32 syRtcGetStat(void)
{
    return sygRtcStat;
}

Sint32 syRtcCompareDate(const SYS_RTC_DATE *date1, const SYS_RTC_DATE *date2)
{
    Uint32 count1;
    Uint32 count2;
    Sint32 ret;

    syRtcDateToCount(date1, &count1);
    syRtcDateToCount(date2, &count2);
    if (count1 == count2) {
        ret = 0;
    } else if (count1 > count2) {
        ret = 1;
    } else {
        ret = -1;
    }
    return ret;
}

void syRtcDateToCount(const SYS_RTC_DATE *date, Uint32 *count)
{
    Uint32 days_of_month[12] = { 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334 };
    Uint32 year;
    Uint32 days;

    year = date->year - 1950;
    days = year * 365 + (year + 2) / 4;
    if (((year + 2) & 3) == 0 && date->month <= 2) {
        days--;
    }
    days += days_of_month[date->month - 1];
    days += date->day - 1;
    *count = ((days * 24 + date->hour) * 60 + date->minute) * 60 + date->second;
}

void syRtcCountToDate(register Uint32 count, register SYS_RTC_DATE *date)
{
    Uint32 days_of_month[12] = { 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334 };
    Uint32 year;
    Uint32 days;
    register Uint32 leap;
    register Uint32 month;

    date->second = count % 60;
    count /= 60;
    date->minute = count % 60;
    count /= 60;
    date->hour = count % 24;
    count /= 24;
    year = count / 365;
    days = count % 365;
    leap = (year + 1) / 4;
    if (leap <= days) {
        days -= leap;
        date->year = year + 1950;
    } else {
        days += 365 - leap;
        date->year = year + 1949;
        if (date->year % 4 == 0) {
            days++;
        }
    }
    month = 1;
    if (date->year % 4 == 0) {
        if (days >= days_of_month[1]) {
            for (month = 2; month < 12; month++) {
                if (days < days_of_month[month] + 1) {
                    break;
                }
            }
        }
    } else {
        for (month = 1; month < 12; month++) {
            if (days < days_of_month[month]) {
                break;
            }
        }
    }
    date->month = month;
    date->day = days - days_of_month[month - 1] + 1;
    if (date->year % 4 == 0 && date->month > 2) {
        date->day--;
    }
    date->dayofweek = syRtcMakeDayOfWeek(date->year, date->month, date->day);
    date->ageofmoon = syRtcMakeAgeOfMoon(date);
}

/* read the count twice; keep the old one unless both reads agree */
Uint32 syRtcGetAndCheckCount(Uint32 count)
{
    Uint32 c[2];
    Sint32 i;
    Sint32 diff;
    Uint32 ret = count;

    for (i = 0; i < 2; i++) {
        if (syRtcAicaGetCount(&c[i])) {
            c[i] = count;
        }
    }
    diff = 0;
    for (i = 0; i < 1; i++) {
        if (c[i] != c[i + 1]) {
            diff = 1;
            break;
        }
    }
    if (!diff) {
        ret = c[0];
    }
    return ret;
}

/* read the count until three reads in a row agree */
Uint32 syRtcGetCountForce(void)
{
    Uint32 count1;
    Uint32 count2;
    volatile Sint32 retry;
    Sint32 ret;
    Sint32 ok;
    Sint32 done;
    Sint32 i;

    ok = 0;
    retry = 0;
    do {
        ret = syRtcAicaGetCount(&count2);
        if (ret == 0) {
            ok = 1;
        }
    } while (!ok && retry++ < 50);
    if (!ok) {
        return -1;
    }
    done = 0;
    retry = 0;
    do {
        for (i = 0; i < 3; i++) {
            if (syRtcAicaGetCount(&count1)) {
                break;
            }
            if (count2 != count1) {
                count2 = count1;
                break;
            }
        }
        if (i == 3) {
            done = 1;
        }
    } while (!done && retry++ < 50);
    return count1;
}

Sint32 syRtcAicaGetCount(Uint32 *count)
{
    Uint32 buf[2];

    if (syG2Read(RTC_HI, buf, 4, 2, 1, 1)) {
        return -1;
    }
    *count = ((buf[0] << 16) & 0xFFFF0000) | (buf[1] & 0x0000FFFF);
    syRtcDbgWriteLog(buf[0]);
    syRtcDbgWriteLog(buf[1]);
    return 0;
}

Sint32 syRtcAicaSetWriteFlag(void)
{
    Uint16 flag = 1;

    syG2Write(&flag, RTC_WRITE, 4, 1, 0, 0);
    return 0;
}

Sint32 syRtcAicaSetDateLo(Uint32 lo)
{
    syG2Write(&lo, RTC_LO, 4, 1, 0, 0);
    return 0;
}

Sint32 syRtcAicaSetDateHi(Uint32 hi)
{
    syG2Write(&hi, RTC_HI, 4, 1, 0, 0);
    return 0;
}

Uint8 syRtcMakeDayOfWeek(Uint16 year, Uint8 month, Uint8 day)
{
    if (month <= 2) {
        year--;
        month += 12;
    }
    return (((Sint32)year >> 2) + (13 * month + 8) / 5 + year + day - 15) % 7;
}

/* days since the new moon of a reference date, 29.53 days a month */
Uint8 syRtcMakeAgeOfMoon(const SYS_RTC_DATE *date)
{
    Uint32 count;
    Uint32 sec;

    syRtcDateToCount(date, &count);
    if (count >= 0x5CB417D1) {
        sec = count - 0x5CB417D1;
        sec %= 2551423;
    } else {
        sec = 0x5CB417D1 - count;
        sec %= 2551423;
        sec = 2551423 - sec;
    }
    return sec / 86400;
}

void syRtcDbgSetLogAddr(Uint32 *addr, Uint32 *max)
{
    if (sygRtcStat & 8) {
        sygRtcDbgLogAddr = addr;
        sygRtcDbgLogMax = max;
    }
}

void syRtcDbgWriteLog(Uint32 value)
{
    if (sygRtcStat & 8) {
        if (sygRtcDbgLogAddr < sygRtcDbgLogMax) {
            *sygRtcDbgLogAddr = value;
            sygRtcDbgLogAddr++;
        }
    }
}
