#!/usr/bin/env python3
"""shcmatch.py - compile one C file with Hitachi SHC and compare it with a program image.

  shcmatch.py SOURCE.c PROGRAM ADDRESS|find [--options FILE] [--base 0x8C010000]

Compiles SOURCE.c, takes the code section of the object and compares it with PROGRAM at
ADDRESS, skipping the words the linker fills in. Prints the percentage and the first
difference. Exit status 0 only on a full match.

Environment:
  SHC_DIR     folder with shc.exe and its helpers (SHC 5.1 Release 13 for Atomiswave games)
  SHC_SYSINC  folder with the compiler's own headers
  WIBO        path to wibo, to run the compiler on Linux or macOS; leave unset on Windows

Options come from --options, or from NAME.options next to SOURCE (for a file built with other
options than its folder), or from a file named `options` next to the source.
"""
import argparse, os, subprocess, sys, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import glob, sysrof


def _runs(sec):
    start = None
    for i in range(len(sec.data) + 1):
        ok = i < len(sec.data) and not sec.reloc[i]
        if ok and start is None:
            start = i
        elif not ok and start is not None:
            yield start, i
            start = None


def winpath(p, wibo):
    p = os.path.abspath(p)
    return "Z:" + p.replace("/", "\\") if wibo else p


def find_shc(directory):
    """Path to shc.exe in DIRECTORY, matching the name without regard to case."""
    for n in os.listdir(directory):
        if n.lower() == "shc.exe":
            return os.path.join(directory, n)
    return os.path.join(directory, "shc.exe")



def find_options(source):
    """NAME.options next to the source if there is one, else the nearest `options` file in the
    source's folder or the folders above it (up to src/lib)."""
    own = os.path.splitext(os.path.abspath(source))[0] + ".options"
    if os.path.exists(own):
        return own
    d = os.path.dirname(os.path.abspath(source))
    first = os.path.join(d, "options")
    while True:
        cand = os.path.join(d, "options")
        if os.path.exists(cand):
            return cand
        if os.path.basename(d) == "lib" or os.path.dirname(d) == d:
            return first
        d = os.path.dirname(d)

