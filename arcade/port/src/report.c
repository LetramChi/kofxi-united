/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* report.c - see report.h. A frame lasts 16.7 ms. One that takes more than 25 has been seen: those that come
 * together are one line of the log, with where the time of the worst one went. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <time.h>
#include <sys/time.h>
#include "kofxi.h"
#include "system.h"
#include "window.h"
#include "options.h"
#include "over.h"
#include "gfx.h"
#include "gpu.h"
#include "version.h"
#include "release.h"
#include "report.h"

#define LATE 25.0

typedef struct { char unk0[3]; unsigned char current, unk4[6], plays, unk11[241]; struct { char unk0[4]; unsigned char character, unk5[27]; } team[3]; char unk348[156]; } SIDE;
extern SIDE g_teams[4];
extern unsigned short g_scene_number;       /* the scene; 0x303: the fight */
extern short g_round_timer[];              /* the fight's clock */

static double spent[SPENT], last;       /* last: when the last frame ended; 0: do not count this one */
static char file[40];                   /* the last one read in this frame */
static struct { int frames, late, calm; double worst, spent[SPENT]; char file[40], where[120]; int pieces; } slow;
static struct { int on, frames, late; double all, worst, spent[SPENT]; } fight;
static int lines;                       /* of slow moments: a PC that cannot keep up would fill the disk */

double report_clock(void)
{
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec * 1e3 + t.tv_nsec / 1e6;
}

const char *report_version(void) { return VERSION; }

void report_note(const char *format, ...)
{
    char s[600];
    time_t now = time(0);
    struct tm *t = localtime(&now);
    va_list a;

    va_start(a, format);
    vsnprintf(s, sizeof s, format, a);
    va_end(a);
    fprintf(stderr, "%02d:%02d:%02d  %s\n", t->tm_hour, t->tm_min, t->tm_sec, s);
}

/* the options that are not as they come */
static void say_options(void)
{
    static char before[900];
    char s[900] = "", v[40];
    int i, n = 0;

    for (i = 0; i < options_count; i++) {
        if (table[i].kind || *table[i].value == table[i].def || !strncmp(table[i].name, "window_", 7)) continue;
        options_say(&table[i], v, sizeof v);
        n += snprintf(s + n, sizeof s - n, "%s%s = %s", n ? ", " : "", table[i].label ? table[i].label : table[i].name, v);
        if (n >= (int)sizeof s) break;
    }
    if (!strcmp(s, before)) return;
    strcpy(before, s);
    report_note("options: %s", *s ? s : "as they come");
}

void report_start(void)
{
    char s[300];
    time_t now = time(0);

    fprintf(stderr, "The King of Fighters XI, " RELEASE ", version %s. %s", VERSION, ctime(&now));
    window_system(s, sizeof s);
    if (*s) fprintf(stderr, "%s\n", s);
    say_options();
}

void report_missing(const char *name)
{
    static char seen[16][16];
    int i, no;

    /* the disc has not got these either: characters that never were, and two banks */
    if (sscanf(name, "%x.UNI", &no) == 1 && no >= 0x28 && no < 0x40) return;
    if (!strcasecmp(name, "BGM.osb") || !strcasecmp(name, "Common_V.snb")) return;
    for (i = 0; i < 16 && seen[i][0]; i++) if (!strncmp(seen[i], name, 15)) return;
    if (i < 16) strncpy(seen[i], name, 15);
    report_note("the game asks for a file that is not there: %s", name);
}

void report_file(const char *name, double from)
{
    double t = report_clock() - from;

    if (name) snprintf(file, sizeof file, "%s", name);
    spent[SPENT_FILES] += t;
    if (t > 200) report_note("reading %s took %.0f ms", file, t);
}

void report_spent(int what, double from) { spent[what] += report_clock() - from; }

void report_drawn(double from)
{
    double t = report_clock() - from;

    spent[SPENT_CARD] += t;
    spent[SPENT_GAME] -= t;
}

static void where(char *s, int size)
{
    const SIDE *a = &g_teams[0], *b = &g_teams[1];

    if (g_scene_number != 0x303) { snprintf(s, size, "out of the fights (scene %03X)", g_scene_number); return; }
    snprintf(s, size, "in the fight, clock %d, %s against %s", g_round_timer[0],
             over_name(a->team[a->current % 3].character), over_name(b->team[b->current % 3].character));
}

