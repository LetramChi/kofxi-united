#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Inventario de secciones de los modulos de Sega que el plan enlaza desde sus librerias.

Al enlazar `LIB(MODULE)` entra el modulo entero: todas sus secciones, no solo las que el
escaneo encontro (las areas de trabajo BSG/B, las tablas C++ CSG_$VTBL, codigo de mas). Para
cada seccion de cada modulo da su direccion en KOF XI:

  scan    el escaneo de atomiswave la encontro identica en la ROM;
  reloc   la deducen las relocaciones de las secciones ya ubicadas: el valor que la ROM tiene
          en cada campo de relocacion, menos el sumando, es la base de la seccion a la que
          apunta (todas las referencias tienen que dar la misma);
  pointers  es solo punteros a secciones ubicadas, y la region los tiene en un solo lugar;
  -       nada la referencia ni se encontro.

Una seccion con datos ubicada por reloc se comprueba contra la ROM (identica fuera de los
campos de relocacion). Un modulo es enlazable si todas sus secciones con datos quedan
comprobadas y todas las areas de trabajo ubicadas.

Uso: sdkinv.py PROG LINKPLAN_TSV LIBDIR --out sdk_sections.tsv
"""
import argparse, csv, struct, sys
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
AWTOOLS = None
BASE = 0x8C010000


def parse_expr(expr):
    """expresion de relocacion de Hitachi -> (tipo, indice, suma de constantes) o None.
    Cabecera de 7 bytes; luego terminos: 08 LL TIPO IDX(2) (referencia: tipo 2 = importacion,
    si no, seccion), 03 04 VALOR(4) (constante) y 20 (suma)."""
    p, ref, const = 7, None, 0
    while p < len(expr):
        t = expr[p]
        if t == 0x08 and p + 5 <= len(expr):
            if ref is not None:
                return None
            ref = (expr[p + 2], struct.unpack(">H", expr[p + 3:p + 5])[0]); p += 5
        elif t == 0x03 and p + 6 <= len(expr) and expr[p + 1] == 4:
            const += struct.unpack(">I", expr[p + 2:p + 6])[0]; p += 6
        elif t == 0x20:
            p += 1
        else:
            return None
    return (ref[0], ref[1], const & 0xFFFFFFFF) if ref else None


def records(d):
    p = 0
    while p + 1 < len(d) and d[p + 1] >= 2:
        t, ln = d[p] & 0x7F, d[p + 1]
        yield t, d[p + 2:p + ln - 1]
        if t == 0x7F:
            break
        p += ln


def object_names(raw):
    """un objeto: (sus secciones en orden, los nombres que exporta)"""
    secs, names, pend = [], set(), b""
    for t, body in records(raw):
        q = 0
        if t == 0x08:
            while q + 17 <= len(body):
                n = body[q + 16]; secs.append(body[q + 17:q + 17 + n].decode("latin-1")); q += 17 + n
        elif t == 0x14:
            body = pend + body
            while q + 8 <= len(body) and q + 8 + body[q + 7] <= len(body):
                n = body[q + 7]; names.add(body[q + 8:q + 8 + n].decode("latin-1")); q += 8 + n
            pend = body[q:]
    return secs, names


def inventory(prog, placed, libdir, awsdk, regions=None, known_imports=None):
    """placed: {(lib, mod): {section: addr}} -> (secciones, ok, importaciones, exportaciones)
    secciones: {(lib, mod): [(nombre, tamano, bss, addr|None, how, check)]}
    importaciones: {nombre: {direcciones}} deducidas de la ROM; exportaciones: {nombre}"""
    sys.path.insert(0, str(Path(awsdk) / "tools"))
    import sysrof
    word = lambda x: struct.unpack_from("<I", prog, x - BASE)[0] if BASE <= x <= BASE + len(prog) - 4 else None
    dirs = libdir if isinstance(libdir, (list, tuple)) else [libdir]
    libs = {p.name.lower(): p for d in dirs for p in Path(d).iterdir()}
    cache, out, ok, imports, exports = {}, {}, {}, defaultdict(set), {}
    export_addr = {}
    for (lib, mod), have in sorted(placed.items()):
        path = libs[lib.lower()]
        if path not in cache:
            raw = path.read_bytes()
            ms = sysrof.modules(raw)
            offs = [m.offset for m in ms] + [len(raw)]
            cache[path] = {m.name: (m, raw[offs[i]:offs[i + 1]]) for i, m in enumerate(ms)}
        m, raw = cache[path][mod]
        names, imps, cur, relocs, pend = [], [], 0, [], b""
        xpend, symbols = b"", []
        for t, body in records(raw):
            if t == 0x08:
                q = 0
                while q + 17 <= len(body):
                    n = body[q + 16]; names.append(body[q + 17:q + 17 + n].decode("latin-1")); q += 17 + n
            elif t == 0x0C:
                # la lista sigue de un registro al otro, y puede cortar un nombre por la mitad
                body = pend + body; q = 0
                while q + 2 <= len(body) and q + 2 + body[q + 1] <= len(body):
                    n = body[q + 1]; imps.append(body[q + 2:q + 2 + n].decode("latin-1")); q += 2 + n
                pend = body[q:]
            elif t == 0x14:
                # exportaciones: seccion(2) 20 direccion(4) nombre; tambien siguen de un registro a otro
                body = xpend + body; q = 0
                while q + 8 <= len(body) and q + 8 + body[q + 7] <= len(body):
                    n = body[q + 7]
                    symbols.append((struct.unpack(">H", body[q:q + 2])[0], struct.unpack(">I", body[q + 3:q + 7])[0],
                                    body[q + 8:q + 8 + n].decode("latin-1"))); q += 8 + n
                xpend = body[q:]
            elif t == 0x1A and len(body) >= 4:
                cur = struct.unpack(">I", body[:4])[0]
            elif t == 0x20:
                q = 0
                while q + 5 <= len(body):
                    off = struct.unpack(">I", body[q + 1:q + 5])[0]
                    end = body.find(b"\xff", q + 5)
                    if end < 0:
                        break
                    pe = parse_expr(body[q + 5:end])
                    if pe:
                        relocs.append((cur, off, pe[0], pe[1], pe[2]))
                    q = end + 1
        exports[(lib, mod)] = {n for _, _, n in symbols}
        exp_at = [(sec_i, off, name) for sec_i, off, name in symbols]
        base = {i: (have[sec.name], "scan") for i, sec in m.sections.items() if sec.name in have}
        for _ in range(4):
            votes = defaultdict(set)
            for s_, off, kind, idx, k in relocs:
                if kind == 2 or s_ not in base or base[s_][0] is None or s_ not in m.sections:
                    continue
                v = word(base[s_][0] + off)
                if v is None:
                    continue
                addend = struct.unpack("<I", bytes(m.sections[s_].data[off:off + 4]))[0]
                votes[idx].add((v - addend - k) & 0xFFFFFFFF)
            new = False
            for idx, vs in votes.items():
                if idx in base or idx not in m.sections:
                    continue
                base[idx] = (vs.pop(), "reloc") if len(vs) == 1 else (None, "reloc-disagree"); new = True
            if not new:
                break
        import re as _re
        imports_clean = all(_re.fullmatch(r"[A-Za-z_$][\w$@?]*", n) for n in imps) and \
            all(idx < len(imps) for s_, off, kind, idx, k in relocs if kind == 2)
        # secciones que ningun codigo referencia: por sus bytes (unicos en la region de su
        # seccion) o por sus simbolos (lo que otro modulo importa de ellas)
        for i, sec in m.sections.items():
            if i in base and base[i][0] is not None:
                continue
            size = len(sec.data)
            if not size:
                continue
            if any(sec.known) and regions and sec.name in regions:
                lo, hi = regions[sec.name]
                runs, st = [], None
                for j in range(size + 1):
                    good_b = j < size and sec.known[j] and not sec.reloc[j]
                    if good_b and st is None:
                        st = j
                    elif not good_b and st is not None:
                        runs.append((st, j)); st = None
                if runs:
                    r0, r1 = max(runs, key=lambda r: r[1] - r[0])
                    if r1 - r0 >= 8:
                        piece, hits = bytes(sec.data[r0:r1]), []
                        p0 = prog.find(piece, max(0, lo - BASE))
                        while 0 <= p0 < hi - BASE and len(hits) < 2:
                            h = BASE + p0 - r0
                            img = prog[h - BASE:h - BASE + size]
                            if len(img) == size and all(img[j] == sec.data[j] or sec.reloc[j] or not sec.known[j]
                                                        for j in range(size)):
                                hits.append(h)
                            p0 = prog.find(piece, p0 + 1)
                        if len(hits) == 1:
                            base[i] = (hits[0], "search"); continue
            # una seccion que es solo punteros a lo ya ubicado (la D_INIT_ de C++): donde la region
            # tiene esos mismos valores, si es un solo lugar
            ptrs = {off: (base[idx][0] + k + struct.unpack("<I", bytes(sec.data[off:off + 4]))[0]) & 0xFFFFFFFF
                    for s_, off, kind, idx, k in relocs
                    if s_ == i and kind != 2 and base.get(idx, (None,))[0] is not None}
            if regions and sec.name in regions and size % 4 == 0 and set(ptrs) == set(range(0, size, 4)):
                lo, hi = regions[sec.name]
                want = b"".join(struct.pack("<I", ptrs[o]) for o in range(0, size, 4))
                hits = [h for h in range(lo, hi - size + 1, 4) if prog[h - BASE:h - BASE + size] == want]
                if len(hits) == 1:
                    base[i] = (hits[0], "pointers"); continue
            if known_imports:
                cand = {v - off for si, off, name in symbols if si == i
                        for v, *_ in known_imports.get(name, ())}
                if len(cand) == 1:
                    base[i] = (cand.pop(), "export")
        rows, good = [], imports_clean
        for i, sec in sorted(m.sections.items()):
            size, bss = len(sec.data), not any(sec.known)
            ad, how = base.get(i, (None, "-"))
            check = ""
            if ad is not None and not bss:
                img = prog[ad - BASE:ad - BASE + size] if BASE <= ad and ad + size <= BASE + len(prog) else b""
                check = "same" if len(img) == size and all(img[j] == sec.data[j] or sec.reloc[j] for j in range(size)) else "differs"
            if size and (ad is None or check == "differs"):
                good = False
            rows.append((sec.name, size, bss, ad, how, check))
        if not imports_clean:
            rows.append(("(imports)", 0, False, None, "unreadable", ""))
        export_addr[(lib, mod)] = {name: base[i][0] + off for i, off, name in exp_at
                                   if i in base and base[i][0] is not None}
        out[(lib, mod)] = rows; ok[(lib, mod)] = good
        if good:
            for s_, off, kind, idx, k in relocs:
                if kind != 2 or s_ not in base or base[s_][0] is None:
                    continue
                v = word(base[s_][0] + off)
                if v is not None:
                    addend = struct.unpack("<I", bytes(m.sections[s_].data[off:off + 4]))[0]
                    if idx < len(imps):
                        imports[imps[idx]].add(((v - addend - k) & 0xFFFFFFFF, lib, mod))
                    else:
                        print(f"aviso: {lib}({mod}) importacion {idx} de {len(imps)}", file=sys.stderr)
    inventory.export_addr = export_addr
    return out, ok, imports, exports


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("prog"); ap.add_argument("plan"); ap.add_argument("libdir")
    ap.add_argument("--awsdk", default=str(Path(__file__).resolve().parents[1] / "atomiswave"))
    ap.add_argument("--out", default="sdk_sections.tsv")
    a = ap.parse_args()
    sys.path.insert(0, str(Path(a.awsdk) / "tools"))
    import sysrof

    prog = Path(a.prog).read_bytes()
    word = lambda x: struct.unpack_from("<I", prog, x - BASE)[0] if BASE <= x <= BASE + len(prog) - 4 else None

    placed = defaultdict(dict)       # (lib, mod) -> {section: addr}
    for addr, size, sec, kind, inp in list(csv.reader(open(a.plan), delimiter="\t"))[1:]:
        if kind == "sdk":
            lib, mod = inp[:-1].split("(", 1)
            placed[(lib, mod)][sec] = int(addr, 16)

    libs = {}
    for p in Path(a.libdir).iterdir():
        libs[p.name.lower()] = p
    rows, verdict = [], {}
    cache = {}
    for (lib, mod), have in sorted(placed.items()):
        path = libs[lib.lower()]
        if path not in cache:
            raw = path.read_bytes()
            ms = sysrof.modules(raw)
            offs = [m.offset for m in ms] + [len(raw)]
            cache[path] = {m.name: (m, raw[offs[i]:offs[i + 1]]) for i, m in enumerate(ms)}
        m, raw = cache[path][mod]
        names, cur, relocs = [], 0, []
        for t, body in records(raw):
            if t == 0x08:
                q = 0
                while q + 17 <= len(body):
                    n = body[q + 16]; names.append(body[q + 17:q + 17 + n].decode("latin-1")); q += 17 + n
            elif t == 0x1A and len(body) >= 4:
                cur = struct.unpack(">I", body[:4])[0]
            elif t == 0x20:
                q = 0
                while q + 5 <= len(body):
                    off = struct.unpack(">I", body[q + 1:q + 5])[0]
                    end = body.find(b"\xff", q + 5)
                    if end < 0:
                        break
                    expr = body[q + 5:end]
                    k = expr.rfind(b"\x08\x04")
                    if k >= 0 and len(expr) >= k + 5:
                        relocs.append((cur, off, expr[k + 2], struct.unpack(">H", expr[k + 3:k + 5])[0]))
                    q = end + 1
        base = {}
        for i, sec in m.sections.items():
            if sec.name in have:
                base[i] = (have[sec.name], "scan")
        # propagar: de secciones ubicadas a las que referencian, hasta que no cambie nada
        for _ in range(4):
            votes = defaultdict(set)
            for s, off, kind, idx in relocs:
                if kind == 2 or s not in base or s not in m.sections:
                    continue
                v = word(base[s][0] + off)
                if v is None:
                    continue
                addend = struct.unpack("<I", bytes(m.sections[s].data[off:off + 4]))[0]
                votes[idx].add((v - addend) & 0xFFFFFFFF)
            new = False
            for idx, vs in votes.items():
                if idx in base or idx not in m.sections:
                    continue
                if len(vs) == 1:
                    base[idx] = (vs.pop(), "reloc"); new = True
                else:
                    base[idx] = (None, "reloc-disagree")
            if not new:
                break
        ok_mod = True
        for i, sec in sorted(m.sections.items()):
            size = len(sec.data)
            bss = not any(sec.known)
            ad, how = base.get(i, (None, "-"))
            check = ""
            if ad is not None and not bss:
                img = prog[ad - BASE:ad - BASE + size] if BASE <= ad and ad + size <= BASE + len(prog) else b""
                good = len(img) == size and all(img[j] == sec.data[j] or sec.reloc[j] for j in range(size))
                check = "same" if good else "differs"
            if size and (ad is None or check == "differs"):
                ok_mod = False
            rows.append((lib, mod, sec.name, size, "bss" if bss else "data",
                         f"{ad:08X}" if ad is not None else "-", how, check))
        verdict[(lib, mod)] = ok_mod

    with open(a.out, "w", newline="") as f:
        w = csv.writer(f, delimiter="\t", lineterminator="\n")
        w.writerow(["library", "module", "section", "size", "kind", "address", "how", "check"])
        for r in rows:
            w.writerow(r)
    good = sum(verdict.values())
    by = defaultdict(lambda: [0, 0])
    for r in rows:
        by[(r[2], r[6], r[7])][0] += 1; by[(r[2], r[6], r[7])][1] += r[3]
    print(f"modulos: {len(verdict)}; enlazables completos: {good}; con alguna seccion sin ubicar o distinta: {len(verdict)-good}")
    for k, (n, b) in sorted(by.items()):
        print(f"   {k[0]:10s} {k[1]:15s} {k[2]:8s} {n:4d} secciones {b:8,d} bytes")


if __name__ == "__main__":
    main()
