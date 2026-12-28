#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Para las funciones que faltan, busca la mas parecida entre las ya escritas en C.

SNK copiaba y pegaba: muchas funciones son otra con dos lineas cambiadas (f_8C0924B4 y
f_8C092788, f_8C0967F0 y f_8C096AB0). Escribir la gemela a partir del C de la otra toma
minutos; leerla del desensamblado, mucho mas. Esto compara las instrucciones de cada funcion
de un tramo (sin registros, desplazamientos ni constantes) con las de todas las funciones que
ya estan en src/game y lista las que se parecen.

Uso: twins.py PROG CENSUS.tsv FROM TO [--src src/game] [--min 0.80]
  FROM y TO en hexadecimal (8C096DC2 8C098C00).
"""
import argparse, csv, difflib, re, sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
import capstone, names
from sh4fpu import fpu

BASE = 0x8C010000
md = capstone.Cs(capstone.CS_ARCH_SH, capstone.CS_MODE_SH4 | capstone.CS_MODE_LITTLE_ENDIAN)


def shape(buf):
    """Las instrucciones sin lo que cambia entre gemelas: registros, numeros, direcciones."""
    out = []
    for k in range(0, len(buf) - 1, 2):
        ins = list(md.disasm(buf[k:k + 2], k))
        w = buf[k] | buf[k + 1] << 8
        if ins:
            s = f"{ins[0].mnemonic} {ins[0].op_str}"
        else:
            s = fpu(w) or ".word"
        if s.startswith(".word"):
            continue
        s = re.sub(r"0x[0-9a-f]+|#-?\d+|\b\d+\b", "N", s)
        s = re.sub(r"\b(?:r\d+|fr\d+)\b", "R", s)
        out.append(s)
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("prog"); ap.add_argument("census"); ap.add_argument("lo"); ap.add_argument("hi")
    ap.add_argument("--src", default="src/game"); ap.add_argument("--min", type=float, default=0.80)
    a = ap.parse_args()
    prog = Path(a.prog).read_bytes()
    lo, hi = int(a.lo, 16), int(a.hi, 16)
    funcs = []
    for row in csv.reader(open(a.census), delimiter="\t"):
        if re.fullmatch(r"[0-9A-Fa-f]{8}", row[0]) and int(row[1]) >= 24:
            funcs.append((int(row[0], 16), int(row[1])))
    size = dict(funcs)
    written = {}
    for f in sorted(Path(a.src).glob("*.c")):
        if f.name.startswith("_"):
            continue
        for m in re.finditer(r"^[A-Za-z_][^\n;#]*\b(\w+)\([^\n]*\)\n\{", f.read_text(errors="replace"), re.M):
            ad = names.address(m.group(1), "f")
            if ad in size:
                written[ad] = f.name
    shapes = {ad: shape(prog[ad - BASE:ad - BASE + size[ad]]) for ad in written}
    todo = [(ad, n) for ad, n in funcs if lo <= ad < hi and ad not in written]
    print(f"{len(todo)} funciones sin escribir en {lo:08X}-{hi:08X}; {len(written)} ya escritas")
    found = 0
    for ad, n in todo:
        s = shape(prog[ad - BASE:ad - BASE + n])
        best = (0.0, None)
        for w, sw in shapes.items():
            if not 0.6 < len(sw) / max(1, len(s)) < 1.67:
                continue
            sm = difflib.SequenceMatcher(None, s, sw, autojunk=False)
            if sm.quick_ratio() <= max(best[0], a.min):
                continue
            r = sm.ratio()
            if r > best[0]:
                best = (r, w)
        if best[1] is not None and best[0] >= a.min:
            found += 1
            print(f"   f_{ad:08X} ({len(s):4d} instr)  ~ f_{best[1]:08X} en {written[best[1]]}  {best[0]*100:5.1f} %")
    # gemelas dentro del propio tramo: escribir una da la otra
    sh = {ad: shape(prog[ad - BASE:ad - BASE + n]) for ad, n in todo}
    pairs = []
    for i, (x, _) in enumerate(todo):
        for y, _ in todo[i + 1:]:
            if not 0.6 < len(sh[y]) / max(1, len(sh[x])) < 1.67 or len(sh[x]) < 30:
                continue
            sm = difflib.SequenceMatcher(None, sh[x], sh[y], autojunk=False)
            if sm.quick_ratio() >= a.min and sm.ratio() >= a.min:
                pairs.append((sm.ratio(), x, y))
    print(f"con gemela ya escrita: {found}; pares gemelos dentro del tramo: {len(pairs)}")
    for r, x, y in sorted(pairs, reverse=True)[:40]:
        print(f"   f_{x:08X} ~ f_{y:08X}  {r*100:5.1f} %  ({len(sh[x])} instr)")


if __name__ == "__main__":
    main()
