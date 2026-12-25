#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Plan de enlace con los modulos de Sega (etapa 4).

Cada modulo exacto de Katana R2.00J que atomiswave ubico en KOF XI se enlaza desde su libreria
(`input LIB(MODULE)`); lo demas sigue como bloques de bytes. Un
modulo aporta a varias secciones (codigo PSG/P, constantes CSG/C, datos DSG/D) desde una sola
linea `input`, asi que el orden de entrada tiene que respetar a la vez el orden de direcciones de
todas las secciones: se arma con un orden topologico de esas cadenas.

Despues simula lnk: cada seccion en el orden de `start`, cada aporte en el orden de entrada,
alineado; el relleno que pone lnk (ceros) tiene que ser lo que hay en la ROM. Los bytes de cada
modulo se toman de la ROM en su direccion (lo que lnk producira si las relocaciones resuelven a
las mismas direcciones, que es lo que atomiswave ya comprobo modulo a modulo).

Uso: linkplan.py PROG AWSDK OUTDIR [--layout config/layout.tsv] [--sha1 SHA1]
Escribe OUTDIR/kofxi_sdk.sub, OUTDIR/asm_sdk/*.src y OUTDIR/linkplan.tsv.
"""
import argparse, os, csv, hashlib, heapq, sys
from collections import defaultdict
from pathlib import Path

BASE = 0x8C010000
CODE = {"STRT1", "PSG", "P"}
STRT = "strt1.obj"          # src/boot/strt1.src (tools/bootobjs.py)
al4 = lambda x: (x + 3) & ~3


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("prog"); ap.add_argument("awsdk"); ap.add_argument("outdir")
    ap.add_argument("--layout", default=str(Path(__file__).resolve().parent.parent / "config" / "layout.tsv"))
    ap.add_argument("--modules", default=str(Path(__file__).resolve().parent.parent / "config" / "modules.tsv"))
    ap.add_argument("--sha1")
    ap.add_argument("--libs", help="carpeta con las librerias de R2.00J: enlaza los modulos completos con todas sus secciones")
    ap.add_argument("--awsdk", default=None)
    ap.add_argument("--libs-r10", help="carpeta con las librerias de Katana R10.1, renombradas r10_NOMBRE "
                    "(make sdk-r10): enlaza tambien los modulos que el escaneo encontro solo en R10")
    ap.add_argument("--modules-r10", help="modscan.py de las librerias de R10.1 sobre el programa")
    ap.add_argument("--aw", action="append", help="aw_placed.tsv de awobjs.py (o game_placed.tsv de gameobjs.py): "
                    "objetos compilados, en OUTDIR/aw; se puede repetir")
    a = ap.parse_args()
    data = Path(a.prog).read_bytes()
    out = Path(a.outdir)
    lay = [r for r in csv.reader(open(a.layout), delimiter="\t") if r and not r[0].startswith("#")]
    sections = [(r[0], int(r[1], 16), int(r[2], 16)) for r in lay if r[3] == "yes"]
    ram = [(r[0], int(r[1], 16), int(r[2], 16)) for r in lay if r[3] == "no" and r[0] != "BGAP"] if a.libs else []
    image_end = sections[-1][2]
    sidx = {n: i for i, (n, s, e) in enumerate(sections + ram)}
    region = lambda x: next((n for n, s, e in sections if s <= x < e), None)

    # 1. piezas de modulos exactos, en la region de su seccion (fuera quedan las coincidencias al azar)
    pieces = defaultdict(list)          # (lib, module) -> [(section, addr, size)]
    dropped = []
    with open(Path(a.awsdk) / "games" / "kofxi" / "modules.tsv") as f:
        r = csv.reader(f, delimiter="\t"); next(r)
        for addr, size, verdict, same, lib, mod, sect, sym in r:
            if verdict != "exact" or lib.startswith("R1"):
                continue
            ad, sz = int(addr, 16), int(size)
            # strt1.OBJ: el de la placa tiene mas (src/boot/strt1.src)
            if region(ad) != sect or "|" in mod or lib.lower().endswith(".obj"):
                dropped.append((addr, lib, mod, sect)); continue
            pieces[(lib, mod)].append((sect, ad, sz))
    # R10.1: el escaneo propio de sus librerias (make modules-r10). Sus modulos entran donde ningun
    # modulo de R2.00J esta; donde los dos calzan, R10 queda de reserva por si el de R2.00J no se
    # puede ubicar entero (otra version de sus constantes o datos)
    alt = defaultdict(list)
    if a.libs_r10 and a.modules_r10:
        with open(a.modules_r10) as f:
            r = csv.reader(f, delimiter="\t"); next(r)
            for addr, size, verdict, same, file_, mod, sect, sym in r:
                lib = Path(file_.replace("\\", "/")).name
                ad, sz = int(addr, 16), int(size)
                if verdict != "exact" or region(ad) != sect or "|" in mod or lib.endswith(".obj"):
                    continue
                alt[(lib, mod)].append((sect, ad, sz))
        r2_spans = [(ad, ad + sz) for v in pieces.values() for s_, ad, sz in v]
        for k, v in alt.items():
            if not any(lo < e and s_ < lo + sz for _, lo, sz in v for s_, e in r2_spans):
                pieces[k] = list(v)

    # modulos ubicados por los nombres que exportan (config/modules.tsv): mandan sobre el escaneo,
    # que en las gemelas elige un nombre al azar
    known_mods = defaultdict(list)
    for r in csv.reader(open(a.modules), delimiter="\t"):
        if r and not r[0].startswith("#"):
            known_mods[(r[2], r[3])].append((r[1], int(r[0], 16)))
    if a.libs:
        sys.path.insert(0, str(Path(a.awsdk) / "tools"))
        import sysrof
        size = {}
        for lib in {k[0] for k in known_mods}:
            for m in sysrof.modules((Path(a.libs) / lib).read_bytes()):
                for x in m.sections.values():
                    size[(lib, m.name, x.name)] = len(x.data)
        for k, v in known_mods.items():
            pieces.pop(k, None)
            here = [(s_, ad, size[(*k, s_)]) for s_, ad in v]
            for kk in [kk for kk, vv in pieces.items() if kk not in known_mods and any(
                    lo < a_ + z_ and a_ < lo + n_ for _, a_, z_ in vv for _, lo, n_ in here)]:
                dropped.append(("config/modules.tsv", *kk, "")); del pieces[kk]
            pieces[k] = here

    # solapes entre piezas: se descarta el modulo menor
    allp = sorted((ad, ad + sz, k) for k, v in pieces.items() for s, ad, sz in v)
    bad = set()
    for (a0, a1, k0), (b0, b1, k1) in zip(allp, allp[1:]):
        if b0 < a1 and k0 != k1:
            # el mismo modulo en R2.00J y en R10: gana R2.00J, la version con que se armo el resto
            r10 = [k for k in (k0, k1) if k[0].startswith("r10_")]
            small = r10[0] if len(r10) == 1 else k0 if a1 - a0 < b1 - b0 else k1
            bad.add(small)
    for k in bad:
        dropped.append(("overlap", *k, "")); del pieces[k]

    aw_objs, strt = set(), {}
    if a.aw:
        sys.path.insert(0, str(Path(a.awsdk) / "tools"))
        import sysrof
        for obj, modname, sect, addr in [r for f in a.aw for r in list(csv.reader(open(f), delimiter="\t"))[1:]]:
            m = sysrof.modules((out / "aw" / obj).read_bytes())[0]
            sz = next(len(x.data) for x in m.sections.values() if x.name == sect)
            k = (obj, modname)
            if obj == STRT:
                # va aparte: sus relocaciones son las etiquetas de cada seccion, que calcula lnk
                start_of = {n: s0 for n, s0, e0 in sections}
                strt[k] = [(x.name, start_of[x.name], len(x.data)) for x in m.sections.values() if x.name in start_of]
                continue
            # los bloques y modulos de Sega que pisan este objeto salen del plan
            lo, hi = int(addr, 16), int(addr, 16) + sz
            for kk in [kk for kk, v in pieces.items() if kk != k
                       and any(lo < a_ + s_ and a_ < hi for _, a_, s_ in v)]:
                dropped.append(("aw-overlap", *kk, "")); del pieces[kk]
            pieces[k].append((sect, lo, sz))
            aw_objs.add(k)
    defines, conflicts, not_linkable = {}, {}, []
    why = {}
    if a.libs:
        sys.path.insert(0, str(Path(__file__).resolve().parent))
        from sdkinv import inventory
        placed = {k: {sec: ad for sec, ad, sz in v} for k, v in pieces.items()}
        libdirs = [a.libs] + ([a.libs_r10] if a.libs_r10 else []) + ([str(out / "aw")] if a.aw else [])
        regions = {n: (s0, e0) for n, s0, e0 in sections + ram}
        inv, ok, imports, exports = inventory(data, placed, libdirs, a.awsdk, regions)
        inv, ok, imports, exports = inventory(data, placed, libdirs, a.awsdk, regions, imports)
        known = set(sidx)
        eaddr_all = dict(inventory.export_addr)
        def placeable(k, secs, good):
            return good and not any(sz and name not in known for name, sz, bss, ad, how, chk in secs)
        for k in list(pieces):
            secs = inv[k]
            if not placeable(k, secs, ok[k]):
                why[k] = "seccion sin ubicar"
                not_linkable.append(k); del pieces[k]
                # la misma rutina en R10.1, en la misma direccion: otra version del modulo
                code = set(placed[k].values())
                for ka in [ka for ka, v in alt.items() if ka[1] == k[1] and ka not in pieces
                           and code & {ad for _, ad, _ in v}]:
                    i2, o2, im2, ex2 = inventory(data, {ka: {sec: ad for sec, ad, sz in alt[ka]}}, libdirs,
                                                 a.awsdk, regions, imports)
                    if placeable(ka, i2[ka], o2[ka]):
                        inv[ka], ok[ka] = i2[ka], True
                        exports.update(ex2); eaddr_all.update(inventory.export_addr)
                        for nm, uses in im2.items():
                            imports[nm] |= uses
                        pieces[ka] = [(name, ad, sz) for name, sz, bss, ad, how, chk in i2[ka] if sz]
                        why[k] = f"seccion sin ubicar; enlazado de R10.1 ({ka[0]})"
                        break
                continue
            pieces[k] = [(name, ad, sz) for name, sz, bss, ad, how, chk in secs if sz]
        inventory.export_addr = eaddr_all
        # solapes tras ubicar todas las secciones: sale el modulo de evidencia mas debil (un objeto
        # compilado de atomiswave gana a una coincidencia del escaneo; entre modulos de Sega, el menor)
        def weight(k):
            return (1 if k in aw_objs else 0, 0 if k[0].startswith("r10_") else 1, sum(sz for _, _, sz in pieces[k]))
        while True:
            spans = sorted((ad, ad + sz, k) for k, v in pieces.items() for n_, ad, sz in v
                           if ad is not None and ad < image_end)
            clash = next(((k0, k1) for (a0, e0, k0), (a1, e1, k1) in zip(spans, spans[1:])
                          if a1 < e0 and k0 != k1), None)
            if not clash:
                break
            loser = min(clash, key=weight)
            why[loser] = f"solapa con {max(clash, key=weight)}"
            not_linkable.append(loser); del pieces[loser]
        # conflictos: gana la direccion con mas referencias; el modulo que discrepa queda en bloques
        from collections import Counter
        for name, uses in imports.items():
            votes = Counter(v for v, lib, mod in uses if (lib, mod) in pieces)
            if len(votes) > 1:
                best, n = votes.most_common(1)[0]
                if n >= 3 * (sum(votes.values()) - n):
                    for v, lib, mod in uses:
                        if v != best and (lib, mod) in pieces:
                            why[(lib, mod)] = f"minoria en {name}"
                            not_linkable.append((lib, mod)); del pieces[(lib, mod)]
        # un modulo que exporta un simbolo que el juego usa en otra direccion (SNK enlazo otra
        # version de esa funcion) queda en bloques: el simbolo se define donde lo usa la ROM
        eaddr = inventory.export_addr
        changed = True
        while changed:
            changed = False
            for k in list(pieces):
                for name, ad in eaddr.get(k, {}).items():
                    used = {v for v, lib, mod in imports.get(name, ()) if (lib, mod) in pieces}
                    if used and used != {ad}:
                        why[k] = f"exporta {name} en {ad:08X}, usado en {[hex(u) for u in used]}"
                        not_linkable.append(k); del pieces[k]; changed = True
                        break
        # conflictos sin mayoria clara: todos los modulos que usan ese nombre quedan en bloques
        changed = True
        while changed:
            changed = False
            for name, uses in imports.items():
                vals = {v for v, lib, mod in uses if (lib, mod) in pieces}
                if len(vals) > 1:
                    for v, lib, mod in uses:
                        if (lib, mod) in pieces:
                            why[(lib, mod)] = f"conflicto en {name}"
                            not_linkable.append((lib, mod)); del pieces[(lib, mod)]; changed = True
            for k in list(pieces):
                for name, ad in eaddr.get(k, {}).items():
                    used = {v for v, lib, mod in imports.get(name, ()) if (lib, mod) in pieces}
                    if used and used != {ad}:
                        why[k] = f"exporta {name} en {ad:08X}, usado en {[hex(u) for u in used]}"
                        not_linkable.append(k); del pieces[k]; changed = True
                        break
        linked = set(pieces)
        exported = set().union(*(exports[k] for k in linked))
        if strt:
            from sdkinv import object_names
            strt_sections, names = object_names((out / "aw" / STRT).read_bytes())
            exported |= names
            pieces.update(strt); aw_objs.update(strt)
        for name, uses in imports.items():
            vals = {v for v, lib, mod in uses if (lib, mod) in linked}
            if not vals or name in exported:
                continue
            if len(vals) == 1:
                defines[name] = next(iter(vals))
            else:
                conflicts[name] = vals
    allsect = sections + ram
    # 2. por seccion: modulos y huecos; un hueco de mas de un relleno es un bloque de bytes
    chains = defaultdict(list)          # section -> [(addr, node)]
    blobs = {}                          # node -> (section, lo, hi)
    for k, v in pieces.items():
        for s, ad, sz in v:
            chains[s].append((ad, ("m", k), ad + sz))
    nb = 0
    for n, s0, e0 in allsect:
        items = sorted(chains[n])
        pos, new = s0, []
        for ad, node, end in items + [(e0, None, e0)]:
            if ad > pos:
                lo = al4(pos)
                # ceros hasta un multiplo de 32: el relleno de lnk antes de una seccion ALIGN=32, o
                # al final de la region si la sigue una de esas (vacias las mas: CSG32, C32, D32, RSG32)
                pad = (strt or node is not None and pos > s0) and lo < image_end and ad <= image_end and ad % 32 == 0 and ad - lo < 32 and \
                    not any(data[lo - BASE:ad - BASE])
                if not pad and (ad - lo >= 4 or (node is None and ad > lo)):
                    key = ("b", nb); nb += 1
                    blobs[key] = (n, lo, ad); new.append((lo, key, ad))
            if node is not None:
                new.append((ad, node, end))
                pos = max(pos, end)
            else:
                pos = max(pos, ad)
        chains[n] = sorted(new)

    # 3. orden unico de entrada: topologico sobre las cadenas de todas las secciones
    succ, indeg, first = defaultdict(set), defaultdict(int), {}
    nodes = set()
    for n, *_ in allsect:
        ch = [node for ad, node, end in chains[n]]
        for i, node in enumerate(ch):
            nodes.add(node)
            first[node] = min(first.get(node, (99, 0)), (sidx[n], chains[n][i][0]))
            if i and node not in succ[ch[i - 1]] and ch[i - 1] != node:
                succ[ch[i - 1]].add(node); indeg[node] += 1
    heap = [(first[x], str(x), x) for x in nodes if indeg[x] == 0]
    heapq.heapify(heap)
    order = []
    while heap:
        _, _, x = heapq.heappop(heap); order.append(x)
        for y in succ[x]:
            indeg[y] -= 1
            if indeg[y] == 0:
                heapq.heappush(heap, (first[y], str(y), y))
    cyc = [x for x in nodes if x not in set(order)]

    # 4. simulacion de lnk
    pos_in = {x: i for i, x in enumerate(order)}
    img = bytearray(); pads = []; misplace = []
    for n, s0, e0 in sections:
        cur = BASE + len(img)
        if s0 > cur:
            pads.append((n, cur, s0, data[cur - BASE:s0 - BASE])); img += data[cur - BASE:s0 - BASE]
        contrib = sorted(((pos_in.get(node, 1 << 30), ad, node, end) for ad, node, end in chains[n]))
        for _, ad, node, end in contrib:
            cur = BASE + len(img)
            if ad < cur:
                misplace.append((n, node, ad, cur)); continue
            if ad > cur:
                gap = data[cur - BASE:ad - BASE]
                pads.append((n, cur, ad, gap)); img += gap
            img += data[ad - BASE:end - BASE]
    ram_bad = []
    for n, s0, e0 in ram:
        cur = s0
        contrib = sorted(((pos_in.get(node, 1 << 30), ad, node, end) for ad, node, end in chains[n]))
        for _, ad, node, end in contrib:
            if ad < cur or ad - cur >= 32:
                ram_bad.append((n, node, ad, cur))
            cur = end
    if strt:                        # el final de la imagen: hasta donde empieza RSG32, vacia
        img += bytes(-len(img) % 32)
    ok_img = bytes(img) == data
    nonzero = [(n, c, e, g) for n, c, e, g in pads if any(g)]
    big = [(n, c, e, g) for n, c, e, g in pads if e - c >= 32]

    # 5. salida: .sub, bloques y tabla
    (out / "asm_sdk").mkdir(parents=True, exist_ok=True)
    for old in (out / "asm_sdk").glob("*.src"):
        old.unlink()
    lines, rows = [], []
    for x in order:
        if x[0] == "m":
            lib, mod = x[1]
            lines.append(f"input aw\\{lib}" if x[1] in aw_objs else f"input sdk\\{lib}({mod})")
            for s, ad, sz in sorted(pieces[x[1]], key=lambda p: sidx[p[0]]):
                rows.append((f"{ad:08X}", sz, s, "sdk", f"{lib}({mod})"))
        else:
            n, lo, hi = blobs[x]
            name = f"b{x[1]:04d}_{lo:08X}_{n}"
            kind = "CODE" if n in CODE else "DATA"
            body = [f"; {lo:08X}-{hi:08X} ({hi-lo} bytes), seccion {n}; generado desde la ROM",
                    f"          .SECTION {n},{kind},ALIGN=4"]
            if lo >= image_end:
                body.append(f"          .RES.B {hi - lo}")
            else:
                chunk = data[lo - BASE:hi - BASE]
                for j in range(0, len(chunk), 16):
                    body.append("          .DATA.B " + ",".join(f"H'{b:02X}" for b in chunk[j:j + 16]))
            body.append("          .END")
            (out / "asm_sdk" / (name + ".src")).write_text("\r\n".join(body) + "\r\n")
            lines.append(f"input obj_sdk\\{name}.obj")
            rows.append((f"{lo:08X}", hi - lo, n, "blob", name))
    order_in, order_ram = [n for n, *_ in sections], []
    if a.libs and strt:
        # todas las secciones que declara strt1, tambien las vacias: su tabla lleva sus etiquetas
        cut = strt_sections.index("BSG")
        order_in = [n for n in order_in if n not in strt_sections] + strt_sections[:cut]
        order_ram = strt_sections[cut:]
    start = ",".join(order_in) + f"({sections[0][1]:X})"   # lnk: la direccion va tras el grupo
    # RAM: un grupo nuevo, con su direccion, donde una region no empieza al final de la anterior
    prev = None
    at = {n: (s0, e0) for n, s0, e0 in ram}
    if order_ram:                   # las vacias siguen a la anterior
        ram, last = [], None
        for n in order_ram:
            s0, e0 = at.get(n, (last, last)); ram.append((n, s0, e0)); last = e0
    for n, s0, e0 in ram:
        if prev is not None and s0 == prev:
            start = start[:start.rfind("(")] + f",{n}" + start[start.rfind("("):]
        else:
            start += f",{n}({s0:X})"
        prev = e0
    if len(start) > 100:            # lnk: `&` sigue la linea
        parts, cur = [], ""
        for q in start.split(","):
            if len(cur) + len(q) > 90:
                parts.append(cur); cur = ""
            cur += q + ","
        start = "&\n".join(parts + [cur.rstrip(",")])
    defs = "".join(f"define {n}({v:X})\n" for n, v in sorted(defines.items()))
    (out / "kofxi_sdk.sub").write_text("\n".join(lines) + "\noutput kofxi_sdk.abs\nelf\nform a\n"
                                       f"start {start}\nalign_section\n{defs}print kofxi_sdk.map\nexit\n")
    with open(out / "linkplan.tsv", "w", newline="") as f:
        w = csv.writer(f, delimiter="\t", lineterminator="\n")
        w.writerow(["address", "size", "section", "kind", "input"])
        for r in sorted(rows):
            w.writerow(r)

    nm = sum(1 for x in order if x[0] == "m" and x[1] not in aw_objs)
    naw = sum(1 for x in order if x[0] == "m" and x[1] in aw_objs)
    sdk_bytes = sum(sz for k, v in pieces.items() if k not in aw_objs for s, ad, sz in v if ad < image_end)
    aw_bytes = sum(sz for k, v in pieces.items() if k in aw_objs for s, ad, sz in v if ad < image_end)
    print(f"objetos de Atomiswave enlazados: {naw} de {len(aw_objs)} ({aw_bytes:,} bytes de la ROM)")
    print(f"modulos de Sega enlazados desde su libreria: {nm} ({sdk_bytes:,} bytes de la ROM); bloques: {len(blobs)}")
    print(f"descartados (coincidencias al azar, nombres ambiguos, solapes): {len(dropped)}")
    for d_ in dropped:
        if d_[0] == "aw-overlap":
            print("   pisado por un objeto de atomiswave:", d_[1:3])
    print(f"orden de entrada: {len(order)} entradas; ciclos (orden imposible): {len(cyc)}")
    print(f"rellenos de alineacion que pone lnk: {len(pads)}; con bytes distintos de cero: {len(nonzero)}; "
          f"de 32 bytes o mas: {len(big)}; aportes fuera de lugar: {len(misplace)}")
    for n, c, e, g in nonzero[:8]:
        print(f"   relleno no nulo en {n} {c:08X}-{e:08X}: {g.hex()}")
    if a.libs:
        print(f"modulos que quedan como bloques (alguna seccion sin ubicar): {len(not_linkable)}; "
              f"simbolos definidos por direccion: {len(defines)}; en conflicto: {len(conflicts)}; "
              f"aportes de RAM fuera de orden: {len(ram_bad)}")
        for c in list(conflicts.items())[:5]:
            print("   conflicto", c[0], [hex(v) for v in c[1]])
        for r_ in ram_bad[:5]:
            print("   RAM", r_[0], r_[1], hex(r_[2]), hex(r_[3]))
    for k in sorted(aw_objs):
        if k in why:
            print(f"   aw fuera: {k[0]}: {why[k]}")
    if os.environ.get("LINKPLAN_WHY"):
        for d_ in dropped:
            print("   descartado:", *d_)
        for k in sorted(set(not_linkable)):
            print(f"   en bloques: {k[0]}({k[1]}): {why.get(k, '?')}")
    got = hashlib.sha1(img).hexdigest()
    print(f"simulacion: {len(img)} bytes sha1 {got} {'MATCH' if a.sha1 and got == a.sha1 else ('IGUAL A LA ROM' if ok_img else 'DISTINTA')}")
    sys.exit(0 if ok_img and not cyc and not misplace else 1)


if __name__ == "__main__":
    main()
