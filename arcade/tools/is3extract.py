#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Extrae un archivo InstallShield 3 (_SETUP.1, firma 0x8C655D13) sin ejecutar el instalador.

El instalador del Katana SDK R2.00J es de 16 bits y no corre en Windows de 64 bits; su contenido
esta en _SETUP.1: una tabla de carpetas (GroupN), una tabla de archivos y cada archivo
comprimido con PKWARE DCL implode (se descomprime con el paquete `dclimplode`).

Uso:
  is3extract.py _SETUP.1 list                     lista carpeta, tamano y nombre
  is3extract.py _SETUP.1 extract OUTDIR [PATRON]   extrae (PATRON: fnmatch sobre Group/nombre)
"""
import fnmatch, struct, sys
from pathlib import Path

import dclimplode

MAGIC = 0x8C655D13


def read_toc(f):
    h = f.read(0x33)
    if struct.unpack_from("<I", h, 0)[0] != MAGIC:
        sys.exit("no es un archivo InstallShield 3")
    nfiles = struct.unpack_from("<H", h, 0x0C)[0]
    toc = struct.unpack_from("<I", h, 0x29)[0]
    ndirs = struct.unpack_from("<H", h, 0x31)[0]
    f.seek(toc)
    t = f.read()
    p, dirs = 0, []
    for _ in range(ndirs):
        cnt, size, nl = struct.unpack_from("<HHH", t, p)
        dirs.append(t[p + 6:p + 6 + nl].decode("latin-1"))
        p += size
    files = []
    for _ in range(nfiles):
        d = struct.unpack_from("<H", t, p + 1)[0]
        usize, csize, off, stamp = struct.unpack_from("<IIII", t, p + 3)
        esize = struct.unpack_from("<H", t, p + 23)[0]
        nl = t[p + 29]
        name = t[p + 30:p + 30 + nl].decode("latin-1")
        files.append((dirs[d], name, usize, csize, off, stamp))
        p += esize
    return dirs, files


def dosdate(v):
    date, time = v & 0xFFFF, v >> 16
    return f"{1980 + (date >> 9):04d}-{(date >> 5) & 15:02d}-{date & 31:02d} {time >> 11:02d}:{(time >> 5) & 63:02d}"


def main():
    src, cmd = sys.argv[1], sys.argv[2]
    with open(src, "rb") as f:
        dirs, files = read_toc(f)
        if cmd == "list":
            for d, n, us, cs, off, st in files:
                print(f"{d}\t{us}\t{dosdate(st)}\t{n}")
            return
        out = Path(sys.argv[3]); pat = sys.argv[4] if len(sys.argv) > 4 else "*"
        n_ok = n_bad = 0
        for d, n, us, cs, off, st in files:
            if not fnmatch.fnmatch(f"{d}/{n}", pat):
                continue
            f.seek(off)
            raw = f.read(cs)
            try:
                data = dclimplode.decompressobj().decompress(raw)
            except Exception as e:                # noqa: BLE001
                print(f"error {d}/{n}: {e}", file=sys.stderr); n_bad += 1; continue
            if len(data) != us:
                print(f"tamano distinto {d}/{n}: {len(data)} != {us}", file=sys.stderr); n_bad += 1
            (out / d).mkdir(parents=True, exist_ok=True)
            (out / d / n).write_bytes(data)
            n_ok += 1
        print(f"extraidos {n_ok}, con error {n_bad}")


if __name__ == "__main__":
    main()
