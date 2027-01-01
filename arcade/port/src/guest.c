/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* guest.c - the PS2 version's seven characters in the arcade's game. Their files, made from its disc (kofxi-ps2's
 * tools/make_guest.py), go in the folder "guest", next to "data", and before the cartridge's: the cartridge's characters are
 * there too, with the states the new ones send them to. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "system.h"
#include "united.h"
#include "options.h"
#include "replay.h"
#include "report.h"
#include "window.h"
#include "winner.h"

extern unsigned char g_teams[];

#define YURI 10
#define FIRST 41                        /* Mai, then Robert, Mr. Big, Geese, Hotaru, Tung and EX Kyo */
#define ADDED(c) ((c) >= FIRST && (c) < FIRST + 7)

static int there, on = -1;

/* whether they are in the game: asked each time the game starts, as the files of the folder change what is loaded from then */
int port_ps2(void)
{
    if (on < 0) {
        FILE *f = fopen(FOLDER_GUEST "/od_c_2f.lz", "rb");      /* the last one make_guest.py writes of them */

        there = f != 0;
        on = there && replay_ps2(options.ps2);
        if (f) fclose(f);
        if (there) report_note("the PS2 version's characters: %s", on ? "in the game" : "off");
    }
    return on;
}

int port_ps2_there(void) { port_ps2(); return there; }     /* for the menu */

int guest_add(void)
{
    const char *wrong;
    FILE *f;

#ifdef KOFXI_UNITED                     /* the PS2 version's own folder has them */
    if (united->people) {
        if ((wrong = disc_read(0))) { window_error(wrong); return 0; }
        options.ps2 = 1;
        files_again();
        return 1;
    }
#endif
    while ((f = window_pick(PICK_ISO))) {
        wrong = disc_read(f);
        fclose(f);
        if (!wrong) {
            options.ps2 = 1;
            options_save();
            files_again();
            return 1;
        }
        window_error(wrong);
    }
    return 0;
}

/* the cartridge's files have just been made */
void guest_offer(void)
{
    if (port_ps2_there()) return;
#ifdef KOFXI_UNITED
    if (united->people) guest_add();
    else
#endif
    if (window_ask("The game is ready.\n\nDo you have the PS2 version too? With your disc's image (.iso) of the Japanese one, SLPS-25660, "
                   "its seven characters can be added: Mai, Robert, Mr. Big, Geese, Hotaru, Tung and EX Kyo.\n\n"
                   "It is optional, and it can be done later: F1, GAME, PS2 CHARACTERS.\n\nAdd them now?")) guest_add();
    on = -1;
}

/* for the tables that end with the cartridge's 40: the computer's play, the team's kind... */
long port_host(long ch) { return ADDED(ch) ? YURI : ch; }

/* the kind of team.c: a team is one of the cartridge's if the three have the same low bit. These have one of their own, so theirs
 * is a mixed team: of men (4 on top), of women (8) or of both, and not Yuri's */
unsigned long port_kind(long ch) { return ch == 41 || ch == 45 ? 0x80040000 : 0x40040000; }

/* and whose music it is: of Fatal Fury's team, Art of Fighting's or Kyo's */
long port_theme(long ch)
{
    static const unsigned char as[7] = { 6, 9, 9, 6, 6, 6, 30 };
    return ADDED(ch) ? as[ch - FIRST] : ch;
}

/* ---- the ranking: a face of 40x40 for each, after the cartridge's 40, where the picture has nothing ---- */
#define FACES 1000                      /* the frames that the movie does not have */

/* id: what a sprite shows; those of a team's member are 54 to 83 in the scores, 194 to 223 in the wins */
long port_rank(long id, long frame)
{
    if (!((id >= 54 && id <= 83) || (id >= 194 && id <= 223)) || !ADDED(frame - 1)) return frame;
    return port_ps2() ? FACES + frame - 1 - FIRST : YURI + 1;
}

void *port_rank_frame(void *frames, long n)
{
    static short f[7];

    if (n < FACES) return (short *)frames + 7 * n;
    memcpy(f, (short *)frames + 7, sizeof f);
    f[3] = 160 + 40 * (n - FACES);
    f[4] = 120;
    return f;
}

