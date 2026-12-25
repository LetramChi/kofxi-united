#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Parte el programa de KOF XI en bloques de ensamblador (asmsh), uno por region de regions.tsv,
cada uno en la seccion del enlace a la que pertenece (config/layout.tsv).

lnk junta los bloques de cada seccion en el orden de entrada y pone las secciones en el orden
de `start`; con los bloques en orden de direccion y las secciones en el orden de layout.tsv, el
resultado es el programa original byte a byte. Cuando un bloque se cambie por el objeto real
de un modulo, cada seccion de ese objeto cae en su region por el mismo mecanismo.

Los .src llevan bytes de la ROM: se generan en build/ desde el dump propio y nunca se suben.

Uso: split.py PROG REGIONS_TSV OUTDIR [--layout config/layout.tsv] [--whole]
"""
import argparse, csv
from pathlib import Path

BASE = 0x8C010000
CODE = {"STRT1", "PSG", "P"}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("prog"); ap.add_argument("regions"); ap.add_argument("outdir")
    ap.add_argument("--layout", default=str(Path(__file__).resolve().parent.parent / "config" / "layout.tsv"))
    ap.add_argument("--whole", action="store_true", help="un bloque por seccion")
    a = ap.parse_args()
    data = Path(a.prog).read_bytes()
    out = Path(a.outdir); (out / "asm").mkdir(parents=True, exist_ok=True)
    for old in (out / "asm").glob("*.src"):
        old.unlink()

    lay = [r for r in csv.reader(open(a.layout), delimiter="\t") if r and not r[0].startswith("#")]
    sections = [(r[0], int(r[1], 16), int(r[2], 16)) for r in lay if r[3] == "yes"]
    sect_of = lambda x: next(n for n, s, e in sections if s <= x < e)

    cuts = {s: f"{n}_start" for n, s, e in sections}
    if not a.whole:
        with open(a.regions, newline="") as f:
            r = csv.reader(f, delimiter="\t"); next(r)
            for addr, size, kind, owner in r:
                ad = int(addr, 16) & ~3              # lnk: secciones alineadas a 4
                if ad not in cuts or cuts[ad].endswith("_start"):
                    cuts[ad] = kind if kind != "sdk" else "sdk_" + owner.split(":")[1]
    order = sorted(cuts)
    ends = order[1:] + [BASE + len(data)]

    files = []
    for i, (lo, hi) in enumerate(zip(order, ends)):
        sec = sect_of(lo)
        tag = cuts[lo]
        name = f"{i:04d}_{lo:08X}_{''.join(ch if ch.isalnum() or ch == '_' else '_' for ch in tag)[:40]}"
        chunk = data[lo - BASE:hi - BASE]
        kind = "CODE" if sec in CODE else "DATA"
        lines = [f"; {tag} {lo:08X}-{hi:08X} ({len(chunk)} bytes), seccion {sec}; generado desde la ROM",
                 f"          .SECTION {sec},{kind},ALIGN=4"]
        for j in range(0, len(chunk), 16):
            lines.append("          .DATA.B " + ",".join(f"H'{b:02X}" for b in chunk[j:j + 16]))
        lines.append("          .END")
        (out / "asm" / (name + ".src")).write_text("\r\n".join(lines) + "\r\n")
        files.append((name, lo, hi, sec))

    with open(out / "blocks.tsv", "w", newline="") as f:
        w = csv.writer(f, delimiter="\t", lineterminator="\n")
        w.writerow(["file", "start", "end", "size", "section"])
        for n, lo, hi, sec in files:
            w.writerow([n, f"{lo:08X}", f"{hi:08X}", hi - lo, sec])
    start = ",".join(n for n, s, e in sections) + f"({sections[0][1]:X})"   # lnk: la direccion va tras el grupo
    (out / "kofxi.sub").write_text(
        "".join(f"input obj\\{n}.obj\n" for n, *_ in files)
        + "output kofxi.abs\nelf\nform a\n"
        + f"start {start}\nalign_section\nprint kofxi.map\nexit\n")
    print(f"{len(files)} bloques en {len(sections)} secciones; subcomando de enlace {out/'kofxi.sub'}")


if __name__ == "__main__":
    main()
