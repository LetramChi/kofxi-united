/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* disc.c - the game's files. The first time they are taken from the player's disc image to a folder (data-ps2); from then on only the
 * folder is used. The game asks for its files by their place on the disc, which is in a table of its own: index.txt keeps the place of
 * each one, and what is read there comes from its file. The image can be read directly too, for the tests. */
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/stat.h>
#include <dirent.h>
#ifdef _WIN32
#include <windows.h>
#include <direct.h>
#define mkdir(a, b) _mkdir(a)
#else
#include <fcntl.h>
#include <unistd.h>
#endif
#include "port.h"
#include "window.h"

#define INDEX "index.txt"
#define GAME "SLPS_256.60"
#define GAME_CRC 0x61139BB3u                /* the one this port's C is */

typedef struct { u32 lsn, size; char *name; } PLACE;
static PLACE *places;
static int count, room;
static char folder[700];
static FILE *image;

static u32 word(const u8 *p) { return p[0] | p[1] << 8 | p[2] << 16 | (u32)p[3] << 24; }
static int seek(FILE *f, u64 at)
{
#ifdef _WIN32
    return !_fseeki64(f, at, SEEK_SET);
#else
    return !fseeko(f, at, SEEK_SET);
#endif
}
static int image_read(u32 lsn, u32 n, void *to)
{
    size_t got = seek(image, (u64)lsn * 2048) ? fread(to, 2048, n, image) : 0;

    if (got < n) memset((char *)to + got * 2048, 0, (n - got) * 2048);
    return got == n;
}

/* ---- the folder ---- */
static int by_place(const void *a, const void *b) { u32 x = ((const PLACE *)a)->lsn, y = ((const PLACE *)b)->lsn; return x < y ? -1 : x > y; }
static void add(u32 lsn, u32 size, const char *name)
{
    if (count == room) places = realloc(places, (room += 512) * sizeof *places);
    places[count].lsn = lsn, places[count].size = size, places[count++].name = strdup(name);
}
static void forget(void) { while (count) free(places[--count].name); }
static const char *path_of(const char *name)
{
    static char path[1000];
    snprintf(path, sizeof path, "%s/%s", folder, name);
    return path;
}
static u32 size_of(const char *name)        /* -1: it is not there */
{
#ifdef _WIN32
    WIN32_FILE_ATTRIBUTE_DATA d;
    return GetFileAttributesExA(path_of(name), GetFileExInfoStandard, &d) ? d.nFileSizeLow : ~0u;
#else                                       /* not stat(): its structure is not the same with the console's way of laying them out */
    int f = open(path_of(name), O_RDONLY);
    u32 size = f < 0 ? ~0u : (u32)lseek(f, 0, SEEK_END);
    if (f >= 0) close(f);
    return size;
#endif
}

/* 1: the folder has it all */
int disc_folder(const char *path)
{
    FILE *f;
    char name[300];
    u32 lsn, size;
    int i, all = -1;

    snprintf(folder, sizeof folder, "%s", path);
    forget();
    if (!(f = fopen(path_of(INDEX), "r"))) return 0;
    if (fscanf(f, "%d files%*[^\n]", &all) == 1) while (fscanf(f, "%u %u %299[^\r\n]", &lsn, &size, name) == 3) add(lsn, size, name);
    fclose(f);
    for (i = 0; i < count; i++) if (size_of(places[i].name) != places[i].size) { port_log("%s: missing or incomplete\n", path_of(places[i].name)); break; }
    if (count != all || i < count) return forget(), 0;
    qsort(places, count, sizeof *places, by_place);
    return 1;
}