void *file_read(char *name);           /* chrdata.c: a file in memory, */
void *unpack_lz(void *p);              /* unpacked, */
void free_and_clear(void **p);              /* and let go */

static unsigned long chip(unsigned long x, unsigned long y)     /* the place of a dot in the order of the board's video chip */
{
    unsigned long r = 0, i;
    for (i = 0; i < 10; i++) r |= (y >> i & 1) << 2 * i | (x >> i & 1) << (2 * i + 1);
    return r;
}

/* The faces are those of the order select, 96x96 in the middle of 128x128, made 36x36 */
void port_rank_picture(void *picture)
{
    unsigned short *to = (unsigned short *)((char *)picture + 32);
    int k, x, y, i, j;

    if (!port_ps2() || !picture) return;
    for (k = 0; k < 7; k++) {
        char name[16];
        void *file, *face;
        const unsigned short *from;

        sprintf(name, "od_c_%02x.lz", FIRST + k);
        if (!(file = file_read(name))) continue;
        face = unpack_lz(file);
        free_and_clear(&file);
        if (!face) continue;
        from = (const unsigned short *)((char *)face + 32);
        for (y = 0; y < 40; y++) for (x = 0; x < 40; x++) to[chip(160 + 40 * k + x, 120 + y)] = to[0];     /* nothing */
        for (y = 0; y < 36; y++) for (x = 0; x < 36; x++) {
            /* a dot is 8/3 of those of the face: in thirds */
            int sum[3] = { 0, 0, 0 }, solid = 0;
            for (j = 8 * y; j < 8 * y + 8; j++) for (i = 8 * x; i < 8 * x + 8; i++) {
                unsigned c = from[chip(16 + i / 3, 16 + j / 3)];
                if (c & 0x8000) { sum[0] += c >> 10 & 31; sum[1] += c >> 5 & 31; sum[2] += c & 31; solid++; }
            }
            if (solid >= 32) to[chip(162 + 40 * k + x, 122 + y)] = 0x8000 | ((sum[0] + solid / 2) / solid) << 10 | ((sum[1] + solid / 2) / solid) << 5 | (sum[2] + solid / 2) / solid;
        }
        free_and_clear(&face);
    }
}

/* The cartridge's colours of Magaki are 13 rows for each choice, and the game takes 16: only the first one was right. Nobody
 * could choose him on the arcade */
void *port_colours(void *file, long ch)
{
    static unsigned char rows[12][512];
    int i;

    if (ch != 39 || port_ps2()) return file;
    for (i = 0; i < 12; i++) memcpy(rows[i], (char *)file + 416 * i, 416);
    return rows;
}

/* ---- the character select ---- */

/* the PS2's places (its 0x35C550): beyond each end of the board there are two rows out of sight, the arcade's hidden ones above
 * and these below */
typedef struct { signed char kind, page; short x, y; unsigned char up, down, left, right; } PLACE;

static const PLACE beyond[15] = {
    { 1, 0, 700, 297, 41, 41, 35, 34 }, { 2, 0, 700, 297, 42, 42, 33, 36 }, { 3, 0, 700, 283, 45, 45, 5, 33 },
    { 4, 0, 700, 257, 46, 46, 34, 37 }, { 5, 0, 700, 257, 47, 47, 36, 38 }, { 6, 0, 700, 337, 43, 43, 37, 39 },
    { 7, 0, 700, 337, 44, 44, 38, 0 }, { -1, 0, 0, 0, 0, 0, 0, 0 }, { 8, 0, 700, 337, 33, 33, 45, 42 },
    { 9, 0, 700, 337, 34, 34, 41, 46 }, { 10, 0, 700, 337, 38, 38, 47, 44 }, { 11, 0, 700, 337, 39, 39, 43, 27 },
    { 12, 0, 700, 337, 35, 35, 20, 41 }, { 13, 0, 700, 337, 36, 36, 42, 47 }, { 14, 0, 700, 337, 37, 37, 46, 43 },
};

void *port_select_files[54];             /* select.c: its pictures as they load, and their names (12 bytes each) */
unsigned long port_select_names[54][3];
long port_pictures(void) { return port_ps2() ? 54 : 47; }

void port_select(void *grid, void *textures)
{
    PLACE *p = grid;

    ((long *)textures)[1] = port_pictures();
    if (!port_ps2()) return;
    memcpy(p + 33, beyond, sizeof beyond);
    p[20].right = 45;
    p[27].left = 44;
}

