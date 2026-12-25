#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Takes the game's executable, SLPS_256.60, out of your own disc image and checks it.

  extract.py <disc.iso | disc.chd | SLPS_256.60> [-o build/SLPS_256.60]

  .iso   read straight from the image (ISO 9660, the disc's top folder)
  .chd   unpacked first with MAME's chdman (on the PATH, or CHDMAN=<path>) into build/, then read
  other  taken as the executable already out of the disc

The executable must be the original Japanese one (SLPS-25660, v1.03): its MD5 is in config/SLPS_256.60.md5.
A translated or modded disc (KOF XI International, Mad Gear) has another executable and is refused:
the decompilation rebuilds the original, byte for byte.

Writes only to build/, which git ignores. Holds no game data.
"""
import hashlib
import os
import shutil
import struct
import subprocess
import sys

SECTOR = 2048
PROGRAM = 'SLPS_256.60'
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)


def wanted_md5():
    with open(os.path.join(ROOT, 'config', 'SLPS_256.60.md5')) as f:
        return f.read().split()[0].lower()


def iso_read_file(path, name):
    """The bytes of a file in the image's top folder (ISO 9660 primary volume descriptor at sector 16)."""
    with open(path, 'rb') as f:
        f.seek(16 * SECTOR)
        pvd = f.read(SECTOR)
        if pvd[1:6] != b'CD001':
            raise SystemExit('%s is not an ISO 9660 image (no CD001 at sector 16).' % path)
        root = pvd[156:156 + 34]
        extent, size = struct.unpack_from('<I', root, 2)[0], struct.unpack_from('<I', root, 10)[0]
        f.seek(extent * SECTOR)
        folder = f.read(size)
        at = 0
        while at < len(folder):
            length = folder[at]
            if length == 0:  # records do not cross a sector: on to the next one
                at = (at // SECTOR + 1) * SECTOR
                continue
            record = folder[at:at + length]
            ident = record[33:33 + record[32]].decode('ascii', 'replace').split(';')[0]
            if ident.upper() == name.upper():
                start, n = struct.unpack_from('<I', record, 2)[0], struct.unpack_from('<I', record, 10)[0]
                f.seek(start * SECTOR)
                return f.read(n)
            at += length
    raise SystemExit('%s has no %s in its top folder: not the KOF XI PS2 disc?' % (path, name))


def chd_to_iso(path, build):
    tool = os.environ.get('CHDMAN') or shutil.which('chdman') or shutil.which('chdman.exe')
    if not tool:
        raise SystemExit('A .chd needs MAME\'s chdman: put it on the PATH or set CHDMAN=<path to chdman>.')
    iso = os.path.join(build, 'disc.iso')
    print('unpacking %s with chdman (once)...' % os.path.basename(path))
    subprocess.run([tool, 'extractdvd', '-i', path, '-o', iso, '-f'], check=True)
    return iso


def main(argv):
    if len(argv) < 2 or argv[1] in ('-h', '--help'):
        sys.exit(__doc__)
    source = argv[1]
    out = os.path.join(ROOT, 'build', PROGRAM)
    if '-o' in argv:
        out = argv[argv.index('-o') + 1]
    os.makedirs(os.path.dirname(os.path.abspath(out)), exist_ok=True)
    ext = os.path.splitext(source)[1].lower()
    temp = None
    if ext == '.chd':
        temp = chd_to_iso(source, os.path.dirname(os.path.abspath(out)))
        source, ext = temp, '.iso'
    if ext == '.iso':
        data = iso_read_file(source, PROGRAM)
    else:
        with open(source, 'rb') as f:
            data = f.read()
    if temp:
        os.remove(temp)
    md5 = hashlib.md5(data).hexdigest()
    if md5 != wanted_md5():
        raise SystemExit('The executable has MD5 %s, not the original Japanese one (%s). A translated or modded disc '
                         '(KOF XI International, Mad Gear) does not fit: the decompilation rebuilds the original.' % (md5, wanted_md5()))
    with open(out, 'wb') as f:
        f.write(data)
    print('%s: %d bytes, MD5 %s, SHA-1 %s' % (out, len(data), md5, hashlib.sha1(data).hexdigest()))


if __name__ == '__main__':
    main(sys.argv)
