#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Takes out of a KOF XI (PS2, SLPS-25660) disc image the files needed to study the added characters and stages, into a zip.

  python extract_extras.py "path/to/KOF XI.iso"          the sample: Mai, Ash and one stage of each kind (about 12 MB)
  python extract_extras.py "path/to/KOF XI.iso" --all    the seven added characters and the eight 3D stages (about 45 MB)
  python extract_extras.py "path/to/KOF XI.iso" --select  the pictures of the selects: small faces and names (a few MB)
  python extract_extras.py "path/to/KOF XI.iso" --fight  every character's block and the fight's common data (about 40 MB)
  python extract_extras.py "path/to/KOF XI.iso" --sounds the added characters' voices (about 6 MB)

With no image given it looks for one next to itself, and then asks. Only reads the image. Needs nothing but Python 3.
"""
import fnmatch
import os
import struct
import sys
import zipfile

SECTOR = 2048
SOUNDS = 'DATA/ZDX/KOFXIBGM.AFS'
BOOT_ELF = 'SLPS_256.60'


def character(n):
    second = '2' if n >= 0x18 else ''           # the disc keeps the characters from 0x18 on in PL2, PLA2 and PAL2
    return ['DATA/PL%s/%04X.UNI' % (second, n), 'DATA/PLA%s/%04X.UNI' % (second, n), 'DATA/PAL%s/%04X.PAL' % (second, n),
            'DATA/WIN/?BUST%02X.LZ' % n]


COMMON = ['DATA/PAL/ATTR.PAL', 'DATA/PAL/DEF.PAL', 'DATA/PAL/EFC.PAL', 'DATA/SKILL.DAT', 'DATA/COMMAND.BIN']
STAGE_2D = ['DATA/BG/BG00.BIN', 'DATA/BG/GP_00.LZ', 'DATA/BG/ST_00_DT.PK']
SAMPLE = character(0x29) + character(0x00) + ['DATA/BG_BIN/KOF_01.BIN'] + STAGE_2D + COMMON
ALL = [p for n in [0x00] + list(range(0x29, 0x30)) for p in character(n)] + ['DATA/BG_BIN/KOF_0?.BIN'] + STAGE_2D + COMMON


# the select's, order's, loading's and fight's own pictures: the added characters' small faces and names
SELECT = ['DATA/PACK/*.GRC', 'DATA/BBM/*.GRC', 'DATA/MENU/*.GRC', 'DATA/WIN/WIN_*.LZ', 'DATA/RANKING/*.LZ', 'DATA/FIX.BIN',
          'DATA/*.MES']
FIGHT = ['DATA/PACK/FIGHT*.BCC', 'DATA/PLA*/*.UNI', 'DATA/PAL2/00[23]?.PAL', 'DATA/WIN/?BUST2[9A-F].LZ']


def record(rec):
    return struct.unpack_from('<I', rec, 2)[0], struct.unpack_from('<I', rec, 10)[0]


def walk(f, lba, size, base='', depth=0):
    """every file of an ISO 9660 directory: (path, sector, bytes)"""
    f.seek(lba * SECTOR)
    data = f.read(size)
    pos = 0
    while pos < len(data):
        length = data[pos]
        if length == 0:                         # nothing more in this sector
            pos = (pos // SECTOR + 1) * SECTOR
            continue
        rec = data[pos:pos + length]
        pos += length
        ident = rec[33:33 + rec[32]]
        if ident in (b'\0', b'\1'):             # the directory itself and its parent
            continue
        name = base + ident.decode('ascii', 'replace').split(';')[0].upper()
        at, n = record(rec)
        if rec[25] & 2:
            if depth < 8:
                yield from walk(f, at, n, name + '/', depth + 1)
        else:
            yield name, at, n


def sounds(f, at, n, out):
    """DATA/ZDX/KOFXIBGM.AFS holds the music and the voices: its list, and the added characters' banks"""
    def read(o, size):
        f.seek(at * SECTOR + o)
        return f.read(size)
    sign, count = struct.unpack('<4sI', read(0, 8))
    if sign != b'AFS\0' or not 0 < count < 65536:
        raise SystemExit('The sound file is not an AFS.')
    table = read(8, count * 8 + 8)
    entries = [struct.unpack_from('<II', table, i * 8) for i in range(count)]
    noff, nsize = struct.unpack_from('<II', table, count * 8)
    names = [''] * count
    if nsize >= count * 48 and noff + nsize <= n:
        d = read(noff, count * 48)
        names = [d[i * 48:i * 48 + 32].split(b'\0')[0].decode('ascii', 'replace') for i in range(count)]
    lines = []
    for i, (o, size) in enumerate(entries):
        lines.append('%5d %10d %9d  %-32s %s\n' % (i, o, size, names[i], read(o, 32).hex() if size else ''))
    order = [i for i in range(count) if names[i].upper().startswith('NBC_') and entries[i][1]]
    if not order:
        raise SystemExit('The added characters are not in the sound file.')
    kept = 0
    part = out + '.part'
    with zipfile.ZipFile(part, 'w', zipfile.ZIP_DEFLATED) as z:
        z.writestr('sounds.txt', ''.join(lines))
        for i in order:
            o, size = entries[i]
            z.writestr('%05d.bin' % i, read(o, size))
            kept += 1
    os.replace(part, out)
    print('\nDone: %d pieces listed, %d kept, %.1f MB\n%s' % (count, kept, os.path.getsize(out) / 1e6, out))


