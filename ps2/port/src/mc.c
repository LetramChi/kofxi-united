/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* mc.c - the memory card (Sony's libmc): the folder "saves/ps2", next to the program; the first place only. Every order is
 * done at once, and sceMcSync gives its result. */
#include <dirent.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include "port.h"
#include "point.h"
#ifdef _WIN32
#include <direct.h>
#define mkdir(a, b) _mkdir(a)
#endif

#define ROOT "saves/ps2"
static int result, order;
static char here[200];                      /* the folder of the card we are in, "" the first */
static FILE *open_file[4];

static int name(char *o, unsigned n, const char *s)     /* a name of the card as one of the PC; 0: not one we take */
{
    if (strstr(s, "..") || strchr(s, '\\') || strchr(s, ':')) return 0;
    if (*s == '/') snprintf(o, n, ROOT "%s", s); else snprintf(o, n, ROOT "%s/%s", here, s);
    while (*o && o[strlen(o) - 1] == '/') o[strlen(o) - 1] = 0;
    return 1;
}
static int done(int what, int r) { order = what, result = r; return 0; }

int func_0011E200(void) { mkdir(ROOT, 0755); return 0; }                    /* sceMcInit */
int sceMcSync(int mode, int *cmd, int *r)
{
    if (!order) return -1;
    if (cmd) *cmd = order;
    if (r) *r = result;
    order = 0;
    return 1;
}
int sceMcGetInfo(int port, int slot, int *type, int *clusters, int *format)
{
    if (type) *type = port ? 0 : 2;
    if (clusters) *clusters = port ? 0 : 7900;
    if (format) *format = !port;
    return done(1, port ? -10 : 0);
}
int sceMcFormat(int port, int slot) { return done(16, 0); }                 /* nothing is ever deleted */
int sceMcMkdir(int port, int slot, const char *s)
{
    char p[300];
    struct stat st;

    if (!name(p, sizeof p, s)) return done(11, -4);
    return done(11, !stat(p, &st) ? -4 : mkdir(p, 0755) ? -5 : 0);
}
int sceMcChdir(int port, int slot, const char *s, char *was)
{
    char p[300];
    struct stat st;

    if (was) strcpy(was, *here ? here : "/");
    if (!name(p, sizeof p, s) || stat(p, &st) || !S_ISDIR(st.st_mode)) return done(12, -4);
    snprintf(here, sizeof here, "%s", p + strlen(ROOT));
    return done(12, 0);
}
int sceMcOpen(int port, int slot, const char *s, int mode)
{
    char p[300];
    int i;

    for (i = 0; i < 4 && open_file[i]; i++) {}
    if (i == 4) return done(2, -7);
    if (!name(p, sizeof p, s)) return done(2, -4);
    if (mode & 2) {
        if (!(open_file[i] = fopen(p, "r+b")) && mode & 0x200) open_file[i] = fopen(p, "w+b");
    } else open_file[i] = fopen(p, "rb");
    return done(2, open_file[i] ? i : -4);
}
int sceMcClose(int f)
{
    if (f < 0 || f > 3 || !open_file[f]) return done(3, -4);
    fclose(open_file[f]), open_file[f] = 0;
    return done(3, 0);
}
int sceMcRead(int f, void *to, int n)
{
    if (f < 0 || f > 3 || !open_file[f]) return done(5, -4);
    return done(5, fread(to, 1, n, open_file[f]));
}
int sceMcWrite(int f, const void *from, int n)
{
    if (f < 0 || f > 3 || !open_file[f]) return done(6, -4);
    return done(6, fwrite(from, 1, n, open_file[f]) == (unsigned)n ? n : -3);
}

typedef struct { u8 made[8], changed[8]; u32 size; u16 attr, r1; u32 r2[2]; char name[32]; } ENTRY;
int sceMcGetDir(int port, int slot, const char *s, unsigned mode, int most, ENTRY *t)
{
    char p[300], full[600], *want;
    struct dirent *e;
    struct stat st;
    DIR *d;
    int n = 0;

    if (!name(p, sizeof p, s) || !(want = strrchr(p, '/'))) return done(13, -4);
    *want++ = 0;
    if (!(d = opendir(p))) return done(13, -4);
    while ((e = readdir(d)) && (most < 0 || n < most)) {
        unsigned k = strcspn(want, "*?");
        if (want[k] ? strncmp(e->d_name, want, k) : strcmp(e->d_name, want)) continue;
        if (e->d_name[0] == '.') continue;
        snprintf(full, sizeof full, "%s/%s", p, e->d_name);
        if (stat(full, &st)) continue;
        if (t) {
            memset(&t[n], 0, sizeof *t);
            t[n].size = S_ISDIR(st.st_mode) ? 0 : st.st_size;
            t[n].attr = S_ISDIR(st.st_mode) ? 0x8427 : 0x8497;
            snprintf(t[n].name, 32, "%s", e->d_name);
        }
        n++;
    }
    closedir(d);
    return done(13, n);
}

void mc_state(PART *part) { part(&result, sizeof result), part(&order, sizeof order), part(here, sizeof here); }
int mc_open(void) { return open_file[0] || open_file[1] || open_file[2] || open_file[3]; }
