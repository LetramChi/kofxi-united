#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Comprueba que en el port las variables del juego guardan entre si las distancias de la RAM del
original: varios archivos leen como una sola estructura lo que en otro son variables seguidas.

Uso: portlayout.py NM EJECUTABLE
"""
import re, subprocess, sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import names

at = {}
for l in subprocess.run([sys.argv[1], sys.argv[2]], capture_output=True, text=True).stdout.splitlines():
    m = re.match(r"([0-9a-f]+) \w _?(g_\w+)$", l)
    if m and (names.address(m[2], "g") or 0) >= 0x8C189020:
        at[names.address(m[2], "g")] = int(m[1], 16)
base = min(at)
bad = [a for a in sorted(at) if at[a] - at[base] != a - base]
print(f"variables en RAM: {len(at)}; fuera de su sitio: {len(bad)}")
for a in bad[:5]:
    print(f"   g_{a:08X}: a {at[a] - at[base]} del principio, y era a {a - base}")
sys.exit(1 if bad else 0)
