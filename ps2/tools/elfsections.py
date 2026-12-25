#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Renames each code section of a Metrowerks object after the function in it: `.text` -> `.text.<function>`.

  elfsections.py IN.o OUT.o     prints "function section size" for each code section

Metrowerks puts every function in a section of its own, all called `.text`; a linker script cannot pick one of them by
name. Renamed, the link can place each function of a C file at its own address, so one file can fill several ranges with
assembly in between (the functions that do not match yet). tools/build.py uses rename() for that.
Only the section header string table changes: a new one is written at the end of the file.
place_data() is the other thing the build does to an object: what becomes of the data it defines.
"""
import struct
import sys


def rename(data):
    """Returns the new object and [(function, section name, size)] in the order of the sections."""
    data = bytearray(data)
    shoff = struct.unpack_from('<I', data, 32)[0]
    shentsize, shnum, shstrndx = struct.unpack_from('<HHH', data, 46)
    heads = [list(struct.unpack_from('<10I', data, shoff + i * shentsize)) for i in range(shnum)]
    strtab = heads[shstrndx]
    names = bytes(data[strtab[4]:strtab[4] + strtab[5]])

    def name_of(off):
        return names[off:names.index(b'\0', off)].decode()
    symtab = next(h for h in heads if h[1] == 2)
    symstr = heads[symtab[6]]
    sym_names = bytes(data[symstr[4]:symstr[4] + symstr[5]])
    funcs = {}
    for k in range(symtab[5] // 16):
        st_name, st_value, _size, st_info, _other, st_shndx = struct.unpack_from('<IIIBBH', data, symtab[4] + 16 * k)
        if st_info & 0xF == 2 and st_value == 0 and st_shndx < shnum:  # STT_FUNC at the start of its section
            funcs[st_shndx] = sym_names[st_name:sym_names.index(b'\0', st_name)].decode()
    new_names = bytearray(names)
    out = []
    for i, h in enumerate(heads):
        if h[1] == 1 and name_of(h[0]) == '.text' and i in funcs:
            label = '.text.%s' % funcs[i]
            h[0] = len(new_names)
            new_names += label.encode() + b'\0'
            out.append((funcs[i], label, h[5]))
    while len(data) % 4:
        data.append(0)
    strtab[4] = len(data)
    strtab[5] = len(new_names)
    data += new_names
    for i, h in enumerate(heads):
        struct.pack_into('<10I', data, shoff + i * shentsize, *h)
    return bytes(data), out


def place_data(data, placed, word, original, known):
    """The variables, tables and strings a C file defines, until the data block is cut into files: each one is compared
    with the original at its address and then becomes just that address, so the code refers to the original's.

    data: the object. placed: {function: its address}, for the functions that link from C. word(a) and original(a, n):
    the original's word and bytes at an address. known: {name: address}. A name not in it (a string, a static) gets the
    address the original's code uses where this code uses it. Returns the object and [(name, address or None, problem)].
    """
    data = bytearray(data)
    shoff = struct.unpack_from('<I', data, 32)[0]
    shentsize, shnum = struct.unpack_from('<HH', data, 46)
    heads = [struct.unpack_from('<10I', data, shoff + i * shentsize) for i in range(shnum)]
    symtab = next(h for h in heads if h[1] == 2)
    strs = heads[symtab[6]][4]
    syms = []
    for at in range(symtab[4], symtab[4] + symtab[5], 16):
        name, value, size, info, _other, sec = struct.unpack_from('<IIIBBH', data, at)
        syms.append((data[strs + name:data.index(b'\0', strs + name)].decode('latin1'), value, size, info & 15, sec, at))
    code = {s[4]: (s[0], s[1]) for s in syms if s[3] == 2 and s[4] < shnum}
    here = {i for i, s in enumerate(syms) if 0 < s[4] < shnum and heads[s[4]][2] & 2 and not heads[s[4]][2] & 4 and s[3] < 2}

    def low(v):
        return (v & 0xFFFF) - ((v & 0x8000) << 1)
    at_code, relocs = {}, {}
    for h in heads:
        if h[1] != 9:
            continue
        for r in range(h[4], h[4] + h[5], 8):
            off, info = struct.unpack_from('<II', data, r)
            relocs.setdefault(h[7], []).append((off, info & 255, info >> 8))
    for sec, (func, value) in code.items():
        base, high = placed.get(func), {}
        if base is None:
            continue
        for off, kind, sym in relocs.get(sec, []):
            if sym not in here:
                continue
            mine = struct.unpack_from('<I', data, heads[sec][4] + off)[0]
            theirs = word(base + off - value)
            if kind == 5:
                high.setdefault(sym, set()).add(((theirs & 0xFFFF) - (mine & 0xFFFF)) << 16)
            elif kind == 6:
                got = {(x + low(theirs) - low(mine)) & 0xFFFFFFFF for x in high.get(sym, ())}
                at_code[sym] = at_code[sym] & got or got if sym in at_code else got
    # what no code uses, only a table: it is where the original's table points
    changed = True
    while changed:
        changed = False
        for i in here:
            name, value, size, _kind, sec, _at = syms[i]
            addr = known.get(name)
            if addr is None and len(at_code.get(i, ())) == 1:
                addr = next(iter(at_code[i]))
            if addr is None or heads[sec][1] != 1:
                continue
            for off, _k, sym in relocs.get(sec, []):
                if not value <= off < value + size or sym not in here or sym in at_code or known.get(syms[sym][0]) is not None:
                    continue
                theirs = original(addr + off - value, 4)
                if len(theirs) == 4:
                    plus, = struct.unpack_from('<I', data, heads[sec][4] + off)
                    at_code[sym] = {(struct.unpack('<I', theirs)[0] - plus) & 0xFFFFFFFF}
                    changed = True
    out = []
    for i in sorted(here):
        name, value, size, _kind, sec, at = syms[i]
        found = at_code.get(i, set())
        addr = known.get(name)
        if addr is None and len(found) == 1:
            addr = next(iter(found))
        problem = None
        if addr is None:
            problem = 'its address is not clear' if i in at_code else None  # nothing that links uses it
        elif found and addr not in found:
            problem = 'the code uses %s' % ' '.join('%X' % a for a in sorted(found))
        elif heads[sec][1] == 1 and size:
            mine = bytearray(data[heads[sec][4] + value:heads[sec][4] + value + size])
            theirs = bytearray(original(addr, size))
            moved = []
            for off, _kind, sym in relocs.get(sec, []):
                if not value <= off < value + size:
                    continue
                # a pointer, or a place of a switch: where the C's goes, if it can be told
                k, (target, tvalue, _s, _k, tsec, _a) = off - value, syms[sym]
                there = None
                if tsec in code and code[tsec][0] in placed:
                    there = placed[code[tsec][0]] - code[tsec][1] + tvalue
                elif target in placed:
                    there = placed[target]
                elif known.get(target) is not None:
                    there = known[target]
                elif len(at_code.get(sym, ())) == 1:
                    there = next(iter(at_code[sym]))
                plus = struct.unpack_from('<I', mine, k)[0]
                orig = struct.unpack_from('<I', theirs, k)[0] if len(theirs) >= k + 4 else None
                if there is not None and orig is not None and (there + plus) & 0xFFFFFFFF != orig:
                    moved.append('+%X goes to %X, in the original to %X' % (k, there + plus, orig))
                mine[k:k + 4] = theirs[k:k + 4]
            if mine != theirs:
                first = next(k for k in range(size) if k >= len(theirs) or mine[k] != theirs[k])
                problem = 'differs from the original at +%X' % first
            elif moved:
                problem = '%d of %d pointers: %s' % (len(moved), size // 4, '; '.join(moved[:40]))
        out.append((name, addr, problem))
        struct.pack_into('<I', data, at + 4, addr or 0)
        struct.pack_into('<H', data, at + 14, 0xFFF1)  # an absolute address
        if data[at + 12] >> 4 == 1:  # weak: the data block's own label for it wins
            data[at + 12] = 0x20 | data[at + 12] & 15
    return bytes(data), out


def undefined(data):
    """The names an object uses and does not define."""
    shoff = struct.unpack_from('<I', data, 32)[0]
    shentsize, shnum = struct.unpack_from('<HH', data, 46)
    heads = [struct.unpack_from('<10I', data, shoff + i * shentsize) for i in range(shnum)]
    symtab = next(h for h in heads if h[1] == 2)
    strs = heads[symtab[6]][4]
    out = set()
    for at in range(symtab[4] + 16, symtab[4] + symtab[5], 16):
        name, _value, _size, _info, _other, sec = struct.unpack_from('<IIIBBH', data, at)
        if sec == 0 and name:
            out.add(data[strs + name:data.index(b'\0', strs + name)].decode('latin1'))
    return out


def main(argv):
    if len(argv) != 3:
        sys.exit(__doc__)
    data, out = rename(open(argv[1], 'rb').read())
    open(argv[2], 'wb').write(data)
    for func, label, size in out:
        print('%s %s %X' % (func, label, size))


if __name__ == '__main__':
    main(sys.argv)