static FILE *file_of(int i)                 /* the last ones stay open: the music's is asked for all the time */
{
    static struct { int i; FILE *f; u32 used; } last[8];
    static u32 now;
    int k, old = 0;

    for (k = 0; k < 8; k++) {
        if (last[k].f && last[k].i == i) return last[k].used = ++now, last[k].f;
        if (last[k].used < last[old].used) old = k;
    }
    if (last[old].f) fclose(last[old].f);
    last[old].i = i, last[old].used = ++now;
    if (!(last[old].f = fopen(path_of(places[i].name), "rb"))) port_fail("%s cannot be read any more.", path_of(places[i].name));
    return last[old].f;
}

static int disc_reads(u32 lsn, u32 n, void *to)
{
    if (image) return image_read(lsn, n, to), 1;
    while (n) {
        int a = 0, b = count;
        u32 in, sectors, part, bytes, got;
        FILE *f;

        while (b - a > 1) if (places[(a + b) / 2].lsn <= lsn) a = (a + b) / 2; else b = (a + b) / 2;
        in = lsn - places[a].lsn, sectors = (places[a].size + 2047) / 2048;
        if (lsn < places[a].lsn || in >= sectors) {
            port_log("the disc's sector %u is in no file of the folder\n", lsn);
            memset(to, 0, n * 2048);
            return 1;
        }
        part = sectors - in < n ? sectors - in : n, bytes = places[a].size - in * 2048;
        if (bytes > part * 2048) bytes = part * 2048;
        f = file_of(a);
        got = seek(f, (u64)in * 2048) ? fread(to, 1, bytes, f) : 0;
        if (got < bytes) port_log("%s: %u of %u bytes\n", places[a].name, got, bytes);
        memset((char *)to + got, 0, part * 2048 - got);
        to = (char *)to + part * 2048, lsn += part, n -= part;
    }
    return 1;
}
double port_files_ms;
static int disc_original(u32 lsn, u32 n, void *to)
{
    double from = window_clock();
    int r = disc_reads(lsn, n, to);
    port_files_ms += window_clock() - from;
    return r;
}

int disc_as_it_was(unsigned long lsn, unsigned long n, void *to) { return disc_original(lsn, n, to); }
int disc_place(const char *name, unsigned long *lsn, unsigned long *size)
{
    int i;

    for (i = 0; i < count; i++) if (!strcasecmp(places[i].name, name)) return *lsn = places[i].lsn, *size = places[i].size, 1;
    return 0;
}

/* ---- what a patch changes: pieces of the disc, that go over it (language.c makes them) ---- */
static struct { u32 lsn, n; u8 *what; } *over;
static int overs;

void disc_over(u32 lsn, u32 n, u8 *what)
{
    over = realloc(over, (overs + 1) * sizeof *over);
    over[overs].lsn = lsn, over[overs].n = n, over[overs++].what = what;
}

int disc_read(u32 lsn, u32 n, void *to)
{
    int i, whole = 0;

    for (i = 0; i < overs && !whole; i++) whole = lsn >= over[i].lsn && lsn + n <= over[i].lsn + over[i].n;
    if (!whole) disc_original(lsn, n, to);
    for (i = 0; i < overs; i++) {
        u32 a = over[i].lsn > lsn ? over[i].lsn : lsn, b = over[i].lsn + over[i].n < lsn + n ? over[i].lsn + over[i].n : lsn + n;
        if (a < b) memcpy((u8 *)to + (a - lsn) * 2048, over[i].what + (a - over[i].lsn) * 2048, (b - a) * 2048);
    }
    return 1;
}

/* 0: sector `lsn` is in no file; 2: in one that the game reads; 1: in another, as its program */
int disc_has(u32 lsn)
{
    int a = 0, b = count;

    while (b - a > 1) if (places[(a + b) / 2].lsn <= lsn) a = (a + b) / 2; else b = (a + b) / 2;
    if (!count || lsn < places[a].lsn || lsn - places[a].lsn >= (places[a].size + 2047) / 2048) return 0;
    return strncmp(places[a].name, "DATA/", 5) ? 1 : 2;
}

const char *disc_path(const char *name) { return path_of(name); }

