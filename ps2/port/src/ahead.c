/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* ahead.c - the first files of the arcade version are read as NETPLAY opens, or as the main menu is at ATOMISWAVE, in a thread and for nothing: so that Windows has them at hand, and its antivirus has seen them, when the match begins.
 * Without it the character select stood still up to 435 ms in his logs, and the other player's too, who waits for this one. */
#include <dirent.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <strings.h>
#ifdef _WIN32
#include <windows.h>
#endif
#include "port.h"
#include "window.h"
#include "netplay.h"

/* what an online match opens until the first fight: seen with strace. The .UNI only for their size; the .PAL are small */
static const char *const whole[] = { "ps_", "od_", "ex_", "PlayerSelect", "Order_Movie", "Ex_Movie", "Load_Movie", "next_stage", "Fix.", "FACE.", "ATTR.", "EFC.", "Common", "FX_", "made", "manatee", "ADX0084", "Port00", "BGM.", "dmg_",
                                     "cmndlist", "sequence", "SeqRate", 0 };

static void *reads(void *nothing)
{
    static const char *const folders[] = { "data/atomiswave/guest", "data/atomiswave" };
    static char skipped[65536];
    double from = window_clock();
    long bytes = 0;
    int i, k, n = 0;

#ifdef _WIN32
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);
#endif
    for (i = 0; i < 2; i++) {
        DIR *d = opendir(folders[i]);
        struct dirent *e;

        while (d && (e = readdir(d))) {
            const char *dot = strrchr(e->d_name, '.');
            int touch = dot && (!strcasecmp(dot, ".UNI") || !strcasecmp(dot, ".PAL"));
            char path[400];
            FILE *f;
            size_t got;

            for (k = 0; whole[k] && strncasecmp(e->d_name, whole[k], strlen(whole[k])); k++) {}
            if (!whole[k] && !touch) continue;
            snprintf(path, sizeof path, "%s/%s", folders[i], e->d_name);
            if (!(f = fopen(path, "rb"))) continue;
            do bytes += got = fread(skipped, 1, touch ? 4096 : sizeof skipped, f); while (got && !touch);
            fclose(f), n++;
        }
        if (d) closedir(d);
    }
    port_log("the arcade version's first files are at hand: %d, %ld KB, %.0f ms\n", n, bytes / 1024, window_clock() - from);
    return nothing;
}

void arcade_ahead(void)
{
    static int done;
    pthread_t t;

    if (done || !window_match_there()) return;
    done = 1;
    if (!pthread_create(&t, 0, reads, 0)) pthread_detach(t);
}
