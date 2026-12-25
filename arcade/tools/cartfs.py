#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Saca los archivos del cartucho (el "G1ROM FILESYSTEM" de sus ROM de datos) para el port.

Uso: cartfs.py AWSDK DESTINO ROM1.mrom1 ... ROM7.mrom7     (volcados cifrados, en orden)

Cada tres ROM (96 MB) forman un banco y cada banco empieza con el directorio: bloques de 64 bytes,
el primero con la firma y el numero de entradas; cada entrada lleva posicion, tamaño y nombre.
"""
import struct, sys
from pathlib import Path

KEY = 0xD3


def main():
    sys.path.insert(0, str(Path(sys.argv[1]) / "tools"))
    import awrom
    out = Path(sys.argv[2]); out.mkdir(parents=True, exist_ok=True)
    img = bytearray()
    for f in sys.argv[3:]:
        img += awrom.decrypt(Path(f).read_bytes(), KEY)
        print("descifrada", Path(f).name)
    if img[:16] != b"G1ROM FILESYSTEM":
        sys.exit("la primera ROM no tiene el directorio: revisa el orden y el volcado")
    n, = struct.unpack_from("<I", img, 16)
    files = 0
    for i in range(1, n + 1):
        fad, size = struct.unpack_from("<II", img, i * 64 + 8)
        name = bytes(img[i * 64 + 16:i * 64 + 64]).split(b"\0")[0].decode("ascii")
        if name in ("", ".", ".."):
            continue
        if fad + size > len(img):
            sys.exit(f"{name}: queda fuera de las ROM")
        (out / name).write_bytes(img[fad:fad + size]); files += 1
    print(f"{files} archivos en {out}")


if __name__ == "__main__":
    main()
