#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""The names given to the console's functions and variables, and their addresses: config/symbol_addrs.txt.

What has no name of its own is called func_ADDRESS (a function) or D_ADDRESS (a variable). What is the same thing in the
arcade version has the arcade's name here too (../arcade/config/names.tsv). A file that sees a name as another type than
the rest calls it NAME_as2, NAME_as3...: the same address.

Usage: names.py NAME|ADDRESS...       what an address is called, or where a name is
       names.py --rename OLD NEW      changes a name in the table, the sources, the port, the tools and the docs
       names.py --rename              puts the table's names wherever they still say func_ADDRESS or D_ADDRESS: for lines
                                      added to it. Then check with `make`
"""
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TABLE = os.path.join(ROOT, 'config', 'symbol_addrs.txt')
LINE = re.compile(r'^\s*(\w+)\s*=\s*0x([0-9A-Fa-f]+)\s*;', re.M)
PLACES = ('src', 'include', 'port/src', 'port/include', 'port/calls.txt', 'docs', 'tools/portprep.py', 'README.md')


def table():
    """{name: address}"""
    return {m[1]: int(m[2], 16) for m in LINE.finditer(open(TABLE).read())}


NAMES = table()


def address(name, names=NAMES):
    """where a name is, or None: of its own, with its address in it, or one of those seen as another type"""
    if name in names:
        return names[name]
    m = re.match(r'(?:func|D|jtbl)_([0-9A-F]{8})(?:_[A-Za-z0-9]\w*)?$', name)
    if m:
        return int(m[1], 16)
    m = re.match(r'(\w+)_as\d+$', name)
    return names.get(m[1]) if m else None


def renamed(text, new):
    """the text with new[old name] in the place of each old name, whatever type it is seen as"""
    def one(m):
        if m[0] in new:
            return new[m[0]]
        base, tail = re.match(r'(\w+?)((?:__?\d+|_as\d+)?)$', m[0]).groups()
        if base not in new:
            return m[0]
        return new[base] + re.sub(r'^_(\d+)$', r'_as\1', tail)
    return re.sub(r'\b[A-Za-z_]\w*', one, text)


def everywhere(new):
    n = 0
    for place in PLACES:
        top = os.path.join(ROOT, place)
        files = [top] if os.path.isfile(top) else [os.path.join(d, f) for d, _, fs in os.walk(top) for f in fs]
        for p in files:
            if not p.endswith(('.c', '.h', '.md', '.txt', '.py')):
                continue
            s = open(p, encoding='latin-1', newline='').read()
            t = renamed(s, new)
            if t != s:
                open(p, 'w', encoding='latin-1', newline='').write(t)
                n += 1
    print('%d files changed' % n)


def rename(names):
    if len(names) == 2:
        old, new = names
        if new in NAMES or address(old) is None:
            sys.exit('%s is not in the table, or %s is there already' % (old, new))
        s = open(TABLE).read()
        open(TABLE, 'w').write(re.sub(r'(?m)^%s\b' % old, new, s))
        everywhere({old: new})
    else:
        everywhere({'%s_%08X' % (k, a): n for n, a in NAMES.items() for k in ('func', 'D')})


if __name__ == '__main__':
    if sys.argv[1:2] == ['--rename']:
        rename(sys.argv[2:])
    elif len(sys.argv) < 2:
        sys.exit(__doc__)
    else:
        for a in sys.argv[1:]:
            if re.match(r'(0x)?[0-9A-Fa-f]{6,8}$', a):
                print(' '.join(n for n, at in NAMES.items() if at == int(a, 16)) or 'no name')
            else:
                at = address(a)
                print('0x%X' % at if at else 'no address')
