/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* disc.c - the PS2 version's seven characters, out of the player's own disc (an .iso of SLPS-25660) and into the folder
 * "guest", in the arcade's formats: their blocks, colours, voices and pictures; the arcade's own characters with the states
 * the new ones send them to (thrown, on fire...), which the cartridge's do not have; and what the winner says.
 *
 * It does what kofxi-ps2's tools/make_guest.py does, and writes the same bytes but for the effects of whole(). The formats of the disc are in that
 * repository's docs/ps2-extras.md. The English and Spanish phrases are Vans's (The King of Fighters XI International): they are
 * read from his patch, that `make` puts inside the program if it is there (NOTICE.md). */
#define _FILE_OFFSET_BITS 64
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <math.h>
#include <setjmp.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include "system.h"
#include "united.h"
#include "window.h"
#include "options.h"
#include "report.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef unsigned long long u64;
typedef struct { u8 *p; u32 n; } BUF;

#define SECTOR 2048
#define HALF FOLDER_GUEST ".part"
#define MIN(a, b) ((a) < (b) ? (a) : (b))

#ifdef _WIN32
#define seek _fseeki64
#else
#define seek fseeko
#endif

/* ---- an error leaves from anywhere, and all the memory is let go at the end ---- */
static jmp_buf out_of_here;
static char wrong[400];
static void **blocks;
static int block_count;
static FILE *iso;

static void fail(const char *text, ...)
{
    va_list a;

    va_start(a, text);
    vsnprintf(wrong, sizeof wrong, text, a);
    va_end(a);
    longjmp(out_of_here, 1);
}

#define DAMAGED "The disc image is damaged, or it is not the original disc: %s is not as expected."

static BUF room(u32 n)
{
    BUF b;

    if (block_count % 256 == 0) {
        void **more = realloc(blocks, (block_count + 256) * sizeof *blocks);
        if (!more) fail("There is not enough memory.");
        blocks = more;
    }
    if (n > 0x10000000 || !(b.p = calloc(1, n + 4))) fail("There is not enough memory.");
    b.n = n;
    blocks[block_count++] = b.p;
    return b;
}

/* what was asked for since then is not needed any more */
static void forget(int since) { while (block_count > since) free(blocks[--block_count]); }

static const u8 *in(BUF b, u32 at, u32 n)
{
    if (at > b.n || n > b.n - at) fail(DAMAGED, "a file");
    return b.p + at;
}

static BUF part(BUF b, u32 at, u32 n) { BUF r; r.p = (u8 *)in(b, at, n); r.n = n; return r; }
static u32 g16(BUF b, u32 at) { const u8 *p = in(b, at, 2); return p[0] | p[1] << 8; }
static u32 g32(BUF b, u32 at) { const u8 *p = in(b, at, 4); return p[0] | p[1] << 8 | p[2] << 16 | (u32)p[3] << 24; }
static u32 big32(BUF b, u32 at) { const u8 *p = in(b, at, 4); return (u32)p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3]; }
static void p16(BUF b, u32 at, u32 v) { u8 *p = (u8 *)in(b, at, 2); p[0] = v; p[1] = v >> 8; }
static void p32(BUF b, u32 at, u32 v) { p16(b, at, v & 0xFFFF); p16(b, at + 2, v >> 16); }

/* ---- the disc: ISO 9660 ---- */
static BUF read_at(u64 at, u32 n)
{
    BUF b = room(n);

#ifdef KOFXI_UNITED
    if (!iso) {                         /* the PS2 version's folder has the disc's files */
        u8 one[SECTOR];
        u32 i, k;
        for (i = 0; i < n; i += k) {
            k = MIN(n - i, SECTOR - (u32)((at + i) % SECTOR));
            if (!united->read((at + i) / SECTOR, 1, one)) fail("The PS2 version's files cannot be read.");
            memcpy(b.p + i, one + (at + i) % SECTOR, k);
        }
        return b;
    }
#endif
    if (seek(iso, at, SEEK_SET) || fread(b.p, 1, n, iso) != n) fail("The disc image cannot be read, or it is cut short.");
    return b;
}

typedef struct { u32 at, n; int folder; } PLACE;

/* a name in a folder of the disc */
static int look(PLACE folder, const char *name, int len, PLACE *is)
{
    static PLACE last;
    static BUF list;                    /* the last folder looked at; at 0, none. forget() leaves it */
    u32 p = 0;

    if (!folder.n) { last.at = 0; return 0; }
    if (last.at != folder.at) {
        BUF b = read_at((u64)folder.at * SECTOR, MIN(folder.n, 0x100000));
        u8 *more = realloc(list.p, b.n);
        if (!more) fail("There is not enough memory.");
        list.p = memcpy(more, b.p, b.n);
        list.n = b.n;
        last = folder;
    }
    while (p < list.n) {
        u32 size = list.p[p], n, i;

        if (!size) { p = (p / SECTOR + 1) * SECTOR; continue; }
        if (size < 34 || size > list.n - p || list.p[p + 32] + 33 > size) break;
        n = list.p[p + 32];
        for (i = 0; i < n && list.p[p + 33 + i] != ';'; i++) {}
        if ((int)i == len && !strncasecmp((char *)list.p + p + 33, name, len)) {
            is->at = g32(list, p + 2);
            is->n = g32(list, p + 10);
            is->folder = list.p[p + 25] >> 1 & 1;
            return 1;
        }
        p += size;
    }
    return 0;
}

static PLACE top;

static int find(const char *path, PLACE *is)
{
    PLACE at = top;

#ifdef KOFXI_UNITED
    if (!iso) {
        unsigned long sector, size;
        if (!united->find(path, &sector, &size)) return 0;
        is->at = sector, is->n = size, is->folder = 0;
        return 1;
    }
#endif
    for (;;) {
        const char *end = strchr(path, '/');
        int n = end ? end - path : (int)strlen(path);
        if (!at.folder || !look(at, path, n, &at)) return 0;
        if (!end) break;
        path = end + 1;
    }
    *is = at;
    return !at.folder;
}

static BUF take(const char *path, ...)
{
    char name[80];
    PLACE is;
    va_list a;

    va_start(a, path);
    vsnprintf(name, sizeof name, path, a);
    va_end(a);
    if (!find(name, &is)) fail(DAMAGED, name);
    return read_at((u64)is.at * SECTOR, is.n);
}

/* ---- the cartridge's files, and those that are made ---- */
static BUF all_of(FILE *f, const char *name)
{
    long n;
    BUF b;

    fseek(f, 0, SEEK_END);
    n = ftell(f);
    rewind(f);
    b = room(n);
    n = fread(b.p, 1, n, f);
    fclose(f);
    if (n != (long)b.n) fail("%s cannot be read.", name);
    return b;
}

static BUF file_of(const char *path)
{
    FILE *f = fopen(path, "rb");
    if (!f) fail("%s is not there.", path);
    return all_of(f, path);
}

