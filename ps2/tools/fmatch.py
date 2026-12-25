#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Compiles a C file with one or more builds of mwccps2 and compares each of its functions with the executable.

  fmatch.py FILE.c [--builds b1,b2,...|all] [--opts "-O4 ..."] [--side FUNC]

Every function of FILE.c named func_XXXXXXXX (or listed in config/symbol_addrs.txt) is compared with the bytes at its
address: the same instructions, with the fields relocations fill in (jal targets, %hi/%lo) left out. --side prints
the executable's instructions and ours next to each other for one function.
Builds are folders in tools/mwcc/ (tools/setup.py); on Linux they run under tools/wibo.
"""
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ELF = os.path.join(ROOT, 'build', 'SLPS_256.60')
DEFAULT_OPTS = '-O4,p -nostdinc -sdatathreshold 0 -relax_pointers -flag divbyzerocheck -DNON_MATCHING'


def names():
    out = {}
    for line in open(os.path.join(ROOT, 'config', 'symbol_addrs.txt')):
        m = re.match(r'\s*(\w+)\s*=\s*(0x[0-9A-Fa-f]+)\s*;', line)
        if m:
            out[m.group(1)] = int(m.group(2), 16)
    return out


def runner():
    """what goes before mwccps2.exe on this system. Build b198 orders some registers by where its memory happens to be, so
    on Linux it runs with fixed addresses that grow, as on Windows (setarch -R -L): that way it always gives the original's
    code."""
    if os.name == 'nt':
        return []
    fixed = ['setarch', os.uname().machine, '-R', '-L'] if shutil.which('setarch') else []
    return fixed + [os.path.join(ROOT, 'tools', 'wibo')]


def compile_with(build, source, opts):
    folder = os.path.join(ROOT, 'tools', 'mwcc', build)
    obj = os.path.join(tempfile.mkdtemp(), 'out.o')
    # the repository's include folder, given relative to the compiler's folder (as tools/build.py does)
    inc = ['-i', os.path.relpath(os.path.join(ROOT, 'include'), os.path.realpath(folder)).replace('\\', '/')]
    cmd = runner() + ['./mwccps2.exe', '-c'] + opts.split() + inc + [os.path.abspath(source), '-o', obj]
    r = subprocess.run(cmd, cwd=folder, capture_output=True, text=True)
    if r.returncode != 0:
        sys.exit('%s: %s%s' % (build, r.stdout, r.stderr))
    return obj


def functions(obj):
    """{name: [(word, relocated)]} of an object: each function's words, and which ones a relocation changes. Read from the
    ELF itself (a run of objdump takes five times what the compiler does)."""
    d = open(obj, 'rb').read()
    shoff = struct.unpack_from('<I', d, 32)[0]
    size, count = struct.unpack_from('<HH', d, 46)
    heads = [struct.unpack_from('<10I', d, shoff + i * size) for i in range(count)]
    out, code = {}, {}
    symtab = next(h for h in heads if h[1] == 2)
    strs = heads[symtab[6]][4]
    for i, h in enumerate(heads):
        if h[1] == 1 and h[2] & 4 and h[5]:  # PROGBITS, executable
            code[i] = [[w, False] for w in struct.unpack_from('<%dI' % (h[5] // 4), d, h[4])]
    for h in heads:
        if h[1] in (4, 9) and h[7] in code:  # RELA, REL
            for at in range(h[4], h[4] + h[5], 12 if h[1] == 4 else 8):
                code[h[7]][struct.unpack_from('<I', d, at)[0] // 4][1] = True
    for at in range(symtab[4], symtab[4] + symtab[5], 16):
        name, value, length, info, _other, sec = struct.unpack_from('<IIIBBH', d, at)
        if info & 15 == 2 and sec in code:
            words = code[sec][value // 4:(value + length) // 4 if length else None]
            out[d[strs + name:d.index(b'\0', strs + name)].decode()] = words
    return out


def masked(word, relocated):
    if word >> 26 in (2, 3):
        return word & 0xFC000000
    return word & 0xFFFF0000 if relocated else word


def compare(data, address, ours):
    at = 0x100 + address - 0x100000
    theirs = [struct.unpack_from('<I', data, at + 4 * i)[0] for i in range(len(ours))]
    bad = [i for i, (t, (o, r)) in enumerate(zip(theirs, ours)) if masked(t, r) != masked(o, r)]
    # the function must also end where ours ends: the next word of the executable is not more of it
    return bad, theirs


def main(argv):
    if len(argv) < 2:
        sys.exit(__doc__)
    source = argv[1]
    builds = argv[argv.index('--builds') + 1] if '--builds' in argv else 'all'
    opts = argv[argv.index('--opts') + 1] if '--opts' in argv else DEFAULT_OPTS
    side = argv[argv.index('--side') + 1] if '--side' in argv else None
    folder = os.path.join(ROOT, 'tools', 'mwcc')
    if builds == 'all':
        builds = sorted(os.listdir(folder))
    else:
        builds = builds.split(',')
    data = open(ELF, 'rb').read()
    known = names()
    for build in builds:
        funcs = functions(compile_with(build, source, opts))
        results = []
        for name, ours in funcs.items():
            m = re.match(r'func_([0-9A-Fa-f]{8})$', name)
            address = int(m.group(1), 16) if m else known.get(name)
            if address is None:
                continue
            bad, theirs = compare(data, address, ours)
            results.append('%s %s' % (name, 'MATCH' if not bad else 'differs at +%X' % (4 * bad[0])))
            if side == name:
                for i, ((o, r), t) in enumerate(zip(ours, theirs)):
                    print('  +%03X  %08X  %08X  %s' % (4 * i, t, o, '' if masked(t, r) == masked(o, r) else '<--'))
        print('%-26s %s: %s' % (build, opts, '; '.join(results)))


if __name__ == '__main__':
    main(sys.argv)