/* The motions that the commands ask for are a list common to all: how many, where each one begins, and in each one its steps, from the last one back: within how many frames and
 * for how many held, which directions count, and which are good. The cartridge has 117. Robert's Ryuzan Sho (moves 0xC5 and 0xC6) asks for the 119th, that only the disc has:
 * so he could not do it here. It is described again: down, held for half a second; up within 18 frames; and the kick within 8. None of the seven asks for any other that is not there */
#define CARTRIDGE 117
#define RYUZAN 118
#define STEP(within, held) ((within) | (held) << 5)
#define ANY_UP 0x31
#define ANY_DOWN 0xC2
void *port_motions(void *table)
{
    static const unsigned short own[] = { 2, STEP(8, 0), 0xFF, ANY_UP, STEP(18, 30), 0xFF, ANY_DOWN };
    static unsigned short made[2048];
    static const void *from;
    const unsigned short *p = table;
    unsigned i, k, n, at = 1 + RYUZAN + 1;

    if (!p || *p != CARTRIDGE) return table;
    if (from == table) return made;
    for (i = 0; i <= RYUZAN; i++) {
        const unsigned short *q = i < CARTRIDGE ? p + p[1 + i] / 2 : own;
        n = 1 + 3 * q[0];
        if (at + n > sizeof made / sizeof *made) return table;
        made[1 + i] = at * 2;
        for (k = 0; k < n; k++) made[at++] = q[k];
    }
    made[0] = RYUZAN + 1;
    from = table;
    return made;
}

/* a character at random */
long port_pick(long unused)
{
    long n = rand() * ((port_ps2() ? 47.0f : 40.0f) / 32768.0f);

    return n < 40 ? n : n + 1;
}

/* the frame of the life bar's face: n is the character plus the first of the cartridge's */
long port_face(long n, long first)
{
    return ADDED(n - first) ? n - first - FIRST + (first == 80 ? 162 : 169) : n;
}

/* ---- the winner's picture: its movie has a clip for each of the 40, so each of these borrows one that nobody uses ---- */
static unsigned char won[3], beaten;

long port_winner(long i, long ch)
{
    static const unsigned char lend[] = { 10, 0, 1, 11, 6, 7 };
    static long taken[3];
    long k, j;

    won[i] = ADDED(ch) ? ch : 0;
    taken[i] = ch;
    if (!won[i]) return ch;
    for (k = 0; k < 6; k++) {
        for (j = 0; j < 6 && g_teams[504 * (j / 3) + 253 + 32 * (j % 3)] != lend[k]; j++) {}
        if (j < 6) continue;
        for (j = 0; j < i && taken[j] != lend[k]; j++) {}
        if (j == i) break;
    }
    return taken[i] = lend[k % 6];
}

/* the leaders themselves, for what the winner says: both came as the ones they borrow */
long port_beaten(long i, long ch)
{
    if (i == 0) beaten = ch;
    return port_host(ch);
}

void port_speakers(unsigned char *ch, unsigned char *vs)
{
    if (!port_ps2()) return;
    if (won[0]) *ch = won[0];
    if (ADDED(beaten)) *vs = beaten;
}

/* a phrase of three lines goes half a line up, to stay in its band: as in Vans's patch, whose phrases have them */
long port_lift(const char *phrases, long n)
{
    const unsigned short *p;
    int lines = 0;

    if (!port_ps2() || !phrases) return 0;
    for (p = (const unsigned short *)(phrases + (((const unsigned long *)phrases)[n] & ~1ul)); *p >> 12 != 1; p++) lines += *p >> 12 == 2;
    return lines >= 3 ? 13 : 0;
}

long port_won(long i, long ch) { return won[i] ? won[i] : ch; }
long port_name(long i) { return won[i] ? 237 + won[i] - FIRST : 0; }

static struct { short *at, was[4], *at2, was2[2]; } kept[3];

/* the board starts again: what was changed is not there any more */
void guest_restart(void)
{
    memset(kept, 0, sizeof kept);
    memset(won, 0, sizeof won);
    beaten = 0;
    on = -1;
}

