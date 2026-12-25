#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Compila las fuentes de las librerias de Atomiswave (atomiswave/) y ubica cada objeto en KOF XI.

Para cada .c de src/lib/sx y src/lib/shinobi_aw (con las opciones de su carpeta o su
NAME.options, como shcmatch.py) compila un objeto y busca su seccion de codigo en el programa:
se queda con los objetos cuyo codigo aparece identico (fuera de los campos de relocacion) en
un solo lugar. Un objeto sin codigo (solo una cadena de version) se busca por sus datos. Las
demas secciones (constantes, datos, areas de trabajo) las ubica despues linkplan.py por las
relocaciones, igual que con los modulos de Sega.

Salida: OUTDIR/aw/*.obj y OUTDIR/aw_placed.tsv (objeto, modulo, seccion, direccion).

Uso: awobjs.py PROG AWSDK OUTDIR   (entorno: SHC_DIR, SHC_SYSINC, WIBO como en atomiswave)
"""
import csv, os, sys, tempfile
from pathlib import Path

BASE = 0x8C010000

def main():
    prog_path, awsdk, outdir = sys.argv[1], Path(sys.argv[2]), Path(sys.argv[3])
    sys.path.insert(0, str(awsdk / "tools"))
    import linkcheck, shcmatch, sysrof
    prog = Path(prog_path).read_bytes()
    wibo = os.environ.get("WIBO")
    shc = shcmatch.find_shc(os.environ["SHC_DIR"])
    (outdir / "aw").mkdir(parents=True, exist_ok=True)
    rows, skipped = [], []
    sources = sorted(list((awsdk / "src/lib/sx").glob("*.c")) + list((awsdk / "src/lib/shinobi_aw").glob("*.c")))
    for src in sources:
        with tempfile.TemporaryDirectory() as tmp:
            env = dict(os.environ, SHC_LIB=shcmatch.winpath(os.environ["SHC_DIR"], wibo),
                       SHC_INC=shcmatch.winpath(os.environ["SHC_SYSINC"], wibo),
                       SHC_TMP=shcmatch.winpath(tmp, wibo))
            # como linkcheck.compile_object, pero con el nombre del archivo: es el de la unidad,
            # y lnk descarta las unidades repetidas
            import glob, shutil, subprocess
            shutil.copy(src, os.path.join(tmp, src.name))
            for h in glob.glob(str(src.parent / "*.h")):
                shutil.copy(h, tmp)
            optfile = shcmatch.find_options(str(src))
            opts = open(optfile).read().split() if os.path.exists(optfile) else []
            obj = os.path.join(tmp, src.stem + ".obj")
            subprocess.run(([wibo] if wibo else []) + [shc, src.name, f"-object={src.stem}.obj"] + opts,
                           env=env, cwd=tmp, capture_output=True, text=True)
            if not os.path.exists(obj):
                skipped.append((src.name, "no compila")); continue
            raw = open(obj, "rb").read()
        m = sysrof.modules(raw)[0]
        code = next((s for s in m.sections.values() if s.name.startswith("P")), None)
        target = code or next((s for s in m.sections.values() if any(s.known)), None)
        if target is None:
            skipped.append((src.name, "sin datos")); continue
        runs = list(shcmatch._runs(target))
        if not runs:
            skipped.append((src.name, "sin tramo fijo")); continue
        r0, r1 = max(runs, key=lambda r: r[1] - r[0])
        piece = bytes(target.data[r0:r1])
        hits, pos = [], prog.find(piece)
        while pos >= 0 and len(hits) < 3:
            hits.append(pos - r0); pos = prog.find(piece, pos + 1)
        good = [h for h in hits if 0 <= h and h + len(target.data) <= len(prog) and
                all(target.reloc[i] or not target.known[i] or prog[h + i] == target.data[i]
                    for i in range(len(target.data)))]
        if len(good) != 1:
            skipped.append((src.name, "no esta en KOF XI" if not good else "varias copias")); continue
        name = src.stem + ".obj"
        (outdir / "aw" / name).write_bytes(raw)
        rows.append((name, m.name, target.name, f"{BASE + good[0]:08X}"))
    with open(outdir / "aw_placed.tsv", "w", newline="") as f:
        w = csv.writer(f, delimiter="\t", lineterminator="\n")
        w.writerow(["object", "module", "section", "address"])
        w.writerows(rows)
    print(f"objetos de Atomiswave ubicados en KOF XI: {len(rows)}; fuera: {len(skipped)}")
    for n, why in skipped:
        print(f"   {n}: {why}")


if __name__ == "__main__":
    main()
