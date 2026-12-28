/* Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md */
/* unzip.c - see unzip.h */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "unzip.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

unsigned zip_crc32(const unsigned char *p, unsigned n)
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

int zip_inflate(FILE *f, unsigned packed, unsigned char *out, unsigned size)
{
    BITS *b = calloc(1, sizeof *b);
    int ok = 0;

    if (b) b->f = f, b->left = packed, ok = inflate(b, out, size);
    free(b);
    return ok;
}
