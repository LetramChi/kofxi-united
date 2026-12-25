#!/usr/bin/env python3
"""modscan.py - which library modules does a program contain, exactly?

  modscan.py PROGRAM LIBS... [--base 0x8C010000] [-o modules.tsv]

LIBS are Hitachi libraries or objects (or folders of them). For every module
section of 16 bytes or more, the program is searched for the section's bytes,
ignoring the words the linker fills in. Verdicts:

  exact    every byte outside relocations is in the program: link this object
  near     90% or more: same module, another build of it
  partial  50% or more: same routine names, code changed
  (anything lower is not reported)

One line per section found, best library first when several have it. --symbols adds a
second table: every exported symbol of the exact modules, with its address in the program.
"""
import argparse, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import sysrof


def chunks(sec):
    """runs of bytes that are in the object and not relocated: [(start, end)]"""
    out, start = [], None
    for i in range(len(sec.data) + 1):
        good = i < len(sec.data) and sec.known[i] and not sec.reloc[i]
        if good and start is None:
            start = i
        elif not good and start is not None:
            out.append((start, i)); start = None
    return out


def locate(prog, sec):
    ch = chunks(sec)
    total = sum(e - s for s, e in ch)
    if total < 16:
        return None
    anchors = sorted(ch, key=lambda c: c[0] - c[1])[:3]
    best = (0, -1)
    tried = set()
    for s, e in anchors:
        if e - s < 8:
            continue
        key, pos, n = bytes(sec.data[s:e]), -1, 0
        while n < 64:
            pos = prog.find(key, pos + 1)
            if pos < 0:
                break
            n += 1
            base = pos - s
            if base < 0 or base in tried or base & 1:
                continue
            tried.add(base)
            same = sum(e2 - s2 for s2, e2 in ch if prog[base + s2:base + e2] == sec.data[s2:e2])
            if same < total:  # count byte by byte where a chunk differs
                same = sum(sum(1 for a, b in zip(prog[base + s2:base + e2], sec.data[s2:e2]) if a == b) for s2, e2 in ch)
            if same > best[0]:
                best = (same, base)
            if same == total:
                return total, total, base
    return (best[0], total, best[1]) if best[1] >= 0 else None


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("program"); ap.add_argument("libs", nargs="+")
    ap.add_argument("--base", type=lambda s: int(s, 0), default=0)
    ap.add_argument("-o", "--output", default="modules.tsv")
    ap.add_argument("--symbols", help="also write the exported symbols of the exact modules, with their addresses")
    a = ap.parse_args()
    prog = open(a.program, "rb").read()
    files = []
    for p in a.libs:
        if os.path.isdir(p):
            files += sorted(os.path.join(p, n) for n in os.listdir(p) if n.lower().endswith((".lib", ".obj")))
        else:
            files.append(p)
    rows, summary, syms = [], [], []
    for path in files:
        mods = sysrof.modules(open(path, "rb").read())
        count = {"exact": 0, "near": 0, "partial": 0}
        nbytes = 0
        for m in mods:
            for sec in m.sections.values():
                r = locate(prog, sec)
                if not r:
                    continue
                same, total, base = r
                ratio = same / total
                verdict = "exact" if same == total else "near" if ratio >= 0.9 else "partial" if ratio >= 0.5 else None
                if not verdict:
                    continue
                count[verdict] += 1
                if verdict == "exact":
                    nbytes += len(sec.data)
                    index = next(k for k, v in m.sections.items() if v is sec)
                    syms += [(base + addr, name, os.path.basename(path), m.name) for si, addr, name in m.symbols
                             if si == index and name and all(32 < ord(c) < 127 for c in name)]
                rows.append((base, len(sec.data), verdict, "%.3f" % ratio, path, m.name, sec.name,
                             m.exports[0] if m.exports else ""))
        summary.append((count["exact"], nbytes, count["near"], count["partial"], len(mods), path))
    rows.sort()
    with open(a.output, "w") as out:
        out.write("address\tsize\tverdict\tsame\tfile\tmodule\tsection\tfirst_symbol\n")
        for r in rows:
            out.write("%08X\t%d\t%s\t%s\t%s\t%s\t%s\t%s\n" % ((a.base + r[0],) + r[1:]))
    if a.symbols:
        with open(a.symbols, "w") as out:
            out.write("address\tsymbol\tlibrary\tmodule\n")
            for addr, name, lib, mod in sorted(set(syms)):
                out.write("%08X\t%s\t%s\t%s\n" % (a.base + addr, name, lib, mod))
    print("%6s %8s %5s %7s %8s  %s" % ("exact", "bytes", "near", "partial", "modules", "file"))
    for s in sorted(summary, reverse=True):
        if s[0] or s[2] or s[3]:
            print("%6d %8d %5d %7d %8d  %s" % s)
    print("details: %s" % a.output)


if __name__ == "__main__":
    main()
