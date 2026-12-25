/*
 * sx_BookLog - the tournament play-time log ("TOURNAMENT P-TIMES", GAME_A to GAME_D), a page
 * the game opens itself.
 *
 * Matches KOF XI (0x8C104E38, 1,658 bytes). Every sx... name here is ours.
 *
 * The file has no version string; it sits between sx_MemoryTest and sx_Bookkeeping and ends
 * with the 4-byte alignment of a new object file. The log is kept twice in the flash, at
 * 0xA0010000 and 0xA001C000, as 16 KB: "SXABOOK", a byte checksum of the 16 KB (taken with
 * its own field as 0), the number of days, and 800 days of a date and four running totals.
 * The page copies the first good copy into RAM and shows 16 days at a time, each as the
 * change from the day before; TEST and SERVICE scroll (with key repeat), and releasing one
 * while the other is held leaves.
 */
typedef unsigned char  Uint8;
typedef signed char    Sint8;
typedef unsigned short Uint16;
typedef signed long    Sint32;
typedef unsigned long  Uint32;

void njPrintSize(Uint16 size);
void njPrintColor(Uint32 c);
void njPrintC(Sint32 loc, const char *s);
void njPrintD(Sint32 loc, Sint32 value, Sint32 digits);
void njPrint(Sint32 loc, const char *format, ...);
void njSetBackColor(Uint32 a, Uint32 b, Uint32 c);
void *syMalloc(Uint32 size);
void syFree(void *ptr);

typedef struct {
    Uint8  meter;
    Uint32 on;
    Uint32 off;
    Uint32 press;
    Uint32 release;
} SX_INPUT_SYSTEM;

typedef struct {
    Uint16      size;
    Uint32      color;
    Sint32      loc;
    const char *str;
} SX_MENU_TEXT;

SX_INPUT_SYSTEM *sxInputGetSystem(void);
Sint32 sxSysGetScreenType(void);
Sint32 sxMenuCursor(Sint32 x, Sint32 y);
void sxMenuDraw(const void *text, Sint32 count);

/* one day of the tournament log: the date and four running totals */
typedef struct {
    Uint32 date;        /* day << 24 | month << 16 | year */
    Uint32 game[4];     /* GAME_A to GAME_D */
} SX_BOOK_LINE;

/* the log as kept in the flash: "SXABOOK", a checksum, the number of days, 800 days */
typedef struct {
    char   id[8];
    Uint32 sum;
    Uint32 unk_0c;
    Uint32 count;
    SX_BOOK_LINE line[800];
} SX_BOOK_LOG;

typedef struct {
    Uint8      *src[2];     /* the two copies */
    SX_BOOK_LOG *data;      /* a 16 KB copy in RAM */
    Sint32      side;       /* which copy was good, -1 for neither */
} SX_BOOK_CTX;


char *sxBookId = "SXABOOK";
#define LOCATION(x, y)  (((x) << 16) | (y))

const SX_MENU_TEXT sxBookLogText[] = {
    { 16, 0xFF00C000, LOCATION(1, 1), "TOURNAMENT P-TIMES" },
    { 8, 0xFFC0C0C0, LOCATION(1, 6), "DATE" },
    { 8, 0xFFC0C0C0, LOCATION(12, 6), "GAME_A GAME_B GAME_C GAME_D" },
    { 8, 0xFFC0C0C0, LOCATION(4, 27), "PUSH              SWITCH TO EXIT" },
    { 8, 0xFFC00000, LOCATION(9, 27), "SERVICE+TEST" },
    { 8, 0xFFC0C0C0, LOCATION(4, 28), " " },
};
const Sint32 sxBookLogTextCount = 6;
Sint32 sxBookLoaded = 0;
Sint32 sxBookTop = 0;

SX_BOOK_CTX sxBookCtx;
Uint8 sxBookUpState;
Uint8 sxBookUpCount;
Uint8 sxBookDownState;
Uint8 sxBookDownCount;

static void sxBookDraw(const SX_MENU_TEXT *text, Sint32 count);
void sxBookAlloc(SX_BOOK_CTX *ctx);
void sxBookLoad(SX_BOOK_CTX *ctx);
void sxBookFree(SX_BOOK_CTX *ctx);
Sint32 sxBookRead(Uint8 which, SX_BOOK_CTX *ctx);
Sint32 sxBookCheckId(SX_BOOK_LOG *log);
Uint32 sxBookSum(SX_BOOK_LOG *log);
Sint32 sxBookCheckSum(SX_BOOK_LOG *log);

/* key repeat: 1 on the press, then after 10 frames held, then every third frame */
Sint32 sxBookRepeat(Uint8 *state, Uint8 *count, SX_INPUT_SYSTEM *in, Uint32 mask)
{
    switch (*state) {
    case 0:
        if (in->press & mask) {
            *state = 1;
            *count = 0;
            return 1;
        }
        break;
    case 1:
        if (in->on & mask) {
            (*count)++;
            if (*count > 10) {
                *state = 2;
                return 1;
            }
        } else {
            *state = 0;
        }
        break;
    case 2:
        if (in->on & mask) {
            (*count)++;
            if (*count > 2) {
                *count = 0;
                return 1;
            }
        } else {
            *state = 0;
        }
        break;
    }
    return 0;
}

