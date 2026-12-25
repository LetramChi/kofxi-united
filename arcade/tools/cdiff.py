#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Alinea nuestro codigo con el de la ROM (difflib sobre las instrucciones sin operandos de
direccion) y muestra solo los tramos distintos: para encontrar lo que sobra o falta en una
funcion larga. Uso: cdiff.py SOURCE.c PROG [--awsdk DIR]"""
import difflib, re, subprocess, sys
r = subprocess.run([sys.executable, "-I", "tools/cmatch.py"] + sys.argv[1:] + ["--side", "--show", "0"],
                   capture_output=True, text=True)
out = r.stdout
if "total:" not in out:
    sys.exit("no compila o no se pudo comparar:\n" + r.stdout + r.stderr)
ours, rom = [], []
for l in out.splitlines():
    m = re.match(r"  ([0-9A-F]{8})  (.{32}) (?:!=|  ) (.*)$", l)
    if m:
        ours.append((m.group(1), m.group(2).strip())); rom.append((m.group(1), m.group(3).strip()))
norm = lambda s: re.sub(r"0x[0-9a-f]+", "X", s)
a = [norm(s) for _, s in ours if s]; b = [norm(s) for _, s in rom if s]
for op, i1, i2, j1, j2 in difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes():
    if op == "equal":
        continue
    print(f"{op}: nuestro {ours[i1][0] if i1 < len(ours) else '-'} {a[i1:i2]}  | ROM {rom[j1][0] if j1 < len(rom) else '-'} {b[j1:j2]}")
