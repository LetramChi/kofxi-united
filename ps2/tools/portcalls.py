# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Functions declared one way and written another, for the port.

On the console a number of 8, 16, 32 or 64 bits goes in a register, whole; floats go in others. So two files of the game (or
two of our drafts) may disagree about a function and the bytes are the same. On a PC they are not: this compares every
declaration and call of build/port/src with the function itself (clang reads the C) and writes, for those that disagree,
a function in between with the caller's idea of it:
- port/calls.txt: file, name, name to call; tools/portprep.py changes the caller;
- port/src/calls.c: the functions in between.
What it cannot solve, it says. To be run again when the C of src/ changes: python3 tools/portcalls.py
"""
import collections
import glob
import json
import os
import re
import subprocess
import sys
from multiprocessing import Pool

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)
sys.setrecursionlimit(100000)
OWN = 'printf sprintf vsprintf memcpy memset strcmp strcpy strncpy rand sqrtf atanf main'.split()
CLANG = ('clang -target i386-linux-gnu -std=gnu89 -w -fno-builtin -DKOFXI_PORT -Iinclude -fsyntax-only -Xclang -ast-dump=json'.split()
         + ['-Dlong=long long'] + ['-D%s=game_%s' % (f, f) for f in OWN])


def canon(t):
    return t.get('desugaredQualType') or t['qualType']


def read(f):
    t = json.loads(subprocess.run(CLANG + [f], capture_output=True).stdout)
    decl, calls = [], []

    def walk(n, fn, up):
        k = n.get('kind')
        inner = [c for c in n.get('inner', []) if isinstance(c, dict)]
        if k == 'FunctionDecl':
            body = any(c.get('kind') == 'CompoundStmt' for c in inner)
            fn = n['name'] if body else fn
            decl.append((n['name'], body, canon(n['type']), n.get('storageClass')))
        if k == 'CallExpr':
            c = inner[0]
            while c.get('kind') in ('ImplicitCastExpr', 'ParenExpr'):
                c = c['inner'][0]
            if c.get('kind') == 'DeclRefExpr' and c['referencedDecl']['kind'] == 'FunctionDecl':
                calls.append((fn, c['referencedDecl']['name'], canon(c['referencedDecl']['type']), [canon(a['type']) for a in inner[1:]], up))
        for i, c in enumerate(inner):
            used = not (k in ('CompoundStmt', 'LabelStmt', 'CaseStmt', 'DefaultStmt', 'SwitchStmt') or (k in ('IfStmt', 'WhileStmt') and i > 0)
                        or (k == 'ForStmt' and i in (0, 3, 4)) or (k == 'DoStmt' and i == 0) or (k == 'BinaryOperator' and n.get('opcode') == ',' and i == 0)
                        or (k in ('CStyleCastExpr', 'ParenExpr') and not up) or (k == 'CStyleCastExpr' and canon(n['type']) == 'void'))
            walk(c, fn, used)
    walk(t, None, False)
    return f, decl, calls


SHORT = {'f32': 'float', 'f64': 'double', 's64': 'long long', 'u64': 'long long', 'unsigned long long': 'long long', 's8': 'char', 'signed char': 'char',
         'u8': 'unsigned char', 's16': 'short', 'u16': 'unsigned short'}


def kind(t):
    t = re.sub(r'\b(const|volatile|register)\b', '', t).strip()
    if '*' in t or '[' in t or '(' in t:
        return 'int'
    t = SHORT.get(t, t)
    return t if t in ('long long', 'float', 'double', 'void', 'char', 'unsigned char', 'short', 'unsigned short') else 'int'


def wide(t):
    return 'int' if t in ('char', 'unsigned char', 'short', 'unsigned short') else t


def split(q):
    """'int (short, void (*)(int))' -> result, [arguments] or None with no prototype"""
    d = 0
    for i in range(len(q) - 1, -1, -1):
        d += (q[i] == ')') - (q[i] == '(')
        if d == 0:
            break
    r, a = q[:i].strip(), q[i + 1:-1].strip()
    if a == '':
        return kind(r), None, False
    if a == 'void':
        return kind(r), [], False
    o, d, s = [], 0, ''
    for c in a + ',':
        d += (c == '(') - (c == ')')
        if c == ',' and not d:
            o.append(s.strip())
            s = ''
        else:
            s += c
    var = o[-1] == '...'
    return kind(r), [kind(x) for x in o if x != '...'], var


def main():
    subprocess.run([sys.executable, 'tools/portprep.py', 'build/port/src', '--plain'], check=True)
    with Pool() as p:
        data = p.map(read, sorted(glob.glob('build/port/src/*.c')), chunksize=4)
    real = {}
    for f, decl, calls in data:
        for n, body, q, sc in decl:
            if body and sc != 'static':
                real[n] = split(q) + (f,)
    # functions defined with no arguments between the brackets: K&R, none
    real = {n: (r, a or [], v, f) for n, (r, a, v, f) in real.items()}
    want, notes = {}, collections.Counter()
    for f, decl, calls in data:
        seen = {}
        for n, body, q, sc in decl:
            if n in real and real[n][3] != f and n not in seen:
                seen[n] = split(q)
        given = collections.defaultdict(set)
        called = set(n for fn, n, q, a, used in calls)
        for fn, n, q, a, used in calls:
            if n in seen and seen[n][1] is None:
                given[n].add(tuple('double' if kind(x) == 'float' else wide(kind(x)) for x in a))
            if n in seen and used and real[n][0] == 'void':
                notes['%s uses what %s returns, and it is void' % (fn, n)] += 1
                continue
            real_n = n in seen and used and (seen[n][0] in ('float', 'double'), real[n][0] in ('float', 'double'))
            if real_n and real_n[0] != real_n[1]:
                notes['%s: %s takes what %s returns as %s, and it is %s' % (os.path.basename(f), fn, n, seen[n][0], real[n][0])] += 1
        for n, (r, a, var) in seen.items():
            R, A, V, F = real[n]
            if var or V or n not in called:         # only its address
                continue
            if a is None:
                if len(given[n]) > 1:
                    notes['%s: calls to %s with different arguments: %s' % (os.path.basename(f), n, sorted(given[n]))] += 1
                a = list(given[n].pop()) if given[n] else None
                if a is None:
                    continue
                bare = True
            else:
                bare = False
            same = [wide(x) for x in a] == [wide(x) for x in A] and not (bare and any(x in ('float', 'double') for x in A))
            if same and (r == 'void' or wide(r) == wide(R) and not (r == 'int' and wide(R) != R) or R == 'void' and wide(r) == 'int'):
                continue
            want[(f, n)] = (r, tuple(a))
    # one function in between for each idea of each function
    ids, out, lines = {}, [], []
    for (f, n), (r, a) in sorted(want.items()):
        key = (n, r, a)
        if key not in ids:
            ids[key] = '%s__%d' % (n, sum(1 for k in ids if k[0] == n) + 1)
            R, A, V, F = real[n]
            whole = ['a%d' % i for i, t in enumerate(a) if t not in ('float', 'double')]
            real_ = ['a%d' % i for i, t in enumerate(a) if t in ('float', 'double')]
            args = []
            for t in A:
                l = real_ if t in ('float', 'double') else whole
                if l:
                    args.append(l.pop(0))
                else:
                    args.append('0')
                    notes['%s: called with fewer arguments than it has (%s for %s)' % (n, ', '.join(a) or 'none', ', '.join(A))] += 1
            call = '%s(%s)' % (n, ', '.join(args))
            out.append('%s %s(%s);' % (R, n, ', '.join(A) or 'void'))
            back = '' if r == 'void' else 'return ' if R != 'void' else None
            out.append('%s %s(%s) { %s }' % (r, ids[key], ', '.join('%s a%d' % (t, i) for i, t in enumerate(a)) or 'void',
                                             back + call + ';' if back is not None else call + '; return 0;'))
        lines.append('%s %s %s' % (os.path.basename(f), n, ids[key]))
    open('port/calls.txt', 'w').write('\n'.join(lines) + '\n')
    decls = list(dict.fromkeys(l for l in out if l.endswith(');') and '{' not in l))
    with open('port/src/calls.c', 'w') as f:
        f.write('/* calls.c - written by tools/portcalls.py: functions between a caller and a function that disagree about arguments */\n')
        f.write('\n'.join(decls) + '\n\n' + '\n'.join(l for l in out if '{' in l) + '\n')
    subprocess.run([sys.executable, 'tools/portprep.py', 'build/port/src'], check=True)
    print('%d functions, %d in between for %d places' % (len(real), len(ids), len(want)))
    for x, c in sorted(notes.items()):
        print('  ' + x)


main()
