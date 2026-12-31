/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* saved.c - what the console kept in the memory card (options, colours, records, what has been unlocked) keeps itself, without a word, as in any game of a PC: when
 * GAME OPTION, a challenge or a game ends, and as the program closes, if there is something new. The file is the console's, in the same place. The one before stays beside
 * it, and takes its place if this one is damaged. SAVE & LOAD is not in the menu, nor is anything asked about cards */
#ifdef _WIN32
#include <windows.h>
#include <direct.h>
#define mkdir(a, b) _mkdir(a)
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "port.h"
#include "later.h"
#include "menu.h"

#define FOLDER "saves/ps2/BISLPS-25660SYS"
#define SAVE FOLDER "/BISLPS-25660SYS"
#define SIZE 0x295B8
extern int save_build(void), save_load(void);
extern char *mc_buffer;
extern u8 g_autosave[];
static unsigned char kept[SIZE];        /* the last one */
static int looked;                      /* what there was has been read: until then nothing is written over it */
static volatile int failed;

static int moves(const char *from, const char *to)
{
#ifdef _WIN32
    int i;
    for (i = 0; i < 20; i++, Sleep(25)) if (MoveFileExA(from, to, MOVEFILE_REPLACE_EXISTING)) return 1;        /* somebody is looking at it */
    return 0;
#else
    return !rename(from, to);
#endif
}

static int size_of(const char *file)     /* -1: it is not there. Not by stat: this port's -malign-double moves what is in its struct */
{
    FILE *f = fopen(file, "rb");
    int n = -1;
    if (f) fseek(f, 0, SEEK_END), n = ftell(f), fclose(f);
    return n;
}
static void writes(void *with)
{
    FILE *f;
    int good = 0;

    mkdir("saves", 0755), mkdir("saves/ps2", 0755), mkdir(FOLDER, 0755);
    if ((f = fopen(SAVE ".new", "wb"))) good = fwrite(with, 1, SIZE, f) == SIZE, good &= !fclose(f);
    if (good && size_of(SAVE) == SIZE) moves(SAVE, SAVE ".old");
    if (!good || !moves(SAVE ".new", SAVE)) failed = 1, remove(SAVE ".new");
    free(with);
}

/* the console's browser had them, and what reads a memory card, or an earlier version of this program, does not take the save without them */
static void icon(const char *from, const char *to, int size)
{
    u32 lsn, n;
    char *b;

    if (size_of(to) >= 0 || !disc_find(from, &lsn, &n) || !(b = calloc(size + 4096, 1))) return;
    disc_read(lsn, (size + 2047) / 2048, b);
    later_write(to, b, size, 0);
}

void port_save(void)
{
    char *was = mc_buffer, *b;

    if (!looked || !(b = malloc(SIZE))) return;
    g_autosave[0] = 1;                  /* for an earlier version of this program */
    mc_buffer = b, save_build(), mc_buffer = was;
    if (!memcmp(b, kept, SIZE)) { free(b); return; }
    memcpy(kept, b, SIZE);
    later_do(writes, b);                /* the folder is there from here on */
    icon("\\DATA\\MC\\KOF.ICO;1", FOLDER "/kof.ico", 0xC5F8), icon("\\DATA\\MC\\ICON.SYS;1", FOLDER "/icon.sys", 0x3C4);
}

static int reads(const char *file)      /* 1: it was good. 0: it is not there. -1: it is damaged */
{
    FILE *f = fopen(file, "rb");
    char *was = mc_buffer, *b;
    int good;

    if (!f) return 0;
    good = (b = malloc(SIZE)) && fread(b, 1, SIZE, f) == SIZE;
    fclose(f);
    if (good) mc_buffer = b, good = save_load(), mc_buffer = was;
    if (good) memcpy(kept, b, SIZE);
    free(b);
    return good ? 1 : -1;
}
void port_save_read(void)               /* as the game starts */
{
    int is;

    later_wait();
    if ((is = reads(SAVE)) < 0) moves(SAVE, SAVE ".bad"), port_log("the save is damaged: it is " SAVE ".bad now\n");
    if (is < 1 && reads(SAVE ".old") > 0) port_log("the save of before takes its place\n"), memset(kept, 0, SIZE), is = 1;
    if (is < 0) menu_notice("YOUR SAVE WAS DAMAGED", "A NEW ONE BEGINS");
    looked = 1;
}

void port_save_frame(void)
{
    static u16 was;
    u16 scene = *(volatile u16 *)0x9BDAB0;

    if (scene != was && scene >= 0x100 && scene < 0x300) port_save();        /* the main menu, or what goes around while nobody plays: a game has ended */
    was = scene;
    if (failed) failed = 0, memset(kept, 0, SIZE), menu_notice("THE GAME COULD NOT BE SAVED", "LOOK AT THE FOLDER SAVES"), port_log("it could not be saved\n");
}
void port_save_closes(void) { if (*(volatile u16 *)0x9BDAB0 < 0x300) port_save(); }     /* in the middle of a fight a mode may have options of its own */
