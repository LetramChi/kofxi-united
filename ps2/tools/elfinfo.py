#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Stage 0: what the executable is made of. Prints its ELF header, program and section headers,
the strings that name tools and libraries (compiler, Sony's libraries, CRI), and a first count of
functions by their prologues.

  elfinfo.py build/SLPS_256.60

Reads only the executable you extracted; writes nothing.
"""
import re
import struct
import sys

PT = {0: 'NULL', 1: 'LOAD', 2: 'DYNAMIC', 3: 'INTERP', 4: 'NOTE', 6: 'PHDR', 0x70000000: 'MIPS_REGINFO'}
# strings worth knowing about: who compiled it and which libraries it links
MARKS = re.compile(rb'(MW MIPS[^\x00]{0,60}|Metrowerks[^\x00]{0,60}|CodeWarrior[^\x00]{0,60}|GCC: [^\x00]{0,60}|'
                   rb'PsIIlib[^\x00]{0,60}|Sce[A-Z][A-Za-z]+[^\x00]{0,40}Version[^\x00]{0,40}|libsd[^\x00]{0,40}|'
                   rb'CRI [^\x00]{0,60}|ADX[^\x00]{0,40}Ver[^\x00]{0,40}|\$Id[^\x00]{0,80})')


def main(argv):
    if len(argv) != 2:
        sys.exit(__doc__)
    data = open(argv[1], 'rb').read()
    if data[:4] != b'\x7fELF':
        sys.exit('not an ELF file')
    (e_entry, e_phoff, e_shoff, e_flags, _ehsize, e_phentsize, e_phnum, e_shentsize, e_shnum,
     e_shstrndx) = struct.unpack_from('<IIIIHHHHHH', data, 24)
    print('size %d bytes, entry %08X, flags %08X' % (len(data), e_entry, e_flags))
    print('\nprogram headers:')
    loads = []
    for i in range(e_phnum):
        p_type, p_offset, p_vaddr, _paddr, p_filesz, p_memsz, p_flags, p_align = struct.unpack_from('<8I', data, e_phoff + i * e_phentsize)
        print('  %-12s file %08X  addr %08X  file size %08X  mem size %08X  flags %d  align %X'
              % (PT.get(p_type, hex(p_type)), p_offset, p_vaddr, p_filesz, p_memsz, p_flags, p_align))
        if p_type == 1:
            loads.append((p_offset, p_vaddr, p_filesz, p_memsz))
    print('\nsection headers:')
    if e_shnum == 0:
        print('  none (stripped to its segments)')
    else:
        strtab_off = struct.unpack_from('<10I', data, e_shoff + e_shstrndx * e_shentsize)[4]
        for i in range(e_shnum):
            name, kind, _fl, addr, off, size = struct.unpack_from('<6I', data, e_shoff + i * e_shentsize)
            label = data[strtab_off + name:data.index(b'\0', strtab_off + name)].decode('ascii', 'replace')
            print('  %-20s type %-4d addr %08X  file %08X  size %08X' % (label or '(none)', kind, addr, off, size))
    print('\ntools and libraries named in it:')
    seen = set()
    for m in MARKS.finditer(data):
        text = m.group(0).decode('latin-1').strip()
        if text not in seen:
            seen.add(text)
            print('  %08X  %s' % (m.start(), text))
    # functions: MIPS prologues "addiu sp,sp,-N" (27BDxxxx with a negative immediate), word aligned, inside a LOAD segment
    count = 0
    for off, _vaddr, filesz, _memsz in loads:
        for at in range(off, off + filesz - 3, 4):
            word = struct.unpack_from('<I', data, at)[0]
            if word >> 16 == 0x27BD and word & 0x8000:
                count += 1
    print('\nprologues (addiu sp,sp,-N): %d (an upper bound of functions that use the stack; leaf functions have none)' % count)


if __name__ == '__main__':
    main(sys.argv)
