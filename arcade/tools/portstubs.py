#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Para el port: los nombres que los objetos del juego piden y nadie define todavia.

Escribe OUT.c con un reemplazo que avisa la primera vez que lo llaman y devuelve 0, y OUT.ld con
los nombres de config/aliases.tsv como desplazamientos dentro de su variable.
Uso: portstubs.py OUT_SIN_EXTENSION [--known LIBRERIA.o ...] OBJETO.o ...
"""
import csv, re, subprocess, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
LIBC = set("memcpy memcmp memset strcmp strcpy strlen strncmp strncpy sprintf vsprintf rand srand sinf cosf atanf ceilf fabsf log10f "
           "printf fprintf abs strcat".split())


def symbols(objs, nm):
    need, have = set(), set()
    for l in subprocess.run([nm, *objs], capture_output=True, text=True).stdout.splitlines():
        p = l.split()
        if len(p) == 2 and p[0] == "U": need.add(p[1])
        elif len(p) == 3 and p[1].isupper(): have.add(p[2])
    return need, have


def main():
    nm = "nm"
    a = sys.argv[1:]
    if a[0] == "--nm":
        nm = a[1]; a = a[2:]
    out, objs = Path(a[0]), a[1:]
    # lo que falta es lo que pide el juego: las demas funciones de la biblioteca de C son del port
    need = symbols([o for o in objs if Path(o).parent.name != "port"], nm)[0]
    have = symbols(objs, nm)[1]
    us = "_" if any(x.startswith("_f_8C") for x in have) else ""        # Windows antepone un _
    al = [(r[0], r[1], r[2]) for r in csv.reader(open(ROOT / "config/aliases.tsv"), delimiter="\t")
          if r and not r[0].startswith("#")]
    out.with_suffix(".ld").write_text("".join(f"{us}{n} = {us}{i} + {o};\n" for n, i, o in al))
    names = sorted(x[len(us):] for x in need - have if x.startswith(us))
    names = [n for n in names if n not in LIBC and n not in {x[0] for x in al} and re.fullmatch(r"[a-zA-Z]\w*", n)
             and not n.startswith("_")]
    data = [n for n in names if n.startswith(("g_", "sxMenuFrame", "sxMenuExit")) or n == "pGlobal"]
    funcs = [n for n in names if n not in data]
    out.with_suffix(".c").write_text(
        "/* generado por tools/portstubs.py: lo que falta por reemplazar */\n"
        "long port_missing(const char *name, int *seen);\n"
        + "".join(f"long {n}(void) {{ static int seen; return port_missing(\"{n}\", &seen); }}\n" for n in funcs)
        + "".join(f"long {n}[64];\n" for n in data))
    out.with_suffix(".txt").write_text("\n".join(names) + "\n")
    print(f"funciones por reemplazar: {len(funcs)}; datos: {len(data)}")


if __name__ == "__main__":
    main()
