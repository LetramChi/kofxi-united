# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Las instrucciones de la FPU del SH-4 (y lds/sts con FPUL y FPSCR) que capstone no decodifica:
texto para una palabra, o None. Las usan sh4dis.py y cmatch.py --side."""


def fpu(x):
    n, m, lo = (x >> 8) & 15, (x >> 4) & 15, x & 15
    if x >> 12 == 0xF:
        two = {0: "fadd", 1: "fsub", 2: "fmul", 3: "fdiv", 4: "fcmp/eq", 5: "fcmp/gt", 0xC: "fmov"}
        if lo in two:
            return f"{two[lo]} fr{m},fr{n}"
        if lo == 6:
            return f"fmov.s @(r0,r{m}),fr{n}"
        if lo == 7:
            return f"fmov.s fr{m},@(r0,r{n})"
        if lo == 8:
            return f"fmov.s @r{m},fr{n}"
        if lo == 9:
            return f"fmov.s @r{m}+,fr{n}"
        if lo == 0xA:
            return f"fmov.s fr{m},@r{n}"
        if lo == 0xB:
            return f"fmov.s fr{m},@-r{n}"
        if lo == 0xE:
            return f"fmac fr0,fr{m},fr{n}"
        if lo == 0xD:
            one = {0: f"fsts fpul,fr{n}", 1: f"flds fr{n},fpul", 2: f"float fpul,fr{n}", 3: f"ftrc fr{n},fpul",
                   4: f"fneg fr{n}", 5: f"fabs fr{n}", 6: f"fsqrt fr{n}", 8: f"fldi0 fr{n}", 9: f"fldi1 fr{n}",
                   0xA: f"fcnvsd fpul,dr{n}", 0xB: f"fcnvds dr{n},fpul"}
            return one.get(m)
    if x & 0xF0FF == 0x405A:
        return f"lds r{n},fpul"
    if x & 0xF0FF == 0x406A:
        return f"lds r{n},fpscr"
    if x & 0xF0FF == 0x005A:
        return f"sts fpul,r{n}"
    if x & 0xF0FF == 0x006A:
        return f"sts fpscr,r{n}"
    return None