def ask_image():
    here = os.path.dirname(os.path.abspath(__file__))
    found = sorted({os.path.join(d, n) for d in (here, os.getcwd()) for n in os.listdir(d) if n.lower().endswith('.iso')})
    if len(found) == 1:
        return found[0]
    return input('Drag the .iso here (--sounds or --all may follow) and press Enter: ')


def split_answer(text):
    """what was typed or dragged: (path, options)"""
    text, options = text.strip(), []
    while True:
        for o in ('--sounds', '--all'):
            if text.endswith(o):
                text = text[:-len(o)].rstrip()
                options.append(o)
                break
        else:
            return text.removeprefix('& ').strip().strip('"\''), options


def run(argv):
    paths = [a for a in argv if not a.startswith('--')]
    if paths:
        image = paths[0]
    else:
        image, more = split_answer(ask_image())
        argv = argv + more
    everything = '--all' in argv
    select = '--select' in argv or os.path.basename(sys.argv[0]).startswith('extract_select')
    fight = '--fight' in argv or os.path.basename(sys.argv[0]).startswith('extract_fight')
    if not os.path.isfile(image):
        raise SystemExit('There is no such file: %s' % image)
    if image.lower().endswith('.chd'):
        raise SystemExit('A .chd has to be turned into an .iso first:\n  chdman extractdvd -i "%s" -o "KOFXI.iso"' % image)
    out = os.path.join(os.path.dirname(os.path.abspath(image)), 'kofxi_select.zip' if select else 'kofxi_fight.zip' if fight else 'kofxi_extras_all.zip' if everything else 'kofxi_extras.zip')
    with open(image, 'rb') as f:
        f.seek(16 * SECTOR)
        pvd = f.read(SECTOR)
        if pvd[:6] != b'\x01CD001':
            raise SystemExit('Not a disc image with sectors of 2048 bytes: %s' % image)
        files = {name: (at, n) for name, at, n in walk(f, *record(pvd[156:190]))}
        if BOOT_ELF not in files:
            raise SystemExit('%s is not in it: this is not KOF XI for the PS2 (Japan).' % BOOT_ELF)
        if '--sounds' in argv:
            if SOUNDS not in files:
                raise SystemExit('%s is not in it.' % SOUNDS)
            return sounds(f, *files[SOUNDS], os.path.join(os.path.dirname(os.path.abspath(image)), 'kofxi_sounds.zip'))
        chosen, missing = [], []
        for pattern in SELECT if select else FIGHT if fight else ALL if everything else SAMPLE:
            hits = sorted(n for n in files if fnmatch.fnmatchcase(n, pattern))
            chosen += [n for n in hits if n not in chosen]
            if not hits:
                missing.append(pattern)
        if not chosen:
            raise SystemExit('None of the files was found.')
        part = out + '.part'
        with zipfile.ZipFile(part, 'w', zipfile.ZIP_DEFLATED, compresslevel=9) as z:
            for name in chosen:
                at, n = files[name]
                f.seek(at * SECTOR)
                data = f.read(n)
                if len(data) != n:
                    raise SystemExit('The image is cut short: %s is not whole.' % name)
                z.writestr(name, data)
                print('  %-28s %10d bytes' % (name, n))
            z.writestr('files.txt', ''.join('%-44s sector %8d %11d bytes\n' % (k, a, n) for k, (a, n) in sorted(files.items())))
        os.replace(part, out)
    for pattern in missing:
        print('  not in this disc: %s' % pattern)
    print('\nDone: %d files, %.1f MB\n%s' % (len(chosen), os.path.getsize(out) / 1e6, out))


if __name__ == '__main__':
    alone = len(sys.argv) < 2
    code = 0
    try:
        run(sys.argv[1:])
    except SystemExit as e:
        print(e.code)
        code = 1
    except (OSError, struct.error) as e:
        print('Error: %s' % e)
        code = 1
    if alone:                                   # opened with a double click: leave the window up
        input('\nPress Enter to close.')
    sys.exit(code)
