#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""port/src/words.h: the outlines of the letters that hd_write draws, for what the port writes over the game.

Use: fontgen.py Anton-Regular.ttf ArchivoBlack-Regular.ttf > ../port/src/words.h     (it needs fontTools)
"""
import sys
from fontTools.pens.basePen import decomposeQuadraticSegment
from fontTools.pens.recordingPen import DecomposingRecordingPen
from fontTools.ttLib import TTFont

print("/* Made by arcade/tools/fontgen.py from Anton (copyright 2020 The Anton Project Authors) and Archivo Black (copyright 2017 The Archivo Black\n"
      " * Project Authors). This file is under the SIL Open Font License, Version 1.1: https://openfontlicense.org. The rest of the program is not.\n"
      " * Each letter: how wide, with the room at its sides, in thousandths of the em, and its outline, as in anton.h. */")
for name, file in zip(("ANTON", "ARCHIVO"), sys.argv[1:]):
    f = TTFont(file)
    k = 1000 / f["head"].unitsPerEm
    glyphs, names = f.getGlyphSet(), f.getBestCmap()
    print("enum { WORDS_%s_CAP = %d };" % (name, round(f["OS/2"].sCapHeight * k)))
    print("static const char *const words_%s[128] = {" % name.lower())
    for c in range(32, 127):
        g = names.get(c)
        if g is None: continue
        pen = DecomposingRecordingPen(glyphs)
        glyphs[g].draw(pen)
        at = lambda p: "%d %d" % (round(p[0] * k), round(p[1] * k))
        out, first, here = [str(round(glyphs[g].width * k))], None, None
        for op, p in pen.value:
            if op == "moveTo": first = here = p[0]; out.append("M" + at(p[0]))
            elif op == "lineTo": here = p[0]; out.append("L" + at(p[0]))
            elif op == "qCurveTo":
                if p[-1] is None: raise SystemExit("%s: an outline without a corner" % g)
                for a, b in decomposeQuadraticSegment(p): out.append("Q" + at(a) + " " + at(b)); here = b
            elif op == "closePath" and here != first: out.append("L" + at(first))
        print("    [%d] = \"%s\"," % (c, " ".join(out)))
    print("};")
