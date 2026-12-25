#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Reads a piece of what an .xdelta patch makes, without making it all: a VCDIFF (RFC 3284) as xdelta3 writes them, with its
sections in LZMA or as they are.

  piece(patch, source, offset, size)    patch: its bytes; source: the original, an open file
"""
import lzma
import os
import zlib


class Reader:
    def __init__(self, b, p=0):
        self.b, self.p = b, p

    def byte(self):
        self.p += 1
        return self.b[self.p - 1]

    def number(self):
        n = 0
        while True:
            c = self.byte()
            n = n << 7 | c & 127
            if c < 128:
                return n

    def take(self, n):
        self.p += n
        return self.b[self.p - n:self.p]


def code_table():
    """the default one: (type, size, mode) twice; types 0 nothing, 1 add, 2 run, 3 copy"""
    none = (0, 0, 0)
    t = [((2, 0, 0), none)] + [((1, n, 0), none) for n in range(18)]
    t += [((3, n, m), none) for m in range(9) for n in [0] + list(range(4, 19))]
    t += [((1, a, 0), (3, c, m)) for m in range(6) for a in range(1, 5) for c in range(4, 7)]
    t += [((1, a, 0), (3, 4, m)) for m in range(6, 9) for a in range(1, 5)]
    t += [((3, 4, m), (1, 1, 0)) for m in range(9)]
    return t


TABLE = code_table()


def window(r, source, source_at, size, data, inst, addr):
    """one window's bytes. source: read(offset, size) of the original"""
    out, data, inst, addr = bytearray(), Reader(data), Reader(inst), Reader(addr)
    near, turn, same = [0] * 4, 0, [0] * 768
    while inst.p < len(inst.b):
        for kind, n, mode in TABLE[inst.byte()]:
            if not kind:
                continue
            n = n or inst.number()
            if kind == 1:
                out += data.take(n)
            elif kind == 2:
                out += data.take(1) * n
            else:
                here = r + len(out)
                if mode >= 6:
                    at = same[(mode - 6) * 256 + addr.byte()]
                else:
                    at = addr.number()
                    at = at if mode == 0 else here - at if mode == 1 else near[mode - 2] + at
                near[turn] = same[at % 768] = at
                turn = (turn + 1) % 4
                if at + n <= r:
                    out += source(source_at + at, n)
                else:                               # from this same window, and it may be still being written
                    for i in range(at, at + n):
                        out += source(source_at + i, 1) if i < r else out[i - r:i - r + 1]
    if len(out) != size:
        raise ValueError('a window of the patch does not open')
    return bytes(out)


def piece(patch, source, offset, size):
    r = Reader(patch)
    if r.take(4) != b'\xd6\xc3\xc4\0':
        raise ValueError('not an .xdelta')
    what = r.byte()
    packed = what & 1 and r.byte()
    if packed not in (0, 2) or what & 2:
        raise ValueError('an .xdelta of a kind not known')
    if what & 4:
        r.take(r.number())
    # each of the three kinds of section is one LZMA stream cut in pieces, a piece for each window
    streams = [lzma.LZMADecompressor() for _ in range(3)] if packed else None

    def read(at, n):
        source.seek(at)
        b = source.read(n)
        if len(b) != n:
            raise ValueError('the original is cut short')
        return b

    at, out = 0, b''
    while r.p < len(patch) and at < offset + size:
        kind = r.byte()
        length, start = (r.number(), r.number()) if kind & 3 else (0, 0)
        if kind & 2:
            raise ValueError('an .xdelta of a kind not known')
        end = r.number() + r.p
        n = r.number()
        smaller = r.byte()
        sizes = [r.number() for _ in range(3)]
        check = int.from_bytes(r.take(4), 'big') if kind & 4 else None
        parts = [r.take(k) for k in sizes]
        for i in range(3):
            if smaller >> i & 1:
                p = Reader(parts[i])
                want = p.number()
                b = b''
                more = p.b[p.p:]
                while len(b) < want:
                    b += streams[i].decompress(more, want - len(b))
                    more = b''
                parts[i] = b
        if at + n > offset:
            b = window(length, read, start, n, *parts)
            if check is not None and zlib.adler32(b) != check and not os.environ.get('VCDIFF_ANY'):
                raise ValueError('the original is not the one the patch is for')
            out += b[max(0, offset - at):offset + size - at]
        r.p, at = end, at + n
    return out
