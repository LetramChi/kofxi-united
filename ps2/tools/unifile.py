#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Reads a character's block (.UNI) of the PS2 disc and writes it with the arcade's kind of frames.

  unifile.py info FILE.UNI                       its sections, and a check of every frame
  unifile.py sheet FILE.UNI FILE.PAL OUT.png     some of its frames, to look at (needs Pillow)
  unifile.py arcade FILE.UNI OUT.UNI             the same block, frames and tiles as the arcade's

The format is in docs/ps2-extras.md. What it reads and writes is the game's data: never commit it.
"""
import struct
import sys

FRAMES, TILES = 11, 22


def sections(b):
    n, = struct.unpack_from('<I', b)
    order = sorted((e & 0xFFFFFF, e >> 24) for e in struct.unpack_from('<%dI' % n, b, 4))
    ends = [o for o, _ in order[1:]] + [len(b)]
    return [(t, b[o:e]) for (o, t), e in zip(order, ends)]


def frames(s):
    """(kind, columns, rows, {(column, row): tile}) of each frame, from the PS2's vertical runs"""
    n, = struct.unpack_from('<I', s)
    for p in struct.unpack_from('<%dI' % n, s, 4):
        _, kind, cols, rows = s[p:p + 4]
        p += 4
        cells = {}
        while True:
            tile, count = struct.unpack_from('<HH', s, p)
            if not count:
                break
            col, row = struct.unpack_from('<HH', s, p + 4)
            p += 8
            for k in range(count):
                cells[col, row + k] = tile + k
        yield kind, cols, rows, cells


def arcade_frame(cols, rows, cells):
    """the smallest of the arcade's records that can say it (fighter_draw of kofxi-atomiswave reads them)"""
    if rows > 32:                   # taller than a mask: kind 2, a word for every cell
        return struct.pack('<4B', 0, 2, cols, rows) + b''.join(
            struct.pack('<I', cells.get((c, r), 0)) for c in range(cols) for r in range(rows))
    tiles = [cells[c] for c in sorted(cells)]
    base = min(tiles, default=0)
    wide = rows > 16
    masks = [sum(1 << r for r in range(rows) if (c, r) in cells) for c in range(cols)]
    mask = struct.pack('<%d%s' % (cols, 'I' if wide else 'H'), *masks)
    mask += b'\0' * (-len(mask) & 3)
    if tiles == list(range(base, base + len(tiles))):
        kind, body = (0 if wide else 1), b''
    elif max(tiles, default=0) - base < 256:
        kind, body = (9 if wide else 10), bytes(t - base for t in tiles)
    else:
        kind, body = (7 if wide else 8), struct.pack('<%dH' % len(tiles), *[t - base for t in tiles])
    r = struct.pack('<4BI', 0, kind, cols, rows, base) + mask + body
    return r + b'\0' * (-len(r) & 3)