def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("source"); ap.add_argument("program"); ap.add_argument("address", help="hex address, or \"find\" to look for the code in the program")
    ap.add_argument("--map", action="store_true", help="also list the address of every exported function")
    ap.add_argument("--options"); ap.add_argument("--base", type=lambda s: int(s, 0), default=0x8C010000)
    ap.add_argument("--data", action="store_true", help="also check the constant (C) and initialised data (D) sections")
    ap.add_argument("--at", default="", help="where to check those sections instead of searching, e.g. C=8C115401,D=8C1324D0")
    a = ap.parse_args()
    for v in ("SHC_DIR", "SHC_SYSINC"):
        if v not in os.environ:
            sys.exit("error: set %s (see --help)" % v)
    wibo = os.environ.get("WIBO")
    optfile = a.options or find_options(a.source)
    opts = open(optfile).read().split() if os.path.exists(optfile) else []
    with tempfile.TemporaryDirectory() as tmp:
        # SHC rejects long or unusual paths: compile a copy under a short name, from inside tmp
        import shutil
        shutil.copy(a.source, os.path.join(tmp, "m.c"))
        for _h in glob.glob(os.path.join(os.path.dirname(os.path.abspath(a.source)), '*.h')): shutil.copy(_h, tmp)  # local headers
        obj = os.path.join(tmp, "m.obj")
        env = dict(os.environ, SHC_LIB=winpath(os.environ["SHC_DIR"], wibo),
                   SHC_INC=winpath(os.environ["SHC_SYSINC"], wibo), SHC_TMP=winpath(tmp, wibo))
        cmd = ([wibo] if wibo else []) + [find_shc(os.environ["SHC_DIR"]), "m.c", "-object=m.obj"] + opts
        r = subprocess.run(cmd, env=env, cwd=tmp, capture_output=True, text=True)
        out = (r.stdout + r.stderr).strip()
        if out:
            print(out)
        if not os.path.exists(obj):
            sys.exit("error: the compiler produced no object")
        mod = sysrof.modules(open(obj, "rb").read())[0]
    sec = next((s for s in mod.sections.values() if s.name.startswith("P")), None)
    image = open(a.program, "rb").read()
    if sec is None:
        # a module that is only data (a version string): ADDRESS is not used
        if not a.data:
            sys.exit("error: no code section in the object (use --data to check its data)")
        print("no code")
        at = dict((k, int(v, 16)) for k, v in (x.split("=") for x in a.at.split(",") if x))
        rc = 0
        for s in mod.sections.values():
            rc |= check_data(s, image, a.base, at.get(s.name[:1]))
        return rc
    if a.address == "find":
        run = max(((i, j) for i, j in _runs(sec)), key=lambda r: r[1] - r[0])
        pos = image.find(bytes(sec.data[run[0]:run[1]]))
        if pos < 0:
            print("not found: no copy of the longest relocation-free stretch (%d bytes)" % (run[1] - run[0]))
            return 1
        a.address = a.base + pos - run[0]
        print("found at %08X" % a.address)
    else:
        a.address = int(a.address, 16)
    rom = image[a.address - a.base:][:len(sec.data)]
    n = len(sec.data)
    same = sum(1 for i in range(n) if sec.reloc[i] or (i < len(rom) and sec.data[i] == rom[i]))
    print("%d bytes compiled, %d match (%.1f%%)" % (n, same, 100.0 * same / n))
    if a.map:
        key = next(k for k, v in mod.sections.items() if v is sec)
        for _, addr, name in sorted(x for x in mod.symbols if x[0] == key):
            print("%08X\t%s" % (a.address + addr, name.lstrip("_")))
    rc = 0
    if same != n:
        rc = 1
        show_first(sec, rom, a.address)
    if a.data:
        at = dict((k, int(v, 16)) for k, v in (x.split("=") for x in a.at.split(",") if x))
        for key, s in mod.sections.items():
            if s is sec:
                continue
            if not any(s.known):
                # no bytes to compare (B, uninitialised data): show where each variable falls
                names = ", ".join("%s +%X" % (n.lstrip("_"), o) for k, o, n in sorted(mod.symbols, key=lambda x: x[1]) if k == key)
                print("%s: %d bytes, no initial bytes; %s" % (s.name, len(s.data), names or "no public symbols"))
                continue
            rc |= check_data(s, image, a.base, at.get(s.name[:1]))
    return rc


def check_data(sec, image, base, addr):
    n = len(sec.data)
    if addr is None:
        runs = list(_runs(sec))
        if not runs:
            print("%s: %d bytes, all addresses; give its place with --at" % (sec.name, n))
            return 1
        r0, r1 = max(runs, key=lambda r: r[1] - r[0])
        pos = image.find(bytes(sec.data[r0:r1]))
        if pos < 0:
            print("%s: %d bytes, not found (no copy of its longest stretch, %d bytes)" % (sec.name, n, r1 - r0))
            return 1
        addr = base + pos - r0
    rom = image[addr - base:][:n]
    same = sum(1 for i in range(n) if sec.reloc[i] or (i < len(rom) and sec.data[i] == rom[i]))
    print("%s: at %08X, %d bytes, %d match (%.1f%%)" % (sec.name, addr, n, same, 100.0 * same / n))
    if same != n:
        show_first(sec, rom, addr)
        return 1
    return 0


def show_first(sec, rom, address):
    n = len(sec.data)
    first = next((i for i in range(0, n - 1, 2) if not (sec.reloc[i] or sec.reloc[i + 1]) and sec.data[i:i + 2] != rom[i:i + 2]), 0)
    print("first difference at %08X (+0x%X)" % (address + first, first))
    for i in range(max(0, first - 8), min(n, first + 16), 2):
        print("  %08X  program %s  compiled %s" % (address + i, rom[i:i + 2][::-1].hex(), bytes(sec.data[i:i + 2][::-1]).hex()))


if __name__ == "__main__":
    sys.exit(main())
