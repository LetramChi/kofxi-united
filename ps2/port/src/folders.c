/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* folders.c - where everything is, next to the program:
 *   kofxi.ini, kofxi.log
 *   data/ps2, data/atomiswave       the games' files, taken from the player's own. data/atomiswave/guest: the PS2 version's characters, as the
 *                                   arcade wants them
 *   saves/ps2 (the memory card), saves/atomiswave, and saves/recordings.bin, what the dummy plays in both
 *   replays, overlays
 * Each version had its own folders before, with these names: they are put in their places, once. */
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#ifdef _WIN32
#include <windows.h>
#include <direct.h>
#define mkdir(a, b) _mkdir(a)
#else
#include <unistd.h>
#endif
#include "port.h"

static int there(const char *path)
{
#ifdef _WIN32
    return GetFileAttributesA(path) != INVALID_FILE_ATTRIBUTES;
#else
    return !access(path, F_OK);
#endif
}

void port_folder(const char *path)
{
    char s[1024];
    char *c;

    snprintf(s, sizeof s, "%s", path);
    for (c = s + 1; (c = strchr(c, '/')); *c++ = '/') *c = 0, mkdir(s, 0755);
    mkdir(s, 0755);
}

static int move(const char *from, const char *to)
{
    if (!there(from) || there(to)) return 0;
    if (rename(from, to)) return port_log("%s cannot be moved to %s\n", from, to), 0;
    port_log("%s is now %s\n", from, to);
    return 1;
}

void folders_open(void)
{
    static const char *const saved[] = { "buttons", "ranking_score", "ranking_wins", "board", "play_time", "backup2", "backup3", "backup4" };
    char from[60], to[60];
    unsigned i;

    /* the arcade's files were in `data` itself */
    if (there("data/0000.UNI") || there("data/0000.uni")) move("data", "data-of-the-arcade");
    mkdir("data", 0755), mkdir("saves", 0755);
    move("data-of-the-arcade", "data/atomiswave");
    if (there("data/atomiswave")) move("guest", "data/atomiswave/guest");
    move("data-ps2", "data/ps2");
    move("memcard", "saves/ps2");
    for (i = 0; i < sizeof saved / sizeof *saved; i++) {
        snprintf(from, sizeof from, "saves/%s.bin", saved[i]), snprintf(to, sizeof to, "saves/atomiswave/%s.bin", saved[i]);
        if (there(from)) mkdir("saves/atomiswave", 0755), move(from, to);
    }
    move("saves/atomiswave/recordings.bin", "saves/recordings.bin");     /* the dummy's: of both versions */
    ini_before("kofxi.ini", "atomiswave_");             /* and the options of each, in the same file: the PS2's over the arcade's */
    ini_before("kofxi-ps2.ini", "ps2_");
}
