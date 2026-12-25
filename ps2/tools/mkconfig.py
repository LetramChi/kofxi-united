#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Writes splat's configuration for the executable (stage 1: the cut), from the executable itself.

  mkconfig.py build/SLPS_256.60 [-o config/splat.yaml] [--data-start ADDRESS] [--subalign N]

--subalign: the alignment the linker script gives every input section (default 4). KOF XI needs 16: Metrowerks puts
each function in a section aligned on 16, and every code and data file of the executable starts on 16.

What it takes from the ELF:
  - the bytes before the loaded block (the ELF and program headers): kept as they are (bin)
  - the loaded block (its file offset, address, file and memory size): one code segment, whose zero-filled
    tail (memory size beyond file size) is .bss
  - .text / .rodata / .data inside it: from the section headers when the ELF has them; without them, the code is
    taken to run up to the last "jr ra" (and its delay slot), rounded up to 16 bytes, and the rest is data
    (a first cut); --data-start gives the edge when it is known (KOF XI: 0x358400, docs/executable.md)
  - $gp: from the start-up code (lui gp / addiu gp or ori gp in the first instructions after the entry point),
    which Metrowerks' small-data accesses need
  - the bytes after the loaded block, if any (section headers, other tables): kept as they are (bin)

The generated file is a starting point: subsegments get added by hand as files are found (stage 2 and on).
Reads only the executable you extracted.
"""
import struct
import sys


def u32(data, at):
    return struct.unpack_from('<I', data, at)[0]


def first_load(data):
    phoff, phentsize, phnum = u32(data, 28), struct.unpack_from('<H', data, 42)[0], struct.unpack_from('<H', data, 44)[0]
    for i in range(phnum):
        p_type, p_offset, p_vaddr, _p, p_filesz, p_memsz = struct.unpack_from('<6I', data, phoff + i * phentsize)
        if p_type == 1:
            return p_offset, p_vaddr, p_filesz, p_memsz
    sys.exit('no LOAD segment')


def sections(data):
    shoff, shentsize, shnum, shstrndx = u32(data, 32), *struct.unpack_from('<HHH', data, 46)
    if not shoff or not shnum:
        return {}
    strtab = struct.unpack_from('<10I', data, shoff + shstrndx * shentsize)[4]
    out = {}
    for i in range(shnum):
        name, kind, _fl, addr, off, size = struct.unpack_from('<6I', data, shoff + i * shentsize)
        label = data[strtab + name:data.index(b'\0', strtab + name)].decode('ascii', 'replace')
        if addr and label not in out:
            out[label] = (addr, off, size, kind)
    return out


def find_gp(data, entry, off, vaddr):
    """$gp as the start-up sets it: lui gp,hi then addiu/ori gp,gp,lo within the first 64 instructions."""
    at = off + (entry - vaddr)
    hi = None
    for k in range(64):
        if at + 4 * k + 4 > len(data):
            break
        w = u32(data, at + 4 * k)
        op, rs, rt, imm = w >> 26, (w >> 21) & 31, (w >> 16) & 31, w & 0xFFFF
        if op == 0x0F and rt == 28:
            hi = imm << 16
        elif hi is not None and rt == 28 and rs == 28 and op in (0x09, 0x0D):
            return (hi + (imm - 0x10000 if op == 0x09 and imm & 0x8000 else imm)) & 0xFFFFFFFF
    return None


def code_end(data, off, filesz):
    """Without section headers: the end of the last 'jr ra' and its delay slot, rounded up to 16 bytes."""
    last = None
    for at in range(off, off + filesz - 7, 4):
        if u32(data, at) == 0x03E00008:
            last = at
    if last is None:
        return off + filesz
    return min(off + filesz, (last + 8 + 15) & ~15)


def main(argv):
    if len(argv) < 2:
        sys.exit(__doc__)
    path = argv[1]
    out = argv[argv.index('-o') + 1] if '-o' in argv else 'config/splat.yaml'
    data = open(path, 'rb').read()
    entry = u32(data, 24)
    off, vaddr, filesz, memsz = first_load(data)
    secs = sections(data)
    gp = find_gp(data, entry, off, vaddr)
    subs = []
    if '.text' in secs:
        for name, kind in (('.text', 'asm'), ('.rodata', 'rodata'), ('.data', 'data')):
            if name in secs and secs[name][3] != 8:
                subs.append((secs[name][1], kind, name))
        # small data sections, as Metrowerks names them, are data too
        for name in ('.sdata', '.lit4', '.lit8'):
            if name in secs:
                subs.append((secs[name][1], 'data', name))
        subs.sort()
        how = 'from the section headers'
    else:
        if '--data-start' in argv:
            end = int(argv[argv.index('--data-start') + 1], 16) - vaddr + off
        else:
            end = code_end(data, off, filesz)
        subs = [(off, 'asm', '.text'), (end, 'data', '.data')] if end < off + filesz else [(off, 'asm', '.text')]
        how = ('without section headers: code up to %08X (%s), the rest data'
               % (vaddr + end - off, 'given' if '--data-start' in argv else 'the last "jr ra"; to refine'))
    bss = memsz - filesz
    # the sections in the order the executable has them (splat links them in this order)
    order = []
    for _at, kind, _name in subs:
        name = {'asm': '.text', 'rodata': '.rodata', 'data': '.data'}[kind]
        if name not in order:
            order.append(name)
    for name in ('.text', '.rodata', '.data'):
        if name not in order:
            order.append(name)
    lines = [
        '# splat configuration for KOF XI PS2 (SLPS_256.60), written by tools/mkconfig.py: a starting point.',
        '# Layout %s.' % how,
        'name: SLPS_256.60',
        'sha1: %s' % __import__('hashlib').sha1(data).hexdigest(),
        'options:',
        '  basename: SLPS_256.60',
        '  target_path: build/SLPS_256.60',
        '  base_path: ..',
        '  platform: ps2',
        '  compiler: MWCCPS2',
        '  asm_path: build/asm',
        '  src_path: src',
        '  build_path: build',
        '  ld_script_path: build/SLPS_256.60.ld',
        '  symbol_addrs_path: [config/symbol_addrs.txt, build/census_syms.txt]',
        '  undefined_funcs_auto_path: build/undefined_funcs_auto.txt',
        '  undefined_syms_auto_path: build/undefined_syms_auto.txt',
        '  find_file_boundaries: True',
        # the executable's own layout decides where each part starts: no alignment added by the linker script
        '  ld_align_section_vram_end: False',
        '  ld_align_segment_vram_end: False',
        '  subalign: %d' % (int(argv[argv.index('--subalign') + 1]) if '--subalign' in argv else 4),
        '  use_legacy_include_asm: False',
        '  section_order: [%s, ".bss"]' % ', '.join('"%s"' % n for n in order),
        '  auto_link_sections: [".data", ".rodata", ".bss"]',
        '  string_encoding: EUC-JP',
        '  rodata_string_guesser_level: 2',
        '  data_string_guesser_level: 2',
    ]
    if gp is not None:
        lines.append('  gp_value: 0x%08X' % gp)
    lines += [
        'segments:',
        '  - [0x0, bin, elf_header]',
        '  - name: main',
        '    type: code',
        '    start: 0x%X' % off,
        '    vram: 0x%08X' % vaddr,
        '    align: 4',  # splat would pad the segment to 16 bytes in the file
    ]
    if bss:
        lines.append('    bss_size: 0x%X' % bss)
    lines.append('    subsegments:')
    for at, kind, name in subs:
        lines.append('      - [0x%X, %s]  # %s at %08X' % (at, kind, name, vaddr + at - off))
    if bss:
        lines.append('      - { type: bss, vram: 0x%08X }' % (vaddr + filesz))
    if off + filesz < len(data):
        lines.append('  - [0x%X, bin, elf_tail]' % (off + filesz))
    lines.append('  - [0x%X]' % len(data))
    with open(out, 'w', newline='\n') as f:
        f.write('\n'.join(lines) + '\n')
    print('%s: block %08X..%08X (file %X, %X bytes, bss %X), entry %08X, gp %s; %s'
          % (out, vaddr, vaddr + memsz, off, filesz, bss, entry, '%08X' % gp if gp is not None else 'not found', how))


if __name__ == '__main__':
    main(sys.argv)
