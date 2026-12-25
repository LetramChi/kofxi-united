#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Compila un archivo C del juego con SHC y compara cada funcion con la ROM.

El codigo del archivo empieza en la direccion de su primera funcion (la menor de las que se
llaman f_XXXXXXXX o de las que declara config/symbols... ); cada funcion se compara con el
programa en su direccion, saltando los campos de relocacion. Muestra, por funcion, cuantas
instrucciones coinciden y la primera diferencia.

Uso: cmatch.py SOURCE.c PROG [--options FILE] [--show N]
Entorno: SHC_DIR, SHC_SYSINC, WIBO (como awobjs.py).
"""
import argparse, os, re, shutil, struct, subprocess, sys, tempfile
from pathlib import Path

BASE = 0x8C010000
DEFAULT_OPTS = "-cpu=sh4 -endian=little -fpu=single -division=cpu -optimize=0 -macsave=0"


def winpath(p, wibo):
    p = os.path.abspath(p)
    return "Z:" + p.replace("/", "\\") if wibo else p



def _line_size(line, addr):
    """bytes que ocupa una linea de la salida de SHC (o de un .s de tools/rom2asm.py)"""
    code = line.split(";")[0].strip()
    if not code or code.endswith(":"):
        return 0
    m = re.match(r"\.(DATA|RES)\.([BWL])\s+(.*)", code)
    if m:
        size = {"B": 1, "W": 2, "L": 4}[m.group(2)]
        n = len(m.group(3).split(",")) if m.group(1) == "DATA" else int(m.group(3))
        return size * n
    m = re.match(r"\.ALIGN\s+(\d+)", code)
    if m:
        return (-addr) % int(m.group(1))
    if code.startswith("."):
        return 0
    return 2


def _label_offsets(lines, start):
    out, pos = {}, 0
    for l in lines:
        m = re.match(r"(L\d+):", l)
        if m:
            out[m.group(1)] = pos
        pos += _line_size(l, start + pos)
    return out


def compile_c(src, opts, awsdk, keep=None, prog=None):
    sys.path.insert(0, str(Path(awsdk) / "tools"))
    import sysrof
    wibo = os.environ.get("WIBO")
    with tempfile.TemporaryDirectory() as tmp:
        shutil.copy(src, os.path.join(tmp, Path(src).name))
        # the game's headers (src/include) go next to the source: SHC finds "..." includes there,
        # and an -include path with a '-' in it (kofxi-atomiswave) is taken for an option
        inc = Path(src).resolve().parent.parent / "include"
        for h in (inc.glob("*.h") if inc.exists() else []):
            shutil.copy(h, tmp)
        incopt = []
        env = dict(os.environ, SHC_LIB=winpath(os.environ["SHC_DIR"], wibo),
                   SHC_INC=winpath(os.environ["SHC_SYSINC"], wibo), SHC_TMP=winpath(tmp, wibo))
        obj = Path(src).stem + ".obj"
        # a file with `#pragma asm` blocks (functions kept in assembly until their C matches) is
        # compiled to assembly first and then assembled with asmsh; SHC only takes those blocks
        # with -code=asmcode
        # functions kept in assembly: src/game/asm/<file>/<function>.s replaces that function's
        # code in SHC's assembly output of the file (the C stays in the file, so SHC still sizes
        # the calls and imports as before), and asmsh assembles the result
        asmdir = Path(src).resolve().parent / "asm" / Path(src).stem
        overrides = sorted(asmdir.glob("*.s")) if asmdir.is_dir() else []
        # functions taken from the ROM (asm/<file>/rom.tsv: name, start, end) are written here,
        # from the ROM, and never kept in the repository
        if (asmdir / "rom.tsv").exists():
            sys.path.insert(0, str(Path(__file__).resolve().parent))
            import rom2asm
            romfile = prog or str(Path(src).resolve().parent.parent.parent / "build" / "kofxi.bin")
            data, names = open(romfile, "rb").read(), rom2asm.names_of(src)
            for row in (asmdir / "rom.tsv").read_text().split("\n"):
                if row.strip():
                    fn, a0, a1 = row.split("\t")
                    ov = Path(tmp) / f"{fn}.s"
                    ov.write_text(rom2asm.make_asm(data, names, fn, int(a0, 16), int(a1, 16)))
                    overrides.append(ov)
        viaasm = bool(overrides) or os.environ.get("CMATCH_VIA_ASM")
        out = Path(src).stem + ".src" if viaasm else obj
        r = subprocess.run(([wibo] if wibo else []) + [os.path.join(os.environ["SHC_DIR"], "shc.exe"),
                           Path(src).name, f"-object={out}"] + (["-code=asmcode"] if viaasm else []) + opts + incopt,
                           env=env, cwd=tmp, capture_output=True, text=True)
        msgs = "\n".join(l for l in (r.stdout + r.stderr).splitlines() if "(E)" in l or "(F)" in l or "(W)" in l)
        if overrides and os.path.exists(os.path.join(tmp, out)):
            text = open(os.path.join(tmp, out), encoding="latin-1").read().split("\n")
            for ov in overrides:
                fn = "_" + ov.stem
                st = next((n for n, l in enumerate(text) if l.split(":")[0] == fn and l.startswith(fn + ":")), None)
                if st is None:
                    sys.exit(f"{ov.name}: {fn} no esta en la salida de SHC")
                en = st + 1
                while en < len(text) and not re.match(r"_\w+:", text[en]) and not text[en].lstrip().startswith((".SECTION", ".END")):
                    en += 1
                new = open(ov, encoding="latin-1").read().rstrip("\n").split("\n")
                # labels in the replaced code that other code uses (SHC shares a literal pool with
                # the function before or after) go back in at the same byte offset
                old = text[st:en]
                rest = "\n".join(text[:st] + text[en:])
                start = int(ov.stem[2:], 16) if re.fullmatch(r"f_[0-9A-Fa-f]{8}", ov.stem) else 0
                for lab, off in _label_offsets(old, start).items():
                    if re.search(r"\b%s\b" % re.escape(lab), rest):
                        pos, k = 0, 1
                        while k < len(new) and pos < off:
                            pos += _line_size(new[k], start + pos); k += 1
                        if pos != off:
                            sys.exit(f"{ov.name}: la etiqueta {lab} cae a mitad de un dato")
                        new.insert(k, lab + ":")
                text[st:en] = new
            open(os.path.join(tmp, out), "w", encoding="latin-1").write("\n".join(text))
        if viaasm and os.environ.get("CMATCH_KEEP_SRC") and os.path.exists(os.path.join(tmp, out)):
            shutil.copy(os.path.join(tmp, out), os.environ["CMATCH_KEEP_SRC"])
        if viaasm and os.path.exists(os.path.join(tmp, out)):
            a = subprocess.run(([wibo] if wibo else []) + [os.path.join(os.environ["SHC_DIR"], "asmsh.exe"),
                               out, "-cpu=sh4", "-endian=little", f"-object={obj}"],
                               env=env, cwd=tmp, capture_output=True, text=True)
            msgs += "\n" + "\n".join(l for l in (a.stdout + a.stderr).splitlines() if re.search(r"\((E|F)\)|\d+ \((E|W)\)", l))
            if not os.path.exists(os.path.join(tmp, obj)):
                msgs += "\n" + a.stdout + a.stderr
        if not os.path.exists(os.path.join(tmp, obj)):
            sys.exit("no compila:\n" + msgs)
        raw = open(os.path.join(tmp, obj), "rb").read()
        if keep:
            Path(keep).write_bytes(raw)
    return sysrof.modules(raw)[0], msgs, raw


def map_symbols(path):
    """mapa de lnk -> {nombre sin '_' inicial: direccion}"""
    out = {}
    if path and os.path.exists(path):
        for l in open(path, encoding="latin-1"):
            mm = re.match(r"\s*(_\S+)\s+H'([0-9A-F]{8})\s", l)
            if mm:
                out[mm.group(1)[1:]] = int(mm.group(2), 16)
    return out


def check_relocs(raw, m, key, base, prog, syms):
    """Cada relocacion del archivo (codigo y datos): que la ROM apunte a donde dice el simbolo o
    la seccion. Las secciones propias que no son el codigo se ubican por las referencias que les
    llegan; despues se comparan sus bytes con la ROM (salvo los campos de relocacion).
    Devuelve (bien, mal, sin_verificar, lineas)."""
    from sdkinv import records, parse_expr
    imps, cur, relocs, pend = [], 0, [], b""
    for t, body in records(raw):
        if t == 0x0C:
            # la lista sigue de un registro al otro, y puede cortar un nombre por la mitad
            body = pend + body; q = 0
            while q + 2 <= len(body) and q + 2 + body[q + 1] <= len(body):
                n = body[q + 1]; imps.append(body[q + 2:q + 2 + n].decode("latin-1")); q += 2 + n
            pend = body[q:]
        elif t == 0x1A and len(body) >= 4:
            cur = struct.unpack(">I", body[:4])[0]
        elif t == 0x20:
            q = 0
            while q + 5 <= len(body):
                off = struct.unpack(">I", body[q + 1:q + 5])[0]
                end = body.find(b"\xff", q + 5)
                if end < 0:
                    break
                relocs.append((cur, off, parse_expr(body[q + 5:end])))
                q = end + 1
    word = lambda a: struct.unpack_from("<I", prog, a - BASE)[0] if BASE <= a <= BASE + len(prog) - 4 else None

    def target(s_, off, pe, at):
        v = word(at[s_] + off)
        if v is None or pe is None:
            return None
        addend = struct.unpack("<I", bytes(m.sections[s_].data[off:off + 4]))[0]
        return (v - addend - pe[2]) & 0xFFFFFFFF

    # donde esta cada seccion propia: el codigo en base; las demas, por quien las referencia
    at, votes = {key: base}, {}
    for _ in range(4):
        votes = {}
        for s_, off, pe in relocs:
            if s_ in at and pe and pe[0] != 2 and pe[1] not in at and pe[1] in m.sections:
                t = target(s_, off, pe, at)
                if t is not None:
                    votes.setdefault(pe[1], set()).add(t)
        new = {i: next(iter(v)) for i, v in votes.items() if len(v) == 1}
        if not new:
            break
        at.update(new)
    good = bad = unk = 0
    lines = []
    for i, v in votes.items():
        if len(v) > 1 and i not in at:
            bad += 1
            lines.append(f"      seccion {m.sections[i].name}: las referencias no coinciden: "
                         + ", ".join(f"{x:08X}" for x in sorted(v)) + "  <--")
    for s_, off, pe in relocs:
        if s_ not in at:
            continue
        where = at[s_] + off
        if pe is None:
            unk += 1; lines.append(f"      {where:08X}  expresion no reconocida"); continue
        kind, idx, k = pe
        tgt = target(s_, off, pe, at)
        if kind == 2:
            name = imps[idx][1:] if idx < len(imps) and imps[idx].startswith("_") else imps[idx] if idx < len(imps) else f"#{idx}"
            mm = re.fullmatch(r"[fg]_([0-9A-Fa-f]{8})", name)
            want = int(mm.group(1), 16) if mm else syms.get(name)
        else:
            name = m.sections[idx].name if idx in m.sections else f"seccion {idx}"
            want = at.get(idx)
        if want is None:
            unk += 1; lines.append(f"      {where:08X}  {name}: ROM {tgt:08X}, sin direccion conocida")
        elif want == tgt:
            good += 1
        else:
            bad += 1; lines.append(f"      {where:08X}  {name}: ROM {tgt:08X}, esperado {want:08X}  <--")
    for i, a0 in sorted(at.items(), key=lambda x: x[1]):
        if i == key:
            continue
        sc = m.sections[i]
        data = bytes(sc.data)
        if not any(sc.known):
            lines.append(f"      seccion {sc.name} ({len(data)} bytes, sin datos) en {a0:08X}")
            continue
        rom = prog[a0 - BASE:a0 - BASE + len(data)]
        diff = [j for j in range(len(data)) if sc.known[j] and not sc.reloc[j] and (j >= len(rom) or rom[j] != data[j])]
        lines.append(f"      seccion {sc.name} ({len(data)} bytes) en {a0:08X}: "
                     + ("calza con la ROM" if not diff else f"{len(diff)} bytes distintos, el primero en {a0 + diff[0]:08X}  <--"))
        if diff:
            bad += 1
    return good, bad, unk, lines


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("source"); ap.add_argument("prog")
    ap.add_argument("--options"); ap.add_argument("--awsdk", default="atomiswave")
    ap.add_argument("--show", type=int, default=6, help="instrucciones a mostrar en la primera diferencia")
    ap.add_argument("--keep", help="guardar el objeto")
    ap.add_argument("--map", default="build/kofxi_sdk.map", help="mapa de lnk con los simbolos del SDK")
    ap.add_argument("--side", action="store_true", help="desensamblado nuestro y de la ROM, lado a lado")
    a = ap.parse_args()
    opts = (open(a.options).read() if a.options else DEFAULT_OPTS).split()
    m, msgs, raw = compile_c(a.source, opts, a.awsdk, a.keep, a.prog)
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    if msgs:
        print(msgs)
    prog = Path(a.prog).read_bytes()
    key = next(k for k, s in m.sections.items() if s.name in ("P", "PSG"))
    code = m.sections[key]
    funcs = sorted((off, name.lstrip("_")) for si, off, name in m.symbols if si == key)
    addr = {}
    for off, name in funcs:
        mm = re.fullmatch(r"f_([0-9A-Fa-f]{8})", name)
        if mm:
            addr[name] = int(mm.group(1), 16)
    # donde va el archivo: una etiqueta "@base XXXXXXXX" en el fuente, o su primera funcion f_XXXXXXXX
    tag = re.search(r"@base\s+(?:0x)?([0-9A-Fa-f]{8})", Path(a.source).read_text(encoding="latin-1"))
    if tag:
        base = int(tag.group(1), 16)
    else:
        anchor = next(((off, addr[n]) for off, n in funcs if n in addr), None)
        if anchor is None:
            sys.exit("sin '@base XXXXXXXX' ni funcion f_XXXXXXXX: no se sabe donde va el archivo")
        base = anchor[1] - anchor[0]
    # las funciones static no se exportan: se cortan donde empieza cada f_XXXXXXXX de la ROM
    known = {o for o, _ in funcs}
    if not funcs or funcs[0][0] != 0:
        funcs.insert(0, (0, "(inicio)"))
    total = same = 0
    ends = [o for o, _ in funcs[1:]] + [len(code.data)]
    for (off, name), end in zip(funcs, ends):
        n = end - off
        rom = prog[base + off - BASE:base + end - BASE]
        diff = [i for i in range(0, n, 2) if not (code.reloc[off + i] or code.reloc[off + i + 1]) and
                code.data[off + i:off + i + 2] != rom[i:i + 2]]
        total += n // 2; same += n // 2 - len(diff)
        mark = "OK " if not diff else "   "
        print(f"{mark}{base + off:08X} {name:28s} {n // 2 - len(diff):4d}/{n // 2:4d}")
        if diff and a.show:
            i = diff[0]
            for j in range(max(0, i - 4), min(n, i + 2 * a.show), 2):
                ours = struct.unpack_from("<H", code.data, off + j)[0]
                theirs = struct.unpack_from("<H", rom, j)[0]
                print(f"      {base + off + j:08X}  nuestro {ours:04X}  ROM {theirs:04X}{'  <--' if ours != theirs else ''}")
    if a.side:
        import capstone
        md = capstone.Cs(capstone.CS_ARCH_SH, capstone.CS_MODE_SH4 | capstone.CS_MODE_LITTLE_ENDIAN)
        def lines(buf, at):
            out = []
            for k in range(0, len(buf) - 1, 2):
                ins = list(md.disasm(buf[k:k + 2], at + k))
                from sh4fpu import fpu
                w = buf[k] | buf[k + 1] << 8
                out.append(f"{ins[0].mnemonic} {ins[0].op_str}" if ins else (fpu(w) or f".word {w:04X}"))
            return out
        ours = lines(bytes(code.data), base)
        theirs = lines(prog[base - BASE:base - BASE + len(code.data) + 64], base)
        for k in range(max(len(ours), len(theirs))):
            o = ours[k] if k < len(ours) else ""
            t = theirs[k] if k < len(theirs) else ""
            print(f"  {base + 2 * k:08X}  {o:32s} {'  ' if o == t else '!='} {t}")
    rom_end = base + len(code.data)
    print(f"total: {same}/{total} instrucciones ({100 * same / max(total, 1):.1f} %), archivo {base:08X}-{rom_end:08X}")
    good, bad, unk, lines = check_relocs(raw, m, key, base, prog, map_symbols(a.map))
    # las relocaciones con la seccion propia de otra parte se cuentan aparte en las lineas
    print(f"relocaciones: {good} apuntan bien, {bad} mal, {unk} sin verificar")
    for l in lines:
        print(l)
    return 0 if same == total and bad == 0 else 1


if __name__ == "__main__":
    sys.exit(main())