static BUF own(const char *name)
{
    char path[700];
    FILE *f;

    snprintf(path, sizeof path, "%s/%s", port_data, name);
    if (!(f = fopen(path, "rb"))) {
        DIR *d = opendir(port_data);    /* with other capitals */
        struct dirent *e;
        while (d && !f && (e = readdir(d))) if (!strcasecmp(e->d_name, name)) {
            snprintf(path, sizeof path, "%s/%s", port_data, e->d_name);
            f = fopen(path, "rb");
        }
        if (d) closedir(d);
        if (!f) fail("%s is not in the data folder.", name);
    }
    return all_of(f, name);
}

static u32 made, made_files;            /* the checksums of all that was written, added up */

static void put(BUF b, const char *name, ...)
{
    char file[40], path[80];
    FILE *f;
    va_list a;
    int ok;

    va_start(a, name);
    vsnprintf(file, sizeof file, name, a);
    va_end(a);
    snprintf(path, sizeof path, HALF "/%s", file);
    if (!(f = fopen(path, "wb"))) fail("The folder \"guest\" cannot be written. Is the game in a folder of your own?");
    ok = fwrite(b.p, 1, b.n, f) == b.n;
    if (fclose(f) || !ok) fail("The disk is full: these characters need 90 MB.");
    made += port_crc32(b.p, b.n) ^ port_crc32((u8 *)file, strlen(file));
    made_files++;
}

/* ---- how the files are packed ---- */
static BUF unpack(BUF b)                /* the game's (unpack_lz) */
{
    BUF r = room(g32(b, 0));
    u32 p = 4, n = 0;

    while (n < r.n) {
        u32 flags = *in(b, p++, 1);
        int i;
        for (i = 0; i < 8 && n < r.n; i++) {
            u32 c, k, back;
            if (p >= b.n) break;
            c = b.p[p++];
            if (!(flags << i & 128)) { r.p[n++] = c; continue; }
            k = c & 15 ? c & 15 : 16;
            back = 16 - (c >> 4);
            if (back > n) fail(DAMAGED, "a file");
            for (; k-- && n < r.n; n++) r.p[n] = r.p[n - back];
        }
    }
    return r;
}

static BUF pack(BUF b)                  /* the same, with nothing repeated: bigger, but any reader opens it */
{
    BUF r = room(4 + b.n + (b.n + 7) / 8);
    u32 i, n = 4;

    p32(r, 0, b.n);
    for (i = 0; i < b.n; i += 8, n += 9) memcpy(r.p + n + 1, b.p + i, MIN(8, b.n - i));
    return r;
}

/* the PS2's (func_001A44B0): a byte with its two top bits on is a copy, its length and then how far back */
static u32 unpack_ps2(BUF b, u32 p, u8 *to, u32 most)
{
    u32 n = 0;

    while (p < b.n) {
        u32 c = b.p[p++], k = 1, back;
        if ((c & 0xC0) == 0xC0) {
            if (!(k = c & 63)) break;
            back = *in(b, p++, 1);
            if (k > 1) {
                if (!back || back > n) fail(DAMAGED, "a file");
                if (to && k <= most - n) { u32 i; for (i = 0; i < k; i++) to[n + i] = to[n + i - back]; }
                n += k;
                continue;
            }
            c = back;
        }
        if (to && n < most) to[n] = c;
        n++;
    }
    return n;
}

static BUF unpack_grc(BUF b, u32 from)
{
    BUF r = room(unpack_ps2(b, from, 0, 0));
    unpack_ps2(b, from, r.p, r.n);
    return r;
}

static BUF unpack_bcc(BUF b)            /* with its size before */
{
    BUF r = unpack_grc(b, 4);
    if (r.n != g32(b, 0)) fail(DAMAGED, "a file");
    return r;
}

static BUF piece(BUF pack, u32 i)       /* of a file with several: how many, where each one is */
{
    u32 n = g32(pack, 0), at, end;

    if (i >= n) fail(DAMAGED, "a file");
    at = g32(pack, 4 + 4 * i);
    end = i + 1 < n ? g32(pack, 8 + 4 * i) : pack.n;
    if (end < at) fail(DAMAGED, "a file");
    return part(pack, at, end - at);
}

/* ---- a character's block (.UNI): its sections, by their number ---- */
#define FRAMES 11
#define TILES 22
#define KINDS 32
typedef struct { BUF s[KINDS]; } BLOCK;

static void open_block(BUF b, BLOCK *k)
{
    u32 n = g32(b, 0), i, j;

    memset(k, 0, sizeof *k);
    if (n > KINDS) fail(DAMAGED, "a character");
    for (i = 0; i < n; i++) {
        u32 e = g32(b, 4 + 4 * i), at = e & 0xFFFFFF, end = b.n;
        for (j = 0; j < n; j++) {
            u32 o = g32(b, 4 + 4 * j), oat = o & 0xFFFFFF;
            if ((oat > at || (oat == at && o >> 24 > e >> 24)) && oat < end) end = oat;
        }
        if (e >> 24 >= KINDS || end < at) fail(DAMAGED, "a character");
        k->s[e >> 24] = part(b, at, end - at);
    }
}

static u32 upto(u32 n, u32 m) { return (n + m - 1) & ~(m - 1); }

static BUF close_block(const BLOCK *k)
{
    u32 size = 0x80, n = 0, i;
    BUF r;

    for (i = 0; i < KINDS; i++) if (k->s[i].p) size += i == TILES ? k->s[i].n : upto(k->s[i].n, 32), n++;
    if (n > 31) fail(DAMAGED, "a character");
    r = room(size);
    memset(r.p, 0xFF, 0x80);
    p32(r, 0, n);
    for (i = n = 0, size = 0x80; i < KINDS; i++) if (k->s[i].p) {
        p32(r, 4 + 4 * n++, i << 24 | size);
        memcpy(r.p + size, k->s[i].p, k->s[i].n);
        size += i == TILES ? k->s[i].n : upto(k->s[i].n, 32);
    }
    return r;
}

/* The frames: the PS2 says them in vertical runs of tiles; the arcade (fighter_draw reads them), a mask of each column and the
 * tiles in order. The smallest of its records that can say it. to 0: only its size */
