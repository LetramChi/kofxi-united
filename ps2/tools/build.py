#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Stage 1: puts the executable back together from what splat cut, and checks it is the original byte for byte.

  build.py [--binutils DIR]

  1. every build/asm/**/*.s is assembled (GNU as for the R5900, as decompals builds it: mips-ps2-decompals-as)
  2. every assets/*.bin (the ELF headers and what comes after the loaded block) becomes an object (.incbin)
  3. all of them are linked with splat's script (build/SLPS_256.60.ld) and the addresses splat could not name
  4. the result's sections are laid out as the script says and compared with the original (config/SLPS_256.60.md5)

C units (config/units.txt: "file start end" per line): each C file is compiled with Metrowerks' mwccps2 (MWCC_BUILD,
CFLAGS below; under tools/wibo on Linux) and its functions take the place of those from start to end in the assembly,
which is cut around them. A file may have several lines: its functions that do not match yet stay in assembly between
its ranges (each function's section is renamed after it, tools/elfsections.py, so the link places them one by one).
A range must start and end on a function's start, and its functions must fill it exactly, each where the original has
it; every function of the file must fall in one of its ranges. Data stays in the block splat cut for now: what a C file
defines (tables, strings, variables) is compared with the original and then only gives its address (place_data).

The compiler gives some functions other registers when the source file is longer: config/source_sizes.txt says which files
need a size, and they are compiled from a copy made longer with a comment.

Run tools/setup.py first (binutils), and `python -m splat split config/splat.yaml` (make split).
Writes only to build/.
"""
import glob
import re
import shutil
import hashlib
import os
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import fmatch  # noqa: E402
from elfsections import rename, place_data, undefined  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
B = os.path.join(ROOT, 'build')
PREFIX = 'mips-ps2-decompals-'
# the compiler of SNK's code (docs/compiler.md)
MWCC_BUILD = os.environ.get('MWCC_BUILD', 'mwcps2-3.0.1b198-051011')
CFLAGS = os.environ.get('CFLAGS', '-O4,p -nostdinc -sdatathreshold 0 -relax_pointers -flag divbyzerocheck -I include').split()
# SNK's code: what Metrowerks compiled (its functions save registers with sq; Sony's, CRI's and KDDI's, built with gcc, with sd)
SNK_CODE = [(0x12E830, 0x1A5908), (0x1A7B70, 0x1A7EB8), (0x203C50, 0x20ED00), (0x2FD030, 0x3583B8)]
AS_FLAGS = ['-EL', '-march=r5900', '-mabi=eabi', '-G0', '-no-pad-sections', '-I', os.path.join(ROOT, 'include')]


def tool(binutils, name):
    exe = os.path.join(binutils, PREFIX + name) if binutils else PREFIX + name
    if os.name == 'nt' and not exe.endswith('.exe'):
        exe += '.exe'
    return exe


def run(cmd):
    r = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True)
    if r.returncode != 0:
        sys.exit('failed: %s\n%s%s' % (' '.join(cmd), r.stdout, r.stderr))
    return r.stdout


WORD = re.compile(r'/\* [0-9A-F]+ [0-9A-F]+ ([0-9A-F]{8}) \*/')


