#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Parte el codigo del juego (SNK) en archivos fuente candidatos: las unidades de compilacion.

Dos reglas, las dos del compilador:
  - SHC usa `bsr` solo cuando la funcion llamada esta definida en el mismo archivo: una
    llamada bsr une a las dos funciones;
  - un pool de literales es de su archivo: una funcion que lee una palabra del pool de otra
    comparte archivo con ella.
Un archivo es un tramo contiguo, asi que todo lo que queda entre dos funciones unidas va al
mismo archivo. El resultado es una cota inferior: un archivo real puede juntar varias unidades
de esta lista (las funciones sin llamadas internas no dejan evidencia de su frontera).

Uso: units.py PROG AWSDK CENSUS_TSV --out units.tsv
"""
import argparse, csv, sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import census as C

AW_RANGE = (0x8C0F3E4C, 0x8C1055DC)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("prog"); ap.add_argument("awsdk"); ap.add_argument("census")
    ap.add_argument("--out", default="units.tsv")
    a = ap.parse_args()
    p = C.Prog(Path(a.prog).read_bytes())
    g = Path(a.awsdk) / "games" / "kofxi"

    lib = []
    with open(g / "modules.tsv") as f:
        r = csv.reader(f, delimiter="\t"); next(r)
        for addr, size, *_ in r:
            lib.append((int(addr, 16), int(addr, 16) + int(size)))
    lib.append(AW_RANGE)
    is_lib = lambda x: any(lo <= x < hi for lo, hi in lib)

    rows = [r for r in csv.reader(open(a.census), delimiter="\t")][1:]
    funcs = [(int(r[0], 16), int(r[1]), r[3]) for r in rows]
    game = [(s, size) for s, size, how in funcs if how not in ("sdk", "aw") and not is_lib(s)]
    starts = [s for s, _ in game]
    idx = {s: i for i, s in enumerate(starts)}
    import bisect

    def which(addr):
        i = bisect.bisect_right(starts, addr) - 1
        if i >= 0 and addr < starts[i] + game[i][1]:
            return i
        return None

    # parent[i] = indice del primer elemento de su grupo; uniones por intervalo
    reach = list(range(len(game)))           # reach[i]: hasta que indice llega el grupo que empieza en i
    ev_bsr = [0] * len(game); ev_pool = [0] * len(game)

    def join(i, j, ev):
        lo, hi = min(i, j), max(i, j)
        if reach[lo] < hi:
            reach[lo] = hi
        ev[lo] += 1

    ext = []
    for i, (s, size) in enumerate(game):
        seen, pool, out, tables, bad = C.analyse(p, s)
        e = max([x + 2 for x in seen] + [x + 2 for x in pool if x < s + size] + [s + 2])
        ext.append(min(e + (-e % 4), s + size))
        for t in out["bsr"]:
            j = idx.get(t)
            if j is None:
                j = which(t)
            if j is not None and j != i:
                join(i, j, ev_bsr)
        for w in pool:
            j = which(w)
            if j is not None and j != i:
                join(i, j, ev_pool)

    units, i, n = [], 0, len(game)
    while i < n:
        end, k, bsr_n, pool_n = reach[i], i, 0, 0
        while k <= end:
            end = max(end, reach[k]); bsr_n += ev_bsr[k]; pool_n += ev_pool[k]; k += 1
        s0 = game[i][0]; s1 = ext[end]
        units.append((s0, s1, end - i + 1, bsr_n, pool_n))
        i = end + 1

    with open(a.out, "w", newline="") as f:
        w = csv.writer(f, delimiter="\t", lineterminator="\n")
        w.writerow(["start", "end", "bytes", "functions", "bsr_links", "pool_links"])
        for s0, s1, nf, b, pl in units:
            w.writerow([f"{s0:08X}", f"{s1:08X}", s1 - s0, nf, b, pl])

    multi = [u for u in units if u[2] > 1]
    tot = sum(u[1] - u[0] for u in units)
    print(f"codigo del juego: {len(game)} funciones, {tot:,} bytes")
    print(f"unidades: {len(units)}; con varias funciones: {len(multi)} "
          f"({sum(u[2] for u in multi)} funciones, {sum(u[1]-u[0] for u in multi):,} bytes); "
          f"sueltas: {len(units)-len(multi)}")
    big = sorted(units, key=lambda u: -(u[1] - u[0]))[:8]
    print("las mayores:", ", ".join(f"{u[0]:08X}-{u[1]:08X} ({u[2]} fn, {u[1]-u[0]:,} B)" for u in big))


if __name__ == "__main__":
    main()
