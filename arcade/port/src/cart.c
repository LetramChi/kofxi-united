/* cart.c - the first time, the cartridge's files out of the player's own kofxi.zip (the set of MAME and
 * Flycast) and into the data folder: nothing else has to be done to play.
 *
 * The seven data ROMs are looked for by their CRC, whatever they are called; the program ROM is not
 * needed, so a set with a changed one will do. They are encrypted: the cipher was worked out by Andreas
 * Naive and Olivier Galibert for MAME (awboard.cpp, BSD-3-Clause; see NOTICE.md), and this is a C
 * version of it for KOF XI's key. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include "system.h"
#include "window.h"
#include "united.h"
#include "options.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;

#define ROMS 7
#ifndef ROM_SIZE
#define ROM_SIZE 0x2000000
#endif

static const u32 crcs[ROMS] = { 0x7F9D6AF9, 0x1AE40AFA, 0x8C5E3BFD, 0xBA97F80C, 0x3C747067, 0xCB81E5F5, 0x164F6329 };
static u8 *roms[ROMS];

static u32 le16(const u8 *p) { return p[0] | p[1] << 8; }
static u32 le32(const u8 *p) { return le16(p) | le16(p + 2) << 16; }

u32 port_crc32(const u8 *p, u32 n)
{
    static u32 t[256];
    u32 c = 0xFFFFFFFF, i, j;

    if (!t[1]) for (i = 0; i < 256; i++) {
        for (j = 0, c = i; j < 8; j++) c = c & 1 ? c >> 1 ^ 0xEDB88320 : c >> 1;
        t[i] = c;
    }
    for (c = 0xFFFFFFFF; n--; ) c = t[(c ^ *p++) & 255] ^ c >> 8;
    return ~c;
}

/* ---- deflate (RFC 1951): from the file, as it goes ---- */
typedef struct {
    FILE *f;
    u32 left;                           /* bytes of the file not read yet */
    u8 in[65536];
    u32 at, n;
    u32 bits;
    int count, bad;
} BITS;

typedef struct { u16 count[16], symbol[288]; } CODES;

static u32 take(BITS *b, int n)         /* up to 16 bits */
{
    u32 v;

    while (b->count < n) {
        if (b->at == b->n) {
            b->at = 0;
            b->n = fread(b->in, 1, b->left < sizeof b->in ? b->left : sizeof b->in, b->f);
            b->left -= b->n;
            if (!b->n) { b->bad = 1; return 0; }
        }
        b->bits |= (u32)b->in[b->at++] << b->count;
        b->count += 8;
    }
    v = b->bits & ((1UL << n) - 1);
    b->bits >>= n;
    b->count -= n;
    return v;
}

static int make_codes(CODES *c, const u8 *len, int n)
{
    u16 at[16];
    int i, room = 1;

    memset(c->count, 0, sizeof c->count);
    for (i = 0; i < n; i++) c->count[len[i]]++;
    c->count[0] = 0;
    for (i = 1; i < 16; i++) if ((room = room * 2 - c->count[i]) < 0) return 0;
    for (at[1] = 0, i = 1; i < 15; i++) at[i + 1] = at[i] + c->count[i];
    for (i = 0; i < n; i++) if (len[i]) c->symbol[at[len[i]]++] = i;
    return 1;
}

static int symbol(BITS *b, const CODES *c)
{
    int code = 0, first = 0, index = 0, i;

    for (i = 1; i < 16; i++) {
        code |= take(b, 1);
        if (b->bad) return -1;
        if (code - first < c->count[i]) return c->symbol[index + code - first];
        index += c->count[i];
        first = (first + c->count[i]) << 1;
        code <<= 1;
    }
    return -1;
}

