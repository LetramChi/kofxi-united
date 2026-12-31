/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* ini.c - kofxi.ini is of both versions of the game: what is common (training, controls, video, sound) in sections with no more name, and the
 * rest in those that begin with ps2_ or atomiswave_. Each version writes what it knows, and what it does not is left as it was.
 *
 * It is written in a thread (later.c). Who writes puts it in memory (ini_new, ini_put) and leaves it here (ini_keep); who reads kofxi.ini waits first for what is on its way (ini_wait). */
#ifdef _WIN32
#include <windows.h>
#undef same
#endif
#include <ctype.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "later.h"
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
static char *all_of(const char *file)           /* what it has, or 0 */
{
    FILE *f = fopen(file, "r");
    char *s = 0;
    int n = 0, got;

    if (!f) return 0;
    do s = realloc(s, n + 8193), got = fread(s + n, 1, 8192, f), n += got; while (got);
    fclose(f), s[n] = 0;
    return s;
}
static LINES lines_from(const char *text)
{
    LINES r = { 0, 0 };
    char s[1200];
    char *section = copy("", 0);

    while (text && *text) {
        int size = strcspn(text, "\n"), most = size < (int)sizeof s ? size : (int)sizeof s - 1;
        memcpy(s, text, most), s[most] = 0, text += size + (text[size] == '\n');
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
    return r;
}
static LINES lines_of(const char *file) { char *s = all_of(file); LINES r = lines_from(s); free(s); return r; }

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

/* what one has written goes into kofxi.ini. In another file first, that takes its place when it is whole: the program may end in the middle */
static void goes_in(const char *text)
{
    LINES a = lines_from(text), old = lines_of(KOFXI_INI);
    const char *now = 0, *in = KOFXI_INI ".tmp";
    FILE *f = fopen(in, "w");
    int i, k;

    if (!f && !(f = fopen(in = KOFXI_INI, "w"))) return;
    fprintf(f, "; The King of Fighters XI - the options, also in the game's menu (F1)\n");
    for (i = 0; i < a.n; i++) if (a.l[i].name) for (k = 0; k < old.n; k++)
        if (old.l[k].name && same(old.l[k].name, a.l[i].name) && (same(old.l[k].section, a.l[i].section) || (same(a.l[i].section, "both_games") && own_game(old.l[k].section))
            || (same(a.l[i].section, "controls") && same(old.l[k].section, "ps2_game")))) old.l[k].done = 1;        /* the last: moved from GAME to CONTROLS */
    for (k = 0; k < old.n; k++) if (same(old.l[k].section, "dummy") || same(old.l[k].section, "practice")) old.l[k].done = 1;       /* they were of the menu: now PRACTICE has its own pages */
    for (i = 0; i < a.n && !(a.l[i].name && same(a.l[i].section, "player1_buttons")); i++) {}
    if (i < a.n) for (k = 0; k < old.n; k++) if (same(old.l[k].section, "atomiswave_player1_buttons") || same(old.l[k].section, "atomiswave_player2_buttons")) old.l[k].done = 1;    /* now they are of both */
    for (k = 0; k < old.n; k++) if (old.l[k].name && same(old.l[k].name, "coin")) old.l[k].done = 1;       /* select, now */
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
    if (in == (const char *)KOFXI_INI) return;
#ifdef _WIN32
    for (i = 0; i < 20 && !MoveFileExA(in, KOFXI_INI, MOVEFILE_REPLACE_EXISTING); i++) Sleep(25);      /* somebody is looking at it */
#else
    i = rename(in, KOFXI_INI) ? 20 : 0;
#endif
    if (i == 20) {                              /* it does not let: over the one there is */
        char *s = all_of(in);
        if (s && (f = fopen(KOFXI_INI, "w"))) fputs(s, f), fclose(f);
        free(s), remove(in);
    }
}

struct INI { char *s; int n, room; };
static void writes(void *with) { INI *t = with; if (t->s) goes_in(t->s); free(t->s), free(t); }

INI *ini_new(void) { return calloc(1, sizeof(INI)); }
void ini_put(INI *t, const char *format, ...)
{
    char s[1400];
    va_list a;
    int n;

    va_start(a, format), n = vsnprintf(s, sizeof s, format, a), va_end(a);
    if (n < 0) return;
    if (n >= (int)sizeof s) n = sizeof s - 1;
    if (t->n + n >= t->room) t->s = realloc(t->s, t->room = (t->n + n + 1) * 2);
    memcpy(t->s + t->n, s, n + 1), t->n += n;
}
void ini_keep(INI *t) { later_do(writes, t); }
void ini_wait(void) { later_wait(); }

/* all of it in one text: the arcade version's */
int ini_save(const char *text)
{
    INI *t = ini_new();

    t->s = copy(text, strlen(text)), t->n = strlen(text), t->room = t->n + 1;
    ini_keep(t);
    return 1;
}

/* a file of when each version had its own: its sections with their names of now, and into kofxi.ini */
void ini_before(const char *file, const char *prefix)
{
    static const char *const own[] = { "game", "board", "replays", "system" };
    LINES a = lines_of(file);
    INI *f;
    int i, k, old = 0;

    for (i = 0; i < a.n; i++) for (k = 0; k < 4 && a.l[i].title; k++) if (same(a.l[i].section, own[k])) old = 1;
    if (!old || !(f = ini_new())) return;
    for (i = 0; i < a.n; i++) {
        const char *before = "";
        if (a.l[i].title) {
            for (k = 0; k < 4; k++) if (same(a.l[i].section, own[k])) before = prefix;
            ini_put(f, "[%s%s]\n", before, a.l[i].section);
        } else if (a.l[i].name && !same(a.l[i].section, "files") && !(prefix[0] == 'a' && same(a.l[i].name, "resolution")))
            ini_put(f, "%s\n", a.l[i].line);
    }
    ini_keep(f), ini_wait(), remove(file);      /* only when it is written */
    port_log("the options of %s are in kofxi.ini\n", file);
}
