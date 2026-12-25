#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Which build of mwccps2 made the executable: counts the instruction patterns that tell them apart.

  compiler_id.py build/SLPS_256.60

Two tells (docs/compiler.md, 22 Dec 2026):
  - to set a register to zero, mwcps2-2.4-001213 writes `paddub rd, zero, zero`, the later builds `daddu rd, zero, zero`;
  - to store to a global, the builds up to 3.0.3 (and the 3.0bNN betas) go through $at (`lui at, %hi(x)`), the 3.0.1
    builds of 2003-2006 through an ordinary register. SNK's code (docs/executable.md) almost
    never uses `lui at`: a 3.0.1 build.
"""
import struct
import sys


def main(argv):
    if len(argv) != 2:
        sys.exit(__doc__)
    data = open(argv[1], 'rb').read()
    phoff = struct.unpack_from('<I', data, 28)[0]
    _t, off, vaddr, _p, filesz = struct.unpack_from('<5I', data, phoff)
    paddub = daddu = addu = 0
    for at in range(off, off + filesz - 3, 4):
        w = struct.unpack_from('<I', data, at)[0]
        if w & 0xFFFF07FF == 0x70000628 and w & 0xF800:  # paddub rd, zero, zero
            paddub += 1
        elif w & 0xFFFF07FF == 0x0000002D and w & 0xF800:  # daddu rd, zero, zero
            daddu += 1
        elif w & 0xFFFF07FF == 0x00000021 and w & 0xF800:  # addu rd, zero, zero
            addu += 1
    print('paddub rd,zero,zero: %d   daddu rd,zero,zero: %d   addu rd,zero,zero: %d' % (paddub, daddu, addu))
    for lo, hi in ((0x12E830, 0x1A5908), (0x1A7B70, 0x1A7EB8), (0x203C50, 0x20ED00), (0x2FD030, 0x3583B8)):  # SNK's code (docs/executable.md)
        words = [struct.unpack_from('<I', data, off + a - vaddr)[0] for a in range(lo, hi, 4)]
        lui = sum(1 for w in words if w >> 26 == 0x0F)
        lui_at = sum(1 for w in words if w >> 16 == 0x3C01)
        print('SNK %08X-%08X: lui %d, of them lui at %d (%.1f %%)' % (lo, hi, lui, lui_at, 100.0 * lui_at / max(1, lui)))
    if paddub > daddu * 4:
        print('-> mwcps2-2.4-001213 (zeroes with paddub)')
    elif daddu > paddub * 4:
        print('-> a 3.0 build; with lui at under 1 % in SNK code: a 3.0.1 build of 2003-2006 (make compiler-check)')
    else:
        print('-> not clear: compare functions one by one')


if __name__ == '__main__':
    main(sys.argv)
