#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Lee de la ROM tablas de lineas de texto de SNK (SX_MENU_TEXT: size, color, loc, str), cada una
seguida de su cantidad, y las escribe como C. Una ayuda para escribir los archivos de los menus.

Uso: textlines.py PROG START END   (direcciones en hex; START en la primera tabla)
"""
import struct, sys

BASE = 0x8C010000
COLORS = {0xFFC0C0C0: "WHITE", 0xFF00C000: "GREEN"}


def main():
    prog = open(sys.argv[1], "rb").read()
    a, end = int(sys.argv[2], 16), int(sys.argv[3], 16)
    w = lambda x: struct.unpack_from("<I", prog, x - BASE)[0]
    def cstr(p):
        o = p - BASE
        s = prog[o:prog.index(b"\0", o)].decode("latin-1")
        return '"' + s.replace("\\", "\\\\").replace('"', '\\"') + '"'
    while a < end:
        start, rows = a, []
        while True:
            if rows and w(a) == len(rows) and not (w(a + 4) >> 24 == 0xFF and (w(a + 12) >> 20) == 0x8C1):
                break
            size, color, loc, s = w(a), w(a + 4), w(a + 8), w(a + 12)
            x, y = loc & 0xFFFF, loc >> 16
            rows.append(f"    {{ {size}, {COLORS.get(color, hex(color))}, LOC({x}, {y}), {cstr(s)} }},")
            a += 16
        print(f"const SX_MENU_TEXT g_{start:08X}[] = {{")
        print("\n".join(rows))
        print("};")
        print(f"const long g_{a:08X} = sizeof g_{start:08X} / sizeof g_{start:08X}[0];\n")
        a += 4


if __name__ == "__main__":
    main()