static u32 frame(BUF s, u32 p, u8 *to)
{
    static u32 cell[256 * 256];         /* by columns; the tile and 1 */
    u32 cols = *in(s, p + 2, 1), rows = *in(s, p + 3, 1), n = 0, low = ~0UL, high = 0, all = cols * rows, i, r, size, kind, wide = rows > 16;
    int follow = 1;
    BUF b;

    memset(cell, 0, all * sizeof *cell);
    if (to) to[0] = s.p[p], to[2] = cols, to[3] = rows;
    for (p += 4; g16(s, p + 2); p += 8) {
        u32 tile = g16(s, p), k = g16(s, p + 2), c = g16(s, p + 4), row = g16(s, p + 6);
        if (c >= cols || row + k > rows) fail(DAMAGED, "a character's frame");
        for (i = 0; i < k; i++) cell[c * rows + row + i] = tile + i + 1;
    }
    if (rows > 32) {                    /* taller than a mask: a word for every cell */
        if (to) for (to[1] = 2, i = 0; i < all; i++) {
            u32 v = cell[i] ? cell[i] - 1 : 0;
            memcpy(to + 4 + 4 * i, &v, 4);
        }
        return 4 + 4 * all;
    }
    for (i = 0; i < all; i++) if (cell[i]) {
        if (n && cell[i] != r + 1) follow = 0;
        r = cell[i];
        n++;
        if (r - 1 < low) low = r - 1;
        if (r - 1 > high) high = r - 1;
    }
    if (!n) low = 0;
    size = 8 + (wide ? 4 * cols : upto(2 * cols, 4));
    kind = follow ? 0 : high - low < 256 ? 9 : 7;
    n = upto(size + (kind == 9 ? n : kind == 7 ? 2 * n : 0), 4);
    if (!to) return n;
    b.p = to;
    b.n = n;
    to[1] = kind + (wide ? 0 : 1);
    p32(b, 4, low);
    for (i = 0; i < cols; i++) {
        u32 mask = 0;
        for (r = 0; r < rows; r++) if (cell[i * rows + r]) {
            u32 v = cell[i * rows + r] - 1 - low;
            mask |= 1UL << r;
            if (kind == 9) to[size++] = v;
            if (kind == 7) p16(b, size, v), size += 2;
        }
        if (wide) p32(b, 8 + 4 * i, mask);
        else p16(b, 8 + 2 * i, mask);
    }
    return n;
}

/* the PS2's block as the arcade wants it: the frames, and each tile's dots in the order of the board's video chip */
static BUF to_arcade(BUF b)
{
    BLOCK k;
    BUF s, r;
    u32 n, i, at;
    int z, order[64];

    open_block(b, &k);
    s = k.s[FRAMES];
    n = g32(s, 0);
    if (n > s.n / 4) fail(DAMAGED, "a character");
    for (i = 0, at = 4 + 4 * n; i < n; i++) at += frame(s, g32(s, 4 + 4 * i), 0);
    r = room(at);
    p32(r, 0, n);
    for (i = 0, at = 4 + 4 * n; i < n; i++) {
        p32(r, 4 + 4 * i, at);
        at += frame(s, g32(s, 4 + 4 * i), r.p + at);
    }
    k.s[FRAMES] = r;

    for (z = 0; z < 64; z++) order[z] = (z >> 1 & 1) | (z >> 2 & 2) | (z >> 3 & 4) | (z & 1) << 3 | (z & 4) << 2 | (z & 16) << 1;
    s = k.s[TILES];
    r = room(s.n);
    if (s.n % 32) fail(DAMAGED, "a character");
#define DOT(i) (s.p[at + order[i] / 2] >> 4 * (order[i] & 1) & 15)
    for (at = 0; at < s.n; at += 32) for (z = 0; z < 64; z += 2) r.p[at + z / 2] = DOT(z) | DOT(z + 1) << 4;
    k.s[TILES] = r;
    return close_block(&k);
}

/* The PS2 draws some effects its own way: their frames have no tiles, only a size, and the picture is among the tiles as one
 * image, row by row, one picture after another. The arcade's Magaki and Shion have those frames, and the same pictures: all of
 * the cartridge's frames then, if there are as many. Geese and EX Kyo, that it does not have: tiles are made of the pictures.
 * What is whole already stays as it is */
#define EMPTY(f, at) (f.p[at + 1] < 2 && f.p[at + 2] * f.p[at + 3] > 4 && !mask_of(f, at))
static u32 mask_of(BUF f, u32 at)       /* 0: no tile in all of it */
{
    u32 n = *in(f, at + 2, 1) * (f.p[at + 3] > 16 ? 4 : 2), i, any = 0;
    for (i = 0; i < n; i++) any |= *in(f, at + 8 + i, 1);
    return any;
}

static u32 dot(BUF tiles, u32 at)       /* of an image that begins with the first tile */
{
    u32 x = at & 7, y = at >> 3 & 7, z = (y & 1) | (x & 1) << 1 | (y & 2) << 1 | (x & 2) << 2 | (y & 4) << 2 | (x & 4) << 3;
    return *in(tiles, (at >> 6) * 32 + z / 2, 1) >> 4 * (z & 1) & 15;
}

static BUF whole(BUF block, const BLOCK *cartridge, int who)
{
    BLOCK k;
    BUF f, t, f2, t2;
    u32 n, i, more = 0, tiles = 0, from = who == 0x2C ? 23433 : 26210, to, end;

    open_block(block, &k);
    f = k.s[FRAMES];
    n = g32(f, 0);
    if (cartridge) {
        if (g32(cartridge->s[FRAMES], 0) != n) return block;
        k.s[FRAMES] = cartridge->s[FRAMES];
        k.s[TILES] = cartridge->s[TILES];
        return close_block(&k);
    }
    if (who != 0x2C && who != 0x2F) return block;
    for (i = 0; i < n; i++) {
        u32 at = g32(f, 4 + 4 * i);
        in(f, at, 8);
        if (EMPTY(f, at)) tiles += f.p[at + 2] * f.p[at + 3], more += 8 + f.p[at + 2] * 4;
    }
    if (!tiles) return block;
    t = k.s[TILES];
    f2 = room(upto(f.n, 4) + more);
    memcpy(f2.p, f.p, f.n);
    to = upto(t.n, 32) / 32;
    t2 = room(32 * (to + tiles));
    memcpy(t2.p, t.p, t.n);
    end = upto(f.n, 4);
    for (i = 0; i < n; i++) {
        u32 at = g32(f, 4 + 4 * i), cols = f.p[at + 2], rows = f.p[at + 3], c, r, d;
        if (!EMPTY(f, at)) continue;
        if (rows > 32) fail(DAMAGED, "a character's frame");
        p32(f2, 4 + 4 * i, end);
        f2.p[end] = f.p[at];
        f2.p[end + 1] = rows <= 16;     /* all the tiles, one after another */
        f2.p[end + 2] = cols;
        f2.p[end + 3] = rows;
        p32(f2, end + 4, to);
        for (c = 0; c < cols; c++) {
            if (rows > 16) p32(f2, end + 8 + 4 * c, rows == 32 ? ~0UL : (1UL << rows) - 1);
            else p16(f2, end + 8 + 2 * c, (1UL << rows) - 1);
            for (r = 0; r < rows; r++, to++) for (d = 0; d < 64; d++) {
                u32 x = d & 7, y = d >> 3, z = (y & 1) | (x & 1) << 1 | (y & 2) << 1 | (x & 2) << 2 | (y & 4) << 2 | (x & 4) << 3;
                t2.p[32 * to + z / 2] |= dot(t, from * 64 + (8 * r + y) * 8 * cols + 8 * c + x) << 4 * (z & 1);
            }
        }
        end += 8 + upto(rows > 16 ? 4 * cols : 2 * cols, 4);
        from += cols * rows;
    }
    f2.n = end;
    k.s[FRAMES] = f2;
    k.s[TILES] = t2;
    return close_block(&k);
}

