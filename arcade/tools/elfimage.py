#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Saca la imagen cargable de un ELF32 SH-4 little-endian (salida de lnk) y la compara.

Uso: elfimage.py KOFXI.ELF OUT.BIN [EXPECTED_SHA1 [END]]

END (hex) es el final de la imagen: lo que el ELF tenga desde ahi (areas de trabajo en RAM) no es
ROM, y lo que falte hasta ahi son ceros.
"""
import hashlib, struct, sys

def main():
    elf = open(sys.argv[1], "rb").read()
    if elf[:4] != b"\x7fELF" or elf[4] != 1 or elf[5] != 1:
        sys.exit("no es un ELF32 little-endian")
    phoff, = struct.unpack_from("<I", elf, 28)
    phentsize, phnum = struct.unpack_from("<HH", elf, 42)
    segs = []
    for i in range(phnum):
        p_type, off, vaddr, paddr, filesz, memsz, flags, align = struct.unpack_from(
            "<8I", elf, phoff + i * phentsize)
        if p_type == 1 and filesz:
            segs.append((vaddr, elf[off:off + filesz]))
    if len(sys.argv) > 4:
        end = int(sys.argv[4], 16)
        segs = [(a, d[:max(0, end - a)]) for a, d in segs if a < end]
    if not segs:
        sys.exit("el ELF no tiene segmentos cargables")
    lo = min(a for a, _ in segs); hi = max(a + len(d) for a, d in segs)
    if len(sys.argv) > 4:
        hi = max(hi, end)
    img = bytearray(hi - lo)
    for a, d in segs:
        img[a - lo:a - lo + len(d)] = d
    open(sys.argv[2], "wb").write(img)
    got = hashlib.sha1(img).hexdigest()
    print(f"{sys.argv[2]}: {len(img)} bytes desde {lo:08X}  sha1 {got}")
    if len(sys.argv) > 3:
        ok = got == sys.argv[3].lower()
        print("MATCH" if ok else "DIFFERS")
        sys.exit(0 if ok else 1)

if __name__ == "__main__":
    main()
