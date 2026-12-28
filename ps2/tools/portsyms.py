# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Every name of the game at its address of the console, for the port.

The port keeps the console's memory at the same addresses: the constants, the tables with pointers in them and the variables
come from the player's executable, and what points to a function there must find it. So:
- `rename FILE.s`: what a file of the game defines gets `n_` before its name (`n_func_001A1600`): the plain name is then the
  address the console has;
- `link OBJECTS`: writes syms.ld, every plain name asked for with its address, and table.c, where each function's code is:
  port/src/image.c puts a jump to it at the console's address.

    python3 tools/portsyms.py rename build/port/s/x.s
    python3 tools/portsyms.py link build/rebuilt.elf OUTDIR PREFIX NM OBJECTS...
"""
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import names  # noqa: E402


def rename(path):
    s = open(path).read()
    names = set(re.findall(r'^\s*\.globl\s+(\w+)\s*$', s, re.M)) - {'main', '_main'}
    here = set(n for n in names if re.search(r'^%s:' % n, s, re.M))
    out = []
    for l in s.split('\n'):
        m = re.match(r'(\w+):$', l)
        if m and m[1] in here:
            l = new(m[1]) + ':'
        else:
            m = re.match(r'(\s*\.globl\s+)(\w+)\s*$', l)
            if m and m[2] in here:
                l = m[1] + new(m[2])
            elif re.match(r'\s*\.(size|type)\s', l) or re.match(r'\s*\.def\s+(\w+);', l):
                m = re.match(r'(\s*\.(?:size|type|def)\s+)(\w+)(.*)$', l)
                if m and m[2] in here and m[3][:1] != '.':          # x.part.0 is another one, of the compiler
                    l = m[1] + new(m[2]) + re.sub(r'\.-%s\b' % m[2], '.-' + new(m[2]), m[3])
        out.append(l)
    open(path, 'w').write('\n'.join(out))


def new(n):
    return '_n_' + n[1:] if n.startswith('_') else 'n_' + n


def link(elf, out, prefix, nm, objects):
    at = {}
    for l in subprocess.run(['nm', elf], capture_output=True, text=True).stdout.split('\n'):
        p = l.split()
        if len(p) == 3 and '.' not in p[2]:
            at[p[2]] = int(p[0], 16)
    for n, a in names.NAMES.items():
        at.setdefault(n, a)
    want, have = set(), {}
    for l in subprocess.run([nm] + objects, capture_output=True, text=True).stdout.split('\n'):
        p = l.split()
        if len(p) == 2 and p[0] == 'U':
            want.add(p[1][len(prefix):])
        elif len(p) == 3 and p[2].startswith(prefix + 'n_'):
            have[p[2][len(prefix) + 2:]] = 'T' if p[1] in 'TW' else p[1]
    ld, fn, lost = [], [], []
    pc = set('memcpy memset memmove memcmp strcmp strcpy strncpy strlen strchr strrchr strcat printf sprintf vsprintf rand srand sqrtf atanf '
             'atan2f sinf cosf fabsf floorf malloc free calloc realloc abs exit time main'.split())     # the PC's own
    for n in sorted((want | set(have)) - pc):
        b = n[5:] if n.startswith('game_') and n not in at and not names.address(n) else n      # the console's printf, not the PC's
        a = at.get(b) or (None if re.search(r'__\d+$', b) else names.address(b))  # calls.c's have none
        if a and a >> 28 == 7:      # the scratchpad: port.h
            a = a & 0xFFFF | 0x2000000
        if a:
            ld.append('%s%s = 0x%X;' % (prefix, n, a))
            if have.get(n) in ('T', 'W') and a < 0x358400:       # not the variables: Windows does not tell
                fn.append((a, n))
        elif n in have:
            ld.append('%s%s = %sn_%s;' % (prefix, n, prefix, n))
    open(out + '/syms.ld', 'w').write('\n'.join(ld) + '\n')
    fn.sort()
    with open(out + '/table.c', 'w') as f:
        for a, n in fn:
            f.write('extern void n_%s(void);\n' % n)
        f.write('const struct { unsigned at; void (*code)(void); const char *name; } port_functions[] = {\n')
        for a, n in fn:
            f.write('    { 0x%X, n_%s, "%s" },\n' % (a, n, n))
        f.write('};\nconst int port_function_count = %d;\n' % len(fn))
    done = set(a for a, n in fn)
    miss = [(a, n) for n in sorted(want) for a in [names.address(n)] if a and 0x100000 <= a < 0x358400 and a not in done]
    print('%d functions; %d asked for and not written yet' % (len(fn), len(miss)))
    open(out + '/missing.txt', 'w').write('\n'.join(n for a, n in miss) + '\n')


if sys.argv[1] == 'rename':
    rename(sys.argv[2])
else:
    link(sys.argv[2], sys.argv[3], sys.argv[4], sys.argv[5], sys.argv[6:])