/* a character of the cartridge with the PS2's states, 643 to 691 of them. The frames must be the same in both; if they are not,
 * all of the PS2's, with the cartridge's sounds */
static BUF with_states(BUF cartridge, BUF ps2, int *same)
{
    static const u8 states[] = { 5, 10, 17, 18 }, sounds[] = { 13, 14, 15, 16 };
    BLOCK a, p;
    u32 n;
    int i;

    open_block(cartridge, &a);
    open_block(to_arcade(ps2), &p);
    n = p.s[TILES].n & ~31UL;
    *same = a.s[TILES].n >= n && !memcmp(a.s[TILES].p, p.s[TILES].p, n) && g32(a.s[FRAMES], 0) == g32(p.s[FRAMES], 0);
    if (*same) {
        for (i = 0; i < 4; i++) a.s[states[i]] = p.s[states[i]];
        return close_block(&a);
    }
    for (i = 0; i < 4; i++) if (a.s[sounds[i]].p) p.s[sounds[i]] = a.s[sounds[i]];
    return whole(close_block(&p), &a, 0);
}

/* Where each row of colours goes. The arcade has six places for a fighter: his own colours in 0, 1 for something else, and four
 * for his effects. The PS2 does not use this, so its added characters have eight of the sixteen bytes and the rest is whatever
 * comes next. { row, place }, no two that are seen together in the same one */
static const u8 places[7][13] = {
    { 1,5, 8,2, 9,3, 10,4 }, { 8,2, 10,3, 11,4, 12,5 }, { 8,2, 9,3, 10,4, 11,5 }, { 8,2, 10,3, 11,4, 13,5 }, { 8,2, 9,3 },
    { 8,2, 9,3, 10,2, 11,5, 12,4, 13,5 }, { 8,2, 9,3, 10,3, 11,4, 12,5, 13,4 },
};

static BUF with_rows(BUF b, int who)
{
    u32 n = upto(b.n, 16), i;
    BUF r = room(n + 16);

    memcpy(r.p, b.p, b.n);
    p16(r, 12, n);
    r.p[n] = 128;
    for (i = 0; places[who][i]; i += 2) r.p[n + places[who][i]] = places[who][i + 1];
    return r;
}

/* ---- the voices: ADX on the disc, the sound chip's 4 bits on the board ---- */
static const u8 *big16(BUF b, u32 at, u32 *v) { const u8 *p = in(b, at, 2); *v = p[0] << 8 | p[1]; return p; }

static short *adx(BUF e, u32 *rate, u32 *total)         /* one channel, blocks of 18 bytes */
{
    u32 start, cut, scale, n = 0, p;
    double a, b, c;
    long c1, c2, h1 = 0, h2 = 0;
    short *to;
    int i, k;

    big16(e, 2, &start);
    big16(e, 16, &cut);
    *rate = big32(e, 8);
    *total = big32(e, 12);
    if (memcmp(in(e, 4, 4), "\3\22\4\1", 4) || !*rate || *total > 65535) fail(DAMAGED, "a voice");
    a = sqrt(2) - cos(2 * 3.14159265358979323846 * cut / *rate);
    b = sqrt(2) - 1;
    c = (a - sqrt((a + b) * (a - b))) / b;
    c1 = (long)floor(c * 8192);
    c2 = (long)floor(c * c * -4096);
    to = (short *)room((*total + 32) * 2).p;
    for (p = start + 4; n < *total; p += 18) {
        big16(e, p, &scale);
        in(e, p, 18);
        for (i = 0; i < 16; i++) for (k = 4; k >= 0; k -= 4) {
            long v = e.p[p + 2 + i] >> k & 15, s = (v & 8 ? v - 16 : v) * (long)(scale + 1) + ((c1 * h1 + c2 * h2) >> 12);
            s = s < -32768 ? -32768 : s > 32767 ? 32767 : s;
            to[n++] = s;
            h2 = h1;
            h1 = s;
        }
    }
    return to;
}

static BUF to_4bits(const short *pcm, u32 n)
{
    static const short scale[8] = { 230, 230, 230, 230, 307, 409, 512, 614 };
    BUF r = room(upto((n + 1) / 2, 4));
    long v = 0, step = 127;
    u32 i;

    memset(r.p + (n + 1) / 2, 0x80, r.n - (n + 1) / 2);
    for (i = 0; i < n; i++) {
        long d = pcm[i] - v, m = MIN(7, labs(d) * 4 / step), k = step * (2 * m + 1) / 8;
        v = d < 0 ? v - k : v + k;
        v = v < -32768 ? -32768 : v > 32767 ? 32767 : v;
        step = step * scale[m] >> 8;
        step = step < 127 ? 127 : step > 24576 ? 24576 : step;
        r.p[i >> 1] |= (m | (d < 0 ? 8 : 0)) << 4 * (i & 1);
    }
    return r;
}

/* a bank (SOSB) laid out as the cartridge's */
static BUF bank(const BUF *sounds, int n)
{
    static const u8 rest[32] = { 0x1f,0,0x1f,0x3c,0,0,0,0,0,0,0,0xf,0x24,0,0xf8,0x1f,0xf8,0x1f,0xf8,0x1f,0xf8,0x1f,0xf8,0x1f,0x19,0x19,0x19,0x19,0,0,0,0 };
    u32 head = 16 + 4 * n, at = head + 64 * n, size = at + 4;
    BUF body[256], r;
    u32 rate[256], total[256];
    int i;

    for (i = 0; i < n; i++) {
        const short *pcm = adx(sounds[i], &rate[i], &total[i]);
        body[i] = to_4bits(pcm, total[i]);
        size += body[i].n;
    }
    r = room(size);
    memcpy(r.p, "SOSB", 4);
    p32(r, 4, 2);
    p32(r, 8, size);
    p32(r, 12, n);
    for (i = 0; i < n; i++) {
        BUF s = part(r, head + 64 * i, 64);
        double semis = 60 - 12 * log2(rate[i] / 44100.0);       /* the note it was recorded as, 60 being 44100 Hz */
        int note = (int)ceil(semis - 0.5), fine = (int)rint((note - semis) * 256);

        if (fine > 127) note--, fine -= 256;
        p32(r, 16 + 4 * i, head + 64 * i);
        memcpy(s.p, "SOSP", 4);
        p16(s, 4, 0x100 | at >> 16);
        p16(s, 6, at & 0xFFFF);
        p16(s, 10, total[i]);
        memcpy(s.p + 12, rest, 32);
        s.p[44] = note;
        s.p[45] = fine;
        memcpy(s.p + 60, "ENDP", 4);
        memcpy(r.p + at, body[i].p, body[i].n);
        at += body[i].n;
    }
    memcpy(r.p + at, "ENDB", 4);
    return r;
}