/* a file by its whole name, "\DATA\PACK\PS.GRC;1", with ";1" or without */
int disc_find(const char *name, u32 *lsn, u32 *size)
{
    int i;

    while (*name == '\\' || *name == '/') name++;
    for (i = 0; i < count; i++) {
        const char *a = name, *b = places[i].name;
        for (; *b && (*a == *b || ((*a == '\\' || *a == '/') && *b == '/') || (*a >= 'a' && *a <= 'z' && *a - 32 == *b)); a++, b++) {}
        if (*b || (*a && *a != ';')) continue;
        *lsn = places[i].lsn, *size = places[i].size;
        return 1;
    }
    return 0;
}

/* ---- the image ---- */
static void walk(u32 lsn, u32 size, const char *in, int deep)
{
    u8 *d = malloc((size + 2047) / 2048 * 2048);
    u32 at = 0;

    image_read(lsn, (size + 2047) / 2048, d);
    while (d && at < size) {
        const u8 *e = d + at;
        char name[300];
        int n;
        if (!e[0]) { at = (at / 2048 + 1) * 2048; continue; }
        at += e[0], n = e[32];
        if (at > size || n + 33 > e[0]) break;
        if (n == 1 && e[33] < 2) continue;                  /* itself and the one above */
        if (n > 2 && e[33 + n - 2] == ';') n -= 2;
        if (strlen(in) + n + 2 > sizeof name) continue;
        sprintf(name, "%s%.*s", in, n, e + 33);
        if (strstr(name, "..") || strpbrk(name, ":\\")) continue;
        if (e[25] & 2) { if (deep < 8) strcat(name, "/"), walk(word(e + 2), word(e + 10), name, deep + 1); }
        else add(word(e + 2), word(e + 10), name);
    }
    free(d);
}

/* 1: it is the game's disc; its files are known and it is what is read */
int disc_open(const char *path)
{
    static u8 s[2048];
    u32 a, b;

    if (image) fclose(image);
    forget();
    if (!(image = fopen(path, "rb"))) return 0;
    image_read(16, 1, s);
    if (!memcmp(s + 1, "CD001", 5)) walk(word(s + 156 + 2), word(s + 156 + 10), "", 0);
    if (disc_find(GAME, &a, &b)) return 1;
    fclose(image), image = 0;
    forget();
    return 0;
}

static u32 crc(const u8 *p, u32 n)
{
    u32 c = ~0u, k;
    while (n--) for (c ^= *p++, k = 8; k--;) c = c >> 1 ^ (c & 1 ? 0xEDB88320u : 0);
    return ~c;
}
int disc_good(const char *path)
{
    u32 lsn, size, c;
    u8 *game;

    if (!disc_open(path) || !disc_find(GAME, &lsn, &size) || !(game = malloc(size + 2048))) return 0;
    c = image_read(lsn, (size + 2047) / 2048, game) ? crc(game, size) : 0;
    free(game);
    if (c != GAME_CRC) fclose(image), image = 0, forget();
    return c == GAME_CRC;
}
/* next to the program, or in the folders where the arcade's set may be too */
int disc_near(char *path, int size)
{
    static const char *const where[] = { ".", "roms", "rom" };
    struct dirent *e;
    int i, bad = 0;
    DIR *d;

    for (i = 0; i < 3; i++) {
        if (!(d = opendir(where[i]))) continue;
        while ((e = readdir(d))) {
            int n = strlen(e->d_name);
            if (n < 5 || strcasecmp(e->d_name + n - 4, ".iso")) continue;
            snprintf(path, size, i ? "%s/%s" : "%.0s%s", where[i], e->d_name);
            if (disc_good(path)) return closedir(d), 1;
            port_log("%s: not the disc that is needed\n", path), bad = -1;
        }
        closedir(d);
    }
    return bad;
}
/* the rest is Sony's network programs, the console's modules and two files of zeros that are half of the disc */
static int needed(const char *name) { return !strncmp(name, "DATA/", 5) || !strncmp(name, "CNF/", 4) || !strcmp(name, GAME); }

