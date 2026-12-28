#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Takes every picture out of your own disc of KOF XI (PS2, Japan), sorted by what it is, with a page to look at them.

  images.py KOFXI.iso [-o images] [--sprites]

The disc image, or a folder with what it has (DATA/...). It writes PNG files and index.html: open it with any browser, it needs
no server and no network. --sprites: each frame of each character too, some 27000: about a minute and 150 MB in all.

Needs numpy (pip install numpy). What it writes is the game's: it is for you, never commit it or share it.
"""
import argparse
import json
import os
import struct
import sys
import time
import zlib

import numpy as np

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import extract_extras as disc  # noqa: E402
import unifile  # noqa: E402
from make_guest import unpack, unpack_bcc, unpack_grc  # noqa: E402

NAMES = ('ASH,OSWALD,SHEN WOO,ELISABETH,DUO LON,BENIMARU,TERRY,KIM,DUCK KING,RYO,YURI,KING,B. JENET,GATO,TIZOC,RALF,CLARK,WHIP,'
         "ATHENA,KENSOU,MOMOKO,VANESSA,MARY,RAMON,MALIN,KASUMI,EIJI,K',KULA,MAXIMA,KYO,IORI,SHINGO,GAI,HAYATE,ADELHEID,SILBER,"
         'JAZU,SHION,MAGAKI,MAI,MAI,ROBERT,MR. BIG,GEESE,HOTARU,TUNG,EX KYO').split(',')


def character(n):
    return NAMES[n].title().replace("K'", 'K') if n < len(NAMES) else 'Other %02X' % n


# ---- the pictures: h x w x 4, red, green, blue, how much there is ----

def tiles(a, h, w, down, across):
    return a.reshape(down, across, h, w).transpose(0, 2, 1, 3).reshape(down * h, across * w)


def from16(a):
    a = a.astype(np.uint16)
    return np.stack([(a & 31) * 255 // 31, (a >> 5 & 31) * 255 // 31, (a >> 10 & 31) * 255 // 31, (a >> 15) * 255], -1).astype(np.uint8)


def from32(a):
    """the console's: 128 is all of it"""
    return np.stack([a & 255, a >> 8 & 255, a >> 16 & 255, np.minimum((a >> 24) * 2, 255)], -1).astype(np.uint8)


ORDER = np.arange(256)
ORDER = (ORDER & 0xE7) | (ORDER & 8) << 1 | (ORDER & 16) >> 1       # how the console keeps 256 colours