/* the program of the disc has two tables for each character, voices and effects: { sound, kind, priority, 2 bytes } */
#define ELF_BASE 0xFFF00
#define SOUND_TABLES 0x392240
typedef struct { short n; u8 kind, first; u16 rest; } ROW;

static ROW row(BUF elf, u32 at)
{
    ROW r;
    r.n = g16(elf, at - ELF_BASE);
    r.kind = *in(elf, at - ELF_BASE + 2, 1);
    r.first = *in(elf, at - ELF_BASE + 3, 1);
    r.rest = g16(elf, at - ELF_BASE + 4);
    return r;
}

static BUF sound_table(const ROW *r, int n, int size, const u8 *number, u32 first_adx)
{
    BUF b = room(6 * size);
    int i;

    memset(b.p, 0xFF, b.n);
    for (i = 0; i < n && i < size; i++) {
        BUF t = part(b, 6 * i, 6);
        memset(t.p, 0, 6);
        if (r[i].n < 0 || (!r[i].kind && !r[i].first)) continue;
        p16(t, 0, r[i].kind == 6 ? first_adx + r[i].n : number[r[i].n]);
        t.p[2] = r[i].kind == 6 ? 0 : r[i].kind;
        t.p[3] = r[i].first;
        p16(t, 4, r[i].rest);
    }
    return b;
}

/* On the PS2 an empty row is silence, and here zeros would be "play ADX0000.ADX", the voice of somebody else: 0xFF is nothing. And a
 * character may ask for a row past the end of its voices: there its effects follow. 1: they were not so */
static int rows_right(BUF voices, BUF effects)
{
    static const u8 zeros[6], nothing[6] = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF };
    u32 n = voices.n / 6, i, j;
    int changed = 0;

    while (n && !memcmp(part(voices, 6 * (n - 1), 6).p, nothing, 6)) n--;
    for (i = 0; i < n; i++) if (!memcmp(voices.p + 6 * i, zeros, 6)) memset(voices.p + 6 * i, 0xFF, 6), changed = 1;
    for (j = 0; changed && 6 * (n + j + 1) <= voices.n && 6 * (j + 1) <= effects.n && memcmp(effects.p + 6 * j, nothing, 6); j++) memcpy(voices.p + 6 * (n + j), effects.p + 6 * j, 6);
    return changed;
}

static PLACE afs;                       /* DATA/ZDX/KOFXIBGM.AFS, the music and the voices */

static int voices_of(int i, BUF *list, int most)        /* a piece of it: several ADX */
{
    BUF t = read_at((u64)afs.at * SECTOR + 8 + 8 * i, 8), b;
    int n, k;

    b = read_at((u64)afs.at * SECTOR + g32(t, 0), g32(t, 4));
    n = big32(b, 4);
    if (n < 0 || n > most) fail(DAMAGED, "the voices");
    for (k = 0; k < n; k++) list[k] = part(b, big32(b, 8 + 8 * k), big32(b, 12 + 8 * k));
    return n;
}

/* its sections 13 to 16, and the voices that are read as they are heard, files of their own */
static void sounds(BUF elf, int who, BLOCK *k)
{
    static const u8 pieces[7] = { 137, 140, 143, 146, 152, 149, 155 };   /* three each: all, those read as they are heard, the rest */
    static BUF src[256], use[256], alone[256];
    static ROW rows[2][256];
    u8 number[256];
    int n[2] = { 0, 0 }, count, singles, streamed = 0, kind, i, j;
    u32 at = g32(elf, SOUND_TABLES + 8 * (who + 41) - ELF_BASE), end = g32(elf, SOUND_TABLES + 8 * (who + 41) + 4 - ELF_BASE), first = 0xEA00 + 16 * who;

    for (; at < end && n[0] < 64; at += 8) rows[0][n[0]++] = row(elf, at);
    for (at = end; n[1] < 256 && (rows[1][n[1]] = row(elf, at)).n >= 0; at += 8) n[1]++;
    for (i = 0; i < n[0]; i++) if (rows[0][i].kind == 6) streamed = 1;
    count = voices_of(pieces[who] + (streamed ? 2 : 0), src, 256);
    singles = voices_of(pieces[who] + 1, alone, 256);
    memset(number, 0, sizeof number);
    for (kind = 3; kind < 5; kind++) {
        int used = 0;
        for (i = 0; i < 256; i++) {
            int here = 0;
            for (j = 0; j < n[0] + n[1]; j++) {
                const ROW *r = j < n[0] ? &rows[0][j] : &rows[1][j - n[0]];
                if (r->kind == kind && r->n == i) here = 1;
            }
            if (!here) continue;
            if (i >= count) fail(DAMAGED, "the voices");
            use[used] = src[i];
            number[i] = used++;
        }
        k->s[kind == 3 ? 13 : 15] = bank(use, used);
        /* a sound is only of one kind in a table's row: its number is that of the kind just counted */
        for (j = 0; j < 2; j++) for (i = 0; i < n[j]; i++) {
            ROW *r = &rows[j][i];
            if (r->kind == kind && r->n >= 0) r->n = number[r->n] | 0x4000;
        }
    }
    for (i = 0; i < 256; i++) number[i] = i;
    for (j = 0; j < 2; j++) for (i = 0; i < n[j]; i++) {
        if (rows[j][i].n >= 0x4000) rows[j][i].n -= 0x4000;
        else if (rows[j][i].n >= 0 && rows[j][i].kind != 6 && (rows[j][i].kind || rows[j][i].first)) fail(DAMAGED, "the voices");
    }
    k->s[14] = sound_table(rows[0], n[0], 64, number, first);
    k->s[16] = sound_table(rows[1], n[1], n[1] + 1 > 16 ? n[1] + 1 : 16, number, first);
    rows_right(k->s[14], k->s[16]);
    if (streamed) for (i = 0; i < singles; i++) put(alone[i], "ADX%04X.ADX", (int)first + i);
}

/* ---- pictures ---- */
static u32 spread(u32 v)
{
    u32 r = 0, i;
    for (i = 0; i < 10; i++) r |= (v >> i & 1) << 2 * i;
    return r;
}

static u32 chip(u32 x, u32 y)           /* the place of a dot in the order of the board's video chip */
{
    static u32 t[1024];
    u32 i;
    if (!t[1]) for (i = 0; i < 1024; i++) t[i] = spread(i);
    return t[y] | t[x] << 1;
}

