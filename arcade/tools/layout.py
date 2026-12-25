#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Comprueba config/layout.tsv contra la ROM y contra los modulos del SDK.

1. Lee la tabla de etiquetas de seccion a traves del codigo de arranque (syStartKn: _INIT en
   0x8C010268 y _INITSCT en 0x8C0102A0) y comprueba las filas marcadas `label`.
2. Comprueba que cada modulo exacto de Katana R2.00J (modules.tsv de atomiswave) cae en la region
   de su mismo nombre de seccion, y lista los que no.

Uso: layout.py PROG AWSDK [--layout config/layout.tsv]
"""
import argparse, csv, struct, sys
from pathlib import Path

BASE = 0x8C010000


def load_layout(path):
    rows = []
    for r in csv.reader(open(path), delimiter="\t"):
        if r and not r[0].startswith("#"):
            rows.append((r[0], int(r[1], 16), int(r[2], 16), r[3] == "yes", r[4], r[5]))
    return rows


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("prog"); ap.add_argument("awsdk")
    ap.add_argument("--layout", default=str(Path(__file__).resolve().parent.parent / "config" / "layout.tsv"))
    a = ap.parse_args()
    d = Path(a.prog).read_bytes()
    l = lambda x: struct.unpack_from("<I", d, x - BASE)[0]
    lay = load_layout(a.layout)
    ok = True

    # 1. la tabla de etiquetas, por el codigo que la usa: mov.l @(disp,PC) -> palabra -> valor
    def pool_word(pc):
        x = struct.unpack_from("<H", d, pc - BASE)[0]
        return l(l((pc & ~3) + 4 + (x & 0xFF) * 4))
    labels = {
        "B":    (pool_word(0x8C0102A8 - 8), pool_word(0x8C0102A4)),      # r5 inicio, r6 fin
        "D":    (pool_word(0x8C0102B6), None),                             # _D_ROM
        "DSG":  (pool_word(0x8C0102E0), None),                             # _DSG_ROM
        "BSG":  (pool_word(0x8C0102CC), pool_word(0x8C0102CE)),
        "BGAP": (pool_word(0x8C010268 + 0), None),
    }
    want = {"B": (0x8C15EA80, 0x8C38DC60), "D": (0x8C126CA4, None), "DSG": (0x8C1164B0, None),
            "BSG": (0x8C132900, 0x8C15EA80)}
    for k, v in want.items():
        got = labels[k]
        good = got[0] == v[0] and (v[1] is None or got[1] == v[1])
        ok &= good
        print(f"etiqueta {k:4s}: {got[0]:08X}" + (f"-{got[1]:08X}" if got[1] else "") + ("  OK" if good else "  DISTINTA"))
    reg = {name: (s, e) for name, s, e, *_ in lay}
    for name, s, e, img, src, note in lay:
        if name in ("B", "D", "DSG") and s != want[name][0]:
            print(f"layout.tsv: {name} empieza en {s:08X}, la etiqueta dice {want[name][0]:08X}"); ok = False

    # cobertura de la imagen: las regiones en la imagen son contiguas y llegan al final
    img = [(s, e, n) for n, s, e, i, *_ in lay if i]
    pos = BASE
    for s, e, n in img:
        if s != pos:
            print(f"hueco o solape antes de {n}: {pos:08X} != {s:08X}"); ok = False
        pos = e
    if pos != BASE + len(d):
        print(f"la ultima region termina en {pos:08X}, la imagen en {BASE+len(d):08X}"); ok = False

    # 2. modulos exactos del SDK en su region
    out = []
    with open(Path(a.awsdk) / "games" / "kofxi" / "modules.tsv") as f:
        r = csv.reader(f, delimiter="\t"); next(r)
        n = 0
        for addr, size, verdict, same, lib, mod, sect, sym in r:
            if verdict != "exact" or lib.startswith("R1"):
                continue
            n += 1
            ad = int(addr, 16)
            region = next((nm for nm, s, e, *_ in lay if s <= ad < e), None)
            if region != sect:
                out.append((addr, size, lib, mod, sect, region))
    print(f"modulos exactos de R2.00J: {n}; fuera de la region de su seccion: {len(out)}")
    for row in out:
        print("   ", *row)
    print("layout: OK" if ok else "layout: REVISAR")
    sys.exit(0 if ok else 1)


if __name__ == "__main__":
    main()