/* the files the game needs, from the image that is open to the folder. What an earlier try left whole is not done again. 0: it is all
 * there; otherwise, what to tell the player ("" when it was the player who stopped it) */
const char *disc_take(const char *path, int (*progress)(int percent))
{
    static char wrong[1400];
    const u32 most = 512;                   /* sectors: a megabyte */
    u8 *some = malloc(most * 2048);
    u64 all = 0, done = 0;
    u32 lsn, size;
    int i, n = 0, last = -1;
    FILE *f;

    snprintf(folder, sizeof folder, "%s", path);
    disc_find(GAME, &lsn, &size);
    {
        u8 *game = malloc(size + 2048);
        u32 c;
        int good = image_read(lsn, (size + 2047) / 2048, game);
        c = crc(game, size);
        free(game);
        if (!good) return "The disc image is not complete.";
        if (c != GAME_CRC) return "This disc image is of another edition of the game, or it has been modified.\nThe original one is needed: The King of Fighters XI, PlayStation 2, Japan, SLPS-25660.";
    }
    for (i = 0; i < count; i++) if (needed(places[i].name)) all += places[i].size, n++;
    mkdir(folder, 0755);
    remove(path_of(INDEX));
#ifdef _WIN32
    {
        ULARGE_INTEGER free_there;
        u64 have = 0;
        for (i = 0; i < count; i++) if (needed(places[i].name) && size_of(places[i].name) == places[i].size) have += places[i].size;
        if (GetDiskFreeSpaceExA(folder, &free_there, 0, 0) && free_there.QuadPart < all - have + (16 << 20))
            return snprintf(wrong, sizeof wrong, "The game's files need %u MB, and there is not that much room where the program is.", (u32)((all - have) >> 20) + 16), wrong;
    }
#endif
    for (i = 0; i < count; i++) {
        PLACE *p = &places[i];
        u32 at;
        char *slash;

        if (!needed(p->name)) continue;
        if (size_of(p->name) == p->size) { done += p->size; continue; }
        for (slash = p->name; (slash = strchr(slash, '/')); slash++) *slash = 0, mkdir(path_of(p->name), 0755), *slash = '/';
        if (!(f = fopen(path_of(p->name), "wb"))) return snprintf(wrong, sizeof wrong, "%s cannot be written: %s.\nPut the program in a folder of yours, not in Program Files.", path_of(p->name), strerror(errno)), wrong;
        for (at = 0; at < p->size;) {
            u32 bytes = p->size - at < most * 2048 ? p->size - at : most * 2048;
            int good = image_read(p->lsn + at / 2048, (bytes + 2047) / 2048, some);
            if (!good) return fclose(f), remove(path_of(p->name)), "The disc image is not complete.";
            if (fwrite(some, 1, bytes, f) != bytes) return snprintf(wrong, sizeof wrong, "%s cannot be written: %s.", path_of(p->name), strerror(errno)), fclose(f), remove(path_of(p->name)), wrong;
            at += bytes, done += bytes;
            if ((int)(done * 100 / all) != last && !progress(last = done * 100 / all)) return fclose(f), at < p->size ? remove(path_of(p->name)) : 0, "";
        }
        if (fclose(f)) return snprintf(wrong, sizeof wrong, "%s cannot be written.", path_of(p->name)), remove(path_of(p->name)), wrong;
    }
    free(some);
    if (!(f = fopen(path_of(INDEX), "w"))) return "The folder of the game's files cannot be written.";
    fprintf(f, "%d files: place on the disc, size, name\n", n);
    for (i = 0; i < count; i++) if (needed(places[i].name)) fprintf(f, "%u %u %s\n", places[i].lsn, places[i].size, places[i].name);
    fclose(f);
    fclose(image), image = 0;
    return disc_folder(path) ? 0 : "The game's files were not left complete. Try again.";
}