static u32 swapped(u32 c) { return (c & 0x83E0) | (c & 31) << 10 | (c >> 10 & 31); }    /* 1555: red for blue */

/* pieces of 128x128, 16 bits a dot, after a head */
static void squares(BUF from, u32 at, BUF to, u32 head)
{
    u32 i, base;

    for (base = 0; at + base < from.n; base += 32768)
        for (i = 0; i < 16384; i++) p16(to, head + base + 2 * chip(i & 127, i >> 7), swapped(g16(from, at + base + 2 * i)));
}

static BUF portrait(BUF b)
{
    BUF r;

    b = unpack(b);
    r = room(b.n);
    memcpy(r.p, b.p, MIN(64, b.n));
    squares(b, 64, r, 64);
    return pack(r);
}

/* a rectangle of a PS2 picture (blocks of 256x256) into the cartridge's. square: its dots go in the chip's order. Both have
 * heads of 32 bytes */
static void copy(BUF to, BUF from, u32 wide, int square, u32 sx, u32 sy, u32 w, u32 h, u32 dx, u32 dy)
{
    u32 x, y;

    for (y = 0; y < h; y++) for (x = 0; x < w; x++) {
        u32 X = sx + x, Y = sy + y, at = square ? chip(dx + x, dy + y) : (dy + y) * wide + dx + x;
        p16(to, 32 + 2 * at, swapped(g16(from, 32 + 2 * (((((Y >> 8) * (wide >> 8) + (X >> 8)) << 16)) + (Y & 255) * 256 + (X & 255)))));
    }
}

/* what the selects, the life bars and the winner's screen show of the new ones: the cartridge's pictures get it where they have
 * nothing (guest.c looks for it there) */
static void pictures(BUF fight)
{
    BUF ps = unpack_grc(take("DATA/PACK/PS.GRC"), 0), od = unpack_grc(take("DATA/PACK/ORDER.GRC"), 0), big, small, b, p, faces, more;
    u32 k, i;

    b = unpack(own("ps_000.lz"));
    p = piece(ps, 1);
    for (k = 0; k < 7; k++) {
        copy(b, p, 1024, 1, 136 * k, 784, 136, 24, 752 + 136 * (k & 1), 112 + 24 * (k >> 1));
        copy(b, p, 1024, 1, 224 + 56 * k, 728, 56, 56, 280 + 56 * k, 728);
    }
    put(pack(b), "ps_000.lz");
    b = unpack(own("ex_000.lz"));
    copy(b, piece(fight, 1), 1024, 1, 696, 832, 328, 192, 696, 832);
    put(pack(b), "ex_000.lz");
    b = unpack(own("win_000.lz"));
    p = unpack(take("DATA/WIN/WIN_000.LZ"));
    copy(b, p, 1024, 0, 520, 312, 416, 32, 520, 312);
    copy(b, p, 1024, 0, 0, 344, 312, 32, 0, 344);
    put(pack(b), "win_000.lz");

    /* a face of 256x256 in 256 colours for each, and one of 128x128 */
    big = unpack(own("ps_c_00.lz"));
    small = unpack(own("od_c_00.lz"));
    faces = own("FACE.PAL");
    more = room(47 * 512);
    memcpy(more.p, in(faces, 0, 40 * 512), 40 * 512);
    for (k = 0; k < 7; k++) {
        BUF r = room(32 + 65536), dots = part(piece(ps, 48 + k), 32, 65536);
        memcpy(r.p, in(big, 0, 32), 32);
        for (i = 0; i < 65536; i++) r.p[32 + chip(i & 255, i >> 8)] = dots.p[i];
        put(pack(r), "ps_c_%02x.lz", (int)k + 0x29);
        r = room(32 + 32768);
        memcpy(r.p, in(small, 0, 32), 32);
        squares(part(piece(od, 42 + k), 32, 32768), 0, r, 32);
        put(pack(r), "od_c_%02x.lz", (int)k + 0x29);
        dots = part(piece(ps, 55), 512 * (40 + k), 512);        /* the second and third eight of each 32 are the other way round */
        for (i = 0; i < 256; i++) p16(more, 512 * (40 + k) + 2 * i, swapped(g16(dots, 2 * ((i & ~24) | (i & 8) << 1 | (i & 16) >> 1))));
    }
    put(more, "FACE.PAL");
}

/* a character's colours, 16 rows for each choice. The arcade wants the top bit on in all but the first of a row */
static BUF colours(BUF fight, u32 n)
{
    BUF b = piece(fight, n < 40 ? n + 16 : n + 15), r = room(b.n & ~1UL);
    u32 i;

    for (i = 0; i < b.n / 2; i++) p16(r, 2 * i, i & 15 ? g16(b, 2 * i) | 0x8000 : g16(b, 2 * i) & 0x7FFF);
    return r;
}

/* ---- Vans's patch: a piece of the disc it makes, without making it all. VCDIFF (RFC 3284), as xdelta3 writes it ---- */
#ifdef VANS
__asm__(".section .rodata\n.globl _vans_patch\n.globl vans_patch\n_vans_patch:\nvans_patch:\n.incbin \"" VANS "\"\n"
        ".globl _vans_end\n.globl vans_end\n_vans_end:\nvans_end:\n.byte 0\n.balign 16\n.text\n");
extern const u8 vans_patch[], vans_end[];

typedef struct { BUF b; u32 p; } READER;
static u32 byte(READER *r) { return *in(r->b, r->p++, 1); }

static u64 number(READER *r)
{
    u64 n = 0;
    u32 c;
    do n = n << 7 | ((c = byte(r)) & 127); while (c & 128);
    return n;
}

typedef struct { u8 kind, size, mode; } CODE;           /* kind: 0 nothing, 1 add, 2 run, 3 copy */

static CODE code(int kind, int size, int mode) { CODE c; c.kind = kind; c.size = size; c.mode = mode; return c; }

static void make_codes(CODE t[256][2])  /* the default table */
{
    int n = 0, a, c, m;

    memset(t, 0, 256 * sizeof *t);
    t[n++][0] = code(2, 0, 0);
    for (a = 0; a < 18; a++) t[n++][0] = code(1, a, 0);
    for (m = 0; m < 9; m++) for (c = 3; c < 19; c++) t[n++][0] = code(3, c == 3 ? 0 : c, m);
    for (m = 0; m < 6; m++) for (a = 1; a < 5; a++) for (c = 4; c < 7; c++, n++) t[n][0] = code(1, a, 0), t[n][1] = code(3, c, m);
    for (m = 6; m < 9; m++) for (a = 1; a < 5; a++, n++) t[n][0] = code(1, a, 0), t[n][1] = code(3, 4, m);
    for (m = 0; m < 9; m++, n++) t[n][0] = code(3, 4, m), t[n][1] = code(1, 1, 0);
}

