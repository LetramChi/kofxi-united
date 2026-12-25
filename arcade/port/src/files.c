/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* files.c - the cartridge's files (gdFs*, ADXF_*), read from the folder cart.c fills. A
 * read is over when the call returns: the game asks for the state and finds it finished. */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <dirent.h>
#include <pthread.h>
#include "system.h"
#include "united.h"
#include "window.h"
#include "report.h"
#include "point.h"

#define SECTOR 2048

const char *port_data = FOLDER_DATA;

typedef struct {
    FILE *f;
    const unsigned char *mem;           /* or it is one of those kept in memory */
    long at;
    long size;
    long stat;
} FILEH;

/* the game closes some files twice, and asks about closed ones: the handles are never freed */
static FILEH files[32];
#define OPEN(h) ((h) && ((h)->f || (h)->mem))

/* the cartridge's directory does not tell capitals from small letters: the names in the folder are
 * read once and looked up without them. Those of the folder "guest" (guest.c) go first, so they are taken before the
 * cartridge's; without its characters they are passed over */
static char **names;
static int name_count, guest_count;
#define FOLDER(i) ((i) < guest_count ? FOLDER_GUEST : port_data)

static void read_folder(DIR *d)
{
    struct dirent *e;

    while ((e = readdir(d)) != 0) {
        if (!strcmp(e->d_name, "guest")) continue;      /* a folder: united.h */
        if ((name_count & 255) == 0) names = realloc(names, (name_count + 256) * sizeof *names);
        names[name_count++] = strdup(e->d_name);
    }
    closedir(d);
}

static void read_names(void)
{
    DIR *d;

    if ((d = opendir(FOLDER_GUEST))) read_folder(d);
    guest_count = name_count;
    d = opendir(port_data);
    if (!d) {
        fprintf(stderr, "cannot open the data folder: %s\n", port_data);
        window_error("The data folder is missing: it goes next to kofxi.exe.");
        exit(1);
    }
    read_folder(d);
}

/* ---- the voices, in memory ----
 * In a fight the game reads nothing but the long voices and the music (ADX), at the moment they start, and waits for
 * them: the first time, with the PC's antivirus looking at the file, that can be several frames. So a thread keeps
 * the small ones, 6 MB, from the start, and goes once over the music, for the system to have it at hand. And then over all
 * the rest: a picture that the antivirus had not seen took 0.3 s in an ending, and the music, that had just begun, stopped. */
#define SMALL 400000
typedef struct { unsigned char *data; long size; } KEPT;
static KEPT *kept;                      /* by the number of the name */

static volatile int enough;             /* it has to end now */

static void *keep(void *unused)
{
    static unsigned char skipped[65536];
    int i, pass;

    for (pass = 0; pass < 3; pass++) for (i = 0; i < name_count && !enough; i++) {
        char path[512];
        unsigned char *p;
        long n;
        FILE *f;

        if (!strncasecmp(names[i], "ADX", 3) != (pass < 2)) continue;
        if (*names[i] == '.') continue;
        snprintf(path, sizeof path, "%s/%s", FOLDER(i), names[i]);
        if (!(f = fopen(path, "rb"))) continue;
        fseek(f, 0, SEEK_END);
        n = ftell(f);
        rewind(f);
        if (pass == 2 || (pass && n > SMALL)) while (!enough && fread(skipped, 1, sizeof skipped, f) > 0) window_rest();
        if (!pass && n > 0 && n <= SMALL && (p = malloc(n))) {
            if (fread(p, 1, n, f) == (size_t)n) {
                kept[i].size = n;
                __atomic_store_n(&kept[i].data, p, __ATOMIC_RELEASE);
            } else free(p);
        }
        fclose(f);
    }
    return 0;
}

static pthread_t keeper;
static int keeping;

void files_keep(void)
{
    if (!names) read_names();
    if ((kept = calloc(name_count + 1, sizeof *kept))) keeping = !pthread_create(&keeper, 0, keep, 0);
}

/* The folder "guest" has just been made. What was kept is not let go: a voice may be sounding, and it is once at most */
void files_again(void)
{
    if (!names) return;
    enough = 1;
    if (keeping) pthread_join(keeper, 0);
    keeping = enough = 0;
    names = 0;
    kept = 0;
    name_count = 0;
    files_keep();
}

