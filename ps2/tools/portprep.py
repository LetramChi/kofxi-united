# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""The C of src/ as a PC compiler takes it: build/port/src/*.c.

The files stay as they match; what only Metrowerks or the R5900 understand is changed on the way:
- 128-bit integers (used only to copy 16 bytes) become a structure of 16 bytes;
- functions written in assembler are left out: port/src/vu.c has them in C;
- `sync` and `ei` (interrupts) go.

    python3 tools/portprep.py build/port/src
"""
import glob
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


# On the console an argument or a result may just stay in its register; here it has to be written. Read from the
# original's code. File, what it says, what it means.
FIXES = [
    # what a function left in a0 is the argument of the one it calls
    ('14C000_4', 'void func_0014CB20(void) {', 'void func_0014CB20(u8 id) {'), ('14C000_4', 'func_0014C0C0();\n', 'func_0014C0C0(id);\n'),
    ('18E000', 'func_001A4370()', 'func_001A4370(arg0)'),
    ('30D000_2', '    func_0030D3F0();', '    func_0030D3F0(arg0);'),
    ('344000', 'if (func_0020A360() ', 'if (func_0020A360(arg0) '),
    ('330000', 'void func_00330350(void) {', 'void func_00330350(void *t) {'), ('330000', '    func_00155CA0();', '    func_00155CA0(t);'),
    ('32F000_3', 'void func_0032FE70(void) {', 'void func_0032FE70(void *t) {'), ('32F000_3', '    func_00155CA0();', '    func_00155CA0(t);'),
    ('30A000_4', '    func_00309EC0();', '    func_00309EC0(y);'), ('30A000_4', '    func_0030A2B0();', '    func_0030A2B0(y);'),
    ('208000_6', '    func_002041D0();', '    func_002041D0(3);'),
    ('333000_2', '    func_00339930();', '    func_00339930(1);'),
    ('335000', '    func_00330220();', '    func_00330220(t);'), ('336000', '    func_00330220();', '    func_00330220(t);'),
    ('game_challist', 'extern void func_00330220(void);', 'extern void func_00330220(void *);'), ('game_challist', '    func_00330220();', '    func_00330220(t);'),
    ('308000_2', 'strcmp(FIELD(arg0, s32, 0x10))', 'strcmp(FIELD(arg0, s32, 0x10), arg1)'),
    ('308000_2', 'extern s32 strcmp(s32);', 'extern s32 strcmp(s32, s32);'),
    ('20E000', 'func_0031F0A0(fptodp(D_009BD9C0));', 'func_0031F0A0(D_009BD9C0);'), ('20E000', 'extern void func_0031F0A0(s32);', 'extern void func_0031F0A0(f32);'),
    # the scale is a double: 8 bytes, as every argument there, but not here
    ('game_font', '    va_arg(ap, int);\n    va_arg(ap, int);\n', '    va_arg(ap, double);\n    { extern int port_text_step; port_text_step = va_arg(ap, int); }\n'),
    # and the console's version forgets the step between letters and puts the line 16 dots higher, for its 448: here they are the arcade's
    ('31E000_2', '    u16 c;\n    s8 *p;\n', '    extern int port_text_step;\n    u16 c;\n    s8 *p;\n    int step = port_text_step;\n'),
    ('31E000_2', '*p; x = (u16)(x + 16), D_01DA2A10++', '*p; x = (u16)(x + (step ? step : 16)), D_01DA2A10++'),
    ('31E000_2', '.y = ((u16)y) * 16;', '.y = ((u16)y) * 16 + (step ? 16 : 0), port_text_step = 0;'),
    # the console's version of these does nothing, and what is taken for its answer is what the register had
    ('game_font', 'r = nuLoadTextureReq(tl);', 'nuLoadTextureReq(tl), r = 1;'),
    ('174000_2', 'D_009B9E58 = func_0019F710();', 'D_009B9E58 = 0;'),
    # the arcade's settings and credits, that the console's version never fills
    ('174000_2', '    SET_174750 set;\n    CRE_174750 cr;\n', '    SET_174750 set = { 0 };\n    CRE_174750 cr = { 0 };\n'), ('174000', '    ST_1745F0 st;\n', '    ST_1745F0 st = { 0 };\n'),
    # what a function got is what it gives
    ('19F000_2', 'void func_0019F230(void) {', 'f32 func_0019F230(void) {'), ('19F000_2', '        njRandom();\n        return;', '        return njRandom();'),
    ('19F000_2', '    func_0019F1E0();\n}', '    return func_0019F1E0();\n}'),
    ('19F000_2', 'extern s32 func_0019F1E0();\nextern s32 njRandom();', 'extern f32 func_0019F1E0(void);\nextern f32 njRandom(void);'),
    # it gives a float that the caller does not know of: on a PC it would stay in the x87's stack, that fills
    ('14C000_4', 'extern void func_0014D700(u8, f32);', 'extern f32 func_0014D700(u8, f32);'),
    ('206000', 'void func_002062C0(s32 arg0) {\n    func', 's32 func_002062C0(s32 arg0) {\n    return func'),
    ('308000', 'void func_003087C0(s8 **arg0, s32 arg1) {\n    func', 's32 func_003087C0(s8 **arg0, s32 arg1) {\n    return func'),
    ('153000_2', 'void func_00153830(void) {', 's32 func_00153830(void) {'), ('153000_2', '        func_00153640();\n        return;', '        return func_00153640();'),
    ('153000_2', '    func_001537D0();\n}', '    return func_001537D0();\n}'),
    ('303000', 'void func_00303610(void) {\n    D_00411DE0 =', 's32 func_00303610(void) {\n    return D_00411DE0 ='),
    ('345000', 'void func_00345DF0(void) {\n    func', 's32 func_00345DF0(void) {\n    return func'),
    ('346000', 'void func_00346040(void) {\n    func', 's32 func_00346040(void) {\n    return func'),
    ('346000', 'void func_00346F20(void) {\n    func', 's32 func_00346F20(void) {\n    return func'),
]


def fixes(name, s):
    for f, old, new in FIXES:
        if name == (f if f.startswith('game_') else 'draft_' + f):
            if old not in s:
                raise SystemExit('portprep.py: %s has no "%s" any more' % (name, old))
            s = s.replace(old, new)
            m = re.match(r'\s+(\w+)\(\w+\);', new)
            if m:
                s = re.sub(r'(extern \w+ %s)\(void\);' % m[1], r'\1();', s)
            m = re.match(r'(\w+) (\w+)\((.*)\) \{', new)
            if m:       # and where the file declares it
                s = re.sub(r'extern \w+ %s\([^)]*\);' % m[2], 'extern %s %s(%s);' % (m[1], m[2], m[3]), s)
    return s


def between(name, s, calls):
    """callers with another idea of a function call one that puts it right (tools/portcalls.py)"""
    for n, to in calls.get(name + '.c', ()):
        s = re.sub(r'\b%s(\s*\()' % n, to + r'\1', s)
        if re.search(r'\b%s\b' % n, s):                  # its address too
            s = s.replace('#include "game/types.h"', '#include "game/types.h"\nextern int %s();' % n, 1)
    return s


def prepare(s):
    s = s.replace('#include "game/types.h"', '#include "game/types.h"\nchar *port_slots(void *last);')
    s = re.sub(r'typedef int __attribute__\(\(mode\(TI\)\)\) (\w+);',
               r'typedef struct { long a, b; } __attribute__((aligned(16))) \1;\n'
               r'static inline \1 \1_of(long v) { \1 r; r.a = v; r.b = v >> 63; return r; }', s)
    m = re.search(r'\b(s128_\w+)_of\(long', s)
    if m:       # a whole number into one of them
        t = m[1]
        names = '|'.join(set(re.findall(r'\b%s \*?(\w+);' % t, s)))
        s = re.sub(r'(\*?\(*\(%s \*\)[^;=]*\s=\s)(\w+);' % t, r'\1%s_of(\2);' % t, s)
        if names:
            s = re.sub(r'(\b(?:%s)(?:\[\w+\])? = )(0);' % names, r'\1%s_of(\2);' % t, s)
    # variable arguments (the script's commands take the 8-byte places themselves: port_slots makes them): the console keeps them in registers and the stack, 8 bytes each
    s = re.sub(r'\((\w+) = \([\w *]+\)\s*__builtin_next_arg\((\w+)\)\s*-\s*\(__builtin_args_info\(2\) >= 8 \? 0 : \(8 - __builtin_args_info\(2\)\) \* 8\)\)',
               r'(\1 = port_slots(&\2))' if 'D_0035E940[k](k, t, (unsigned char *)ap)' in s else r'__builtin_va_start(*(__builtin_va_list *)&\1, \2)', s)
    # the console's registers: port.h
    s = re.sub(r'\(volatile s32 \*\)0x1000', '(volatile s32 *)0x201', s)
    # bytes between two pointers of different types
    s = re.sub(r'\b(D_01C0A4[678]0) - (D_01C0A4[678]8)\b', r'(s8 *)\1 - (s8 *)\2', s)
    s = re.sub(r'/\*.*?\*/', lambda m: '\n' * m[0].count('\n') or ' ', s, flags=re.S)
    s = re.sub(r'__asm__ volatile\("sync\\n ei"\);', '', s)
    s = re.sub(r'\basm \{\s*sync\.l\s*ei\s*\}', '', s)
    s = re.sub(r'(?:extern\s+)?\basm\s+void\s+\w+\s*\([^)]*\)\s*;', '', s)
    while True:
        m = re.search(r'\basm\s+void\s+\w+\s*\([^)]*\)\s*\{[^}]*\}', s)
        if not m:
            return s
        s = s[:m.start()] + '\n' * m[0].count('\n') + s[m.end():]


def main():
    out = sys.argv[1]
    os.makedirs(out, exist_ok=True)
    calls = {}
    table = os.path.join(ROOT, 'port', 'calls.txt')
    if os.path.exists(table) and '--plain' not in sys.argv:
        for l in open(table):
            f, n, to = l.split()
            calls.setdefault(f, []).append((n, to))
    for d in ('game', 'draft'):
        for f in sorted(glob.glob(os.path.join(ROOT, 'src', d, '*.c'))):
            o = os.path.join(out, '%s_%s' % (d, os.path.basename(f)))
            t = '#line 1 "%s"\n' % os.path.relpath(f, ROOT) + between(os.path.basename(o)[:-2], fixes(os.path.basename(o)[:-2], prepare(open(f).read())), calls)
            if not os.path.exists(o) or open(o).read() != t:
                open(o, 'w').write(t)


main()
