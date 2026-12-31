/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* trial.c - see trial.h. Two that press anything fight, and after each frame the last ones are played again, as online when all that is
 * guessed is wrong: first none, then 1, 3, 5 and 7. What it takes goes to rollback-result.txt; and once a second, whether it all came out the same */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "system.h"
#include "options.h"
#include "report.h"
#include "same.h"
#include "back.h"
#include "gpu.h"
#include "point.h"
#include "window.h"
#include "trial.h"

#undef EACH
#define EACH 1200                       /* frames of each: 20 seconds */
#define FILE_NAME "rollback-result.txt"

extern unsigned short g_scene_number;
int trial_on;
static const int stages[] = { 0, 1, 3, 5, 7 };
#define STAGES (int)(sizeof stages / sizeof *stages)
static int stage, n, late, late2, seen;
static double before, shown_at, work, worst, all;

static void write(const char *how, const char *s)
{
    FILE *f = fopen(FILE_NAME, how);
    if (f) fputs(s, f), fclose(f);
    fputs(s, stderr);
}

static void next(void)
{
    same_back = stages[stage];
    back_stop();
    if (same_back) back_start(same_back + 1);
    same_every = 60;
    n = late = late2 = 0;
    work = worst = all = before = 0;
}

void trial_start(void)
{
    char s[400] = "", t[600];

    trial_on = 1;
    options.event = options.replays = options.speed = 0;
    window_system(s, sizeof s);
    snprintf(t, sizeof t, "KOF XI United, rollback test, version %s\n%s\n", report_version(), s);
    write("w", t);
    next();
}

int trial_skips(void) { return trial_on && g_scene_number != 0x303 && ++seen % 30; }

void trial_shown(void) { shown_at = report_clock(); }

void trial_frame(void)
{
    double now = report_clock(), mine;
    char s[400];

    if (!trial_on) return;
    if (g_scene_number != 0x303 || (same_back && back_held() < same_back) || same_looked) { before = 0; same_looked = 0; return; }        /* a frame that was compared does not count */
    if (before) {
        mine = shown_at - before;
        work += mine;
        all += now - before;
        if (mine > worst) worst = mine;
        if (now - before > 18) late++;
        if (now - before > 25) late2++;
        n++;
    }
    before = now;
    if (n < EACH) return;
    snprintf(s, sizeof s, "rollback %d: %.1f fps; work %.1f ms a frame, %.1f the worst; %d frames late, %d of them a whole frame", stages[stage], 1000 * n / all, work / n, worst, late, late2);
    if (same_back) {
        same_result(s, sizeof s);
        snprintf(s + strlen(s), sizeof s - strlen(s), "; keep %.2f ms, back %.2f ms, %lu pages", back_kept.ms / back_kept.frames, back_gone.ms / back_gone.frames, back_kept.pages / back_kept.frames);
    }
    strcat(s, "\n");
    write("a", s);
    if (++stage < STAGES) { next(); return; }
    snprintf(s, sizeof s, "drawn by %s; the pages written, %s\nfinished\n", gpu_name() ? gpu_name() : "the processor", sys_watched ? "from Windows" : "looked for");
    write("a", s);
    exit(0);
}
