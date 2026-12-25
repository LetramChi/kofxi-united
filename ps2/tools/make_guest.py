#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Makes the folder "guest" of the trial port: the PS2 version's added characters for the arcade's game, and the arcade's own
characters with the states those send them to (thrown, on fire...), which the cartridge's do not have.

  make_guest.py [KOF XI.iso] [DATA_FOLDER]

With nothing given it looks for "data" next to itself and asks for the image. Needs nothing but Python 3. What it writes is
the game's data, from the player's own disc and cartridge: never share it nor commit it.
"""
import hashlib
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import arcadechar
import extract_extras as disc
import unifile
import vcdiff

ADDED = {0x29: 'Mai', 0x2A: 'Robert', 0x2B: 'Mr. Big', 0x2C: 'Geese', 0x2D: 'Hotaru', 0x2E: 'Tung', 0x2F: 'EX Kyo'}
STATES = (5, 10, 17, 18)            # what the PS2 made longer in every character: 643 states to 691


# Where each row of colours goes. The arcade has six places for a fighter: his own colours in 0, 1 for something else, and four
# for his effects. The PS2 takes the colours straight from the file and does not use this, so its added characters have eight of
# the sixteen bytes and the rest is whatever comes next. {row: place}, no two that are seen together in the same one
ROWS = {0x29: {1: 5, 8: 2, 9: 3, 10: 4}, 0x2A: {8: 2, 10: 3, 11: 4, 12: 5}, 0x2B: {8: 2, 9: 3, 10: 4, 11: 5},
        0x2C: {8: 2, 10: 3, 11: 4, 13: 5}, 0x2D: {8: 2, 9: 3}, 0x2E: {8: 2, 9: 3, 10: 2, 11: 5, 12: 4, 13: 5},
        0x2F: {8: 2, 9: 3, 10: 3, 11: 4, 12: 5, 13: 4}}


def with_rows(b, n):
    """section 3 with the table of the rows whole, at its end"""
    b += b'\0' * (-len(b) & 15)
    return b[:12] + struct.pack('<H', len(b)) + b[14:] + bytes([128] + [ROWS[n].get(i, 0) for i in range(1, 16)])


def unpack(b):
    """the game's compression (f_8C0EBEEC)"""
    left, = struct.unpack_from('<i', b)
    size, out, p = left, bytearray(), 4
    while left > 0:
        flags = b[p]
        p += 1
        for i in range(8):
            if p >= len(b):
                break
            c = b[p]
            p += 1
            if flags << i & 128:
                n = c & 15 or 16
                back = 16 - (c >> 4)
                for _ in range(n):
                    out.append(out[-back])
                left -= n
            else:
                out.append(c)
                left -= 1
    return bytes(out[:size])


def unpack_bcc(b):
    """the PS2's own (func_001A44B0): a byte with its two top bits on is a copy, its length and then how far back"""
    size, = struct.unpack_from('<I', b)
    out, p = bytearray(), 4
    while True:
        c = b[p]
        p += 1
        if c & 0xC0 != 0xC0:
            out.append(c)
            continue
        n = c & 63
        if not n:
            break
        back = b[p]
        p += 1
        if n == 1:
            out.append(back)
        else:
            for _ in range(n):
                out.append(out[-back])
    if len(out) != size:
        raise SystemExit('A file of the disc does not open.')
    return bytes(out)


def fight_files(pack):
    """what is in FIGHTA.BCC, once unpacked"""
    n, = struct.unpack_from('<I', pack)
    at = struct.unpack_from('<%dI' % n, pack, 4) + (len(pack),)
    return [pack[at[i]:at[i + 1]] for i in range(n)]


def reactions(files):
    """dmg_cmn.dmb: the script of each state from 304 on, 387 where the cartridge has 339"""
    if struct.unpack_from('<H', files[7])[0] != 387:
        raise SystemExit('The reactions are not where they should be.')
    return files[7]