static BUF window_of(BUF from, u32 size, BUF data, READER inst, READER addr)
{
    static CODE t[256][2];
    BUF to = room(size);
    READER d;
    u32 near_[4] = { 0 }, same[768] = { 0 }, turn = 0, n = 0, i;

    d.b = data;
    d.p = 0;
    if (!t[0][0].kind) make_codes(t);
    while (inst.p < inst.b.n) {
        const CODE *c = t[byte(&inst)];
        int two;
        for (two = 0; two < 2; two++, c++) {
            u32 k = c->size, at, here = from.n + n;
            if (!c->kind) continue;
            if (!k) k = number(&inst);
            if (k > size - n) fail("The patch with the phrases does not open.");
            if (c->kind == 1) memcpy(to.p + n, in(d.b, d.p, k), k), d.p += k;
            else if (c->kind == 2) memset(to.p + n, byte(&d), k);
            else {
                if (c->mode >= 6) at = same[(c->mode - 6) * 256 + byte(&addr)];
                else {
                    at = number(&addr);
                    if (c->mode == 1) at = here - at;
                    if (c->mode > 1) at += near_[c->mode - 2];
                }
                near_[turn] = same[at % 768] = at;
                turn = (turn + 1) % 4;
                if (at >= here) fail("The patch with the phrases does not open.");
                for (i = 0; i < k; i++) to.p[n + i] = at + i < from.n ? from.p[at + i] : to.p[at + i - from.n];
            }
            n += k;
        }
    }
    if (n != size) fail("The patch with the phrases does not open.");
    return to;
}

static u32 adler(BUF b)
{
    u32 a = 1, c = 0, i;
    for (i = 0; i < b.n; i++) a = (a + b.p[i]) % 65521, c = (c + a) % 65521;
    return c << 16 | a;
}

static BUF vans(u32 sector, u32 size)
{
    u64 want = (u64)sector * SECTOR, at = 0;
    BUF out = room(size);
    READER r;
    u32 what, done = 0;

    r.b.p = (u8 *)vans_patch;
    r.b.n = vans_end - vans_patch;
    r.p = 5;
    what = r.b.p[4];
    if (memcmp(r.b.p, "\xD6\xC3\xC4", 4) || what & 3) fail("The patch with the phrases is of a kind not known.");
    if (what & 4) { u32 n = number(&r); r.p += n; }
    while (r.p < r.b.n && at < want + size) {
        u32 kind = byte(&r), length = 0, n, end, smaller, part_size[3], check = 0, i;
        u64 start = 0;
        BUF piece_[3];

        if (kind & 2) fail("The patch with the phrases is of a kind not known.");
        if (kind & 1) length = number(&r), start = number(&r);
        end = number(&r);
        end += r.p;
        n = number(&r);
        smaller = byte(&r);
        for (i = 0; i < 3; i++) part_size[i] = number(&r);
        if (kind & 4) check = big32(r.b, r.p), r.p += 4;
        if (at + n > want) {
            int since = block_count;
            READER inst, addr;
            BUF b;
            u32 from = want + done - at;
            if (smaller) fail("The patch with the phrases is of a kind not known.");
            for (i = 0; i < 3; i++) piece_[i] = part(r.b, r.p, part_size[i]), r.p += part_size[i];
            inst.b = piece_[1]; inst.p = 0;
            addr.b = piece_[2]; addr.p = 0;
            b = window_of(read_at(start, length), n, piece_[0], inst, addr);
#ifndef DISC_TEST
            /* it is of 8 MB of the disc, with what is between its files and Sony's own, that the PS2 version's folder has not: only for an image.
             * What the pieces are made of is all in the folder */
            if (iso && kind & 4 && adler(b) != check)
                fail("This disc image has been changed: a translation or a mod. The original one is needed (SLPS-25660, Japan).");
#else
            (void)check; (void)adler;
#endif
            i = MIN(n - from, size - done);
            memcpy(out.p + done, b.p + from, i);
            done += i;
            forget(since);
        }
        r.p = end;
        at += n;
    }
    if (done != size) fail("The patch with the phrases does not open.");
    return out;
}
#endif

/* what the winner says: 611 phrases, where the cartridge has 507. The disc has them in Japanese; the rest, and the letters it
 * needs, is Vans's. Without his patch the new ones are empty */
#define PHRASES 611
static void phrases(void)
{
    put(take("DATA/VSTABLE.BIN"), "vstable.bin");
    put(take("DATA/MESWINJ.MES"), "meswinj.mes");
#ifdef VANS
    {
        BUF b, r;
        u32 x, y;

        put(vans(1231364, 83292), "meswine.mes");
        put(vans(1231165, 84928), "meswins.mes");
        put(vans(1231229, 696), "fontcut24s.bin");
        b = unpack(vans(1231207, 45012));               /* 1024x1024 in 16 colours, rows in order */
        r = room(b.n);
        memcpy(r.p, in(b, 0, 96), 96);
        in(b, 96, 1024 * 512);
        for (y = 0; y < 1024; y++) for (x = 0; x < 1024; x++) {
            u32 i = chip(x, y);
            r.p[96 + (i >> 1)] |= (b.p[96 + 512 * y + (x >> 1)] >> 4 * (x & 1) & 15) << 4 * (i & 1);
        }
        put(pack(r), "font24s.lz");
    }
#else
    {
        int s;
        for (s = 0; s < 2; s++) {
            const char *name = s ? "meswins.mes" : "meswine.mes";
            BUF b = own(name), r;
            u32 n = g32(b, 0) / 4, i, more = 4 * (PHRASES - n);

            if (n > PHRASES) fail("%s is not as expected.", name);
            r = room(b.n + more + 2);
            for (i = 0; i < PHRASES; i++) p32(r, 4 * i, i < n ? g32(b, 4 * i) + more : b.n + more);
            memcpy(r.p + 4 * PHRASES, in(b, 4 * n, 0), b.n - 4 * n);
            r.p[b.n + more + 1] = 16;
            put(r, name);
        }
    }
#endif
}

