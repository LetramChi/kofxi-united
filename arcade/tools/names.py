#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""The names we have given to the game's functions and variables, and their addresses: config/names.tsv.

A function without a name of its own is called f_ADDRESS, and a variable g_ADDRESS. The tools ask
here where each one is, whatever it is called.

Usage: names.py NAME|ADDRESS...       what an address is called, or where a name is
       names.py --rename OLD NEW      changes a name in the table, the sources, the port and the docs
       names.py --rename              puts the table's names wherever they still say f_ADDRESS or
                                      g_ADDRESS: for lines added to it. Then check with `make rom`
"""
import re, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
TABLE = ROOT / "config" / "names.tsv"


def table():
    """{name: address}"""
    rows = [l.split("\t") for l in TABLE.read_text().splitlines() if l and not l.startswith("#")]
    out = {r[1]: int(r[0], 16) for r in rows}
    if len(out) != len(rows) or len(set(out.values())) != len(rows):
        sys.exit(f"{TABLE.name}: a name or an address is there twice")
    return out


NAMES = table()
AT = {a: n for n, a in NAMES.items()}


def address(name, kinds="fg"):
    """where a function (or a variable) is, or None"""
    m = re.fullmatch(r"([%s])_([0-9A-Fa-f]{8})" % kinds, name)
    return int(m[2], 16) if m else NAMES.get(name)


def called(at):
    """what the function at an address is called"""
    return AT.get(at, f"f_{at:08X}")


def everywhere(new):
    """puts new[old name] in the place of each old name"""
    pat = re.compile(r"\b(?:" + "|".join(new) + r")\b") if len(new) < 100 else re.compile(r"\b[fg]_8C[0-9A-F]{6}\b")
    files = [p for d in ("src", "port/src", "port/include", "docs") for p in (ROOT / d).rglob("*")]
    files += [*(ROOT / "../port/src").glob("*"), *(ROOT / "../ps2/port/src").glob("*.[ch]"), *ROOT.glob("*.md"),    # the common code
              *(ROOT / "../ps2/docs").glob("*.md"), ROOT / "config/aliases.tsv", TABLE]                             # uses them in both
    n = 0
    for p in files:
        if p.suffix not in (".c", ".cpp", ".h", ".md", ".src", ".tsv"):
            continue
        s = p.read_bytes().decode("latin-1")
        t = pat.sub(lambda m: new.get(m[0], m[0]), s)
        if t != s:
            p.write_bytes(t.encode("latin-1"))
            n += sum(m[0] in new for m in pat.finditer(s))
    print(f"{n} places renamed")


def rename(names):
    if len(names) == 2:
        if names[0] not in NAMES or names[1] in NAMES:
            sys.exit(f"{names[0]} is not in the table, or {names[1]} is there already")
        everywhere({names[0]: names[1]})
    else:
        everywhere({f"{'g' if n[:2] == 'g_' else 'f'}_{a:08X}": n for n, a in NAMES.items()})


if __name__ == "__main__":
    if sys.argv[1:2] == ["--rename"]:
        rename(sys.argv[2:])
        sys.exit()
    elif len(sys.argv) < 2:
        sys.exit(__doc__)
    for a in sys.argv[1:]:
        if re.fullmatch(r"(0x|[fg]_)?[0-9A-Fa-f]{8}", a):
            print(called(int(a[-8:], 16)))
        elif not a.startswith("--"):
            print(f"{address(a):08X}" if address(a) else f"{a}: not in the table")
