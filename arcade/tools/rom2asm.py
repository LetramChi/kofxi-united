#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""rom2asm.py PROG SOURCE.c FUNC START END

Anota FUNC en src/game/asm/<archivo>/rom.tsv. cmatch.py escribe entonces, al compilar y
desde la ROM que recibe (nunca en el repositorio), el codigo de la ROM entre START y END como palabras
(.DATA.W) y sus literales como .DATA.L, con nombre de simbolo cuando la direccion es la de un
f_/g_ que el archivo C nombra (asi el enlazador la reubica). cmatch.py pone ese texto en lugar
de la funcion en la salida de SHC del archivo (ver compile_c). Es para las funciones cuyo C
todavia no calza: el C se queda en el archivo como objetivo.
"""
import re, struct, sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import names as given

BASE = 0x8C010000


def make_asm(data, names, func, start, end):
    w = lambda a: struct.unpack_from("<H", data, a - BASE)[0]
    l = lambda a: struct.unpack_from("<I", data, a - BASE)[0]
    longs, words = set(), set()
    for a in range(start, end, 2):
        op = w(a)
        if op & 0xF000 == 0xD000:                      # mov.l @(disp,pc),rn
            longs.add(((a + 4) & ~3) + (op & 0xFF) * 4)
        elif op & 0xF000 == 0x9000:                    # mov.w @(disp,pc),rn
            words.add(a + 4 + (op & 0xFF) * 2)
        elif op & 0xFF00 == 0xC700:                    # mova @(disp,pc),r0
            longs.add(((a + 4) & ~3) + (op & 0xFF) * 4)
    out = [f"_{func}:"]
    a = start
    while a < end:
        if a in longs and a + 4 <= end:
            v = l(a)
            name = next((n for n in (given.called(v), f"g_{v:08X}") if n in names), None)
            out.append(f"          .DATA.L     {'_' + name if name else f'H{chr(39)}{v:08X}'}")
            a += 4
        else:
            out.append(f"          .DATA.W     H'{w(a):04X}")
            a += 2
    return "\n".join(out) + "\n"


def names_of(src):
    return {n for n in re.findall(r"\b[A-Za-z_]\w*\b", Path(src).read_text(errors="replace")) if given.address(n)}


def main():
    prog, src, func, start, end = sys.argv[1], Path(sys.argv[2]), sys.argv[3], int(sys.argv[4], 16), int(sys.argv[5], 16)
    text = make_asm(open(prog, "rb").read(), names_of(src), func, start, end)
    d = src.resolve().parent / "asm" / src.stem
    d.mkdir(parents=True, exist_ok=True)
    rows = [r for r in ((d / "rom.tsv").read_text().splitlines() if (d / "rom.tsv").exists() else []) if r.split("\t")[0] != func]
    rows.append(f"{func}\t{start:08X}\t{end:08X}")
    (d / "rom.tsv").write_text("\n".join(sorted(rows)) + "\n")
    print(f"{d / 'rom.tsv'}: {func} {end - start} bytes, {text.count('.DATA.L     _')} reubicaciones")


if __name__ == "__main__":
    main()