static void say_slow(void)
{
    double rest = slow.worst;
    int i;

    if (slow.late) {
        for (i = 0; i < SPENT; i++) if (i != SPENT_FILES) rest -= slow.spent[i];
        if (++lines <= 300)
            report_note("SLOW %s: %d frame%s late. The worst took %.0f ms: game %.1f, reading files %.1f%s%s, sound %.1f, picture %.1f "
                        "(%d pieces at %dx), the other PC %.1f, Windows and the rest %.1f",
                        slow.where, slow.late, slow.late > 1 ? "s" : "", slow.worst, slow.spent[SPENT_GAME] - slow.spent[SPENT_FILES],
                        slow.spent[SPENT_FILES], *slow.file ? " " : "", slow.file, slow.spent[SPENT_SOUND], slow.spent[SPENT_CARD],
                        slow.pieces, gpu_name() ? gpu_drawn : 1, slow.spent[SPENT_OTHER], rest > 0 ? rest : 0);
        if (lines == 300) report_note("no more slow moments will be written");
    }
    memset(&slow, 0, sizeof slow);
}

static void end_fight(void)
{
    double n = fight.frames;

    if (fight.on && fight.frames > 60)
        report_note("end of the fight: %d frames, %.1f fps, %d late, the slowest %.0f ms. Each one: game %.1f ms, sound %.1f, picture %.1f",
                    fight.frames, n * 1000 / fight.all, fight.late, fight.worst, (fight.spent[SPENT_GAME]) / n, fight.spent[SPENT_SOUND] / n, fight.spent[SPENT_CARD] / n);
    memset(&fight, 0, sizeof fight);
}

void report_rest(void)
{
    last = 0;
    memset(spent, 0, sizeof spent);
    *file = 0;
}

/* the way from the PS2 version */
static struct { double from, last; char s[300]; int frames; } way;
void report_step(const char *what)
{
    double now = report_clock();
    int n = strlen(way.s);
    if (!way.from) return;
    snprintf(way.s + n, sizeof way.s - n, "%s%s %.0f", n ? ", " : "", what, now - way.last);
    way.last = now;
}
void report_comes(double from) { memset(&way, 0, sizeof way), way.from = way.last = from; }
static void arrived(void)
{
    char s[40];
    if (!way.from || (++way.frames < 600 && (!gfx_sorted_n || !g_scene_number))) return;
    snprintf(s, sizeof s, "the board's first %d frames", way.frames), report_step(s);
    report_note("from the PS2 version to the first picture, %.0f ms: %s", report_clock() - way.from, way.s);
    way.from = 0;
}

void report_frame(void)
{
    double now = report_clock(), took = now - last;
    int in = g_scene_number == 0x303, i;
    char s[120];

    arrived();
    if (in != fight.on) {
        if (!in) { say_slow(); end_fight(); }
        else {
            say_slow();
            say_options();
            where(s, sizeof s);
            report_note("%s", s);
            fight.on = 1;
        }
    }
    if (last && !options.speed) {
        if (in) {
            fight.frames++;
            fight.all += took;
            if (took > fight.worst) fight.worst = took;
            if (took > LATE) fight.late++;
            for (i = 0; i < SPENT; i++) fight.spent[i] += spent[i];
        }
        /* out of the fights the game loads: only what is seen */
        if (took > (in ? LATE : 60)) {
            if (took > slow.worst) {
                slow.worst = took;
                memcpy(slow.spent, spent, sizeof spent);
                strcpy(slow.file, spent[SPENT_FILES] > 1 ? file : "");
                where(slow.where, sizeof slow.where);
                slow.pieces = gfx_sorted_n;
            }
            slow.late++;
            slow.calm = 0;
            if (slow.late >= 600) say_slow();   /* if it closes badly, something is written */
        } else if (slow.late && ++slow.calm > 60) say_slow();
    }
    report_rest();
    last = now;
}

void report_end(void)
{
    say_slow();
    end_fight();
    report_note("closed after %lu frames", port_frames);
}
