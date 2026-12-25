#!/usr/bin/env python3
"""symmap.py - where the data a matching source uses sits in a program.

  symmap.py SOURCE.c PROGRAM ADDRESS|find [--base 0x8C010000] [--options FILE]

Compiles SOURCE as shcmatch.py does, lines its code up with the program at ADDRESS, and
reads every address the linker wrote into the code. For each outside name the source uses
it prints the address the program has for it; for the source's own sections (C, D, B) it
prints the address each section must start at for the program's code to be right, and
checks that every reference agrees. Use it to place data before writing it, and to see that
data written in the source lands where the program has it.
"""
import argparse, os, shutil, struct, subprocess, sys, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import glob, sysrof, shcmatch


def records(d):
    p = 0
    while p + 1 < len(d) and d[p + 1] >= 2:
        t, ln = d[p] & 0x7F, d[p + 1]
        yield t, d[p + 2:p + ln - 1]
        if t == 0x7F:
            break
        p += ln


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("source"); ap.add_argument("program"); ap.add_argument("address")
    ap.add_argument("--base", type=lambda s: int(s, 0), default=0x8C010000)
    ap.add_argument("--options", help="options file (default: as shcmatch.py finds it)")
    a = ap.parse_args()
    wibo = os.environ.get("WIBO")
    optfile = a.options or shcmatch.find_options(a.source)
    opts = open(optfile).read().split() if os.path.exists(optfile) else []
    with tempfile.TemporaryDirectory() as tmp:
        shutil.copy(a.source, os.path.join(tmp, "m.c"))
        for _h in glob.glob(os.path.join(os.path.dirname(os.path.abspath(a.source)), '*.h')): shutil.copy(_h, tmp)  # local headers
        env = dict(os.environ, SHC_LIB=shcmatch.winpath(os.environ["SHC_DIR"], wibo),
                   SHC_INC=shcmatch.winpath(os.environ["SHC_SYSINC"], wibo), SHC_TMP=shcmatch.winpath(tmp, wibo))
        cmd = ([wibo] if wibo else []) + [os.path.join(os.environ["SHC_DIR"], "shc.exe"), "m.c", "-object=m.obj"] + opts
        subprocess.run(cmd, env=env, cwd=tmp, capture_output=True)
        raw = open(os.path.join(tmp, "m.obj"), "rb").read()
    mod = sysrof.modules(raw)[0]
    names, imports, relocs, cur = [], [], [], 0
    for t, body in records(raw):
        if t == 0x08:
            q = 0
            while q + 17 <= len(body):
                n = body[q + 16]; names.append(body[q + 17:q + 17 + n].decode()); q += 17 + n
        elif t == 0x0C:
            q = 0
            while q + 2 <= len(body):
                n = body[q + 1]; imports.append(body[q + 2:q + 2 + n].decode()); q += 2 + n
        elif t == 0x1A:
            cur = struct.unpack(">I", body[:4])[0]
        elif t == 0x20:
            q = 0
            while q + 5 <= len(body):
                off = struct.unpack(">I", body[q + 1:q + 5])[0]
                end = body.find(b"\xff", q + 5)
                expr = body[q + 5:end]
                k = expr.rfind(b"\x08\x04")
                if k >= 0 and len(expr) >= k + 5:
                    relocs.append((cur, off, expr[k + 2], struct.unpack(">H", expr[k + 3:k + 5])[0]))
                q = end + 1
    pkey = next(k for k, s in mod.sections.items() if s.name.startswith("P"))
    code = mod.sections[pkey]
    image = open(a.program, "rb").read()
    if a.address == "find":
        run = max(shcmatch._runs(code), key=lambda r: r[1] - r[0])
        addr = a.base + image.find(bytes(code.data[run[0]:run[1]])) - run[0]
    else:
        addr = int(a.address, 16)
    found = {}
    for sec, off, kind, idx in relocs:
        if sec != pkey:
            continue
        addend = struct.unpack("<I", bytes(code.data[off:off + 4]))[0]
        value = struct.unpack("<I", image[addr - a.base + off:addr - a.base + off + 4])[0]
        name = imports[idx] if kind == 2 else "section " + names[idx]
        found.setdefault(name, set()).add((value - addend) & 0xFFFFFFFF)
    bad = 0
    for name in sorted(found):
        vals = sorted(found[name])
        if len(vals) > 1:
            bad = 1
        print("%-36s %s" % (name.lstrip("_"), " ".join("%08X" % v for v in vals) + ("   <- disagree" if len(vals) > 1 else "")))
    for k, sec in sorted(mod.sections.items()):
        if "section " + sec.name not in found and k != pkey:
            print("%-36s (not used by the code)" % ("section " + sec.name))
    print("sizes: " + "  ".join("%s %d (0x%X)" % (sec.name, len(sec.data), len(sec.data)) for k, sec in sorted(mod.sections.items())))
    return bad


if __name__ == "__main__":
    sys.exit(main())