def assemble(binutils, source, obj):
    """Assembles one file. Data that sits among instructions (tables written by hand inside library functions) can
    decode as MIPS III opcodes the R5900 does not have (ll, sc, lld, scd, swc2...): the assembler refuses them, and
    those lines become the word they are (the bytes are in splat's comment). Written to <file>.fixed.s, logged."""
    cmd = [tool(binutils, 'as')] + AS_FLAGS
    r = subprocess.run(cmd + [source, '-o', obj], cwd=ROOT, capture_output=True, text=True)
    if r.returncode == 0:
        return
    bad = set(int(m.group(1)) for m in re.finditer(re.escape(os.path.basename(source)) + r':(\d+): Error: opcode not supported',
                                                    r.stderr))
    other = [l for l in r.stderr.splitlines() if 'Error:' in l and 'opcode not supported' not in l]
    if not bad or other:
        sys.exit('failed: %s\n%s' % (' '.join(cmd + [source]), r.stderr[-4000:]))
    lines = open(source).read().split('\n')
    for n in sorted(bad):
        m = WORD.search(lines[n - 1])
        if not m:
            sys.exit('%s:%d: cannot turn into a word: %s' % (source, n, lines[n - 1]))
        b = bytes.fromhex(m.group(1))
        lines[n - 1] = '    .word 0x%08X %s' % (int.from_bytes(b, 'little'), m.group(0))
    fixed = source[:-2] + '.fixed.s'
    with open(fixed, 'w') as f:
        f.write('\n'.join(lines))
    print('%s: %d lines of data among the code written as words (%s)' % (os.path.relpath(source, ROOT), len(bad), os.path.relpath(fixed, ROOT)))
    run(cmd + [fixed, '-o', obj])


CODE_END = 0x358400  # .text is padded to 0x80 behind its last function


def units():
    path = os.path.join(ROOT, 'config', 'units.txt')
    out = []
    if os.path.exists(path):
        for line in open(path):
            line = line.split('#')[0].strip()
            if line:
                name, start, end = line.split()
                out.append((name, int(start, 16), int(end, 16)))
    return sorted(out, key=lambda u: u[1])


def addresses():
    """{function name: address}: the names given in config/symbol_addrs.txt and by the census (build/census_syms.txt)."""
    out = {}
    for path in (os.path.join(ROOT, 'config', 'symbol_addrs.txt'), os.path.join(B, 'census_syms.txt')):
        if os.path.exists(path):
            for m in re.finditer(r'^\s*(\w+)\s*=\s*0x([0-9A-Fa-f]+)', open(path).read(), re.M):
                out.setdefault(m.group(1), int(m.group(2), 16))
    return out


def address_of(name, names):
    m = re.match(r'func_([0-9A-Fa-f]{8})(?:_\d+)?$', name)
    return int(m.group(1), 16) if m else names.get(name)


def source_sizes():
    """config/source_sizes.txt: "file bytes" per line, the least size a file is given to the compiler with"""
    out = {}
    path = os.path.join(ROOT, 'config', 'source_sizes.txt')
    if os.path.exists(path):
        for line in open(path):
            if line.strip() and line[0] != '#':
                name, size = line.split()[:2]
                out[name] = int(size)
    return out


