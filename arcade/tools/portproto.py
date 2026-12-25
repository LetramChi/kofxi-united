#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Prototipos que no coinciden entre archivos de src/game y que en x86 si importan.

En el SH-4 los float van en unos registros y los enteros en otros: `f(float, long)` y
`f(long, float)` reciben lo mismo. En x86 todos van a la pila, en orden. Ademas, alli quien llama
no puede contar con que un char o short devuelto llegue extendido a 32 bits.

Uso: portproto.py [-v]     (sale con 1 si queda alguno)
"""
import re, subprocess, sys
from collections import defaultdict
from pathlib import Path
from pycparser import c_parser, c_ast

ROOT = Path(__file__).resolve().parent.parent


def cls(t, tds):
    """F float, V void, A lista variable, B/H enteros cortos (con signo en minuscula), I lo demas"""
    if isinstance(t, c_ast.EllipsisParam):
        return "A"
    if isinstance(t, (c_ast.PtrDecl, c_ast.ArrayDecl, c_ast.FuncDecl)):
        return "I"
    if isinstance(t, (c_ast.Decl, c_ast.Typename, c_ast.TypeDecl)):
        return cls(t.type, tds)
    if isinstance(t, c_ast.IdentifierType):
        n = t.names
        if len(n) == 1 and n[0] in tds:
            return cls(tds[n[0]], tds)
        u = "unsigned" in n
        if "float" in n or "double" in n: return "F"
        if "void" in n: return "V"
        if "char" in n: return "B" if u else "b"
        if "short" in n: return "H" if u else "h"
        return "I"
    return "S"                      # struct por valor


def main():
    protos = defaultdict(lambda: defaultdict(list))
    defined = {}
    for f in sorted((ROOT / "src/game").glob("*.c")):
        r = subprocess.run(["gcc", "-m32", "-E", "-P", "-DKOFXI_PORT", "-D__attribute__(x)=", "-D__extension__=",
                            "-I", ROOT / "src/include", "-I", ROOT / "tools/fakeinc", f], capture_output=True, text=True, encoding="latin-1")
        if r.returncode:
            sys.exit(r.stderr)
        src = "typedef char *va_list;\ntypedef unsigned long size_t;\n" + r.stdout
        ast = c_parser.CParser().parse(src, str(f))
        tds = {}
        for e in ast.ext:
            d = e.decl if isinstance(e, c_ast.FuncDef) else e
            if isinstance(e, c_ast.Typedef):
                tds[e.name] = e.type; continue
            if isinstance(d, c_ast.Decl) and isinstance(d.type, c_ast.FuncDecl):
                a = d.type.args
                ps = "?" if a is None and not isinstance(e, c_ast.FuncDef) else "".join(
                    cls(p, tds) for p in (a.params if a else []))
                sig = (cls(d.type.type, tds), "" if ps == "V" else ps)
                protos[d.name][sig].append(f.stem)
                if isinstance(e, c_ast.FuncDef):
                    defined[d.name] = (sig, f.stem)
    bad = 0
    red = lambda s: "".join("F" if c == "F" else c if c in "AS" else "I" for c in s)
    for n, sigs in sorted(protos.items()):
        (ret, ps), home = defined.get(n) or (max(sigs, key=lambda s: len(sigs[s])), "?")
        for (r, p), files in sigs.items():
            why = []
            if p != "?" and red(p)[:min(len(p), len(ps))] != red(ps)[:min(len(p), len(ps))]:
                why.append("orden de argumentos")
            if p == "?" and "F" in ps:      # sin prototipo un float pasa como double
                why.append("sin prototipo, y recibe float")
            if p != "?" and len(p) < len(ps) and any(
                    re.search(rf"[^\w\s]\s*{n}\s*\((?!void)", (ROOT / f"src/game/{f}.c").read_text(encoding="latin-1"))
                    for f in files):        # si solo se pasa como puntero de tarea no importa
                why.append("faltan argumentos")
            if r != ret and r != "V" and home != "?":
                if ret == "V": why.append("se usa un valor que la funcion no devuelve")
                elif "F" in r + ret: why.append("float contra entero")
                elif ret in "bBhH" and not (r in "bB" or (r in "hH" and ret in "hH")): why.append("devuelve corto, se lee largo")
            if why:
                bad += 1
                print(f"{n}: {home} {ret}({ps}); {', '.join(files)}: {r}({p}): {'; '.join(why)}")
    print(f"funciones: {len(protos)}; prototipos que hay que corregir: {bad}")
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
