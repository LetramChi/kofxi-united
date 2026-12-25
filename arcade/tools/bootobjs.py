#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""El arranque y los modulos de Sega que el juego enlazo en otra compilacion.

1. src/boot/*.src, ensamblado con asmsh: OUTDIR/aw/NAME.obj. La direccion sale de su fuente:
   una linea `; ---- 8C010000: ...` seguida de su primera .SECTION.
2. config/rebuilt.tsv: modulos de la libreria iguales byte a byte salvo su cadena de version. Se
   copian de la libreria a OUTDIR/aw/NAME.obj con la cadena del juego. La copia vive solo en OUTDIR.

Salida: ademas, OUTDIR/boot_placed.tsv (mismo formato que aw_placed.tsv).
Uso: bootobjs.py PROG AWSDK OUTDIR LIBS   (entorno: SHC_DIR, WIBO)
"""
import csv, os, re, subprocess, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BASE = 0x8C010000


def slice_module(sysrof, raw, name):
    """los registros de un modulo de una libreria: es un objeto completo"""
    ms = sysrof.modules(raw)
    i = next(i for i, m in enumerate(ms) if m.name == name)
    return raw[ms[i].offset:ms[i + 1].offset if i + 1 < len(ms) else len(raw)]


def patch(raw, old, new):
    """cambia una cadena del mismo largo y recalcula la suma del registro que la lleva"""
    assert len(old) == len(new) and raw.count(old) == 1, "la cadena no esta una sola vez"
    out, p, at = bytearray(raw), 0, raw.index(old)
    out[at:at + len(old)] = new
    while p < len(raw):
        n = raw[p + 1]
        if p <= at < p + n:
            assert sum(raw[p:p + n]) & 255 == 255 and at + len(old) < p + n
            out[p + n - 1] = (255 - sum(out[p:p + n - 1])) & 255
            return bytes(out)
        p += n
    sys.exit("bootobjs: registro no encontrado")


def main():
    prog, awsdk, outdir, libs = Path(sys.argv[1]).read_bytes(), Path(sys.argv[2]), Path(sys.argv[3]), Path(sys.argv[4])
    sys.path.insert(0, str(awsdk / "tools"))
    import sysrof
    aw = outdir / "aw"; aw.mkdir(parents=True, exist_ok=True)
    rows = []
    for src in sorted((ROOT / "src" / "boot").glob("*.src")):
        text = src.read_text()
        (aw / src.name).write_text(text.replace("\n", "\r\n"), newline="")
        r = subprocess.run([os.environ["WIBO"], f"{os.environ['SHC_DIR']}/asmsh.exe", src.name, "-cpu=sh4",
                            "-endian=little", f"-object={src.stem}.obj"], cwd=aw, capture_output=True, text=True)
        if r.returncode:
            sys.exit(r.stdout)
        at, sect = re.search(r"; ---- ([0-9A-F]{8}):.*?\.SECTION\s+([^,\s]+)", text, re.S).groups()
        rows.append((f"{src.stem}.obj", src.stem, sect, at))
    for r in csv.reader(open(ROOT / "config" / "rebuilt.tsv"), delimiter="\t"):
        if not r or r[0].startswith("#"):
            continue
        addr, sect, lib, mod, old, new = r
        raw = patch(slice_module(sysrof, (libs / lib).read_bytes(), mod), old.encode(), new.encode())
        obj = f"sega_{mod.strip('_')}.obj"
        (aw / obj).write_bytes(raw)
        rows += [(obj, mod, s, a) for s, a in zip(sect.split(","), addr.split(","))]
    for obj, mod, sect, addr in rows:       # contra la ROM, salvo lo que rellena el enlazador
        m = sysrof.modules((aw / obj).read_bytes())[0]
        s = next(x for x in m.sections.values() if x.name == sect)
        a = int(addr, 16) - BASE
        if m.name != mod or any(not s.reloc[i] and s.data[i] != prog[a + i] for i in range(len(s.data))):
            sys.exit(f"bootobjs: {obj} no calza en {addr}")
    with open(outdir / "boot_placed.tsv", "w", newline="") as f:
        w = csv.writer(f, delimiter="\t", lineterminator="\n")
        w.writerow(["object", "module", "section", "address"]); w.writerows(rows)
    print(f"arranque y modulos de Sega de otra compilacion: {len({r[0] for r in rows})}")


if __name__ == "__main__":
    main()
