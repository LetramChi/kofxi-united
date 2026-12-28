/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* replays.c - see replays.h */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include "replays.h"

#define FOLDER REPLAY_FOLDER

static unsigned long crc32(const unsigned char *p, unsigned long n)
{
    unsigned long c = 0xFFFFFFFFUL;
    int k;
    while (n--) for (c ^= *p++, k = 0; k < 8; k++) c = c & 1 ? c >> 1 ^ 0xEDB88320UL : c >> 1;
    return c ^ 0xFFFFFFFFUL;
}
unsigned long replay_check(const void *p, unsigned long size) { return crc32(p, size - sizeof(unsigned long)) ^ 0x4B4F4658UL; }

static int newest(const void *a, const void *b) { return strcmp(((const REPLAY *)b)->file, ((const REPLAY *)a)->file); }

int replay_good(const REPLAY_HEAD *h) { return !memcmp(h->mark, REPLAY_MARK, 8) && h->format == REPLAY_FORMAT && h->frames && h->moves && h->moves <= h->frames && h->sums <= h->frames && h->kos <= 6 && h->frames < 36000; }

int replay_list(REPLAY *list, int most)
{
    static REPLAY_HEAD h;
    DIR *d = opendir(FOLDER);
    struct dirent *e;
    int n = 0;

    if (!d) return 0;
    while (n < most && (e = readdir(d))) {
        char path[80];
        const char *end = strrchr(e->d_name, '.');
        REPLAY *r = &list[n];
        FILE *f;
        if (!end || strcmp(end, ".kofr") || strlen(e->d_name) >= sizeof r->file) continue;
        snprintf(path, sizeof path, FOLDER "/%s", e->d_name);
        if (!(f = fopen(path, "rb"))) continue;
        if (fread(&h, sizeof h, 1, f) == 1 && replay_good(&h)) {
            strcpy(r->file, e->d_name);
            r->when = h.when[0] | (unsigned long long)h.when[1] << 32;
            r->frames = h.frames;
            r->winner = h.winner;
            r->people = h.people;
            memcpy(r->who, h.who, sizeof r->who);
            memcpy(r->version, h.version, sizeof r->version);
            r->version[sizeof r->version - 1] = 0;
            memset(r->set, 0, sizeof *r - ((char *)r->set - (char *)r));
            {
                union { NETI is; NETI_WAS was; } u;
                size_t got = !fseek(f, sizeof h + h.moves * sizeof(REPLAY_MOVE) + h.sums * sizeof(unsigned long), SEEK_SET) ? fread(&u, 1, sizeof u.is, f) : 0;
                int now = got == sizeof u.is && !memcmp(u.is.mark, "NET2", 4) && u.is.check == replay_check(&u.is, sizeof u.is);
                if (now || (got >= sizeof u.was && !memcmp(u.was.mark, "NETI", 4) && u.was.check == replay_check(&u.was, sizeof u.was))) {
                    memcpy(r->set, u.is.set, sizeof r->set);
                    r->match = u.is.match; r->number = u.is.number; r->first_to = u.is.first_to; r->won[0] = u.is.won[0]; r->won[1] = u.is.won[1]; r->me = u.is.me;
                    if (now) memcpy(r->name, u.is.name, sizeof r->name);
                    else memcpy(r->name[0], u.was.name[0], 15), memcpy(r->name[1], u.was.name[1], 15);
                    r->name[0][sizeof r->name[0] - 1] = r->name[1][sizeof r->name[1] - 1] = 0;
                }
            }
            n++;
        }
        fclose(f);
    }
    closedir(d);
    qsort(list, n, sizeof *list, newest);
    return n;
}
