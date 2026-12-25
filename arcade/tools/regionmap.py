#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Mapa de regiones del programa de KOF XI (Atomiswave).

Clasifica cada byte del programa desencriptado segun su origen:
  sdk        modulo de Katana R2.00J identico (fuera de relocaciones): se enlaza tal cual
  sdk_part   modulo del SDK encontrado pero distinto (near/partial)
  aw         codigo de las librerias de Atomiswave que atomiswave ya compila 1:1
  game       funcion del juego (SNK), segun functions.tsv del decomp
  other      sin clasificar (datos del juego, constantes, relleno)

Uso:
  regionmap.py PROG AWSDK FUNCTIONS_TSV [--out regions.tsv]

FUNCTIONS_TSV es el census.tsv de tools/census.py (o un functions.tsv externo).
"""
import argparse, csv, hashlib, sys
from pathlib import Path

BASE = 0x8C010000
PRIO = {"sdk": 5, "aw": 4, "game": 3, "sdk_part": 2, "other": 0}

def rows(path):
    with open(path, newline="") as f:
        for r in csv.reader(f, delimiter="\t"):
            if r and not r[0].startswith("#"):
                yield r

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("prog"); ap.add_argument("awsdk"); ap.add_argument("functions")
    ap.add_argument("--out", default="regions.tsv")
    a = ap.parse_args()

    data = Path(a.prog).read_bytes()
    n = len(data)
    kind = bytearray(n)            # prioridad ganadora por byte
    owner = [None] * n
    names = {v: k for k, v in PRIO.items()}

    def mark(start, size, k, who):
        lo = max(start - BASE, 0); hi = min(start - BASE + size, n)
        p = PRIO[k]
        for i in range(lo, hi):
            if p > kind[i]:
                kind[i] = p; owner[i] = who

    g = Path(a.awsdk) / "games" / "kofxi"
    # 1. modulos del SDK
    it = rows(g / "modules.tsv"); next(it)
    for addr, size, verdict, same, lib, mod, sect, sym in it:
        k = "sdk" if verdict in ("exact", "twin") else "sdk_part"
        mark(int(addr, 16), int(size), k, f"{lib}:{mod}:{sect}")

    # 2. funciones (tamanos) del decomp
    funcs = {}
    it = rows(a.functions); head = next(it)
    ours = "found" in head                     # census.tsv propio, o functions.tsv del decomp
    for r in it:
        funcs[int(r[0], 16)] = (int(r[1]), r[3] in ("sdk", "aw") if ours else r[3] == "1")

    # 3. codigo atomiswave: cada simbolo publico conocido + su funcion
    aw_missing = []
    for t in ("sx_symbols.tsv", "aw_symbols.tsv"):
        for addr, sym, mod in rows(g / t):
            ad = int(addr, 16)
            if ad in funcs:
                mark(ad, funcs[ad][0], "aw", mod)
            else:
                aw_missing.append((addr, sym, mod))

    # 4. funciones del juego (no SDK)
    for ad, (size, sdk) in funcs.items():
        if not sdk:
            mark(ad, size, "game", "game")

    # resumen
    tot = {k: 0 for k in PRIO}
    for b in kind:
        tot[names[b]] += 1
    # tramos contiguos
    spans = []
    i = 0
    while i < n:
        j = i
        while j < n and kind[j] == kind[i] and owner[j] == owner[i]:
            j += 1
        spans.append((BASE + i, j - i, names[kind[i]], owner[i] or "-"))
        i = j
    with open(a.out, "w", newline="") as f:
        w = csv.writer(f, delimiter="\t", lineterminator="\n")
        w.writerow(["address", "size", "kind", "owner"])
        for s in spans:
            w.writerow([f"{s[0]:08X}", s[1], s[2], s[3]])

    print(f"programa: {n} bytes  sha1 {hashlib.sha1(data).hexdigest()}")
    for k in ("sdk", "aw", "game", "sdk_part", "other"):
        print(f"  {k:9s} {tot[k]:9,d} bytes  {100*tot[k]/n:5.1f} %")
    print(f"tramos: {len(spans)}  -> {a.out}")
    if aw_missing:
        print(f"simbolos aw sin funcion en functions.tsv: {len(aw_missing)}", file=sys.stderr)
        for m in aw_missing[:10]:
            print("   ", *m, file=sys.stderr)

if __name__ == "__main__":
    main()
