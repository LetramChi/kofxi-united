#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Comprobacion sin herramientas de Hitachi: arma el programa desde build/asm como lo haria lnk
con build/kofxi.sub (cada seccion en el orden de `start`, y dentro de ella los bloques en el
orden de `input`, alineados a 4) y compara su SHA-1 con el esperado.

Uso: fakelink.py BUILDDIR EXPECTED_SHA1
"""
import hashlib, re, sys
from pathlib import Path


def main():
    build, want = Path(sys.argv[1]), sys.argv[2].lower()
    sub = (build / "kofxi.sub").read_text().splitlines()
    inputs = [l.split()[1] for l in sub if l.startswith("input ")]
    start = next(l for l in sub if l.startswith("start ")).split(None, 1)[1]
    order = [re.sub(r"\(.*\)", "", s) for s in start.split(",")]
    base = int(re.search(r"\(([0-9A-F]+)\)", start).group(1), 16)
    parts = {s: bytearray() for s in order}
    for obj in inputs:
        src = build / "asm" / (Path(obj.replace("\\", "/")).stem + ".src")
        text = src.read_text()
        sec = re.search(r"\.SECTION (\w+)", text).group(1)
        body = bytes(int(h, 16) for h in re.findall(r"H'([0-9A-F]{2})", text.split(".SECTION", 1)[1]))
        while len(parts[sec]) % 4:
            parts[sec].append(0)
        parts[sec] += body
    img = bytearray()
    for s in order:
        while len(img) % 4:
            img.append(0)
        img += parts[s]
    got = hashlib.sha1(img).hexdigest()
    print(f"{len(img)} bytes desde {base:08X} en {len(order)} secciones  sha1 {got}  "
          f"{'MATCH' if got == want else 'DIFFERS'}")
    sys.exit(0 if got == want else 1)


if __name__ == "__main__":
    main()