static int inflate(BITS *b, u8 *out, u32 size)
{
    static const u16 len_base[29] = { 3,4,5,6,7,8,9,10,11,13,15,17,19,23,27,31,35,43,51,59,67,83,99,115,131,163,195,227,258 };
    static const u8 len_bits[29] = { 0,0,0,0,0,0,0,0,1,1,1,1,2,2,2,2,3,3,3,3,4,4,4,4,5,5,5,5,0 };
    static const u16 far_base[30] = { 1,2,3,4,5,7,9,13,17,25,33,49,65,97,129,193,257,385,513,769,1025,1537,2049,3073,4097,6145,
                                      8193,12289,16385,24577 };
    static const u8 order[19] = { 16,17,18,0,8,7,9,6,10,5,11,4,12,3,13,2,14,1,15 };
    CODES *lit = malloc(sizeof *lit), *far_ = malloc(sizeof *far_);
    u32 at = 0;
    int last, ok = lit && far_;

    do {
        int kind, i;
        u8 len[320];

        if (!ok) break;
        last = take(b, 1);
        kind = take(b, 2);
        if (kind == 0) {
            u32 n;
            b->bits = 0;                /* what is left of the byte; whole ones cannot be waiting */
            b->count = 0;
            n = take(b, 16);
            if ((take(b, 16) ^ n) != 0xFFFF || n > size - at) { ok = 0; break; }
            while (n-- && !b->bad) out[at++] = take(b, 8);
        } else if (kind == 3) {
            ok = 0;
            break;
        } else {
            if (kind == 1) {
                for (i = 0; i < 288; i++) len[i] = i < 144 ? 8 : i < 256 ? 9 : i < 280 ? 7 : 8;
                make_codes(lit, len, 288);
                memset(len, 5, 30);
                make_codes(far_, len, 30);
            } else {
                int nlit = take(b, 5) + 257, nfar = take(b, 5) + 1, n = take(b, 4) + 4;
                memset(len, 0, 19);
                for (i = 0; i < n; i++) len[order[i]] = take(b, 3);
                if (nlit > 286 || nfar > 30 || !make_codes(lit, len, 19)) { ok = 0; break; }
                for (i = 0; i < nlit + nfar; ) {
                    int s = symbol(b, lit), v = 0;
                    if (s < 0) { ok = 0; break; }
                    if (s < 16) { len[i++] = s; continue; }
                    if (s == 16) {
                        if (!i) { ok = 0; break; }
                        v = len[i - 1];
                        n = take(b, 2) + 3;
                    } else {
                        n = s == 17 ? take(b, 3) + 3 : take(b, 7) + 11;
                    }
                    if (i + n > nlit + nfar) { ok = 0; break; }
                    while (n--) len[i++] = v;
                }
                if (!ok || !make_codes(lit, len, nlit) || !make_codes(far_, len + nlit, nfar)) { ok = 0; break; }
            }
            for (;;) {
                int s = symbol(b, lit);
                u32 n, d;
                if (s < 0 || s > 285) { ok = 0; break; }
                if (s == 256) break;
                if (s < 256) {
                    if (at == size) { ok = 0; break; }
                    out[at++] = s;
                    continue;
                }
                n = len_base[s - 257] + take(b, len_bits[s - 257]);
                if ((s = symbol(b, far_)) < 0 || s > 29) { ok = 0; break; }
                d = far_base[s] + take(b, s < 4 ? 0 : s / 2 - 1);
                if (d > at || n > size - at) { ok = 0; break; }
                for (; n--; at++) out[at] = out[at - d];
            }
        }
    } while (ok && !last && !b->bad);
    free(lit);
    free(far_);
    return ok && !b->bad && at == size;
}