def read_arcade(s, p):
    """the way back, to check"""
    _, kind, cols, rows = s[p:p + 4]
    if kind == 2:
        w = struct.unpack_from('<%dI' % (cols * rows), s, p + 4)
        return cols, rows, {(i // rows, i % rows): t for i, t in enumerate(w) if t}
    base, = struct.unpack_from('<I', s, p + 4)
    p += 8
    wide = kind in (0, 7, 9)
    masks = struct.unpack_from('<%d%s' % (cols, 'I' if wide else 'H'), s, p)
    q = p + (cols * 4 if wide else (cols + 1 >> 1) * 4)
    cells, k = {}, 0
    for c, m in enumerate(masks):
        for r in range(rows):
            if m >> r & 1:
                d = k if kind in (0, 1) else s[q + k] if kind in (9, 10) else struct.unpack_from('<H', s, q + 2 * k)[0]
                cells[c, r] = base + d
                k += 1
    return cols, rows, cells


def twiddle(s):
    """the PS2's tiles, rows in order, in the order of the board's video chip"""
    # which of the 64 pixels goes in each place: the bits of y and x interleaved, y first
    order = [(z & 1) | (z >> 1 & 2) | (z >> 2 & 4) for z in range(64)]
    order = [order[z] * 8 + order[z >> 1] for z in range(64)]
    out = bytearray(len(s))
    for t in range(0, len(s), 32):
        px = [n for v in s[t:t + 32] for n in (v & 15, v >> 4)]
        out[t:t + 32] = bytes(px[order[i]] | px[order[i + 1]] << 4 for i in range(0, 64, 2))
    return bytes(out)


def join(secs):
    """a block out of {section: bytes}"""
    out, table = b'', []
    for t in sorted(secs):
        table.append(t << 24 | 0x80 + len(out))
        out += secs[t] + (b'' if t == TILES else b'\0' * (-len(secs[t]) & 31))
    head = struct.pack('<I%dI' % len(table), len(table), *table)
    return head + b'\xff' * (0x80 - len(head)) + out


def to_arcade(b):
    secs = dict(sections(b))
    src = list(frames(secs[FRAMES]))
    body, offs = b'', []
    for p, (_, cols, rows, cells) in zip(struct.unpack_from('<%dI' % len(src), secs[FRAMES], 4), src):
        offs.append(4 + 4 * len(src) + len(body))
        body += secs[FRAMES][p:p + 1] + arcade_frame(cols, rows, cells)[1:]       # the first byte: its row of colours
    secs[FRAMES] = struct.pack('<I%dI' % len(offs), len(offs), *offs) + body
    for o, (_, cols, rows, cells) in zip(offs, src):
        if read_arcade(secs[FRAMES], o) != (cols, rows, cells):
            sys.exit('a frame does not read back')
    secs[TILES] = twiddle(secs[TILES])
    return join(secs)


def main(a):
    if len(a) < 3 or a[1] not in ('info', 'sheet', 'arcade') or len(a) != {'info': 3, 'sheet': 5, 'arcade': 4}[a[1]]:
        sys.exit(__doc__)
    b = open(a[2], 'rb').read()
    d = dict(sections(b))
    tiles = d[TILES]
    fr = list(frames(d[FRAMES]))
    if a[1] == 'info':
        for t, s in sections(b):
            print('section %2d  %8d bytes' % (t, len(s)))
        used = {t for f in fr for t in f[3].values()}
        bad = sum(c >= f[1] or r >= f[2] or t * 32 >= len(tiles) for f in fr for (c, r), t in f[3].items())
        print('%d frames, %d of %d tiles used, %d out of place' % (len(fr), len(used), len(tiles) // 32, bad))
    elif a[1] == 'arcade':
        o = to_arcade(b)
        open(a[3], 'wb').write(o)
        print('%d frames, %d bytes (the PS2\'s: %d)' % (len(fr), len(o), len(b)))
    else:
        from PIL import Image
        pal = struct.unpack_from('<16H', open(a[3], 'rb').read())
        rgb = [((c >> 10 & 31) * 255 // 31, (c >> 5 & 31) * 255 // 31, (c & 31) * 255 // 31) for c in pal]
        sheet = Image.new('RGB', (1200, 800), (70, 90, 110))
        x = y = h = 0
        for _, cols, rows, cells in fr[::max(1, len(fr) // 60)]:
            if x + cols * 8 > 1200:
                x, y, h = 0, y + h, 0
            for (c, r), t in cells.items():
                for i, v in enumerate(tiles[t * 32:t * 32 + 32]):
                    for k, n in enumerate((v & 15, v >> 4)):
                        X, Y = x + c * 8 + i % 4 * 2 + k, y + r * 8 + i // 4
                        if n and Y < 800:
                            sheet.putpixel((X, Y), rgb[n])
            x += cols * 8
            h = max(h, rows * 8)
        sheet.save(a[4])


if __name__ == '__main__':
    main(sys.argv)