void sxBookPrintLine(SX_BOOK_LINE *line, Uint8 row)
{
    njPrintD(0x10000 | row, (Uint16)line->date, 4);
    njPrint(0x10000 | row, "%.4d/%.2d/%.2d %.6d %.6d %.6d %.6d", (Uint16)line->date,
            (Uint8)(line->date >> 16), (Uint8)(line->date >> 24),
            line->game[0], line->game[1], line->game[2], line->game[3]);
}

/* up to 16 days, newest at the bottom, each as the change from the day before */
void sxBookShowList(SX_BOOK_CTX *ctx, Sint32 top)
{
    Uint8 i;
    Sint32 n;
    Sint32 unused;
    SX_BOOK_LINE line;
    Uint8 blank;

    blank = 0;
    n = ctx->data->count;
    if (n < 16) {
        blank = 16 - n;
    }
    if (n >= 16) {
        n = 16;
    }
    top = ctx->data->count - top - 1;
    for (i = 0; i < n; i++) {
        line = ctx->data->line[top % 800];
        if (--top >= 0) {
            line.game[0] -= ctx->data->line[top % 800].game[0];
            line.game[1] -= ctx->data->line[top % 800].game[1];
            line.game[2] -= ctx->data->line[top % 800].game[2];
            line.game[3] -= ctx->data->line[top % 800].game[3];
        }
        sxBookPrintLine(&line, 23 - i - blank);
    }
}

/* the tournament log page: TEST and SERVICE scroll, both together leave */
Sint32 sxBookLogExec(void)
{
    Sint32 ret;
    SX_INPUT_SYSTEM *in;

    if (!sxBookLoaded) {
        sxBookAlloc(&sxBookCtx);
        sxBookLoad(&sxBookCtx);
        sxBookLoaded = 1;
    }
    njSetBackColor(0, 0, 0);
    sxBookDraw(sxBookLogText, sxBookLogTextCount);
    sxBookShowList(&sxBookCtx, sxBookTop);
    in = sxInputGetSystem();
    if (sxBookCtx.data->count > 16) {
        if (!(in->on & 0x4000) || !(in->on & 0x2000)) {
            if (sxBookRepeat(&sxBookUpState, &sxBookUpCount, in, 0x4000)) {
                sxBookTop--;
            }
            if (sxBookRepeat(&sxBookDownState, &sxBookDownCount, in, 0x2000)) {
                sxBookTop++;
            }
            if (sxBookTop < 0) {
                sxBookTop = 0;
            }
            if (sxBookTop + 16 >= 800) {
                sxBookTop = 783;
            }
            if (sxBookTop + 16 >= sxBookCtx.data->count) {
                sxBookTop = sxBookCtx.data->count - 16;
            }
        }
    }
    ret = 1;
    if ((in->release & 0x4000 && in->on & 0x2000) || (in->on & 0x4000 && in->release & 0x2000)) {
        sxBookFree(&sxBookCtx);
        ret = 0;
        sxBookLoaded = 0;
    }
    return ret;
}

static void sxBookDraw(const SX_MENU_TEXT *text, Sint32 count)
{
    Sint32 i;

    for (i = 0; i < count; i++) {
        njPrintSize(text[i].size * (Uint16)sxSysGetScreenType());
        njPrintColor(text[i].color);
        njPrintC(text[i].loc, text[i].str);
    }
}

void sxBookAlloc(SX_BOOK_CTX *ctx)
{
    ctx->src[0] = (Uint8 *)0xA0010000;
    ctx->src[1] = (Uint8 *)0xA001C000;
    ctx->data = syMalloc(0x4000);
}

void sxBookLoad(SX_BOOK_CTX *ctx)
{
    if (sxBookRead(0, ctx)) {
        ctx->side = 0;
    } else if (sxBookRead(1, ctx)) {
        ctx->side = 1;
    } else {
        ctx->side = -1;
    }
}

void sxBookFree(SX_BOOK_CTX *ctx)
{
    syFree(ctx->data);
}

/* copy one copy of the log into RAM; 1 if its id and checksum are good */
Sint32 sxBookRead(Uint8 which, SX_BOOK_CTX *ctx)
{
    SX_BOOK_LOG *buf;
    Uint32 i;
    Uint8 *src;
    Uint8 *dst;

    buf = ctx->data;
    dst = (Uint8 *)buf;
    src = ctx->src[which];
    for (i = 0; i < 0x4000; i++) {
        *dst++ = *src++;
    }
    if (sxBookCheckId(buf) == 1 && sxBookCheckSum(buf) == 1) {
        return 1;
    }
    return 0;
}

Sint32 sxBookCheckId(SX_BOOK_LOG *log)
{
    Uint32 i;

    for (i = 0; i < 7; i++) {
        if (log->id[i] != sxBookId[i]) {
            return 0;
        }
    }
    return 1;
}

/* the sum of the 16 KB with the checksum field taken as 0 */
Uint32 sxBookSum(SX_BOOK_LOG *log)
{
    Uint8 *p;
    Uint32 saved;
    Uint32 sum;
    Uint32 i;

    saved = 0;
    sum = 0;
    p = (Uint8 *)log;
    saved = log->sum;
    log->sum = 0;
    for (i = 0; i < 0x4000; i++) {
        sum += *p++;
    }
    log->sum = saved;
    return sum;
}

Sint32 sxBookCheckSum(SX_BOOK_LOG *log)
{
    if (log->sum != sxBookSum(log)) {
        return 0;
    }
    return 1;
}
