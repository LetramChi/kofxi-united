#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Desensambla un tramo del programa con lo que hace falta para escribir su C: los nombres que
ya se conocen (SDK, atomiswave, defines del enlace), las constantes del pool resueltas y, si apuntan
a texto, la cadena.

Uso: dis.py PROG START END [--build build] [--awsdk atomiswave]
"""
import argparse, csv, re, struct
from pathlib import Path

import capstone
import sys

BASE = 0x8C010000
sys.path.insert(0, str(Path(__file__).resolve().parent))
from sh4fpu import fpu  # noqa: E402


def names_from(awsdk, build):
    names = {}
    g = Path(awsdk) / "games" / "kofxi"
    for r in list(csv.reader(open(g / "symbols.tsv"), delimiter="\t"))[1:]:
        names[int(r[0], 16)] = r[1].lstrip("_")
    for t in ("sx_symbols.tsv", "aw_symbols.tsv"):
        for r in csv.reader(open(g / t), delimiter="\t"):
            names[int(r[0], 16)] = r[1]
    sub = Path(build) / "kofxi_sdk.sub"
    if sub.exists():
        for l in sub.read_text().splitlines():
            m = re.match(r"define _?(\w+)\(([0-9A-F]+)\)", l)
            if m:
                names.setdefault(int(m.group(2), 16), m.group(1))
    return names


def text_at(d, a):
    if not BASE <= a < BASE + len(d):
        return ""
    s = d[a - BASE:a - BASE + 48].split(b"\0")[0]
    return repr(s.decode("latin-1")) if len(s) >= 3 and all(32 <= c < 127 or c in (9, 10) for c in s) else ""


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("prog"); ap.add_argument("start"); ap.add_argument("end")
    ap.add_argument("--build", default="build"); ap.add_argument("--awsdk", default="atomiswave")
    a = ap.parse_args()
    d = Path(a.prog).read_bytes()
    names = names_from(a.awsdk, a.build)
    lo, hi = int(a.start, 16), int(a.end, 16)
    md = capstone.Cs(capstone.CS_ARCH_SH, capstone.CS_MODE_SH4 | capstone.CS_MODE_LITTLE_ENDIAN)
    pos = lo
    while pos < hi:
        got = False
        for i in md.disasm(d[pos - BASE:hi - BASE], pos):
            got = True
            note = ""
            x = struct.unpack_from("<H", d, i.address - BASE)[0]
            if x >> 12 == 0xD:
                t = (i.address & ~3) + 4 + (x & 0xFF) * 4
                v = struct.unpack_from("<I", d, t - BASE)[0]
                note = f"; ={v:08X} {names.get(v, '')} {text_at(d, v)}"
            elif x >> 12 == 0x9:
                t = i.address + 4 + (x & 0xFF) * 2
                v = struct.unpack_from("<h", d, t - BASE)[0]
                note = f"; ={v}"
            elif x >> 12 in (0xA, 0xB):
                dd = x & 0xFFF
                dd -= 0x1000 if dd & 0x800 else 0
                t = i.address + 4 + dd * 2
                note = f"; {names.get(t, '')}"
            lab = names.get(i.address)
            if lab:
                print(f"\n{lab}:")
            print(f"  {i.address:08X}  {x:04X}  {i.mnemonic:9s}{i.op_str:22s}{note}")
            pos = i.address + i.size
        if not got:
            x = struct.unpack_from('<H', d, pos - BASE)[0]
            print(f"  {pos:08X}  {x:04X}  {fpu(x) or '.word'}")
            pos += 2


if __name__ == "__main__":
    main()