/* frames: 7 shorts each (whole or not, 0, texture, tiles across and down, width and height), the portraits at 188, 148 and
 * 108; grids: across and down of each of the three pictures loaded, the small one first; sizes: of each texture */
void port_winner_frames(short *frames, long size, short *grids, short *sizes)
{
    extern unsigned char g_victory_members[];  /* the winners */
    static const short first[3] = { 188, 148, 108 };
    int i;

    for (i = 0; i < 3; i++) if (kept[i].at) memcpy(kept[i].at, kept[i].was, 8), memcpy(kept[i].at2, kept[i].was2, 4), kept[i].at = 0;
    for (i = 0; i < 3; i++) if (won[i]) {
        short *f = (short *)((char *)frames + size * (first[i] + g_victory_members[i])) + 3, *g = grids + 2 * (2 - i);

        kept[i].at = f;
        memcpy(kept[i].was, f, 8);
        kept[i].at2 = sizes + 2 * (f[-1] & 255);
        memcpy(kept[i].was2, kept[i].at2, 4);
        f[0] = g[0], f[1] = g[1], f[2] = winner_wide(i, won[i]), f[3] = winner_high(i, won[i]);
        kept[i].at2[0] = f[2], kept[i].at2[1] = f[3];
    }
}

/* the movie as it is loaded: the borrowed clips get these characters' places */
void port_winner_movie(void *movie)
{
    extern unsigned char g_victory_members[];
    int i;

    for (i = 0; i < 3; i++) if (won[i]) winner_place(movie, i, g_victory_members[i], won[i], winner_wide(i, won[i]), winner_high(i, won[i]));
}

/* Three of the common effects sound different on the PS2 than on the cartridge (its table at 0x398F00, compared sample by
 * sample with COMMON.SNB): the cartridge's 0x28 lasts almost three seconds, and was heard on EX Kyo's upward kicks. This is
 * apart from port_sound, and used when the row is looked up: a request may go twice through port_sound, and there 0x2A is
 * something else */
unsigned port_sound_row(unsigned long id, long ch)
{
    static const unsigned char other[][2] = { { 0x28, 0x2A }, { 0x38, 0x26 }, { 0x3B, 0x3D } };
    unsigned i;

    if (ch >= 41 && ch <= 47 && (id >> 8 & 15) == 1) for (i = 0; i < sizeof other / sizeof *other; i++) if ((id & 255) == other[i][0]) return other[i][1];
    return id & 255;
}

/* the added characters come from another game (NeoGeo Battle Coliseum) and ask for its common sounds: the PS2 changes the
 * numbers for this game's before playing them (its 0x14E3F0, tables 0x3997E0 and 0x3997D0) */
unsigned long port_sound(unsigned long id, long ch, unsigned motion)
{
    static const unsigned short all[][2] = {
        { 0x11, 0 }, { 0x12, 4 }, { 0x14, 0x505 }, { 0x15, 0x505 }, { 0x16, 0x505 }, { 0x17, 0x506 }, { 0x18, 0x506 }, { 0x19, 0x506 },
        { 0x1A, 0x509 }, { 0x37, 0x1D }, { 0x26, 0x28 }, { 0x2E, 8 }, { 0x2D, 6 }, { 0x31, 0x29 }, { 0x20, 0x28 },
    }, kyo[][2] = { { 0x2A, 6 }, { 0x2B, 8 }, { 0x10, 0x14 } };
    unsigned i;

    if (ch < 41 || ch > 47) return id;
    if (motion >= 0x181 && (id & 0xFFFF) == 0x208) return -1;
    if (ch == 46 && id == 0x08000126 && (motion == 0x86 || motion == 0x89)) return 0x08000303;
    if ((id >> 8 & 15) != 1 || motion >= 0x180) return id;
    if (motion == 0x38) return (id & 255) | 0x30000100;
    for (i = 0; i < sizeof all / sizeof *all; i++) {
        if ((id & 255) == all[i][0]) {
            id = (id & 0xFFFF0000) | all[i][1] | 0x100 | (all[i][1] == 0x509 ? 0x70000000 : 0);
            break;
        }
    }
    for (i = 0; ch == 47 && i < sizeof kyo / sizeof *kyo; i++) {
        if ((id & 255) == kyo[i][0]) return (id & 0xFFFF0000) | kyo[i][1] | 0x100;
    }
    return id;
}