def pvr(b):
    """GBIX, PVRT: 16 or 32 bits, in tiles of 256"""
    kind, _, w, h = struct.unpack_from('<BBxxHH', b, 24)
    size = {0: 2, 2: 4}.get(kind)
    if not size or not 8 <= w <= 2048 or not 8 <= h <= 2048 or len(b) < 32 + w * h * size:
        return None
    a = np.frombuffer(b, '<u2' if size == 2 else '<u4', w * h, 32)
    tw, th = min(w, 256), min(h, 256)
    a = tiles(a, th, tw, h // th, w // tw)
    return from16(a) if size == 2 else from32(a)


def maz(b):
    """'maz': 16 or 32 bits, in tiles, and its name"""
    tw, th = struct.unpack_from('<HH', b, 16)
    across, down = b[20], b[21]
    n, size = tw * th * across * down, {0: 2, 2: 4}.get(b[24])
    if not n or not size or len(b) < 64 + n * size:
        return None
    a = tiles(np.frombuffer(b, '<u2' if size == 2 else '<u4', n, 64), th, tw, down, across)
    return from16(a) if size == 2 else from32(a)


def indexed(b, at, w, h):
    """256 colours and then the dots"""
    return from32(np.frombuffer(b, '<u4', 256, at)[ORDER][np.frombuffer(b, np.uint8, w * h, at + 1024).reshape(h, w)])


def indexed_all(b):
    """one after another: 640 x 480 or 256 x 512, whichever begins with colours after it"""
    def colours(at):
        if at + 1024 > len(b):
            return at == len(b)
        return bool(np.isin(np.frombuffer(b, '<u4', 256, at) >> 24, (0, 0x20, 0x40, 0x60, 0x80)).all())
    at = 0
    while at + 1024 + 256 * 512 <= len(b) and colours(at):
        big = at + 1024 + 640 * 480
        w, h = (640, 480) if big <= len(b) and (len(b) - big) % (1024 + 256 * 512) == 0 and colours(big) else (256, 512)
        yield indexed(b, at, w, h)
        at += 1024 + w * h


def entries(b):
    """a file of files: how many, where each begins (the byte on top says something else)"""
    if len(b) < 16:
        return None
    n, = struct.unpack_from('<I', b)
    if not 1 <= n <= 600 or 4 + 4 * n > len(b):
        return None
    e = struct.unpack_from('<%dI' % n, b, 4)
    at = [x & 0xFFFFFF if n < 16 else x for x in e]
    if any(x >= y for x, y in zip(at, at[1:])) or at[0] < 4 + 4 * n or at[-1] >= len(b):
        return None
    return [(x >> 24, b[p:q]) for x, p, q in zip(e, at, at[1:] + [len(b)])]


def open_one(b):
    """as it is, or once unpacked"""
    if b[:4] in (b'GBIX', b'maz\2'):
        return b
    if b[5:9] in (b'GBIX', b'maz\2'):
        return unpack(b)
    return None


def inside(b, depth=0):
    """every picture in these bytes that says it is one, with its name if it has it"""
    one = open_one(b)
    if one:
        p = maz(one) if one[:4] == b'maz\2' else pvr(one)
        if p is not None:
            yield (one[48:64].split(b'\0')[0].decode('ascii', 'replace') if one[:4] == b'maz\2' else ''), p
        return
    if depth < 3:
        for _, e in entries(b) or []:
            yield from inside(e, depth + 1)


def stage(b):
    """a stage's: 256 colours of 16 bits, and the pictures of 512 across"""
    e = entries(b)
    if not e:
        return
    pal = np.stack([np.arange(256)] * 3 + [np.full(256, 255)], -1).astype(np.uint8)
    if len(e[0][1]) == 512:
        pal = from16(np.frombuffer(e.pop(0)[1], '<u2')[ORDER])
    for _, x in e:
        w = 512 if len(x) >= 512 * 256 else 256 if len(x) >= 65536 else 128
        h = len(x) // w
        if h >= 16:
            yield '', pal[np.frombuffer(x, np.uint8, w * h).reshape(h, w)]


def large(b):
    """GALLERY: how many tiles of 128, how large it is, and the dots in 32 bits"""
    across, down, w, h = struct.unpack_from('<4I', b)
    if not across or not down:
        raise ValueError('nothing in it')
    yield '', from32(tiles(np.frombuffer(b, '<u4', across * down * 16384, 16), 128, 128, down, across))[:h, :w]


def screen(b):
    yield '', from32(tiles(np.frombuffer(b, '<u4', 640 * 512, 0), 128, 128, 4, 5))[:448]


# ---- what each file is ----

def sort(path, b):
    """(folder, name, picture) of each one in a file"""
    d, _, f = path.upper().partition('DATA/')[2].rpartition('/')
    stem, _, ext = f.partition('.')
    top = d.split('/')[0]

    def named(kind, pictures, name=stem):
        for i, (own, p) in enumerate(pictures):
            yield kind, (own.rsplit('.', 1)[0] if own else name) + ('' if own else '_%02d' % i), p

    if top == 'WIN':
        kind = {'L': 'Portraits/Large', 'M': 'Portraits/Medium', 'S': 'Portraits/Small'}.get(stem[0]) if stem[1:5] == 'BUST' else None
        if kind:
            for _, p in inside(b):
                yield kind, '%s %s' % (stem[5:], character(int(stem[5:], 16))), p
        elif ext == 'LZ':
            yield from named('Backgrounds/Winner' if stem.startswith('BG') else 'Screens/Winner', ((stem, p) for _, p in inside(b)))
    elif top == 'BG' and ext == 'LZ':
        yield from named('Stages', stage(unpack(b)))
    elif top == 'GALLERY' and ext == 'GRC':
        yield from named('Gallery/' + {'CHA': 'Characters', 'END': 'Endings'}.get(stem[:3], 'Art'), ((stem, p) for _, p in large(unpack_grc(b))))
    elif top in ('LOGO', 'PLUS') and ext == 'DAT':
        yield from named('Logos' if top == 'LOGO' else 'Characters unlocked', ((stem, p) for _, p in screen(b)))
    elif top in ('MENU', 'MISSION0', 'MISSION1', 'BBM') and ext == 'GRC':
        u = unpack_grc(b)
        kind = {'MENU': 'Menus', 'BBM': 'Menus'}.get(top, 'Challenges')
        parts = [x for _, x in entries(u) or [(0, u)]]
        yield from named(kind, (('', p) for x in parts for p in indexed_all(x)))
    elif top == 'PACK':
        u = unpack_bcc(b) if ext == 'BCC' else unpack_grc(b)
        yield from named({'FIGHT': 'Fight', 'FIGHTA': 'Fight', 'PS': 'Select screen', 'ORDER': 'Order select'}.get(stem, 'Screens/Loading'), inside(u))
        if stem == 'PS':
            for name, p in select_faces(u):
                yield 'Select screen/Faces', name, p
    elif top == 'DEMO':
        u = unpack_grc(b) if ext == 'GRC' else b
        yield from named('Story/' + {'ABOSS': 'After the boss', 'BBOSS': 'Before the boss', 'MBOSS': 'Middle boss', 'END': 'Endings'}.get(d.split('/')[-1], stem.title()), inside(u))
    elif top in ('CONT', 'OVER', 'RAND', 'RANKING') and ext == 'LZ':
        yield from named('Screens/' + {'CONT': 'Continue', 'OVER': 'Game over', 'RAND': 'New challenger', 'RANKING': 'Ranking'}[top], ((stem, p) for _, p in inside(b)))


def select_faces(u):
    """the select's faces: 256 x 256, their numbers one by one, and all their colours in the last part"""
    parts = [x for _, x in entries(u) or []]
    if len(parts) != 56:
        return
    pal = np.frombuffer(parts[55], '<u2').reshape(-1, 256)
    for i, p in enumerate(pal):
        n = i if i < 40 else i + 1      # 40 is not in the game
        yield '%02X %s' % (n, character(n)), from16(p)[ORDER][np.frombuffer(parts[8 + i], np.uint8, 65536, 32).reshape(256, 256)]


def sprites(b, pal):
    """the frames of a character, with the first of its colours"""
    s = dict(unifile.sections(b))
    dots = np.frombuffer(s[unifile.TILES], np.uint8)
    dots = dots[:len(dots) // 32 * 32].reshape(-1, 8, 4)
    dots = np.stack([dots & 15, dots >> 4], -1).reshape(-1, 8, 8)
    c = np.frombuffer(pal, '<u2', 16) | 0x8000
    c = from16(c).copy()
    c[0] = 0
    for i, (_, across, down, cells) in enumerate(unifile.frames(s[unifile.FRAMES])):
        if not cells:
            continue
        a = np.zeros((down * 8, across * 8), np.uint8)
        for (x, y), t in cells.items():
            if t < len(dots) and x < across and y < down:
                a[y * 8:y * 8 + 8, x * 8:x * 8 + 8] = dots[t]
        yield i, c[a]


def png(name, p):
    h, w, _ = p.shape
    if p[..., 3].min() == 255:
        p, kind = p[..., :3], 2
    else:
        kind = 6
    rows = np.zeros((h, 1 + w * p.shape[2]), np.uint8)
    rows[:, 1:] = p.reshape(h, -1)

    def chunk(t, d):
        return struct.pack('>I', len(d)) + t + d + struct.pack('>I', zlib.crc32(t + d))
    with open(name, 'wb') as f:
        f.write(b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, kind, 0, 0, 0)) + chunk(b'IDAT', zlib.compress(rows.tobytes(), 6)) + chunk(b'IEND', b''))