def colours(files, n):
    """the colours of a character, 16 rows for each choice. The disc's DATA/PAL2 has others, older, with the rows in another
    order: the game does not read them. The arcade wants the top bit on in all but the first of a row"""
    b = files[n + 16 if n < 40 else n + 15]
    c = struct.unpack('<%dH' % (len(b) // 2), b)
    return struct.pack('<%dH' % len(c), *(v | 0x8000 if i & 15 else v & 0x7FFF for i, v in enumerate(c)))


def pack(b):
    """the same, with nothing repeated: bigger, but any reader opens it"""
    return struct.pack('<I', len(b)) + b''.join(b'\0' + b[i:i + 8] for i in range(0, len(b), 8))


def spread(v):
    return sum((v >> i & 1) << 2 * i for i in range(7))


ORDER = [spread(y) | spread(x) << 1 for y in range(128) for x in range(128)]


def portrait(b):
    """pieces of 128x128: rows to the chip's order, blue on top to red on top"""
    b = unpack(b)
    out = [b[:64]]
    for at in range(64, len(b), 32768):
        px = struct.unpack_from('<16384H', b, at)
        r = [0] * 16384
        for i, c in zip(ORDER, px):
            r[i] = c & 0x83E0 | (c & 31) << 10 | c >> 10 & 31
        out.append(struct.pack('<16384H', *r))
    return pack(b''.join(out))


def twiddled(x, y, _bits=[sum((v >> i & 1) << 2 * i for i in range(10)) for v in range(1024)]):
    return _bits[y] | _bits[x] << 1


def swap(c):
    """1555: red for blue"""
    return c & 0x83E0 | (c & 31) << 10 | c >> 10 & 31


def unpack_grc(b):
    """the same compression as the .BCC, without the size"""
    out, p = bytearray(), 0
    while p < len(b):
        c = b[p]
        p += 1
        if c & 0xC0 != 0xC0:
            out.append(c)
            continue
        n = c & 63
        if not n:
            break
        back = b[p]
        p += 1
        if n == 1:
            out.append(back)
        else:
            for _ in range(n):
                out.append(out[-back])
    return bytes(out)


def patch(own, ps2, wide, square, moves):
    """an arcade picture (GBIX and PVRT heads, 32 bytes) with pieces of the PS2's (the same, then blocks of 256x256):
    (from x, y, width, height, to x, y). square: in the chip's order"""
    out = bytearray(own)
    for sx, sy, w, h, dx, dy in moves:
        for y in range(h):
            for x in range(w):
                X, Y = sx + x, sy + y
                c, = struct.unpack_from('<H', ps2, 32 + 2 * (((Y >> 8) * (wide >> 8) + (X >> 8) << 16) + (Y & 255) * 256 + (X & 255)))
                at = twiddled(dx + x, dy + y) if square else (dy + y) * wide + dx + x
                struct.pack_into('<H', out, 32 + 2 * at, swap(c))
    return bytes(out)


PHRASES = 611                       # the cartridge has the first 507


def phrases(own, take, vans, write):
    """what the winner says. The disc has it all in Japanese; English and Spanish, with the letters it needs, are Vans's (The
    King of Fighters XI International, https://github.com/vans1belmont/kofxi-international), out of his patch. vans(sector,
    size): a file of the disc it makes, or None without the patch: then the new phrases are empty"""
    write('vstable.bin', take('DATA/VSTABLE.BIN'))
    write('meswinj.mes', take('DATA/MESWINJ.MES'))
    if vans:
        write('meswine.mes', vans(1231364, 83292))
        write('meswins.mes', vans(1231165, 84928))
        write('fontcut24s.bin', vans(1231229, 696))
        b = unpack(vans(1231207, 45012))
        r = bytearray(len(b) - 96)              # 1024x1024, 16 colours: rows to the chip's order
        for y in range(1024):
            row = b[96 + 512 * y:608 + 512 * y]
            if any(row):
                for x in range(1024):
                    c = row[x >> 1] >> 4 * (x & 1) & 15
                    if c:
                        i = twiddled(x, y)
                        r[i >> 1] |= c << 4 * (i & 1)
        write('font24s.lz', pack(b[:96] + bytes(r)))
        return
    for lang in 'es':
        b = own('meswin%s.mes' % lang)
        n = struct.unpack_from('<I', b)[0] // 4
        more = 4 * (PHRASES - n)
        at = [o + more for o in struct.unpack_from('<%dI' % n, b)] + [len(b) + more] * (PHRASES - n)
        write('meswin%s.mes' % lang, struct.pack('<%dI' % PHRASES, *at) + b[4 * n:] + b'\0\x10')


def pictures(own, take, fight, write):
    """what the selects, the life bars and the winner's screen show of the added characters. own(name): a file of the
    cartridge; the cartridge's pictures get theirs where they have nothing"""
    ps, od = fight_files(unpack_grc(take('DATA/PACK/PS.GRC'))), fight_files(unpack_grc(take('DATA/PACK/ORDER.GRC')))
    # the select: names and faces. port/src/guest.c looks for them there
    write('ps_000.lz', pack(patch(unpack(own('ps_000.lz')), ps[1], 1024, True, [
        m for k in range(7) for m in ((136 * k, 784, 136, 24, 752 + 136 * (k & 1), 112 + 24 * (k >> 1)),
                                      (224 + 56 * k, 728, 56, 56, 280 + 56 * k, 728))])))
    write('ex_000.lz', pack(patch(unpack(own('ex_000.lz')), fight[1], 1024, True, [(696, 832, 328, 192, 696, 832)])))
    write('win_000.lz', pack(patch(unpack(own('win_000.lz')), unpack(take('DATA/WIN/WIN_000.LZ')), 1024, False,
                                   [(520, 312, 416, 32, 520, 312), (0, 344, 312, 32, 0, 344)])))
    # a face of 256x256 in 256 colours for each, and one of 128x128
    big, small = unpack(own('ps_c_00.lz'))[:32], unpack(own('od_c_00.lz'))[:32]
    order = [twiddled(x, y) for y in range(256) for x in range(256)]
    colours8 = own('FACE.PAL')[:40 * 512]
    for k in range(7):
        r = bytearray(65536)
        for i, c in zip(order, ps[48 + k][32:32 + 65536]):
            r[i] = c
        write('ps_c_%02x.lz' % (0x29 + k), pack(big + bytes(r)))
        r = [0] * 16384
        for i, c in zip(ORDER, struct.unpack_from('<16384H', od[42 + k], 32)):
            r[i] = swap(c)
        write('od_c_%02x.lz' % (0x29 + k), pack(small + struct.pack('<16384H', *r)))
        c = struct.unpack_from('<256H', ps[55], 512 * (40 + k))
        # the PS2 keeps the second and third eight of each 32 the other way round
        colours8 += struct.pack('<256H', *(swap(c[i & ~24 | (i & 8) << 1 | (i & 16) >> 1]) for i in range(256)))
    write('FACE.PAL', colours8)


class Afs:
    def __init__(self, read):
        self.read = read
        sign, n = struct.unpack('<4sI', read(0, 8))
        if sign != b'AFS\0':
            raise SystemExit('The sound file is not an AFS.')
        self.table = struct.unpack('<%dI' % (2 * n), read(8, 8 * n))

    def piece(self, i):
        b = self.read(*self.table[2 * i:2 * i + 2])
        n, = struct.unpack_from('>I', b, 4)
        return [b[o:o + z] for o, z in struct.iter_unpack('>II', b[8:8 + 8 * n])]


def with_states(own, ps2):
    """a character of the cartridge with the PS2's states. The frames must be the same in both"""
    a, p = dict(unifile.sections(own)), dict(unifile.sections(unifile.to_arcade(ps2)))
    n = len(p[unifile.TILES]) // 32 * 32
    if a[unifile.TILES][:n] == p[unifile.TILES][:n] and a[unifile.FRAMES][:4] == p[unifile.FRAMES][:4]:
        for t in STATES:
            a[t] = p[t]
        return unifile.join(a), True
    for t in (13, 14, 15, 16):      # all of the PS2's, with the cartridge's sounds
        if t in a:
            p[t] = a[t]
    return unifile.join(p), False


def run(argv):
    here = os.path.dirname(os.path.abspath(sys.argv[0]))
    image = argv[0] if argv else disc.split_answer(disc.ask_image())[0]
    data = argv[1] if len(argv) > 1 else os.path.join(here, 'data')
    if not os.path.isfile(image):
        raise SystemExit('There is no such file: %s' % image)
    if not os.path.isdir(data):
        raise SystemExit('There is no "data" folder here: put this next to it, where the port is.')
    out = os.path.join(os.path.dirname(os.path.abspath(data)), 'guest')
    os.makedirs(out, exist_ok=True)
    own = {n.upper(): os.path.join(data, n) for n in os.listdir(data)}

    def write(name, b):
        with open(os.path.join(out, name), 'wb') as f:
            f.write(b)

    with open(image, 'rb') as f:
        f.seek(16 * disc.SECTOR)
        pvd = f.read(disc.SECTOR)
        if pvd[:6] != b'\x01CD001':
            raise SystemExit('Not a disc image with sectors of 2048 bytes: %s' % image)
        files = {name: (at, n) for name, at, n in disc.walk(f, *disc.record(pvd[156:190]))}
        if disc.BOOT_ELF not in files:
            raise SystemExit('This is not KOF XI for the PS2 (Japan).')

        def take(name):
            at, n = files[name]
            f.seek(at * disc.SECTOR)
            return f.read(n)

        def sound(o, n):
            f.seek(files[disc.SOUNDS][0] * disc.SECTOR + o)
            return f.read(n)

        elf, afs = take(disc.BOOT_ELF), Afs(sound)
        block = lambda n: take('DATA/PLA%s/%04X.UNI' % ('2' if n >= 0x18 else '', n))
        fight = fight_files(unpack_bcc(take('DATA/PACK/FIGHTA.BCC')))
        for n, who in ADDED.items():
            print('%-8s' % who, end=' ', flush=True)
            secs = dict(unifile.sections(unifile.to_arcade(block(n))))
            secs[3] = with_rows(secs[3], n)
            first = arcadechar.PIECES[n]
            more, adx = arcadechar.sound_sections(n, [afs.piece(first + i) for i in range(3)], elf, 0xEA00 + 16 * (n - 0x29))
            secs.update(more)
            write('%04X.UNI' % n, unifile.join(secs))
            write('%04X.PAL' % n, colours(fight, n))
            for name, b in adx.items():
                write(name, b)
            for k in 'SML':
                write('win_c_%s_%02X.lz' % (k.lower(), n), portrait(take('DATA/WIN/%sBUST%02X.LZ' % (k, n))))
            print('ready')
        write('dmg_cmn.dmb', reactions(fight))
        def cart(name):
            if name.upper() not in own:
                raise SystemExit('%s is not in the data folder' % name)
            with open(own[name.upper()], 'rb') as g:
                return g.read()

        pictures(cart, take, fight, write)
        patch_file = next((os.path.join(d, n) for d in (here, os.path.join(here, 'kofxi_guest')) if os.path.isdir(d)
                           for n in sorted(os.listdir(d)) if n.lower().endswith('.xdelta')), None)
        vans = None
        if patch_file:
            with open(patch_file, 'rb') as g:
                delta = g.read()
            if hashlib.sha256(delta).hexdigest() != '8c43463abbfb638a424eabddf9fc54028f9e2728a577442714e5a6c6543b2677':
                raise SystemExit('This is not the patch it knows: %s' % patch_file)
            vans = lambda sector, n: vcdiff.piece(delta, f, sector * disc.SECTOR, n)
            try:
                vans(1231229, 696)
                print('English and Spanish phrases by Vans, from The King of Fighters XI International')
            except ValueError as e:         # another dump of the disc
                print('Without the English and Spanish phrases: %s' % e)
                vans = None
        phrases(cart, take, vans, write)
        print("The cartridge's characters:", end=' ', flush=True)
        whole = []
        for n in range(40):
            name = '%04X.UNI' % n
            if name not in own:
                print('\n  %s is not in the data folder' % name)
                continue
            with open(own[name], 'rb') as g:
                b, same = with_states(g.read(), block(n))
            write(name, b)
            print('%02X%s' % (n, '' if same else '*'), end=' ', flush=True)
            if not same:
                write('%04X.PAL' % n, colours(fight, n))
                whole.append(n)
        print()
        if whole:
            print('* drawn differently on the PS2: taken from it whole')
    size = sum(os.path.getsize(os.path.join(out, n)) for n in os.listdir(out))
    print('\nDone: %d files, %.0f MB\n%s' % (len(os.listdir(out)), size / 1e6, out))


if __name__ == '__main__':
    alone = len(sys.argv) < 2
    code = 0
    try:
        run(sys.argv[1:])
    except SystemExit as e:
        print(e.code)
        code = 1
    except (OSError, struct.error, IndexError, KeyError) as e:
        print('Error: %r' % e)
        code = 1
    if alone:
        input('\nPress Enter to close.')
    sys.exit(code)
