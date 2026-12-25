#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Las letras de la pantalla del EVENT MODE (port/src/letters.c), sacadas de un .ttf o .woff.

Uso: fontgen.py Anton.woff > port/src/letters.c     (necesita Pillow, y fontTools para un .woff)
"""
import io, sys
from PIL import Image, ImageDraw, ImageFont

SIZES = [20, 44]                # puntos
CHARS = "".join(map(chr, range(33, 96)))

data = open(sys.argv[1], "rb").read()
if data[:4] in (b"wOFF", b"wOF2"):
    from fontTools.ttLib import TTFont
    f = TTFont(io.BytesIO(data)); f.flavor = None
    b = io.BytesIO(); f.save(b); data = b.getvalue()
bits, glyphs, heights = [], [], []
for s in SIZES:
    font = ImageFont.truetype(io.BytesIO(data), s)
    up, down = font.getmetrics()
    top = min(font.getbbox(c)[1] for c in "HX0"); h = font.getbbox("H")[3] - top + s // 6
    heights.append(h)
    for c in CHARS:
        w = round(font.getlength(c)); im = Image.new("L", (w + 2, h), 0)
        ImageDraw.Draw(im).text((1, -top), c, 255, font=font)
        glyphs.append((len(bits), w))
        px = list(im.getdata())
        bits += [px[i] >> 4 for i in range(len(px))]
        if len(bits) & 1: bits.append(0)
print("/* letters.c - made by tools/fontgen.py from Anton (SIL Open Font License, port/res/Anton-OFL.txt): the\n"
      " * characters 33 to 95 in %d sizes, four bits a dot. */" % len(SIZES))
print('#include "letters.h"\n')
print("const unsigned char letters_height[%d] = { %s };" % (len(SIZES), ", ".join(map(str, heights))))
print("const LETTER letters[%d][63] = {" % len(SIZES))
for k in range(len(SIZES)):
    g = glyphs[k * 63:k * 63 + 63]
    print("  {")
    for i in range(0, 63, 9): print("    " + " ".join("{%d,%d}," % x for x in g[i:i + 9]))
    print("  },")
print("};")
by = [bits[i] << 4 | bits[i + 1] for i in range(0, len(bits), 2)]
print("const unsigned char letters_dots[%d] = {" % len(by))
for i in range(0, len(by), 40): print(",".join(map(str, by[i:i + 40])) + ",")
print("};")
