#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""portcheck.py PROGRAM.exe - does Windows take it? Its loader wants more than Wine's: the sections one after another in
memory, with no gap, the first one right after the headers. It also says that the console's memory (.ps2) is empty, which the
linker does not."""
import struct
import sys


def main():
    d = bytearray(open(sys.argv[1], 'rb').read())
    bad = []
    pe = struct.unpack_from('<I', d, 0x3C)[0]
    machine, count, _, _, _, opt, flags = struct.unpack_from('<HHIIIHH', d, pe + 4)
    o = pe + 24
    entry, = struct.unpack_from('<I', d, o + 16)
    base, align, falign = struct.unpack_from('<III', d, o + 28)
    image, headers = struct.unpack_from('<II', d, o + 56)
    dll, = struct.unpack_from('<H', d, o + 70)
    print('base %X, image %X, headers %X, align %X/%X, flags %X, dll flags %X, entry %X' % (base, image, headers, align, falign, flags, dll, entry))
    up = lambda v, a: (v + a - 1) // a * a
    if d[pe:pe + 4] != b'PE\0\0' or machine != 0x14C:
        bad.append('not a 32-bit program')
    if base & 0xFFFF:
        bad.append('the base is not a multiple of 64 KB')
    if dll & 0x40:
        bad.append('it can be moved (dynamic base)')
    at = up(headers, align)
    for i in range(count):
        s = o + opt + 40 * i
        if d[s:s + 5] == b'.ps2\0' and not struct.unpack_from('<I', d, s + 20)[0]:
            struct.pack_into('<II', d, s + 16, 0, 0)            # nothing in the file
            struct.pack_into('<I', d, s + 36, 0xC0000080)       # empty, to read and write; image.c lets it run
            open(sys.argv[1], 'wb').write(d)
        name, size, rva, raw, off = struct.unpack_from('<8sIIII', d, o + opt + 40 * i)
        kind, = struct.unpack_from('<I', d, o + opt + 40 * i + 36)
        name = name.rstrip(b'\0').decode()
        print('  %-8s %08X-%08X file %X+%X  %08X' % (name, base + rva, base + rva + size, off, raw, kind))
        if rva != at:
            bad.append('%s is at %X and has to be at %X' % (name, base + rva, base + at))
        if raw and (off % falign or off + raw > len(d)):
            bad.append('%s: bad place in the file' % name)
        at = up(rva + (size or raw), align)
    if at != image:
        bad.append('the image ends at %X and says %X' % (at, image))
    for b in bad:
        print('WINDOWS WILL NOT TAKE IT:', b)
    sys.exit(bool(bad))


main()
