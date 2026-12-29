/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* ini.c - kofxi.ini is of both versions of the game: what is common (training, controls, video, sound) in sections with no more name, and the
 * rest in those that begin with ps2_ or atomiswave_. Each version writes what it knows, and what it does not is left as it was. */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"

#define KOFXI_INI "kofxi.ini"
typedef struct { char *section, *name, *line; int title, done; } LINE;
typedef struct { LINE *l; int n; } LINES;

static char *copy(const char *s, int n) { char *t = malloc(n + 1); memcpy(t, s, n), t[n] = 0; return t; }
static int same(const char *a, const char *b)
{
    while (*a && tolower((u8)*a) == tolower((u8)*b)) a++, b++;
    return !*a && !*b;
}
static LINES lines_of(const char *file)
{
    LINES r = { 0, 0 };
    char s[1200];
    char *section = copy("", 0);
    FILE *f = fopen(file, "r");

    if (!f) return r;
    while (fgets(s, sizeof s, f)) {
        char *a = s, *e = s + strlen(s), *v;
        LINE l = { 0 };
        while (*a == ' ' || *a == '\t') a++;
        while (e > a && strchr(" \t\r\n", e[-1])) *--e = 0;
        if (*a == '[' && (v = strchr(a, ']'))) section = copy(a + 1, v - a - 1), l.title = 1;
        else if (*a && *a != ';' && *a != '#' && (v = strchr(a, '='))) {
            while (v > a && strchr(" \t", v[-1])) v--;
            l.name = copy(a, v - a);
        }
        else if (!*a) continue;
        l.section = section, l.line = copy(a, e - a);
        r.l = realloc(r.l, (r.n + 1) * sizeof *r.l), r.l[r.n++] = l;
    }
    fclose(f);
    return r;
}

/* what is of that section in the old one and nobody has written now */
static void rest(FILE *f, LINES *old, const char *section)
{
    int i;

    for (i = 0; i < old->n; i++) if (!old->l[i].done && old->l[i].name && same(old->l[i].section, section)) {
        fprintf(f, "%s\n", old->l[i].line), old->l[i].done = 1;
    }
}

/* what is of both now was of each one, in these */
static int own_game(const char *section) { return same(section, "ps2_game") || same(section, "atomiswave_game") || same(section, "atomiswave_board"); }

/* `mine`: a file with the options of the one that writes. It goes into kofxi.ini, and is not there after */
int ini_save(const char *mine)
{
    LINES a = lines_of(mine), old = lines_of(KOFXI_INI);
    FILE *f = fopen(KOFXI_INI, "w");
    const char *now = 0;
    int i, k;

    if (!f) return remove(mine), 0;
    fprintf(f, "; The King of Fighters XI - the options, also in the game's menu (F1)\n");
    for (i = 0; i < a.n; i++) if (a.l[i].name) for (k = 0; k < old.n; k++)
        if (old.l[k].name && same(old.l[k].name, a.l[i].name) && (same(old.l[k].section, a.l[i].section) || (same(a.l[i].section, "both_games") && own_game(old.l[k].section))
            || (same(a.l[i].section, "controls") && same(old.l[k].section, "ps2_game")))) old.l[k].done = 1;        /* the last: moved from GAME to CONTROLS */
    for (k = 0; k < old.n; k++) if (same(old.l[k].section, "dummy") || same(old.l[k].section, "practice")) old.l[k].done = 1;       /* they were of the menu: now PRACTICE has its own pages */
    for (k = 0; k < old.n; k++) if (old.l[k].name && same(old.l[k].name, "atomiswave_resolution")) old.l[k].done = 1;       /* it was of one: now RESOLUTION is of both */
    for (i = 0; i < a.n; i++) {
        if (a.l[i].title) {
            if (now) rest(f, &old, now);
            fprintf(f, "\n%s\n", a.l[i].line), now = a.l[i].section;
        }
        else if (a.l[i].name) fprintf(f, "%s\n", a.l[i].line);
    }
    if (now) rest(f, &old, now);
    for (i = 0; i < old.n; i++) if (!old.l[i].done && old.l[i].name) fprintf(f, "\n[%s]\n", old.l[i].section), rest(f, &old, old.l[i].section);
    fclose(f);
    return remove(mine), 1;
}

/* a file of when each version had its own: its sections with their names of now, and into kofxi.ini */
void ini_before(const char *file, const char *prefix)
{
    static const char *const own[] = { "game", "board", "replays", "system" };
    LINES a = lines_of(file);
    FILE *f;
    int i, k, old = 0;

    for (i = 0; i < a.n; i++) for (k = 0; k < 4 && a.l[i].title; k++) if (same(a.l[i].section, own[k])) old = 1;
    if (!old || !(f = fopen("kofxi.new", "w"))) return;
    for (i = 0; i < a.n; i++) {
        const char *before = "";
        if (a.l[i].title) {
            for (k = 0; k < 4; k++) if (same(a.l[i].section, own[k])) before = prefix;
            fprintf(f, "[%s%s]\n", before, a.l[i].section);
        } else if (a.l[i].name && !same(a.l[i].section, "files") && !(prefix[0] == 'a' && same(a.l[i].name, "resolution")))
            fprintf(f, "%s\n", a.l[i].line);
    }
    fclose(f), remove(file);
    ini_save("kofxi.new");
    port_log("the options of %s are in kofxi.ini\n", file);
}
