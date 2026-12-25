/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* language.c - English and Spanish: The King of Fighters XI International, by Vans (https://github.com/vans1belmont/kofxi-international),
 * with his permission. His patch goes as he publishes it, inside the program, if it was in `build` when
 * it was made, or next to it; it is not in this repository. It is a difference (VCDIFF,
 * RFC 3284) with the whole disc: from it and the player's own files come the pieces of the disc that change, once, to international.bin in the
 * game's folder; and from then on they go over the disc. What the patch changes in the game's program is in the game's C, under KOFXI_PORT. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "options.h"
#include "port.h"

#define PATCH "KOFXI_International_PS2.xdelta"
#define MADE "international.bin"
#define MARK 0x32494B21u                    /* of the way it is made, and of the patch */
#define PATCH_SIZE 1059019u
#define PATCH_CRC 0xF1295FA3u
#define ADDED 1230094u                      /* from this sector on, the files that the disc has not */

#ifdef WITH_PATCH
#ifdef _WIN32
#define NAME(n) "_" n
#else
#define NAME(n) n
#endif
__asm__(".data\n.globl " NAME("patch_inside") "\n" NAME("patch_inside") ": .incbin \"" WITH_PATCH "\"\n.text\n");
extern const u8 patch_inside[];
#else
#define patch_inside ((const u8 *)0)
#endif

int port_international;                     /* the languages are there */

static u32 crc(const u8 *p, u32 n)
{
    static u32 t[256];
    u32 c = ~0u, i, k;

    if (!t[1]) for (i = 0; i < 256; i++) { for (c = i, k = 8; k--;) c = c >> 1 ^ (c & 1 ? 0xEDB88320u : 0); t[i] = c; }
    for (c = ~0u; n--;) c = c >> 8 ^ t[(c ^ *p++) & 255];
    return ~c;
}

static u8 *whole(const char *name, u32 *size)
{
    FILE *f = fopen(name, "rb");
    u8 *b = 0;

    if (!f) return 0;
    fseek(f, 0, SEEK_END), *size = ftell(f), rewind(f);
    if ((b = malloc(*size + 1)) && fread(b, 1, *size, f) != *size) free(b), b = 0;
    fclose(f);
    return b;
}

/* ---- the disc as it was, a byte at any place; what is in no file of the folder is 0 ---- */
static int old_byte(u64 at)
{
    static u32 have[512];                   /* the sector + 1 in each place */
    static u8 (*kept)[2048];
    u32 lsn = at / 2048, k = (lsn ^ lsn >> 9) & 511;

    if (!kept) kept = malloc(512 * 2048), memset(have, 0, sizeof have);
    if (have[k] != lsn + 1) {
        if (disc_has(lsn)) disc_read(lsn, 1, kept[k]); else memset(kept[k], 0, 2048);
        have[k] = lsn + 1;
    }
    return kept[k][at & 2047];
}

/* ---- VCDIFF ---- */
typedef struct { const u8 *p, *end; } BYTES;
static int next(BYTES *b) { return b->p < b->end ? *b->p++ : 0; }
static u64 number(BYTES *b) { u64 n = 0; int c; do c = next(b), n = n << 7 | (c & 127); while (c & 128 && b->p < b->end); return n; }

typedef struct { u8 kind, size, mode; } DO;     /* 0 nothing, 1 add, 2 run, 3 copy */
static DO table[256][2];
static void make_table(void)
{
    int n = 0, i, m, a, c;
#define PUT(k, s, md, k2, s2, md2) (table[n][0] = (DO){ k, s, md }, table[n++][1] = (DO){ k2, s2, md2 })
    PUT(2, 0, 0, 0, 0, 0);
    for (i = 0; i < 18; i++) PUT(1, i, 0, 0, 0, 0);
    for (m = 0; m < 9; m++) { PUT(3, 0, m, 0, 0, 0); for (i = 4; i < 19; i++) PUT(3, i, m, 0, 0, 0); }
    for (m = 0; m < 6; m++) for (a = 1; a < 5; a++) for (c = 4; c < 7; c++) PUT(1, a, 0, 3, c, m);
    for (m = 6; m < 9; m++) for (a = 1; a < 5; a++) PUT(1, a, 0, 3, 4, m);
    for (m = 0; m < 9; m++) PUT(3, 4, m, 1, 1, 0);
}

/* the sectors of a window that are not as they were: `out` is the window where it changes (`set`), and the rest is the disc's */
static u8 *result;
static u32 result_n, result_room, windows, windows_right;
static void keep(u32 lsn, const u8 *sector)
{
    static u32 head;                        /* where the last piece's own begins: its first sector, how many */
    u32 k[2];

    if (result_n + 8 + 2048 > result_room) result = realloc(result, result_room = result_room * 2 + (1 << 20));
    if (result_n > 8 && (memcpy(k, result + head, 8), k[0] + k[1] == lsn)) k[1]++, memcpy(result + head, k, 8);
    else head = result_n, k[0] = lsn, k[1] = 1, memcpy(result + result_n, k, 8), result_n += 8;
    memcpy(result + result_n, sector, 2048), result_n += 2048;
}

/* the check the patch has of a whole window as it has to be. It is also of what is in no file of the folder, so it is only for the log */
static int right(u64 at, u32 size, const u8 *out, const u8 *set, u32 want)
{
    u32 a = 1, b = 0, i, s;
    u8 disc[2048];

    for (s = 0; s < size; s += 2048) {
        u32 n = size - s < 2048 ? size - s : 2048, lsn = (at + s) / 2048;
        if (disc_has(lsn)) disc_read(lsn, 1, disc); else memset(disc, 0, sizeof disc);
        for (i = 0; i < n; i++) a += set[s + i] ? out[s + i] : disc[i], b += a;
        a %= 65521, b %= 65521;
    }
    return (b << 16 | a) == want;
}

static void window(u64 at, u32 size, u64 from, u64 from_n, BYTES data, BYTES inst, BYTES addr, u8 *out, u8 *set, u32 want)
{
    u64 near[4] = { 0 }, same[768] = { 0 };
    u32 turn = 0, w = 0, s, i, kept = 0;
    int j;

    memset(set, 0, size);
    while (inst.p < inst.end && w < size) {
        const DO *d = table[next(&inst)];
        for (j = 0; j < 2; j++) {
            u64 n = d[j].size, place;
            if (!d[j].kind) continue;
            if (!n) n = number(&inst);
            if (n > size - w) n = size - w;
            if (d[j].kind == 1) while (n--) set[w] = 1, out[w++] = next(&data);
            else if (d[j].kind == 2) { int c = next(&data); while (n--) set[w] = 1, out[w++] = c; }
            else {
                int m = d[j].mode;
                if (m >= 6) place = same[(m - 6) * 256 + next(&addr)];
                else place = number(&addr), place = m == 0 ? place : m == 1 ? from_n + w - place : near[m - 2] + place;
                near[turn] = place, turn = (turn + 1) & 3, same[place % 768] = place;
                if (place + n <= from_n && from + place == at + w) { w += n; continue; }     /* as it was, and where it was */
                for (; n--; place++, w++) {
                    u64 q = place - from_n;
                    out[w] = place < from_n ? old_byte(from + place) : q < w && set[q] ? out[q] : old_byte(at + q);
                    set[w] = 1;
                }
            }
        }
    }
    for (s = 0; s < size; s += 2048) {
        u32 lsn = (at + s) / 2048;
        u8 sector[2048], differs;
        if (!memchr(set + s, 1, 2048) || (lsn < ADDED && disc_has(lsn) != 2)) continue;
        for (i = 0, differs = 0; i < 2048; i++) sector[i] = set[s + i] ? out[s + i] : old_byte(at + s + i), differs |= sector[i] ^ old_byte(at + s + i);
        if (differs) keep(lsn, sector), kept++;
    }
    if (kept) windows++, windows_right += right(at, size, out, set, want);
}

/* 1: result has it: MARK, the CRC of the rest, and then, for each piece, its first sector, how many, and what is in them */
static int make(const u8 *patch, u32 size)
{
    BYTES r = { patch + 4, patch + size };
    int kind, header = next(&r);
    u64 at = 0;
    u8 *out = malloc(8 << 20), *set = malloc(8 << 20);
    u32 mark[2] = { MARK, 0 };

    if (!out || !set || header & 3) return 0;
    make_table();
    if (header & 4) kind = number(&r), r.p += kind;
    result = malloc(result_room = 4 << 20), memcpy(result, mark, 8), result_n = 8;
    while (r.p < r.end) {
        u64 n = 0, from = 0, long_;
        u32 much, a, b, c, want = 0;
        const u8 *end;
        kind = next(&r);
        if (kind & 3) n = number(&r), from = number(&r);
        if (kind & 2) return 0;
        long_ = number(&r), end = r.p + long_;
        much = number(&r);
        if (next(&r) || much > 8 << 20 || end > r.end) return 0;
        a = number(&r), b = number(&r), c = number(&r);
        if (kind & 4) want = (u32)r.p[0] << 24 | r.p[1] << 16 | r.p[2] << 8 | r.p[3], r.p += 4;
        if (r.p + a + b + c > r.end) return 0;
        window(at, much, from, n, (BYTES){ r.p, r.p + a }, (BYTES){ r.p + a, r.p + a + b }, (BYTES){ r.p + a + b, r.p + a + b + c }, out, set, want);
        r.p = end, at += much;
    }
    mark[1] = crc(result + 8, result_n - 8), memcpy(result + 4, mark + 1, 4);
    free(out), free(set);
    return 1;
}

/* The files that are added go in the game's own table of files, in the places of Sony's network programs, which nobody asks for */
typedef struct { const char *name; u32 a, first, b, last, c, sectors, d; } ENTRY;
#define FILES ((ENTRY *)0x366DE0)
static const struct { short at; const char *name; int first, sectors; } added[] = {
    { 873, "HOW_000.LZ", 1230094, 224 }, { 874, "HOW_001.LZ", 1230318, 239 }, { 875, "HOW_002.LZ", 1230557, 238 },
    { 876, "HOW_ASH_000.LZ", 1230795, 23 }, { 877, "HOW_ASH_001.LZ", 1230818, 22 }, { 878, "HOW_ASH_002.LZ", 1230840, 9 },
    { 879, "HOW_EL_000.LZ", 1230849, 26 }, { 880, "HOW_EL_001.LZ", 1230875, 21 }, { 881, "HOW_EL_002.LZ", 1230896, 37 },
    { 882, "HOW_OZ_000.LZ", 1230933, 140 }, { 883, "HOW_EFC_000_16.LZ", 1231073, 12 },
    { 884, "HowToPlay_J_Movie.Mdp", 1231085, 26 }, { 885, "HowToPlay_E_Movie.Mdp", 1231111, 27 }, { 886, "HowToPlay_S_Movie.Mdp", 1231138, 27 },
    { 887, "MESWINS.MES", 1231165, 42 }, { 888, "font24s.lz", 1231207, 22 }, { 889, "", 1231229, 1 },     /* the game asks for no name: the letters' widths */
    { 890, "MESWINE.MES", 1231364, 41 },      /* not his SPR00.GRC: his GAME OPTION > EXTRA SETTING is here the port's LANGUAGE */
};

/* once the game's memory is there */
void language_files(void)
{
    static char names[sizeof added / sizeof *added][48];
    unsigned i;

    if (port_international) for (i = 0; i < sizeof added / sizeof *added; i++) {
        ENTRY *e = &FILES[added[i].at];
        snprintf(names[i], sizeof *names, "\\DATA\\%s;1", added[i].name);
        e->name = names[i], e->first = added[i].first, e->last = added[i].first + added[i].sectors - 1, e->sectors = added[i].sectors;
    }
}

void language_open(void)
{
    u32 size, at, k[2], mark = MARK;
    u8 *b = whole(disc_path(MADE), &size), *read = 0;
    const u8 *patch = 0;

    if (b && (size < 8 || memcmp(b, &mark, 4) || (memcpy(k, b, 8), crc(b + 8, size - 8) != k[1]))) free(b), b = 0;
    if (!b && patch_inside) patch = patch_inside, size = PATCH_SIZE;
    else if (!b) patch = read = whole(PATCH, &size);
    if (patch) {
        if (size != PATCH_SIZE || crc(patch, size) != PATCH_CRC) port_log("%s is not the version this program knows: only Japanese\n", PATCH);
        else if (make(patch, size)) {
            FILE *f;
            b = result, size = result_n;
            port_log("languages: %u KB from %s; of %u parts, %u as they have to be\n", size / 1024, PATCH, windows, windows_right);
            if ((f = fopen(disc_path(MADE), "wb"))) fwrite(b, 1, size, f), fclose(f);
        }
        free(read);
    }
    if (!b) return;
    for (at = 8; at + 8 <= size; at += 8 + k[1] * 2048) memcpy(k, b + at, 8), disc_over(k[0], k[1], b + at + 8);
    port_international = 1;
}

/* ---- what the game asks ---- */
extern u8 D_0092F35F;                       /* 0 Japanese, 1 English, 2 Spanish: the arcade's own */
extern u16 *D_009BD510;                     /* the phrases of the winner: a table of offsets, and the text of each */

/* each frame. Not in a fight: the letters and the phrases have to be of the same one */
void language_frame(void)
{
    unsigned scene = *(volatile u16 *)0x9BDAB0;

    if (scene < 0x303 || scene >= 0x400) D_0092F35F = port_international ? options.language : 0;
}

int port_how_to_play(void) { return port_international && options.how_to_play; }

/* how far up a phrase goes: with three lines it would not fit in its band */
int port_quote_up(int quote)
{
    const u16 *t;
    int lines = 0;

    if (!port_international || !D_009BD510) return 0;
    for (t = (u16 *)((u8 *)D_009BD510 + (((u32 *)D_009BD510)[quote] & ~1u)); (*t & 0xF000) != 0x1000; t++) lines += (*t & 0xF000) == 0x2000;
    return lines >= 3 ? 13 : 0;
}