def sized(source):
    """the file itself, or a copy with a comment at its end when it must be longer (docs/matching.md, "The size of the file")"""
    size = source_sizes().get(source, 0)
    text = open(os.path.join(ROOT, source), 'rb').read()
    if len(text) >= size:
        return os.path.join(ROOT, source)
    copy = os.path.join(B, 'sized', source)
    os.makedirs(os.path.dirname(copy), exist_ok=True)
    with open(copy, 'wb') as f:
        f.write(text + b'/*' + (b' ' * 99 + b'\n') * ((size - len(text)) // 100 + 1) + b'*/\n')
    return copy


# The compiler takes other registers in some functions when the names of the folders are longer or shorter. It is always run
# from a copy in these two, wherever the repository is: they are as long as those where every file was found to match.
STAGE = '/tmp/kofxi-ps2-compile'
COMPILER = '/tmp/kp/' + MWCC_BUILD
STAGE_INCLUDE = '../../..' + STAGE + '/include'


def staged(path):
    return os.path.join(STAGE, os.path.relpath(os.path.abspath(path), ROOT))


def stage(source, folder):
    """the compiler, the headers and this source, in STAGE"""
    if not stage.ready:
        for f, to in ((os.path.realpath(folder), COMPILER), (os.path.join(ROOT, 'include'), os.path.join(STAGE, 'include'))):
            shutil.copytree(f, to, dirs_exist_ok=True)
        stage.ready = True
    to = staged(source)
    os.makedirs(os.path.dirname(to), exist_ok=True)
    shutil.copyfile(source, to)
    return to


stage.ready = False


def compile_c(source, obj):
    folder = os.path.join(ROOT, 'tools', 'mwcc', MWCC_BUILD)
    os.makedirs(os.path.dirname(obj), exist_ok=True)
    wibo = fmatch.runner()
    # mwccps2 runs in its own folder (it looks for its licence DLL there). Include folders are given relative to it: an
    # absolute path starting with '/' would read as an option
    # (mwccps2 writes it '-Ipath' or '-i path'; '-I path' is taken as an option without its argument)
    flags = []
    for i, f in enumerate(CFLAGS):
        if f == '-I':
            continue
        if i and CFLAGS[i - 1] == '-I':
            flags += ['-i', os.path.relpath(os.path.join(ROOT, f), os.path.realpath(folder)).replace('\\', '/')]
        else:
            flags.append(f)
    given, made = sized(source), os.path.abspath(obj)
    if os.name != 'nt':
        given, made, folder = stage(given, folder), staged(obj), COMPILER
        os.makedirs(os.path.dirname(made), exist_ok=True)
        flags = [STAGE_INCLUDE if flags[i - 1:i] == ['-i'] else f for i, f in enumerate(flags)]
    r = subprocess.run(wibo + ['./mwccps2.exe', '-c'] + flags + [given, '-o', made],
                       cwd=os.path.realpath(folder), capture_output=True, text=True)
    if r.returncode != 0:
        sys.exit('%s:\n%s%s' % (source, r.stdout, r.stderr))
    if made != os.path.abspath(obj):
        shutil.copyfile(made, obj)


def original_bytes(address, size):
    global ORIGINAL
    if ORIGINAL is None:
        ORIGINAL = open(os.path.join(B, 'SLPS_256.60'), 'rb').read()
    at = address - 0x100000 + 0x100  # the loaded block starts at 0x100 in the file
    return ORIGINAL[at:at + size] if at >= 0 else b''


def original_word(address):
    return int.from_bytes(original_bytes(address, 4), 'little')


ORIGINAL = None


def cut_text(asm, plan):
    """Cuts splat's code file around the C units: returns the pieces in link order, each ('asm', path) or ('c', obj)."""
    lines = open(asm).read().split('\n')
    head, blocks, cur = [], [], None
    for line in lines:
        if line.startswith('nonmatching '):
            cur = [None, [line]]
            blocks.append(cur)
        elif cur is None:
            head.append(line)
        else:
            if cur[0] is None:
                m = re.search(r'/\* [0-9A-F]+ ([0-9A-F]{8}) ', line)
                if m:
                    cur[0] = int(m.group(1), 16)
            cur[1].append(line)
    pieces, chunk, n = [], [], 0
    queue = list(plan)

    def flush():
        nonlocal chunk, n
        if chunk:
            path = os.path.join(os.path.dirname(asm), 'text_%03d.s' % n)
            with open(path, 'w') as f:
                f.write('\n'.join(head + chunk) + '\n')
            pieces.append(('asm', path))
            n += 1
            chunk = []
    starts = set(b[0] for b in blocks)
    for start, end, obj, source, _sections in queue:
        if start not in starts or (end not in starts and end != max(starts) + 4 and end < max(starts)):
            sys.exit('%s: %08X-%08X does not start and end on functions of the census' % (source, start, end))
    for addr, body in blocks:
        unit = next((u for u in queue if u[0] <= addr < u[1]), None)
        if unit is None:
            chunk += body
        elif addr == unit[0]:
            flush()
            pieces.append(('c', unit))
    flush()
    return pieces


def main(argv):
    binutils = argv[argv.index('--binutils') + 1] if '--binutils' in argv else os.path.join(ROOT, 'tools', 'binutils')
    if not os.path.isdir(binutils):
        binutils = ''
    plan = []
    names = addresses()
    by_file = {}
    for source, start, end in units():
        by_file.setdefault(source, []).append((start, end))
    for source, ranges in by_file.items():
        obj = os.path.join(B, 'src', source + '.o')
        compile_c(source, obj)
        data, funcs = rename(open(obj, 'rb').read())
        placed = []
        for func, section, size in funcs:
            if func.startswith('double_seen'):
                continue            # only there for its effect on the compiler: it takes no room in the executable
            addr = address_of(func, names)
            if addr is None:
                sys.exit('%s: %s has no address (name it in config/symbol_addrs.txt)' % (source, func))
            placed.append((addr, func, section, size))
        placed.sort()
        for start, end in ranges:
            inside = [f for f in placed if start <= f[0] < end]
            at = start
            for addr, func, section, size in inside:
                if addr != at:
                    sys.exit('%s: %s is at %08X in the original, here it would be at %08X' % (source, func, addr, at))
                at = (addr + size + 15) // 16 * 16
            # the code may end before the range does: the rest is the padding before the next function, which the link
            # puts back (the location is set to the range's end after the functions)
            last = inside[-1][0] + inside[-1][3] if inside else start
            if not inside or not end - (0x80 if end == CODE_END else 16) < last <= end:
                sys.exit('%s: its functions from %08X end at %08X, the range ends at %08X' % (source, start, last, end))
            plan.append((start, end, obj, source, [f[2] for f in inside]))
        data, defined = place_data(data, {f[1]: f[0] for f in placed}, original_word, original_bytes, names)
        wrong = ['  %s (%s): %s' % (n, '%08X' % a if a else '?', p) for n, a, p in defined if p]
        if wrong and os.environ.get('LIST'):       # all of them at once
            print('%s:\n%s' % (source, '\n'.join(wrong)), file=open(os.environ['LIST'], 'a'))
        elif wrong:
            sys.exit('%s: data that is not the original\'s:\n%s' % (source, '\n'.join(wrong)))
        with open(obj, 'wb') as f:
            f.write(data)
        outside = [f[1] for f in placed if not any(s0 <= f[0] < e0 for s0, e0 in ranges)]
        if outside:
            sys.exit('%s: %s in none of its ranges (config/units.txt)' % (source, ', '.join(outside)))
    text_asm = os.path.join(B, 'asm', '100.s')
    for old in glob.glob(os.path.join(B, 'asm', 'text_*.s*')):
        os.remove(old)
    pieces = cut_text(text_asm, plan) if plan else [('asm', text_asm)]
    sources = sorted(s for s in glob.glob(os.path.join(B, 'asm', '**', '*.s'), recursive=True)
                     if not s.endswith('.fixed.s') and not (plan and s == text_asm))
    assets = sorted(glob.glob(os.path.join(ROOT, 'assets', '*.bin')))
    if not sources:
        sys.exit('nothing to assemble: run the cut first (make split)')
    objects = []
    for s in sources:
        o = s + '.o'
        assemble(binutils, s, o)
        objects.append(o)
    for a in assets:
        o = os.path.join(B, 'assets', os.path.basename(a) + '.o')
        os.makedirs(os.path.dirname(o), exist_ok=True)
        # through the assembler, so the object has the same ABI flags as the code's (objcopy -I binary would not)
        wrap = o[:-2] + '.s'
        with open(wrap, 'w') as f:
            f.write('.section .data\n.incbin "%s"\n' % os.path.abspath(a).replace('\\', '/'))
        run([tool(binutils, 'as')] + AS_FLAGS + [wrap, '-o', o])
        objects.append(o)
    elf = os.path.join(B, 'rebuilt.elf')
    extra = []
    for name in ('undefined_funcs_auto.txt', 'undefined_syms_auto.txt'):
        path = os.path.join(B, name)
        if os.path.exists(path):
            extra += ['-T', os.path.relpath(path, ROOT)]
    script = open(os.path.join(B, 'SLPS_256.60.ld')).read()
    line = 'build/asm/100.s.o(.text);'
    if plan:
        if line not in script:
            sys.exit('splat\'s linker script has no %s' % line)
        def place(unit):
            obj = os.path.relpath(unit[2], ROOT)
            # one statement per function: in one statement ld keeps the order of the object, not the list's
            return ' '.join('. = ALIGN(16); %s(%s);' % (obj, sec) for sec in unit[4]) + ' . = 0x%X;' % (unit[1] - 0x100000)  # offset in the segment at 0x100000
        # Metrowerks aligns each function on 16, but two pieces of the libraries behind SNK's code start on 8: the
        # alignment is asked for at every function instead of by the segment
        script = re.sub(r'(\.main 0x\w+ : AT\(main_ROM_START\)) SUBALIGN\(16\)', r'\1 SUBALIGN(8)', script)
        script = script.replace(line, ' '.join(
            '%s.o(.text);' % os.path.relpath(p, ROOT) if k == 'asm' else place(p) for k, p in pieces))
        # splat also lists the code file for its other sections (empty): those mentions go, the pieces replace it
        script = re.sub(r'\s*build/asm/100\.s\.o\(\.\w+\);', '', script)
    script = script.rstrip().rstrip('}') + '    /DISCARD/ : { build/src/*(.data* .rodata* .bss* .sdata* .sbss* .lit* .init* .ctors*) *(.mwcats*) *(.comment) *(.mdebug*) *(.pdr) }\n}\n'
    with open(os.path.join(B, 'link.ld'), 'w') as f:
        f.write(script)
    if plan:
        # an address the C names (D_00403150, func_001A4740) and no assembly does
        used = set()
        for o in sorted(set(p[2] for k, p in pieces if k == 'c')):
            used |= undefined(open(o, 'rb').read())
        with open(os.path.join(B, 'c_syms.ld'), 'w') as f:
            for n in sorted(used):
                m = re.match(r'(?:func|D)_([0-9A-F]{8})(?:_\w+)?$', n)
                a = names.get(n) or (int(m.group(1), 16) if m else None)
                if a:
                    f.write('PROVIDE(%s = 0x%X);\n' % (n, a))
        extra += ['-T', os.path.relpath(os.path.join(B, 'c_syms.ld'), ROOT)]
        objects += sorted(set(p[2] for k, p in pieces if k == 'c'))
    run([tool(binutils, 'ld'), '-EL', '--no-check-sections', '-T', os.path.relpath(os.path.join(B, 'link.ld'), ROOT)]
        + extra + ['-o', os.path.relpath(elf, ROOT)])
    out = os.path.join(B, 'rebuilt.bin')
    # the script places every part at its file offset (AT(...)): a flat image of them is the executable again
    run([tool(binutils, 'objcopy'), '-O', 'binary', '--remove-section=*_bss', '--remove-section=.*_bss', os.path.relpath(elf, ROOT),
         os.path.relpath(out, ROOT)])
    data = open(out, 'rb').read()
    want = open(os.path.join(ROOT, 'config', 'SLPS_256.60.md5')).read().split()[0]
    got = hashlib.md5(data).hexdigest()
    original = os.path.join(B, 'SLPS_256.60')
    print('rebuilt: %d bytes, MD5 %s' % (len(data), got))
    if got == want:
        snk = sum(e - b for b, e in SNK_CODE)
        done = sum(max(0, min(u[1], e) - max(u[0], b)) for u in plan for b, e in SNK_CODE)     # without the last one's filling
        print('OK: the same executable as the original; from C: %d files, %d functions, %d of SNK\'s %d bytes of code (%.2f %%)'
              % (len(set(u[3] for u in plan)), sum(len(u[4]) for u in plan), done, snk, 100.0 * done / snk))
        return
    if os.path.exists(original):
        ref = open(original, 'rb').read()
        first = next((i for i in range(min(len(ref), len(data))) if ref[i] != data[i]), min(len(ref), len(data)))
        print('differs from the original (%d bytes) first at file offset %X' % (len(ref), first))
        for start, end, _obj, source, sections in plan:  # C whose code is right but names the wrong thing
            if ref[start - 0xFFF00:end - 0xFFF00] != data[start - 0xFFF00:end - 0xFFF00]:
                print('  in %s, %08X-%08X (%s)' % (source, start, end, ' '.join(x[6:] for x in sections)))
    sys.exit(1)


if __name__ == '__main__':
    main(sys.argv)
