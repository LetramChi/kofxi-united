#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Compila el codigo de SNK ya escrito en C (src/game/*.c, *.cpp) y lo deja listo para el enlace.

Cada archivo se compila con las opciones del juego (cmatch.py) y entra al plan solo si calza
entero con la ROM: todas sus instrucciones, todas sus relocaciones y sus constantes. Un archivo
que todavia no calza, o que lleva @unfinished en su cabecera porque le faltan funciones, se
informa y queda fuera: su tramo sigue saliendo de los bloques.

Salida: OUTDIR/aw/game_NAME.obj y OUTDIR/game_placed.tsv (mismo formato que aw_placed.tsv).
Uso: gameobjs.py PROG AWSDK OUTDIR [SRC_DIR]   (entorno: SHC_DIR, SHC_SYSINC, WIBO)
"""
import contextlib, csv, io, re, struct, sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import cmatch


def add_labels(sysrof, raw, aliases):
    """exporta desde el objeto dueño los nombres de config/aliases.tsv que caen dentro de sus variables"""
    m = sysrof.modules(raw)[0]
    at = {n: (s, o) for s, o, n in m.symbols}
    new = [(at["_" + inside][0], at["_" + inside][1] + off, "_" + name) for name, inside, off in aliases
           if "_" + inside in at]
    if not new:
        return raw
    raw = bytearray(raw)
    p, last, flag = 0, None, None
    while p < len(raw) and raw[p + 1]:
        if raw[p] & 0x7F == 0x14:
            last, flag = p + raw[p + 1], raw[p + 4]
        if raw[p] & 0x7F == 0x06:               # la cabecera del modulo cuenta sus exportaciones
            q = p + raw[p + 1] - 1
            raw[p + 7:p + 9] = struct.pack(">H", struct.unpack(">H", raw[p + 7:p + 9])[0] + len(new))
            raw[q] = 255 - sum(raw[p:q]) & 255
        p += raw[p + 1]
    recs = b""
    for s, o, n in new:
        body = struct.pack(">HBIB", s, flag, o, len(n)) + n.encode()
        rec = bytes([0x14, len(body) + 3]) + body
        recs += rec + bytes([255 - sum(rec) & 255])
    end = p                                 # tras el ultimo registro, ceros hasta un multiplo de 256
    out = bytes(raw[:last]) + recs + bytes(raw[last:end])
    return out + bytes(-len(out) % 256)


def main():
    prog_path, awsdk, outdir = sys.argv[1], sys.argv[2], Path(sys.argv[3])
    srcdir = Path(sys.argv[4]) if len(sys.argv) > 4 else Path("src/game")
    (outdir / "aw").mkdir(parents=True, exist_ok=True)
    rows, out = [], []
    aliases = [(r[0], r[1], int(r[2])) for r in csv.reader(open(Path(__file__).resolve().parent.parent
               / "config" / "aliases.tsv"), delimiter="\t") if r and not r[0].startswith("#")]
    for src in sorted([*srcdir.glob("*.c"), *srcdir.glob("*.cpp")]):
        only = re.search(r"@data (\S+) ([0-9A-F]{8})", src.read_text(errors="replace")[:2000])
        if only:            # un archivo sin codigo: su seccion de datos, en la direccion que dice
            m, msg, raw = cmatch.compile_c(str(src), cmatch.DEFAULT_OPTS.split(), awsdk)
            sec = next((s for s in m.sections.values() if s.name == only[1]), None) if m else None
            at = int(only[2], 16) - 0x8C010000
            rom = Path(prog_path).read_bytes()[at:at + len(sec.data)] if sec else b""
            if not sec or not all(sec.reloc[i] or rom[i] == sec.data[i] for i in range(len(rom))):
                out.append(f"   {src.name}: no calza todavia"); continue
            (outdir / "aw" / f"game_{src.stem}.obj").write_bytes(raw)
            rows.append((f"game_{src.stem}.obj", m.name, only[1], only[2])); continue
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            sys.argv = ["cmatch", str(src), prog_path, "--awsdk", awsdk, "--show", "0",
                        "--map", str(outdir / "kofxi_sdk.map"), "--keep", str(outdir / "aw" / f"game_{src.stem}.obj")]
            try:
                rc = cmatch.main()
            except SystemExit as e:      # no compila: cmatch sale con el mensaje del compilador
                rc, buf = 1, io.StringIO(str(e))
        text = buf.getvalue()
        total = re.search(r"total: (\d+)/(\d+).*archivo ([0-9A-F]{8})", text)
        if "@unfinished" in src.read_text(errors="replace")[:2000]:
            # calza lo escrito, pero al archivo le faltan funciones: su objeto terminaria antes
            # que el de SNK y el enlazador rellenaria donde la ROM sigue con codigo
            out.append(f"   {src.name}: calza lo escrito, pero el archivo no esta terminado")
            (outdir / "aw" / f"game_{src.stem}.obj").unlink(missing_ok=True)
            continue
        if rc != 0 or not total:
            out.append(f"   {src.name}: no calza todavia ({total.group(1)}/{total.group(2)} instrucciones)" if total
                       else f"   {src.name}: no compila")
            (outdir / "aw" / f"game_{src.stem}.obj").unlink(missing_ok=True)
            continue
        sys.path.insert(0, str(Path(awsdk) / "tools"))
        import sysrof
        obj = outdir / "aw" / f"game_{src.stem}.obj"
        obj.write_bytes(add_labels(sysrof, obj.read_bytes(), aliases))
        m = sysrof.modules(obj.read_bytes())[0]
        code = next(s.name for s in m.sections.values() if s.name in ("P", "PSG"))
        rows.append((f"game_{src.stem}.obj", m.name, code, total.group(3)))
    with open(outdir / "game_placed.tsv", "w", newline="") as f:
        w = csv.writer(f, delimiter="\t", lineterminator="\n")
        w.writerow(["object", "module", "section", "address"])
        w.writerows(rows)
    print(f"archivos de SNK en C que calzan enteros: {len(rows)} de {len(rows) + len(out)}")
    for l in out:
        print(l)


if __name__ == "__main__":
    main()
