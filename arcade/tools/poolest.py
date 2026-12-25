#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Lo que SHC calcula para decidir donde deja los literales de cada funcion.

shcgen estima el tamano de cada instruccion y de sus literales, y en cada salto sin condicion o
`return` ("barrera") suma lo que lleva desde el ultimo volcado. Si con el tramo que termina pasa
del limite, los literales se vuelcan en la barrera ANTERIOR. La cuenta sigue de una funcion a la
siguiente. El limite es 462 si hay literales de 16 bits (o llamadas), 972 si no.

Esta herramienta corre una copia de shcgen con un registro agregado (en una carpeta temporal; no
toca el original) y muestra la cuenta barrera por barrera:

    poolest.py ARCHIVO.c [DESDE HASTA]

suma/limite, codigo y literales del tramo, y sus operaciones (numero interno:tamano estimado).
Entorno: SHC_DIR, SHC_SYSINC, WIBO. Necesita binutils (as, objcopy, nm) y strace, que impide que
SHC borre sus archivos intermedios. Solo sirve para el shcgen de SHC 5.1 Release 13.
"""
import os, re, shutil, struct, subprocess, sys, tempfile
from pathlib import Path

CAVE = r"""
.intel_syntax noprefix
.code32
.org 0
c1: # at 401830: after size
 movsx edi,ax
 pushad
 mov dword ptr ds:[0x45ff00],0x4e4f4445
 mov ds:[0x45ff04],edi
 mov ecx,7
 mov edi,0x45ff08
 rep movsd
 call log
 popad
 mov al,[esi]
 add esp,4
 .byte 0xe9
 .long 0x401838-(0x440840+.-c1+4)
c2: # at 401e3f
 mov ebp,[esp+0x10]
 add ebx,ebp
 pushad
 mov dword ptr ds:[0x45ff00],0x42415252
 mov ds:[0x45ff04],ebx
 mov ds:[0x45ff08],edi
 mov eax,ds:[0x45f1d0]
 mov ds:[0x45ff0c],eax
 mov eax,ds:[0x45f1c0]
 mov ds:[0x45ff10],eax
 mov eax,ds:[0x45f1bc]
 mov ds:[0x45ff14],eax
 mov eax,ds:[0x45f1c8]
 mov ds:[0x45ff18],eax
 mov eax,ds:[0x45f1c4]
 mov ds:[0x45ff1c],eax
 call log
 popad
 .byte 0xe9
 .long 0x401e45-(0x440840+.-c1+4)
c3: # at 40233f
 pushad
 mov dword ptr ds:[0x45ff00],0x454e4400
 mov ds:[0x45ff04],edi
 mov ds:[0x45ff08],ebx
 call log
 popad
 cmp edi,ebx
 mov edx,1
 .byte 0xe9
 .long 0x402346-(0x440840+.-c1+4)
log:
 push 36
 push 0x45ff00
 push dword ptr ds:[0x468288]
 .byte 0xe8
 .long 0x4357c0-(0x440840+.-c1+4)
 add esp,12
 ret
"""
ORG = 0x440840                       # relleno al final de .text
HOOKS = ((0x401830, 8, "c1"), (0x401E3F, 6, "c2"), (0x40233F, 7, "c3"))
WAS = {0x401830: "0fbff88a0683c404", 0x401E3F: "8b6c241003dd", 0x40233F: "3bfbba01000000"}


def patch(path, tmp):
    (tmp / "cave.s").write_text(CAVE)
    subprocess.check_call(["as", "--32", "cave.s", "-o", "cave.o"], cwd=tmp)
    subprocess.check_call(["objcopy", "-O", "binary", "cave.o", "cave.bin"], cwd=tmp)
    sym = {l.split()[2]: int(l.split()[0], 16)
           for l in subprocess.check_output(["nm", "cave.o"], cwd=tmp, text=True).splitlines()}
    d, c = bytearray(path.read_bytes()), (tmp / "cave.bin").read_bytes()
    o = ORG - 0x400000
    if any(d[o:o + len(c)]) or any(d[a - 0x400000:a - 0x400000 + n].hex() != WAS[a] for a, n, _ in HOOKS):
        sys.exit("poolest: este shcgen.exe no es el de SHC 5.1 Release 13")
    d[o:o + len(c)] = c
    for a, n, l in HOOKS:
        d[a - 0x400000:a - 0x400000 + n] = b"\xe9" + struct.pack("<i", ORG + sym[l] - a - 5) + b"\x90" * (n - 5)
    struct.pack_into("<I", d, d.find(b".text\0") + 8, 0x40000)      # .text llega hasta el relleno
    path.write_bytes(d)


def log(src):
    """registros: ('n', op, tamano) instruccion, ('b', suma, limite, ..., literales) barrera, ('f', byte)"""
    win = lambda p: "Z:" + str(p).replace("/", "\\")
    with tempfile.TemporaryDirectory() as t:
        t = Path(t); b, w = t / "bin", t / "w"
        shutil.copytree(os.environ["SHC_DIR"], b); w.mkdir()
        patch(b / "shcgen.exe", t)
        shutil.copy(src, w / "x.c")
        inc = Path(__file__).resolve().parent.parent / "src" / "include"
        for h in inc.glob("*.h"):
            shutil.copy(h, w)
        env = dict(os.environ, SHC_LIB=win(b), SHC_INC=win(os.environ["SHC_SYSINC"]), SHC_TMP=win(w))
        subprocess.run(["strace", "-f", "-e", "trace=unlink,unlinkat,rmdir", "-e",
                        "inject=unlink,unlinkat,rmdir:retval=0", "-o", "/dev/null", os.environ["WIBO"],
                        str(b / "shc.exe"), "x.c", "-object=o.src", "-code=asmcode", "-cpu=sh4", "-endian=little",
                        "-fpu=single", "-division=cpu", "-optimize=0", "-macsave=0"],
                       env=env, cwd=w, capture_output=True, timeout=120)
        lit = list(w.glob("SHC*/*.lit"))
        if not lit:
            sys.exit("poolest: SHC no compilo el archivo")
        d = lit[0].read_bytes()
    i, out = 0, []
    while i < len(d):
        tag = d[i:i + 4]
        if tag == b"EDON":
            out.append(("n", d[i + 8], struct.unpack_from("<i", d, i + 4)[0])); i += 36
        elif tag == b"RRAB":
            out.append(("b",) + struct.unpack_from("<7i", d, i + 4)); i += 36
        elif tag == b"\0DNE":
            out.append(("e",) + struct.unpack_from("<2i", d, i + 4)); i += 36
        else:
            out.append(("f", d[i])); i += 1
    return out


def main():
    lo, hi = (int(sys.argv[2]), int(sys.argv[3])) if len(sys.argv) > 3 else (0, 1 << 30)
    ops, k = [], 0
    for r in log(sys.argv[1]):
        if r[0] == "n" and r[2]:
            ops.append((r[1], r[2]))
        elif r[0] in "be":
            if lo <= k < hi:
                over = " vuelca en la anterior" if r[1] > r[2] else ""
                print(f"{k:4d} suma {r[1]:4d}/{r[2]} codigo {sum(s for _, s in ops):4d} "
                      f"literales {r[5] if r[0] == 'b' else 0:3d}{over}  " +
                      " ".join(f"{o:02X}:{s}" for o, s in ops))
            ops, k = [], k + 1


if __name__ == "__main__":
    main()
