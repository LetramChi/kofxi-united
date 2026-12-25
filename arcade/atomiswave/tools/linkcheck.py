#!/usr/bin/env python3
"""linkcheck.py - compile every matching source of src/lib and check the names they use.

  linkcheck.py [--symbols games/kofxi/symbols.tsv]

Prints the names that two matching sources define, and the names a source imports that
neither another source nor the game's SDK symbol table defines. Run from the repository
root, with SHC_DIR, SHC_SYSINC and (on Linux or macOS) WIBO set as for shcmatch.py.
Exit status 0 only when every source compiled and every name resolved.
"""
import argparse, glob, os, shutil, subprocess, sys, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import shcmatch, symmap, sysrof


def compile_object(source, tmp, shc, env, wibo):
    shutil.copy(source, os.path.join(tmp, "m.c"))
    for h in glob.glob(os.path.join(os.path.dirname(os.path.abspath(source)), "*.h")):
        shutil.copy(h, tmp)
    optfile = shcmatch.find_options(source)
    opts = open(optfile).read().split() if os.path.exists(optfile) else []
    obj = os.path.join(tmp, "m.obj")
    cmd = ([wibo] if wibo else []) + [shc, "m.c", "-object=m.obj"] + opts
    r = subprocess.run(cmd, env=env, cwd=tmp, capture_output=True, text=True)
    if not os.path.exists(obj):
        raise RuntimeError("compile failed:\n" + (r.stdout + r.stderr).strip())
    return open(obj, "rb").read()


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--symbols", default="games/kofxi/symbols.tsv",
                    help="SDK symbol table whose names count as defined (default: %(default)s)")
    ap.add_argument("--sources", default="src/lib",
                    help="tree of matching sources to compile (default: %(default)s)")
    a = ap.parse_args()
    for v in ("SHC_DIR", "SHC_SYSINC"):
        if v not in os.environ:
            sys.exit("error: set %s (see --help)" % v)
    wibo = os.environ.get("WIBO")
    shc = shcmatch.find_shc(os.environ["SHC_DIR"])
    files = sorted(glob.glob(os.path.join(a.sources, "**", "*.c"), recursive=True))
    if not files:
        sys.exit("error: no sources under %s" % a.sources)
    exports, imports = {}, {}
    failed = []
    for f in files:
        name = os.path.relpath(f, a.sources)
        with tempfile.TemporaryDirectory() as tmp:
            env = dict(os.environ,
                       SHC_LIB=shcmatch.winpath(os.environ["SHC_DIR"], wibo),
                       SHC_INC=shcmatch.winpath(os.environ["SHC_SYSINC"], wibo),
                       SHC_TMP=shcmatch.winpath(tmp, wibo))
            try:
                raw = compile_object(f, tmp, shc, env, wibo)
            except RuntimeError as e:
                print("%s: %s" % (name, e))
                failed.append(name)
                continue
        mods = sysrof.modules(raw)
        if not mods:
            print("%s: no module in object" % name)
            failed.append(name)
            continue
        m = mods[0]
        for n in m.exports:
            exports.setdefault(n, []).append(name)
        for t, body in symmap.records(raw):
            if t != 0x0C:
                continue
            q = 0
            while q + 2 <= len(body):
                n = body[q + 1]
                importmap = body[q + 2:q + 2 + n].decode("latin-1")
                imports.setdefault(importmap, []).append(name)
                q += 2 + n
    sdk = set()
    if os.path.exists(a.symbols):
        lines = open(a.symbols).read().splitlines()
        for line in lines[1:]:
            cols = line.split("\t")
            if len(cols) > 1:
                sdk.add(cols[1])
    else:
        print("warning: no SDK symbol table at %s" % a.symbols)
    dup = {n: sorted(set(v)) for n, v in exports.items() if len(set(v)) > 1}
    missing = sorted(n for n in imports if n not in exports and n not in sdk)
    for n in sorted(dup):
        print("defined twice: %s (%s)" % (n, ", ".join(dup[n])))
    for n in missing:
        print("unresolved: %s (%s)" % (n, ", ".join(sorted(set(imports[n])))))
    print("%d sources compiled, %d exported names, %d duplicate, %d unresolved, %d failed" %
          (len(files) - len(failed), len(exports), len(dup), len(missing), len(failed)))
    return 1 if failed or dup or missing else 0


if __name__ == "__main__":
    sys.exit(main())