static FILE *open_any_case(const char *name, KEPT *mem)
{
    char path[512];
    int i;

    if (!names) read_names();
    while (*name == '\\' || *name == '/') name++;
    for (i = port_ps2() ? 0 : guest_count; i < name_count; i++) {
        if (!strcasecmp(names[i], name)) {
            if (kept && (mem->data = __atomic_load_n(&kept[i].data, __ATOMIC_ACQUIRE))) {
                mem->size = kept[i].size;
                return 0;
            }
            snprintf(path, sizeof path, "%s/%s", FOLDER(i), names[i]);
            return fopen(path, "rb");
        }
    }
    report_missing(name);
    return 0;
}

void *gdFsOpen(const char *name, void *dir)
{
    double from = report_clock();
    KEPT mem = { 0, 0 };
    FILE *f = open_any_case(name, &mem);
    FILEH *h;

    if (!f && !mem.data) return 0;
    for (h = files; h < files + 32 && OPEN(h); h++) {}
    if (h == files + 32) {
        if (f) fclose(f);
        return 0;
    }
    h->f = f;
    h->mem = mem.data;
    h->at = 0;
    h->stat = 1;
    if (h->mem) { h->size = mem.size; return h; }
    fseek(f, 0, SEEK_END);
    h->size = ftell(f);
    rewind(f);
    report_file(name, from);
    return h;
}

long gdFsClose(FILEH *h)
{
    if (!OPEN(h)) return -10;
    if (h->f) fclose(h->f);
    h->f = 0;
    h->mem = 0;
    return 0;
}

/* whole sectors, the last one filled with zeros */
long gdFsRead(FILEH *h, long n, void *buf)
{
    size_t got;
    double from = report_clock();

    if (!OPEN(h)) return -10;
    if (h->mem) {
        got = h->size - h->at < n * SECTOR ? (h->size > h->at ? h->size - h->at : 0) : n * SECTOR;
        memcpy(buf, h->mem + h->at, got);
        memset((char *)buf + got, 0, n * SECTOR - got);
        h->at = (h->at + got + SECTOR - 1) & -SECTOR;
        return 0;
    }
    got = fread(buf, 1, n * SECTOR, h->f);
    memset((char *)buf + got, 0, n * SECTOR - got);
    fseek(h->f, (ftell(h->f) + SECTOR - 1) & -SECTOR, SEEK_SET);
    report_file(0, from);
    return 0;
}

long gdFsReqRd32(FILEH *h, long n, void *buf) { return gdFsRead(h, n, buf) ? 0 : n; }
long gdFsSeek(FILEH *h, long n, long from)
{
    if (!OPEN(h)) return -10;
    if (h->f) return fseek(h->f, n * SECTOR, from);
    h->at = n * SECTOR + (from == SEEK_CUR ? h->at : from == SEEK_END ? h->size : 0);
    return 0;
}
long gdFsTell(FILEH *h) { return !OPEN(h) ? 0 : ((h->f ? ftell(h->f) : h->at) + SECTOR - 1) / SECTOR; }
long gdFsGetStat(FILEH *h) { return OPEN(h) ? h->stat : 5; }
long gdFsGetDrvStat(void) { return 2; }
long gdFsIsTrayOpen(void) { return 0; }

long gdFsGetFileSize(FILEH *h, long *bytes)
{
    if (!OPEN(h)) return 0;
    *bytes = h->size;
    return 1;
}

/* { place, size }: the flag that follows is left alone, because who calls has no room for it */
long gdFsGetDirInfo(const char *name, long *info)
{
    FILEH *h = gdFsOpen(name, 0);

    if (!h) return -8;
    info[0] = 0;
    info[1] = h->size;
    gdFsClose(h);
    return 0;
}

int files_open(void)
{
    int i;
    for (i = 0; i < 32; i++) if (OPEN(&files[i])) return 1;
    return 0;
}

void files_restart(void)
{
    int i;
    for (i = 0; i < 32; i++) gdFsClose(&files[i]);
}

/* CRI's files */
void *ADXF_Open(const char *name, void *attr) { return gdFsOpen(name, 0); }
void ADXF_Close(FILEH *h) { gdFsClose(h); }
long ADXF_GetFsizeSct(FILEH *h) { return OPEN(h) ? (h->size + SECTOR - 1) / SECTOR : 0; }
long ADXF_GetStat(FILEH *h) { return 3; }       /* read to the end */
long ADXF_ReadNw32(FILEH *h, long n, void *buf) { gdFsRead(h, n, buf); return n; }
