#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Lee el mapa de lnk (print FILE.map) y lo compara con el plan de enlace: para cada seccion de
cada unidad, la direccion donde quedo y la que tiene en la ROM. Muestra la primera diferencia
de cada seccion.

Uso: mapcheck.py MAP LINKPLAN_TSV
"""
import csv, re, sys
from collections import defaultdict


def read_map(path):
    text = open(path, encoding="latin-1").read()
    out, sect = [], None
    lines = text.splitlines()
    i = 0
    rng = re.compile(r"^(\S+)?\s+H'([0-9A-F]{8})\s+-\s+H'([0-9A-F]{8})\s+H'([0-9A-F]{8})")
    while i < len(lines):
        m = rng.match(lines[i])
        if m and i + 1 < len(lines) and not lines[i + 1].startswith("*"):
            if m.group(1):
                sect = m.group(1)
            unit = lines[i + 1].split()[0] if lines[i + 1].strip() else "?"
            out.append((sect, int(m.group(2), 16), int(m.group(4), 16), unit))
            i += 2; continue
        i += 1
    return out


def main():
    placed = read_map(sys.argv[1])
    plan = defaultdict(list)
    for addr, size, sec, kind, inp in list(csv.reader(open(sys.argv[2]), delimiter="\t"))[1:]:
        unit = inp.split("(")[1][:-1] if kind == "sdk" else inp
        plan[(sec, unit)].append((int(addr, 16), int(size)))
    shown = set()
    extra = defaultdict(int)
    for sec, start, length, unit in placed:
        want = plan.get((sec, unit))
        if not want:
            extra[sec] += length; continue
        a, sz = want[0]
        if (start != a or length != sz) and sec not in shown:
            shown.add(sec)
            print(f"{sec}: {unit} en {start:08X} ({length} B), en la ROM {a:08X} ({sz} B)")
    for s, n in extra.items():
        print(f"seccion {s}: {n} bytes de unidades que no estan en el plan")
    if not shown and not extra:
        print("todas las unidades en su direccion")


if __name__ == "__main__":
    main()