/* ---- all of it ---- */
static void know_the_disc(void)
{
    BUF b;
    u8 head[16] = { 0 };
    PLACE is, none = { 0, 0, 0 };

#ifdef KOFXI_UNITED
    if (!iso) return;
#endif
    look(none, "", 0, &is);             /* the last folder was another disc's */
    if (fread(head, 1, 16, iso) != 16) fail("The file is empty.");
    if (!memcmp(head, "MComprHD", 8)) fail("This is a CHD. For now it has to be an .iso: MAME's chdman makes one out of it (extractdvd).");
    if (!memcmp(head, "CISO", 4) || !memcmp(head, "ZISO", 4) || !memcmp(head, "PK", 2) || !memcmp(head, "7z", 2) || !memcmp(head, "Rar", 3))
        fail("This file is compressed. It has to be the disc's .iso, as it is.");
    if (seek(iso, 0, SEEK_END)) fail("The disc image cannot be read, or it is cut short.");
#ifdef _WIN32
    if (_ftelli64(iso) < 17 * SECTOR)
#else
    if (ftello(iso) < 17 * SECTOR)
#endif
        fail("This is not the image of a disc.");
    b = read_at(16 * SECTOR, SECTOR);
    if (memcmp(b.p, "\1CD001", 6)) fail("This is not a disc image that this program knows. It has to be an .iso.");
    top.at = g32(b, 158);
    top.n = g32(b, 166);
    top.folder = 1;
    if (!find("SLPS_256.60", &is)) {
        char id[12] = "";
        if (find("SYSTEM.CNF", &is)) {
            char *p;
            b = read_at((u64)is.at * SECTOR, MIN(is.n, 1000));          /* BOOT2 = cdrom0:\SLUS_123.45;1 */
            for (p = (char *)b.p; *p && *p != '\\'; p++) {}
            if (*p && strlen(p) > 11) snprintf(id, sizeof id, "%.4s-%.3s%.2s", p + 1, p + 6, p + 10);
        }
        if (id[0]) fail("This disc is another one: %s.\n\nThe Japanese one of The King of Fighters XI for the PS2 is needed: SLPS-25660.", id);
        fail("This disc is not The King of Fighters XI for the PS2 (Japan, SLPS-25660).");
    }
#ifdef VANS
    vans(1231229, 696);                 /* says if the disc has been changed */
#endif
}

static BUF block_of(int n) { return take("DATA/PLA%s/%04X.UNI", n >= 0x18 ? "2" : "", n); }

#define SAY "ADDING THE PS2 CHARACTERS"
static void make_all(void)
{
    BUF elf, fight, b;
    int n, since;

    options_progress(SAY, 0);
    know_the_disc();
    if (!find("DATA/ZDX/KOFXIBGM.AFS", &afs)) fail(DAMAGED, "KOFXIBGM.AFS");
    b = read_at((u64)afs.at * SECTOR, 8);
    if (memcmp(b.p, "AFS", 4) || g32(b, 4) < 158) fail(DAMAGED, "KOFXIBGM.AFS");
#ifdef _WIN32
    mkdir(HALF);
#else
    mkdir(HALF, 0777);
#endif
    elf = take("SLPS_256.60");
    fight = unpack_bcc(take("DATA/PACK/FIGHTA.BCC"));
    since = block_count;
    for (n = 0x29; n < 0x30; n++) {
        BLOCK k;
        int i;

        options_progress(SAY, 2 + (n - 0x29) * 5);
        open_block(to_arcade(block_of(n)), &k);
        k.s[3] = with_rows(k.s[3], n - 0x29);
        sounds(elf, n - 0x29, &k);
        put(whole(close_block(&k), 0, n), "%04X.UNI", n);
        put(colours(fight, n), "%04X.PAL", n);
        for (i = 0; i < 3; i++) put(portrait(take("DATA/WIN/%cBUST%02X.LZ", "SML"[i], n)), "win_c_%c_%02X.lz", "sml"[i], n);
        forget(since);
    }
    /* the script of each state from 304 on, 387 where the cartridge has 339 */
    b = piece(fight, 7);
    if (g16(b, 0) != 387) fail(DAMAGED, "FIGHTA.BCC");
    put(b, "dmg_cmn.dmb");
    options_progress(SAY, 38);
    phrases();
    forget(since);
    for (n = 0; n < 40; n++) {
        char name[16];
        int same;

        options_progress(SAY, 40 + n * 55 / 40);
        sprintf(name, "%04X.UNI", n);
        put(with_states(own(name), block_of(n), &same), name);
        if (!same) put(colours(fight, n), "%04X.PAL", n);
        forget(since);
    }
    options_progress(SAY, 96);
    pictures(fight);                    /* the last one: guest.c looks for one of its files */
}

/* A folder made before whole() or rows_right() was there gets it now, without the disc. The file "made" says what it has: 2 the first, 3 both */
#define MADE FOLDER_GUEST "/made"
static void sign(void)
{
    FILE *f = fopen(MADE, "wb");
    if (f) { fputs("3\n", f); fclose(f); }
}

void guest_mend(void)
{
    static const u8 who[] = { 1, 2, 3, 6, 0x12, 0x14, 0x1A, 0x1C, 0x1F, 0x23, 0x26, 0x27, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F };
    FILE *f = fopen(MADE, "rb");
    char path[40];
    u32 i, has = 1;

    if (f) { if (fscanf(f, "%lu", &has) != 1) has = 1; fclose(f); }
    if (has >= 3) return;
    if (!setjmp(out_of_here)) {
        for (i = 0; i < sizeof who; i++) {
            BLOCK a;
            BUF b, r;
            if (has >= 2 && who[i] < 40) continue;
            sprintf(path, FOLDER_GUEST "/%04X.UNI", who[i]);
            b = file_of(path);
            if (who[i] < 40) open_block(own(path + sizeof FOLDER_GUEST), &a);
            r = has >= 2 || (who[i] > 40 && who[i] != 0x2C && who[i] != 0x2F) ? b : whole(b, who[i] < 40 ? &a : 0, who[i]);
            if (who[i] > 40) {
                open_block(r, &a);
                if (rows_right(a.s[14], a.s[16]) && r.p == b.p) r = close_block(&a);
            }
            if (r.p != b.p) {
                if (!(f = fopen(FOLDER_GUEST "/part", "wb"))) fail("%s cannot be written.", path);
                if (fwrite(r.p, 1, r.n, f) != r.n) { fclose(f); fail("the disk is full."); }
                fclose(f);
                remove(path);
                if (rename(FOLDER_GUEST "/part", path)) fail("%s cannot be written.", path);
            }
            forget(0);
        }
        sign();
        report_note("the folder guest was of an earlier version: it is up to date now");
    } else report_note("the folder guest could not be put up to date: %s", wrong);
    forget(0);
    free(blocks);
    blocks = 0;
}

/* 0, or what is wrong */
const char *disc_read(FILE *f)
{
    double from = report_clock();

    iso = f;
    made = made_files = 0;
    if (!setjmp(out_of_here)) {
        make_all();
        rmdir(FOLDER_GUEST);                 /* an empty one */
        if (rename(HALF, FOLDER_GUEST)) fail("There is a folder \"guest\" already that this program cannot change. Delete it and try again.");
        *wrong = 0;
        sign();
        report_note("the folder guest is made: %lu files, checksum %08lX%s, %.1f s", made_files, made,
                    made == 0xB7225EBAUL ? " (the good one)" : "", (report_clock() - from) / 1000);
    } else report_note("the PS2 disc: %s", wrong);
    forget(0);
    free(blocks);
    blocks = 0;
    return *wrong ? wrong : 0;
}