/* ---- the zip: which of its files are the seven ROMs ---- */
static const char *read_zip(FILE *f)    /* 0, or what is wrong */
{
    u8 tail[65557], h[46], l[30];
    u32 size, n, i, at = 0;
    int entries, found = 0, k;
    long end;

    fseek(f, 0, SEEK_END);
    size = ftell(f);
    n = size < sizeof tail ? size : sizeof tail;
    fseek(f, size - n, SEEK_SET);
    if (fread(tail, 1, n, f) != n) return "The file cannot be read.";
    for (end = (long)n - 22; end >= 0 && memcmp(tail + end, "PK\5\6", 4); end--) {}
    if (end < 0) return "This is not a zip file (7z files have to be made into a zip).";
    entries = le16(tail + end + 10);
    at = le32(tail + end + 16);
    for (i = 0; i < (u32)entries; i++) {
        u32 packed, where, method;
        fseek(f, at, SEEK_SET);
        if (fread(h, 1, 46, f) != 46 || memcmp(h, "PK\1\2", 4)) return "The zip is damaged.";
        at += 46 + le16(h + 28) + le16(h + 30) + le16(h + 32);
        for (k = 0; k < ROMS && crcs[k] != le32(h + 16); k++) {}
        if (k == ROMS || roms[k] || le32(h + 24) != ROM_SIZE) continue;
        options_progress("READING THE ROMS", found * 100 / ROMS);
        method = le16(h + 10);
        packed = le32(h + 20);
        where = le32(h + 42);
        fseek(f, where, SEEK_SET);
        if (fread(l, 1, 30, f) != 30 || memcmp(l, "PK\3\4", 4)) return "The zip is damaged.";
        fseek(f, where + 30 + le16(l + 26) + le16(l + 28), SEEK_SET);
        if (!(roms[k] = malloc(ROM_SIZE))) return "There is not enough memory to read the zip.";
        if (method == 0) {
            if (fread(roms[k], 1, ROM_SIZE, f) != ROM_SIZE) return "The zip is damaged.";
        } else if (method == 8) {
            BITS *b = calloc(1, sizeof *b);
            int ok = 0;
            if (b) { b->f = f; b->left = packed; ok = inflate(b, roms[k], ROM_SIZE); }
            free(b);
            if (!ok) return "The zip is damaged.";
        } else {
            return "The zip is packed in a way this program does not know. Make it again as a normal zip.";
        }
        if (port_crc32(roms[k], ROM_SIZE) != crcs[k]) return "The zip is damaged: a ROM does not have its checksum.";
        found++;
    }
    return found == ROMS ? 0 : "This zip does not have the seven data ROMs of The King of Fighters XI (ax3201m01 to ax3207m01).";
}

/* ---- the cipher ---- */
static u32 swap(u32 v, const u8 *from)  /* bit 15 of the answer is bit from[0] */
{
    u32 r = 0;
    int i;
    for (i = 0; i < 16; i++) r |= (v >> from[i] & 1) << (15 - i);
    return r;
}

/* For KOF XI's key, 0xD3. A word is its bits in another order, mixed with those of its address,
 * and four pieces of the result go through a table each. */
static void decrypt(u8 *rom)
{
    static const u8 word[16] = { 10,3,13,9,4,14,8,1,6,15,5,0,2,11,7,12 }, address[16] = { 13,5,2,14,10,9,4,15,11,6,1,12,8,7,3,0 };
    static const u8 s0[32] = { 9,15,28,7,13,24,2,23,21,1,22,16,18,8,17,31,27,6,30,12,4,20,5,19,0,25,3,29,10,14,11,26 };
    static const u8 s1[16] = { 5,2,13,11,8,6,12,1,4,3,0,10,14,15,7,9 }, s2[16] = { 11,6,10,0,12,1,8,14,2,9,13,3,7,4,15,5 };
    static const u8 s3[8] = { 1,5,6,2,4,7,3,0 };
    static u16 *t;
    u16 *p = (u16 *)rom;
    u32 i, v;

    if (!t) {
        if (!(t = malloc(3 * 65536 * sizeof *t))) return;
        for (v = 0; v < 65536; v++) {
            t[v] = swap(v, word);
            t[65536 + v] = swap(v, address);
            t[131072 + v] = (s3[v >> 13] << 13 | s2[v >> 9 & 15] << 9 | s1[v >> 5 & 15] << 5 | s0[v & 31]) ^ 0x4BE3;
        }
    }
    for (i = 0; i < ROM_SIZE / 2; i++) p[i] = t[131072 + (t[p[i]] ^ t[65536 + (i & 0xFFFF)])];
}

