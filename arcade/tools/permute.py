#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Busca, sola, la forma del C que calza: prueba cambios chicos sobre una funcion.

Cada cambio deja el mismo programa para un lector (operandos al reves, `!x` por `x == 0`,
`if` anidados por `&&`, dos declaraciones en otro orden...) pero no para SHC, que con
-optimize=0 sigue el texto. La nota es la cantidad de palabras del archivo entero que no calzan
con la ROM, asi que un cambio que arregla una funcion y corre las siguientes no gana.

Uso:
  permute.py SOURCE.c FUNC [--prog build/kofxi.bin] [--depth 2] [--apply] [--jobs 2]
  permute.py SOURCE.c FUNC --alone      # compila FUNC primera en el archivo: si asi calza, el
                                        # problema es la funcion de arriba (rotacion de registros)
  permute.py SOURCE.c FUNC --prev       # cambia la funcion de arriba y mide el archivo entero
  permute.py SOURCE.c FUNC --where      # compila FUNC despues de las primeras k funciones, para
                                        # cada k: muestra tras cuales queda bien y tras cuales no

Entorno: SHC_DIR, SHC_SYSINC, WIBO (como cmatch.py). AWSDK o --awsdk para sysrof.
"""
import argparse, itertools, os, re, sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
import cmatch

BASE = cmatch.BASE


# ---------------------------------------------------------------- nota
def file_base(text):
    return int(re.search(r"@base\s+([0-9A-Fa-f]{8})", text).group(1), 16)


def func_cost(code, data, off, end, addr, prog):
    """Lo que falta para que una funcion calce con la ROM en su direccion, alineando las
    instrucciones (un relleno de alineacion distinto no corre todo lo que sigue)."""
    import difflib
    total = 0
    ours = [None if (code.reloc[k] or code.reloc[k + 1]) else data[k:k + 2] for k in range(off, end - 1, 2)]
    rom = [prog[addr - BASE + k:addr - BASE + k + 2] for k in range(0, end - off, 2)]
    if all(o is None or o == r for o, r in zip(ours, rom)):
        return 0
    # alineadas por instruccion, sin los desplazamientos (un literal que se corre cambia
    # la palabra del `mov.l` que lo lee, y con bloques repetidos la alineacion se iria al otro)
    a_ = _norm(data[off:end], [o is None for o in ours])
    b_ = _norm(prog[addr - BASE:addr - BASE + end - off + 32], None)
    sm = difflib.SequenceMatcher(None, a_, b_, autojunk=False)
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal" or i1 >= len(a_):
            continue
        oo, tt = a_[i1:i2], b_[j1:j2]
        if all(x.startswith(".word") for x in oo + tt):
            continue
        if oo and len(oo) == len(tt) and all(x == ".word" for x in oo):
            continue
        total += max(sum(1 for x in oo if not x.startswith(".word")),
                     sum(1 for x in tt if not x.startswith(".word")))
    return total


def score_file(path, prog, awsdk):
    """Cuanto falta para calzar; None si no compila.

    Cada funcion f_XXXXXXXX se compara con la ROM en su propia direccion. Si no calza palabra
    por palabra se alinean las dos (una instruccion de mas no corre todo lo que sigue) y cuenta
    lo que sobra o cambia. Asi la nota sirve tambien con el archivo a medias, y un cambio que
    arregla una funcion pero desarma la siguiente (rotacion de registros) no gana."""
    import difflib
    try:
        m, msgs, raw = cmatch.compile_c(str(path), cmatch.DEFAULT_OPTS.split(), awsdk)
    except SystemExit:
        return None
    key = next((k for k, s in m.sections.items() if s.name in ("P", "PSG")), None)
    if key is None:
        return None
    code = m.sections[key]
    data = bytes(code.data)
    syms = sorted((off, n.lstrip("_")) for si, off, n in m.symbols if si == key)
    total = 0
    for n, (off, name) in enumerate(syms):
        mm = re.fullmatch(r"f_([0-9A-Fa-f]{8})", name)
        if not mm:
            continue
        end = syms[n + 1][0] if n + 1 < len(syms) else len(data)
        addr = int(mm.group(1), 16)
        ours = [None if (code.reloc[k] or code.reloc[k + 1]) else data[k:k + 2] for k in range(off, end - 1, 2)]
        rom = [prog[addr - BASE + k:addr - BASE + k + 2] for k in range(0, end - off, 2)]
        total += func_cost(code, data, off, end, addr, prog)
    return total


_md = None


def _norm(buf, rel):
    global _md
    import capstone
    from sh4fpu import fpu
    if _md is None:
        _md = capstone.Cs(capstone.CS_ARCH_SH, capstone.CS_MODE_SH4 | capstone.CS_MODE_LITTLE_ENDIAN)
    out = []
    for k in range(0, len(buf) - 1, 2):
        if rel is not None and rel[k // 2]:
            out.append(".word"); continue
        ins = list(_md.disasm(bytes(buf[k:k + 2]), k))
        w = buf[k] | buf[k + 1] << 8
        t = f"{ins[0].mnemonic} {ins[0].op_str}" if ins else (fpu(w) or f".word {w:04X}")
        out.append(re.sub(r"0x[0-9a-f]+", "X", t))
    return out


def _job(args):
    idx, text, src, progpath, awsdk = args
    tmp = Path(src).with_name(f"_perm{os.getpid()}_{idx}.c")
    tmp.write_text(text)
    try:
        return idx, score_file(tmp, open(progpath, "rb").read(), awsdk)
    finally:
        tmp.unlink(missing_ok=True)


# ---------------------------------------------------------------- el texto de la funcion
def find_func(text, name):
    m = [x for x in re.finditer(r"^[^\n;#]*\b" + re.escape(name) + r"\([^\n]*\)\n\{", text, re.M)]
    if not m:
        sys.exit(f"no encuentro la definicion de {name}")
    i = m[0].start()
    j = text.index("\n}\n", i) + 3
    return i, j


def decls_between(text, a, b):
    """The declarations (everything but function bodies) in text[a:b]: moving a function up
    must keep the externs and types written between the functions it jumps over."""
    out, pos = [], a
    for m in re.finditer(r"^[A-Za-z_][^\n;#]*\([^\n]*\)\n\{", text[:b], re.M):
        if m.start() < a:
            continue
        out.append(text[pos:m.start()])
        pos = min(text.index("\n}\n", m.start()) + 3, b)
    out.append(text[pos:b])
    return "".join(out)


def bodies_between(text, a, b):
    """The function bodies in text[a:b], without the declarations between them (they were
    moved up with decls_between: typedefs may not be written twice)."""
    out = []
    for m in re.finditer(r"^[A-Za-z_][^\n;#]*\([^\n]*\)\n\{", text[:b], re.M):
        if m.start() < a:
            continue
        out.append(text[m.start():min(text.index("\n}\n", m.start()) + 3, b)])
    return "\n".join(out)


def prev_func(text, i):
    ends = [m.end() for m in re.finditer(r"^\}\n", text[:i], re.M)]
    starts = [m.start() for m in re.finditer(r"^[A-Za-z_][^\n;#]*\([^\n]*\)\n\{", text[:i], re.M)]
    if not starts:
        sys.exit("no hay funcion arriba")
    return starts[-1], ends[-1]


def block_end(lines, k):
    """Linea que cierra el bloque abierto en la linea k (que termina en '{')."""
    depth = 0
    for n in range(k, len(lines)):
        depth += lines[n].count("{") - lines[n].count("}")
        if depth == 0:
            return n
    return None


ATOM = r"(?:[-!~*&]?[A-Za-z_][\w]*(?:(?:->|\.)\w+|\[[^\[\]]*\])*|\d\w*(?:\.\d+f?)?|\([^()]*\))"


def mutations(func):
    """Genera (descripcion, texto nuevo)."""
    lines = func.split("\n")
    head = next(n for n, l in enumerate(lines) if l == "{")
    blank = next((n for n in range(head + 1, len(lines)) if lines[n].strip() == ""), head + 1)
    decl = list(range(head + 1, blank))

    def out(desc, new):
        t = "\n".join(new)
        if t != func:
            yield desc, t

    # declaraciones: orden y signo
    for a in range(len(decl) - 1):
        new = lines[:]
        new[decl[a]], new[decl[a + 1]] = new[decl[a + 1]], new[decl[a]]
        yield from out(f"l{decl[a]+1}: declaraciones {a} y {a+1} al reves", new)
    for n in decl:
        l = lines[n]
        for a, b in (("unsigned long ", "long "), ("unsigned short ", "short "), ("unsigned char ", "char ")):
            if l.strip().startswith(a):
                new = lines[:]; new[n] = l.replace(a, b, 1)
                yield from out(f"l{n+1}: {a.strip()} -> {b.strip()}", new)
            elif l.strip().startswith(b):
                new = lines[:]; new[n] = l.replace(b, a, 1)
                yield from out(f"l{n+1}: {b.strip()} -> {a.strip()}", new)

    for n in range(blank, len(lines)):
        l = lines[n]
        # operandos al reves
        for op in (r"\+", r"\|", r"&", r"\*", r"==", r"!=", r"\^"):
            for m in re.finditer(rf"({ATOM}) ({op}) ({ATOM})(?=[\s;),\]])", l):
                a, o, b = m.group(1), m.group(2), m.group(3)
                before = l[:m.start()].rstrip()
                after = l[m.end():].lstrip()
                if before and not before.endswith(("(", "=", ",", "&&", "||", "return", "<", ">", "[")):
                    continue        # `a / b * c`, `a - b + c`: darlos vuelta cambia la cuenta
                if after and not after.startswith((";", ")", ",", "]", "&&", "||", "<", ">", "==", "!=")):
                    continue
                if before.endswith(("==", "!=", "<=", ">=")) and o in ("==", "!="):
                    continue
                if o == "&" and (a.endswith("&") or l[m.start() - 1:m.start()] == "&"):
                    continue
                new = lines[:]; new[n] = l[:m.start()] + f"{b} {o} {a}" + l[m.end():]
                yield from out(f"l{n+1}: {a} {o} {b} al reves", new)
        # comparaciones contra cero
        for m in re.finditer(rf"\(({ATOM}) == 0\)", l):
            new = lines[:]; new[n] = l[:m.start()] + f"(!{m.group(1)})" + l[m.end():]
            yield from out(f"l{n+1}: == 0 -> !", new)
        for m in re.finditer(rf"\(!({ATOM})\)", l):
            new = lines[:]; new[n] = l[:m.start()] + f"({m.group(1)} == 0)" + l[m.end():]
            yield from out(f"l{n+1}: ! -> == 0", new)
        for m in re.finditer(rf"\(({ATOM}) != 0\)", l):
            new = lines[:]; new[n] = l[:m.start()] + f"({m.group(1)})" + l[m.end():]
            yield from out(f"l{n+1}: != 0 fuera", new)
        m = re.match(rf"(\s*(?:\}} else )?if) \(({ATOM})\) \{{$", l)
        if m and not m.group(2).startswith("!"):
            new = lines[:]; new[n] = f"{m.group(1)} ({m.group(2)} != 0) {{"
            yield from out(f"l{n+1}: != 0 puesto", new)
        # incrementos
        m = re.match(r"(\s*)([\w\->.\[\]]+)(\+\+|--);$", l)
        if m:
            s, x, o = m.groups()
            for alt in (f"{s}{o}{x};", f"{s}{x} {o[0]}= 1;", f"{s}{x} = {x} {o[0]} 1;"):
                new = lines[:]; new[n] = alt
                yield from out(f"l{n+1}: {x}{o} -> {alt.strip()}", new)
        m = re.match(r"(\s*)([\w\->.\[\]]+) ([-+|&^*]|<<|>>)= (.+);$", l)
        if m:
            s, x, o, e = m.groups()
            new = lines[:]; new[n] = f"{s}{x} = {x} {o} {e};"
            yield from out(f"l{n+1}: {o}= abierto", new)
            if o in "+|&^*":
                new = lines[:]; new[n] = f"{s}{x} = {e} {o} {x};"
                yield from out(f"l{n+1}: {o}= abierto al reves", new)
        # `a && b` <-> if anidados
        m = re.match(r"(\s*)if \((.+) && (.+)\) \{$", l)
        if m and l.count("&&") == 1:
            e = block_end(lines, n)
            if e is not None and lines[e].strip() == "}":
                s = m.group(1)
                new = lines[:n] + [f"{s}if ({m.group(2)}) {{", f"{s}    if ({m.group(3)}) {{"] + \
                    ["    " + x if x.strip() else x for x in lines[n + 1:e]] + [f"{s}    }}", f"{s}}}"] + lines[e + 1:]
                yield from out(f"l{n+1}: && -> if anidados", new)
        m = re.match(r"(\s*)if \((.+)\) \{$", l)
        if m and n + 1 < len(lines):
            m2 = re.match(r"\s*if \((.+)\) \{$", lines[n + 1])
            e = block_end(lines, n)
            if m2 and e is not None and lines[e].strip() == "}" and block_end(lines, n + 1) == e - 1 \
                    and lines[e - 1].strip() == "}":
                s = m.group(1)
                new = lines[:n] + [f"{s}if ({m.group(2)} && {m2.group(1)}) {{"] + \
                    [x[4:] if x.startswith("    ") else x for x in lines[n + 2:e - 1]] + [f"{s}}}"] + lines[e + 1:]
                yield from out(f"l{n+1}: if anidados -> &&", new)
        # if/else dado vuelta
        m = re.match(r"(\s*)if \((.+)\) \{$", l)
        if m:
            e = block_end(lines, n)
            if e is not None and lines[e].strip() == "} else {":
                e2 = block_end(lines, e)
                if e2 is not None and lines[e2].strip() == "}":
                    s, c = m.groups()
                    neg = c[1:] if re.fullmatch(rf"!{ATOM}", c) else f"!({c})"
                    new = lines[:n] + [f"{s}if ({neg}) {{"] + lines[e + 1:e2] + [f"{s}}} else {{"] + \
                        lines[n + 1:e] + [f"{s}}}"] + lines[e2 + 1:]
                    yield from out(f"l{n+1}: if/else dado vuelta", new)
        # switch (x = e) <-> x = e; switch (x)
        m = re.match(r"(\s*)switch \((\w+) = (.+)\) \{$", l)
        if m:
            s, x, e = m.groups()
            new = lines[:n] + [f"{s}{x} = {e};", f"{s}switch ({x}) {{"] + lines[n + 1:]
            yield from out(f"l{n+1}: switch con asignacion aparte", new)
        # arreglo que decae <-> &a[0]
        for m in re.finditer(r"&(\w+(?:->|\.)\w+)\[0\]", l):
            new = lines[:]; new[n] = l[:m.start()] + m.group(1) + l[m.end():]
            yield from out(f"l{n+1}: &a[0] -> a", new)
    # return; al final
    last = max(n for n, x in enumerate(lines) if x == "}")
    if lines[last - 1].strip() == "return;":
        yield from out("return; final fuera", lines[:last - 1] + lines[last:])
    elif re.match(r"^(static )?void ", lines[0]):
        yield from out("return; final puesto", lines[:last] + ["    return;"] + lines[last:])


# ---------------------------------------------------------------- busqueda
def run(cands, text, i, j, src, progpath, awsdk, jobs):
    work = [(n, text[:i] + c + text[j:], src, progpath, awsdk) for n, (_, c) in enumerate(cands)]
    res = {}
    with ProcessPoolExecutor(jobs) as ex:
        for n, sc in ex.map(_job, work, chunksize=4):
            res[n] = sc
    return res


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("source"); ap.add_argument("func")
    ap.add_argument("--prog", default="build/kofxi.bin")
    ap.add_argument("--awsdk", default=os.environ.get("AWSDK", "atomiswave"))
    ap.add_argument("--depth", type=int, default=2, help="rondas: cada una parte del mejor de la anterior")
    ap.add_argument("--jobs", type=int, default=2)
    ap.add_argument("--apply", action="store_true", help="dejar escrito el mejor si baja la nota")
    ap.add_argument("--alone", action="store_true")
    ap.add_argument("--prev", action="store_true")
    ap.add_argument("--where", action="store_true")
    a = ap.parse_args()
    src = Path(a.source)
    text = src.read_text()
    prog = open(a.prog, "rb").read()
    base = score_file(src, prog, a.awsdk)
    print(f"nota del archivo: {base} palabras sin calzar")
    i, j = find_func(text, a.func)

    if a.alone:
        first = re.search(r"^[A-Za-z_][^\n;#]*\([^\n]*\)\n\{", text, re.M).start()
        if first == i:
            sys.exit("ya es la primera")
        tmp = src.with_name("_perm_alone.c")
        tmp.write_text(text[:first] + decls_between(text, first, i) + text[i:j] + "\n"
                       + bodies_between(text, first, i) + text[j:])
        try:
            m, msgs, raw = cmatch.compile_c(str(tmp), cmatch.DEFAULT_OPTS.split(), a.awsdk)
        finally:
            tmp.unlink(missing_ok=True)
        key = next(k for k, s in m.sections.items() if s.name in ("P", "PSG"))
        syms = sorted((off, n.lstrip("_")) for si, off, n in m.symbols if si == key)
        off = next(o for o, n in syms if n == a.func)
        end = min([o for o, n in syms if o > off] + [len(m.sections[key].data)])
        code = m.sections[key]
        ours = bytes(code.data[off:end])
        addr = int(a.func[2:], 16)
        rom = prog[addr - BASE:addr - BASE + len(ours)]
        bad = [k for k in range(0, len(ours) - 1, 2) if ours[k:k + 2] != rom[k:k + 2]
               and not (code.reloc[off + k] or code.reloc[off + k + 1])]
        # los literales del final pueden caer en la funcion siguiente: solo el cuerpo
        print(f"{a.func} compilada primera: {len(bad)} palabras sin calzar de {len(ours)//2}"
              + ("" if bad else "  -> la funcion esta bien; mirar la de arriba (--prev)"))
        for k in bad[:8]:
            print(f"   {addr+k:08X}  nuestro {ours[k+1]:02X}{ours[k]:02X}  ROM {rom[k+1]:02X}{rom[k]:02X}")
        return

    if a.where:
        # SHC sigue rotando los registros de una funcion a la siguiente: si FUNC calza sola pero
        # no en su lugar, alguna de arriba deja la rotacion en otro punto. Para cada k se compila
        # el texto hasta la k-esima funcion seguido de FUNC.
        heads = [m.start() for m in re.finditer(r"^[A-Za-z_][^\n;#]*\([^\n]*\)\n\{", text, re.M)]
        tmp = src.with_name("_perm_where.c")
        try:
            for k, h in enumerate(heads):
                if h >= i:
                    break
                tmp.write_text(text[:h] + decls_between(text, h, i) + text[i:j] + "\n")
                m, msgs, raw = cmatch.compile_c(str(tmp), cmatch.DEFAULT_OPTS.split(), a.awsdk)
                key = next(q for q, sct in m.sections.items() if sct.name in ("P", "PSG"))
                code = m.sections[key]
                syms = sorted((off, nm.lstrip("_")) for si, off, nm in m.symbols if si == key)
                off = next(o_ for o_, nm in syms if nm == a.func)
                end = len(code.data)
                bad = func_cost(code, bytes(code.data), off, end, int(a.func[2:], 16), prog)
                prev = re.search(r"\b(f_[0-9A-Fa-f]{8})\(", text[heads[k - 1]:h]).group(1) if k else "-"
                print(f"   tras {prev:12s} {'bien' if not bad else f'{bad} palabras mal'}")
        finally:
            tmp.unlink(missing_ok=True)
        return

    if a.prev:
        i, j = prev_func(text, i)
        print("cambiando la funcion de arriba:", text[i:j].split("\n")[0])

    best, best_text, trail = base, text, []
    for d in range(a.depth):
        ci, cj = (i, i + len(best_text) - len(text) + (j - i)) if d else (i, j)
        cur = best_text[ci:cj]
        cands = list(mutations(cur))
        if not cands:
            break
        res = run(cands, best_text, ci, cj, str(src), a.prog, a.awsdk, a.jobs)
        ranked = sorted((sc, n) for n, sc in res.items() if sc is not None)
        print(f"ronda {d+1}: {len(cands)} cambios, {sum(1 for x in res.values() if x is None)} no compilan")
        for sc, n in ranked[:6]:
            mark = "  <--" if sc < best else ""
            print(f"   {sc:5d}  {cands[n][0]}{mark}")
        if not ranked or ranked[0][0] >= best:
            # empate: los que dejan la nota igual son candidatos a combinar; no se sigue a ciegas
            break
        sc, n = ranked[0]
        trail.append(cands[n][0])
        new_func = cands[n][1]
        best_text = best_text[:ci] + new_func + best_text[cj:]
        j = ci + len(new_func) - (len(best_text) - len(text)) if False else j
        text_len_delta = len(best_text) - len(text)
        best = sc
        if best == 0:
            break
    if best < base:
        print(f"mejor: {best} (antes {base}) con: " + "; ".join(trail))
        if a.apply:
            src.write_text(best_text)
            print("escrito en", src)
    else:
        print("ningun cambio baja la nota")


if __name__ == "__main__":
    main()
