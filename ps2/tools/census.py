#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Census of the executable's functions, from the code itself (as census.py in kofxi-atomiswave, for the R5900).

Recursive descent from:
  - the entry point;
  - the functions already named in config/symbol_addrs.txt;
  - every `jal` it finds, and every `j` that leaves the function it is in (a tail call);
  - the targets of `jr` through a jump table (switch): the table's address is found from the `lui`/`addiu` (or
    `lui`/`lw %lo`) that build it before the jump, and its entries are read while they point inside the function;
  - code pointers stored in data that land on a function's first instruction (16-byte aligned, as Metrowerks places
    functions, or a prologue), but not inside a function already followed unless they land on a prologue.
Inside each function it follows every branch, so a function's end is the last instruction any path reaches (plus the
delay slot). Then a sweep of the gaps between functions finds those nothing calls (a prologue after padding).

  census.py build/SLPS_256.60 [--symbols config/symbol_addrs.txt] [--text START END] --out build/census.tsv
            [--splat build/census_syms.txt]

TSV: address, size (to the next function), code (bytes up to its last instruction), found, calls.
--splat writes the functions not named yet as `func_XXXXXXXX = 0x...; // type:func`, to add to splat's symbols.
Without --text, the code range comes from the section headers, or from the loaded block up to the last `jr ra`.
"""
import argparse
import bisect
import re
import struct
import sys
from collections import deque

JR_RA = 0x03E00008
NOP = 0
NOT_ONE = {0x3328A4}  # what looks like a call of this comes from data read as code: it is the middle of 0x332800
CASES = set()  # case labels of the switch tables: code inside a function, not functions


class Prog:
    def __init__(self, data):
        self.d = data
        phoff = struct.unpack_from('<I', data, 28)[0]
        _t, self.off, self.base, _p, self.filesz, self.memsz = struct.unpack_from('<6I', data, phoff)
        self.end = self.base + self.filesz
        self.entry = struct.unpack_from('<I', data, 24)[0]

    def inside(self, a):
        return self.base <= a < self.end

    def w(self, a):
        return struct.unpack_from('<I', self.d, self.off + a - self.base)[0]


def sext16(x):
    return x - 0x10000 if x & 0x8000 else x


def decode(w, pc):
    """(kind, target, regs) for what the walk needs; kind: branch, likely, jump, jal, jr, jalr, other."""
    op = w >> 26
    rs, rt = (w >> 21) & 31, (w >> 16) & 31
    if op == 0 and (w & 0x3F) == 0x08:
        return 'jr', None, rs
    if op == 0 and (w & 0x3F) == 0x09:
        return 'jalr', None, rs
    if op == 2:
        return 'jump', ((pc + 4) & 0xF0000000) | ((w & 0x03FFFFFF) << 2), None
    if op == 3:
        return 'jal', ((pc + 4) & 0xF0000000) | ((w & 0x03FFFFFF) << 2), None
    target = (pc + 4 + (sext16(w & 0xFFFF) << 2)) & 0xFFFFFFFF
    if op in (4, 5, 6, 7):  # beq bne blez bgtz
        if op == 4 and rs == 0 and rt == 0:
            return 'b', target, None
        return 'branch', target, None
    if op in (0x14, 0x15, 0x16, 0x17):  # beql bnel blezl bgtzl
        return 'likely', target, None
    if op == 1 and rt in (0, 1, 0x10, 0x11):  # bltz bgez bltzal bgezal
        if rt == 1 and rs == 0:
            return 'b', target, None  # bgez zero: always
        return 'branch', target, None
    if op == 1 and rt in (2, 3, 0x12, 0x13):  # bltzl bgezl ...
        return 'likely', target, None
    if op == 0x11 and rs == 8:  # bc1f/bc1t (likely when bit 17)
        return ('likely' if rt & 2 else 'branch'), target, None
    if op == 0x12 and rs == 8:  # bc2f/bc2t (VU0 macro mode)
        return ('likely' if rt & 2 else 'branch'), target, None
    return 'other', None, None


def jump_table(p, pc, reg, lo, hi):
    """Entries of the switch table `jr reg` jumps through. Back from the jr: the `lw reg, off(rX)`, then rX as
    lui %hi(table) + addiu %lo(table), possibly through an addu with the scaled index (Metrowerks writes
    lui v1 / addiu v1 / sll v0, a0, 2 / addu v0, v0, v1 / lw v0, 0(v0) / jr v0)."""
    a, steps = pc - 4, 0
    while a >= lo and steps < 24:
        w = p.w(a)
        if w >> 26 == 0x23 and (w >> 16) & 31 == reg:  # lw reg, off(rs)
            break
        a -= 4
        steps += 1
    else:
        return []
    if a < lo:
        return []
    offs = {(w >> 21) & 31: sext16(w & 0xFFFF)}  # register -> offset to add to its lui
    base = None
    b = a - 4
    for _ in range(160):  # far enough for a table's address set before the loop the switch is in
        if b < lo or base is not None:
            break
        x = p.w(b)
        op, rs, rt, rd = x >> 26, (x >> 21) & 31, (x >> 16) & 31, (x >> 11) & 31
        if op == 0 and (x & 0x3F) in (0x21, 0x2D) and rd in offs:  # addu / daddu rd, rs, rt: either may be the base
            o = offs.pop(rd)
            for r in (rs, rt):
                if r:
                    offs.setdefault(r, o)
        elif op == 0x09 and rt in offs and rs == rt:  # addiu r, r, lo
            offs[rt] += sext16(x & 0xFFFF)
        elif op == 0x0F and rt in offs:  # lui r, hi
            base = ((x & 0xFFFF) << 16) + offs[rt]
        elif op == 0:  # any other write to a register followed: it was not the table's from here back
            offs.pop(rd, None)
        elif 0x08 <= op <= 0x0E or op in (0x18, 0x19, 0x1A, 0x1B, 0x1E) or 0x20 <= op <= 0x27 or op == 0x37:
            offs.pop(rt, None)
        b -= 4
    if base is None:
        return []
    out = []
    at = base & 0xFFFFFFFF
    while p.inside(at) and len(out) < 1024:
        t = p.w(at)
        if not (lo <= t < hi and t % 4 == 0):
            break
        out.append(t)
        at += 4
    return out


def walk(p, start, limit, known):
    """Follows every path of the function at start. Returns (end, calls, tails, tables)."""
    seen, work, last = set(), deque([start]), start
    calls, tails = set(), set()
    nxt = min((k for k in known if k > start), default=limit)
    while work:
        a = work.popleft()
        while start <= a < limit and a not in seen:
            seen.add(a)
            w = p.w(a)
            kind, target, reg = decode(w, a)
            last = max(last, a)
            if kind in ('branch', 'likely', 'b'):
                last = max(last, a + 4)
                seen.add(a + 4)
                if start <= target < limit:
                    work.append(target)
                if kind == 'b':
                    break
                a += 8
                continue
            if kind == 'jal':
                calls.add(target)
            elif kind == 'jump':
                last = max(last, a + 4)
                if start <= target < nxt and target > start:
                    work.append(target)
                else:
                    tails.add(target)
                break
            elif kind == 'jr':
                last = max(last, a + 4)
                if reg != 31:
                    for t in jump_table(p, a, reg, start, limit):
                        if start <= t < limit:
                            work.append(t)
                            CASES.add(t)
                break
            a += 4
    return last + 4, calls, tails


def is_prologue(w):
    return w >> 16 == 0x27BD and w & 0x8000  # addiu sp, sp, -N


def one_pass(p, lo, hi, named):
    """Every function, with the switch cases known so far (CASES) left out: {address: how}, {address: walk's result}."""
    found = {}
    queue = deque()

    def add(a, how):
        if lo <= a < hi and a % 4 == 0 and a not in found and a not in NOT_ONE and (a not in CASES or how in ('jal', 'named', 'entry')):
            found[a] = how
            queue.append(a)

    add(p.entry, 'entry')
    for a in named:
        add(a, 'named')
    info = {}

    def run():
        while queue:
            a = queue.popleft()
            end, calls, tails = walk(p, a, hi, found)
            info[a] = (end, calls, tails)
            for c in calls:
                add(c, 'jal')
            for t in tails:
                add(t, 'tail')

    run()
    # code pointers in data (outside the code range): words that land on a function's start in the code. A value that
    # falls inside a function already followed is not one (numbers in tables can look like addresses), unless it is a
    # prologue
    bodies = sorted((a, info[a][0]) for a in info)
    starts0 = [b[0] for b in bodies]

    def inside_body(t):
        i = bisect.bisect_right(starts0, t) - 1
        return i >= 0 and bodies[i][0] < t < bodies[i][1]
    for at in range(p.base, p.end - 3, 4):
        if lo <= at < hi:
            continue
        t = p.w(at)
        if lo <= t < hi and t not in found and t not in CASES and t % 4 == 0 and (
                is_prologue(p.w(t)) or t % 16 == 0 and not inside_body(t)):
            add(t, 'pointer')
    run()
    # sweep: in the gaps between functions, after padding, a prologue starts one nothing calls
    for _round in range(10000):  # one function per gap per round: until a round adds none
        starts = sorted(found)
        added = False
        if lo not in found and (not starts or starts[0] > lo):
            add(lo, 'sweep')  # the first function of the code range
            added = True
        for i, a in enumerate(starts):
            end = info[a][0]
            stop = starts[i + 1] if i + 1 < len(starts) else hi
            b = end
            while b < stop and p.w(b) == NOP:
                b += 4
            # Metrowerks starts each function on 16 bytes (its sections are aligned so), padding with nops
            if b < stop and (b % 16 == 0 or is_prologue(p.w(b))) and b not in found:
                add(b, 'sweep')
                added = True
        run()
        if not added:
            break
    return found, info


def main(argv):
    ap = argparse.ArgumentParser(description='census of the functions of the executable')
    ap.add_argument('elf')
    ap.add_argument('--symbols', default='config/symbol_addrs.txt')
    ap.add_argument('--text', nargs=2, type=lambda s: int(s, 16))
    ap.add_argument('--out', required=True)
    ap.add_argument('--splat')
    args = ap.parse_args(argv[1:])
    data = open(args.elf, 'rb').read()
    p = Prog(data)
    if args.text:
        lo, hi = args.text
    else:
        sys.path.insert(0, __import__('os').path.dirname(__import__('os').path.abspath(__file__)))
        import mkconfig
        secs = mkconfig.sections(data)
        if '.text' in secs:
            lo, hi = secs['.text'][0], secs['.text'][0] + secs['.text'][2]
        else:
            lo, hi = p.base, p.base + mkconfig.code_end(data, p.off, p.filesz) - p.off
    named = {}
    try:
        for line in open(args.symbols):
            m = re.match(r'\s*(\w+)\s*=\s*(0x[0-9A-Fa-f]+)\s*;.*type:func', line)
            if m:
                named[int(m.group(2), 16)] = m.group(1)
    except FileNotFoundError:
        pass
    # twice or more: a switch's cases look like functions (its table points at them) until the function it is in is
    # followed, which may come later; each pass starts with the cases the ones before found
    while True:
        before = len(CASES)
        found, info = one_pass(p, lo, hi, named)
        # a round number in data can point into a function found later: an address taken from data, with no prologue, that
        # the function before it reaches without a call is part of that function
        starts = sorted(found)
        for a, b in zip(starts, starts[1:]):
            if found[b] == 'pointer' and not is_prologue(p.w(b)) and info[a][0] > b:
                CASES.add(b)
        if len(CASES) == before:
            break
    starts = sorted(found)
    with open(args.out, 'w', newline='\n') as f:
        f.write('address\tsize\tcode\tfound\tname\tcalls\n')
        for i, a in enumerate(starts):
            nxt = starts[i + 1] if i + 1 < len(starts) else hi
            end, calls, tails = info[a]
            f.write('%08X\t%X\t%X\t%s\t%s\t%s\n' % (a, nxt - a, min(end, nxt) - a, found[a], named.get(a, ''),
                                                  ' '.join('%08X' % c for c in sorted(calls | tails))))
    covered = sum(min(info[a][0], (starts[i + 1] if i + 1 < len(starts) else hi)) - a for i, a in enumerate(starts))
    kinds = {}
    for how in found.values():
        kinds[how] = kinds.get(how, 0) + 1
    print('%d functions in %08X-%08X (%s); %d of %d bytes are instructions a path reaches (%.1f %%)'
          % (len(starts), lo, hi, ', '.join('%s %d' % kv for kv in sorted(kinds.items())), covered, hi - lo,
             100.0 * covered / max(1, hi - lo)))
    if args.splat:
        with open(args.splat, 'w', newline='\n') as f:
            for a in starts:
                if a not in named:
                    f.write('func_%08X = 0x%08X; // type:func\n' % (a, a))


if __name__ == '__main__':
    main(sys.argv)
