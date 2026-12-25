#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Prints splat's assembly of one or more functions (from build/asm/100.s), to write their C.

  asmof.py ADDRESS [ADDRESS...]      e.g. asmof.py 2FD0B0 2FD160
"""
import re
import sys
import os

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def main(argv):
    want = set(int(a, 16) for a in argv[1:])
    if not want:
        sys.exit(__doc__)
    block, addr = [], None
    for line in open(os.path.join(ROOT, 'build', 'asm', '100.s')):
        if line.startswith('nonmatching '):
            if addr in want:
                sys.stdout.write(''.join(block))
            block, addr = [line], None
            continue
        if addr is None:
            m = re.search(r'/\* [0-9A-F]+ ([0-9A-F]{8}) ', line)
            if m:
                addr = int(m.group(1), 16)
        # shorter lines: drop the file offset and the raw word
        block.append(re.sub(r'/\* [0-9A-F]+ ([0-9A-F]{8}) [0-9A-F]{8} \*/', r'/* \1 */', line))
    if addr in want:
        sys.stdout.write(''.join(block))


if __name__ == '__main__':
    main(sys.argv)
