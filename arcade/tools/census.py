#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Censo de funciones de KOF XI sacado de la ROM, sin Ghidra ni tablas externas del juego.

Descenso recursivo por el SH-4 desde:
  - la entrada del programa (gamePC, 0x8C010000);
  - las rutinas del SDK y de las librerias de Atomiswave que atomiswave ya ubico;
  - las llamadas que encuentra: bsr, jsr/jmp @Rn con el destino cargado del pool;
  - punteros a codigo guardados en datos y pools que caen en un prologo de SHC.
Sigue los saltos dentro de cada funcion (incluidas las tablas de switch de braf) y registra
el pool de literales que cada una lee.

Salida (TSV): address, size (hasta la siguiente funcion), code (bytes de instrucciones),
found (como se hallo), calls (bsr|jsr|tail a otras funciones), flags.

Uso: census.py PROG AWSDK --out census.tsv [--compare functions.tsv]
"""
import argparse, csv, struct, sys
from collections import defaultdict, deque
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import sh4

BASE = 0x8C010000


class Prog:
    def __init__(self, data):
        self.d = data
        self.end = BASE + len(data)

    def inside(self, a):
        return BASE <= a < self.end

    def w(self, a):
        return struct.unpack_from("<H", self.d, a - BASE)[0]

    def l(self, a):
        return struct.unpack_from("<I", self.d, a - BASE)[0]


def resolve_reg(p, pc, n, lo):
    """valor constante de Rn justo antes de pc (busca hacia atras en linea recta)"""
    a, steps = pc - 2, 0
    while a >= lo and steps < 12:
        x = p.w(a)
        if (x >> 8) & 0xF == n:
            if x >> 12 == 0xD:
                t = (a & ~3) + 4 + (x & 0xFF) * 4
                return p.l(t) if p.inside(t) else None
            if x & 0xF00F == 0x6003:          # mov Rm,Rn
                n = (x >> 4) & 0xF
            elif x >> 12 in (0x3, 0x5, 0x6, 0x7, 0x9, 0xE) or (x >> 12 == 0 and x & 0xF in (0xC, 0xD, 0xE)):
                return None
        if sh4.is_branch(x):
            return None
        a -= 2; steps += 1
    return None


def norm(v):
    """direccion de codigo P1 (0x8C...) desde un espejo (0x0C..., 0xAC...)"""
    if v is None:
        return None
    return (v & 0x1FFFFFFF) | 0x80000000 if (v & 0x1F000000) == 0x0C000000 else v


def switch_table(p, pc, lo):
    """tabla de un braf: (inicio, fin, destinos) o None"""
    mova = None; bound = None
    a = pc - 2
    while a >= max(lo, pc - 40):
        x = p.w(a)
        if x >> 8 == 0xC7 and mova is None:
            mova = (a & ~3) + 4 + (x & 0xFF) * 4
        if x >> 12 == 0xE and bound is None:
            bound = (x & 0xFF) + 1 if not x & 0x80 else None
        a -= 2
    if mova is None:
        return None
    best = None
    for base in (pc + 4, mova):
        targets, i = [], 0
        lim = bound or 512
        while i < lim:
            e = mova + 2 * i
            if not p.inside(e + 2):
                break
            v = p.w(e); v = v - 0x10000 if v & 0x8000 else v
            t = base + v
            if not p.inside(t) or t & 1 or t < lo or not sh4.valid(p.w(t)):
                break
            if bound is None and targets and t <= e:     # la tabla no cruza sus propios casos
                break
            targets.append(t); i += 1
        if targets and (best is None or len(targets) > len(best[2])):
            best = (mova, mova + 2 * len(targets), targets)
    return best


def analyse(p, s):
    seen, pool, out = set(), set(), {"bsr": set(), "jsr": set(), "tail": set()}
    tables, bad = [], None
    work = deque([s])

    def loads(a, x):
        if x >> 12 == 0xD:
            t = (a & ~3) + 4 + (x & 0xFF) * 4; pool.update((t, t + 2))
        elif x >> 12 == 0x9:
            pool.add(a + 4 + (x & 0xFF) * 2)

    def slot(a):
        nonlocal bad
        if not p.inside(a):
            bad = bad or a; return
        x = p.w(a)
        if not sh4.valid(x) or sh4.is_branch(x):
            bad = bad or a; return
        seen.add(a); loads(a, x)

    while work:
        pc = work.popleft()
        while True:
            if pc in seen or not p.inside(pc) or pc in pool:
                break
            x = p.w(pc)
            if not sh4.valid(x):
                bad = bad or pc; break
            seen.add(pc); loads(pc, x)
            kind, delay = sh4.flow(x)
            if kind is None:
                pc += 2; continue
            if kind == "bcond":
                work.append(pc + 4 + sh4.disp8(x) * 2)
                if delay:
                    slot(pc + 2); pc += 4
                else:
                    pc += 2
                continue
            if kind == "bra":
                slot(pc + 2); work.append(pc + 4 + sh4.disp12(x) * 2); break
            if kind == "bsr":
                slot(pc + 2); out["bsr"].add(pc + 4 + sh4.disp12(x) * 2); pc += 4; continue
            if kind in ("jsr", "jmp"):
                t = norm(resolve_reg(p, pc, (x >> 8) & 0xF, s))
                slot(pc + 2)
                if t is not None and p.inside(t) and not t & 1:
                    out["jsr" if kind == "jsr" else "tail"].add(t)
                if kind == "jsr":
                    pc += 4; continue
                break
            if kind == "braf":
                slot(pc + 2)
                tb = switch_table(p, pc, s)
                if tb:
                    tables.append(tb[:2])
                    for a in range(tb[0], tb[1], 2):
                        pool.add(a)
                    work.extend(tb[2])
                break
            if kind == "bsrf":
                slot(pc + 2); pc += 4; continue
            slot(pc + 2)            # rts / rte
            break
    return seen, pool, out, tables, bad


PROLOGUE = {0x4F22, 0x2FE6}


def prologue(p, a):
    if not p.inside(a + 2) or a & 1:
        return False
    x = p.w(a)
    return x in PROLOGUE or x & 0xFF0F == 0x2F06 or (x & 0xFF00 == 0x7F00 and x & 0x80) or x == 0x6EF3


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("prog"); ap.add_argument("awsdk")
    ap.add_argument("--out", default="census.tsv")
    ap.add_argument("--compare")
    a = ap.parse_args()
    p = Prog(Path(a.prog).read_bytes())
    g = Path(a.awsdk) / "games" / "kofxi"

    # secciones de codigo del SDK ya ubicadas
    code_sect = []
    with open(g / "modules.tsv") as f:
        r = csv.reader(f, delimiter="\t"); next(r)
        for addr, size, verdict, same, lib, mod, sect, sym in r:
            if sect.startswith("P"):
                code_sect.append((int(addr, 16), int(addr, 16) + int(size)))
    in_code_sect = lambda x: any(lo <= x < hi for lo, hi in code_sect)

    def discover(block):
        found = {BASE: "entry"}
        with open(g / "symbols.tsv") as f:
            r = csv.reader(f, delimiter="\t"); next(r)
            for addr, sym, lib, mod in r:
                x = int(addr, 16)
                if in_code_sect(x) and not x & 1 and sh4.valid(p.w(x)):
                    found.setdefault(x, "sdk")
        for t in ("sx_symbols.tsv", "aw_symbols.tsv"):
            with open(g / t) as f:
                for addr, sym, mod in csv.reader(f, delimiter="\t"):
                    found.setdefault(int(addr, 16), "aw")

        info = {}
        covered = set()
        queue = deque(sorted(found))

        def run():
            while queue:
                s = queue.popleft()
                if s in info or not p.inside(s):
                    continue
                seen, pool, out, tables, bad = analyse(p, s)
                info[s] = (seen, pool, out, tables, bad)
                covered.update(seen)
                for kind in ("bsr", "jsr", "tail"):
                    for t in out[kind]:
                        if t not in found:
                            found[t] = kind
                        if t not in info:
                            queue.append(t)

        run()
        # punteros a codigo en datos y pools, hasta que no aparezca nada nuevo
        for rnd in range(4):
            new = 0
            for off in range(0, len(p.d) - 3, 4):
                v = norm(p.l(BASE + off))
                if v in found or not p.inside(v) or v & 1 or v in covered:
                    continue
                if prologue(p, v):
                    found[v] = "pointer"; queue.append(v); new += 1
            run()
            if not new:
                break

        # barrido: codigo que nada llama de forma estatica (funciones sin uso, tablas calculadas):
        # tras un rts y su delay slot, o al terminar un pool, empieza otra funcion si se decodifica
        def straight_ok(x, n=6):
            for k in range(n):
                if not p.inside(x + 2 * k + 2) or not sh4.valid(p.w(x + 2 * k)):
                    return False
            return True
        for rnd in range(20):
            pools = set()
            for v in info.values():
                pools |= v[1]
            new = 0
            for x in range(BASE + 4, p.end - 2, 2):
                if x in covered or x in pools or x in found or x in block:
                    continue
                after_rts = p.w(x - 4) == 0x000B and (x - 2) in covered
                after_pool = ((x - 2) in pools or (x - 4) in pools) and prologue(p, x)
                y = p.w(x)
                epilogue = ((y & 0xFF00 == 0x7F00 and not y & 0x80) or y in (0x4F26, 0x6FE3, 0x000B)
                            or y & 0xF0FF == 0x60F6)
                leaf = after_rts and not epilogue and y not in (0x0009, 0x0000)
                if (after_rts or after_pool) and (prologue(p, x) or leaf) and straight_ok(x):
                    found[x] = "sweep"; queue.append(x); new += 1
            run()
            if not new:
                break


        return found, info, covered

    block = set()
    for it in range(4):
        found, info, covered = discover(block)
        owner = {}
        for s0 in sorted(info):
            if found.get(s0) != "sweep":
                for pc in info[s0][0]:
                    owner.setdefault(pc, s0)
        reject = {s0 for s0, v in info.items() if found.get(s0) == "sweep" and
                  (v[4] is not None or owner.get(s0, s0) != s0)}
        if not reject:
            break
        block |= reject
    print(f"barrido: {sum(1 for v in found.values() if v == 'sweep')} funciones, {len(block)} descartadas como datos o codigo interno")

    starts = sorted(s for s in info if info[s][4] is None or info[s][0])
    startset = set(starts)
    # anomalias: una entrada que cae dentro del codigo de otra funcion
    owner = {}
    for s in starts:
        for pc in info[s][0]:
            owner.setdefault(pc, s)
    rows = []
    for i, s in enumerate(starts):
        seen, pool, out, tables, bad = info[s]
        nxt = starts[i + 1] if i + 1 < len(starts) else p.end
        flags = []
        if bad is not None:
            flags.append(f"bad@{bad:08X}")
        if owner.get(s, s) != s:
            flags.append(f"inside@{owner[s]:08X}")
        if seen and max(seen) + 2 > nxt:
            flags.append("overlaps_next")
        if tables:
            flags.append(f"switch{len(tables)}")
        calls = ",".join(f"{k}:{t:08X}" for k in ("bsr", "jsr", "tail") for t in sorted(out[k]))
        rows.append((s, nxt - s, 2 * len(seen), found.get(s, "?"), calls, " ".join(flags)))

    with open(a.out, "w", newline="") as f:
        w = csv.writer(f, delimiter="\t", lineterminator="\n")
        w.writerow(["address", "size", "code", "found", "calls", "flags"])
        for s, size, code, how, calls, flags in rows:
            w.writerow([f"{s:08X}", size, code, how, calls, flags])

    by = defaultdict(int)
    for r in rows:
        by[r[3]] += 1
    code_bytes = len(covered) * 2
    print(f"funciones: {len(rows)}  ({', '.join(f'{k} {v}' for k, v in sorted(by.items()))})")
    print(f"bytes de instrucciones alcanzados: {code_bytes:,} de {len(p.d):,} ({100*code_bytes/len(p.d):.1f} %)")
    nflag = defaultdict(int)
    for r in rows:
        for fl in r[5].split():
            nflag[fl.split("@")[0]] += 1
    print("marcas:", dict(nflag))

    if a.compare:
        theirs = {}
        with open(a.compare) as f:
            r = csv.reader(f, delimiter="\t"); next(r)
            for row in r:
                theirs[int(row[0], 16)] = int(row[1])
        ours = startset
        both = ours & set(theirs)
        print(f"comparacion con {a.compare}: ellos {len(theirs)}, nosotros {len(ours)}, "
              f"en ambos {len(both)}, solo nuestros {len(ours - set(theirs))}, solo suyos {len(set(theirs) - ours)}")
        only_theirs = sorted(set(theirs) - ours)
        inside_code = sum(1 for x in only_theirs if x in covered)
        print(f"  de los solo suyos, {inside_code} caen dentro de codigo que alcanzamos (entradas internas o cortes distintos)")


if __name__ == "__main__":
    main()
