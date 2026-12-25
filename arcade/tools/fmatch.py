#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Compara funciones sueltas de un archivo C con la ROM, cada una en su propia direccion.

A diferencia de cmatch.py (el archivo entero, posicion por posicion) alinea las instrucciones,
asi que sirve mientras el archivo esta a medias: no importa que una funcion de arriba tenga otro
largo, ni que una llamada salga `jsr` porque la funcion llamada todavia no esta escrita, ni
donde caen los literales. La ultima palabra la tiene cmatch.py.

Uso: fmatch.py SOURCE.c FUNC [FUNC...]     (PROG=build/kofxi.bin, AWSDK=atomiswave por entorno)
"""
import os
import sys, re, difflib
from pathlib import Path
sys.path.insert(0, str(Path(__file__).parent))
import cmatch, capstone
from sh4fpu import fpu
BASE = 0x8C010000
prog = open(os.environ.get('PROG', 'build/kofxi.bin'), 'rb').read()
m, msgs, raw = cmatch.compile_c(sys.argv[1], cmatch.DEFAULT_OPTS.split(), os.environ.get('AWSDK', 'atomiswave'))
if msgs:
    print(msgs)
key = next(k for k, s in m.sections.items() if s.name in ("P", "PSG"))
code = m.sections[key]
funcs = sorted((off, name.lstrip("_")) for si, off, name in m.symbols if si == key)
ends = {funcs[i][1]: (funcs[i][0], funcs[i + 1][0] if i + 1 < len(funcs) else len(code.data)) for i in range(len(funcs))}
md = capstone.Cs(capstone.CS_ARCH_SH, capstone.CS_MODE_SH4 | capstone.CS_MODE_LITTLE_ENDIAN)

def norm(buf):
    out = []
    for k in range(0, len(buf) - 1, 2):
        ins = list(md.disasm(buf[k:k + 2], k))
        w = buf[k] | buf[k + 1] << 8
        s = f"{ins[0].mnemonic} {ins[0].op_str}" if ins else (fpu(w) or f".word {w:04X}")
        s = re.sub(r'0x[0-9a-f]+', 'X', s)
        out.append(s)
    return out

for name in sys.argv[2:]:
    off, end = ends[name]
    ours = bytes(code.data[off:end])
    a = int(name[2:], 16)
    rom = prog[a - BASE:a - BASE + len(ours) + 64]
    o, t = norm(ours), norm(rom)
    rel = [bool(code.reloc[off + k] or code.reloc[off + k + 1]) for k in range(0, len(ours) - 1, 2)]
    sm = difflib.SequenceMatcher(None, o, t, autojunk=False)
    bad = []
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == 'equal':
            continue
        oo, tt = o[i1:i2], t[j1:j2]
        if j1 >= len(t) - 40 and i2 == len(o):
            continue
        if all(x.startswith('.word') for x in oo + tt):
            continue
        if oo and len(oo) == len(tt) and all(rel[i1:i2]):     # literales por resolver
            continue
        if oo and len(oo) == len(tt) and all(r or x.startswith('.word') for r, x in zip(rel[i1:i2], oo)):
            continue
        if tt == ['bsr X'] and len(oo) == 2 and oo[1].startswith('jsr'):
            continue
        if i1 >= len(o) - 1:
            continue
        bad.append((tag, i1, oo, tt))
    cost = sum(max(len([x for x in b[2] if not x.startswith('.word')]), len([x for x in b[3] if not x.startswith('.word')])) for b in bad)
    print(f"{name}: {'OK' if not bad else str(len(bad)) + ' diffs'} cost={cost}")
    for b in bad[:20]:
        print('   ', b[0], hex(a + 2 * b[1]), b[2], '| ROM', b[3])