/* ---- the cartridge's file system: a directory of 64 bytes an entry, then the files ---- */
static const char *write_files(const char *folder)
{
    char path[700], name[49];
    u32 n, i;

    if (memcmp(roms[0], "G1ROM FILESYSTEM", 16)) return "The ROMs do not have the cartridge's directory.";
    n = le32(roms[0] + 16);
    if (n * 64 + 64 > ROM_SIZE) return "The ROMs do not have the cartridge's directory.";
    for (i = 1; i <= n; i++) {
        const u8 *e = roms[0] + i * 64;
        u32 at = le32(e + 8), size = le32(e + 12);
        FILE *f;

        if (i % 24 == 0) options_progress("PREPARING THE GAME", i * 100 / n);
        memcpy(name, e + 16, 48);
        name[48] = 0;
        if (!*name || *name == '.') continue;
        if (strpbrk(name, "/\\:") || size > ROMS * ROM_SIZE || at > ROMS * ROM_SIZE - size) return "The cartridge's directory is damaged.";
        snprintf(path, sizeof path, "%s/%s", folder, name);
        if (!(f = fopen(path, "wb"))) return "The data folder cannot be written. Is the game in a folder of your own?";
        while (size) {
            u32 k = ROM_SIZE - at % ROM_SIZE;
            if (k > size) k = size;
            if (fwrite(roms[at / ROM_SIZE] + at % ROM_SIZE, 1, k, f) != k) {
                fclose(f);
                return "The disk is full: the game needs 250 MB.";
            }
            at += k;
            size -= k;
        }
        if (fclose(f)) return "The disk is full: the game needs 250 MB.";
    }
    return 0;
}

static int make_folder(const char *name)
{
#ifdef _WIN32
    return mkdir(name);
#else
    return mkdir(name, 0777);
#endif
}

int cart_new;                           /* it has just been made */

/* 0 when the data folder is there; otherwise what to tell the player */
const char *cart_prepare(void)
{
    static const char *const places[] = { "kofxi.zip", "roms/kofxi.zip", "rom/kofxi.zip" };
    char half[600];
    const char *wrong = 0;
    FILE *f = 0;
    DIR *d;
    int i;

    if ((d = opendir(port_data))) {
        closedir(d);
        return 0;
    }
    cart_new = 1;
    for (i = 0; i < 3 && !f; i++) f = fopen(places[i], "rb");
    for (;;) {
        /* it is not next to the game, or that one will not do: the player says where it is */
        if (!f && !(f = window_pick(PICK_ROM)))
#ifdef KOFXI_UNITED
            return "";                  /* he does not want to: back to the PS2 version */
#else
            return wrong ? wrong : "The game needs your kofxi.zip, the ROM set that MAME and Flycast use. It is not included.\n\n"
                                   "Open the game again to choose it, or put it in the same folder.";
#endif
        wrong = read_zip(f);
        fclose(f);
        f = 0;
        if (!wrong) break;
        for (i = 0; i < ROMS; i++) {
            free(roms[i]);
            roms[i] = 0;
        }
        if (!window_can_pick) return wrong;
#ifdef KOFXI_UNITED
        if (united->only_ready) wrong = "That is not the Atomiswave game that is needed, or it is damaged.";        /* NETPLAY asks */
#endif
        window_error(wrong);
    }
    for (i = 0; i < ROMS; i++) {
        options_progress("PREPARING THE GAME", 0);
        decrypt(roms[i]);
    }
    /* under another name until all of it is written */
    snprintf(half, sizeof half, "%s.part", port_data);
#ifdef KOFXI_UNITED
    make_folder("data");
#endif
    make_folder(half);
    wrong = write_files(half);
    if (!wrong && rename(half, port_data)) wrong = "The data folder cannot be made. Is the game in a folder of your own?";
    for (i = 0; i < ROMS; i++) {
        free(roms[i]);
        roms[i] = 0;
    }
    return wrong;
}