def files(source):
    """(path, how to read it) of the disc or the folder"""
    if os.path.isdir(source):
        for root, _, names in os.walk(source):
            for n in names:
                p = os.path.join(root, n)
                q = p.replace(os.sep, '/').upper()
                if '/DATA/' in q:
                    yield q[q.rindex('/DATA/') + 1:], (lambda p=p: open(p, 'rb').read())
        return
    f = open(source, 'rb')
    f.seek(16 * 2048)
    first = f.read(2048)
    if first[1:6] != b'CD001':
        sys.exit('%s is not a disc image.' % source)
    lba, size = disc.record(first[156:190])

    def read(at, n):
        f.seek(at * 2048)
        return f.read(n)
    for name, at, n in list(disc.walk(f, lba, size)):
        yield name, (lambda at=at, n=n: read(at, n))


def clean(s):
    return ''.join(c if c.isalnum() or c in ' ._-()' else '_' for c in s).strip()


def main():
    a = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    a.add_argument('disc')
    a.add_argument('-o', '--out', default='images')
    a.add_argument('--sprites', action='store_true')
    a = a.parse_args()
    every = dict(files(a.disc))
    if not any(p.startswith('DATA/') for p in every):
        sys.exit('There is no DATA folder in it.')
    began, made, seen, failed = time.time(), [], set(), []

    def save(kind, name, p):
        if not p[..., 3].any():             # nothing to see
            return
        folder = '/'.join(clean(k) for k in kind.split('/'))
        name = clean(name) or 'picture'
        n, i = name, 2
        while (folder, n.lower()) in seen:
            n, i = '%s (%d)' % (name, i), i + 1
        seen.add((folder, n.lower()))
        os.makedirs(os.path.join(a.out, folder), exist_ok=True)
        png(os.path.join(a.out, folder, n + '.png'), p)
        made.append([folder, n, int(p.shape[1]), int(p.shape[0])])

    for path in sorted(every):
        if not path.startswith('DATA/'):
            continue
        try:
            for kind, name, p in sort(path, every[path]()) if path.split('/')[1] not in ('PL', 'PL2', 'PLA', 'PLA2', 'ZDX') else ():
                save(kind, name, p)
        except Exception as e:      # one bad file does not stop the others
            failed.append(path)
            print('%s: %s' % (path, e), file=sys.stderr)
        if a.sprites and path.split('/')[1] in ('PL', 'PL2') and path.endswith('.UNI'):
            n = int(path[-8:-4], 16)
            pal = every.get('DATA/PAL%s/%04X.PAL' % ('2' if n >= 24 else '', n))
            if pal:
                print('sprites: %s' % character(n), flush=True)
                for i, p in sprites(every[path](), pal()):
                    save('Sprites/%02X %s' % (n, character(n)), '%04d' % i, p)
    with open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'images.html'), encoding='utf-8') as f:
        page = f.read()
    with open(os.path.join(a.out, 'index.html'), 'w', encoding='utf-8') as f:
        f.write(page.replace('/*LIST*/[]', json.dumps(made, ensure_ascii=False, separators=(',', ':')).replace('</', '<\\/')))
    print('%d pictures in %s, %d seconds. Open %s' % (len(made), a.out, time.time() - began, os.path.join(a.out, 'index.html')))


if __name__ == '__main__':
    main()
